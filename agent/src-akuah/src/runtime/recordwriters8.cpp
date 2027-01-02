#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"
#include "ui/inventorygrid.hpp"

// 原函式 2542
void recordwriters2542(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0;
    value7 = load<U32>(arg2, 0);
    value4 = load<U32>(arg2, 4);
    if (load<U32>(arg2, 12)) {
        store<U32>(arg2, 12, 0u);
        value5 = load<U32>(arg2, 8);
        value2 = value5 + 1u;
        store<U32>(arg2, 8, value2);
        value3 = value5 + 2u;
        if (value3 > value4) goto done2;
        store<U32>(arg2, 8, value3);
        if (S32(U32(load<S8>((value2 + value7), 0u))) >= 0) {
            value2 = value3;
            goto done2;
        }
        if (value3 != value4) goto done4;
        value2 = value3;
        goto done2;
    }
    value6 = load<U32>(arg2, 8);
    value2 = value6 + 1u;
    if (value4 < value2) {
        value2 = value6;
        goto done2;
    }
    store<U32>(arg2, 8, value2);
    if (S32(U32(load<S8>((value6 + value7), 0u))) >= 0) goto done2;
    if (value2 == value4) goto done2;
    value3 = value6 + 2u;
    if (value3 > value4) goto done2;
    store<U32>(arg2, 8, value3);
    if (S32(U32(load<S8>((value2 + value7), 0u))) >= 0) {
        value2 = value3;
        goto done2;
    }
    if (value3 == value4) {
        value2 = value3;
        goto done2;
    }
    value5 = value6 + 3u;
    if (value4 < value5) {
        value2 = value3;
        goto done2;
    }
    store<U32>(arg2, 8, value5);
    if (S32(U32(load<S8>((value3 + value7), 0u))) >= 0) {
        value2 = value5;
        goto done2;
    }
    if (value4 == value5) {
        value2 = value5;
        goto done2;
    }
    value2 = value6 + 4u;
    if (value4 < value2) {
        value2 = value5;
        goto done2;
    }
    store<U32>(arg2, 8, value2);
    if (S32(U32(load<S8>((value5 + value7), 0u))) >= 0) goto done2;
    if (value2 == value4) goto done2;
    value5 = value6 + 5u;
    if (!(value5 <= value4)) {
        goto done2;
    done4:;
        value2 = value5 + 3u;
        if (value4 < value2) {
            value2 = value3;
            goto done2;
        }
        store<U32>(arg2, 8, value2);
        if (S32(U32(load<S8>((value3 + value7), 0u))) >= 0) goto done2;
        if (value2 == value4) goto done2;
        value3 = value5 + 4u;
        if (value3 > value4) goto done2;
        store<U32>(arg2, 8, value3);
        if (S32(U32(load<S8>((value2 + value7), 0u))) >= 0) {
            value2 = value3;
            goto done2;
        }
        if (value3 == value4) {
            value2 = value3;
            goto done2;
        }
        value2 = value5 + 5u;
        if (value4 < value2) {
            value2 = value3;
            goto done2;
        }
        store<U32>(arg2, 8, value2);
        if (S32(U32(load<S8>((value3 + value7), 0u))) >= 0) goto done2;
        if (value2 == value4) goto done2;
        value5 = value5 + 6u;
        if (value5 > value4) goto done2;
    }
    store<U32>(arg2, 8, value5);
    value2 = value5;
done2:;
    value5 = 0u;
    store<U8>(arg1, 15, 0u);
    store<U8>(arg1, 12, 0u);
    store<U8>(arg1, 9, 0u);
    store<U8>(arg1, 6, 0u);
    value3 = value2 + 1u;
    if (value3 > value4) goto done18;
    store<U32>(arg2, 8, value3);
    value6 = load<S8>((value2 + value7), 0u);
    value5 = value6 & 127u;
    if (S32(value6) >= 0) goto done18;
    if (value3 == value4) goto done18;
    value6 = 0u;
    value2 = value2 + 2u;
    if (value4 < value2) {
        value2 = value3;
        goto done19;
    }
    store<U32>(arg2, 8, value2);
    value6 = U32(load<U8>((value3 + value7), 0u));
done19:;
    value5 = ((value6 & 127u) << 7) | value5;
    if (S32(S8(value6)) >= 0) goto done18;
    if (value2 == value4) goto done18;
    value6 = 0u;
    value3 = value2 + 1u;
    if (value4 < value3) {
        value3 = value2;
        goto done21;
    }
    store<U32>(arg2, 8, value3);
    value6 = U32(load<U8>((value2 + value7), 0u));
done21:;
    value5 = ((value6 & 127u) << 14) | value5;
    if (S32(S8(value6)) >= 0) goto done18;
    if (value3 == value4) goto done18;
    value2 = 0u;
    value6 = value3 + 1u;
    if (value4 < value6) {
        value6 = value3;
        goto done23;
    }
    store<U32>(arg2, 8, value6);
    value2 = U32(load<U8>((value3 + value7), 0u));
done23:;
    value5 = ((value2 & 127u) << 21) | value5;
    if (S32(S8(value2)) >= 0) goto done18;
    if (value4 == value6) goto done18;
    value2 = 0u;
    value3 = value6 + 1u;
    if (value4 >= value3) {
        store<U32>(arg2, 8, value3);
        word0 = U32(load<U8>((value6 + value7), 0u)) << 28;
        goto done25;
    }
    word0 = 0u;
done25:;
    value5 = word0 | value5;
done18:;
    store<U32>(arg1, 0, value5);
    recordwriters1280(arg2, (arg1 + 4u));
    recordwriters1280(arg2, (arg1 + 7u));
    recordwriters1280(arg2, (arg1 + 10u));
    recordwriters1280(arg2, (arg1 + 13u));
}

// 原函式 2547
void recordwriters2547(U32 input) {
    F64 value1 = 0, value3 = 0, decimal1, decimal2;
    F64 time_ms;
    F64 maximum;
    F64 time_ms2;
    F64 maximum2;
    if (!load<U8>(input, 168)) goto done2;
    value1 = load<F64>(input, 160);
    if (load<U8>(input, 88)) {
        time_ms = clockms();
        decimal1 = load<F64>(input, 72);
        value3 = load<F64>(input, 64);
        decimal2 = (time_ms - load<F64>(input, 80)) / 120.0;
        maximum = __builtin_wasm_max_f64(decimal2, 0.0);
        store<F64>(input, 64, (((decimal1 - value3) * __builtin_wasm_min_f64(maximum, 1.0)) + value3));
        store<F64>(input, 80, clockms());
        if (!load<U8>(input, 88)) {
            store<U8>(input, 88, 1u);
        }
        store<F64>(input, 72, value1);
        goto done3;
    }
    store<F64>(input, 72, value1);
    store<F64>(input, 80, clockms());
    if (!load<U8>(input, 88)) {
        store<U8>(input, 88, 1u);
    }
    store<F64>(input, 64, load<F64>(input, 72));
done3:;
    if (!load<U8>(input, 168)) goto done2;
    store<U8>(input, 168, 0u);
done2:;
    if (!load<U8>(input, 184)) goto done7;
    value1 = load<F64>(input, 176);
    if (load<U8>(input, 120)) {
        time_ms2 = clockms();
        decimal1 = load<F64>(input, 104);
        value3 = load<F64>(input, 96);
        decimal2 = (time_ms2 - load<F64>(input, 112)) / 120.0;
        maximum2 = __builtin_wasm_max_f64(decimal2, 0.0);
        store<F64>(input, 96, (((decimal1 - value3) * __builtin_wasm_min_f64(maximum2, 1.0)) + value3));
        store<F64>(input, 112, clockms());
        if (!load<U8>(input, 120)) {
            store<U8>(input, 120, 1u);
        }
        store<F64>(input, 104, value1);
        goto done8;
    }
    store<F64>(input, 104, value1);
    store<F64>(input, 112, clockms());
    if (!load<U8>(input, 120)) {
        store<U8>(input, 120, 1u);
    }
    store<F64>(input, 96, load<F64>(input, 104));
done8:;
    if (!load<U8>(input, 184)) goto done7;
    store<U8>(input, 184, 0u);
done7:;
    if (!load<U8>(input, 200)) {
        value1 = load<F64>(input, 136);
        goto done12;
    }
    value1 = load<F64>(input, 192);
    if (load<U8>(input, 152)) {
        store<F64>(input, 128, (recordreaders994((input + 128u))));
        store<F64>(input, 144, clockms());
        if (!load<U8>(input, 152)) {
            store<U8>(input, 152, 1u);
        }
        store<F64>(input, 136, value1);
        goto done14;
    }
    store<F64>(input, 136, value1);
    store<F64>(input, 144, clockms());
    if (!load<U8>(input, 152)) {
        store<U8>(input, 152, 1u);
    }
    value1 = load<F64>(input, 136);
done14:;
    if (!load<U8>(input, 200)) goto done12;
    store<U8>(input, 200, 0u);
done12:;
    store<F64>(input, 128, value1);
    store<F64>(input, 64, load<F64>(input, 72));
    store<F64>(input, 96, load<F64>(input, 104));
}

// 原函式 2548
void recordwriters2548(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0;
    U64 value12 = 0, value13 = 0, wide0;
    F64 value14 = 0, value16 = 0, decimal0, decimal1;
    F64 time_ms;
    F64 maximum;
    F64 time_ms2;
    F64 maximum2;
    frame = clientmem::pushframe(16);
    word0 = entities::poseview{arg2}.owner();
    value3 = entities::entityview{word0}.registry();
    if (load<U32>(value3, 520)) {
        word0 = load<U32>(value3, 528);
        value7 = load<U32>(word0, 0);
        value4 = arg2 + 292u;
        word0 = value4;
        value3 = load<U32>(arg2, 292);
        if (value3) goto done6;
        if (!value7) goto done2;
        goto done5;
    }
    value3 = load<U32>(arg2, 292);
    if (!value3) goto done2;
    word0 = arg2 + 292u;
done6:;
    value4 = word0;
    if (U32(load<U8>(value3, 58)) & 4u) {
        value9 = load<U32>(value3, 28);
        value12 = (U64(((value9 & 32767u) ^ (value9 >> 15)))) * 3432918353ull;
        value12 = (value12 >> (32ull & 63)) ^ value12;
        value13 = (value12 & 127ull) * 72340172838076673ull;
        value8 = U32(value12) >> 7;
        value3 = load<U32>(value3, 0);
        value6 = load<U32>(value3, 500);
        value10 = load<U32>(value3, 508);
        value5 = load<U32>(value3, 496);
    repeat9:;
        value8 = value8 & value10;
        value12 = (load<U64>((value5 + value8), 0u)) ^ value13;
        value12 = ((value12 ^ 18446744073709551615ull) & (value12 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value12)) {
            do {
                value3 = value6 + ((((U32(U64(__builtin_ctzg(value12, 64))) >> 3) + value8) & value10) << 3);
                if (load<U32>(value3, 0) == value9) goto done10;
                value12 = (value12 - 1ull) & value12;
                wide0 = value12;
            } while (wide0 != 0ull);
        }
        value11 = value11 + 8u;
        value8 = value11 + value8;
        goto repeat9;
    done10:;
        word0 = load<U32>(value3, 4);
        goto done8;
    }
    word0 = 0u;
done8:;
    if (word0 == value7) goto done2;
    if (value7) goto done5;
    store<U32>(frame, 0, 0u);
    value3 = frame;
    value5 = frame + 8u;
    value6 = value5;
    word0 = value6;
    goto done4;
done5:;
    value5 = load<U32>(value7, 0);
    store<U32>(frame, 0, 0u);
    store<U32>(frame, 8, frame);
    if (!value5) {
        value6 = frame + 8u;
        value3 = frame;
        goto done3;
    }
    store<U32>(frame, 0, load<U32>(value5, 4));
    value3 = value5 + 4u;
    value6 = value5 + 12u;
    value5 = load<U32>(value6, 0);
    store<U32>(frame, 8, value5);
    value5 = value5 + 4u;
done4:;
    store<U32>(value5, 0, frame);
done3:;
    store<U32>(frame, 4, value3);
    store<U32>(value6, 0, frame);
    if (frame == value4) {
        word0 = load<U32>(frame, 8);
        goto done14;
    }
    value3 = load<U32>(value4, 4);
    store<U32>(value3, 8, load<U32>(value4, 8));
    store<U32>(load<U32>(value4, 8), 4u, value3);
    store<U32>(value4, 0, 0u);
    store<U32>(value4, 8, value4);
    store<U32>(value4, 4, value4);
    value3 = load<U32>(frame, 4);
    store<U32>(value4, 0, load<U32>(frame, 0));
    if (frame == value3) {
        store<U32>(value4, 4, value4);
        word0 = value4 + 8u;
        goto done16;
    }
    store<U32>(value4, 4, value3);
    store<U32>(value4, 8, load<U32>(frame, 8));
    store<U32>(value3, 8, value4);
    word0 = load<U32>(frame, 8) + 4u;
done16:;
    store<U32>(word0, 0, value4);
    store<U32>(frame, 0, 0u);
    store<U32>(frame, 8, frame);
    store<U32>(frame, 4, frame);
    value3 = frame;
    word0 = value3;
done14:;
    store<U32>(value3, 8, word0);
    store<U32>(load<U32>(frame, 8), 4u, value3);
    recordwriters2547(arg2);
done2:;
    if (!load<U8>(arg2, 88)) {
        decimal0 = load<F64>(arg2, 72);
        goto done18;
    }
    time_ms = clockms();
    decimal0 = load<F64>(arg2, 72);
    value14 = load<F64>(arg2, 64);
    decimal1 = (time_ms - load<F64>(arg2, 80)) / 120.0;
    maximum = __builtin_wasm_max_f64(decimal1, 0.0);
    decimal0 = ((decimal0 - value14) * __builtin_wasm_min_f64(maximum, 1.0)) + value14;
done18:;
    value16 = decimal0;
    if (!load<U8>(arg2, 120)) {
        decimal0 = load<F64>(arg2, 104);
        goto done20;
    }
    time_ms2 = clockms();
    decimal0 = load<F64>(arg2, 104);
    value14 = load<F64>(arg2, 96);
    decimal1 = (time_ms2 - load<F64>(arg2, 112)) / 120.0;
    maximum2 = __builtin_wasm_max_f64(decimal1, 0.0);
    decimal0 = ((decimal0 - value14) * __builtin_wasm_min_f64(maximum2, 1.0)) + value14;
done20:;
    value14 = decimal0;
    value3 = entities::poseview{arg2}.owner();
    value5 = entities::entityview{value3}.registry();
    if (!load<U32>(value5, 576)) goto done22;
    word0 = load<U32>(value5, 584);
    arg2 = load<U32>(word0, 0);
    if (!arg2) goto done22;
    if (value3 != load<U32>(arg2, 12)) goto done22;
    arg2 = load<U32>(value5, 1388);
    value14 = value14 + (F64((load<F32>((arg2 + 26884u), 0u))));
    value16 = value16 + (F64((load<F32>((arg2 + 26880u), 0u))));
done22:;
    store<F64>(arg1, 8, value14);
    store<F64>(arg1, 0, value16);
    clientmem::popframe(frame, 16);
}

// 原函式 2549
void recordwriters2549(U32 arg1, U32 arg2) {
    F32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F32 minimum;
    F64 value8 = 0, value9 = 0;
    F64 minimum2;
    U32 value10 = 0, word0;
    value9 = clockms();
    value10 = load<U8>(arg1, 13);
    if (!(value10 & 1u)) goto done2;
    if (load<U8>(arg1, 56)) {
        value8 = load<F64>(arg1, 48);
        goto done3;
    }
    if (load<U8>(arg1, 24)) {
        store<U8>(arg1, 56, 1u);
        value8 = value9 - (F64(((value10 & 4u) ? 3150.0f : 150.0f)));
        store<F64>(arg1, 48, value8);
        goto done3;
    }
    store<U8>(arg1, 56, 1u);
    store<F64>(arg1, 48, value9);
    value8 = value9;
done3:;
    value2 = F32((value9 - value8));
    if (value10 & 4u) {
        value2 = value2 + -3000.0f;
        if (value2 < 0.0f) goto done2;
    }
    value2 = value2 / 150.0f;
    minimum = __builtin_wasm_min_f32(value2, 1.0f);
    value3 = U32(value2 < 0.0f) ? 0.0f : minimum;
    value8 = 1.0 - F64(value3);
    if (value8 != 1.0) {
        value8 = value8 * load<F64>(arg2, 168);
        minimum2 = __builtin_wasm_min_f64(value8, 1.0);
        value8 = U32(value8 < 0.0) ? 0.0 : minimum2;
        store<F64>(arg2, 168, value8);
        setopacity(load<U32>(arg2, 228), F32(value8));
        word0 = load<U8>(arg1, 13);
        goto done7;
    }
    word0 = value10;
done7:;
    if ((word0 & 8u)) goto done2;
    store<U8>(arg2, 48, 1u);
    value2 = load<F32>(arg2, 16);
    value4 = load<F32>(arg2, 0);
    value5 = value4 * 0.0f;
    value6 = load<F32>(arg2, 8);
    value7 = value6 * 0.0f;
    store<F32>(arg2, 16, (value2 + (value5 + value7)));
    value2 = value2 * 0.0f;
    value3 = value3 + 1.0f;
    store<F32>(arg2, 8, (value2 + (value5 + (value6 * value3))));
    store<F32>(arg2, 0, (value2 + ((value4 * value3) + value7)));
    value2 = load<F32>(arg2, 20);
    value4 = load<F32>(arg2, 4);
    value5 = value4 * 0.0f;
    value6 = load<F32>(arg2, 12);
    value7 = value6 * 0.0f;
    store<F32>(arg2, 20, (value2 + (value5 + value7)));
    value2 = value2 * 0.0f;
    store<F32>(arg2, 12, (value2 + (value5 + (value3 * value6))));
    store<F32>(arg2, 4, (value2 + ((value4 * value3) + value7)));
done2:;
}

// 原函式 2550
void recordwriters2550(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, real1;
    F32 real0;
    F64 value16 = 0, value17 = 0, value18 = 0, decimal1;
    F64 minimum;
    F64 time_ms;
    F64 maximum;
    F64 minimum2;
    frame = clientmem::pushframe(48);
    value3 = load<U32>(arg1, 0);
    value4 = load<U32>(value3, 96);
    if (value4) {
        if ((U32(load<U8>(value4, 12)) & 8u)) goto done3;
        if (U32(load<U8>(arg1, 12)) == 5u) goto done3;
        goto done2;
    }
    if (U32(load<U8>(arg1, 12)) != 5u) goto done2;
done3:;
    value4 = load<U32>(value3, 84);
    if (!value4) goto done2;
    value3 = load<U32>(value3, 76);
    if (!value3) goto done2;
    value17 = load<F64>(arg2, 168);
    store<U64>(frame, 40, load<U64>(arg2, 16));
    store<U64>(frame, 32, load<U64>(arg2, 8));
    store<U64>(frame, 24, load<U64>(arg2, 0));
    if (!load<U8>(value4, 352)) {
        mathusers452(value4);
    }
    value16 = load<F64>(value4, 360);
    value18 = load<F64>(value4, 368);
    store<U8>(arg2, 48, 1u);
    value8 = load<F32>(arg2, 20);
    value11 = value8 * 0.0f;
    value5 = load<F32>(arg2, 4);
    value6 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value11 + ((value5 * 0.0f) + value6)));
    value12 = load<F32>(arg2, 16);
    value9 = value12 * 0.0f;
    value10 = load<F32>(arg2, 0);
    value7 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (value9 + ((value10 * 0.0f) + value7)));
    store<F32>(arg2, 0, (value9 + (value10 + (value7 * 0.0f))));
    real1 = value8;
    value8 = F32(value16);
    value9 = F32(value18);
    store<F32>(arg2, 20, (real1 + ((value5 * value8) + (value6 * value9))));
    store<F32>(arg2, 16, (value12 + ((value10 * value8) + (value7 * value9))));
    store<F32>(arg2, 4, (value11 + (value5 + (value6 * 0.0f))));
    recordwriters2549(arg1, arg2);
    value5 = load<F32>(arg1, 80);
    store<U8>(arg2, 48, 1u);
    value6 = load<F32>(arg2, 20);
    value10 = load<F32>(arg2, 4);
    value7 = value10 * 0.0f;
    value8 = load<F32>(arg2, 12);
    value11 = value8 * 0.0f;
    store<F32>(arg2, 20, (value6 + (value7 + value11)));
    value12 = load<F32>(arg2, 16);
    value9 = load<F32>(arg2, 0);
    value13 = value9 * 0.0f;
    value14 = load<F32>(arg2, 8);
    value15 = value14 * 0.0f;
    store<F32>(arg2, 16, (value12 + (value13 + value15)));
    value6 = value6 * 0.0f;
    store<F32>(arg2, 12, (value6 + (value7 + (value5 * value8))));
    value7 = value12 * 0.0f;
    store<F32>(arg2, 8, (value7 + (value13 + (value5 * value14))));
    store<F32>(arg2, 4, (value6 + ((value10 * value5) + value11)));
    store<F32>(arg2, 0, (value7 + ((value9 * value5) + value15)));
    value16 = load<F64>(arg2, 168) * 0.2;
    minimum = __builtin_wasm_min_f64(value16, 1.0);
    value16 = U32(value16 < 0.0) ? 0.0 : minimum;
    store<F64>(arg2, 168, value16);
    setopacity(load<U32>(arg2, 228), F32(value16));
    store<U8>(frame, 14, 0u);
    store<U8>(frame, 18, 0u);
    store<U16>(frame, 16, 0u);
    store<U16>(frame, 12, 0u);
    setfillcolor(arg2, (frame + 12u));
    beginpath(load<U32>(arg2, 228));
    if (!load<U8>(value3, 32)) {
        real0 = load<F32>(value3, 16);
        goto done6;
    }
    time_ms = clockms();
    real0 = load<F32>(value3, 16);
    value5 = load<F32>(value3, 20);
    decimal1 = (time_ms - load<F64>(value3, 24)) / 120.0;
    maximum = __builtin_wasm_max_f64(decimal1, 0.0);
    real0 = F32((((F64((real0 - value5))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(value5)));
done6:;
    value5 = real0;
    value6 = load<F32>(value3, 92);
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, (value5 * value6), 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    store<U64>(arg2, 16, load<U64>(frame, 40));
    store<U64>(arg2, 8, load<U64>(frame, 32));
    store<U64>(arg2, 0, load<U64>(frame, 24));
    store<U8>(arg2, 48, 1u);
    minimum2 = __builtin_wasm_min_f64(value17, 1.0);
    value17 = U32(value17 < 0.0) ? 0.0 : minimum2;
    store<F64>(arg2, 168, value17);
    setopacity(load<U32>(arg2, 228), F32(value17));
done2:;
    clientmem::popframe(frame, 48);
}

// 原函式 2551
void recordwriters2551(U32 arg1, U32 arg2, F64 arg3, U32 arg4) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, word0, word1;
    F64 value8 = 0, value9 = 0, decimal0, decimal1, decimal2;
    F64 time_ms;
    F64 minimum;
    F64 decimal4;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, real0;
    F32 real1;
    frame = clientmem::pushframe(1328);
    store<U32>(frame, 1324, arg1);
    if (!(U32(load<U8>(6257740u, 0)) & 1u)) {
        indirect410(6257312u, 362495u);
        store<U8>(6257740u, 0, 1u);
    }
    if (!(U32(load<U8>(6258172u, 0)) & 1u)) {
        value5 = frame + 896u;
        browserhooks403(value5, 6257312u, 3.0f, 1u, 1u, 1.0f);
        value6 = frame + 32u;
        indirect410(value6, 420128u);
        value7 = frame + 464u;
        browserhooks403(value7, value6, 3.0f, 1u, 1u, 1.0f);
        owners563(6257744u, value5, value7);
        owners443(value7);
        owners443(value6);
        owners443(value5);
        store<U8>(6258172u, 0, 1u);
    }
    if (!(U32(load<U8>(6258184u, 0)) & 1u)) {
        owners1285(6258176u, 6257312u, 1u);
        store<U8>(6258184u, 0, 1u);
    }
    value6 = arg2 + 8u;
    value7 = arg4 & 255u;
repeat5:;
    time_ms = clockms();
    value8 = load<F64>(arg2, 56);
    decimal1 = value8;
    if (!U32(time_ms < decimal1)) {
        value9 = clockms() + -300.0;
        value8 = value8 + 20.0;
        store<F64>(arg2, 56, (U32(value8 < value9) ? value9 : value8));
        real0 = 0.0f;
        value5 = load<U32>(6258180u, 0);
        if (value5) {
            real1 = load<F32>(value5, 40);
            goto done7;
        }
        real1 = 0.0f;
    done7:;
        value10 = owners425(real0, real1);
        word0 = load<U32>(6258180u, 0);
        word0 = recordreaders739(word0, value10, (frame + 896u), (frame + 464u));
        value13 = load<F32>(frame, 900);
        real0 = value13;
        decimal4 = load<F64>(6257304u, 0);
        value10 = F32((value7 ? arg3 : decimal4));
        minimum = __builtin_wasm_min_f64(F64(value10), 1.0);
        value8 = U32(value10 < 0.0f) ? 0.0 : minimum;
        decimal2 = value8;
        if (real0 < (F32((((1.0 - decimal2) * 162.3300018310547) - (value8 + value8))))) goto repeat5;
        value14 = load<F32>(frame, 896);
        value12 = -load<F32>(frame, 468);
        value8 = F64(value12);
        decimal0 = value8 * value8;
        value11 = load<F32>(frame, 464);
        value8 = F64(value11);
        value10 = F32((__builtin_sqrt((decimal0 + (value8 * value8)))));
        if (value10 < 1.1920928955078125e-07f) {
            value11 = 0.0f;
            real0 = 1.0f;
            goto done8;
        }
        value11 = value11 / value10;
        real0 = value12 / value10;
    done8:;
        value12 = real0;
        value10 = owners425(0.5f, 1.5f);
        value5 = owners628(value6);
        store<U16>(value5, 8, 56095u);
        store<U8>(value5, 10, 222u);
        store<F32>(value5, 0, (value14 + load<F32>(value5, 0)));
        store<F32>(value5, 4, (value13 + load<F32>(value5, 4)));
        store<F32>(value5, 12, ((value10 * (value12 * 50.0f)) + (load<F32>(value5, 12) * 0.0f)));
        store<F32>(value5, 16, ((value10 * (value11 * 50.0f)) + (load<F32>(value5, 16) * 0.0f)));
        goto repeat5;
    }
    value8 = clockms();
    value9 = load<F64>(arg2, 48);
    store<F64>(arg2, 48, value8);
    paths614(arg2, arg1, (F32((value8 - value9))));
    store<U8>(frame, 14, 56u);
    store<U8>(frame, 26, 56u);
    store<U16>(frame, 24, 14088u);
    store<U16>(frame, 12, 14088u);
    setfillcolor(arg1, (frame + 12u));
    arg2 = owners382(6257312u);
    if (load<U32>(arg2, 0) != 4294967295u) {
        applytransform(arg1);
        word0 = load<U32>(arg1, 228);
        word1 = load<U32>(arg2, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6257700u, 0)));
    }
    store<U32>(frame, 900, (frame + 464u));
    store<U32>(frame, 896, (frame + 1324u));
    value10 = F32(load<F64>(6257304u, 0));
    word0 = frame + 896u;
    if (arg4 & 255u) {
        buffers2546((frame + 896u), value10, 419430400u);
        real1 = F32(arg3);
        goto done11;
    }
    real1 = value10;
done11:;
    buffers2546(word0, real1, 0u);
    store<U8>(frame, 10, 178u);
    store<U16>(frame, 16, 44825u);
    store<U8>(frame, 18, 178u);
    store<U16>(frame, 8, 44825u);
    setfillcolor(load<U32>(frame, 1324), (frame + 8u));
    arg1 = load<U32>(frame, 1324);
    arg2 = owners382(6257744u);
    if (load<U32>(arg2, 0) != 4294967295u) {
        applytransform(arg1);
        word0 = load<U32>(arg1, 228);
        word1 = load<U32>(arg2, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6258132u, 0)));
    }
    clientmem::popframe(frame, 1328);
}

// 原函式 2552
void recordwriters2552(U32 input) {
    U32 frame = 0;
    frame = clientmem::pushframe(32);
    store<U32>(frame, 12, 633u);
    store<U32>(frame, 8, 4429056u);
    store<U32>(frame, 24, (frame + 8u));
    store<U32>(input, 40, (input + 24u));
    store<U32>(input, 16, 0u);
    store<U64>(input, 8, 0ull);
    store<U64>(input, 0, 4417130516512768000ull);
    store<U32>(input, 28, 633u);
    store<U32>(input, 24, 4429056u);
    store<F64>(input, 48, clockms());
    store<F64>(input, 56, clockms());
    clientmem::popframe(frame, 32);
}

// 原函式 2564
U32 recordwriters2564(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, frame = 0, scratch11 = 0, value12 = 0;
    U32 value13 = 0, word0, word1;
    U64 value14 = 0, wide0, wide1;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(5721024u, 0);
    value2 = load<U32>(5721036u, 0);
    value4 = value2 & (input >> 7);
    value14 = load<U64>((value3 + value4), 0u);
    value14 = (value14 & ((value14 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value14) {
        do {
            value1 = value1 + 8u;
            value4 = (value1 + value4) & value2;
            value14 = load<U64>((value3 + value4), 0u);
            value14 = (value14 & ((value14 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide0 = value14;
        } while (!wide0);
    }
    value4 = ((U32(U64(__builtin_ctzg(value14, 64))) >> 3) + value4) & value2;
    value1 = load<U32>(5721040u, 0);
    if (value1) goto done4;
    value1 = 0u;
    if (U32(load<U8>((value3 + value4), 0u)) == 254u) goto done4;
    value2 = load<U32>(5721036u, 0);
    word0 = value2;
    if (!word0) {
        owners1614(1u);
        goto done5;
    }
    word0 = load<U32>(5721032u, 0);
    if (!(word0 <= U32(U32(value2 == 7u) ? 3u : ((value2 - (value2 >> 3)) >> 1)))) goto branch7;
    value2 = 0u;
    scratch11 = stackptr - 16u;
    word0 = 5721040u;
    value6 = load<U32>(5721024u, 0);
    value5 = load<U32>(5721036u, 0);
    value8 = value6 + value5;
    value12 = value8 + 1u;
    if (value12 != value6) {
        value1 = value6;
        value4 = value5 - 7u;
        value3 = ((value4 >> 3) + 1u) & 3u;
        if (value3) {
            do {
                value14 = load<U64>(value1, 0) & 9259542123273814144ull;
                store<U64>(value1, 0, (((value14 >> (7ull & 63)) + (value14 ^ 18446744073709551615ull)) & 18374403900871474942ull));
                value1 = value1 + 8u;
                ++value2;
                word1 = value2;
            } while (word1 != value3);
        }
        if (value4 <= 23u) goto done10;
        do {
            value14 = load<U64>(value1, 0) & 9259542123273814144ull;
            store<U64>(value1, 0, (((value14 >> (7ull & 63)) + (value14 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value14 = load<U64>(value1, 8) & 9259542123273814144ull;
            store<U64>(value1, 8, (((value14 >> (7ull & 63)) + (value14 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value14 = load<U64>(value1, 16) & 9259542123273814144ull;
            store<U64>(value1, 16, (((value14 >> (7ull & 63)) + (value14 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value14 = load<U64>(value1, 24) & 9259542123273814144ull;
            store<U64>(value1, 24, (((value14 >> (7ull & 63)) + (value14 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value1 = value1 + 32u;
            word1 = value1;
        } while (word1 != value12);
    }
    value14 = load<U64>(value6, 0);
    store<U8>(value8, 0, 255u);
    store<U64>(value8, 1, value14);
    if (!value5) {
        word1 = 0u;
        goto done8;
    done10:;
        value14 = load<U64>(value6, 0);
        store<U8>(value8, 0, 255u);
        store<U64>(value8, 1, value14);
    }
    value13 = value5 & 7u;
    value8 = load<U32>(5721028u, 0);
repeat15:;
    value12 = value6 + value7;
    if (U32(load<U8>(value12, 0)) != 254u) goto done16;
    value9 = value8 + (value7 * 12u);
    value14 = load<U64>(value9, 0);
    value1 = U32(value14);
    value2 = U32((value14 >> (32ull & 63)));
    word1 = value2;
    if (word1 < 4u) {
        value3 = value2;
        value4 = value3;
        word1 = value4;
        goto done17;
    }
    value4 = value2 - 4u;
    if (value4 & 4u) {
        value3 = value2;
        goto done19;
    }
    value3 = load<U32>(value1, 0) * 1540483477u;
    value3 = (((value3 >> 24) ^ value3) * 1540483477u) ^ (value2 * 1540483477u);
    value1 = value1 + 4u;
    value2 = value4;
done19:;
    if (value4 < 4u) goto done17;
    do {
        value4 = load<U32>(value1, 4) * 1540483477u;
        word1 = ((value4 >> 24) ^ value4) * 1540483477u;
        value4 = load<U32>(value1, 0) * 1540483477u;
        value3 = word1 ^ (((((value4 >> 24) ^ value4) * 1540483477u) ^ (value3 * 1540483477u)) * 1540483477u);
        value1 = value1 + 8u;
        value2 = value2 - 8u;
        value4 = value2;
        word1 = value4;
    } while (value2 > 3u);
done17:;
    switch ((value4 - 1u)) {
        case 0: goto done23;
        case 1: goto done24;
        case 2: goto done25;
        default: goto done22;
    }
done25:;
    value3 = (U32(load<U8>(value1, 2)) << 16) ^ value3;
done24:;
    value3 = (U32(load<U8>(value1, 1)) << 8) ^ value3;
done23:;
    value3 = (value3 ^ U32(load<U8>(value1, 0))) * 1540483477u;
done22:;
    value2 = ((value3 >> 13) ^ value3) * 1540483477u;
    value14 = (U64(((value2 >> 15) ^ value2))) * 3432918353ull;
    value4 = U32(((value14 >> (32ull & 63)) ^ value14));
    value3 = (value4 >> 7) & value5;
    value1 = value3;
    word1 = value1;
    value14 = load<U64>((value3 + value6), 0u);
    value14 = (value14 & ((value14 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value14) {
        value2 = 0u;
        value1 = value3;
        do {
            value2 = value2 + 8u;
            value1 = (value2 + value1) & value5;
            value14 = load<U64>((value6 + value1), 0u);
            value14 = (value14 & ((value14 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide1 = value14;
        } while (!wide1);
    }
    value1 = ((U32(U64(__builtin_ctzg(value14, 64))) >> 3) + value1) & value5;
    if ((((value1 - value3) ^ (value7 - value3)) & value5) <= 7u) {
        value2 = value4 & 127u;
        store<U8>(value12, 0, value2);
        store<U8>((((value5 & (value7 - 8u)) + value13) + value6), 1u, value2);
        goto done16;
    }
    value2 = value1 + value6;
    value3 = U32(load<U8>(value2, 0));
    word1 = value2;
    value2 = value4 & 127u;
    store<U8>(word1, 0, value2);
    store<U8>((((value5 & (value1 - 8u)) + value13) + value6), 1u, value2);
    if (value3 == 128u) {
        value2 = value8 + (value1 * 12u);
        store<U64>(value2, 0, load<U64>(value9, 0));
        store<U32>(value2, 8, load<U32>(value9, 8));
        store<U8>(value12, 0, 128u);
        store<U8>((((value5 & (value7 - 8u)) + value13) + value6), 1u, 128u);
        goto done16;
    }
    store<U32>(scratch11, 8, load<U32>(value9, 8));
    store<U64>(scratch11, 0, load<U64>(value9, 0));
    value2 = value8 + (value1 * 12u);
    store<U32>(value9, 8, load<U32>(value2, 8));
    store<U64>(value9, 0, load<U64>(value2, 0));
    store<U32>(value2, 8, load<U32>(scratch11, 8));
    store<U64>(value2, 0, load<U64>(scratch11, 0));
    --value7;
done16:;
    ++value7;
    word1 = value7;
    if (word1 != value5) goto repeat15;
    word1 = U32(value5 == 7u) ? 6u : (value5 - (value5 >> 3));
done8:;
    store<U32>(word0, 0, (word1 - load<U32>(5721032u, 0)));
    goto done5;
branch7:;
    owners1614(((value2 << 1) | 1u));
done5:;
    value4 = 0u;
    value2 = load<U32>(5721024u, 0);
    value3 = load<U32>(5721036u, 0);
    input = value3 & (input >> 7);
    value14 = load<U64>((value2 + input), 0u);
    value14 = (value14 & ((value14 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value14) {
        do {
            value4 = value4 + 8u;
            input = (value4 + input) & value3;
            value14 = load<U64>((value2 + input), 0u);
            value14 = (value14 & ((value14 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide0 = value14;
        } while (!wide0);
    }
    store<U32>(frame, 12, value4);
    store<U32>(frame, 8, (((U32(U64(__builtin_ctzg(value14, 64))) >> 3) + input) & value3));
    value4 = load<U32>(frame, 8);
    value1 = load<U32>(5721040u, 0);
    value3 = load<U32>(5721024u, 0);
done4:;
    store<U32>(5721032u, 0, (load<U32>(5721032u, 0) + 1u));
    store<U32>(5721040u, 0, U32(value1 - U32(U32(load<U8>((value3 + value4), 0u)) == 128u)));
    clientmem::popframe(frame, 16);
    return value4;
}

// 原函式 2577
void recordwriters2577(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, real0;
    U32 value13 = 0, word0;
    U64 value14 = 0, value15 = 0;
    if (!arg3) {
        store<U64>(arg1, 0, 0ull);
        store<U64>(arg1, 8, 0ull);
        return;
    }
    value14 = load<U64>(arg2, 0);
    value4 = __builtin_bit_cast(F32, (U32((value14 >> (32ull & 63)))));
    value15 = load<U64>(arg2, 8);
    value3 = __builtin_bit_cast(F32, (U32((value15 >> (32ull & 63)))));
    value13 = value3 < value4;
    real0 = value13 ? value4 : value3;
    value4 = value13 ? value3 : value4;
    value11 = real0 - value4;
    value3 = __builtin_bit_cast(F32, U32(value14));
    value9 = __builtin_bit_cast(F32, U32(value15));
    value13 = value3 > value9;
    real0 = value13 ? value3 : value9;
    value3 = value13 ? value9 : value3;
    value9 = real0 - value3;
    arg3 = arg2 + (arg3 * 24u);
    do {
        value10 = load<F32>(arg2, 20);
        value12 = value10 + 0.0f;
        value5 = load<F32>(arg2, 12);
        value6 = load<F32>(arg2, 4);
        value7 = U32(value4 > value6) ? value6 : value4;
        value8 = U32(value5 < value7) ? value5 : value7;
        value5 = value5 + 0.0f;
        value6 = value6 + 0.0f;
        value4 = value4 + value11;
        value4 = value7 + ((U32(value4 < value6) ? value6 : value4) - value7);
        value4 = value8 + ((U32(value4 < value5) ? value5 : value4) - value8);
        real0 = U32(value4 < value12) ? value12 : value4;
        value4 = U32(value8 > value10) ? value10 : value8;
        value11 = real0 - value4;
        value10 = load<F32>(arg2, 16);
        value12 = value10 + 0.0f;
        value5 = load<F32>(arg2, 8);
        value6 = load<F32>(arg2, 0);
        value7 = U32(value3 > value6) ? value6 : value3;
        value8 = U32(value5 < value7) ? value5 : value7;
        value5 = value5 + 0.0f;
        value6 = value6 + 0.0f;
        value3 = value3 + value9;
        value3 = value7 + ((U32(value3 < value6) ? value6 : value3) - value7);
        value3 = value8 + ((U32(value3 < value5) ? value5 : value3) - value8);
        real0 = U32(value3 < value12) ? value12 : value3;
        value3 = U32(value8 > value10) ? value10 : value8;
        value9 = real0 - value3;
        arg2 = arg2 + 24u;
        word0 = arg2;
    } while (word0 != arg3);
    store<F32>(arg1, 12, value11);
    store<F32>(arg1, 8, value9);
    store<F32>(arg1, 4, value4);
    store<F32>(arg1, 0, value3);
}

// 原函式 2582
U32 recordwriters2582(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, word0;
    F64 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, decimal0;
    F32 value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    frame = clientmem::pushframe(16);
    value6 = load<U32>(arg2, 0);
    if (!value6) goto done2;
    value3 = load<U32>(arg2, 8);
    value2 = (value3 + (value6 << 3)) - 8u;
    value15 = load<F32>(value2, 4);
    value16 = load<F32>(value2, 0);
    if (value6 == 1u) {
        value11 = F64(value15);
        value12 = F64(value16);
        goto done4;
    }
    value8 = value6 & 1u;
    value5 = value6 & 4294967294u;
    value2 = 0u;
    do {
        value7 = value2 << 3;
        value9 = value3 + value7;
        value13 = F64(load<F32>(value9, 0));
        value7 = value3 + (value7 | 8u);
        value17 = load<F32>(value7, 0);
        value12 = F64(value17);
        value18 = load<F32>(value7, 4);
        value11 = F64(value18);
        value14 = F64(load<F32>(value9, 4));
        value10 = ((value13 - value12) * (value11 + value14)) + (((F64(value16) - value13) * (value14 + F64(value15))) + value10);
        value15 = value18;
        value16 = value17;
        value2 = value2 + 2u;
        word0 = value2;
    } while (word0 != value5);
    if (value8) {
    done4:;
        value2 = value3 + (value5 << 3);
        decimal0 = value12 - F64(load<F32>(value2, 0));
        value10 = (decimal0 * (value11 + F64(load<F32>(value2, 4)))) + value10;
    }
    value8 = arg1 + 64u;
    value5 = 0u;
    if (value10 > 0.0) {
        value3 = 0u;
        do {
            value2 = load<U32>(arg2, 8);
            store<U32>(frame, 12, (load<U32>(arg1, 12) + value5));
            value2 = value2 + (value5 << 3);
            store<F32>(frame, 8, load<F32>(value2, 0));
            store<F32>(frame, 4, load<F32>(value2, 4));
            value2 = owners2517(value8, (frame + 12u), (frame + 8u), (frame + 4u));
            if (!value3) {
                store<U32>(value2, 24, value2);
                word0 = value2 + 28u;
                goto done10;
            }
            value7 = load<U32>(value3, 28);
            store<U32>(value2, 24, value3);
            store<U32>(value2, 28, value7);
            store<U32>(load<U32>(value3, 28), 24u, value2);
            word0 = value3 + 28u;
        done10:;
            store<U32>(word0, 0, value2);
            value3 = value2;
            ++value5;
            word0 = value5;
        } while (word0 != value6);
        goto done7;
    }
    value3 = value6;
    do {
        value2 = load<U32>(arg2, 8);
        --value3;
        store<U32>(frame, 12, (value3 + load<U32>(arg1, 12)));
        value2 = value2 + (value3 << 3);
        store<F32>(frame, 8, load<F32>(value2, 0));
        store<F32>(frame, 4, load<F32>(value2, 4));
        value2 = owners2517(value8, (frame + 12u), (frame + 8u), (frame + 4u));
        if (!value5) {
            store<U32>(value2, 24, value2);
            word0 = value2 + 28u;
            goto done13;
        }
        value7 = load<U32>(value5, 28);
        store<U32>(value2, 24, value5);
        store<U32>(value2, 28, value7);
        store<U32>(load<U32>(value5, 28), 24u, value2);
        word0 = value5 + 28u;
    done13:;
        store<U32>(word0, 0, value2);
        value5 = value2;
    } while (value3);
done7:;
    decimal0 = load<F64>(value2, 8);
    arg2 = load<U32>(value2, 28);
    if (decimal0 != load<F64>(arg2, 8)) goto done2;
    decimal0 = load<F64>(value2, 16);
    if (decimal0 != load<F64>(arg2, 16)) goto done2;
    store<U32>(arg2, 24, load<U32>(value2, 24));
    store<U32>(load<U32>(value2, 24), 28u, arg2);
    arg2 = load<U32>(value2, 36);
    if (arg2) {
        store<U32>(arg2, 40, load<U32>(value2, 40));
    }
    value3 = load<U32>(value2, 40);
    if (value3) {
        store<U32>(value3, 36, arg2);
    }
    value2 = load<U32>(value2, 28);
done2:;
    store<U32>(arg1, 12, (load<U32>(arg1, 12) + value6));
    clientmem::popframe(frame, 16);
    return value2;
}

// 原函式 2583
void recordwriters2583(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, frame = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, word0, word1;
    U64 value12 = 0, value13 = 0, wide0, wide1, wide2;
    frame = clientmem::pushframe(176);
    if (arg2 == arg3) {
        word0 = 0u;
        goto done9;
    }
    word0 = U32(load<U8>(arg2, 0)) == 45u;
done9:;
    value10 = word0;
    value5 = word0 + arg2;
    word0 = value5;
    if (word0 == arg3) goto done8;
    value4 = value5;
    do {
        if (U32(load<U8>(value4, 0)) != 48u) goto done10;
        ++value4;
        word0 = value4;
    } while (word0 != arg3);
    value4 = arg3;
done10:;
    if (arg3 == value4) goto done8;
    if (!(((U32(load<U8>(value4, 0)) - 48u) & 255u) < 10u)) {
        arg3 = value4;
    done8:;
        if (arg3 != value5) goto done6;
        store<U32>(arg1, 4, 28u);
        store<U32>(arg1, 0, arg2);
        goto done2;
    }
    arg2 = 20u;
    do {
        value5 = load<U8>(value4, 0);
        word0 = value5;
        if (((word0 - 48u) & 255u) >= 10u) {
            value12 = load<U64>(((frame + 16u) + (arg2 << 3)), 0u);
            goto done13;
        }
        --arg2;
        value12 = ((U64(value5) & 255ull) + 4294967248ull) & 4294967295ull;
        store<U64>(((frame + 16u) + (arg2 << 3)), 0u, value12);
        ++value4;
        word0 = value4;
        if (word0 == arg3) goto done13;
    } while (arg2);
done13:;
    if (S32(arg2) > 17) goto done15;
    value8 = (2u - arg2) & 3u;
    if (!value8) {
        value6 = 4610184u;
        word0 = arg2;
        goto done16;
    }
    value11 = (value8 << 3) + 8u;
    value5 = 0u;
    value6 = 4610184u;
    value9 = arg2;
    do {
        wide0 = load<U64>(value6, 0);
        ++value9;
        value12 = (wide0 * (load<U64>(((frame + 16u) + (value9 << 3)), 0u))) + value12;
        value6 = value6 + 8u;
        ++value5;
        word0 = value5;
    } while (word0 != value8);
    value6 = value11 + 4610176u;
    word0 = arg2 + value8;
done16:;
    value5 = word0;
    if ((arg2 - 15u) < 3u) goto done15;
    do {
        wide0 = load<U64>(value6, 16);
        value8 = frame + 16u;
        value9 = value8 + (value5 << 3);
        wide0 = wide0 * load<U64>(value9, 24);
        wide1 = load<U64>(value6, 0);
        wide1 = (wide1 * load<U64>(value9, 8)) + value12;
        wide2 = load<U64>(value6, 8);
        wide0 = wide0 + (wide1 + (wide2 * load<U64>(value9, 16)));
        wide1 = load<U64>(value6, 24);
        value5 = value5 + 4u;
        value12 = wide0 + (wide1 * (load<U64>(((value5 << 3) + value8), 0u)));
        value6 = value6 + 32u;
    } while (value5 != 18u);
done15:;
    wide1 = load<U64>(frame, 168);
    recordwriters587(frame, wide1, 0ull, (load<U64>((((0u - arg2) << 3) + 4610328u), 0u)), 0ull);
    value13 = load<U64>(frame, 0);
    value4 = value4 - U32(load<U64>(frame, 8) != 0ull);
    word1 = value4;
    if (arg3 != word1) {
        word0 = U32(((U32(load<U8>(value4, 0)) - 48u) & 255u) >= 10u) & U32(value13 <= (value12 ^ 18446744073709551615ull));
        if (word0) goto done20;
        do {
            if (((U32(load<U8>(value4, 0)) - 48u) & 255u) > 9u) {
                arg3 = value4;
                goto done3;
            }
            ++value4;
            word0 = value4;
        } while (word0 != arg3);
        goto done3;
    }
    if (value13 > (value12 ^ 18446744073709551615ull)) goto done3;
done20:;
    value12 = value12 + value13;
    if (value10) {
        if (value12 > 9223372036854775808ull) goto done24;
        arg3 = value4;
        goto done4;
    }
    if (S64(value12) < S64(0ull)) goto done24;
    arg3 = value4;
    goto done5;
done24:;
    store<U32>(arg1, 4, 68u);
    store<U32>(arg1, 0, value4);
    goto done2;
done6:;
    if (value10) goto done4;
done5:;
    store<U64>(arg4, 0, value12);
    store<U32>(arg1, 4, 0u);
    store<U32>(arg1, 0, arg3);
    goto done2;
done4:;
    store<U64>(arg4, 0, (0ull - value12));
    store<U32>(arg1, 4, 0u);
    store<U32>(arg1, 0, arg3);
    goto done2;
done3:;
    store<U32>(arg1, 4, 68u);
    store<U32>(arg1, 0, arg3);
done2:;
    clientmem::popframe(frame, 176);
}

// 原函式 2587
U32 recordwriters2587(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, frame = 0, value10 = 0, value11 = 0, word0, word1;
    U32 word2;
    U64 value12 = 0, wide0, wide1, wide2;
    F32 value13 = 0, value14 = 0;
    frame = clientmem::pushframe(16);
    value4 = load<U32>(arg1, 0);
    value5 = load<U32>(arg1, 12);
    value2 = value5 & (arg2 >> 7);
    value12 = load<U64>((value4 + value2), 0u);
    value12 = (value12 & ((value12 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value12) {
        do {
            value3 = value3 + 8u;
            value2 = (value3 + value2) & value5;
            value12 = load<U64>((value4 + value2), 0u);
            value12 = (value12 & ((value12 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide0 = value12;
        } while (!wide0);
    }
    value2 = ((U32(U64(__builtin_ctzg(value12, 64))) >> 3) + value2) & value5;
    value3 = load<U32>(arg1, 20);
    if (value3) goto done4;
    value3 = 0u;
    if (U32(load<U8>((value2 + value4), 0u)) == 254u) goto done4;
    value2 = load<U32>(arg1, 12);
    if (!value2) {
        owners2506(arg1, 1u);
        goto done5;
    }
    word0 = load<U32>(arg1, 8);
    if (word0 <= U32(U32(value2 == 7u) ? 3u : ((value2 - (value2 >> 3)) >> 1))) {
        value3 = load<U32>(arg1, 0);
        value5 = load<U32>(arg1, 12);
        value4 = value3 + value5;
        value6 = value4 + 1u;
        if (value6 == value3) goto done8;
        value2 = value3;
        value7 = value5 - 7u;
        value8 = ((value7 >> 3) + 1u) & 3u;
        if (value8) {
            value5 = 0u;
            do {
                value12 = load<U64>(value2, 0) & 9259542123273814144ull;
                store<U64>(value2, 0, (((value12 >> (7ull & 63)) + (value12 ^ 18446744073709551615ull)) & 18374403900871474942ull));
                value2 = value2 + 8u;
                ++value5;
                word0 = value5;
            } while (word0 != value8);
        }
        if (value7 < 24u) goto done8;
        do {
            value12 = load<U64>(value2, 0) & 9259542123273814144ull;
            store<U64>(value2, 0, (((value12 >> (7ull & 63)) + (value12 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value12 = load<U64>(value2, 8) & 9259542123273814144ull;
            store<U64>(value2, 8, (((value12 >> (7ull & 63)) + (value12 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value12 = load<U64>(value2, 16) & 9259542123273814144ull;
            store<U64>(value2, 16, (((value12 >> (7ull & 63)) + (value12 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value12 = load<U64>(value2, 24) & 9259542123273814144ull;
            store<U64>(value2, 24, (((value12 >> (7ull & 63)) + (value12 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value2 = value2 + 32u;
            word0 = value2;
        } while (word0 != value6);
    done8:;
        value12 = load<U64>(value3, 0);
        store<U8>(value4, 0, 255u);
        store<U64>(value4, 1, value12);
        word0 = arg1;
        value6 = load<U32>(arg1, 12);
        if (value6) {
            value4 = 0u;
            do {
                value7 = load<U32>(arg1, 0);
                value11 = value7 + value4;
                if (U32(load<U8>(value11, 0)) != 254u) goto done14;
                value8 = value4 << 4;
                word2 = value8 + load<U32>(arg1, 4);
                value13 = load<F32>(word2, 0);
                wide2 = U64(U32(__builtin_bit_cast(U32, value13))) * 3432918353ull;
                value12 = U32(value13 == 0.0f) ? 0ull : wide2;
                value10 = U32(((value12 >> (32ull & 63)) ^ value12));
                value3 = (value10 >> 7) & value6;
                value2 = value3;
                word1 = value2;
                value12 = load<U64>((value3 + value7), 0u);
                value12 = (value12 & ((value12 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                if (!value12) {
                    value5 = 0u;
                    value2 = value3;
                    do {
                        value5 = value5 + 8u;
                        value2 = (value5 + value2) & value6;
                        value12 = load<U64>((value7 + value2), 0u);
                        value12 = (value12 & ((value12 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                        wide1 = value12;
                    } while (!wide1);
                }
                value5 = ((U32(U64(__builtin_ctzg(value12, 64))) >> 3) + value2) & value6;
                word1 = value5;
                if ((((word1 - value3) ^ (value4 - value3)) & value6) <= 7u) {
                    value2 = value10 & 127u;
                    store<U8>(value11, 0, value2);
                    word1 = load<U32>(arg1, 0);
                    value3 = load<U32>(arg1, 12);
                    store<U8>((word1 + ((value3 & (value4 - 8u)) + (value3 & 7u))), 1u, value2);
                    goto done14;
                }
                value2 = value5 + value7;
                value6 = U32(load<U8>(value2, 0));
                word1 = value2;
                value2 = value10 & 127u;
                store<U8>(word1, 0, value2);
                word1 = load<U32>(arg1, 0);
                value3 = load<U32>(arg1, 12);
                store<U8>((word1 + ((value3 & (value5 - 8u)) + (value3 & 7u))), 1u, value2);
                value3 = load<U32>(arg1, 4);
                if (value6 == 128u) {
                    value2 = value3 + value8;
                    value13 = load<F32>(value2, 0);
                    value3 = value3 + (value5 << 4);
                    store<U32>(value3, 12, 0u);
                    store<U64>(value3, 4, 0ull);
                    store<F32>(value3, 0, value13);
                    store<U32>(value3, 4, load<U32>(value2, 4));
                    store<U32>(value3, 8, load<U32>(value2, 8));
                    store<U32>(value3, 12, load<U32>(value2, 12));
                    store<U32>(value2, 12, 0u);
                    store<U64>(value2, 4, 0ull);
                    store<U8>((load<U32>(arg1, 0) + value4), 0u, 128u);
                    word1 = load<U32>(arg1, 0);
                    value2 = load<U32>(arg1, 12);
                    store<U8>((word1 + ((value2 & (value4 - 8u)) + (value2 & 7u))), 1u, 128u);
                    goto done14;
                }
                value2 = value3 + value8;
                value12 = load<U64>(value2, 4);
                store<U64>(value2, 4, 0ull);
                value6 = load<U32>(value2, 12);
                store<U32>(value2, 12, 0u);
                value13 = load<F32>(value2, 0);
                value3 = load<U32>(arg1, 4);
                value5 = value5 << 4;
                value2 = value3 + value5;
                value14 = load<F32>(value2, 0);
                value3 = value3 + value8;
                store<U32>(value3, 12, 0u);
                store<U64>(value3, 4, 0ull);
                store<F32>(value3, 0, value14);
                store<U32>(value3, 4, load<U32>(value2, 4));
                store<U32>(value3, 8, load<U32>(value2, 8));
                store<U32>(value3, 12, load<U32>(value2, 12));
                store<U32>(value2, 12, 0u);
                store<U64>(value2, 4, 0ull);
                value2 = load<U32>(arg1, 4) + value5;
                store<U64>(value2, 4, value12);
                store<F32>(value2, 0, value13);
                store<U32>(value2, 12, value6);
                --value4;
            done14:;
                ++value4;
                word1 = value4;
                value6 = load<U32>(arg1, 12);
                word2 = value6;
            } while (word1 != word2);
            word1 = U32(value4 == 7u) ? 6u : (value4 - (value4 >> 3));
            goto done12;
        }
        word1 = 0u;
    done12:;
        store<U32>(word0, 20, (word1 - load<U32>(arg1, 8)));
        goto done5;
    }
    owners2506(arg1, ((value2 << 1) | 1u));
done5:;
    value4 = load<U32>(arg1, 0);
    probehashslot((frame + 8u), value4, load<U32>(arg1, 12), arg2);
    value2 = load<U32>(frame, 8);
    value3 = load<U32>(arg1, 20);
done4:;
    store<U32>(arg1, 8, (load<U32>(arg1, 8) + 1u));
    store<U32>(arg1, 20, U32(value3 - U32(U32(load<U8>((value2 + value4), 0u)) == 128u)));
    clientmem::popframe(frame, 16);
    return value2;
}

// 原函式 2609
void recordwriters2609(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F64 value9 = 0, value10 = 0;
    U32 word0, word1;
    arg1 = clientmem::pushframe(16);
    value9 = load<F64>(arg2, 168);
    value10 = value9 * 0.2;
    const F64 minimum = __builtin_wasm_min_f64(value10, 1.0);
    value10 = U32(value10 < 0.0) ? 0.0 : minimum;
    store<F64>(arg2, 168, value10);
    setopacity(load<U32>(arg2, 228), F32(value10));
    if (!(U32(load<U8>(6435380u, 0)) & 1u)) {
        indirect410(6434952u, 330856u);
        store<U8>(6435380u, 0, 1u);
    }
    store<U8>(arg2, 48, 1u);
    value3 = load<F32>(arg2, 16);
    value4 = load<F32>(arg2, 0);
    value5 = value4 * 0.0f;
    value6 = load<F32>(arg2, 8);
    value7 = value6 * 0.0f;
    value8 = value3 + (value5 + value7);
    value3 = value3 * 0.0f;
    value4 = value3 + ((value4 * 30.0f) + value7);
    value7 = value4 * 0.0f;
    value5 = value3 + (value5 + (value6 * 30.0f));
    value3 = value5 * 0.0f;
    value6 = value8 + (value7 + value3);
    value8 = value8 * 0.0f;
    value3 = value8 + ((value4 * 0.00390625f) + value3);
    value4 = value8 + (value7 + (value5 * 0.00390625f));
    value5 = value6 + ((value3 * -256.0f) + (value4 * -256.0f));
    value6 = value6 * 0.0f;
    value7 = value6 + (value3 + (value4 * 0.0f));
    value8 = value7 * 0.0f;
    value3 = value6 + ((value3 * 0.0f) + value4);
    store<F32>(arg2, 16, (value5 + (value8 + (value3 * 100.0f))));
    value4 = value5 * 0.0f;
    store<F32>(arg2, 8, (value4 + (value8 + value3)));
    store<F32>(arg2, 0, (value4 + (value7 + (value3 * 0.0f))));
    value3 = load<F32>(arg2, 20);
    value4 = load<F32>(arg2, 4);
    value5 = value4 * 0.0f;
    value6 = load<F32>(arg2, 12);
    value7 = value6 * 0.0f;
    value8 = value3 + (value5 + value7);
    value3 = value3 * 0.0f;
    value4 = value3 + ((value4 * 30.0f) + value7);
    value7 = value4 * 0.0f;
    value5 = value3 + (value5 + (value6 * 30.0f));
    value3 = value5 * 0.0f;
    value6 = value8 + (value7 + value3);
    value8 = value8 * 0.0f;
    value3 = value8 + ((value4 * 0.00390625f) + value3);
    value4 = value8 + (value7 + (value5 * 0.00390625f));
    value5 = value6 + ((value3 * -256.0f) + (value4 * -256.0f));
    value6 = value6 * 0.0f;
    value7 = value6 + (value3 + (value4 * 0.0f));
    value8 = value7 * 0.0f;
    value3 = value6 + ((value3 * 0.0f) + value4);
    store<F32>(arg2, 20, (value5 + (value8 + (value3 * 100.0f))));
    value4 = value5 * 0.0f;
    store<F32>(arg2, 12, (value4 + (value8 + value3)));
    store<F32>(arg2, 4, (value4 + (value7 + (value3 * 0.0f))));
    store<U8>(arg1, 6, 0u);
    store<U8>(arg1, 10, 0u);
    store<U16>(arg1, 8, 0u);
    store<U16>(arg1, 4, 0u);
    setfillcolor(arg2, (arg1 + 4u));
    arg3 = owners382(6434952u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6435340u, 0)));
    }
    const F64 minimum2 = __builtin_wasm_min_f64(value9, 1.0);
    value9 = U32(value9 < 0.0) ? 0.0 : minimum2;
    store<F64>(arg2, 168, value9);
    setopacity(load<U32>(arg2, 228), F32(value9));
    clientmem::popframe(arg1, 16);
}

// 原函式 2614
void recordwriters2614(U32 arg1, U32 arg2, U32 arg3) {
    store<U8>(arg1, 4, 1u);
    store<U32>(arg1, 0, 1091043328u);
}

// 原函式 2623
void recordwriters2623(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0;
    frame = clientmem::pushframe(16);
    store<U8>(frame, 6, 245u);
    store<U8>(frame, 10, 245u);
    store<U16>(frame, 8, 58178u);
    store<U16>(frame, 4, 58178u);
    mathusers1104((arg1 + 56u), arg2, arg3, (frame + 4u), 0u);
    clientmem::popframe(frame, 16);
}

// 原函式 2653
void recordwriters2653(U32 arg1, U32 arg2, U32 arg3) {
    store<U8>(arg1, 4, 1u);
    store<U32>(arg1, 0, 1096810496u);
}

// 原函式 2668
void recordwriters2668(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, real1;
    F32 real0, real2, real4;
    F64 value13 = 0, value14 = 0, decimal3;
    F64 minimum;
    U32 word0, word5;
    arg1 = clientmem::pushframe(48);
    if (!(U32(load<U8>(6444624u, 0)) & 1u)) {
        store<U8>(arg1, 6, 0u);
        store<U8>(arg1, 2, 0u);
        store<U8>(arg1, 18, 0u);
        store<U16>(arg1, 8, 0u);
        store<U8>(arg1, 10, 0u);
        store<U16>(arg1, 16, 0u);
        store<U16>(arg1, 4, 0u);
        store<U16>(arg1, 0, 0u);
        word0 = browserhooks402(6444576u, 418247u, 1u, 40.0f, (arg1 + 4u), 0.0f, arg1);
        store<U8>(6444624u, 0, 1u);
    }
    value13 = load<F64>(arg2, 168);
    value14 = value13 * 0.2;
    minimum = __builtin_wasm_min_f64(value14, 1.0);
    value14 = U32(value14 < 0.0) ? 0.0 : minimum;
    store<F64>(arg2, 168, value14);
    setopacity(load<U32>(arg2, 228), F32(value14));
    if (load<U8>(6444608u, 0)) goto done4;
    if (load<U8>(6444609u, 0)) goto done4;
    if (!load<U8>(6444610u, 0)) goto done3;
done4:;
    store<U8>(6444610u, 0, 0u);
    store<U16>(6444608u, 0, 0u);
    if (load<U8>(6444580u, 0)) {
        store<U8>(6444580u, 0, 0u);
    }
    if (!load<U8>(6444592u, 0)) goto done3;
    store<U8>(6444592u, 0, 0u);
done3:;
    value9 = paths389(6444576u);
    value10 = load<F32>(6444616u, 0);
    value3 = load<F32>(6444620u, 0);
    store<U64>(arg1, 40, load<U64>(arg2, 16));
    store<U64>(arg1, 32, load<U64>(arg2, 8));
    store<U64>(arg1, 24, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    value11 = load<F32>(arg2, 16);
    value4 = value11 * 0.0f;
    value7 = load<F32>(arg2, 0);
    value5 = load<F32>(arg2, 8);
    store<F32>(arg2, 0, (value4 + (value7 + (value5 * 0.0f))));
    store<F32>(arg2, 8, (value4 + (value5 + (value7 * 0.0f))));
    value12 = load<F32>(arg2, 20);
    value6 = value12 * 0.0f;
    value4 = load<F32>(arg2, 4);
    value8 = load<F32>(arg2, 12);
    store<F32>(arg2, 4, (value6 + (value4 + (value8 * 0.0f))));
    store<F32>(arg2, 12, (value6 + (value8 + (value4 * 0.0f))));
    real0 = value5;
    value5 = F32((((F64((F32((F64(value3) * -1.4))))) * 0.5) + 0.0));
    value6 = real0 * value5;
    word0 = arg2;
    real1 = value11;
    real2 = value7;
    decimal3 = 0.0;
    real4 = value9;
    value3 = value3 * value10;
    value3 = value3 + value3;
    if (__builtin_fabsf(value3) < 2147483648.0f) {
        word5 = __builtin_wasm_trunc_s_i32_f32(value3);
        goto done6;
    }
    word5 = 2147483648u;
done6:;
    value3 = F32((decimal3 - ((F64((real4 + (F32(S32((word5 << 1))))))) * 0.5)));
    store<F32>(word0, 16, (real1 + ((real2 * value3) + value6)));
    store<F32>(arg2, 20, (value12 + ((value4 * value3) + (value8 * value5))));
    paths401(6444576u, arg2);
    store<U64>(arg2, 16, load<U64>(arg1, 40));
    store<U64>(arg2, 8, load<U64>(arg1, 32));
    store<U64>(arg2, 0, load<U64>(arg1, 24));
    store<U8>(arg2, 48, 1u);
    const F64 minimum2 = __builtin_wasm_min_f64(value13, 1.0);
    value13 = U32(value13 < 0.0) ? 0.0 : minimum2;
    store<F64>(arg2, 168, value13);
    setopacity(load<U32>(arg2, 228), F32(value13));
    clientmem::popframe(arg1, 48);
}

// 原函式 2674
U32 recordwriters2674(U32 input) {
    store<U32>(input, 0, 4540320u);
    owners805((input + 56u));
    return input;
}

// 原函式 2685
void recordwriters2685(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 value15 = 0, real0, real1, real2;
    U32 value16 = 0, frame = 0, word0, word4;
    F64 decimal1;
    F64 time_ms;
    F64 maximum;
    frame = clientmem::pushframe(32);
    store<U64>(frame, 24, load<U64>(arg2, 16));
    store<U64>(frame, 16, load<U64>(arg2, 8));
    store<U64>(frame, 8, load<U64>(arg2, 0));
    if (!load<U8>(arg3, 12)) {
        value3 = load<F32>(arg2, 20);
        value4 = load<F32>(arg2, 12);
        value5 = load<F32>(arg2, 4);
        value8 = load<F32>(arg2, 16);
        value6 = load<F32>(arg2, 8);
        value10 = load<F32>(arg2, 0);
        goto done2;
    }
    value3 = load<F32>(arg2, 8);
    value4 = load<F32>(arg2, 0);
    if (U32(load<U8>(arg3, 15)) <= 1u) {
        value5 = load<F32>(arg2, 16);
        value8 = value5 + ((value4 * 0.0f) + (value3 * 0.0f));
        value5 = value5 * 0.0f;
        value6 = value5 + ((value4 * -0.8414709568023682f) + (value3 * 0.5403022766113281f));
        value10 = value5 + ((value4 * 0.5403022766113281f) + (value3 * 0.8414709568023682f));
        value4 = load<F32>(arg2, 20);
        value5 = load<F32>(arg2, 4);
        value7 = load<F32>(arg2, 12);
        value3 = value4 + ((value5 * 0.0f) + (value7 * 0.0f));
        value9 = value4 * 0.0f;
        value4 = value9 + ((value5 * -0.8414709568023682f) + (value7 * 0.5403022766113281f));
        value5 = value9 + ((value5 * 0.5403022766113281f) + (value7 * 0.8414709568023682f));
        goto done2;
    }
    value5 = load<F32>(arg2, 16);
    value8 = value5 + ((value4 * 0.0f) + (value3 * 0.0f));
    value5 = value5 * 0.0f;
    value6 = value5 + (value4 + (value3 * 6.123234e-17f));
    value10 = value5 + ((value4 * 6.123234e-17f) - value3);
    value3 = load<F32>(arg2, 20);
    value9 = value3 * 0.0f;
    value4 = load<F32>(arg2, 4);
    real1 = value4 * 6.123234e-17f;
    value7 = load<F32>(arg2, 12);
    value5 = value9 + (real1 - value7);
    value3 = value3 + ((value4 * 0.0f) + (value7 * 0.0f));
    value4 = value9 + (value4 + (value7 * 6.123234e-17f));
done2:;
    store<U8>(arg2, 48, 1u);
    value11 = value5 * 0.0f;
    value12 = value4 * 0.0f;
    value7 = value3 + (value11 + value12);
    store<F32>(arg2, 20, value7);
    value13 = value10 * 0.0f;
    value14 = value6 * 0.0f;
    value9 = value8 + (value13 + value14);
    store<F32>(arg2, 16, value9);
    value15 = value3 * 0.0f;
    value3 = value15 + (value11 + (value4 * 0.800000011920929f));
    store<F32>(arg2, 12, value3);
    value8 = value8 * 0.0f;
    value4 = value8 + (value13 + (value6 * 0.800000011920929f));
    store<F32>(arg2, 8, value4);
    value5 = value15 + ((value5 * 0.800000011920929f) + value12);
    store<F32>(arg2, 4, value5);
    value8 = value8 + ((value10 * 0.800000011920929f) + value14);
    store<F32>(arg2, 0, value8);
    value16 = load<U32>(arg3, 4);
    if (value16) {
        value16 = load<U32>(value16, 76);
        if (!load<U8>(value16, 32)) {
            value6 = load<F32>(value16, 16);
            goto done6;
        }
        time_ms = clockms();
        real0 = load<F32>(value16, 16);
        value3 = load<F32>(value16, 20);
        decimal1 = (time_ms - load<F64>(value16, 24)) / 120.0;
        maximum = __builtin_wasm_max_f64(decimal1, 0.0);
        value6 = F32((((F64((real0 - value3))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(value3)));
        value7 = load<F32>(arg2, 20);
        value3 = load<F32>(arg2, 12);
        value5 = load<F32>(arg2, 4);
        value9 = load<F32>(arg2, 16);
        value4 = load<F32>(arg2, 8);
        value8 = load<F32>(arg2, 0);
    done6:;
        store<U8>(arg2, 48, 1u);
        value10 = value5 * 0.0f;
        value11 = value3 * 0.0f;
        store<F32>(arg2, 20, (value7 + (value10 + value11)));
        value12 = value8 * 0.0f;
        value13 = value4 * 0.0f;
        store<F32>(arg2, 16, (value9 + (value12 + value13)));
        value7 = value7 * 0.0f;
        value6 = value6 / 11.0f;
        store<F32>(arg2, 12, (value7 + (value10 + (value6 * value3))));
        value3 = value9 * 0.0f;
        store<F32>(arg2, 8, (value3 + (value12 + (value6 * value4))));
        store<F32>(arg2, 4, (value7 + ((value5 * value6) + value11)));
        store<F32>(arg2, 0, (value3 + ((value8 * value6) + value13)));
        word0 = load<U32>(arg3, 4);
        goto done5;
    }
    word0 = 0u;
done5:;
    value16 = word0;
    value3 = load<F32>(arg3, 0);
    word4 = load<U8>(arg3, 13);
    real2 = word4 ? value3 : 0.0f;
    word4 = load<U8>(arg3, 12);
    worldlayers1101((arg1 + 56u), arg2, (word4 ? real2 : value3), value16);
    store<U64>(arg2, 16, load<U64>(frame, 24));
    store<U64>(arg2, 8, load<U64>(frame, 16));
    store<U64>(arg2, 0, load<U64>(frame, 8));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 32);
}

// 原函式 2697
void recordwriters2697(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, real2;
    U32 frame = 0, value14 = 0, value15 = 0, value16 = 0, word0, word1;
    F64 value17 = 0;
    frame = clientmem::pushframe(48);
    value5 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value3 = ((value5 * 0.18431372940540314f) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done2;
    }
    word0 = 0u;
done2:;
    value14 = word0;
    value3 = ((value5 * 0.8117647171020508f) + (F32((F64(U32(load<U8>(arg3, 9))) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done4;
    }
    word0 = 0u;
done4:;
    value15 = word0;
    value3 = ((value5 * 0.9686274528503418f) + (F32((F64(U32(load<U8>(arg3, 8))) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done6;
    }
    word0 = 0u;
done6:;
    value16 = word0;
    if (!(U32(load<U8>(6450688u, 0)) & 1u)) {
        store<U8>(6450688u, 0, 1u);
    }
    if (!(U32(load<U8>(6455024u, 0)) & 1u)) {
        store<U8>(6455024u, 0, 1u);
    }
    if (!(U32(load<U8>(6455456u, 0)) & 1u)) {
        mathusers1646(6455028u, 6u, 30.0);
        store<U8>(6455456u, 0, 1u);
    }
    if (!(U32(load<U8>(6455888u, 0)) & 1u)) {
        browserhooks403(6455460u, 6455028u, 6.0f, 1u, 1u, 1.0f);
        store<U8>(6455888u, 0, 1u);
    }
    store<U64>(frame, 40, load<U64>(arg2, 16));
    store<U64>(frame, 32, load<U64>(arg2, 8));
    store<U64>(frame, 24, load<U64>(arg2, 0));
    if (load<U8>(arg3, 12)) {
        store<U8>(arg2, 48, 1u);
        value3 = load<F32>(arg2, 16);
        value7 = load<F32>(arg2, 0);
        value4 = value7 * 0.0f;
        value6 = load<F32>(arg2, 8);
        value5 = value6 * 0.0f;
        value10 = value3 + (value4 + value5);
        store<F32>(arg2, 16, value10);
        value3 = value3 * 0.0f;
        value8 = value3 + (value4 + (value6 * 0.5f));
        store<F32>(arg2, 8, value8);
        value9 = value3 + ((value7 * 0.5f) + value5);
        store<F32>(arg2, 0, value9);
        value3 = load<F32>(arg2, 20);
        value7 = load<F32>(arg2, 4);
        value4 = value7 * 0.0f;
        value6 = load<F32>(arg2, 12);
        value5 = value6 * 0.0f;
        value11 = value3 + (value4 + value5);
        store<F32>(arg2, 20, value11);
        value3 = value3 * 0.0f;
        value4 = value3 + (value4 + (value6 * 0.5f));
        store<F32>(arg2, 12, value4);
        value6 = value3 + ((value7 * 0.5f) + value5);
        store<F32>(arg2, 4, value6);
        if (U32(load<U8>(arg3, 15)) > 1u) goto done12;
        store<F32>(arg2, 20, (value11 + ((value6 * 0.0f) + (value4 * 0.0f))));
        store<F32>(arg2, 16, (value10 + ((value9 * 0.0f) + (value8 * 0.0f))));
        value5 = value11 * 0.0f;
        store<F32>(arg2, 12, (value5 + ((value6 * -0.8414709568023682f) + (value4 * 0.5403022766113281f))));
        value3 = value10 * 0.0f;
        store<F32>(arg2, 8, (value3 + ((value9 * -0.8414709568023682f) + (value8 * 0.5403022766113281f))));
        store<F32>(arg2, 4, (value5 + ((value6 * 0.5403022766113281f) + (value4 * 0.8414709568023682f))));
        store<F32>(arg2, 0, (value3 + ((value9 * 0.5403022766113281f) + (value8 * 0.8414709568023682f))));
        goto done12;
    }
    arg1 = U32(load<U8>(arg1, 5));
    store<U8>(arg2, 48, 1u);
    value12 = load<F32>(arg2, 16);
    value8 = load<F32>(arg2, 0);
    value9 = value8 * 0.0f;
    value10 = load<F32>(arg2, 8);
    value11 = value10 * 0.0f;
    store<F32>(arg2, 16, (value12 + (value9 + value11)));
    value5 = load<F32>(arg2, 20);
    value7 = load<F32>(arg2, 4);
    value4 = value7 * 0.0f;
    value3 = load<F32>(arg2, 12);
    value6 = value3 * 0.0f;
    store<F32>(arg2, 20, (value5 + (value4 + value6)));
    value5 = value5 * 0.0f;
    real2 = value4;
    value4 = (F32(S32(U32(U32(U32(U32(arg1 < 8u) ? arg1 : 8u) * 30u) + 30u)))) / 30.0f;
    store<F32>(arg2, 12, (value5 + (real2 + (value3 * value4))));
    value3 = value12 * 0.0f;
    store<F32>(arg2, 8, (value3 + (value9 + (value10 * value4))));
    store<F32>(arg2, 4, (value5 + ((value7 * value4) + value6)));
    store<F32>(arg2, 0, (value3 + ((value8 * value4) + value11)));
done12:;
    store<U8>(frame, 6, value14);
    store<U8>(frame, 17, value15);
    store<U8>(frame, 16, value16);
    store<U8>(frame, 18, value14);
    store<U16>(frame, 4, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, (frame + 4u));
    arg1 = owners382(6455028u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6455416u, 0)));
    }
    word0 = frame;
    value17 = (__builtin_sqrt((F64(value14) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done15;
    }
    word1 = 0u;
done15:;
    arg1 = word1;
    store<U8>(word0, 2, word1);
    word0 = frame;
    value17 = (__builtin_sqrt((F64(value15) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done17;
    }
    word1 = 0u;
done17:;
    store<U8>(word0, 9, word1);
    word0 = frame;
    value17 = (__builtin_sqrt((F64(value16) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done19;
    }
    word1 = 0u;
done19:;
    store<U8>(word0, 8, word1);
    store<U8>(frame, 10, arg1);
    store<U16>(frame, 0, U32(load<U16>(frame, 8)));
    setfillcolor(arg2, frame);
    arg1 = owners382(6455460u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6455848u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(frame, 24));
    store<U64>(arg2, 16, load<U64>(frame, 40));
    store<U64>(arg2, 8, load<U64>(frame, 32));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 48);
}

// 原函式 2699
void recordwriters2699(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0;
    frame = clientmem::pushframe(16);
    store<U8>(frame, 6, 52u);
    store<U8>(frame, 10, 52u);
    store<U16>(frame, 8, 60395u);
    store<U16>(frame, 4, 60395u);
    mathusers1104((arg1 + 56u), arg2, arg3, (frame + 4u), 0u);
    clientmem::popframe(frame, 16);
}

// 原函式 2713
void recordwriters2713(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, real0;
    F32 real4;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, word0;
    U32 word1, word2;
    arg1 = clientmem::pushframe(960);
    store<U64>(arg1, 952, load<U64>(arg2, 16));
    store<U64>(arg1, 944, load<U64>(arg2, 8));
    store<U64>(arg1, 936, load<U64>(arg2, 0));
    value6 = load<F32>(arg2, 8);
    value4 = load<F32>(arg2, 0);
    if (!load<U8>(arg3, 12)) {
        value3 = load<F32>(arg2, 20);
        value10 = load<F32>(arg2, 12);
        value7 = load<F32>(arg2, 16);
        real0 = load<F32>(arg2, 4);
        goto done2;
    }
    value3 = load<F32>(arg2, 16);
    value5 = value4 * 0.0f;
    value8 = value6 * 0.0f;
    value7 = value3 + (value5 + value8);
    value3 = value3 * 0.0f;
    value6 = value3 + (value5 + (value6 * 0.800000011920929f));
    value4 = value3 + (value8 + (value4 * 0.800000011920929f));
    value5 = load<F32>(arg2, 20);
    value8 = load<F32>(arg2, 4);
    value11 = value8 * 0.0f;
    value9 = load<F32>(arg2, 12);
    value12 = value9 * 0.0f;
    value3 = value5 + (value11 + value12);
    value5 = value5 * 0.0f;
    value10 = value5 + (value11 + (value9 * 0.800000011920929f));
    real0 = value5 + ((value8 * 0.800000011920929f) + value12);
done2:;
    value9 = real0;
    value5 = value9 * 0.0f;
    value8 = value3 + (value5 + (value10 * 35.0f));
    store<F32>(arg2, 20, value8);
    value12 = value4 * 0.0f;
    value11 = value7 + (value12 + (value6 * 35.0f));
    store<F32>(arg2, 16, value11);
    value3 = value3 * 0.0f;
    value5 = value3 + (value5 + value10);
    store<F32>(arg2, 12, value5);
    value13 = value7 * 0.0f;
    value7 = value13 + (value12 + value6);
    store<F32>(arg2, 8, value7);
    value10 = value3 + (value9 + (value10 * 0.0f));
    store<F32>(arg2, 4, value10);
    value6 = value13 + (value4 + (value6 * 0.0f));
    store<F32>(arg2, 0, value6);
    if (!load<U8>(arg3, 12)) {
        value9 = value8;
        value4 = value5;
        value12 = value11;
        value3 = value7;
        goto done4;
    }
    value4 = value10 * 0.0f;
    value9 = value8 + (value4 + (value5 * 5.0f));
    value3 = value6 * 0.0f;
    value12 = value11 + (value3 + (value7 * 5.0f));
    value8 = value8 * 0.0f;
    value4 = value8 + (value4 + value5);
    value11 = value11 * 0.0f;
    value3 = value11 + (value3 + value7);
    value10 = value8 + (value10 + (value5 * 0.0f));
    value6 = value11 + (value6 + (value7 * 0.0f));
done4:;
    store<U8>(arg2, 48, 1u);
    store<F32>(arg2, 20, (value9 + ((value10 * 0.0f) + (value4 * 0.0f))));
    store<F32>(arg2, 16, (value12 + ((value6 * 0.0f) + (value3 * 0.0f))));
    value5 = value9 * 0.0f;
    store<F32>(arg2, 12, (value5 + (value10 + (value4 * 6.123234e-17f))));
    value7 = value12 * 0.0f;
    store<F32>(arg2, 8, (value7 + (value6 + (value3 * 6.123234e-17f))));
    store<F32>(arg2, 4, (value5 + ((value10 * 6.123234e-17f) - value4)));
    store<F32>(arg2, 0, (value7 + ((value6 * 6.123234e-17f) - value3)));
    value15 = 4294967295u;
    value16 = U32(load<U8>(arg3, 9));
    value17 = U32(load<U8>(arg3, 8));
    word0 = arg1;
    word1 = 4294967295u;
    value4 = (1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)))) * 0.06666667014360428f;
    value3 = (value4 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word2 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done6;
    }
    word2 = 0u;
done6:;
    value14 = load<U8>(arg3, 40);
    arg3 = value14 ? word1 : word2;
    store<U8>(word0, 14, arg3);
    word0 = arg1;
    word1 = 4294967295u;
    value3 = (value4 + (F32((F64(value16) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word2 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done8;
    }
    word2 = 0u;
done8:;
    value18 = value14 ? word1 : word2;
    store<U8>(word0, 929, value18);
    word0 = arg1;
    word1 = 4294967295u;
    value4 = (value4 + (F32((F64(value17) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word2 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done10;
    }
    word2 = 0u;
done10:;
    value17 = value14 ? word1 : word2;
    store<U8>(word0, 928, value17);
    store<U8>(arg1, 930, arg3);
    store<U16>(arg1, 12, U32(load<U16>(arg1, 928)));
    setfillcolor(arg2, (arg1 + 12u));
    do {
        store<U64>(arg1, 920, load<U64>(arg2, 16));
        store<U64>(arg1, 912, load<U64>(arg2, 8));
        store<U64>(arg1, 904, load<U64>(arg2, 0));
        store<U8>(arg2, 48, 1u);
        value4 = load<F32>(arg2, 16);
        value3 = load<F32>(arg2, 0);
        value5 = value3 * 0.0f;
        value7 = load<F32>(arg2, 8);
        value8 = value7 * 0.0f;
        value11 = value4 + (value5 + value8);
        value9 = value11 * 0.0f;
        value12 = value4 * 0.0f;
        value4 = value12 + (value3 + value8);
        real4 = value5;
        value5 = F32(S32(value15));
        value3 = value12 + (real4 + (value7 * value5));
        store<F32>(arg2, 0, (value9 + (value4 + (value3 * 0.0f))));
        store<F32>(arg2, 8, (value9 + ((value4 * 0.0f) + value3)));
        store<F32>(arg2, 16, (value11 + ((value4 * 25.0f) + (value3 * 5.0f))));
        value4 = load<F32>(arg2, 20);
        value3 = load<F32>(arg2, 4);
        value7 = value3 * 0.0f;
        value8 = load<F32>(arg2, 12);
        value11 = value8 * 0.0f;
        value9 = value4 + (value7 + value11);
        value12 = value9 * 0.0f;
        value6 = value4 * 0.0f;
        value4 = value6 + (value3 + value11);
        value3 = value6 + (value7 + (value8 * value5));
        store<F32>(arg2, 4, (value12 + (value4 + (value3 * 0.0f))));
        store<F32>(arg2, 12, (value12 + ((value4 * 0.0f) + value3)));
        store<F32>(arg2, 20, (value9 + ((value4 * 25.0f) + (value3 * 5.0f))));
        if (!(U32(load<U8>(6459032u, 0)) & 1u)) {
            indirect410(6458604u, 413836u);
            store<U8>(6459032u, 0, 1u);
        }
        if (!(U32(load<U8>(6459464u, 0)) & 1u)) {
            value14 = arg1 + 40u;
            browserhooks403(value14, 6458604u, 3.0f, 1u, 1u, 1.0f);
            value16 = arg1 + 472u;
            owners563(value16, 6458604u, value14);
            owners629(6459036u, value16);
            owners443(value16);
            owners443(value14);
            store<U8>(6459464u, 0, 1u);
        }
        value14 = owners382(6459036u);
        if (load<U32>(value14, 0) != 4294967295u) {
            applytransform(arg2);
            word0 = load<U32>(arg2, 228);
            word1 = load<U32>(value14, 0);
            fillstoredpath(word0, word1, U32(!load<U8>(6459424u, 0)));
        }
        store<U8>(arg1, 10, 0u);
        store<U8>(arg1, 34, 0u);
        store<U16>(arg1, 32, 207u);
        store<U16>(arg1, 8, 207u);
        setfillcolor(arg2, (arg1 + 8u));
        beginpath(load<U32>(arg2, 228));
        applytransform(arg2);
        arcpath(load<U32>(arg2, 228), 33.0f, 14.0f, 3.0f, 0.0f, 6.2831854820251465f, 0u);
        fillpath(load<U32>(arg2, 228));
        store<U8>(arg1, 6, 0u);
        store<U8>(arg1, 26, 0u);
        store<U16>(arg1, 24, 255u);
        store<U16>(arg1, 4, 255u);
        setfillcolor(arg2, (arg1 + 4u));
        beginpath(load<U32>(arg2, 228));
        applytransform(arg2);
        arcpath(load<U32>(arg2, 228), 33.0f, 14.0f, 2.0f, 0.0f, 6.2831854820251465f, 0u);
        fillpath(load<U32>(arg2, 228));
        store<U8>(arg1, 2, arg3);
        store<U8>(arg1, 17, value18);
        store<U8>(arg1, 16, value17);
        store<U8>(arg1, 18, arg3);
        store<U16>(arg1, 0, U32(load<U16>(arg1, 16)));
        setfillcolor(arg2, arg1);
        store<U64>(arg2, 16, load<U64>(arg1, 920));
        store<U64>(arg2, 8, load<U64>(arg1, 912));
        store<U64>(arg2, 0, load<U64>(arg1, 904));
        store<U8>(arg2, 48, 1u);
        value14 = U32(S32(value15) < 0);
        value15 = value15 + 2u;
    } while (value14);
    store<U64>(arg2, 0, load<U64>(arg1, 936));
    store<U64>(arg2, 16, load<U64>(arg1, 952));
    store<U64>(arg2, 8, load<U64>(arg1, 944));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(arg1, 960);
}

// 原函式 2722
void recordwriters2722(U32 input) {
    store<U8>(6462788u, 0, 0u);
    store<U8>(6462840u, 0, 0u);
    store<U8>(6462736u, 0, 0u);
    store<U8>(6462684u, 0, 0u);
    store<U8>(6462632u, 0, 0u);
    store<U8>(6462580u, 0, 0u);
    store<U8>(6462528u, 0, 0u);
}

// 原函式 2733
void recordwriters2733(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0;
    F64 value12 = 0, value13 = 0;
    F64 minimum;
    F64 minimum2;
    U32 word0, word1;
    arg1 = clientmem::pushframe(96);
    store<U64>(arg1, 88, load<U64>(arg2, 16));
    store<U64>(arg1, 80, load<U64>(arg2, 8));
    store<U64>(arg1, 72, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    value6 = load<F32>(arg2, 16);
    value7 = value6 * 0.0f;
    value3 = load<F32>(arg2, 0);
    value5 = load<F32>(arg2, 8);
    value4 = value5 * 0.0f;
    value8 = value7 + ((value3 * 0.5f) + value4);
    store<F32>(arg2, 0, value8);
    value3 = value3 * 0.0f;
    value7 = value7 + (value3 + (value5 * 0.5f));
    store<F32>(arg2, 8, value7);
    value5 = value6 + (value3 + value4);
    store<F32>(arg2, 16, value5);
    value4 = load<F32>(arg2, 20);
    value3 = value4 * 0.0f;
    value9 = load<F32>(arg2, 4);
    value10 = load<F32>(arg2, 12);
    value11 = value10 * 0.0f;
    value6 = value3 + ((value9 * 0.5f) + value11);
    store<F32>(arg2, 4, value6);
    value9 = value9 * 0.0f;
    value3 = value3 + (value9 + (value10 * 0.5f));
    store<F32>(arg2, 12, value3);
    value4 = value4 + (value9 + value11);
    store<F32>(arg2, 20, value4);
    if (load<U8>(arg3, 12)) {
        value12 = load<F64>(arg2, 168);
        value13 = value12 * 0.2;
        minimum = __builtin_wasm_min_f64(value13, 1.0);
        value13 = U32(value13 < 0.0) ? 0.0 : minimum;
        store<F64>(arg2, 168, value13);
        setopacity(load<U32>(arg2, 228), F32(value13));
        beginpath(load<U32>(arg2, 228));
        store<U8>(arg1, 30, 0u);
        store<U8>(arg1, 66, 0u);
        store<U16>(arg1, 64, 0u);
        store<U16>(arg1, 28, 0u);
        setfillcolor(arg2, (arg1 + 28u));
        applytransform(arg2);
        arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 30.0f, 0.0f, 6.2831854820251465f, 0u);
        fillpath(load<U32>(arg2, 228));
        minimum2 = __builtin_wasm_min_f64(value12, 1.0);
        value12 = U32(value12 < 0.0) ? 0.0 : minimum2;
        store<F64>(arg2, 168, value12);
        setopacity(load<U32>(arg2, 228), F32(value12));
        value4 = load<F32>(arg2, 20);
        value3 = load<F32>(arg2, 12);
        value6 = load<F32>(arg2, 4);
        value5 = load<F32>(arg2, 16);
        value7 = load<F32>(arg2, 8);
        value8 = load<F32>(arg2, 0);
    }
    store<U8>(arg2, 48, 1u);
    store<F32>(arg2, 20, (value4 + ((value6 * -55.0f) + (value3 * -55.0f))));
    store<F32>(arg2, 16, (value5 + ((value8 * -55.0f) + (value7 * -55.0f))));
    value4 = value4 * 0.0f;
    store<F32>(arg2, 12, (value4 + ((value6 * 0.0f) + value3)));
    value5 = value5 * 0.0f;
    store<F32>(arg2, 8, (value5 + ((value8 * 0.0f) + value7)));
    store<F32>(arg2, 4, (value4 + (value6 + (value3 * 0.0f))));
    store<F32>(arg2, 0, (value5 + (value8 + (value7 * 0.0f))));
    if (!(U32(load<U8>(6463348u, 0)) & 1u)) {
        indirect410(6462920u, 403674u);
        store<U8>(6463348u, 0, 1u);
    }
    if (!(U32(load<U8>(6463780u, 0)) & 1u)) {
        browserhooks403(6463352u, 6462920u, 1.0f, 1u, 1u, 1.0f);
        store<U8>(6463780u, 0, 1u);
    }
    store<U8>(arg1, 26, 161u);
    store<U8>(arg1, 58, 161u);
    store<U16>(arg1, 56, 56037u);
    store<U16>(arg1, 24, 56037u);
    setfillcolor(arg2, (arg1 + 24u));
    arg3 = owners382(6462920u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6463308u, 0)));
    }
    store<U8>(arg1, 22, 129u);
    store<U8>(arg1, 50, 129u);
    store<U16>(arg1, 48, 44727u);
    store<U16>(arg1, 20, 44727u);
    setfillcolor(arg2, (arg1 + 20u));
    arg3 = owners382(6463352u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6463740u, 0)));
    }
    if (!(U32(load<U8>(6464212u, 0)) & 1u)) {
        indirect410(6463784u, 410172u);
        store<U8>(6464212u, 0, 1u);
    }
    if (!(U32(load<U8>(6464644u, 0)) & 1u)) {
        browserhooks403(6464216u, 6463784u, 1.0f, 1u, 1u, 1.0f);
        store<U8>(6464644u, 0, 1u);
    }
    store<U8>(arg1, 18, 161u);
    store<U8>(arg1, 42, 161u);
    store<U16>(arg1, 40, 56037u);
    store<U16>(arg1, 16, 56037u);
    setfillcolor(arg2, (arg1 + 16u));
    arg3 = owners382(6463784u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6464172u, 0)));
    }
    store<U8>(arg1, 14, 129u);
    store<U8>(arg1, 34, 129u);
    store<U16>(arg1, 32, 44727u);
    store<U16>(arg1, 12, 44727u);
    setfillcolor(arg2, (arg1 + 12u));
    arg3 = owners382(6464216u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6464604u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(arg1, 72));
    store<U64>(arg2, 16, load<U64>(arg1, 88));
    store<U64>(arg2, 8, load<U64>(arg1, 80));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(arg1, 96);
}

// 原函式 2748
void recordwriters2748(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0;
    F64 value12 = 0, value13 = 0;
    F64 minimum;
    F64 minimum2;
    U32 word0, word1;
    arg1 = clientmem::pushframe(576);
    store<U8>(arg2, 48, 1u);
    value3 = load<F32>(arg2, 16);
    value9 = load<F32>(arg2, 0);
    value5 = value9 * 0.0f;
    value4 = load<F32>(arg2, 8);
    value6 = value4 * 0.0f;
    value10 = value3 + (value5 + value6);
    store<F32>(arg2, 16, value10);
    value3 = value3 * 0.0f;
    value7 = value3 + (value5 + (value4 * 0.5f));
    store<F32>(arg2, 8, value7);
    value8 = value3 + ((value9 * 0.5f) + value6);
    store<F32>(arg2, 0, value8);
    value3 = load<F32>(arg2, 20);
    value9 = load<F32>(arg2, 4);
    value5 = value9 * 0.0f;
    value4 = load<F32>(arg2, 12);
    value6 = value4 * 0.0f;
    value11 = value3 + (value5 + value6);
    store<F32>(arg2, 20, value11);
    value3 = value3 * 0.0f;
    value5 = value3 + (value5 + (value4 * 0.5f));
    store<F32>(arg2, 12, value5);
    value4 = value3 + ((value9 * 0.5f) + value6);
    store<F32>(arg2, 4, value4);
    if (load<U8>(arg3, 12)) {
        value13 = load<F64>(arg2, 168);
        value12 = value13 * 0.2;
        minimum = __builtin_wasm_min_f64(value12, 1.0);
        value12 = U32(value12 < 0.0) ? 0.0 : minimum;
        store<F64>(arg2, 168, value12);
        setopacity(load<U32>(arg2, 228), F32(value12));
        beginpath(load<U32>(arg2, 228));
        store<U8>(arg1, 54, 0u);
        store<U8>(arg1, 570, 0u);
        store<U16>(arg1, 568, 0u);
        store<U16>(arg1, 52, 0u);
        setfillcolor(arg2, (arg1 + 52u));
        applytransform(arg2);
        arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 30.0f, 0.0f, 6.2831854820251465f, 0u);
        fillpath(load<U32>(arg2, 228));
        minimum2 = __builtin_wasm_min_f64(value13, 1.0);
        value12 = U32(value13 < 0.0) ? 0.0 : minimum2;
        store<F64>(arg2, 168, value12);
        setopacity(load<U32>(arg2, 228), F32(value12));
        value11 = load<F32>(arg2, 20);
        value5 = load<F32>(arg2, 12);
        value10 = load<F32>(arg2, 16);
        value8 = load<F32>(arg2, 0);
        value7 = load<F32>(arg2, 8);
        value4 = load<F32>(arg2, 4);
    }
    store<U8>(arg2, 48, 1u);
    store<F32>(arg2, 20, (value11 + ((value4 * -55.0f) + (value5 * -55.0f))));
    store<F32>(arg2, 16, (value10 + ((value8 * -55.0f) + (value7 * -55.0f))));
    value6 = value11 * 0.0f;
    store<F32>(arg2, 12, (value6 + ((value4 * 0.0f) + value5)));
    value3 = value10 * 0.0f;
    store<F32>(arg2, 8, (value3 + ((value8 * 0.0f) + value7)));
    store<F32>(arg2, 4, (value6 + (value4 + (value5 * 0.0f))));
    store<F32>(arg2, 0, (value3 + (value8 + (value7 * 0.0f))));
    if (!(U32(load<U8>(6465092u, 0)) & 1u)) {
        indirect410(6464664u, 318502u);
        store<U8>(6465092u, 0, 1u);
    }
    store<U8>(arg1, 50, 177u);
    store<U8>(arg1, 562, 177u);
    store<U16>(arg1, 560, 14639u);
    store<U16>(arg1, 48, 14639u);
    setfillcolor(arg2, (arg1 + 48u));
    arg3 = owners382(6464664u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6465052u, 0)));
    }
    if (!(U32(load<U8>(6465524u, 0)) & 1u)) {
        indirect410(6465096u, 402600u);
        store<U8>(6465524u, 0, 1u);
    }
    store<U8>(arg1, 46, 6u);
    store<U8>(arg1, 554, 6u);
    store<U16>(arg1, 552, 56575u);
    store<U16>(arg1, 44, 56575u);
    setfillcolor(arg2, (arg1 + 44u));
    arg3 = owners382(6465096u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6465484u, 0)));
    }
    if (!(U32(load<U8>(6465956u, 0)) & 1u)) {
        arg3 = arg1 + 120u;
        indirect410(arg3, 420862u);
        browserhooks403(6465528u, arg3, 2.0f, 1u, 1u, 1.0f);
        owners443(arg3);
        store<U8>(6465956u, 0, 1u);
    }
    store<U8>(arg1, 42, 142u);
    store<U8>(arg1, 114, 142u);
    store<U16>(arg1, 112, 11814u);
    store<U16>(arg1, 40, 11814u);
    setfillcolor(arg2, (arg1 + 40u));
    arg3 = owners382(6465528u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6465916u, 0)));
    }
    if (!(U32(load<U8>(6466388u, 0)) & 1u)) {
        arg3 = arg1 + 120u;
        indirect410(arg3, 419310u);
        browserhooks403(6465960u, arg3, 2.0f, 1u, 1u, 1.0f);
        owners443(arg3);
        store<U8>(6466388u, 0, 1u);
    }
    store<U8>(arg1, 38, 142u);
    store<U8>(arg1, 106, 142u);
    store<U16>(arg1, 104, 11814u);
    store<U16>(arg1, 36, 11814u);
    setfillcolor(arg2, (arg1 + 36u));
    arg3 = owners382(6465960u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6466348u, 0)));
    }
    if (!(U32(load<U8>(6466820u, 0)) & 1u)) {
        indirect410(6466392u, 310622u);
        store<U8>(6466820u, 0, 1u);
    }
    if (!(U32(load<U8>(6467252u, 0)) & 1u)) {
        browserhooks403(6466824u, 6466392u, 2.0f, 1u, 1u, 1.0f);
        store<U8>(6467252u, 0, 1u);
    }
    store<U8>(arg1, 34, 6u);
    store<U8>(arg1, 98, 6u);
    store<U16>(arg1, 96, 56575u);
    store<U16>(arg1, 32, 56575u);
    setfillcolor(arg2, (arg1 + 32u));
    arg3 = owners382(6466392u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6466780u, 0)));
    }
    store<U8>(arg1, 30, 5u);
    store<U8>(arg1, 90, 5u);
    store<U16>(arg1, 88, 45260u);
    store<U16>(arg1, 28, 45260u);
    setfillcolor(arg2, (arg1 + 28u));
    arg3 = owners382(6466824u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6467212u, 0)));
    }
    if (!(U32(load<U8>(6467684u, 0)) & 1u)) {
        indirect410(6467256u, 311808u);
        store<U8>(6467684u, 0, 1u);
    }
    if (!(U32(load<U8>(6468116u, 0)) & 1u)) {
        browserhooks403(6467688u, 6467256u, 2.0f, 1u, 1u, 1.0f);
        store<U8>(6468116u, 0, 1u);
    }
    store<U8>(arg1, 26, 6u);
    store<U8>(arg1, 82, 6u);
    store<U16>(arg1, 80, 56575u);
    store<U16>(arg1, 24, 56575u);
    setfillcolor(arg2, (arg1 + 24u));
    arg3 = owners382(6467256u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6467644u, 0)));
    }
    store<U8>(arg1, 22, 5u);
    store<U8>(arg1, 74, 5u);
    store<U16>(arg1, 72, 45260u);
    store<U16>(arg1, 20, 45260u);
    setfillcolor(arg2, (arg1 + 20u));
    arg3 = owners382(6467688u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6468076u, 0)));
    }
    if (!(U32(load<U8>(6468548u, 0)) & 1u)) {
        arg3 = arg1 + 120u;
        indirect410(arg3, 322862u);
        browserhooks403(6468120u, arg3, 2.0f, 1u, 1u, 1.0f);
        owners443(arg3);
        store<U8>(6468548u, 0, 1u);
    }
    store<U8>(arg1, 18, 5u);
    store<U8>(arg1, 66, 5u);
    store<U16>(arg1, 64, 45260u);
    store<U16>(arg1, 16, 45260u);
    setfillcolor(arg2, (arg1 + 16u));
    arg3 = owners382(6468120u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6468508u, 0)));
    }
    if (!(U32(load<U8>(6468980u, 0)) & 1u)) {
        arg3 = arg1 + 120u;
        indirect410(arg3, 418800u);
        browserhooks403(6468552u, arg3, 2.0f, 1u, 1u, 1.0f);
        owners443(arg3);
        store<U8>(6468980u, 0, 1u);
    }
    store<U8>(arg1, 14, 5u);
    store<U8>(arg1, 58, 5u);
    store<U16>(arg1, 56, 45260u);
    store<U16>(arg1, 12, 45260u);
    setfillcolor(arg2, (arg1 + 12u));
    arg3 = owners382(6468552u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6468940u, 0)));
    }
    clientmem::popframe(arg1, 576);
}

// 原函式 2764
void recordwriters2764(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word1;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F64 value12 = 0;
    frame = clientmem::pushframe(48);
    store<U64>(frame, 40, load<U64>(arg2, 16));
    store<U64>(frame, 32, load<U64>(arg2, 8));
    store<U64>(frame, 24, load<U64>(arg2, 0));
    value6 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value7 = (value6 + (F32((F64(U32(load<U8>(arg3, 8))) / 255.0)))) * 255.0f;
    if (U32(value7 < 4294967296.0f) & U32(value7 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value7);
        goto done2;
    }
    word0 = 0u;
done2:;
    value5 = word0;
    value6 = value6 * 0.20000000298023224f;
    value7 = (value6 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value7 < 4294967296.0f) & U32(value7 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value7);
        goto done4;
    }
    word0 = 0u;
done4:;
    value4 = word0;
    value6 = (value6 + (F32((F64(U32(load<U8>(arg3, 9))) / 255.0)))) * 255.0f;
    if (U32(value6 < 4294967296.0f) & U32(value6 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value6);
        goto done6;
    }
    word0 = 0u;
done6:;
    arg3 = word0;
    if (!(U32(load<U8>(6470336u, 0)) & 1u)) {
        indirect410(6469908u, 332878u);
        store<U8>(6470336u, 0, 1u);
    }
    if (!(U32(load<U8>(6470768u, 0)) & 1u)) {
        browserhooks403(6470340u, 6469908u, 40.0f, 1u, 1u, 1.0f);
        store<U8>(6470768u, 0, 1u);
    }
    store<U8>(arg2, 48, 1u);
    value6 = load<F32>(arg2, 16);
    value8 = load<F32>(arg2, 0);
    value10 = value8 * 0.0f;
    value11 = load<F32>(arg2, 8);
    value9 = value11 * 0.0f;
    value7 = value6 + (value10 + value9);
    value6 = value6 * 0.0f;
    value8 = value6 + ((value8 * 0.05859375f) + value9);
    value9 = value6 + (value10 + (value11 * 0.05859375f));
    store<F32>(arg2, 16, (value7 + ((value8 * -256.0f) + (value9 * -256.0f))));
    value6 = value7 * 0.0f;
    store<F32>(arg2, 8, (value6 + ((value8 * 0.0f) + value9)));
    store<F32>(arg2, 0, (value6 + (value8 + (value9 * 0.0f))));
    value6 = load<F32>(arg2, 20);
    value8 = load<F32>(arg2, 4);
    value10 = value8 * 0.0f;
    value11 = load<F32>(arg2, 12);
    value9 = value11 * 0.0f;
    value7 = value6 + (value10 + value9);
    value6 = value6 * 0.0f;
    value8 = value6 + ((value8 * 0.05859375f) + value9);
    value9 = value6 + (value10 + (value11 * 0.05859375f));
    store<F32>(arg2, 20, (value7 + ((value8 * -256.0f) + (value9 * -256.0f))));
    value6 = value7 * 0.0f;
    store<F32>(arg2, 12, (value6 + ((value8 * 0.0f) + value9)));
    store<F32>(arg2, 4, (value6 + (value8 + (value9 * 0.0f))));
    store<U8>(frame, 6, value4);
    store<U8>(frame, 17, arg3);
    store<U8>(frame, 16, value5);
    store<U8>(frame, 18, value4);
    store<U16>(frame, 4, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, (frame + 4u));
    arg1 = owners382(6469908u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6470296u, 0)));
    }
    word0 = frame;
    value12 = (__builtin_sqrt((F64(value4) / 255.0))) * 0.8999999985098839;
    value12 = values379(((value12 * value12) * 255.0));
    if (U32(value12 < 4294967296.0) & U32(value12 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value12);
        goto done11;
    }
    word1 = 0u;
done11:;
    arg1 = word1;
    store<U8>(word0, 2, word1);
    word0 = frame;
    value12 = (__builtin_sqrt((F64(arg3) / 255.0))) * 0.8999999985098839;
    value12 = values379(((value12 * value12) * 255.0));
    if (U32(value12 < 4294967296.0) & U32(value12 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value12);
        goto done13;
    }
    word1 = 0u;
done13:;
    store<U8>(word0, 9, word1);
    word0 = frame;
    value12 = (__builtin_sqrt((F64(value5) / 255.0))) * 0.8999999985098839;
    value12 = values379(((value12 * value12) * 255.0));
    if (U32(value12 < 4294967296.0) & U32(value12 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value12);
        goto done15;
    }
    word1 = 0u;
done15:;
    store<U8>(word0, 8, word1);
    store<U8>(frame, 10, arg1);
    store<U16>(frame, 0, U32(load<U16>(frame, 8)));
    setfillcolor(arg2, frame);
    arg1 = owners382(6470340u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6470728u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(frame, 24));
    store<U64>(arg2, 16, load<U64>(frame, 40));
    store<U64>(arg2, 8, load<U64>(frame, 32));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 48);
}

// 原函式 2776
void recordwriters2776(U32 arg1, U32 arg2, U32 arg3) {
    if (load<U8>(((arg3 - 0u) - 0u), 0u)) {
        store<U8>(arg1, 0, 0u);
        store<U8>(arg1, 4, 0u);
        return;
    }
    store<U32>(arg1, 0, 1092616192u);
    store<U8>(arg1, 4, 1u);
}

// 原函式 2795
void recordwriters2795(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0;
    frame = clientmem::pushframe(16);
    store<U8>(frame, 6, 136u);
    store<U8>(frame, 10, 136u);
    store<U16>(frame, 8, 34952u);
    store<U16>(frame, 4, 34952u);
    mathusers1104((arg1 + 56u), arg2, arg3, (frame + 4u), 1u);
    clientmem::popframe(frame, 16);
}

// 原函式 2809
void recordwriters2809(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 value12 = 0, word0, word1;
    word1 = load<U32>(arg2, 8);
    if (!(!strings657(arg1, word1, arg6))) {
        recordwriters1309(arg2, arg3, arg4, arg5);
        return;
    }
    value6 = U32(load<U8>(arg2, 53));
    value9 = load<U32>(arg1, 12);
    store<U8>(arg2, 53, 0u);
    value7 = U32(load<U8>(arg2, 52));
    store<U8>(arg2, 52, 0u);
    value12 = arg1 + 16u;
    word0 = load<U32>(value12, 0);
    indirect1307(word0, load<U32>(arg1, 20), arg2, arg3, arg4, arg5, arg6);
    value10 = load<U8>(arg2, 53);
    value6 = value6 | value10;
    value11 = load<U8>(arg2, 52);
    value7 = value7 | value11;
    value8 = arg1 + 24u;
    word0 = value8;
    value9 = value12 + (value9 << 3);
    if (word0 >= value9) goto done3;
    do {
        value7 = value7 & 1u;
        value6 = value6 & 1u;
        if (load<U8>(arg2, 54)) goto done3;
        if (value11) {
            if (load<U32>(arg2, 24) == 1u) goto done3;
            if ((U32(load<U8>(arg1, 8)) & 2u)) goto done5;
            goto done3;
        }
        if (!value10) goto done5;
        if (!(U32(load<U8>(arg1, 8)) & 1u)) goto done3;
    done5:;
        store<U16>(arg2, 52, 0u);
        word0 = load<U32>(value8, 0);
        indirect1307(word0, load<U32>(value8, 4), arg2, arg3, arg4, arg5, arg6);
        value10 = load<U8>(arg2, 53);
        value6 = value10 | value6;
        value11 = load<U8>(arg2, 52);
        value7 = value11 | value7;
        value8 = value8 + 8u;
        word0 = value8;
    } while (word0 < value9);
done3:;
    store<U8>(arg2, 53, U32((value6 & 255u) != 0u));
    store<U8>(arg2, 52, U32((value7 & 255u) != 0u));
}

// 原函式 2810
void recordwriters2810(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 word1;
    word1 = load<U32>(arg2, 8);
    if (!(!strings657(arg1, word1, arg5))) {
        if (load<U32>(arg2, 4) != arg3) goto done3;
        if (load<U32>(arg2, 28) == 1u) goto done3;
        store<U32>(arg2, 28, arg4);
    done3:;
        return;
    }
    word1 = load<U32>(arg2, 0);
    if (!strings657(arg1, word1, arg5)) goto done4;
    if (arg3 != load<U32>(arg2, 16)) {
        if (load<U32>(arg2, 20) != arg3) goto done5;
    }
    if (arg4 != 1u) goto done4;
    store<U32>(arg2, 32, 1u);
    return;
done5:;
    store<U32>(arg2, 20, arg3);
    store<U32>(arg2, 32, arg4);
    store<U32>(arg2, 40, (load<U32>(arg2, 40) + 1u));
    if (load<U32>(arg2, 36) != 1u) goto done7;
    if (load<U32>(arg2, 24) != 2u) goto done7;
    store<U8>(arg2, 54, 1u);
done7:;
    store<U32>(arg2, 44, 4u);
done4:;
}

// 原函式 2811
void recordwriters2811(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, word0, word1;
    word1 = load<U32>(arg2, 8);
    if (!(!strings657(arg1, word1, arg5))) {
        if (load<U32>(arg2, 4) != arg3) goto done3;
        if (load<U32>(arg2, 28) == 1u) goto done3;
        store<U32>(arg2, 28, arg4);
    done3:;
        return;
    }
    word1 = load<U32>(arg2, 0);
    if (!(!strings657(arg1, word1, arg5))) {
        if (arg3 != load<U32>(arg2, 16)) {
            if (load<U32>(arg2, 20) != arg3) goto done6;
        }
        if (arg4 != 1u) goto done4;
        store<U32>(arg2, 32, 1u);
        return;
    done6:;
        store<U32>(arg2, 32, arg4);
        if (load<U32>(arg2, 44) != 4u) {
            value5 = arg1 + 16u;
            value7 = value5 + (load<U32>(arg1, 12) << 3);
            arg4 = 0u;
            word0 = arg2;
        repeat11:;
            if (value5 >= value7) goto done12;
            store<U16>(arg2, 52, 0u);
            word1 = load<U32>(value5, 0);
            indirect1307(word1, load<U32>(value5, 4), arg2, arg3, arg3, 1u, arg5);
            if (load<U8>(arg2, 54)) goto done12;
            if (!load<U8>(arg2, 53)) goto done13;
            if (load<U8>(arg2, 52)) {
                arg4 = 1u;
                if (load<U32>(arg2, 24) == 1u) goto done10;
                value6 = 1u;
                if ((U32(load<U8>(arg1, 8)) & 2u)) goto done13;
                goto done10;
            }
            value6 = 1u;
            if (!(U32(load<U8>(arg1, 8)) & 1u)) goto done10;
        done13:;
            value5 = value5 + 8u;
            goto repeat11;
        done12:;
            word1 = 4u;
            if (value6) {
            done10:;
                word1 = 3u;
            }
            store<U32>(word0, 44, word1);
            if ((arg4 & 1u)) goto done4;
        }
        store<U32>(arg2, 20, arg3);
        store<U32>(arg2, 40, (load<U32>(arg2, 40) + 1u));
        if (load<U32>(arg2, 36) != 1u) goto done4;
        if (load<U32>(arg2, 24) != 2u) goto done4;
        store<U8>(arg2, 54, 1u);
        return;
    }
    value6 = load<U32>(arg1, 12);
    value7 = arg1 + 16u;
    word0 = load<U32>(value7, 0);
    indirect1106(word0, load<U32>(arg1, 20), arg2, arg3, arg4, arg5);
    value5 = arg1 + 24u;
    word0 = value5;
    value6 = value7 + (value6 << 3);
    if (word0 >= value6) goto done4;
    arg1 = load<U32>(arg1, 8);
    if (!(arg1 & 2u)) {
        if (load<U32>(arg2, 36) != 1u) goto done15;
    }
    do {
        if (load<U8>(arg2, 54)) goto done4;
        word0 = load<U32>(value5, 0);
        indirect1106(word0, load<U32>(value5, 4), arg2, arg3, arg4, arg5);
        value5 = value5 + 8u;
        word0 = value5;
    } while (word0 < value6);
    goto done4;
done15:;
    if (!(arg1 & 1u)) {
        do {
            if (load<U8>(arg2, 54)) goto done4;
            if (load<U32>(arg2, 36) == 1u) goto done4;
            word0 = load<U32>(value5, 0);
            indirect1106(word0, load<U32>(value5, 4), arg2, arg3, arg4, arg5);
            value5 = value5 + 8u;
            word0 = value5;
        } while (word0 < value6);
        goto done4;
    }
    do {
        if (load<U8>(arg2, 54)) goto done4;
        if (load<U32>(arg2, 36) == 1u) {
            if (load<U32>(arg2, 24) == 1u) goto done4;
        }
        word0 = load<U32>(value5, 0);
        indirect1106(word0, load<U32>(value5, 4), arg2, arg3, arg4, arg5);
        value5 = value5 + 8u;
        word0 = value5;
    } while (word0 < value6);
done4:;
}

// 原函式 2822
void recordwriters2822(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1;
    word0 = arg2;
    value2 = load<U32>(arg2, 8);
    if (!(value2 != load<U32>(arg2, 12))) goto branch3;
    switch ((U32(load<S8>(value2, 0)) - 10u)) {
        case 0: goto done4;
        case 1: goto done5;
        case 2: goto done5;
        case 3: goto done4;
        default: goto done5;
    }
done5:;
    store<U32>(arg2, 0, 4294966301u);
    store<U32>(arg2, 8, (value2 + 1u));
    word1 = load<U32>(arg1, 4);
    goto done2;
done4:;
branch3:;
    store<U32>(arg2, 0, 4294966303u);
    word1 = 0u;
done2:;
    store<U32>(word0, 40, word1);
}

// 原函式 2825
U32 recordwriters2825(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
repeat2:;
    if (!U32(arg2 == arg3)) {
        arg1 = load<S8>(arg2, 0);
        store<U8>(arg5, 0, U32(U32(S32(arg1) < 0) ? arg4 : arg1));
        ++arg5;
        ++arg2;
        goto repeat2;
    }
    return arg3;
}

// 原函式 2827
U32 recordwriters2827(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
repeat2:;
    if (!U32(arg2 == arg3)) {
        store<U8>(arg4, 0, U32(load<U8>(arg2, 0)));
        ++arg4;
        ++arg2;
        goto repeat2;
    }
    return arg3;
}

// 原函式 2828
U32 recordwriters2828(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0, word1;
repeat2:;
    if (!U32(arg2 == arg3)) {
        word0 = arg2;
        arg1 = load<S8>(arg2, 0);
        if (S32(arg1) >= 0) {
            word1 = load<U32>(((arg1 << 2) + 4599168u), 0u);
            goto done4;
        }
        word1 = arg1;
    done4:;
        store<U8>(word0, 0, word1);
        ++arg2;
        goto repeat2;
    }
    return arg3;
}

// 原函式 2830
U32 recordwriters2830(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0, word1;
repeat2:;
    if (!U32(arg2 == arg3)) {
        word0 = arg2;
        arg1 = load<S8>(arg2, 0);
        if (S32(arg1) >= 0) {
            word1 = load<U32>(((arg1 << 2) + 4600704u), 0u);
            goto done4;
        }
        word1 = arg1;
    done4:;
        store<U8>(word0, 0, word1);
        ++arg2;
        goto repeat2;
    }
    return arg3;
}

// 原函式 2833
U32 recordwriters2833(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
repeat2:;
    if (!U32(arg2 == arg3)) {
        arg1 = load<U32>(arg2, 0);
        store<U8>(arg5, 0, U32(U32(arg1 < 128u) ? arg1 : arg4));
        ++arg5;
        arg2 = arg2 + 4u;
        goto repeat2;
    }
    return arg3;
}

// 原函式 2836
U32 recordwriters2836(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
repeat2:;
    if (!U32(arg2 == arg3)) {
        store<U32>(arg4, 0, U32(load<S8>(arg2, 0)));
        arg4 = arg4 + 4u;
        ++arg2;
        goto repeat2;
    }
    return arg3;
}

// 原函式 2837
U32 recordwriters2837(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0, word1;
repeat2:;
    if (!U32(arg2 == arg3)) {
        word0 = arg2;
        arg1 = load<U32>(arg2, 0);
        if (arg1 <= 127u) {
            word1 = load<U32>(((arg1 << 2) + 4599168u), 0u);
            goto done4;
        }
        word1 = arg1;
    done4:;
        store<U32>(word0, 0, word1);
        arg2 = arg2 + 4u;
        goto repeat2;
    }
    return arg3;
}

// 原函式 2839
U32 recordwriters2839(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0, word1;
repeat2:;
    if (!U32(arg2 == arg3)) {
        word0 = arg2;
        arg1 = load<U32>(arg2, 0);
        if (arg1 <= 127u) {
            word1 = load<U32>(((arg1 << 2) + 4600704u), 0u);
            goto done4;
        }
        word1 = arg1;
    done4:;
        store<U32>(word0, 0, word1);
        arg2 = arg2 + 4u;
        goto repeat2;
    }
    return arg3;
}

// 原函式 2843
U32 recordwriters2843(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, word0, word1;
repeat2:;
    if (!U32(arg2 == arg3)) {
        arg1 = 0u;
        word0 = arg4;
        value4 = load<U32>(arg2, 0);
        if (value4 <= 127u) {
            word1 = load<U32>(((value4 << 2) + 4602256u), 0u);
            goto done4;
        }
        word1 = 0u;
    done4:;
        store<U32>(word0, 0, word1);
        arg4 = arg4 + 4u;
        arg2 = arg2 + 4u;
        goto repeat2;
    }
    return arg3;
}

// 原函式 2846
U32 recordwriters2846(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 word2;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 12, arg5);
    store<U32>(arg1, 8, (arg4 - arg3));
    arg2 = arg1 + 8u;
    arg3 = arg1 + 12u;
    word2 = load<U32>(arg2, 0);
    word2 = word2 < load<U32>(arg3, 0);
    arg2 = load<U32>((word2 ? arg2 : arg3), 0u);
    clientmem::popframe(arg1, 16);
    return arg2;
}

// 原函式 2848
U32 recordwriters2848(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, frame = 0, value10 = 0;
    U32 word0;
repeat2:;
    if (arg5 <= value8) goto done3;
    if (arg3 == arg4) goto done3;
    value7 = 1u;
    value6 = load<U32>(arg1, 8);
    frame = clientmem::pushframe(16);
    value5 = recordwriters713((frame + 8u), value6);
    value6 = recordwriters1120(0u, arg3, (arg4 - arg3), (arg2 ? arg2 : 6579728u));
    value5 = load<U32>(value5, 0);
    if (value5) {
        word0 = load<U32>(6568924u, 0);
        if (value5) {
            store<U32>(6568924u, 0, U32(U32(value5 == 4294967295u) ? 6579704u : value5));
        }
    }
    clientmem::popframe(frame, 16);
    switch ((value6 + 2u)) {
        case 0: goto done3;
        case 1: goto done3;
        case 2: goto done6;
        default: goto done7;
    }
done7:;
    value7 = value6;
done6:;
    ++value8;
    value10 = value7 + value10;
    arg3 = arg3 + value7;
    goto repeat2;
done3:;
    return value10;
}

// 原函式 2849
U32 recordwriters2849(U32 input) {
    U32 value1 = 0, frame = 0, word0;
    value1 = load<U32>(input, 8);
    frame = clientmem::pushframe(16);
    word0 = recordwriters713((frame + 8u), value1);
    value1 = load<U32>(word0, 0);
    if (value1) {
        word0 = load<U32>(6568924u, 0);
        if (value1) {
            store<U32>(6568924u, 0, U32(U32(value1 == 4294967295u) ? 6579704u : value1));
        }
    }
    clientmem::popframe(frame, 16);
    input = load<U32>(input, 8);
    if (!input) {
        return 1u;
    }
    return U32(recordwriters1658(input) == 1u);
}

// 原函式 2850
U32 recordwriters2850(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 frame = 0, word0, word1, word3;
    frame = clientmem::pushframe(16);
    store<U32>(arg5, 0, arg3);
    word0 = 2u;
    word3 = load<U32>(arg1, 8);
    arg1 = recordwriters1313((frame + 12u), 0u, word3);
    if ((arg1 + 1u) < 2u) goto done2;
    word0 = 1u;
    arg3 = arg1 - 1u;
    word1 = arg3;
    if (word1 > (arg4 - load<U32>(arg5, 0))) goto done2;
    arg2 = frame + 12u;
repeat3:;
    if (arg3) {
        arg1 = U32(load<U8>(arg2, 0));
        arg4 = load<U32>(arg5, 0);
        store<U32>(arg5, 0, (arg4 + 1u));
        store<U8>(arg4, 0, arg1);
        --arg3;
        ++arg2;
        goto repeat3;
    }
    word0 = 0u;
done2:;
    arg2 = word0;
    clientmem::popframe(frame, 16);
    return arg2;
}

// 原函式 2851
U32 recordwriters2851(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7, U32 arg8) {
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 scratch14 = 0, value15 = 0, value16 = 0, frame = 0, scratch18 = 0, value19 = 0;
    U32 value20 = 0, word0, word4;
    frame = clientmem::pushframe(16);
    value9 = arg3;
repeat2:;
    if (arg4 == value9) {
        value9 = arg4;
        goto done3;
    }
    if (!load<U8>(value9, 0)) goto done3;
    ++value9;
    goto repeat2;
done3:;
    store<U32>(arg8, 0, arg6);
    store<U32>(arg5, 0, arg3);
repeat5:;
    if (arg3 == arg4) goto done8;
    if (arg6 == arg7) goto done8;
    store<U64>(frame, 8, load<U64>(arg2, 0));
    value8 = load<U32>(arg1, 8);
    scratch18 = clientmem::pushframe(16);
    value19 = recordwriters713((scratch18 + 8u), value8);
    value12 = value9 - arg3;
    value10 = 0u;
    value13 = 0u;
    scratch14 = clientmem::pushframe(1040);
    value8 = load<U32>(arg5, 0);
    store<U32>(scratch14, 12, value8);
    value11 = arg6 ? U32(S32((arg7 - arg6)) >> (2 & 31)) : 256u;
    value15 = arg6 ? arg6 : (scratch14 + 16u);
    if (!value8) goto done11;
    if (!value11) goto done11;
    do {
        value16 = value12 >> 2;
        word0 = value16;
        if (U32(word0 < value11) & U32(value12 <= 131u)) goto done10;
        value16 = strings1718(value15, (scratch14 + 12u), U32(U32(value11 > value16) ? value16 : value11), arg2);
        word0 = value16;
        if (word0 == 4294967295u) {
            value10 = 4294967295u;
            value11 = 0u;
            value8 = load<U32>(scratch14, 12);
            goto done11;
        }
        value20 = U32(value15 == (scratch14 + 16u)) ? 0u : value16;
        value11 = value11 - value20;
        value15 = value15 + (value20 << 2);
        word0 = value8 + value12;
        value8 = load<U32>(scratch14, 12);
        value12 = value8 ? (word0 - value8) : 0u;
        value10 = value10 + value16;
        if (!value8) goto done11;
    } while (value11);
done11:;
    if (!value8) goto done9;
done10:;
    if (!value11) goto done14;
    if (!value12) goto done14;
    value13 = value8;
    value8 = value10;
repeat15:;
    value10 = recordwriters1120(value15, value13, value12, arg2);
    if (!((value10 + 2u) <= 2u)) goto branch18;
    switch ((value10 + 1u)) {
        case 0: goto done9;
        case 1: goto done20;
        default: goto done19;
    }
done20:;
    value13 = 0u;
    goto done17;
done19:;
    store<U32>(arg2, 0, 0u);
    goto done17;
branch18:;
    ++value8;
    value13 = value10 + value13;
    --value11;
    if (!value11) {
    done17:;
        value10 = value8;
        goto done9;
    }
    value15 = value15 + 4u;
    value12 = value12 - value10;
    value10 = value8;
    if (value12) goto repeat15;
    goto done9;
done14:;
    value13 = value8;
done9:;
    if (arg6) {
        store<U32>(arg5, 0, value13);
    }
    clientmem::popframe(scratch14, 1040);
    value8 = value10;
    value10 = load<U32>(value19, 0);
    if (value10) {
        word0 = load<U32>(6568924u, 0);
        if (value10) {
            store<U32>(6568924u, 0, U32(U32(value10 == 4294967295u) ? 6579704u : value10));
        }
    }
    clientmem::popframe(scratch18, 16);
    if (!(value8 == 4294967295u)) goto branch28;
repeat29:;
    store<U32>(arg8, 0, arg6);
    if (arg3 == load<U32>(arg5, 0)) goto done30;
    arg7 = 1u;
    word4 = load<U32>(arg1, 8);
    arg2 = recordwriters1659(arg6, arg3, (value9 - arg3), (frame + 8u), word4);
    switch ((arg2 + 2u)) {
        case 0: goto done25;
        case 1: goto done33;
        case 2: goto done31;
        default: goto done32;
    }
done33:;
    store<U32>(arg5, 0, arg3);
    goto done27;
done32:;
    arg7 = arg2;
done31:;
    arg3 = arg3 + arg7;
    arg6 = load<U32>(arg8, 0) + 4u;
    goto repeat29;
done30:;
    store<U32>(arg5, 0, arg3);
    goto done8;
branch28:;
    arg6 = load<U32>(arg8, 0) + (value8 << 2);
    store<U32>(arg8, 0, arg6);
    if (!(arg6 == arg7)) {
        arg3 = load<U32>(arg5, 0);
        if (arg4 == value9) {
            value9 = arg4;
            goto repeat5;
        }
        word4 = load<U32>(arg1, 8);
        if (!(!recordwriters1659(arg6, arg3, 1u, arg2, word4))) {
        done27:;
            word0 = 2u;
            goto done7;
        }
        store<U32>(arg8, 0, (load<U32>(arg8, 0) + 4u));
        arg3 = load<U32>(arg5, 0) + 1u;
        store<U32>(arg5, 0, arg3);
        value9 = arg3;
    repeat35:;
        if (arg4 == value9) {
            value9 = arg4;
            goto done6;
        }
        if (!load<U8>(value9, 0)) goto done6;
        ++value9;
        goto repeat35;
    done25:;
        store<U32>(arg5, 0, arg3);
        word0 = 1u;
        goto done7;
    }
    arg3 = load<U32>(arg5, 0);
done8:;
    word0 = arg3 != arg4;
done7:;
    arg1 = word0;
    clientmem::popframe(frame, 16);
    return arg1;
done6:;
    arg6 = load<U32>(arg8, 0);
    goto repeat5;
    __builtin_unreachable();
}

// 原函式 2872
U32 recordwriters2872(U32 input) {
    if (!load<U8>(6580100u, 0)) {
        strings858(6580088u, 415305u);
        store<U8>(6580100u, 0, 1u);
    }
    return 6580088u;
}

// 原函式 2875
U32 recordwriters2875(U32 input) {
    if (!load<U8>(6580068u, 0)) {
        strings858(6580056u, 364932u);
        store<U8>(6580068u, 0, 1u);
    }
    return 6580056u;
}

// 原函式 2877
U32 recordwriters2877(U32 input) {
    if (!load<U8>(6580164u, 0)) {
        strings858(6580152u, 381402u);
        store<U8>(6580164u, 0, 1u);
    }
    return 6580152u;
}

// 原函式 2879
U32 recordwriters2879(U32 input) {
    if (!load<U8>(6580132u, 0)) {
        strings858(6580120u, 413998u);
        store<U8>(6580132u, 0, 1u);
    }
    return 6580120u;
}

// 原函式 2880
U32 recordwriters2880(U32 input) {
    U32 word0;
    if (load<U8>(6580044u, 0)) {
        return load<U32>(6580040u, 0);
    }
    if (!load<U8>(6581176u, 0)) {
        input = 6581152u;
        do {
            input = zerothreewords(input) + 12u;
            word0 = input;
        } while (word0 != 6581176u);
        store<U8>(6581176u, 0, 1u);
    }
    assigncstring(6581152u, 416169u);
    assigncstring(6581164u, 416166u);
    store<U8>(6580044u, 0, 1u);
    store<U32>(6580040u, 0, 6581152u);
    return 6581152u;
}

// 原函式 2881
U32 recordwriters2881(U32 input) {
    U32 word0;
    if (load<U8>(6580028u, 0)) {
        return load<U32>(6580024u, 0);
    }
    if (!load<U8>(6580832u, 0)) {
        input = 6580544u;
        do {
            input = zerothreewords(input) + 12u;
            word0 = input;
        } while (word0 != 6580832u);
        store<U8>(6580832u, 0, 1u);
    }
    assigncstring(6580544u, 363821u);
    assigncstring(6580556u, 363812u);
    assigncstring(6580568u, 388773u);
    assigncstring(6580580u, 385178u);
    assigncstring(6580592u, 364910u);
    assigncstring(6580604u, 394983u);
    assigncstring(6580616u, 363949u);
    assigncstring(6580628u, 369722u);
    assigncstring(6580640u, 380572u);
    assigncstring(6580652u, 380555u);
    assigncstring(6580664u, 380563u);
    assigncstring(6580676u, 380582u);
    assigncstring(6580688u, 384379u);
    assigncstring(6580700u, 401874u);
    assigncstring(6580712u, 380619u);
    assigncstring(6580724u, 378097u);
    assigncstring(6580736u, 364910u);
    assigncstring(6580748u, 381971u);
    assigncstring(6580760u, 385010u);
    assigncstring(6580772u, 391871u);
    assigncstring(6580784u, 381198u);
    assigncstring(6580796u, 371727u);
    assigncstring(6580808u, 365591u);
    assigncstring(6580820u, 401599u);
    store<U8>(6580028u, 0, 1u);
    store<U32>(6580024u, 0, 6580544u);
    return 6580544u;
}

// 原函式 2882
U32 recordwriters2882(U32 input) {
    U32 word0;
    if (load<U8>(6580012u, 0)) {
        return load<U32>(6580008u, 0);
    }
    if (!load<U8>(6580360u, 0)) {
        input = 6580192u;
        do {
            input = zerothreewords(input) + 12u;
            word0 = input;
        } while (word0 != 6580360u);
        store<U8>(6580360u, 0, 1u);
    }
    assigncstring(6580192u, 364889u);
    assigncstring(6580204u, 364896u);
    assigncstring(6580216u, 364862u);
    assigncstring(6580228u, 364870u);
    assigncstring(6580240u, 364853u);
    assigncstring(6580252u, 364903u);
    assigncstring(6580264u, 364880u);
    assigncstring(6580276u, 381941u);
    assigncstring(6580288u, 383587u);
    assigncstring(6580300u, 394135u);
    assigncstring(6580312u, 400722u);
    assigncstring(6580324u, 367036u);
    assigncstring(6580336u, 387771u);
    assigncstring(6580348u, 372048u);
    store<U8>(6580012u, 0, 1u);
    store<U32>(6580008u, 0, 6580192u);
    return 6580192u;
}

// 原函式 2888
U32 recordwriters2888(U32 input) {
    if (!load<U8>(6580116u, 0)) {
        recordwriters917(6580104u, 4603488u);
        store<U8>(6580116u, 0, 1u);
    }
    return 6580104u;
}

// 原函式 2890
U32 recordwriters2890(U32 input) {
    if (!load<U8>(6580084u, 0)) {
        recordwriters917(6580072u, 4603452u);
        store<U8>(6580084u, 0, 1u);
    }
    return 6580072u;
}

// 原函式 2892
U32 recordwriters2892(U32 input) {
    if (!load<U8>(6580180u, 0)) {
        recordwriters917(6580168u, 4603608u);
        store<U8>(6580180u, 0, 1u);
    }
    return 6580168u;
}

// 原函式 2894
U32 recordwriters2894(U32 input) {
    if (!load<U8>(6580148u, 0)) {
        recordwriters917(6580136u, 4603524u);
        store<U8>(6580148u, 0, 1u);
    }
    return 6580136u;
}

// 原函式 2895
U32 recordwriters2895(U32 input) {
    U32 word0;
    if (load<U8>(6580052u, 0)) {
        return load<U32>(6580048u, 0);
    }
    if (!load<U8>(6581208u, 0)) {
        input = 6581184u;
        do {
            input = zerothreewords(input) + 12u;
            word0 = input;
        } while (word0 != 6581208u);
        store<U8>(6581208u, 0, 1u);
    }
    recordwriters497(6581184u, 4608720u);
    recordwriters497(6581196u, 4608732u);
    store<U8>(6580052u, 0, 1u);
    store<U32>(6580048u, 0, 6581184u);
    return 6581184u;
}

// 原函式 2896
U32 recordwriters2896(U32 input) {
    U32 word0;
    if (load<U8>(6580036u, 0)) {
        return load<U32>(6580032u, 0);
    }
    if (!load<U8>(6581136u, 0)) {
        input = 6580848u;
        do {
            input = zerothreewords(input) + 12u;
            word0 = input;
        } while (word0 != 6581136u);
        store<U8>(6581136u, 0, 1u);
    }
    recordwriters497(6580848u, 4608200u);
    recordwriters497(6580860u, 4608232u);
    recordwriters497(6580872u, 4608268u);
    recordwriters497(6580884u, 4608292u);
    recordwriters497(6580896u, 4608316u);
    recordwriters497(6580908u, 4608332u);
    recordwriters497(6580920u, 4608352u);
    recordwriters497(6580932u, 4608372u);
    recordwriters497(6580944u, 4608400u);
    recordwriters497(6580956u, 4608440u);
    recordwriters497(6580968u, 4608472u);
    recordwriters497(6580980u, 4608508u);
    recordwriters497(6580992u, 4608544u);
    recordwriters497(6581004u, 4608560u);
    recordwriters497(6581016u, 4608576u);
    recordwriters497(6581028u, 4608592u);
    recordwriters497(6581040u, 4608316u);
    recordwriters497(6581052u, 4608608u);
    recordwriters497(6581064u, 4608624u);
    recordwriters497(6581076u, 4608640u);
    recordwriters497(6581088u, 4608656u);
    recordwriters497(6581100u, 4608672u);
    recordwriters497(6581112u, 4608688u);
    recordwriters497(6581124u, 4608704u);
    store<U8>(6580036u, 0, 1u);
    store<U32>(6580032u, 0, 6580848u);
    return 6580848u;
}

// 原函式 2897
U32 recordwriters2897(U32 input) {
    U32 word0;
    if (load<U8>(6580020u, 0)) {
        return load<U32>(6580016u, 0);
    }
    if (!load<U8>(6580536u, 0)) {
        input = 6580368u;
        do {
            input = zerothreewords(input) + 12u;
            word0 = input;
        } while (word0 != 6580536u);
        store<U8>(6580536u, 0, 1u);
    }
    recordwriters497(6580368u, 4607860u);
    recordwriters497(6580380u, 4607888u);
    recordwriters497(6580392u, 4607916u);
    recordwriters497(6580404u, 4607948u);
    recordwriters497(6580416u, 4607988u);
    recordwriters497(6580428u, 4608024u);
    recordwriters497(6580440u, 4608052u);
    recordwriters497(6580452u, 4608088u);
    recordwriters497(6580464u, 4608104u);
    recordwriters497(6580476u, 4608120u);
    recordwriters497(6580488u, 4608136u);
    recordwriters497(6580500u, 4608152u);
    recordwriters497(6580512u, 4608168u);
    recordwriters497(6580524u, 4608184u);
    store<U8>(6580020u, 0, 1u);
    store<U32>(6580016u, 0, 6580368u);
    return 6580368u;
}

// 原函式 2898
void recordwriters2898(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 word0, word1;
    if (!((U32(load<U8>(arg6, 11)) & 128u) >> 7)) {
        store<U64>(arg1, 0, load<U64>(arg6, 0));
        store<U32>(arg1, 8, load<U32>(arg6, 8));
        goto done2;
    }
    arg4 = load<U32>(arg6, 0);
    arg3 = load<U32>(arg6, 4);
    if (arg3 < 2u) {
        store<U8>(arg1, 11, arg3);
        goto done6;
    }
    if (!(arg3 >= 1073741808u)) {
        word0 = arg1;
        if (arg3 >= 2u) {
            arg2 = (arg3 + 4u) & 4294967292u;
            word1 = arg2;
            --arg2;
            word1 = U32(arg2 == 2u) ? word1 : arg2;
            goto done8;
        }
        word1 = 1u;
    done8:;
        arg5 = word1 + 1u;
        arg2 = owners863(arg5);
        store<U32>(word0, 0, arg2);
        store<U32>(arg1, 8, (arg5 | 2147483648u));
        store<U32>(arg1, 4, arg3);
        arg1 = arg2;
    done6:;
        recordwriters810(arg1, arg4, (arg3 + 1u));
        goto done4;
    }
    actions630();
    __builtin_trap();
done4:;
done2:;
}

// 原函式 2911
U32 recordwriters2911(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7) {
    U32 frame = 0, value8 = 0, word0;
    frame = clientmem::pushframe(416);
    arg4 = frame + 416u;
    store<U32>(frame, 12, arg4);
    arg3 = clientmem::pushframe(144);
    store<U32>(arg3, 28, (arg3 + 132u));
    value8 = arg3 + 32u;
    browserhooks1694(load<U32>(arg1, 8), value8, (arg3 + 28u), arg5, arg6, arg7);
    store<U64>(arg3, 16, 0ull);
    store<U32>(arg3, 12, value8);
    arg5 = frame + 16u;
    arg7 = U32(S32((load<U32>(frame, 12) - arg5)) >> (2 & 31));
    arg1 = load<U32>(arg1, 8);
    arg6 = clientmem::pushframe(16);
    arg1 = recordwriters713((arg6 + 8u), arg1);
    arg7 = strings1718(arg5, (arg3 + 12u), arg7, (arg3 + 16u));
    arg1 = load<U32>(arg1, 0);
    if (arg1) {
        word0 = load<U32>(6568924u, 0);
        if (arg1) {
            store<U32>(6568924u, 0, U32(U32(arg1 == 4294967295u) ? 6579704u : arg1));
        }
    }
    clientmem::popframe(arg6, 16);
    if (arg7 == 4294967295u) {
        browserhooks413();
        __builtin_trap();
    }
    store<U32>(frame, 12, (arg5 + (arg7 << 2)));
    clientmem::popframe(arg3, 144);
    arg3 = load<U32>(frame, 12);
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, arg2);
repeat5:;
    if (arg3 != arg5) {
        indirect1721((arg1 + 8u), load<U32>(arg5, 0));
        arg5 = arg5 + 4u;
        goto repeat5;
    }
    arg2 = load<U32>(arg1, 8);
    clientmem::popframe(arg1, 16);
    stackptr = arg4;
    return arg2;
}

// 原函式 2912
U32 recordwriters2912(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7) {
    U32 word0;
    arg3 = clientmem::pushframe(128);
    store<U32>(arg3, 12, (arg3 + 116u));
    word0 = load<U32>(arg1, 8);
    arg1 = arg3 + 16u;
    browserhooks1694(word0, arg1, (arg3 + 12u), arg5, arg6, arg7);
    arg5 = load<U32>(arg3, 12);
    arg4 = clientmem::pushframe(16);
    store<U32>(arg4, 8, arg2);
repeat2:;
    if (arg1 != arg5) {
        recordwriters1725((arg4 + 8u), U32(load<S8>(arg1, 0)));
        ++arg1;
        goto repeat2;
    }
    arg1 = load<U32>(arg4, 8);
    clientmem::popframe(arg4, 16);
    clientmem::popframe(arg3, 128);
    return arg1;
}

// 原函式 2919
U32 recordwriters2919(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 frame = 0, word1;
    frame = clientmem::pushframe(32);
    store<U64>(frame, 24, load<U64>(4602168u, 0));
    store<U64>(frame, 16, load<U64>(4602160u, 0));
    store<U64>(frame, 8, load<U64>(4602152u, 0));
    store<U64>(frame, 0, load<U64>(4602144u, 0));
    word1 = arg2;
    arg2 = frame + 32u;
    arg1 = indirect769(arg1, word1, arg3, arg4, arg5, arg6, frame, arg2);
    stackptr = arg2;
    return arg1;
}

// 原函式 2926
U32 recordwriters2926(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 frame = 0, word1;
    frame = clientmem::pushframe(16);
    store<U64>(frame, 8, 5991258982297782309ull);
    word1 = arg2;
    arg2 = frame + 16u;
    arg1 = indirect770(arg1, word1, arg3, arg4, arg5, arg6, (frame + 8u), arg2);
    stackptr = arg2;
    return arg1;
}

// 原函式 2967
void recordwriters2967(U32 input) {
    U32 word0;
    word0 = input;
    input = load<U32>(6579924u, 0) + 1u;
    store<U32>(6579924u, 0, input);
    store<U32>(word0, 4, input);
}

// 原函式 2984
void recordwriters2984(U32 arg1, U32 arg2, U64 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, word0, word1, word3;
    U64 value8 = 0, value9 = 0, value10 = 0;
    value5 = load<U32>(arg2, 44);
    word0 = value5;
    value6 = load<U32>(arg2, 24);
    word1 = value6;
    if (word0 < word1) {
        store<U32>(arg2, 44, value6);
        value5 = value6;
    }
    value10 = 18446744073709551615ull;
    value7 = arg5 & 24u;
    word0 = value7;
    if (!word0) goto done3;
    if (U32(arg4 == 1u) & U32(value7 == 24u)) goto done3;
    if (value5) {
        value7 = arg2 + 32u;
        word1 = load<U32>(value7, 0);
        word3 = (U32(load<U8>(value7, 11)) & 128u) >> 7;
        value8 = U64(S32((value5 - (word3 ? word1 : value7))));
    }
    switch (arg4) {
        case 0: goto done5;
        case 1: goto done7;
        case 2: goto done6;
        default: goto done3;
    }
done7:;
    if (arg5 & 8u) {
        word0 = load<U32>(arg2, 12);
        value9 = U64(S32((word0 - load<U32>(arg2, 8))));
        goto done5;
    }
    value9 = U64(S32((value6 - load<U32>(arg2, 20))));
    goto done5;
done6:;
    value9 = value8;
done5:;
    arg3 = arg3 + value9;
    if (S64(arg3) < S64(0ull)) goto done3;
    if (S64(arg3) > S64(value8)) goto done3;
    arg4 = arg5 & 8u;
    if (!arg3) goto done9;
    if (arg4) {
        if (!load<U32>(arg2, 12)) goto done3;
    }
    if (!(arg5 & 16u)) goto done9;
    if (!value6) goto done3;
done9:;
    if (arg4) {
        arg4 = load<U32>(arg2, 8);
        store<U32>(arg2, 16, value5);
        store<U32>(arg2, 12, (arg4 + U32(arg3)));
        store<U32>(arg2, 8, arg4);
    }
    if (arg5 & 16u) {
        arg4 = load<U32>(arg2, 20);
        store<U32>(arg2, 28, load<U32>(arg2, 28));
        store<U32>(arg2, 20, arg4);
        store<U32>(arg2, 24, arg4);
        store<U32>(arg2, 24, (load<U32>(arg2, 24) + U32(arg3)));
    }
    value10 = arg3;
done3:;
    store<U64>(arg1, 8, value10);
    store<U64>(arg1, 0, 0ull);
}

// 原函式 2985
U32 recordwriters2985(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, word0, word1, word2, word3;
    U32 word4;
    frame = clientmem::pushframe(16);
    if (arg2 != 4294967295u) {
        value6 = load<U32>(arg1, 8);
        value7 = load<U32>(arg1, 12);
        word0 = frame;
        value3 = load<U32>(arg1, 24);
        word1 = value3;
        if (word1 == load<U32>(arg1, 28)) {
            word1 = 4294967295u;
            word2 = !(U32(load<U8>(arg1, 48)) & 16u);
            if (word2) { word0 = word1; goto done2; }
            value5 = load<U32>(arg1, 20);
            value8 = load<U32>(arg1, 44);
            value2 = arg1 + 32u;
            appendtextbyte(value2, 0u);
            word1 = value2;
            if ((U32(load<U8>(value2, 11)) & 128u) >> 7) {
                word2 = (load<U32>(value2, 8) & 2147483647u) - 1u;
                goto done5;
            }
            word2 = 10u;
        done5:;
            resizetext(word1, word2);
            word2 = load<U32>(value2, 0);
            word4 = (U32(load<U8>(value2, 11)) & 128u) >> 7;
            value2 = word4 ? word2 : value2;
            word3 = load<U32>(arg1, 36);
            value9 = load<U8>(arg1, 43);
            store<U32>(arg1, 28, (value2 + (((value9 & 128u) >> 7) ? word3 : value9)));
            store<U32>(arg1, 20, value2);
            store<U32>(arg1, 24, value2);
            store<U32>(arg1, 24, (load<U32>(arg1, 24) + (value3 - value5)));
            store<U32>(arg1, 44, (load<U32>(arg1, 20) + (value8 - value5)));
            word1 = load<U32>(arg1, 24);
            goto done4;
        }
        word1 = value3;
    done4:;
        store<U32>(word0, 12, (word1 + 1u));
        value2 = arg1 + 44u;
        value3 = frame + 12u;
        word3 = load<U32>(value3, 0);
        word3 = word3 < load<U32>(value2, 0);
        value3 = load<U32>((word3 ? value2 : value3), 0u);
        store<U32>(arg1, 44, value3);
        if (U32(load<U8>(arg1, 48)) & 8u) {
            value2 = arg1 + 32u;
            word0 = load<U32>(value2, 0);
            word2 = (U32(load<U8>(value2, 11)) & 128u) >> 7;
            value2 = word2 ? word0 : value2;
            store<U32>(arg1, 16, value3);
            store<U32>(arg1, 12, (value2 + (value7 - value6)));
            store<U32>(arg1, 8, value2);
        }
        word0 = indirect1726(arg1, U32(S32((arg2 << 24)) >> (24 & 31)));
        goto done2;
    }
    word0 = U32(arg2 == 4294967295u) ? 0u : arg2;
done2:;
    arg1 = word0;
    clientmem::popframe(frame, 16);
    return arg1;
}

// 原函式 2986
U32 recordwriters2986(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0, word1;
    value3 = load<U32>(arg1, 44);
    word0 = value3;
    value2 = load<U32>(arg1, 24);
    if (word0 < value2) {
        store<U32>(arg1, 44, value2);
        value3 = value2;
    }
    word0 = 4294967295u;
    value5 = load<U32>(arg1, 8);
    word1 = value5;
    value4 = load<U32>(arg1, 12);
    if (word1 >= value4) goto done3;
    if (arg2 == 4294967295u) {
        store<U32>(arg1, 16, value3);
        store<U32>(arg1, 12, (value4 - 1u));
        store<U32>(arg1, 8, value5);
        return U32(U32(arg2 == 4294967295u) ? 0u : arg2);
    }
    value2 = U32(S32((arg2 << 24)) >> (24 & 31));
    if (!(load<U32>(arg1, 48) & 16u)) {
        word0 = 4294967295u;
        if (value2 != U32(load<S8>((value4 - 1u), 0u))) goto done3;
    }
    store<U32>(arg1, 16, value3);
    store<U32>(arg1, 12, (value4 - 1u));
    store<U32>(arg1, 8, value5);
    store<U8>(load<U32>(arg1, 12), 0u, value2);
    word0 = arg2;
done3:;
    return word0;
}

// 原函式 2987
U32 recordwriters2987(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0;
    value2 = load<U32>(input, 44);
    word0 = value2;
    value1 = load<U32>(input, 24);
    if (word0 < value1) {
        store<U32>(input, 44, value1);
        value2 = value1;
    }
    value3 = 4294967295u;
    if (!(U32(load<U8>(input, 48)) & 8u)) goto done3;
    value1 = load<U32>(input, 16);
    if (value2 > value1) {
        value4 = load<U32>(input, 8);
        value1 = load<U32>(input, 12);
        store<U32>(input, 16, value2);
        store<U32>(input, 12, value1);
        store<U32>(input, 8, value4);
        word0 = load<U32>(input, 16);
        goto done4;
    }
    word0 = value1;
done4:;
    input = load<U32>(input, 12);
    if (word0 <= input) goto done3;
    value3 = U32(load<U8>(input, 0));
done3:;
    return value3;
}

// 原函式 2989
void recordwriters2989(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, real1;
    U32 value14 = 0, word0;
    arg3 = clientmem::pushframe(224);
    store<U64>(arg3, 216, load<U64>(arg2, 16));
    store<U64>(arg3, 208, load<U64>(arg2, 8));
    store<U64>(arg3, 200, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    value6 = load<F32>(arg2, 16);
    value3 = load<F32>(arg2, 0);
    value4 = load<F32>(arg2, 8);
    value5 = value6 + ((value3 * 0.0f) + (value4 * 0.0f));
    value8 = value5 * 0.0f;
    value6 = value6 * 0.0f;
    value7 = value6 + ((value3 * 0.9553365111351013f) + (value4 * -0.29552021622657776f));
    value4 = value6 + ((value3 * 0.29552021622657776f) + (value4 * 0.9553365111351013f));
    value6 = value4 * 0.0f;
    value3 = value8 + ((value7 * 0.699999988079071f) + value6);
    store<F32>(arg2, 0, value3);
    real1 = value8;
    value8 = value7 * 0.0f;
    value4 = real1 + (value8 + (value4 * 0.699999988079071f));
    store<F32>(arg2, 8, value4);
    value8 = value5 + (value8 + value6);
    store<F32>(arg2, 16, value8);
    value7 = load<F32>(arg2, 20);
    value6 = load<F32>(arg2, 4);
    value5 = load<F32>(arg2, 12);
    value10 = value7 + ((value6 * 0.0f) + (value5 * 0.0f));
    value9 = value10 * 0.0f;
    value7 = value7 * 0.0f;
    value11 = value7 + ((value6 * 0.9553365111351013f) + (value5 * -0.29552021622657776f));
    value5 = value7 + ((value6 * 0.29552021622657776f) + (value5 * 0.9553365111351013f));
    value7 = value5 * 0.0f;
    value6 = value9 + ((value11 * 0.699999988079071f) + value7);
    store<F32>(arg2, 4, value6);
    real1 = value9;
    value9 = value11 * 0.0f;
    value5 = real1 + (value9 + (value5 * 0.699999988079071f));
    store<F32>(arg2, 12, value5);
    value7 = value10 + (value9 + value7);
    store<F32>(arg2, 20, value7);
    store<U16>(arg3, 176, 0u);
    store<U32>(arg3, 188, 0u);
    store<U32>(arg3, 180, 0u);
    store<U64>(arg3, 160, 4740038607807447040ull);
    store<U64>(arg3, 168, 0ull);
    store<U8>(arg3, 192, 1u);
    store<U64>(arg3, 56, 0ull);
    store<U64>(arg3, 48, 0ull);
    store<U64>((arg3 + 64u), 0u, 0ull);
    store<U64>(arg3, 72, 0ull);
    store<U64>(arg3, 80, 0ull);
    store<U8>(arg3, 88, 0u);
    store<U64>(arg3, 40, 0ull);
    store<U8>(arg3, 144, 0u);
    store<U32>(arg3, 56, 3229614080u);
    store<U64>(arg3, 32, 0ull);
    store<U32>(arg3, 152, 0u);
    store<U8>(arg3, 96, 0u);
    if (U32(load<U16>(arg1, 4)) <= 2047u) {
        store<U64>(arg3, 24, load<U64>(arg2, 16));
        store<U64>(arg3, 16, load<U64>(arg2, 8));
        store<U64>(arg3, 8, load<U64>(arg2, 0));
        store<U8>(arg2, 48, 1u);
        store<F32>(arg2, 20, (value7 + ((value6 * -3.0f) + value5)));
        store<F32>(arg2, 16, (value8 + ((value3 * -3.0f) + value4)));
        value7 = value7 * 0.0f;
        store<F32>(arg2, 12, (value7 + ((value6 * 0.0f) + value5)));
        value8 = value8 * 0.0f;
        store<F32>(arg2, 8, (value8 + ((value3 * 0.0f) + value4)));
        store<F32>(arg2, 4, (value7 + (value6 + (value5 * 0.0f))));
        store<F32>(arg2, 0, (value8 + (value3 + (value4 * 0.0f))));
        store<U32>(arg3, 184, 9u);
        paths616(arg2, (arg3 + 32u), (arg3 + 160u));
        store<U64>(arg2, 16, load<U64>(arg3, 24));
        store<U64>(arg2, 8, load<U64>(arg3, 16));
        store<U64>(arg2, 0, load<U64>(arg3, 8));
        value10 = load<F32>(arg2, 16);
        value3 = load<F32>(arg2, 0);
        value4 = load<F32>(arg2, 8);
        value6 = value10 + ((value3 * 3.0f) - value4);
        value11 = load<F32>(arg2, 20);
        value9 = value11 * 0.0f;
        value5 = load<F32>(arg2, 4);
        value8 = load<F32>(arg2, 12);
        value7 = value9 + ((value5 * 0.0f) + value8);
        value12 = value10 * 0.0f;
        value10 = value12 + ((value3 * 0.0f) + value4);
        value9 = value9 + (value5 + (value8 * 0.0f));
        value3 = value12 + (value3 + (value4 * 0.0f));
        value4 = value11 + ((value5 * 3.0f) - value8);
        word0 = 10u;
        goto done2;
    }
    store<U64>(arg3, 24, load<U64>(arg2, 16));
    store<U64>(arg3, 16, load<U64>(arg2, 8));
    store<U64>(arg3, 8, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    store<F32>(arg2, 20, (value7 + ((value6 * -5.0f) + (value5 * -4.0f))));
    store<F32>(arg2, 16, (value8 + ((value3 * -5.0f) + (value4 * -4.0f))));
    value7 = value7 * 0.0f;
    store<F32>(arg2, 12, (value7 + ((value6 * 0.0f) + value5)));
    value8 = value8 * 0.0f;
    store<F32>(arg2, 8, (value8 + ((value3 * 0.0f) + value4)));
    store<F32>(arg2, 4, (value7 + (value6 + (value5 * 0.0f))));
    store<F32>(arg2, 0, (value8 + (value3 + (value4 * 0.0f))));
    store<U32>(arg3, 184, 11u);
    arg1 = arg3 + 32u;
    value14 = arg3 + 160u;
    paths616(arg2, arg1, value14);
    store<U64>(arg2, 16, load<U64>(arg3, 24));
    store<U64>(arg2, 8, load<U64>(arg3, 16));
    store<U64>(arg2, 0, load<U64>(arg3, 8));
    store<U64>(arg3, 24, load<U64>(arg2, 16));
    store<U64>(arg3, 16, load<U64>(arg2, 8));
    store<U64>(arg3, 8, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    value6 = load<F32>(arg2, 16);
    value5 = value6 * 0.0f;
    value3 = load<F32>(arg2, 0);
    value4 = load<F32>(arg2, 8);
    store<F32>(arg2, 0, (value5 + (value3 + (value4 * 0.0f))));
    store<F32>(arg2, 8, (value5 + (value4 + (value3 * 0.0f))));
    store<F32>(arg2, 16, (value6 + ((value3 * 5.0f) + (value4 * -4.0f))));
    value6 = load<F32>(arg2, 20);
    value5 = value6 * 0.0f;
    value3 = load<F32>(arg2, 4);
    value4 = load<F32>(arg2, 12);
    store<F32>(arg2, 4, (value5 + (value3 + (value4 * 0.0f))));
    store<F32>(arg2, 12, (value5 + (value4 + (value3 * 0.0f))));
    store<F32>(arg2, 20, (value6 + ((value3 * 5.0f) + (value4 * -4.0f))));
    store<U32>(arg3, 184, 12u);
    paths616(arg2, arg1, value14);
    store<U64>(arg2, 16, load<U64>(arg3, 24));
    store<U64>(arg2, 8, load<U64>(arg3, 16));
    store<U64>(arg2, 0, load<U64>(arg3, 8));
    value8 = load<F32>(arg2, 20);
    value9 = load<F32>(arg2, 4);
    value7 = value9 * 0.0f;
    value3 = load<F32>(arg2, 12);
    value4 = value8 + (value7 + (value3 * 4.0f));
    value10 = load<F32>(arg2, 16);
    value11 = load<F32>(arg2, 0);
    value12 = value11 * 0.0f;
    value5 = load<F32>(arg2, 8);
    value6 = value10 + (value12 + (value5 * 4.0f));
    value8 = value8 * 0.0f;
    value7 = value8 + (value7 + value3);
    value13 = value10 * 0.0f;
    value10 = value13 + (value12 + value5);
    value9 = value8 + (value9 + (value3 * 0.0f));
    value3 = value13 + (value11 + (value5 * 0.0f));
    word0 = 13u;
done2:;
    arg1 = word0;
    store<U8>(arg2, 48, 1u);
    store<F32>(arg2, 20, value4);
    store<F32>(arg2, 12, value7);
    store<F32>(arg2, 4, value9);
    store<F32>(arg2, 0, value3);
    store<F32>(arg2, 16, value6);
    store<F32>(arg2, 8, value10);
    store<U32>(arg3, 184, arg1);
    paths616(arg2, (arg3 + 32u), (arg3 + 160u));
    store<U64>(arg2, 16, load<U64>(arg3, 216));
    store<U64>(arg2, 8, load<U64>(arg3, 208));
    store<U64>(arg2, 0, load<U64>(arg3, 200));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(arg3, 224);
}

// 原函式 2999
void recordwriters2999(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    store<U64>(arg1, 8, 18446744073709551615ull);
    store<U64>(arg1, 0, 0ull);
}

// 原函式 3000
void recordwriters3000(U32 arg1, U32 arg2, U64 arg3, U32 arg4, U32 arg5) {
    store<U64>(arg1, 8, 18446744073709551615ull);
    store<U64>(arg1, 0, 0ull);
}

// 原函式 3006
void recordwriters3006(U32 arg1, U32 arg2) {
    U32 word0;
    U64 wide1, wide2;
    word0 = arg2;
    arg2 = (load<U32>(arg2, 0) + 7u) & 4294967288u;
    store<U32>(word0, 0, (arg2 + 16u));
    wide1 = load<U64>(arg2, 0);
    wide2 = load<U64>(arg2, 8);
    store<F64>(arg1, 0, recordreaders1533(wide1, wide2));
}

// 原函式 3007
void recordwriters3007(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0;
    U32 frame = 0, word0;
    frame = clientmem::pushframe(32);
    store<U64>(frame, 24, load<U64>(arg2, 16));
    store<U64>(frame, 16, load<U64>(arg2, 8));
    store<U64>(frame, 8, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    value3 = load<F32>(arg2, 20);
    value7 = load<F32>(arg2, 4);
    value4 = value7 * 0.0f;
    value8 = load<F32>(arg2, 12);
    value5 = value8 * 0.0f;
    value11 = value3 + (value4 + value5);
    value3 = value3 * 0.0f;
    value9 = value3 + ((value7 * 0.800000011920929f) + value5);
    value10 = value3 + (value4 + (value8 * 0.800000011920929f));
    store<F32>(arg2, 20, (value11 + ((value9 * -55.0f) + (value10 * -55.0f))));
    value3 = load<F32>(arg2, 16);
    value6 = load<F32>(arg2, 0);
    value7 = value6 * 0.0f;
    value4 = load<F32>(arg2, 8);
    value5 = value4 * 0.0f;
    value8 = value3 + (value7 + value5);
    value3 = value3 * 0.0f;
    value6 = value3 + ((value6 * 0.800000011920929f) + value5);
    value4 = value3 + (value7 + (value4 * 0.800000011920929f));
    store<F32>(arg2, 16, (value8 + ((value6 * -55.0f) + (value4 * -55.0f))));
    value5 = value11 * 0.0f;
    store<F32>(arg2, 12, (value5 + ((value9 * 0.0f) + value10)));
    value3 = value8 * 0.0f;
    store<F32>(arg2, 8, (value3 + ((value6 * 0.0f) + value4)));
    store<F32>(arg2, 4, (value5 + (value9 + (value10 * 0.0f))));
    store<F32>(arg2, 0, (value3 + (value6 + (value4 * 0.0f))));
    arg1 = load<U32>(arg2, 216);
    if (load<U8>(arg3, 12)) {
        if (!(U32(load<U8>(6472600u, 0)) & 1u)) {
            word0 = browserhooks507(6472592u, 437001u, 221u);
            store<U8>(6472600u, 0, 1u);
        }
        indirect678(load<U32>(6472592u, 0), arg2);
    }
    if (!(U32(load<U8>(6472612u, 0)) & 1u)) {
        word0 = browserhooks507(6472604u, 430147u, 1526u);
        store<U8>(6472612u, 0, 1u);
    }
    indirect678(load<U32>(6472604u, 0), arg2);
    store<U32>(arg2, 216, arg1);
    store<U64>(arg2, 0, load<U64>(frame, 8));
    store<U64>(arg2, 8, load<U64>(frame, 16));
    store<U64>(arg2, 16, load<U64>(frame, 24));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 32);
}

// 原函式 3008
U32 recordwriters3008(U32 arg1, F64 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, frame = 0;
    U32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    U32 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0;
    U32 word0, word1, word2, word3, word4;
    F64 value24 = 0, decimal0, decimal1;
    U64 value25 = 0, value26 = 0, value27 = 0, wide0, wide1;
    frame = clientmem::pushframe(560);
    store<U32>(frame, 44, 0u);
    value25 = __builtin_bit_cast(U64, arg2);
    if (S64(value25) < S64(0ull)) {
        value17 = 1u;
        value19 = 365031u;
        arg2 = -arg2;
        value25 = U64(__builtin_bit_cast(U64, arg2));
        goto done2;
    }
    if (arg5 & 2048u) {
        value17 = 1u;
        value19 = 365034u;
        goto done2;
    }
    value17 = arg5 & 1u;
    value19 = value17 ? 365037u : 365032u;
    value21 = U32(!value17);
done2:;
    if ((value25 & 9218868437227405312ull) == 9218868437227405312ull) {
        arg4 = value17 + 3u;
        buffers603(arg1, 32u, arg3, arg4, (arg5 & 4294901759u));
        recordreaders591(arg1, value19, value17);
        arg6 = arg6 & 32u;
        recordreaders591(arg1, U32(U32(arg2 != arg2) ? (arg6 ? 384352u : 416144u) : (arg6 ? 392884u : 416414u)), 3u);
        buffers603(arg1, 32u, arg3, arg4, (arg5 ^ 8192u));
        value10 = U32(U32(S32(arg3) < S32(arg4)) ? arg4 : arg3);
        goto done5;
    }
    value18 = frame + 16u;
    arg2 = recordwriters1742(arg2, (frame + 44u));
    arg2 = arg2 + arg2;
    decimal0 = arg2;
    if (decimal0 != 0.0) {
        value6 = load<U32>(frame, 44);
        store<U32>(frame, 44, (value6 - 1u));
        value14 = arg6 | 32u;
        if (value14 != 97u) goto done9;
        goto done7;
    }
    value14 = arg6 | 32u;
    if (value14 == 97u) goto done7;
    value9 = load<U32>(frame, 44);
    word0 = U32(S32(arg4) < 0) ? 6u : arg4;
    goto done8;
done9:;
    value9 = value6 - 29u;
    store<U32>(frame, 44, value9);
    arg2 = arg2 * 268435456.0;
    word0 = U32(S32(arg4) < 0) ? 6u : arg4;
done8:;
    value12 = word0;
    value13 = (frame + 48u) + U32(U32(S32(value9) < 0) ? 0u : 288u);
    value7 = value13;
    word0 = value7;
    do {
        word0 = value7;
        if (U32(arg2 < 4294967296.0) & U32(arg2 >= 0.0)) {
            word1 = __builtin_wasm_trunc_u_i32_f64(arg2);
            goto done12;
        }
        word1 = 0u;
    done12:;
        arg4 = word1;
        store<U32>(word0, 0, word1);
        value7 = value7 + 4u;
        arg2 = (arg2 - F64(arg4)) * 1000000000.0;
        decimal0 = arg2;
    } while (decimal0 != 0.0);
    if (S32(value9) <= 0) {
        arg4 = value9;
        value6 = value7;
        value8 = value13;
        goto done14;
    }
    value8 = value13;
    arg4 = value9;
    do {
        arg4 = U32(U32(S32(arg4) < 29) ? arg4 : 29u);
        value6 = value7 - 4u;
        word0 = value6;
        if (word0 < value8) goto done17;
        value26 = U64(arg4);
        value25 = 0ull;
        do {
            value27 = (value25 & 4294967295ull) + (U64(load<U32>(value6, 0)) << (value26 & 63));
            value25 = udiv(value27, 1000000000ull);
            store<U32>(value6, 0, ((value25 * 3294967296ull) + value27));
            value6 = value6 - 4u;
            word0 = value6;
        } while (word0 >= value8);
        value6 = U32(value25);
        word0 = value6;
        if (!word0) goto done17;
        value8 = value8 - 4u;
        store<U32>(value8, 0, value6);
    done17:;
        do {
            value6 = value7;
            word1 = value6;
            if (!(value8 < word1)) goto branch20;
            value7 = value6 - 4u;
            word0 = value7;
        } while (!load<U32>(word0, 0));
    branch20:;
        arg4 = load<U32>(frame, 44) - arg4;
        store<U32>(frame, 44, arg4);
        value7 = value6;
    } while (S32(arg4) > 0);
done14:;
    if (S32(arg4) < 0) {
        value15 = (udiv((value12 + 25u), 9u)) + 1u;
        value16 = U32(value14 == 102u);
        do {
            arg4 = 0u - arg4;
            value10 = U32(U32(S32(arg4) < 9) ? arg4 : 9u);
            if (value6 <= value8) {
                value7 = load<U32>(value8, 0);
                goto done23;
            }
            value20 = 1000000000u >> (value10 & 31);
            value22 = (4294967295u << (value10 & 31)) ^ 4294967295u;
            arg4 = 0u;
            value7 = value8;
            do {
                value23 = load<U32>(value7, 0);
                store<U32>(value7, 0, (arg4 + (value23 >> (value10 & 31))));
                arg4 = (value22 & value23) * value20;
                value7 = value7 + 4u;
                word0 = value7;
            } while (word0 < value6);
            value7 = load<U32>(value8, 0);
            if (!arg4) goto done23;
            store<U32>(value6, 0, arg4);
            value6 = value6 + 4u;
        done23:;
            arg4 = load<U32>(frame, 44) + value10;
            store<U32>(frame, 44, arg4);
            value8 = value8 + (U32(!value7) << 2);
            value7 = value16 ? value13 : value8;
            value6 = U32(U32(S32(U32(S32((value6 - value7)) >> (2 & 31))) > S32(value15)) ? (value7 + (value15 << 2)) : value6);
        } while (S32(arg4) < 0);
    }
    arg4 = 0u;
    if (value6 <= value8) goto done26;
    arg4 = U32(S32((value13 - value8)) >> (2 & 31)) * 9u;
    value7 = 10u;
    value10 = load<U32>(value8, 0);
    word0 = value10;
    if (word0 < 10u) goto done26;
    do {
        ++arg4;
        value7 = value7 * 10u;
        word1 = value7;
    } while (value10 >= word1);
done26:;
    value7 = U32(value12 - U32(U32(value14 == 102u) ? 0u : arg4)) - U32(U32(value14 == 103u) & U32(value12 != 0u));
    word0 = value7;
    if (S32(word0) < S32(((U32(S32((value6 - value13)) >> (2 & 31)) * 9u) - 9u))) {
        value10 = value7 + 9216u;
        value15 = sdiv<S32>(value10, 9u);
        value9 = U32(U32(U32(U32(U32(S32(value9) < 0) ? 4u : 292u) + frame) + (value15 << 2)) - 4048u);
        value7 = 10u;
        value10 = (value15 * 4294967287u) + value10;
        word0 = value10;
        if (S32(word0) <= 7) {
            do {
                value7 = value7 * 10u;
                ++value10;
                word0 = value10;
            } while (word0 != 8u);
        }
        value16 = load<U32>(value9, 0);
        value15 = udiv(value16, value7);
        value10 = value15 * value7;
        word0 = value16 == value10;
        value20 = value9 + 4u;
        if (word0 & U32(value20 == value6)) goto done31;
        value16 = value16 - value10;
        if (!(value15 & 1u)) {
            arg2 = 9007199254740992.0;
            if (value7 != 1000000000u) goto done32;
            if (value8 >= value9) goto done32;
            if (!(U32(load<U8>((value9 - 4u), 0u)) & 1u)) goto done32;
        }
        arg2 = 9007199254740994.0;
    done32:;
        decimal1 = U32(value6 == value20) ? 1.0 : 1.5;
        value20 = value7 >> 1;
        value24 = U32(value16 < value20) ? 0.5 : (U32(value16 == value20) ? decimal1 : 1.5);
        if (value21) goto done34;
        if (U32(load<U8>(value19, 0)) != 45u) goto done34;
        value24 = -value24;
        arg2 = -arg2;
    done34:;
        store<U32>(value9, 0, value10);
        if ((arg2 + value24) == arg2) goto done31;
        arg4 = value7 + value10;
        store<U32>(value9, 0, arg4);
        if (arg4 >= 1000000000u) {
            do {
                store<U32>(value9, 0, 0u);
                value9 = value9 - 4u;
                if (value8 > value9) {
                    value8 = value8 - 4u;
                    store<U32>(value8, 0, 0u);
                }
                arg4 = load<U32>(value9, 0) + 1u;
                store<U32>(value9, 0, arg4);
            } while (arg4 > 999999999u);
        }
        arg4 = U32(S32((value13 - value8)) >> (2 & 31)) * 9u;
        value7 = 10u;
        value10 = load<U32>(value8, 0);
        word0 = value10;
        if (word0 < 10u) goto done31;
        do {
            ++arg4;
            value7 = value7 * 10u;
            word1 = value7;
        } while (value10 >= word1);
    done31:;
        value7 = value9 + 4u;
        value6 = U32(U32(value6 > value7) ? value7 : value6);
    }
    do {
        value7 = value6;
        value10 = value7 <= value8;
        word0 = value10;
        if (!(!word0)) goto branch40;
        value6 = value7 - 4u;
        word0 = value6;
    } while (!load<U32>(word0, 0));
branch40:;
    if (value14 != 103u) {
        value9 = arg5 & 8u;
        goto done41;
    }
    value6 = value12 ? value12 : 1u;
    value9 = U32(S32(value6) > S32(arg4)) & U32(S32(arg4) > (-5));
    value12 = (value9 ? (arg4 ^ 4294967295u) : 4294967295u) + value6;
    arg6 = (value9 ? 4294967295u : 4294967294u) + arg6;
    value9 = arg5 & 8u;
    if (value9) goto done41;
    value6 = 4294967287u;
    if (value10) goto done43;
    value14 = load<U32>((value7 - 4u), 0u);
    if (!value14) goto done43;
    value10 = 10u;
    value6 = 0u;
    if (urem(value14, 10u)) goto done43;
    do {
        value9 = value6;
        value6 = value9 + 1u;
        value10 = value10 * 10u;
        word1 = value10;
    } while (!urem(value14, word1));
    value6 = value9 ^ 4294967295u;
done43:;
    value10 = U32(S32((value7 - value13)) >> (2 & 31)) * 9u;
    if ((arg6 & 4294967263u) == 70u) {
        value9 = 0u;
        value6 = (value6 + value10) - 9u;
        value6 = U32(S32(value6) > 0) ? value6 : 0u;
        value12 = U32(U32(S32(value6) > S32(value12)) ? value12 : value6);
        goto done41;
    }
    value9 = 0u;
    value6 = ((arg4 + value10) + value6) - 9u;
    value6 = U32(S32(value6) > 0) ? value6 : 0u;
    value12 = U32(U32(S32(value6) > S32(value12)) ? value12 : value6);
done41:;
    value10 = 4294967295u;
    value16 = value9 | value12;
    if (S32(value12) > S32((value16 ? 2147483645u : 2147483646u))) goto done5;
    value14 = U32(U32(value12 + U32(value16 != 0u)) + 1u);
    value21 = arg6 & 4294967263u;
    if (value21 == 70u) {
        if (S32(arg4) > S32((value14 ^ 2147483647u))) goto done5;
        value6 = U32(U32(S32(arg4) > 0) ? arg4 : 0u);
        goto done46;
    }
    value6 = S32(arg4) >> (31 & 31);
    value6 = recordwriters923((U64(((arg4 ^ value6) - value6))), value18);
    word1 = value6;
    if (S32((value18 - word1)) <= 1) {
        do {
            --value6;
            store<U8>(value6, 0, 48u);
        } while (S32((value18 - value6)) < 2);
    }
    value15 = value6 - 2u;
    store<U8>(value15, 0, arg6);
    store<U8>((value6 - 1u), 0u, U32(U32(S32(arg4) < 0) ? 45u : 43u));
    value6 = value18 - value15;
    word0 = value6;
    if (S32(word0) > S32((value14 ^ 2147483647u))) goto done5;
done46:;
    arg4 = value6 + value14;
    word0 = arg4;
    if (S32(word0) > S32((value17 ^ 2147483647u))) goto done5;
    arg6 = arg4 + value17;
    buffers603(arg1, 32u, arg3, arg6, arg5);
    recordreaders591(arg1, value19, value17);
    buffers603(arg1, 48u, arg3, arg6, (arg5 ^ 65536u));
    if (value21 == 70u) {
        value6 = frame + 16u;
        arg4 = value6 | 8u;
        value9 = value6 | 9u;
        value10 = U32(value8 > value13) ? value13 : value8;
        value8 = value10;
        word0 = value8;
        do {
            wide0 = load<U32>(value8, 0);
            value6 = recordwriters923(wide0, value9);
            if (value8 != value10) {
                if (value6 <= (frame + 16u)) goto done55;
                do {
                    --value6;
                    store<U8>(value6, 0, 48u);
                } while (value6 > (frame + 16u));
                goto done55;
            }
            if (value6 != value9) goto done55;
            store<U8>(frame, 24, 48u);
            value6 = arg4;
        done55:;
            recordreaders591(arg1, value6, (value9 - value6));
            value8 = value8 + 4u;
            word0 = value8;
        } while (word0 <= value13);
        if (value16) {
            recordreaders591(arg1, 424064u, 1u);
        }
        if (value7 <= value8) goto done52;
        if (S32(value12) <= 0) goto done52;
        do {
            wide0 = load<U32>(value8, 0);
            value6 = recordwriters923(wide0, value9);
            word0 = value6;
            if (word0 > (frame + 16u)) {
                do {
                    --value6;
                    store<U8>(value6, 0, 48u);
                } while (value6 > (frame + 16u));
            }
            recordreaders591(arg1, value6, U32(U32(S32(value12) < 9) ? value12 : 9u));
            value6 = value12 - 9u;
            value8 = value8 + 4u;
            word0 = value8;
            if (word0 >= value7) goto done51;
            arg4 = U32(S32(value12) > 9);
            value12 = value6;
        } while (arg4);
        goto done51;
    }
    if (S32(value12) < 0) goto done62;
    value10 = U32(U32(value7 > value8) ? value7 : (value8 + 4u));
    value6 = frame + 16u;
    arg4 = value6 | 8u;
    value13 = value6 | 9u;
    value7 = value8;
    do {
        wide1 = load<U32>(value7, 0);
        value6 = recordwriters923(wide1, value13);
        word1 = value6;
        if (value13 == word1) {
            store<U8>(frame, 24, 48u);
            value6 = arg4;
        }
        if (value7 != value8) {
            if (value6 <= (frame + 16u)) goto done65;
            do {
                --value6;
                store<U8>(value6, 0, 48u);
            } while (value6 > (frame + 16u));
            goto done65;
        }
        recordreaders591(arg1, value6, 1u);
        ++value6;
        if (!(value9 | value12)) goto done65;
        recordreaders591(arg1, 424064u, 1u);
    done65:;
        word1 = value6;
        value6 = value13 - value6;
        recordreaders591(arg1, word1, U32(U32(S32(value6) > S32(value12)) ? value12 : value6));
        value12 = value12 - value6;
        value7 = value7 + 4u;
        word0 = value7;
        if (word0 >= value10) goto done62;
    } while (S32(value12) >= 0);
done62:;
    buffers603(arg1, 48u, (value12 + 18u), 18u, 0u);
    recordreaders591(arg1, value15, (value18 - value15));
    goto done50;
done52:;
    value6 = value12;
done51:;
    buffers603(arg1, 48u, (value6 + 9u), 9u, 0u);
done50:;
    buffers603(arg1, 32u, arg3, arg6, (arg5 ^ 8192u));
    value10 = U32(U32(S32(arg3) < S32(arg6)) ? arg6 : arg3);
    goto done5;
done7:;
    value8 = value19 + (U32(S32((arg6 << 26)) >> (31 & 31)) & 9u);
    if (arg4 > 11u) goto done68;
    value6 = 12u - arg4;
    value24 = 16.0;
    do {
        value24 = value24 * 16.0;
        --value6;
    } while (value6);
    if (U32(load<U8>(value8, 0)) == 45u) {
        arg2 = -(value24 + ((-arg2) - value24));
        goto done68;
    }
    arg2 = (arg2 + value24) - value24;
done68:;
    value12 = value17 | 2u;
    value13 = arg6 & 32u;
    value7 = load<U32>(frame, 44);
    value6 = S32(value7) >> (31 & 31);
    value6 = recordwriters923((U64(((value7 ^ value6) - value6))), value18);
    word1 = value6;
    if (value18 == word1) {
        store<U8>(frame, 15, 48u);
        value6 = frame + 15u;
    }
    value9 = value6 - 2u;
    store<U8>(value9, 0, (arg6 + 15u));
    store<U8>((value6 - 1u), 0u, U32(U32(S32(value7) < 0) ? 45u : 43u));
    value6 = arg5 & 8u;
    value7 = frame + 16u;
    do {
        arg6 = value7;
        word0 = arg6;
        if (__builtin_fabs(arg2) < 2147483648.0) {
            word1 = __builtin_wasm_trunc_s_i32_f64(arg2);
            goto done73;
        }
        word1 = 2147483648u;
    done73:;
        value7 = word1;
        store<U8>(word0, 0, (U32(load<U8>((word1 + 4597056u), 0u)) | value13));
        arg2 = (arg2 - F64(S32(value7))) * 16.0;
        value7 = arg6 + 1u;
        word0 = value7;
        if ((word0 - (frame + 16u)) != 1u) goto done75;
        if (value6) goto done76;
        if (S32(arg4) > 0) goto done76;
        if (arg2 == 0.0) goto done75;
    done76:;
        store<U8>(arg6, 1, 46u);
        value7 = arg6 + 2u;
    done75:;
    } while (arg2 != 0.0);
    value10 = 4294967295u;
    arg6 = value18 - value9;
    value6 = value12 + arg6;
    word1 = value6;
    if (S32((2147483645u - word1)) < S32(arg4)) goto done5;
    word0 = arg1;
    word1 = 32u;
    word2 = arg3;
    word3 = value6;
    if (!arg4) goto done78;
    if (S32((((frame + 16u) ^ 4294967294u) + value7)) >= S32(arg4)) goto done78;
    value7 = value7 - (frame + 16u);
    word4 = arg4 + 2u;
    goto done77;
done78:;
    value7 = value7 - (frame + 16u);
    word4 = value7;
done77:;
    value13 = word4;
    arg4 = word3 + word4;
    buffers603(word0, word1, word2, arg4, arg5);
    recordreaders591(arg1, value8, value12);
    buffers603(arg1, 48u, arg3, arg4, (arg5 ^ 65536u));
    recordreaders591(arg1, (frame + 16u), value7);
    buffers603(arg1, 48u, (value13 - value7), 0u, 0u);
    recordreaders591(arg1, value9, arg6);
    buffers603(arg1, 32u, arg3, arg4, (arg5 ^ 8192u));
    value10 = U32(U32(S32(arg3) < S32(arg4)) ? arg4 : arg3);
done5:;
    clientmem::popframe(frame, 560);
    return value10;
}

// 原函式 3033
U32 recordwriters3033(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0;
    arg1 = stackptr + 4294967232u;
    stackptr = arg1;
    arg2 = load<U32>(6563508u, 0);
    if (arg2) {
        if ((U32(load<U8>(arg2, 0)) & 2u)) goto done2;
    }
    store<U32>(arg1, 8, 257u);
    word0 = pushevent((arg1 + 8u));
done2:;
    clientmem::popframe(arg1, 64);
    return 4601969u;
}

// 原函式 3036
U32 recordwriters3036(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0, word1;
    if (load<U32>(arg2, 0)) {
        arg1 = load<U32>(arg3, 4);
        word1 = load<U32>(arg1, 48);
        store<U32>(arg1, 48, (word1 | load<U32>(arg3, 24)));
        store<U32>(arg3, 24, 0u);
        return 0u;
    }
    arg2 = load<U32>(arg3, 4);
    store<U32>(arg2, 48, (load<U32>(arg2, 48) & 4294963198u));
    arg1 = 0u;
    arg2 = displayindex(arg2);
    if (S32(arg2) >= 0) {
        word0 = load<U32>(6568176u, 0);
        arg1 = load<U32>(word0, 376) + (arg2 * 72u);
    }
    word0 = load<U32>(arg1, 60);
    if (word0 == load<U32>(arg3, 4)) {
        store<U32>(arg1, 60, 0u);
    }
    return 0u;
}

// 原函式 3040
U32 recordwriters3040(U32 arg1, U32 arg2, U32 arg3) {
    store<U32>(arg3, 32, load<U32>(arg2, 0));
    return 0u;
}

// 原函式 3054
void recordwriters3054(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    F32 value4 = 0, real1;
    U32 word0, word1;
    arg1 = load<U32>(arg2, 164);
    if (!arg1) goto done2;
    if (arg3) {
        word0 = arg3;
        real1 = load<F32>(arg1, 16);
        value4 = real1 * F32(S32(load<U32>(arg2, 24)));
        if (__builtin_fabsf(value4) < 2147483648.0f) {
            word1 = __builtin_wasm_trunc_s_i32_f32(value4);
            goto done4;
        }
        word1 = 2147483648u;
    done4:;
        store<U32>(word0, 0, word1);
    }
    if (!arg4) goto done2;
    word0 = arg4;
    real1 = load<F32>(arg1, 16);
    value4 = real1 * F32(S32(load<U32>(arg2, 28)));
    if (__builtin_fabsf(value4) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value4);
        goto done6;
    }
    word1 = 2147483648u;
done6:;
    store<U32>(word0, 0, word1);
done2:;
}

// 原函式 3066
void recordwriters3066(U32 arg1, U32 arg2) {
    arg1 = load<U32>(arg2, 164);
    indirect715(load<U32>(arg1, 8));
    store<U32>(arg1, 8, 0u);
}

// 原函式 3068
U32 recordwriters3068(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0;
    value5 = load<U32>(arg2, 164);
    indirect715(load<U32>(value5, 8));
    arg1 = load<U32>(6568176u, 0);
    if (!arg1) {
        sdlerror(399562u, 0u);
        goto done2;
    }
    if (load<U32>(arg2, 0) != (arg1 + 388u)) {
        sdlerror(365336u, 0u);
        goto done2;
    }
    arg1 = load<U32>(arg2, 28);
    value6 = load<U32>(arg2, 24);
done2:;
    arg2 = values1338(32u, 255u, 65280u, 16711680u, 0u);
    if (!arg2) {
        sdlerror(371760u, 0u);
        return 4294967295u;
    }
    arg1 = indirect1337(value6, arg1, arg2);
    if (!arg1) {
        return 4294967295u;
    }
    store<U32>(value5, 8, arg1);
    store<U32>(arg3, 0, 374740996u);
    store<U32>(arg4, 0, load<U32>(arg1, 20));
    store<U32>(arg5, 0, load<U32>(arg1, 16));
    return 0u;
}

// 原函式 3073
void recordwriters3073(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    U32 value25 = 0, value26 = 0, value27 = 0, value28 = 0, word0, word1;
    value4 = load<U32>(input, 28);
    value1 = value4 - 1u;
    store<U32>(input, 28, value1);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value16 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value17 = sdiv<S32>(word0, value4);
    if (!value4) goto branch2;
    value18 = U32(load<U8>(input, 63));
    value19 = U32(load<U8>(input, 62));
    value20 = U32(load<U8>(input, 61));
    value21 = U32(load<U8>(input, 60));
    value4 = load<U32>(input, 52);
    value22 = value4 & 48u;
    value23 = value4 & 2u;
    value24 = value4 & 1u;
    value25 = sdiv<S32>(value16, 2u);
    value13 = sdiv<S32>(value17, 2u);
    value26 = ((value4 & 240u) - 16u) >> 4;
    value10 = load<U32>(input, 20);
repeat3:;
    word0 = input;
    value14 = load<U32>(input, 24);
    if (!value14) goto branch4;
    value27 = value13 >> 16;
    value28 = load<U32>(input, 0);
    value11 = value10;
    value4 = value25;
repeat5:;
    word1 = (value28 + (load<U32>(input, 12) * value27)) + ((value4 >> 14) & 262140u);
    value1 = load<U32>(word1, 0);
    value8 = value1 >> 24;
    value9 = (value1 >> 8) & 255u;
    value6 = (value1 >> 16) & 255u;
    value2 = load<U32>(value11, 0);
    if (value24) {
        value8 = udiv((value8 * value19), 255u);
        value9 = udiv((value9 * value21), 255u);
        value6 = udiv((value6 * value20), 255u);
    }
    value5 = value1 & 255u;
    word1 = udiv((value5 * value18), 255u);
    value5 = value23 ? word1 : value5;
    value12 = value2 >> 8;
    value3 = value2 >> 16;
    if (!value22) goto done7;
    if (value5 > 254u) goto done7;
    value8 = udiv((value5 * value8), 255u);
    value6 = udiv((value5 * value6), 255u);
    value9 = udiv((value5 * value9), 255u);
done7:;
    --value14;
    value15 = value2 >> 24;
    value1 = value2 & 255u;
    value7 = value12 & 255u;
    value2 = value3 & 255u;
    switch (value26) {
        case 0: goto done12;
        case 1: goto done11;
        case 2: goto done8;
        case 3: goto done10;
        case 4: goto done8;
        case 5: goto done8;
        case 6: goto done8;
        case 7: goto done9;
        default: goto done8;
    }
done12:;
    value3 = 255u - value5;
    value15 = (udiv((value3 * value15), 255u)) + value5;
    value1 = value8 + (udiv((value1 * value3), 255u));
    value7 = value6 + (udiv((value3 * value7), 255u));
    value2 = value9 + (udiv((value2 * value3), 255u));
    goto done8;
done11:;
    value1 = value1 + value8;
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value3 = value6 + value7;
    value7 = U32(U32(value3 < 255u) ? value3 : 255u);
    value3 = value2 + value9;
    value2 = U32(U32(value3 < 255u) ? value3 : 255u);
    goto done8;
done10:;
    value1 = udiv((value1 * value8), 255u);
    value7 = udiv((value6 * value7), 255u);
    value2 = udiv((value2 * value9), 255u);
    goto done8;
done9:;
    value12 = 255u - value5;
    value1 = udiv(((value8 + value12) * value1), 255u);
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value3 = udiv(((value6 + value12) * value7), 255u);
    value7 = U32(U32(value3 < 255u) ? value3 : 255u);
    value3 = udiv(((value9 + value12) * value2), 255u);
    value2 = U32(U32(value3 < 255u) ? value3 : 255u);
done8:;
    store<U32>(value11, 0, ((((value7 << 8) | (value2 << 16)) | value1) | (value15 << 24)));
    value11 = value11 + 4u;
    value4 = value4 + value16;
    if (value14) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value4 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value13 = value13 + value17;
    value10 = value10 + load<U32>(input, 32);
    if (value4) goto repeat3;
    store<U32>(input, 20, value10);
branch2:;
}

// 原函式 3074
void recordwriters3074(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, word0;
    U32 word1;
    value4 = load<U32>(input, 28);
    value1 = value4 - 1u;
    store<U32>(input, 28, value1);
    if (!value4) goto branch2;
    value16 = U32(load<U8>(input, 63));
    value17 = U32(load<U8>(input, 62));
    value18 = U32(load<U8>(input, 61));
    value19 = U32(load<U8>(input, 60));
    value4 = load<U32>(input, 52);
    value20 = value4 & 48u;
    value21 = value4 & 2u;
    value22 = value4 & 1u;
    value23 = ((value4 & 240u) - 16u) >> 4;
    value10 = load<U32>(input, 20);
    value11 = load<U32>(input, 0);
repeat3:;
    value12 = value10;
    value4 = value11;
    word0 = input;
    value14 = load<U32>(input, 24);
    if (!value14) goto branch4;
repeat5:;
    value2 = load<U32>(value12, 0);
    value1 = load<U32>(value4, 0);
    value8 = value1 >> 24;
    value9 = (value1 >> 8) & 255u;
    value6 = (value1 >> 16) & 255u;
    if (value22) {
        value8 = udiv((value8 * value17), 255u);
        value9 = udiv((value9 * value19), 255u);
        value6 = udiv((value6 * value18), 255u);
    }
    value5 = value1 & 255u;
    word1 = udiv((value5 * value16), 255u);
    value5 = value21 ? word1 : value5;
    value13 = value2 >> 8;
    value3 = value2 >> 16;
    if (!value20) goto done7;
    if (value5 > 254u) goto done7;
    value8 = udiv((value5 * value8), 255u);
    value6 = udiv((value5 * value6), 255u);
    value9 = udiv((value5 * value9), 255u);
done7:;
    --value14;
    value15 = value2 >> 24;
    value1 = value2 & 255u;
    value7 = value13 & 255u;
    value2 = value3 & 255u;
    switch (value23) {
        case 0: goto done12;
        case 1: goto done11;
        case 2: goto done8;
        case 3: goto done10;
        case 4: goto done8;
        case 5: goto done8;
        case 6: goto done8;
        case 7: goto done9;
        default: goto done8;
    }
done12:;
    value3 = 255u - value5;
    value15 = (udiv((value3 * value15), 255u)) + value5;
    value1 = value8 + (udiv((value1 * value3), 255u));
    value7 = value6 + (udiv((value3 * value7), 255u));
    value2 = value9 + (udiv((value2 * value3), 255u));
    goto done8;
done11:;
    value1 = value1 + value8;
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value3 = value6 + value7;
    value7 = U32(U32(value3 < 255u) ? value3 : 255u);
    value3 = value2 + value9;
    value2 = U32(U32(value3 < 255u) ? value3 : 255u);
    goto done8;
done10:;
    value1 = udiv((value1 * value8), 255u);
    value7 = udiv((value6 * value7), 255u);
    value2 = udiv((value2 * value9), 255u);
    goto done8;
done9:;
    value13 = 255u - value5;
    value1 = udiv(((value8 + value13) * value1), 255u);
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value3 = udiv(((value6 + value13) * value7), 255u);
    value7 = U32(U32(value3 < 255u) ? value3 : 255u);
    value3 = udiv(((value9 + value13) * value2), 255u);
    value2 = U32(U32(value3 < 255u) ? value3 : 255u);
done8:;
    store<U32>(value12, 0, ((((value7 << 8) | (value2 << 16)) | value1) | (value15 << 24)));
    value12 = value12 + 4u;
    value4 = value4 + 4u;
    if (value14) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value4 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value10 = value10 + load<U32>(input, 32);
    value11 = value11 + load<U32>(input, 12);
    if (value4) goto repeat3;
    store<U32>(input, 20, value10);
    store<U32>(input, 0, value11);
branch2:;
}

// 原函式 3075
void recordwriters3075(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, word0, word1, word3;
    value1 = load<U32>(input, 28);
    value2 = value1 - 1u;
    store<U32>(input, 28, value2);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value10 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value11 = sdiv<S32>(word0, value1);
    if (value1) {
        value12 = U32(load<U8>(input, 63));
        value13 = U32(load<U8>(input, 62));
        value14 = U32(load<U8>(input, 61));
        value15 = U32(load<U8>(input, 60));
        value1 = load<U32>(input, 52);
        value16 = value1 & 2u;
        value17 = value1 & 1u;
        value18 = sdiv<S32>(value10, 2u);
        value5 = sdiv<S32>(value11, 2u);
        value3 = load<U32>(input, 20);
        do {
            word0 = input;
            value6 = load<U32>(input, 24);
            if (value6) {
                value19 = value5 >> 16;
                value20 = load<U32>(input, 0);
                value7 = value3;
                value1 = value18;
                do {
                    word1 = (value20 + (load<U32>(input, 12) * value19)) + ((value1 >> 14) & 262140u);
                    value2 = load<U32>(word1, 0);
                    value8 = value2 >> 24;
                    value9 = (value2 >> 8) & 255u;
                    value4 = (value2 >> 16) & 255u;
                    if (value17) {
                        value8 = udiv((value8 * value13), 255u);
                        value9 = udiv((value9 * value15), 255u);
                        value4 = udiv((value4 * value14), 255u);
                    }
                    value2 = value2 & 255u;
                    --value6;
                    word3 = udiv((value2 * value12), 255u);
                    store<U32>(value7, 0, ((((value4 << 8) | value8) | (value9 << 16)) | ((value16 ? word3 : value2) << 24)));
                    value7 = value7 + 4u;
                    value1 = value1 + value10;
                } while (value6);
                word1 = load<U32>(input, 28);
                goto done4;
            }
            word1 = value2;
        done4:;
            value1 = word1;
            value2 = word1 - 1u;
            store<U32>(word0, 28, value2);
            value5 = value5 + value11;
            value3 = value3 + load<U32>(input, 32);
        } while (value1);
        store<U32>(input, 20, value3);
    }
}

// 原函式 3076
void recordwriters3076(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, word0, word1, word3;
    value1 = load<U32>(input, 28);
    value2 = value1 - 1u;
    store<U32>(input, 28, value2);
    if (value1) {
        value10 = U32(load<U8>(input, 63));
        value11 = U32(load<U8>(input, 62));
        value12 = U32(load<U8>(input, 61));
        value13 = U32(load<U8>(input, 60));
        value1 = load<U32>(input, 52);
        value14 = value1 & 2u;
        value15 = value1 & 1u;
        value3 = load<U32>(input, 20);
        value4 = load<U32>(input, 0);
        do {
            value6 = value3;
            value1 = value4;
            word0 = input;
            value7 = load<U32>(input, 24);
            if (value7) {
                do {
                    value2 = load<U32>(value1, 0);
                    value8 = value2 >> 24;
                    value9 = (value2 >> 8) & 255u;
                    value5 = (value2 >> 16) & 255u;
                    if (value15) {
                        value8 = udiv((value8 * value11), 255u);
                        value9 = udiv((value9 * value13), 255u);
                        value5 = udiv((value5 * value12), 255u);
                    }
                    --value7;
                    value2 = value2 & 255u;
                    word3 = udiv((value2 * value10), 255u);
                    store<U32>(value6, 0, ((((value5 << 8) | (value9 << 16)) | value8) | ((value14 ? word3 : value2) << 24)));
                    value6 = value6 + 4u;
                    value1 = value1 + 4u;
                } while (value7);
                word1 = load<U32>(input, 28);
                goto done4;
            }
            word1 = value2;
        done4:;
            value1 = word1;
            value2 = word1 - 1u;
            store<U32>(word0, 28, value2);
            value3 = value3 + load<U32>(input, 32);
            value4 = value4 + load<U32>(input, 12);
        } while (value1);
        store<U32>(input, 20, value3);
        store<U32>(input, 0, value4);
    }
}

// 原函式 3077
void recordwriters3077(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, word0, word1;
    value5 = load<U32>(input, 28);
    value6 = value5 - 1u;
    store<U32>(input, 28, value6);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value15 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value16 = sdiv<S32>(word0, value5);
    if (!value5) goto branch2;
    value5 = load<U32>(input, 52);
    value17 = value5 & 48u;
    value18 = sdiv<S32>(value15, 2u);
    value12 = sdiv<S32>(value16, 2u);
    value19 = ((value5 & 240u) - 16u) >> 4;
    value5 = load<U32>(input, 20);
repeat3:;
    word0 = input;
    value13 = load<U32>(input, 24);
    if (!value13) goto branch4;
    value20 = value12 >> 16;
    value21 = load<U32>(input, 0);
    value6 = value5;
    value11 = value18;
repeat5:;
    word1 = (value21 + (load<U32>(input, 12) * value20)) + ((value11 >> 14) & 262140u);
    value1 = load<U32>(word1, 0);
    value4 = value1 & 255u;
    value8 = value1 >> 24;
    value9 = (value1 >> 8) & 255u;
    value10 = (value1 >> 16) & 255u;
    value1 = load<U32>(value6, 0);
    value2 = value1 >> 8;
    value3 = value1 >> 16;
    if (!value17) goto done6;
    if (value4 == 255u) goto done6;
    value8 = udiv((value4 * value8), 255u);
    value10 = udiv((value4 * value10), 255u);
    value9 = udiv((value4 * value9), 255u);
done6:;
    --value13;
    value7 = value1 >> 24;
    value1 = value1 & 255u;
    value2 = value2 & 255u;
    value3 = value3 & 255u;
    switch (value19) {
        case 0: goto done11;
        case 1: goto done10;
        case 2: goto done7;
        case 3: goto done9;
        case 4: goto done7;
        case 5: goto done7;
        case 6: goto done7;
        case 7: goto done8;
        default: goto done7;
    }
done11:;
    value14 = value4 ^ 255u;
    value7 = value4 + (udiv((value14 * value7), 255u));
    value1 = value8 + (udiv((value1 * value14), 255u));
    value2 = value10 + (udiv((value2 * value14), 255u));
    value3 = value9 + (udiv((value3 * value14), 255u));
    goto done7;
done10:;
    value1 = value1 + value8;
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value2 = value2 + value10;
    value2 = U32(U32(value2 < 255u) ? value2 : 255u);
    value3 = value3 + value9;
    value3 = U32(U32(value3 < 255u) ? value3 : 255u);
    goto done7;
done9:;
    value1 = udiv(((value1 * value8) & 65535u), 255u);
    value2 = udiv(((value2 * value10) & 65535u), 255u);
    value3 = udiv(((value3 * value9) & 65535u), 255u);
    goto done7;
done8:;
    word1 = value4;
    value4 = value4 ^ 255u;
    value7 = udiv(((word1 + value4) * value7), 255u);
    value7 = U32(U32(value7 < 255u) ? value7 : 255u);
    value1 = udiv(((value4 + value8) * value1), 255u);
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value2 = udiv(((value4 + value10) * value2), 255u);
    value2 = U32(U32(value2 < 255u) ? value2 : 255u);
    value3 = udiv(((value4 + value9) * value3), 255u);
    value3 = U32(U32(value3 < 255u) ? value3 : 255u);
done7:;
    store<U32>(value6, 0, ((((value2 << 8) | (value3 << 16)) | value1) | (value7 << 24)));
    value6 = value6 + 4u;
    value11 = value11 + value15;
    if (value13) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value6;
done4:;
    value11 = word1;
    value6 = word1 - 1u;
    store<U32>(word0, 28, value6);
    value12 = value12 + value16;
    value5 = value5 + load<U32>(input, 32);
    if (value11) goto repeat3;
    store<U32>(input, 20, value5);
branch2:;
}

// 原函式 3078
void recordwriters3078(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0, word1;
    store<U32>(arg1, 0, 1115815936u);
    store<U8>(arg1, 4, 0u);
    arg3 = load<U32>(arg3, 4);
    if (!arg3) goto done2;
    word0 = arg1;
    arg3 = load<U32>(arg3, 20);
    if (arg3 & 1u) {
        word1 = arg2 + 44u;
        goto done3;
    }
    if (!(arg3 & 2u)) goto done2;
    word1 = arg2 + 48u;
done3:;
    store<F32>(word0, 0, load<F32>(word1, 0));
done2:;
}

// 原函式 3079
void recordwriters3079(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, word0, word1;
    value5 = load<U32>(input, 28);
    value1 = value5 - 1u;
    store<U32>(input, 28, value1);
    if (!value5) goto branch2;
    value5 = load<U32>(input, 52);
    value15 = value5 & 48u;
    value16 = ((value5 & 240u) - 16u) >> 4;
    value5 = load<U32>(input, 20);
    value12 = load<U32>(input, 0);
repeat3:;
    value7 = value5;
    value13 = value12;
    word0 = input;
    value14 = load<U32>(input, 24);
    if (!value14) goto branch4;
repeat5:;
    value1 = load<U32>(value13, 0);
    value4 = value1 & 255u;
    value8 = value1 >> 24;
    value2 = load<U32>(value7, 0);
    value3 = value2 >> 8;
    value11 = value2 >> 16;
    value9 = (value1 >> 8) & 255u;
    value10 = (value1 >> 16) & 255u;
    if (!value15) goto done6;
    if (value4 == 255u) goto done6;
    value8 = udiv((value4 * value8), 255u);
    value10 = udiv((value4 * value10), 255u);
    value9 = udiv((value4 * value9), 255u);
done6:;
    --value14;
    value6 = value2 >> 24;
    value1 = value2 & 255u;
    value2 = value3 & 255u;
    value3 = value11 & 255u;
    switch (value16) {
        case 0: goto done11;
        case 1: goto done10;
        case 2: goto done7;
        case 3: goto done9;
        case 4: goto done7;
        case 5: goto done7;
        case 6: goto done7;
        case 7: goto done8;
        default: goto done7;
    }
done11:;
    value11 = value4 ^ 255u;
    value6 = value4 + (udiv((value11 * value6), 255u));
    value1 = value8 + (udiv((value1 * value11), 255u));
    value2 = value10 + (udiv((value2 * value11), 255u));
    value3 = value9 + (udiv((value3 * value11), 255u));
    goto done7;
done10:;
    value1 = value1 + value8;
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value2 = value2 + value10;
    value2 = U32(U32(value2 < 255u) ? value2 : 255u);
    value3 = value3 + value9;
    value3 = U32(U32(value3 < 255u) ? value3 : 255u);
    goto done7;
done9:;
    value1 = udiv(((value1 * value8) & 65535u), 255u);
    value2 = udiv(((value2 * value10) & 65535u), 255u);
    value3 = udiv(((value3 * value9) & 65535u), 255u);
    goto done7;
done8:;
    word1 = value4;
    value4 = value4 ^ 255u;
    value6 = udiv(((word1 + value4) * value6), 255u);
    value6 = U32(U32(value6 < 255u) ? value6 : 255u);
    value1 = udiv(((value4 + value8) * value1), 255u);
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value2 = udiv(((value4 + value10) * value2), 255u);
    value2 = U32(U32(value2 < 255u) ? value2 : 255u);
    value3 = udiv(((value4 + value9) * value3), 255u);
    value3 = U32(U32(value3 < 255u) ? value3 : 255u);
done7:;
    store<U32>(value7, 0, ((((value2 << 8) | (value3 << 16)) | value1) | (value6 << 24)));
    value7 = value7 + 4u;
    value13 = value13 + 4u;
    if (value14) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value7 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value5 = value5 + load<U32>(input, 32);
    value12 = value12 + load<U32>(input, 12);
    if (value7) goto repeat3;
    store<U32>(input, 20, value5);
    store<U32>(input, 0, value12);
branch2:;
}

// 原函式 3080
void recordwriters3080(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, word0, word1, word2;
    value1 = load<U32>(input, 28);
    value3 = value1 - 1u;
    store<U32>(input, 28, value3);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value5 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value10 = sdiv<S32>(word0, value1);
    if (value1) {
        value6 = sdiv<S32>(value10, 2u);
        value11 = sdiv<S32>(value5, 2u);
        value12 = value11 + value5;
        value13 = (value11 >> 14) & 262140u;
        value4 = load<U32>(input, 20);
        do {
            word0 = input;
            value2 = load<U32>(input, 24);
            if (value2) {
                value7 = value6 >> 16;
                value8 = load<U32>(input, 0);
                value9 = value2;
                value3 = value4;
                value1 = value11;
                if (value2 & 1u) {
                    word2 = (value8 + value13) + (load<U32>(input, 12) * value7);
                    value1 = load<U32>(word2, 0);
                    word2 = (value1 << 24) | ((value1 << 8) & 16711680u);
                    store<U32>(value4, 0, (word2 | (((value1 >> 8) & 65280u) | (value1 >> 24))));
                    value3 = value4 + 4u;
                    value9 = value2 - 1u;
                    value1 = value12;
                }
                if (value2 != 1u) {
                    do {
                        word2 = (value8 + (load<U32>(input, 12) * value7)) + ((value1 >> 14) & 262140u);
                        value2 = load<U32>(word2, 0);
                        word2 = (value2 << 24) | ((value2 << 8) & 16711680u);
                        store<U32>(value3, 0, (word2 | (((value2 >> 8) & 65280u) | (value2 >> 24))));
                        value1 = value1 + value5;
                        word2 = (value8 + (load<U32>(input, 12) * value7)) + ((value1 >> 14) & 262140u);
                        value2 = load<U32>(word2, 0);
                        word2 = (value2 << 24) | ((value2 << 8) & 16711680u);
                        store<U32>(value3, 4, (word2 | (((value2 >> 8) & 65280u) | (value2 >> 24))));
                        value3 = value3 + 8u;
                        value1 = value1 + value5;
                        value9 = value9 - 2u;
                    } while (value9);
                }
                word1 = load<U32>(input, 28);
                goto done4;
            }
            word1 = value3;
        done4:;
            value1 = word1;
            value3 = word1 - 1u;
            store<U32>(word0, 28, value3);
            value6 = value6 + value10;
            value4 = value4 + load<U32>(input, 32);
        } while (value1);
        store<U32>(input, 20, value4);
    }
}

// 原函式 3081
void recordwriters3081(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    U32 value25 = 0, value26 = 0, word0, word1;
    value3 = load<U32>(input, 28);
    value1 = value3 - 1u;
    store<U32>(input, 28, value1);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value14 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value15 = sdiv<S32>(word0, value3);
    if (!value3) goto branch2;
    value16 = U32(load<U8>(input, 63));
    value17 = U32(load<U8>(input, 62));
    value18 = U32(load<U8>(input, 61));
    value19 = U32(load<U8>(input, 60));
    value3 = load<U32>(input, 52);
    value20 = value3 & 48u;
    value21 = value3 & 2u;
    value22 = value3 & 1u;
    value23 = sdiv<S32>(value14, 2u);
    value12 = sdiv<S32>(value15, 2u);
    value24 = ((value3 & 240u) - 16u) >> 4;
    value9 = load<U32>(input, 20);
repeat3:;
    word0 = input;
    value13 = load<U32>(input, 24);
    if (!value13) goto branch4;
    value25 = value12 >> 16;
    value26 = load<U32>(input, 0);
    value10 = value9;
    value3 = value23;
repeat5:;
    word1 = (value26 + (load<U32>(input, 12) * value25)) + ((value3 >> 14) & 262140u);
    value1 = load<U32>(word1, 0);
    value7 = value1 >> 24;
    value8 = (value1 >> 8) & 255u;
    value5 = (value1 >> 16) & 255u;
    value2 = load<U32>(value10, 0);
    if (value22) {
        value7 = udiv((value7 * value17), 255u);
        value8 = udiv((value8 * value19), 255u);
        value5 = udiv((value5 * value18), 255u);
    }
    value1 = value1 & 255u;
    word1 = udiv((value1 * value16), 255u);
    value1 = value21 ? word1 : value1;
    value4 = value2 >> 8;
    value11 = value2 >> 16;
    if (!value20) goto done7;
    if (value1 > 254u) goto done7;
    value7 = udiv((value1 * value7), 255u);
    value5 = udiv((value1 * value5), 255u);
    value8 = udiv((value1 * value8), 255u);
done7:;
    --value13;
    value6 = value2 & 255u;
    value2 = value4 & 255u;
    value4 = value11 & 255u;
    switch (value24) {
        case 0: goto done12;
        case 1: goto done11;
        case 2: goto done8;
        case 3: goto done10;
        case 4: goto done8;
        case 5: goto done8;
        case 6: goto done8;
        case 7: goto done9;
        default: goto done8;
    }
done12:;
    value1 = 255u - value1;
    value4 = value7 + (udiv((value1 * value4), 255u));
    value2 = value5 + (udiv((value1 * value2), 255u));
    value6 = value8 + (udiv((value1 * value6), 255u));
    goto done8;
done11:;
    value1 = value4 + value7;
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value2 + value5;
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value6 + value8;
    value6 = U32(U32(value1 < 255u) ? value1 : 255u);
    goto done8;
done10:;
    value4 = udiv((value4 * value7), 255u);
    value2 = udiv((value2 * value5), 255u);
    value6 = udiv((value6 * value8), 255u);
    goto done8;
done9:;
    value11 = 255u - value1;
    value1 = udiv(((value7 + value11) * value4), 255u);
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value5 + value11) * value2), 255u);
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value8 + value11) * value6), 255u);
    value6 = U32(U32(value1 < 255u) ? value1 : 255u);
done8:;
    store<U32>(value10, 0, (((value2 << 8) | value6) | (value4 << 16)));
    value10 = value10 + 4u;
    value3 = value3 + value14;
    if (value13) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value3 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value12 = value12 + value15;
    value9 = value9 + load<U32>(input, 32);
    if (value3) goto repeat3;
    store<U32>(input, 20, value9);
branch2:;
}

// 原函式 3082
void recordwriters3082(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, word0, word1;
    value3 = load<U32>(input, 28);
    value1 = value3 - 1u;
    store<U32>(input, 28, value1);
    if (!value3) goto branch2;
    value14 = U32(load<U8>(input, 63));
    value15 = U32(load<U8>(input, 62));
    value16 = U32(load<U8>(input, 61));
    value17 = U32(load<U8>(input, 60));
    value3 = load<U32>(input, 52);
    value18 = value3 & 48u;
    value19 = value3 & 2u;
    value20 = value3 & 1u;
    value21 = ((value3 & 240u) - 16u) >> 4;
    value9 = load<U32>(input, 20);
    value10 = load<U32>(input, 0);
repeat3:;
    value11 = value9;
    value3 = value10;
    word0 = input;
    value13 = load<U32>(input, 24);
    if (!value13) goto branch4;
repeat5:;
    value2 = load<U32>(value11, 0);
    value1 = load<U32>(value3, 0);
    value7 = value1 >> 24;
    value8 = (value1 >> 8) & 255u;
    value5 = (value1 >> 16) & 255u;
    if (value20) {
        value7 = udiv((value7 * value15), 255u);
        value8 = udiv((value8 * value17), 255u);
        value5 = udiv((value5 * value16), 255u);
    }
    value1 = value1 & 255u;
    word1 = udiv((value1 * value14), 255u);
    value1 = value19 ? word1 : value1;
    value4 = value2 >> 8;
    value12 = value2 >> 16;
    if (!value18) goto done7;
    if (value1 > 254u) goto done7;
    value7 = udiv((value1 * value7), 255u);
    value5 = udiv((value1 * value5), 255u);
    value8 = udiv((value1 * value8), 255u);
done7:;
    --value13;
    value6 = value2 & 255u;
    value2 = value4 & 255u;
    value4 = value12 & 255u;
    switch (value21) {
        case 0: goto done12;
        case 1: goto done11;
        case 2: goto done8;
        case 3: goto done10;
        case 4: goto done8;
        case 5: goto done8;
        case 6: goto done8;
        case 7: goto done9;
        default: goto done8;
    }
done12:;
    value1 = 255u - value1;
    value4 = value7 + (udiv((value1 * value4), 255u));
    value2 = value5 + (udiv((value1 * value2), 255u));
    value6 = value8 + (udiv((value1 * value6), 255u));
    goto done8;
done11:;
    value1 = value4 + value7;
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value2 + value5;
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value6 + value8;
    value6 = U32(U32(value1 < 255u) ? value1 : 255u);
    goto done8;
done10:;
    value4 = udiv((value4 * value7), 255u);
    value2 = udiv((value2 * value5), 255u);
    value6 = udiv((value6 * value8), 255u);
    goto done8;
done9:;
    value12 = 255u - value1;
    value1 = udiv(((value7 + value12) * value4), 255u);
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value5 + value12) * value2), 255u);
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value8 + value12) * value6), 255u);
    value6 = U32(U32(value1 < 255u) ? value1 : 255u);
done8:;
    store<U32>(value11, 0, (((value2 << 8) | value6) | (value4 << 16)));
    value11 = value11 + 4u;
    value3 = value3 + 4u;
    if (value13) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value3 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value9 = value9 + load<U32>(input, 32);
    value10 = value10 + load<U32>(input, 12);
    if (value3) goto repeat3;
    store<U32>(input, 20, value9);
    store<U32>(input, 0, value10);
branch2:;
}

// 原函式 3083
void recordwriters3083(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, word0;
    U32 word1;
    value1 = load<U32>(input, 28);
    value2 = value1 - 1u;
    store<U32>(input, 28, value2);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value9 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value10 = sdiv<S32>(word0, value1);
    if (value1) {
        value11 = U32(load<U8>(input, 62));
        value12 = U32(load<U8>(input, 61));
        value13 = U32(load<U8>(input, 60));
        value14 = load<U32>(input, 52) & 1u;
        value15 = sdiv<S32>(value9, 2u);
        value6 = sdiv<S32>(value10, 2u);
        value1 = load<U32>(input, 20);
        do {
            word0 = input;
            value7 = load<U32>(input, 24);
            if (value7) {
                value16 = value6 >> 16;
                value17 = load<U32>(input, 0);
                value2 = value1;
                value4 = value15;
                do {
                    word1 = (value17 + (load<U32>(input, 12) * value16)) + ((value4 >> 14) & 262140u);
                    value3 = load<U32>(word1, 0);
                    value5 = value3 >> 24;
                    value8 = (value3 >> 8) & 255u;
                    value3 = (value3 >> 16) & 255u;
                    --value7;
                    if (value14) {
                        value3 = udiv((value3 * value12), 255u);
                        value8 = udiv((value8 * value13), 255u);
                        value5 = udiv((value5 * value11), 255u);
                    }
                    store<U32>(value2, 0, (((value3 << 8) | (value5 << 16)) | value8));
                    value2 = value2 + 4u;
                    value4 = value4 + value9;
                } while (value7);
                word1 = load<U32>(input, 28);
                goto done4;
            }
            word1 = value2;
        done4:;
            value4 = word1;
            value2 = word1 - 1u;
            store<U32>(word0, 28, value2);
            value6 = value6 + value10;
            value1 = value1 + load<U32>(input, 32);
        } while (value4);
        store<U32>(input, 20, value1);
    }
}

// 原函式 3084
void recordwriters3084(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 word0, word1;
    value2 = load<U32>(input, 28);
    value1 = value2 - 1u;
    store<U32>(input, 28, value1);
    if (value2) {
        value9 = U32(load<U8>(input, 62));
        value10 = U32(load<U8>(input, 61));
        value11 = U32(load<U8>(input, 60));
        value12 = load<U32>(input, 52) & 1u;
        value3 = load<U32>(input, 20);
        value4 = load<U32>(input, 0);
        do {
            value5 = value3;
            value2 = value4;
            word0 = input;
            value6 = load<U32>(input, 24);
            if (value6) {
                do {
                    --value6;
                    value1 = load<U32>(value2, 0);
                    value7 = value1 >> 24;
                    value8 = (value1 >> 8) & 255u;
                    value1 = (value1 >> 16) & 255u;
                    if (value12) {
                        value7 = udiv((value7 * value9), 255u);
                        value8 = udiv((value8 * value11), 255u);
                        value1 = udiv((value1 * value10), 255u);
                    }
                    store<U32>(value5, 0, (((value1 << 8) | value8) | (value7 << 16)));
                    value5 = value5 + 4u;
                    value2 = value2 + 4u;
                } while (value6);
                word1 = load<U32>(input, 28);
                goto done4;
            }
            word1 = value1;
        done4:;
            value2 = word1;
            value1 = word1 - 1u;
            store<U32>(word0, 28, value1);
            value3 = value3 + load<U32>(input, 32);
            value4 = value4 + load<U32>(input, 12);
        } while (value2);
        store<U32>(input, 20, value3);
        store<U32>(input, 0, value4);
    }
}

// 原函式 3085
void recordwriters3085(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, word0, word1;
    value3 = load<U32>(input, 28);
    value6 = value3 - 1u;
    store<U32>(input, 28, value6);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value15 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value16 = sdiv<S32>(word0, value3);
    if (!value3) goto branch2;
    value3 = load<U32>(input, 52);
    value17 = value3 & 48u;
    value18 = sdiv<S32>(value15, 2u);
    value13 = sdiv<S32>(value16, 2u);
    value19 = ((value3 & 240u) - 16u) >> 4;
    value11 = load<U32>(input, 20);
repeat3:;
    word0 = input;
    value14 = load<U32>(input, 24);
    if (!value14) goto branch4;
    value20 = value13 >> 16;
    value21 = load<U32>(input, 0);
    value6 = value11;
    value3 = value18;
repeat5:;
    word1 = (value21 + (load<U32>(input, 12) * value20)) + ((value3 >> 14) & 262140u);
    value1 = load<U32>(word1, 0);
    value7 = value1 & 255u;
    value8 = value1 >> 24;
    value9 = (value1 >> 8) & 255u;
    value10 = (value1 >> 16) & 255u;
    value2 = load<U32>(value6, 0);
    value12 = value2 >> 8;
    value1 = value2 >> 16;
    if (!value17) goto done6;
    if (value7 == 255u) goto done6;
    value8 = udiv((value7 * value8), 255u);
    value10 = udiv((value7 * value10), 255u);
    value9 = udiv((value7 * value9), 255u);
done6:;
    --value14;
    value4 = value2 & 255u;
    value5 = value12 & 255u;
    value2 = value1 & 255u;
    switch (value19) {
        case 0: goto done11;
        case 1: goto done10;
        case 2: goto done7;
        case 3: goto done9;
        case 4: goto done7;
        case 5: goto done7;
        case 6: goto done7;
        case 7: goto done8;
        default: goto done7;
    }
done11:;
    value1 = value7 ^ 255u;
    value2 = value8 + (udiv((value2 * value1), 255u));
    value5 = value10 + (udiv((value1 * value5), 255u));
    value4 = value9 + (udiv((value1 * value4), 255u));
    goto done7;
done10:;
    value1 = value2 + value8;
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value5 + value10;
    value5 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value4 + value9;
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    goto done7;
done9:;
    value2 = udiv(((value2 * value8) & 65535u), 255u);
    value5 = udiv(((value5 * value10) & 65535u), 255u);
    value4 = udiv(((value4 * value9) & 65535u), 255u);
    goto done7;
done8:;
    value12 = value7 ^ 255u;
    value1 = udiv(((value8 + value12) * value2), 255u);
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value10 + value12) * value5), 255u);
    value5 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value9 + value12) * value4), 255u);
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
done7:;
    store<U32>(value6, 0, (((value5 << 8) | value4) | (value2 << 16)));
    value6 = value6 + 4u;
    value3 = value3 + value15;
    if (value14) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value6;
done4:;
    value3 = word1;
    value6 = word1 - 1u;
    store<U32>(word0, 28, value6);
    value13 = value13 + value16;
    value11 = value11 + load<U32>(input, 32);
    if (value3) goto repeat3;
    store<U32>(input, 20, value11);
branch2:;
}

// 原函式 3086
void recordwriters3086(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, word0, word1;
    value4 = load<U32>(input, 28);
    value1 = value4 - 1u;
    store<U32>(input, 28, value1);
    if (!value4) goto branch2;
    value4 = load<U32>(input, 52);
    value15 = value4 & 48u;
    value16 = ((value4 & 240u) - 16u) >> 4;
    value10 = load<U32>(input, 20);
    value11 = load<U32>(input, 0);
repeat3:;
    value12 = value10;
    value4 = value11;
    word0 = input;
    value14 = load<U32>(input, 24);
    if (!value14) goto branch4;
repeat5:;
    value3 = load<U32>(value4, 0);
    value7 = value3 & 255u;
    value8 = value3 >> 24;
    value1 = load<U32>(value12, 0);
    value13 = value1 >> 8;
    value2 = value1 >> 16;
    value9 = (value3 >> 8) & 255u;
    value3 = (value3 >> 16) & 255u;
    if (!value15) goto done6;
    if (value7 == 255u) goto done6;
    value8 = udiv((value7 * value8), 255u);
    value3 = udiv((value3 * value7), 255u);
    value9 = udiv((value7 * value9), 255u);
done6:;
    --value14;
    value1 = value1 & 255u;
    value5 = value13 & 255u;
    value6 = value2 & 255u;
    switch (value16) {
        case 0: goto done11;
        case 1: goto done10;
        case 2: goto done7;
        case 3: goto done9;
        case 4: goto done7;
        case 5: goto done7;
        case 6: goto done7;
        case 7: goto done8;
        default: goto done7;
    }
done11:;
    value2 = value7 ^ 255u;
    value6 = value8 + (udiv((value6 * value2), 255u));
    value5 = value3 + (udiv((value2 * value5), 255u));
    value1 = value9 + (udiv((value1 * value2), 255u));
    goto done7;
done10:;
    value2 = value6 + value8;
    value6 = U32(U32(value2 < 255u) ? value2 : 255u);
    value2 = value3 + value5;
    value5 = U32(U32(value2 < 255u) ? value2 : 255u);
    value1 = value1 + value9;
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    goto done7;
done9:;
    value6 = udiv(((value6 * value8) & 65535u), 255u);
    value5 = udiv(((value3 * value5) & 65535u), 255u);
    value1 = udiv(((value1 * value9) & 65535u), 255u);
    goto done7;
done8:;
    value13 = value7 ^ 255u;
    value2 = udiv(((value8 + value13) * value6), 255u);
    value6 = U32(U32(value2 < 255u) ? value2 : 255u);
    value2 = udiv(((value3 + value13) * value5), 255u);
    value5 = U32(U32(value2 < 255u) ? value2 : 255u);
    value1 = udiv(((value9 + value13) * value1), 255u);
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
done7:;
    store<U32>(value12, 0, (((value5 << 8) | value1) | (value6 << 16)));
    value12 = value12 + 4u;
    value4 = value4 + 4u;
    if (value14) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value4 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value10 = value10 + load<U32>(input, 32);
    value11 = value11 + load<U32>(input, 12);
    if (value4) goto repeat3;
    store<U32>(input, 20, value10);
    store<U32>(input, 0, value11);
branch2:;
}

// 原函式 3087
void recordwriters3087(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    U32 value25 = 0, value26 = 0, word0, word1;
    value3 = load<U32>(input, 28);
    value1 = value3 - 1u;
    store<U32>(input, 28, value1);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value14 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value15 = sdiv<S32>(word0, value3);
    if (!value3) goto branch2;
    value16 = U32(load<U8>(input, 63));
    value17 = U32(load<U8>(input, 62));
    value18 = U32(load<U8>(input, 61));
    value19 = U32(load<U8>(input, 60));
    value3 = load<U32>(input, 52);
    value20 = value3 & 48u;
    value21 = value3 & 2u;
    value22 = value3 & 1u;
    value23 = sdiv<S32>(value14, 2u);
    value12 = sdiv<S32>(value15, 2u);
    value24 = ((value3 & 240u) - 16u) >> 4;
    value9 = load<U32>(input, 20);
repeat3:;
    word0 = input;
    value13 = load<U32>(input, 24);
    if (!value13) goto branch4;
    value25 = value12 >> 16;
    value26 = load<U32>(input, 0);
    value10 = value9;
    value3 = value23;
repeat5:;
    word1 = (value26 + (load<U32>(input, 12) * value25)) + ((value3 >> 14) & 262140u);
    value1 = load<U32>(word1, 0);
    value7 = value1 >> 24;
    value8 = (value1 >> 8) & 255u;
    value5 = (value1 >> 16) & 255u;
    value2 = load<U32>(value10, 0);
    if (value22) {
        value7 = udiv((value7 * value17), 255u);
        value8 = udiv((value8 * value19), 255u);
        value5 = udiv((value5 * value18), 255u);
    }
    value1 = value1 & 255u;
    word1 = udiv((value1 * value16), 255u);
    value1 = value21 ? word1 : value1;
    value4 = value2 >> 8;
    value11 = value2 >> 16;
    if (!value20) goto done7;
    if (value1 > 254u) goto done7;
    value7 = udiv((value1 * value7), 255u);
    value5 = udiv((value1 * value5), 255u);
    value8 = udiv((value1 * value8), 255u);
done7:;
    --value13;
    value6 = value2 & 255u;
    value2 = value4 & 255u;
    value4 = value11 & 255u;
    switch (value24) {
        case 0: goto done12;
        case 1: goto done11;
        case 2: goto done8;
        case 3: goto done10;
        case 4: goto done8;
        case 5: goto done8;
        case 6: goto done8;
        case 7: goto done9;
        default: goto done8;
    }
done12:;
    value1 = 255u - value1;
    value6 = value7 + (udiv((value1 * value6), 255u));
    value2 = value5 + (udiv((value1 * value2), 255u));
    value4 = value8 + (udiv((value1 * value4), 255u));
    goto done8;
done11:;
    value1 = value6 + value7;
    value6 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value2 + value5;
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value4 + value8;
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    goto done8;
done10:;
    value6 = udiv((value6 * value7), 255u);
    value2 = udiv((value2 * value5), 255u);
    value4 = udiv((value4 * value8), 255u);
    goto done8;
done9:;
    value11 = 255u - value1;
    value1 = udiv(((value7 + value11) * value6), 255u);
    value6 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value5 + value11) * value2), 255u);
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value8 + value11) * value4), 255u);
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
done8:;
    store<U32>(value10, 0, (((value2 << 8) | (value4 << 16)) | value6));
    value10 = value10 + 4u;
    value3 = value3 + value14;
    if (value13) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value3 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value12 = value12 + value15;
    value9 = value9 + load<U32>(input, 32);
    if (value3) goto repeat3;
    store<U32>(input, 20, value9);
branch2:;
}

// 原函式 3088
void recordwriters3088(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, word0, word1;
    value3 = load<U32>(input, 28);
    value1 = value3 - 1u;
    store<U32>(input, 28, value1);
    if (!value3) goto branch2;
    value14 = U32(load<U8>(input, 63));
    value15 = U32(load<U8>(input, 62));
    value16 = U32(load<U8>(input, 61));
    value17 = U32(load<U8>(input, 60));
    value3 = load<U32>(input, 52);
    value18 = value3 & 48u;
    value19 = value3 & 2u;
    value20 = value3 & 1u;
    value21 = ((value3 & 240u) - 16u) >> 4;
    value9 = load<U32>(input, 20);
    value10 = load<U32>(input, 0);
repeat3:;
    value11 = value9;
    value3 = value10;
    word0 = input;
    value13 = load<U32>(input, 24);
    if (!value13) goto branch4;
repeat5:;
    value2 = load<U32>(value11, 0);
    value1 = load<U32>(value3, 0);
    value7 = value1 >> 24;
    value8 = (value1 >> 8) & 255u;
    value5 = (value1 >> 16) & 255u;
    if (value20) {
        value7 = udiv((value7 * value15), 255u);
        value8 = udiv((value8 * value17), 255u);
        value5 = udiv((value5 * value16), 255u);
    }
    value1 = value1 & 255u;
    word1 = udiv((value1 * value14), 255u);
    value1 = value19 ? word1 : value1;
    value4 = value2 >> 8;
    value12 = value2 >> 16;
    if (!value18) goto done7;
    if (value1 > 254u) goto done7;
    value7 = udiv((value1 * value7), 255u);
    value5 = udiv((value1 * value5), 255u);
    value8 = udiv((value1 * value8), 255u);
done7:;
    --value13;
    value6 = value2 & 255u;
    value2 = value4 & 255u;
    value4 = value12 & 255u;
    switch (value21) {
        case 0: goto done12;
        case 1: goto done11;
        case 2: goto done8;
        case 3: goto done10;
        case 4: goto done8;
        case 5: goto done8;
        case 6: goto done8;
        case 7: goto done9;
        default: goto done8;
    }
done12:;
    value1 = 255u - value1;
    value6 = value7 + (udiv((value1 * value6), 255u));
    value2 = value5 + (udiv((value1 * value2), 255u));
    value4 = value8 + (udiv((value1 * value4), 255u));
    goto done8;
done11:;
    value1 = value6 + value7;
    value6 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value2 + value5;
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value4 + value8;
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    goto done8;
done10:;
    value6 = udiv((value6 * value7), 255u);
    value2 = udiv((value2 * value5), 255u);
    value4 = udiv((value4 * value8), 255u);
    goto done8;
done9:;
    value12 = 255u - value1;
    value1 = udiv(((value7 + value12) * value6), 255u);
    value6 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value5 + value12) * value2), 255u);
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value8 + value12) * value4), 255u);
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
done8:;
    store<U32>(value11, 0, (((value2 << 8) | (value4 << 16)) | value6));
    value11 = value11 + 4u;
    value3 = value3 + 4u;
    if (value13) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value3 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value9 = value9 + load<U32>(input, 32);
    value10 = value10 + load<U32>(input, 12);
    if (value3) goto repeat3;
    store<U32>(input, 20, value9);
    store<U32>(input, 0, value10);
branch2:;
}

// 原函式 3089
void recordwriters3089(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, word0;
    U32 word1, word2;
    value1 = load<U32>(input, 28);
    value2 = value1 - 1u;
    store<U32>(input, 28, value2);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value8 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value9 = sdiv<S32>(word0, value1);
    if (value1) {
        value11 = U32(load<U8>(input, 62));
        value12 = U32(load<U8>(input, 61));
        value13 = U32(load<U8>(input, 60));
        value14 = load<U32>(input, 52) & 1u;
        value15 = sdiv<S32>(value8, 2u);
        value5 = sdiv<S32>(value9, 2u);
        value1 = load<U32>(input, 20);
        do {
            word0 = input;
            value6 = load<U32>(input, 24);
            if (value6) {
                value16 = value5 >> 16;
                value17 = load<U32>(input, 0);
                value2 = value1;
                value4 = value15;
                do {
                    word1 = (value17 + (load<U32>(input, 12) * value16)) + ((value4 >> 14) & 262140u);
                    value3 = load<U32>(word1, 0);
                    value10 = value3 >> 24;
                    value7 = (value3 >> 8) & 255u;
                    value3 = (value3 >> 16) & 255u;
                    --value6;
                    word1 = value2;
                    if (value14) {
                        value3 = udiv((value3 * value12), 255u);
                        value7 = udiv((value7 * value13), 255u);
                        word2 = udiv((value10 * value11), 255u);
                        goto done6;
                    }
                    word2 = value10;
                done6:;
                    store<U32>(word1, 0, ((word2 | (value3 << 8)) | (value7 << 16)));
                    value2 = value2 + 4u;
                    value4 = value4 + value8;
                } while (value6);
                word1 = load<U32>(input, 28);
                goto done4;
            }
            word1 = value2;
        done4:;
            value4 = word1;
            value2 = word1 - 1u;
            store<U32>(word0, 28, value2);
            value5 = value5 + value9;
            value1 = value1 + load<U32>(input, 32);
        } while (value4);
        store<U32>(input, 20, value1);
    }
}

// 原函式 3090
void recordwriters3090(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 word0, word1;
    value2 = load<U32>(input, 28);
    value1 = value2 - 1u;
    store<U32>(input, 28, value1);
    if (value2) {
        value9 = U32(load<U8>(input, 62));
        value10 = U32(load<U8>(input, 61));
        value11 = U32(load<U8>(input, 60));
        value12 = load<U32>(input, 52) & 1u;
        value3 = load<U32>(input, 20);
        value4 = load<U32>(input, 0);
        do {
            value5 = value3;
            value2 = value4;
            word0 = input;
            value6 = load<U32>(input, 24);
            if (value6) {
                do {
                    --value6;
                    value1 = load<U32>(value2, 0);
                    value7 = value1 >> 24;
                    value8 = (value1 >> 8) & 255u;
                    value1 = (value1 >> 16) & 255u;
                    if (value12) {
                        value7 = udiv((value7 * value9), 255u);
                        value8 = udiv((value8 * value11), 255u);
                        value1 = udiv((value1 * value10), 255u);
                    }
                    store<U32>(value5, 0, (((value1 << 8) | (value8 << 16)) | value7));
                    value5 = value5 + 4u;
                    value2 = value2 + 4u;
                } while (value6);
                word1 = load<U32>(input, 28);
                goto done4;
            }
            word1 = value1;
        done4:;
            value2 = word1;
            value1 = word1 - 1u;
            store<U32>(word0, 28, value1);
            value3 = value3 + load<U32>(input, 32);
            value4 = value4 + load<U32>(input, 12);
        } while (value2);
        store<U32>(input, 20, value3);
        store<U32>(input, 0, value4);
    }
}

// 原函式 3091
void recordwriters3091(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, word0, word1;
    value3 = load<U32>(input, 28);
    value6 = value3 - 1u;
    store<U32>(input, 28, value6);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value15 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value16 = sdiv<S32>(word0, value3);
    if (!value3) goto branch2;
    value3 = load<U32>(input, 52);
    value17 = value3 & 48u;
    value18 = sdiv<S32>(value15, 2u);
    value13 = sdiv<S32>(value16, 2u);
    value19 = ((value3 & 240u) - 16u) >> 4;
    value11 = load<U32>(input, 20);
repeat3:;
    word0 = input;
    value14 = load<U32>(input, 24);
    if (!value14) goto branch4;
    value20 = value13 >> 16;
    value21 = load<U32>(input, 0);
    value6 = value11;
    value3 = value18;
repeat5:;
    word1 = (value21 + (load<U32>(input, 12) * value20)) + ((value3 >> 14) & 262140u);
    value1 = load<U32>(word1, 0);
    value7 = value1 & 255u;
    value8 = value1 >> 24;
    value9 = (value1 >> 8) & 255u;
    value10 = (value1 >> 16) & 255u;
    value2 = load<U32>(value6, 0);
    value12 = value2 >> 8;
    value1 = value2 >> 16;
    if (!value17) goto done6;
    if (value7 == 255u) goto done6;
    value8 = udiv((value7 * value8), 255u);
    value10 = udiv((value7 * value10), 255u);
    value9 = udiv((value7 * value9), 255u);
done6:;
    --value14;
    value4 = value2 & 255u;
    value5 = value12 & 255u;
    value2 = value1 & 255u;
    switch (value19) {
        case 0: goto done11;
        case 1: goto done10;
        case 2: goto done7;
        case 3: goto done9;
        case 4: goto done7;
        case 5: goto done7;
        case 6: goto done7;
        case 7: goto done8;
        default: goto done7;
    }
done11:;
    value1 = value7 ^ 255u;
    value4 = value8 + (udiv((value1 * value4), 255u));
    value5 = value10 + (udiv((value1 * value5), 255u));
    value2 = value9 + (udiv((value1 * value2), 255u));
    goto done7;
done10:;
    value1 = value4 + value8;
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value5 + value10;
    value5 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value2 + value9;
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    goto done7;
done9:;
    value4 = udiv(((value4 * value8) & 65535u), 255u);
    value5 = udiv(((value5 * value10) & 65535u), 255u);
    value2 = udiv(((value2 * value9) & 65535u), 255u);
    goto done7;
done8:;
    value12 = value7 ^ 255u;
    value1 = udiv(((value8 + value12) * value4), 255u);
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value10 + value12) * value5), 255u);
    value5 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value9 + value12) * value2), 255u);
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
done7:;
    store<U32>(value6, 0, (((value5 << 8) | (value2 << 16)) | value4));
    value6 = value6 + 4u;
    value3 = value3 + value15;
    if (value14) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value6;
done4:;
    value3 = word1;
    value6 = word1 - 1u;
    store<U32>(word0, 28, value6);
    value13 = value13 + value16;
    value11 = value11 + load<U32>(input, 32);
    if (value3) goto repeat3;
    store<U32>(input, 20, value11);
branch2:;
}

// 原函式 3092
void recordwriters3092(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, word0, word1;
    value4 = load<U32>(input, 28);
    value1 = value4 - 1u;
    store<U32>(input, 28, value1);
    if (!value4) goto branch2;
    value4 = load<U32>(input, 52);
    value15 = value4 & 48u;
    value16 = ((value4 & 240u) - 16u) >> 4;
    value10 = load<U32>(input, 20);
    value11 = load<U32>(input, 0);
repeat3:;
    value12 = value10;
    value4 = value11;
    word0 = input;
    value14 = load<U32>(input, 24);
    if (!value14) goto branch4;
repeat5:;
    value3 = load<U32>(value4, 0);
    value7 = value3 & 255u;
    value8 = value3 >> 24;
    value1 = load<U32>(value12, 0);
    value13 = value1 >> 8;
    value2 = value1 >> 16;
    value9 = (value3 >> 8) & 255u;
    value3 = (value3 >> 16) & 255u;
    if (!value15) goto done6;
    if (value7 == 255u) goto done6;
    value8 = udiv((value7 * value8), 255u);
    value3 = udiv((value3 * value7), 255u);
    value9 = udiv((value7 * value9), 255u);
done6:;
    --value14;
    value1 = value1 & 255u;
    value5 = value13 & 255u;
    value6 = value2 & 255u;
    switch (value16) {
        case 0: goto done11;
        case 1: goto done10;
        case 2: goto done7;
        case 3: goto done9;
        case 4: goto done7;
        case 5: goto done7;
        case 6: goto done7;
        case 7: goto done8;
        default: goto done7;
    }
done11:;
    value2 = value7 ^ 255u;
    value1 = value8 + (udiv((value2 * value1), 255u));
    value5 = value3 + (udiv((value2 * value5), 255u));
    value6 = value9 + (udiv((value2 * value6), 255u));
    goto done7;
done10:;
    value1 = value1 + value8;
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value2 = value3 + value5;
    value5 = U32(U32(value2 < 255u) ? value2 : 255u);
    value2 = value6 + value9;
    value6 = U32(U32(value2 < 255u) ? value2 : 255u);
    goto done7;
done9:;
    value1 = udiv(((value1 * value8) & 65535u), 255u);
    value5 = udiv(((value3 * value5) & 65535u), 255u);
    value6 = udiv(((value6 * value9) & 65535u), 255u);
    goto done7;
done8:;
    value13 = value7 ^ 255u;
    value1 = udiv(((value8 + value13) * value1), 255u);
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value2 = udiv(((value3 + value13) * value5), 255u);
    value5 = U32(U32(value2 < 255u) ? value2 : 255u);
    value2 = udiv(((value9 + value13) * value6), 255u);
    value6 = U32(U32(value2 < 255u) ? value2 : 255u);
done7:;
    store<U32>(value12, 0, (((value5 << 8) | (value6 << 16)) | value1));
    value12 = value12 + 4u;
    value4 = value4 + 4u;
    if (value14) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value4 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value10 = value10 + load<U32>(input, 32);
    value11 = value11 + load<U32>(input, 12);
    if (value4) goto repeat3;
    store<U32>(input, 20, value10);
    store<U32>(input, 0, value11);
branch2:;
}

// 原函式 3093
void recordwriters3093(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    U32 value25 = 0, value26 = 0, value27 = 0, value28 = 0, word0, word1;
    value4 = load<U32>(input, 28);
    value1 = value4 - 1u;
    store<U32>(input, 28, value1);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value16 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value17 = sdiv<S32>(word0, value4);
    if (!value4) goto branch2;
    value18 = U32(load<U8>(input, 63));
    value19 = U32(load<U8>(input, 62));
    value20 = U32(load<U8>(input, 61));
    value21 = U32(load<U8>(input, 60));
    value4 = load<U32>(input, 52);
    value22 = value4 & 48u;
    value23 = value4 & 2u;
    value24 = value4 & 1u;
    value25 = sdiv<S32>(value16, 2u);
    value13 = sdiv<S32>(value17, 2u);
    value26 = ((value4 & 240u) - 16u) >> 4;
    value10 = load<U32>(input, 20);
repeat3:;
    word0 = input;
    value14 = load<U32>(input, 24);
    if (!value14) goto branch4;
    value27 = value13 >> 16;
    value28 = load<U32>(input, 0);
    value11 = value10;
    value4 = value25;
repeat5:;
    word1 = (value28 + (load<U32>(input, 12) * value27)) + ((value4 >> 14) & 262140u);
    value1 = load<U32>(word1, 0);
    value8 = value1 & 255u;
    value9 = (value1 >> 8) & 255u;
    value6 = (value1 >> 16) & 255u;
    value2 = load<U32>(value11, 0);
    if (value24) {
        value9 = udiv((value9 * value20), 255u);
        value8 = udiv((value8 * value21), 255u);
        value6 = udiv((value6 * value19), 255u);
    }
    value5 = value1 >> 24;
    word1 = udiv((value5 * value18), 255u);
    value5 = value23 ? word1 : value5;
    value12 = value2 >> 8;
    value3 = value2 >> 16;
    if (!value22) goto done7;
    if (value5 > 254u) goto done7;
    value6 = udiv((value5 * value6), 255u);
    value9 = udiv((value5 * value9), 255u);
    value8 = udiv((value5 * value8), 255u);
done7:;
    --value14;
    value15 = value2 >> 24;
    value1 = value2 & 255u;
    value7 = value12 & 255u;
    value2 = value3 & 255u;
    switch (value26) {
        case 0: goto done12;
        case 1: goto done11;
        case 2: goto done8;
        case 3: goto done10;
        case 4: goto done8;
        case 5: goto done8;
        case 6: goto done8;
        case 7: goto done9;
        default: goto done8;
    }
done12:;
    value3 = 255u - value5;
    value15 = (udiv((value3 * value15), 255u)) + value5;
    value1 = value6 + (udiv((value1 * value3), 255u));
    value7 = value9 + (udiv((value3 * value7), 255u));
    value2 = value8 + (udiv((value2 * value3), 255u));
    goto done8;
done11:;
    value1 = value1 + value6;
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value3 = value7 + value9;
    value7 = U32(U32(value3 < 255u) ? value3 : 255u);
    value3 = value2 + value8;
    value2 = U32(U32(value3 < 255u) ? value3 : 255u);
    goto done8;
done10:;
    value1 = udiv((value1 * value6), 255u);
    value7 = udiv((value7 * value9), 255u);
    value2 = udiv((value2 * value8), 255u);
    goto done8;
done9:;
    value12 = 255u - value5;
    value1 = udiv(((value6 + value12) * value1), 255u);
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value3 = udiv(((value9 + value12) * value7), 255u);
    value7 = U32(U32(value3 < 255u) ? value3 : 255u);
    value3 = udiv(((value8 + value12) * value2), 255u);
    value2 = U32(U32(value3 < 255u) ? value3 : 255u);
done8:;
    store<U32>(value11, 0, ((((value7 << 8) | (value2 << 16)) | value1) | (value15 << 24)));
    value11 = value11 + 4u;
    value4 = value4 + value16;
    if (value14) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value4 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value13 = value13 + value17;
    value10 = value10 + load<U32>(input, 32);
    if (value4) goto repeat3;
    store<U32>(input, 20, value10);
branch2:;
}

// 原函式 3094
void recordwriters3094(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, word0;
    U32 word1;
    value4 = load<U32>(input, 28);
    value1 = value4 - 1u;
    store<U32>(input, 28, value1);
    if (!value4) goto branch2;
    value16 = U32(load<U8>(input, 63));
    value17 = U32(load<U8>(input, 62));
    value18 = U32(load<U8>(input, 61));
    value19 = U32(load<U8>(input, 60));
    value4 = load<U32>(input, 52);
    value20 = value4 & 48u;
    value21 = value4 & 2u;
    value22 = value4 & 1u;
    value23 = ((value4 & 240u) - 16u) >> 4;
    value10 = load<U32>(input, 20);
    value11 = load<U32>(input, 0);
repeat3:;
    value12 = value10;
    value4 = value11;
    word0 = input;
    value14 = load<U32>(input, 24);
    if (!value14) goto branch4;
repeat5:;
    value2 = load<U32>(value12, 0);
    value1 = load<U32>(value4, 0);
    value8 = value1 & 255u;
    value9 = (value1 >> 8) & 255u;
    value6 = (value1 >> 16) & 255u;
    if (value22) {
        value9 = udiv((value9 * value18), 255u);
        value8 = udiv((value8 * value19), 255u);
        value6 = udiv((value6 * value17), 255u);
    }
    value5 = value1 >> 24;
    word1 = udiv((value5 * value16), 255u);
    value5 = value21 ? word1 : value5;
    value13 = value2 >> 8;
    value3 = value2 >> 16;
    if (!value20) goto done7;
    if (value5 > 254u) goto done7;
    value6 = udiv((value5 * value6), 255u);
    value9 = udiv((value5 * value9), 255u);
    value8 = udiv((value5 * value8), 255u);
done7:;
    --value14;
    value15 = value2 >> 24;
    value1 = value2 & 255u;
    value7 = value13 & 255u;
    value2 = value3 & 255u;
    switch (value23) {
        case 0: goto done12;
        case 1: goto done11;
        case 2: goto done8;
        case 3: goto done10;
        case 4: goto done8;
        case 5: goto done8;
        case 6: goto done8;
        case 7: goto done9;
        default: goto done8;
    }
done12:;
    value3 = 255u - value5;
    value15 = (udiv((value3 * value15), 255u)) + value5;
    value1 = value6 + (udiv((value1 * value3), 255u));
    value7 = value9 + (udiv((value3 * value7), 255u));
    value2 = value8 + (udiv((value2 * value3), 255u));
    goto done8;
done11:;
    value1 = value1 + value6;
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value3 = value7 + value9;
    value7 = U32(U32(value3 < 255u) ? value3 : 255u);
    value3 = value2 + value8;
    value2 = U32(U32(value3 < 255u) ? value3 : 255u);
    goto done8;
done10:;
    value1 = udiv((value1 * value6), 255u);
    value7 = udiv((value7 * value9), 255u);
    value2 = udiv((value2 * value8), 255u);
    goto done8;
done9:;
    value13 = 255u - value5;
    value1 = udiv(((value6 + value13) * value1), 255u);
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value3 = udiv(((value9 + value13) * value7), 255u);
    value7 = U32(U32(value3 < 255u) ? value3 : 255u);
    value3 = udiv(((value8 + value13) * value2), 255u);
    value2 = U32(U32(value3 < 255u) ? value3 : 255u);
done8:;
    store<U32>(value12, 0, ((((value7 << 8) | (value2 << 16)) | value1) | (value15 << 24)));
    value12 = value12 + 4u;
    value4 = value4 + 4u;
    if (value14) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value4 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value10 = value10 + load<U32>(input, 32);
    value11 = value11 + load<U32>(input, 12);
    if (value4) goto repeat3;
    store<U32>(input, 20, value10);
    store<U32>(input, 0, value11);
branch2:;
}

// 原函式 3095
void recordwriters3095(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, word0, word1, word2, word3;
    value1 = load<U32>(input, 28);
    value2 = value1 - 1u;
    store<U32>(input, 28, value2);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value9 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value10 = sdiv<S32>(word0, value1);
    if (value1) {
        value12 = U32(load<U8>(input, 63));
        value13 = U32(load<U8>(input, 62));
        value14 = U32(load<U8>(input, 61));
        value15 = U32(load<U8>(input, 60));
        value1 = load<U32>(input, 52);
        value16 = value1 & 2u;
        value17 = value1 & 1u;
        value18 = sdiv<S32>(value9, 2u);
        value4 = sdiv<S32>(value10, 2u);
        value3 = load<U32>(input, 20);
        do {
            word0 = input;
            value5 = load<U32>(input, 24);
            if (value5) {
                value19 = value4 >> 16;
                value20 = load<U32>(input, 0);
                value6 = value3;
                value1 = value18;
                do {
                    word1 = (value20 + (load<U32>(input, 12) * value19)) + ((value1 >> 14) & 262140u);
                    value2 = load<U32>(word1, 0);
                    value7 = value2 & 255u;
                    value8 = (value2 >> 8) & 255u;
                    value11 = (value2 >> 16) & 255u;
                    value2 = value2 >> 24;
                    --value5;
                    word1 = value6;
                    if (value17) {
                        value8 = udiv((value8 * value14), 255u);
                        value7 = udiv((value7 * value15), 255u);
                        word2 = udiv((value11 * value13), 255u);
                        goto done6;
                    }
                    word2 = value11;
                done6:;
                    word3 = udiv((value2 * value12), 255u);
                    word2 = ((word2 | (value8 << 8)) | (value7 << 16)) | ((value16 ? word3 : value2) << 24);
                    store<U32>(word1, 0, word2);
                    value6 = value6 + 4u;
                    value1 = value1 + value9;
                } while (value5);
                word1 = load<U32>(input, 28);
                goto done4;
            }
            word1 = value2;
        done4:;
            value1 = word1;
            value2 = word1 - 1u;
            store<U32>(word0, 28, value2);
            value4 = value4 + value10;
            value3 = value3 + load<U32>(input, 32);
        } while (value1);
        store<U32>(input, 20, value3);
    }
}

// 原函式 3096
void recordwriters3096(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, word0, word1, word2;
    U32 word3;
    value1 = load<U32>(input, 28);
    value2 = value1 - 1u;
    store<U32>(input, 28, value2);
    if (value1) {
        value10 = U32(load<U8>(input, 63));
        value11 = U32(load<U8>(input, 62));
        value12 = U32(load<U8>(input, 61));
        value13 = U32(load<U8>(input, 60));
        value1 = load<U32>(input, 52);
        value14 = value1 & 2u;
        value15 = value1 & 1u;
        value3 = load<U32>(input, 20);
        value4 = load<U32>(input, 0);
        do {
            value5 = value3;
            value1 = value4;
            word0 = input;
            value6 = load<U32>(input, 24);
            if (value6) {
                do {
                    value2 = load<U32>(value1, 0);
                    value7 = value2 & 255u;
                    value8 = (value2 >> 8) & 255u;
                    value9 = (value2 >> 16) & 255u;
                    --value6;
                    value2 = value2 >> 24;
                    word1 = value5;
                    if (value15) {
                        value8 = udiv((value8 * value12), 255u);
                        value7 = udiv((value7 * value13), 255u);
                        word2 = udiv((value9 * value11), 255u);
                        goto done6;
                    }
                    word2 = value9;
                done6:;
                    word3 = udiv((value2 * value10), 255u);
                    word2 = (word2 | ((value8 << 8) | (value7 << 16))) | ((value14 ? word3 : value2) << 24);
                    store<U32>(word1, 0, word2);
                    value5 = value5 + 4u;
                    value1 = value1 + 4u;
                } while (value6);
                word1 = load<U32>(input, 28);
                goto done4;
            }
            word1 = value2;
        done4:;
            value1 = word1;
            value2 = word1 - 1u;
            store<U32>(word0, 28, value2);
            value3 = value3 + load<U32>(input, 32);
            value4 = value4 + load<U32>(input, 12);
        } while (value1);
        store<U32>(input, 20, value3);
        store<U32>(input, 0, value4);
    }
}

// 原函式 3097
void recordwriters3097(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, word0, word1;
    value5 = load<U32>(input, 28);
    value6 = value5 - 1u;
    store<U32>(input, 28, value6);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value15 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value16 = sdiv<S32>(word0, value5);
    if (!value5) goto branch2;
    value5 = load<U32>(input, 52);
    value17 = value5 & 48u;
    value18 = sdiv<S32>(value15, 2u);
    value12 = sdiv<S32>(value16, 2u);
    value19 = ((value5 & 240u) - 16u) >> 4;
    value5 = load<U32>(input, 20);
repeat3:;
    word0 = input;
    value13 = load<U32>(input, 24);
    if (!value13) goto branch4;
    value20 = value12 >> 16;
    value21 = load<U32>(input, 0);
    value6 = value5;
    value11 = value18;
repeat5:;
    word1 = (value21 + (load<U32>(input, 12) * value20)) + ((value11 >> 14) & 262140u);
    value1 = load<U32>(word1, 0);
    value4 = value1 >> 24;
    value8 = value1 & 255u;
    value9 = (value1 >> 8) & 255u;
    value10 = (value1 >> 16) & 255u;
    value1 = load<U32>(value6, 0);
    value2 = value1 >> 8;
    value3 = value1 >> 16;
    if (!value17) goto done6;
    if (value4 == 255u) goto done6;
    value10 = udiv((value4 * value10), 255u);
    value9 = udiv((value4 * value9), 255u);
    value8 = udiv((value4 * value8), 255u);
done6:;
    --value13;
    value7 = value1 >> 24;
    value1 = value1 & 255u;
    value2 = value2 & 255u;
    value3 = value3 & 255u;
    switch (value19) {
        case 0: goto done11;
        case 1: goto done10;
        case 2: goto done7;
        case 3: goto done9;
        case 4: goto done7;
        case 5: goto done7;
        case 6: goto done7;
        case 7: goto done8;
        default: goto done7;
    }
done11:;
    value14 = value4 ^ 255u;
    value7 = value4 + (udiv((value14 * value7), 255u));
    value1 = value10 + (udiv((value1 * value14), 255u));
    value2 = value9 + (udiv((value2 * value14), 255u));
    value3 = value8 + (udiv((value3 * value14), 255u));
    goto done7;
done10:;
    value1 = value1 + value10;
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value2 = value2 + value9;
    value2 = U32(U32(value2 < 255u) ? value2 : 255u);
    value3 = value3 + value8;
    value3 = U32(U32(value3 < 255u) ? value3 : 255u);
    goto done7;
done9:;
    value1 = udiv(((value1 * value10) & 65535u), 255u);
    value2 = udiv(((value2 * value9) & 65535u), 255u);
    value3 = udiv(((value3 * value8) & 65535u), 255u);
    goto done7;
done8:;
    word1 = value4;
    value4 = value4 ^ 255u;
    value7 = udiv(((word1 + value4) * value7), 255u);
    value7 = U32(U32(value7 < 255u) ? value7 : 255u);
    value1 = udiv(((value4 + value10) * value1), 255u);
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value2 = udiv(((value4 + value9) * value2), 255u);
    value2 = U32(U32(value2 < 255u) ? value2 : 255u);
    value3 = udiv(((value4 + value8) * value3), 255u);
    value3 = U32(U32(value3 < 255u) ? value3 : 255u);
done7:;
    store<U32>(value6, 0, ((((value2 << 8) | (value3 << 16)) | value1) | (value7 << 24)));
    value6 = value6 + 4u;
    value11 = value11 + value15;
    if (value13) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value6;
done4:;
    value11 = word1;
    value6 = word1 - 1u;
    store<U32>(word0, 28, value6);
    value12 = value12 + value16;
    value5 = value5 + load<U32>(input, 32);
    if (value11) goto repeat3;
    store<U32>(input, 20, value5);
branch2:;
}

// 原函式 3098
void recordwriters3098(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, word0, word1;
    value5 = load<U32>(input, 28);
    value1 = value5 - 1u;
    store<U32>(input, 28, value1);
    if (!value5) goto branch2;
    value5 = load<U32>(input, 52);
    value15 = value5 & 48u;
    value16 = ((value5 & 240u) - 16u) >> 4;
    value5 = load<U32>(input, 20);
    value12 = load<U32>(input, 0);
repeat3:;
    value7 = value5;
    value13 = value12;
    word0 = input;
    value14 = load<U32>(input, 24);
    if (!value14) goto branch4;
repeat5:;
    value1 = load<U32>(value13, 0);
    value4 = value1 >> 24;
    value8 = value1 & 255u;
    value2 = load<U32>(value7, 0);
    value3 = value2 >> 8;
    value11 = value2 >> 16;
    value9 = (value1 >> 8) & 255u;
    value10 = (value1 >> 16) & 255u;
    if (!value15) goto done6;
    if (value4 == 255u) goto done6;
    value10 = udiv((value4 * value10), 255u);
    value9 = udiv((value4 * value9), 255u);
    value8 = udiv((value4 * value8), 255u);
done6:;
    --value14;
    value6 = value2 >> 24;
    value1 = value2 & 255u;
    value2 = value3 & 255u;
    value3 = value11 & 255u;
    switch (value16) {
        case 0: goto done11;
        case 1: goto done10;
        case 2: goto done7;
        case 3: goto done9;
        case 4: goto done7;
        case 5: goto done7;
        case 6: goto done7;
        case 7: goto done8;
        default: goto done7;
    }
done11:;
    value11 = value4 ^ 255u;
    value6 = value4 + (udiv((value11 * value6), 255u));
    value1 = value10 + (udiv((value1 * value11), 255u));
    value2 = value9 + (udiv((value2 * value11), 255u));
    value3 = value8 + (udiv((value3 * value11), 255u));
    goto done7;
done10:;
    value1 = value1 + value10;
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value2 = value2 + value9;
    value2 = U32(U32(value2 < 255u) ? value2 : 255u);
    value3 = value3 + value8;
    value3 = U32(U32(value3 < 255u) ? value3 : 255u);
    goto done7;
done9:;
    value1 = udiv(((value1 * value10) & 65535u), 255u);
    value2 = udiv(((value2 * value9) & 65535u), 255u);
    value3 = udiv(((value3 * value8) & 65535u), 255u);
    goto done7;
done8:;
    word1 = value4;
    value4 = value4 ^ 255u;
    value6 = udiv(((word1 + value4) * value6), 255u);
    value6 = U32(U32(value6 < 255u) ? value6 : 255u);
    value1 = udiv(((value4 + value10) * value1), 255u);
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value2 = udiv(((value4 + value9) * value2), 255u);
    value2 = U32(U32(value2 < 255u) ? value2 : 255u);
    value3 = udiv(((value4 + value8) * value3), 255u);
    value3 = U32(U32(value3 < 255u) ? value3 : 255u);
done7:;
    store<U32>(value7, 0, ((((value2 << 8) | (value3 << 16)) | value1) | (value6 << 24)));
    value7 = value7 + 4u;
    value13 = value13 + 4u;
    if (value14) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value7 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value5 = value5 + load<U32>(input, 32);
    value12 = value12 + load<U32>(input, 12);
    if (value7) goto repeat3;
    store<U32>(input, 20, value5);
    store<U32>(input, 0, value12);
branch2:;
}

// 原函式 3100
void recordwriters3100(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0;
    U32 word1, word2;
    value1 = load<U32>(input, 28);
    value2 = value1 - 1u;
    store<U32>(input, 28, value2);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value5 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value6 = sdiv<S32>(word0, value1);
    if (value1) {
        value9 = sdiv<S32>(value5, 2u);
        value4 = sdiv<S32>(value6, 2u);
        value1 = load<U32>(input, 20);
        do {
            word0 = input;
            value7 = load<U32>(input, 24);
            if (value7) {
                value10 = value4 >> 16;
                value11 = load<U32>(input, 0);
                value2 = value1;
                value3 = value9;
                do {
                    word2 = (value11 + (load<U32>(input, 12) * value10)) + ((value3 >> 14) & 262140u);
                    value8 = load<U32>(word2, 0);
                    store<U32>(value2, 0, ((((value8 << 16) & 16711680u) | (value8 & 4278255360u)) | ((value8 >> 16) & 255u)));
                    value2 = value2 + 4u;
                    value3 = value3 + value5;
                    --value7;
                } while (value7);
                word1 = load<U32>(input, 28);
                goto done4;
            }
            word1 = value2;
        done4:;
            value3 = word1;
            value2 = word1 - 1u;
            store<U32>(word0, 28, value2);
            value4 = value4 + value6;
            value1 = value1 + load<U32>(input, 32);
        } while (value3);
        store<U32>(input, 20, value1);
    }
}

// 原函式 3101
void recordwriters3101(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    U32 value25 = 0, value26 = 0, word0, word1;
    value3 = load<U32>(input, 28);
    value1 = value3 - 1u;
    store<U32>(input, 28, value1);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value14 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value15 = sdiv<S32>(word0, value3);
    if (!value3) goto branch2;
    value16 = U32(load<U8>(input, 63));
    value17 = U32(load<U8>(input, 62));
    value18 = U32(load<U8>(input, 61));
    value19 = U32(load<U8>(input, 60));
    value3 = load<U32>(input, 52);
    value20 = value3 & 48u;
    value21 = value3 & 2u;
    value22 = value3 & 1u;
    value23 = sdiv<S32>(value14, 2u);
    value12 = sdiv<S32>(value15, 2u);
    value24 = ((value3 & 240u) - 16u) >> 4;
    value9 = load<U32>(input, 20);
repeat3:;
    word0 = input;
    value13 = load<U32>(input, 24);
    if (!value13) goto branch4;
    value25 = value12 >> 16;
    value26 = load<U32>(input, 0);
    value10 = value9;
    value3 = value23;
repeat5:;
    word1 = (value26 + (load<U32>(input, 12) * value25)) + ((value3 >> 14) & 262140u);
    value1 = load<U32>(word1, 0);
    value7 = value1 & 255u;
    value8 = (value1 >> 8) & 255u;
    value5 = (value1 >> 16) & 255u;
    value2 = load<U32>(value10, 0);
    if (value22) {
        value8 = udiv((value8 * value18), 255u);
        value7 = udiv((value7 * value19), 255u);
        value5 = udiv((value5 * value17), 255u);
    }
    value1 = value1 >> 24;
    word1 = udiv((value1 * value16), 255u);
    value1 = value21 ? word1 : value1;
    value4 = value2 >> 8;
    value11 = value2 >> 16;
    if (!value20) goto done7;
    if (value1 > 254u) goto done7;
    value5 = udiv((value1 * value5), 255u);
    value8 = udiv((value1 * value8), 255u);
    value7 = udiv((value1 * value7), 255u);
done7:;
    --value13;
    value6 = value2 & 255u;
    value2 = value4 & 255u;
    value4 = value11 & 255u;
    switch (value24) {
        case 0: goto done12;
        case 1: goto done11;
        case 2: goto done8;
        case 3: goto done10;
        case 4: goto done8;
        case 5: goto done8;
        case 6: goto done8;
        case 7: goto done9;
        default: goto done8;
    }
done12:;
    value1 = 255u - value1;
    value4 = value5 + (udiv((value1 * value4), 255u));
    value2 = value8 + (udiv((value1 * value2), 255u));
    value6 = value7 + (udiv((value1 * value6), 255u));
    goto done8;
done11:;
    value1 = value4 + value5;
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value2 + value8;
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value6 + value7;
    value6 = U32(U32(value1 < 255u) ? value1 : 255u);
    goto done8;
done10:;
    value4 = udiv((value4 * value5), 255u);
    value2 = udiv((value2 * value8), 255u);
    value6 = udiv((value6 * value7), 255u);
    goto done8;
done9:;
    value11 = 255u - value1;
    value1 = udiv(((value5 + value11) * value4), 255u);
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value8 + value11) * value2), 255u);
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value7 + value11) * value6), 255u);
    value6 = U32(U32(value1 < 255u) ? value1 : 255u);
done8:;
    store<U32>(value10, 0, (((value2 << 8) | value6) | (value4 << 16)));
    value10 = value10 + 4u;
    value3 = value3 + value14;
    if (value13) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value3 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value12 = value12 + value15;
    value9 = value9 + load<U32>(input, 32);
    if (value3) goto repeat3;
    store<U32>(input, 20, value9);
branch2:;
}

// 原函式 3102
void recordwriters3102(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, word0, word1;
    value3 = load<U32>(input, 28);
    value1 = value3 - 1u;
    store<U32>(input, 28, value1);
    if (!value3) goto branch2;
    value14 = U32(load<U8>(input, 63));
    value15 = U32(load<U8>(input, 62));
    value16 = U32(load<U8>(input, 61));
    value17 = U32(load<U8>(input, 60));
    value3 = load<U32>(input, 52);
    value18 = value3 & 48u;
    value19 = value3 & 2u;
    value20 = value3 & 1u;
    value21 = ((value3 & 240u) - 16u) >> 4;
    value9 = load<U32>(input, 20);
    value10 = load<U32>(input, 0);
repeat3:;
    value11 = value9;
    value3 = value10;
    word0 = input;
    value13 = load<U32>(input, 24);
    if (!value13) goto branch4;
repeat5:;
    value2 = load<U32>(value11, 0);
    value1 = load<U32>(value3, 0);
    value7 = value1 & 255u;
    value8 = (value1 >> 8) & 255u;
    value5 = (value1 >> 16) & 255u;
    if (value20) {
        value8 = udiv((value8 * value16), 255u);
        value7 = udiv((value7 * value17), 255u);
        value5 = udiv((value5 * value15), 255u);
    }
    value1 = value1 >> 24;
    word1 = udiv((value1 * value14), 255u);
    value1 = value19 ? word1 : value1;
    value4 = value2 >> 8;
    value12 = value2 >> 16;
    if (!value18) goto done7;
    if (value1 > 254u) goto done7;
    value5 = udiv((value1 * value5), 255u);
    value8 = udiv((value1 * value8), 255u);
    value7 = udiv((value1 * value7), 255u);
done7:;
    --value13;
    value6 = value2 & 255u;
    value2 = value4 & 255u;
    value4 = value12 & 255u;
    switch (value21) {
        case 0: goto done12;
        case 1: goto done11;
        case 2: goto done8;
        case 3: goto done10;
        case 4: goto done8;
        case 5: goto done8;
        case 6: goto done8;
        case 7: goto done9;
        default: goto done8;
    }
done12:;
    value1 = 255u - value1;
    value4 = value5 + (udiv((value1 * value4), 255u));
    value2 = value8 + (udiv((value1 * value2), 255u));
    value6 = value7 + (udiv((value1 * value6), 255u));
    goto done8;
done11:;
    value1 = value4 + value5;
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value2 + value8;
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value6 + value7;
    value6 = U32(U32(value1 < 255u) ? value1 : 255u);
    goto done8;
done10:;
    value4 = udiv((value4 * value5), 255u);
    value2 = udiv((value2 * value8), 255u);
    value6 = udiv((value6 * value7), 255u);
    goto done8;
done9:;
    value12 = 255u - value1;
    value1 = udiv(((value5 + value12) * value4), 255u);
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value8 + value12) * value2), 255u);
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value7 + value12) * value6), 255u);
    value6 = U32(U32(value1 < 255u) ? value1 : 255u);
done8:;
    store<U32>(value11, 0, (((value2 << 8) | value6) | (value4 << 16)));
    value11 = value11 + 4u;
    value3 = value3 + 4u;
    if (value13) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value3 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value9 = value9 + load<U32>(input, 32);
    value10 = value10 + load<U32>(input, 12);
    if (value3) goto repeat3;
    store<U32>(input, 20, value9);
    store<U32>(input, 0, value10);
branch2:;
}

// 原函式 3103
void recordwriters3103(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, word0, word1;
    value3 = load<U32>(input, 28);
    value6 = value3 - 1u;
    store<U32>(input, 28, value6);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value15 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value16 = sdiv<S32>(word0, value3);
    if (!value3) goto branch2;
    value3 = load<U32>(input, 52);
    value17 = value3 & 48u;
    value18 = sdiv<S32>(value15, 2u);
    value13 = sdiv<S32>(value16, 2u);
    value19 = ((value3 & 240u) - 16u) >> 4;
    value11 = load<U32>(input, 20);
repeat3:;
    word0 = input;
    value14 = load<U32>(input, 24);
    if (!value14) goto branch4;
    value20 = value13 >> 16;
    value21 = load<U32>(input, 0);
    value6 = value11;
    value3 = value18;
repeat5:;
    word1 = (value21 + (load<U32>(input, 12) * value20)) + ((value3 >> 14) & 262140u);
    value1 = load<U32>(word1, 0);
    value7 = value1 >> 24;
    value8 = value1 & 255u;
    value9 = (value1 >> 8) & 255u;
    value10 = (value1 >> 16) & 255u;
    value2 = load<U32>(value6, 0);
    value12 = value2 >> 8;
    value1 = value2 >> 16;
    if (!value17) goto done6;
    if (value7 == 255u) goto done6;
    value10 = udiv((value7 * value10), 255u);
    value9 = udiv((value7 * value9), 255u);
    value8 = udiv((value7 * value8), 255u);
done6:;
    --value14;
    value4 = value2 & 255u;
    value5 = value12 & 255u;
    value2 = value1 & 255u;
    switch (value19) {
        case 0: goto done11;
        case 1: goto done10;
        case 2: goto done7;
        case 3: goto done9;
        case 4: goto done7;
        case 5: goto done7;
        case 6: goto done7;
        case 7: goto done8;
        default: goto done7;
    }
done11:;
    value1 = value7 ^ 255u;
    value2 = value10 + (udiv((value2 * value1), 255u));
    value5 = value9 + (udiv((value1 * value5), 255u));
    value4 = value8 + (udiv((value1 * value4), 255u));
    goto done7;
done10:;
    value1 = value2 + value10;
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value5 + value9;
    value5 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value4 + value8;
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    goto done7;
done9:;
    value2 = udiv(((value2 * value10) & 65535u), 255u);
    value5 = udiv(((value5 * value9) & 65535u), 255u);
    value4 = udiv(((value4 * value8) & 65535u), 255u);
    goto done7;
done8:;
    value12 = value7 ^ 255u;
    value1 = udiv(((value10 + value12) * value2), 255u);
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value9 + value12) * value5), 255u);
    value5 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value8 + value12) * value4), 255u);
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
done7:;
    store<U32>(value6, 0, (((value5 << 8) | value4) | (value2 << 16)));
    value6 = value6 + 4u;
    value3 = value3 + value15;
    if (value14) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value6;
done4:;
    value3 = word1;
    value6 = word1 - 1u;
    store<U32>(word0, 28, value6);
    value13 = value13 + value16;
    value11 = value11 + load<U32>(input, 32);
    if (value3) goto repeat3;
    store<U32>(input, 20, value11);
branch2:;
}

// 原函式 3104
void recordwriters3104(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, word0, word1;
    value4 = load<U32>(input, 28);
    value1 = value4 - 1u;
    store<U32>(input, 28, value1);
    if (!value4) goto branch2;
    value4 = load<U32>(input, 52);
    value15 = value4 & 48u;
    value16 = ((value4 & 240u) - 16u) >> 4;
    value10 = load<U32>(input, 20);
    value11 = load<U32>(input, 0);
repeat3:;
    value12 = value10;
    value4 = value11;
    word0 = input;
    value14 = load<U32>(input, 24);
    if (!value14) goto branch4;
repeat5:;
    value3 = load<U32>(value4, 0);
    value7 = value3 >> 24;
    value8 = value3 & 255u;
    value1 = load<U32>(value12, 0);
    value13 = value1 >> 8;
    value2 = value1 >> 16;
    value9 = (value3 >> 8) & 255u;
    value3 = (value3 >> 16) & 255u;
    if (!value15) goto done6;
    if (value7 == 255u) goto done6;
    value3 = udiv((value3 * value7), 255u);
    value9 = udiv((value7 * value9), 255u);
    value8 = udiv((value7 * value8), 255u);
done6:;
    --value14;
    value1 = value1 & 255u;
    value5 = value13 & 255u;
    value6 = value2 & 255u;
    switch (value16) {
        case 0: goto done11;
        case 1: goto done10;
        case 2: goto done7;
        case 3: goto done9;
        case 4: goto done7;
        case 5: goto done7;
        case 6: goto done7;
        case 7: goto done8;
        default: goto done7;
    }
done11:;
    value2 = value7 ^ 255u;
    value6 = value3 + (udiv((value6 * value2), 255u));
    value5 = value9 + (udiv((value2 * value5), 255u));
    value1 = value8 + (udiv((value1 * value2), 255u));
    goto done7;
done10:;
    value2 = value3 + value6;
    value6 = U32(U32(value2 < 255u) ? value2 : 255u);
    value2 = value5 + value9;
    value5 = U32(U32(value2 < 255u) ? value2 : 255u);
    value1 = value1 + value8;
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    goto done7;
done9:;
    value6 = udiv(((value3 * value6) & 65535u), 255u);
    value5 = udiv(((value5 * value9) & 65535u), 255u);
    value1 = udiv(((value1 * value8) & 65535u), 255u);
    goto done7;
done8:;
    value13 = value7 ^ 255u;
    value2 = udiv(((value3 + value13) * value6), 255u);
    value6 = U32(U32(value2 < 255u) ? value2 : 255u);
    value2 = udiv(((value9 + value13) * value5), 255u);
    value5 = U32(U32(value2 < 255u) ? value2 : 255u);
    value1 = udiv(((value8 + value13) * value1), 255u);
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
done7:;
    store<U32>(value12, 0, (((value5 << 8) | value1) | (value6 << 16)));
    value12 = value12 + 4u;
    value4 = value4 + 4u;
    if (value14) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value4 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value10 = value10 + load<U32>(input, 32);
    value11 = value11 + load<U32>(input, 12);
    if (value4) goto repeat3;
    store<U32>(input, 20, value10);
    store<U32>(input, 0, value11);
branch2:;
}

// 原函式 3105
void recordwriters3105(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    U32 value25 = 0, value26 = 0, word0, word1;
    value3 = load<U32>(input, 28);
    value1 = value3 - 1u;
    store<U32>(input, 28, value1);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value14 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value15 = sdiv<S32>(word0, value3);
    if (!value3) goto branch2;
    value16 = U32(load<U8>(input, 63));
    value17 = U32(load<U8>(input, 62));
    value18 = U32(load<U8>(input, 61));
    value19 = U32(load<U8>(input, 60));
    value3 = load<U32>(input, 52);
    value20 = value3 & 48u;
    value21 = value3 & 2u;
    value22 = value3 & 1u;
    value23 = sdiv<S32>(value14, 2u);
    value12 = sdiv<S32>(value15, 2u);
    value24 = ((value3 & 240u) - 16u) >> 4;
    value9 = load<U32>(input, 20);
repeat3:;
    word0 = input;
    value13 = load<U32>(input, 24);
    if (!value13) goto branch4;
    value25 = value12 >> 16;
    value26 = load<U32>(input, 0);
    value10 = value9;
    value3 = value23;
repeat5:;
    word1 = (value26 + (load<U32>(input, 12) * value25)) + ((value3 >> 14) & 262140u);
    value1 = load<U32>(word1, 0);
    value7 = value1 & 255u;
    value8 = (value1 >> 8) & 255u;
    value5 = (value1 >> 16) & 255u;
    value2 = load<U32>(value10, 0);
    if (value22) {
        value8 = udiv((value8 * value18), 255u);
        value7 = udiv((value7 * value19), 255u);
        value5 = udiv((value5 * value17), 255u);
    }
    value1 = value1 >> 24;
    word1 = udiv((value1 * value16), 255u);
    value1 = value21 ? word1 : value1;
    value4 = value2 >> 8;
    value11 = value2 >> 16;
    if (!value20) goto done7;
    if (value1 > 254u) goto done7;
    value5 = udiv((value1 * value5), 255u);
    value8 = udiv((value1 * value8), 255u);
    value7 = udiv((value1 * value7), 255u);
done7:;
    --value13;
    value6 = value2 & 255u;
    value2 = value4 & 255u;
    value4 = value11 & 255u;
    switch (value24) {
        case 0: goto done12;
        case 1: goto done11;
        case 2: goto done8;
        case 3: goto done10;
        case 4: goto done8;
        case 5: goto done8;
        case 6: goto done8;
        case 7: goto done9;
        default: goto done8;
    }
done12:;
    value1 = 255u - value1;
    value6 = value5 + (udiv((value1 * value6), 255u));
    value2 = value8 + (udiv((value1 * value2), 255u));
    value4 = value7 + (udiv((value1 * value4), 255u));
    goto done8;
done11:;
    value1 = value5 + value6;
    value6 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value2 + value8;
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value4 + value7;
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    goto done8;
done10:;
    value6 = udiv((value5 * value6), 255u);
    value2 = udiv((value2 * value8), 255u);
    value4 = udiv((value4 * value7), 255u);
    goto done8;
done9:;
    value11 = 255u - value1;
    value1 = udiv(((value5 + value11) * value6), 255u);
    value6 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value8 + value11) * value2), 255u);
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value7 + value11) * value4), 255u);
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
done8:;
    store<U32>(value10, 0, (((value2 << 8) | (value4 << 16)) | value6));
    value10 = value10 + 4u;
    value3 = value3 + value14;
    if (value13) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value3 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value12 = value12 + value15;
    value9 = value9 + load<U32>(input, 32);
    if (value3) goto repeat3;
    store<U32>(input, 20, value9);
branch2:;
}

// 原函式 3106
void recordwriters3106(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, word0, word1;
    value3 = load<U32>(input, 28);
    value1 = value3 - 1u;
    store<U32>(input, 28, value1);
    if (!value3) goto branch2;
    value14 = U32(load<U8>(input, 63));
    value15 = U32(load<U8>(input, 62));
    value16 = U32(load<U8>(input, 61));
    value17 = U32(load<U8>(input, 60));
    value3 = load<U32>(input, 52);
    value18 = value3 & 48u;
    value19 = value3 & 2u;
    value20 = value3 & 1u;
    value21 = ((value3 & 240u) - 16u) >> 4;
    value9 = load<U32>(input, 20);
    value10 = load<U32>(input, 0);
repeat3:;
    value11 = value9;
    value3 = value10;
    word0 = input;
    value13 = load<U32>(input, 24);
    if (!value13) goto branch4;
repeat5:;
    value2 = load<U32>(value11, 0);
    value1 = load<U32>(value3, 0);
    value7 = value1 & 255u;
    value8 = (value1 >> 8) & 255u;
    value5 = (value1 >> 16) & 255u;
    if (value20) {
        value8 = udiv((value8 * value16), 255u);
        value7 = udiv((value7 * value17), 255u);
        value5 = udiv((value5 * value15), 255u);
    }
    value1 = value1 >> 24;
    word1 = udiv((value1 * value14), 255u);
    value1 = value19 ? word1 : value1;
    value4 = value2 >> 8;
    value12 = value2 >> 16;
    if (!value18) goto done7;
    if (value1 > 254u) goto done7;
    value5 = udiv((value1 * value5), 255u);
    value8 = udiv((value1 * value8), 255u);
    value7 = udiv((value1 * value7), 255u);
done7:;
    --value13;
    value6 = value2 & 255u;
    value2 = value4 & 255u;
    value4 = value12 & 255u;
    switch (value21) {
        case 0: goto done12;
        case 1: goto done11;
        case 2: goto done8;
        case 3: goto done10;
        case 4: goto done8;
        case 5: goto done8;
        case 6: goto done8;
        case 7: goto done9;
        default: goto done8;
    }
done12:;
    value1 = 255u - value1;
    value6 = value5 + (udiv((value1 * value6), 255u));
    value2 = value8 + (udiv((value1 * value2), 255u));
    value4 = value7 + (udiv((value1 * value4), 255u));
    goto done8;
done11:;
    value1 = value5 + value6;
    value6 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value2 + value8;
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value4 + value7;
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    goto done8;
done10:;
    value6 = udiv((value5 * value6), 255u);
    value2 = udiv((value2 * value8), 255u);
    value4 = udiv((value4 * value7), 255u);
    goto done8;
done9:;
    value12 = 255u - value1;
    value1 = udiv(((value5 + value12) * value6), 255u);
    value6 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value8 + value12) * value2), 255u);
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value7 + value12) * value4), 255u);
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
done8:;
    store<U32>(value11, 0, (((value2 << 8) | (value4 << 16)) | value6));
    value11 = value11 + 4u;
    value3 = value3 + 4u;
    if (value13) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value3 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value9 = value9 + load<U32>(input, 32);
    value10 = value10 + load<U32>(input, 12);
    if (value3) goto repeat3;
    store<U32>(input, 20, value9);
    store<U32>(input, 0, value10);
branch2:;
}

// 原函式 3107
void recordwriters3107(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, word0, word1;
    value3 = load<U32>(input, 28);
    value6 = value3 - 1u;
    store<U32>(input, 28, value6);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value15 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value16 = sdiv<S32>(word0, value3);
    if (!value3) goto branch2;
    value3 = load<U32>(input, 52);
    value17 = value3 & 48u;
    value18 = sdiv<S32>(value15, 2u);
    value13 = sdiv<S32>(value16, 2u);
    value19 = ((value3 & 240u) - 16u) >> 4;
    value11 = load<U32>(input, 20);
repeat3:;
    word0 = input;
    value14 = load<U32>(input, 24);
    if (!value14) goto branch4;
    value20 = value13 >> 16;
    value21 = load<U32>(input, 0);
    value6 = value11;
    value3 = value18;
repeat5:;
    word1 = (value21 + (load<U32>(input, 12) * value20)) + ((value3 >> 14) & 262140u);
    value1 = load<U32>(word1, 0);
    value7 = value1 >> 24;
    value8 = value1 & 255u;
    value9 = (value1 >> 8) & 255u;
    value10 = (value1 >> 16) & 255u;
    value2 = load<U32>(value6, 0);
    value12 = value2 >> 8;
    value1 = value2 >> 16;
    if (!value17) goto done6;
    if (value7 == 255u) goto done6;
    value10 = udiv((value7 * value10), 255u);
    value9 = udiv((value7 * value9), 255u);
    value8 = udiv((value7 * value8), 255u);
done6:;
    --value14;
    value4 = value2 & 255u;
    value5 = value12 & 255u;
    value2 = value1 & 255u;
    switch (value19) {
        case 0: goto done11;
        case 1: goto done10;
        case 2: goto done7;
        case 3: goto done9;
        case 4: goto done7;
        case 5: goto done7;
        case 6: goto done7;
        case 7: goto done8;
        default: goto done7;
    }
done11:;
    value1 = value7 ^ 255u;
    value4 = value10 + (udiv((value1 * value4), 255u));
    value5 = value9 + (udiv((value1 * value5), 255u));
    value2 = value8 + (udiv((value1 * value2), 255u));
    goto done7;
done10:;
    value1 = value4 + value10;
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value5 + value9;
    value5 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value2 + value8;
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    goto done7;
done9:;
    value4 = udiv(((value4 * value10) & 65535u), 255u);
    value5 = udiv(((value5 * value9) & 65535u), 255u);
    value2 = udiv(((value2 * value8) & 65535u), 255u);
    goto done7;
done8:;
    value12 = value7 ^ 255u;
    value1 = udiv(((value10 + value12) * value4), 255u);
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value9 + value12) * value5), 255u);
    value5 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value8 + value12) * value2), 255u);
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
done7:;
    store<U32>(value6, 0, (((value5 << 8) | (value2 << 16)) | value4));
    value6 = value6 + 4u;
    value3 = value3 + value15;
    if (value14) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value6;
done4:;
    value3 = word1;
    value6 = word1 - 1u;
    store<U32>(word0, 28, value6);
    value13 = value13 + value16;
    value11 = value11 + load<U32>(input, 32);
    if (value3) goto repeat3;
    store<U32>(input, 20, value11);
branch2:;
}

// 原函式 3108
void recordwriters3108(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, word0, word1;
    value4 = load<U32>(input, 28);
    value1 = value4 - 1u;
    store<U32>(input, 28, value1);
    if (!value4) goto branch2;
    value4 = load<U32>(input, 52);
    value15 = value4 & 48u;
    value16 = ((value4 & 240u) - 16u) >> 4;
    value10 = load<U32>(input, 20);
    value11 = load<U32>(input, 0);
repeat3:;
    value12 = value10;
    value4 = value11;
    word0 = input;
    value14 = load<U32>(input, 24);
    if (!value14) goto branch4;
repeat5:;
    value3 = load<U32>(value4, 0);
    value7 = value3 >> 24;
    value8 = value3 & 255u;
    value1 = load<U32>(value12, 0);
    value13 = value1 >> 8;
    value2 = value1 >> 16;
    value9 = (value3 >> 8) & 255u;
    value3 = (value3 >> 16) & 255u;
    if (!value15) goto done6;
    if (value7 == 255u) goto done6;
    value3 = udiv((value3 * value7), 255u);
    value9 = udiv((value7 * value9), 255u);
    value8 = udiv((value7 * value8), 255u);
done6:;
    --value14;
    value1 = value1 & 255u;
    value5 = value13 & 255u;
    value6 = value2 & 255u;
    switch (value16) {
        case 0: goto done11;
        case 1: goto done10;
        case 2: goto done7;
        case 3: goto done9;
        case 4: goto done7;
        case 5: goto done7;
        case 6: goto done7;
        case 7: goto done8;
        default: goto done7;
    }
done11:;
    value2 = value7 ^ 255u;
    value1 = value3 + (udiv((value2 * value1), 255u));
    value5 = value9 + (udiv((value2 * value5), 255u));
    value6 = value8 + (udiv((value2 * value6), 255u));
    goto done7;
done10:;
    value1 = value1 + value3;
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value2 = value5 + value9;
    value5 = U32(U32(value2 < 255u) ? value2 : 255u);
    value2 = value6 + value8;
    value6 = U32(U32(value2 < 255u) ? value2 : 255u);
    goto done7;
done9:;
    value1 = udiv(((value1 * value3) & 65535u), 255u);
    value5 = udiv(((value5 * value9) & 65535u), 255u);
    value6 = udiv(((value6 * value8) & 65535u), 255u);
    goto done7;
done8:;
    value13 = value7 ^ 255u;
    value1 = udiv(((value3 + value13) * value1), 255u);
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value2 = udiv(((value9 + value13) * value5), 255u);
    value5 = U32(U32(value2 < 255u) ? value2 : 255u);
    value2 = udiv(((value8 + value13) * value6), 255u);
    value6 = U32(U32(value2 < 255u) ? value2 : 255u);
done7:;
    store<U32>(value12, 0, (((value5 << 8) | (value6 << 16)) | value1));
    value12 = value12 + 4u;
    value4 = value4 + 4u;
    if (value14) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value4 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value10 = value10 + load<U32>(input, 32);
    value11 = value11 + load<U32>(input, 12);
    if (value4) goto repeat3;
    store<U32>(input, 20, value10);
    store<U32>(input, 0, value11);
branch2:;
}

// 原函式 3109
void recordwriters3109(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    U32 value25 = 0, value26 = 0, value27 = 0, value28 = 0, word0, word1;
    value4 = load<U32>(input, 28);
    value1 = value4 - 1u;
    store<U32>(input, 28, value1);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value16 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value17 = sdiv<S32>(word0, value4);
    if (!value4) goto branch2;
    value18 = U32(load<U8>(input, 63));
    value19 = U32(load<U8>(input, 62));
    value20 = U32(load<U8>(input, 61));
    value21 = U32(load<U8>(input, 60));
    value4 = load<U32>(input, 52);
    value22 = value4 & 48u;
    value23 = value4 & 2u;
    value24 = value4 & 1u;
    value25 = sdiv<S32>(value16, 2u);
    value13 = sdiv<S32>(value17, 2u);
    value26 = ((value4 & 240u) - 16u) >> 4;
    value10 = load<U32>(input, 20);
repeat3:;
    word0 = input;
    value14 = load<U32>(input, 24);
    if (!value14) goto branch4;
    value27 = value13 >> 16;
    value28 = load<U32>(input, 0);
    value11 = value10;
    value4 = value25;
repeat5:;
    word1 = (value28 + (load<U32>(input, 12) * value27)) + ((value4 >> 14) & 262140u);
    value1 = load<U32>(word1, 0);
    value8 = value1 >> 24;
    value9 = (value1 >> 8) & 255u;
    value6 = (value1 >> 16) & 255u;
    value2 = load<U32>(value11, 0);
    if (value24) {
        value9 = udiv((value9 * value19), 255u);
        value8 = udiv((value8 * value21), 255u);
        value6 = udiv((value6 * value20), 255u);
    }
    value5 = value1 & 255u;
    word1 = udiv((value5 * value18), 255u);
    value5 = value23 ? word1 : value5;
    value12 = value2 >> 8;
    value3 = value2 >> 16;
    if (!value22) goto done7;
    if (value5 > 254u) goto done7;
    value9 = udiv((value5 * value9), 255u);
    value6 = udiv((value5 * value6), 255u);
    value8 = udiv((value5 * value8), 255u);
done7:;
    --value14;
    value15 = value2 >> 24;
    value1 = value2 & 255u;
    value7 = value12 & 255u;
    value2 = value3 & 255u;
    switch (value26) {
        case 0: goto done12;
        case 1: goto done11;
        case 2: goto done8;
        case 3: goto done10;
        case 4: goto done8;
        case 5: goto done8;
        case 6: goto done8;
        case 7: goto done9;
        default: goto done8;
    }
done12:;
    value3 = 255u - value5;
    value15 = (udiv((value3 * value15), 255u)) + value5;
    value1 = value9 + (udiv((value1 * value3), 255u));
    value7 = value6 + (udiv((value3 * value7), 255u));
    value2 = value8 + (udiv((value2 * value3), 255u));
    goto done8;
done11:;
    value1 = value1 + value9;
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value3 = value6 + value7;
    value7 = U32(U32(value3 < 255u) ? value3 : 255u);
    value3 = value2 + value8;
    value2 = U32(U32(value3 < 255u) ? value3 : 255u);
    goto done8;
done10:;
    value1 = udiv((value1 * value9), 255u);
    value7 = udiv((value6 * value7), 255u);
    value2 = udiv((value2 * value8), 255u);
    goto done8;
done9:;
    value12 = 255u - value5;
    value1 = udiv(((value9 + value12) * value1), 255u);
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value3 = udiv(((value6 + value12) * value7), 255u);
    value7 = U32(U32(value3 < 255u) ? value3 : 255u);
    value3 = udiv(((value8 + value12) * value2), 255u);
    value2 = U32(U32(value3 < 255u) ? value3 : 255u);
done8:;
    store<U32>(value11, 0, ((((value7 << 8) | (value2 << 16)) | value1) | (value15 << 24)));
    value11 = value11 + 4u;
    value4 = value4 + value16;
    if (value14) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value4 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value13 = value13 + value17;
    value10 = value10 + load<U32>(input, 32);
    if (value4) goto repeat3;
    store<U32>(input, 20, value10);
branch2:;
}

// 原函式 3110
void recordwriters3110(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, word0;
    U32 word1;
    value4 = load<U32>(input, 28);
    value1 = value4 - 1u;
    store<U32>(input, 28, value1);
    if (!value4) goto branch2;
    value16 = U32(load<U8>(input, 63));
    value17 = U32(load<U8>(input, 62));
    value18 = U32(load<U8>(input, 61));
    value19 = U32(load<U8>(input, 60));
    value4 = load<U32>(input, 52);
    value20 = value4 & 48u;
    value21 = value4 & 2u;
    value22 = value4 & 1u;
    value23 = ((value4 & 240u) - 16u) >> 4;
    value10 = load<U32>(input, 20);
    value11 = load<U32>(input, 0);
repeat3:;
    value12 = value10;
    value4 = value11;
    word0 = input;
    value14 = load<U32>(input, 24);
    if (!value14) goto branch4;
repeat5:;
    value2 = load<U32>(value12, 0);
    value1 = load<U32>(value4, 0);
    value8 = value1 >> 24;
    value9 = (value1 >> 8) & 255u;
    value6 = (value1 >> 16) & 255u;
    if (value22) {
        value9 = udiv((value9 * value17), 255u);
        value8 = udiv((value8 * value19), 255u);
        value6 = udiv((value6 * value18), 255u);
    }
    value5 = value1 & 255u;
    word1 = udiv((value5 * value16), 255u);
    value5 = value21 ? word1 : value5;
    value13 = value2 >> 8;
    value3 = value2 >> 16;
    if (!value20) goto done7;
    if (value5 > 254u) goto done7;
    value9 = udiv((value5 * value9), 255u);
    value6 = udiv((value5 * value6), 255u);
    value8 = udiv((value5 * value8), 255u);
done7:;
    --value14;
    value15 = value2 >> 24;
    value1 = value2 & 255u;
    value7 = value13 & 255u;
    value2 = value3 & 255u;
    switch (value23) {
        case 0: goto done12;
        case 1: goto done11;
        case 2: goto done8;
        case 3: goto done10;
        case 4: goto done8;
        case 5: goto done8;
        case 6: goto done8;
        case 7: goto done9;
        default: goto done8;
    }
done12:;
    value3 = 255u - value5;
    value15 = (udiv((value3 * value15), 255u)) + value5;
    value1 = value9 + (udiv((value1 * value3), 255u));
    value7 = value6 + (udiv((value3 * value7), 255u));
    value2 = value8 + (udiv((value2 * value3), 255u));
    goto done8;
done11:;
    value1 = value1 + value9;
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value3 = value6 + value7;
    value7 = U32(U32(value3 < 255u) ? value3 : 255u);
    value3 = value2 + value8;
    value2 = U32(U32(value3 < 255u) ? value3 : 255u);
    goto done8;
done10:;
    value1 = udiv((value1 * value9), 255u);
    value7 = udiv((value6 * value7), 255u);
    value2 = udiv((value2 * value8), 255u);
    goto done8;
done9:;
    value13 = 255u - value5;
    value1 = udiv(((value9 + value13) * value1), 255u);
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value3 = udiv(((value6 + value13) * value7), 255u);
    value7 = U32(U32(value3 < 255u) ? value3 : 255u);
    value3 = udiv(((value8 + value13) * value2), 255u);
    value2 = U32(U32(value3 < 255u) ? value3 : 255u);
done8:;
    store<U32>(value12, 0, ((((value7 << 8) | (value2 << 16)) | value1) | (value15 << 24)));
    value12 = value12 + 4u;
    value4 = value4 + 4u;
    if (value14) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value4 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value10 = value10 + load<U32>(input, 32);
    value11 = value11 + load<U32>(input, 12);
    if (value4) goto repeat3;
    store<U32>(input, 20, value10);
    store<U32>(input, 0, value11);
branch2:;
}

// 原函式 3111
void recordwriters3111(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, word0, word1, word3;
    value1 = load<U32>(input, 28);
    value2 = value1 - 1u;
    store<U32>(input, 28, value2);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value10 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value11 = sdiv<S32>(word0, value1);
    if (value1) {
        value12 = U32(load<U8>(input, 63));
        value13 = U32(load<U8>(input, 62));
        value14 = U32(load<U8>(input, 61));
        value15 = U32(load<U8>(input, 60));
        value1 = load<U32>(input, 52);
        value16 = value1 & 2u;
        value17 = value1 & 1u;
        value18 = sdiv<S32>(value10, 2u);
        value5 = sdiv<S32>(value11, 2u);
        value3 = load<U32>(input, 20);
        do {
            word0 = input;
            value6 = load<U32>(input, 24);
            if (value6) {
                value19 = value5 >> 16;
                value20 = load<U32>(input, 0);
                value7 = value3;
                value1 = value18;
                do {
                    word1 = (value20 + (load<U32>(input, 12) * value19)) + ((value1 >> 14) & 262140u);
                    value2 = load<U32>(word1, 0);
                    value8 = value2 >> 24;
                    value9 = (value2 >> 8) & 255u;
                    value4 = (value2 >> 16) & 255u;
                    if (value17) {
                        value9 = udiv((value9 * value13), 255u);
                        value8 = udiv((value8 * value15), 255u);
                        value4 = udiv((value4 * value14), 255u);
                    }
                    value2 = value2 & 255u;
                    --value6;
                    word3 = udiv((value2 * value12), 255u);
                    store<U32>(value7, 0, ((((value4 << 8) | value9) | (value8 << 16)) | ((value16 ? word3 : value2) << 24)));
                    value7 = value7 + 4u;
                    value1 = value1 + value10;
                } while (value6);
                word1 = load<U32>(input, 28);
                goto done4;
            }
            word1 = value2;
        done4:;
            value1 = word1;
            value2 = word1 - 1u;
            store<U32>(word0, 28, value2);
            value5 = value5 + value11;
            value3 = value3 + load<U32>(input, 32);
        } while (value1);
        store<U32>(input, 20, value3);
    }
}

// 原函式 3112
void recordwriters3112(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, word0, word1, word3;
    value1 = load<U32>(input, 28);
    value2 = value1 - 1u;
    store<U32>(input, 28, value2);
    if (value1) {
        value10 = U32(load<U8>(input, 63));
        value11 = U32(load<U8>(input, 62));
        value12 = U32(load<U8>(input, 61));
        value13 = U32(load<U8>(input, 60));
        value1 = load<U32>(input, 52);
        value14 = value1 & 2u;
        value15 = value1 & 1u;
        value3 = load<U32>(input, 20);
        value4 = load<U32>(input, 0);
        do {
            value6 = value3;
            value1 = value4;
            word0 = input;
            value7 = load<U32>(input, 24);
            if (value7) {
                do {
                    value2 = load<U32>(value1, 0);
                    value8 = value2 >> 24;
                    value9 = (value2 >> 8) & 255u;
                    value5 = (value2 >> 16) & 255u;
                    if (value15) {
                        value9 = udiv((value9 * value11), 255u);
                        value8 = udiv((value8 * value13), 255u);
                        value5 = udiv((value5 * value12), 255u);
                    }
                    --value7;
                    value2 = value2 & 255u;
                    word3 = udiv((value2 * value10), 255u);
                    store<U32>(value6, 0, ((((value5 << 8) | (value8 << 16)) | value9) | ((value14 ? word3 : value2) << 24)));
                    value6 = value6 + 4u;
                    value1 = value1 + 4u;
                } while (value7);
                word1 = load<U32>(input, 28);
                goto done4;
            }
            word1 = value2;
        done4:;
            value1 = word1;
            value2 = word1 - 1u;
            store<U32>(word0, 28, value2);
            value3 = value3 + load<U32>(input, 32);
            value4 = value4 + load<U32>(input, 12);
        } while (value1);
        store<U32>(input, 20, value3);
        store<U32>(input, 0, value4);
    }
}

// 原函式 3113
void recordwriters3113(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, word0, word1;
    value5 = load<U32>(input, 28);
    value6 = value5 - 1u;
    store<U32>(input, 28, value6);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value15 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value16 = sdiv<S32>(word0, value5);
    if (!value5) goto branch2;
    value5 = load<U32>(input, 52);
    value17 = value5 & 48u;
    value18 = sdiv<S32>(value15, 2u);
    value12 = sdiv<S32>(value16, 2u);
    value19 = ((value5 & 240u) - 16u) >> 4;
    value5 = load<U32>(input, 20);
repeat3:;
    word0 = input;
    value13 = load<U32>(input, 24);
    if (!value13) goto branch4;
    value20 = value12 >> 16;
    value21 = load<U32>(input, 0);
    value6 = value5;
    value11 = value18;
repeat5:;
    word1 = (value21 + (load<U32>(input, 12) * value20)) + ((value11 >> 14) & 262140u);
    value1 = load<U32>(word1, 0);
    value4 = value1 & 255u;
    value8 = value1 >> 24;
    value9 = (value1 >> 8) & 255u;
    value10 = (value1 >> 16) & 255u;
    value1 = load<U32>(value6, 0);
    value2 = value1 >> 8;
    value3 = value1 >> 16;
    if (!value17) goto done6;
    if (value4 == 255u) goto done6;
    value9 = udiv((value4 * value9), 255u);
    value10 = udiv((value4 * value10), 255u);
    value8 = udiv((value4 * value8), 255u);
done6:;
    --value13;
    value7 = value1 >> 24;
    value1 = value1 & 255u;
    value2 = value2 & 255u;
    value3 = value3 & 255u;
    switch (value19) {
        case 0: goto done11;
        case 1: goto done10;
        case 2: goto done7;
        case 3: goto done9;
        case 4: goto done7;
        case 5: goto done7;
        case 6: goto done7;
        case 7: goto done8;
        default: goto done7;
    }
done11:;
    value14 = value4 ^ 255u;
    value7 = value4 + (udiv((value14 * value7), 255u));
    value1 = value9 + (udiv((value1 * value14), 255u));
    value2 = value10 + (udiv((value2 * value14), 255u));
    value3 = value8 + (udiv((value3 * value14), 255u));
    goto done7;
done10:;
    value1 = value1 + value9;
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value2 = value2 + value10;
    value2 = U32(U32(value2 < 255u) ? value2 : 255u);
    value3 = value3 + value8;
    value3 = U32(U32(value3 < 255u) ? value3 : 255u);
    goto done7;
done9:;
    value1 = udiv(((value1 * value9) & 65535u), 255u);
    value2 = udiv(((value2 * value10) & 65535u), 255u);
    value3 = udiv(((value3 * value8) & 65535u), 255u);
    goto done7;
done8:;
    word1 = value4;
    value4 = value4 ^ 255u;
    value7 = udiv(((word1 + value4) * value7), 255u);
    value7 = U32(U32(value7 < 255u) ? value7 : 255u);
    value1 = udiv(((value4 + value9) * value1), 255u);
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value2 = udiv(((value4 + value10) * value2), 255u);
    value2 = U32(U32(value2 < 255u) ? value2 : 255u);
    value3 = udiv(((value4 + value8) * value3), 255u);
    value3 = U32(U32(value3 < 255u) ? value3 : 255u);
done7:;
    store<U32>(value6, 0, ((((value2 << 8) | (value3 << 16)) | value1) | (value7 << 24)));
    value6 = value6 + 4u;
    value11 = value11 + value15;
    if (value13) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value6;
done4:;
    value11 = word1;
    value6 = word1 - 1u;
    store<U32>(word0, 28, value6);
    value12 = value12 + value16;
    value5 = value5 + load<U32>(input, 32);
    if (value11) goto repeat3;
    store<U32>(input, 20, value5);
branch2:;
}

// 原函式 3114
void recordwriters3114(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, word0, word1;
    value5 = load<U32>(input, 28);
    value1 = value5 - 1u;
    store<U32>(input, 28, value1);
    if (!value5) goto branch2;
    value5 = load<U32>(input, 52);
    value15 = value5 & 48u;
    value16 = ((value5 & 240u) - 16u) >> 4;
    value5 = load<U32>(input, 20);
    value12 = load<U32>(input, 0);
repeat3:;
    value7 = value5;
    value13 = value12;
    word0 = input;
    value14 = load<U32>(input, 24);
    if (!value14) goto branch4;
repeat5:;
    value1 = load<U32>(value13, 0);
    value4 = value1 & 255u;
    value8 = value1 >> 24;
    value2 = load<U32>(value7, 0);
    value3 = value2 >> 8;
    value11 = value2 >> 16;
    value9 = (value1 >> 8) & 255u;
    value10 = (value1 >> 16) & 255u;
    if (!value15) goto done6;
    if (value4 == 255u) goto done6;
    value9 = udiv((value4 * value9), 255u);
    value10 = udiv((value4 * value10), 255u);
    value8 = udiv((value4 * value8), 255u);
done6:;
    --value14;
    value6 = value2 >> 24;
    value1 = value2 & 255u;
    value2 = value3 & 255u;
    value3 = value11 & 255u;
    switch (value16) {
        case 0: goto done11;
        case 1: goto done10;
        case 2: goto done7;
        case 3: goto done9;
        case 4: goto done7;
        case 5: goto done7;
        case 6: goto done7;
        case 7: goto done8;
        default: goto done7;
    }
done11:;
    value11 = value4 ^ 255u;
    value6 = value4 + (udiv((value11 * value6), 255u));
    value1 = value9 + (udiv((value1 * value11), 255u));
    value2 = value10 + (udiv((value2 * value11), 255u));
    value3 = value8 + (udiv((value3 * value11), 255u));
    goto done7;
done10:;
    value1 = value1 + value9;
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value2 = value2 + value10;
    value2 = U32(U32(value2 < 255u) ? value2 : 255u);
    value3 = value3 + value8;
    value3 = U32(U32(value3 < 255u) ? value3 : 255u);
    goto done7;
done9:;
    value1 = udiv(((value1 * value9) & 65535u), 255u);
    value2 = udiv(((value2 * value10) & 65535u), 255u);
    value3 = udiv(((value3 * value8) & 65535u), 255u);
    goto done7;
done8:;
    word1 = value4;
    value4 = value4 ^ 255u;
    value6 = udiv(((word1 + value4) * value6), 255u);
    value6 = U32(U32(value6 < 255u) ? value6 : 255u);
    value1 = udiv(((value4 + value9) * value1), 255u);
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value2 = udiv(((value4 + value10) * value2), 255u);
    value2 = U32(U32(value2 < 255u) ? value2 : 255u);
    value3 = udiv(((value4 + value8) * value3), 255u);
    value3 = U32(U32(value3 < 255u) ? value3 : 255u);
done7:;
    store<U32>(value7, 0, ((((value2 << 8) | (value3 << 16)) | value1) | (value6 << 24)));
    value7 = value7 + 4u;
    value13 = value13 + 4u;
    if (value14) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value7 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value5 = value5 + load<U32>(input, 32);
    value12 = value12 + load<U32>(input, 12);
    if (value7) goto repeat3;
    store<U32>(input, 20, value5);
    store<U32>(input, 0, value12);
branch2:;
}

// 原函式 3115
void recordwriters3115(U32 input) {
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
                    word2 = load<U32>(word2, 0);
                    store<U32>(value3, 0, U32(__builtin_rotateleft32(word2, 24u)));
                    value2 = value3 + 4u;
                    value9 = value5 - 1u;
                    value1 = value12;
                }
                if (value5 != 1u) {
                    do {
                        word2 = (value8 + (load<U32>(input, 12) * value7)) + ((value1 >> 14) & 262140u);
                        word2 = load<U32>(word2, 0);
                        store<U32>(value2, 0, U32(__builtin_rotateleft32(word2, 24u)));
                        value1 = value1 + value4;
                        word2 = (value8 + (load<U32>(input, 12) * value7)) + ((value1 >> 14) & 262140u);
                        word2 = load<U32>(word2, 0);
                        store<U32>(value2, 4, U32(__builtin_rotateleft32(word2, 24u)));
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

// 原函式 3116
void recordwriters3116(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    U32 value25 = 0, value26 = 0, word0, word1;
    value3 = load<U32>(input, 28);
    value1 = value3 - 1u;
    store<U32>(input, 28, value1);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value14 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value15 = sdiv<S32>(word0, value3);
    if (!value3) goto branch2;
    value16 = U32(load<U8>(input, 63));
    value17 = U32(load<U8>(input, 62));
    value18 = U32(load<U8>(input, 61));
    value19 = U32(load<U8>(input, 60));
    value3 = load<U32>(input, 52);
    value20 = value3 & 48u;
    value21 = value3 & 2u;
    value22 = value3 & 1u;
    value23 = sdiv<S32>(value14, 2u);
    value12 = sdiv<S32>(value15, 2u);
    value24 = ((value3 & 240u) - 16u) >> 4;
    value9 = load<U32>(input, 20);
repeat3:;
    word0 = input;
    value13 = load<U32>(input, 24);
    if (!value13) goto branch4;
    value25 = value12 >> 16;
    value26 = load<U32>(input, 0);
    value10 = value9;
    value3 = value23;
repeat5:;
    word1 = (value26 + (load<U32>(input, 12) * value25)) + ((value3 >> 14) & 262140u);
    value1 = load<U32>(word1, 0);
    value7 = value1 >> 24;
    value8 = (value1 >> 8) & 255u;
    value5 = (value1 >> 16) & 255u;
    value2 = load<U32>(value10, 0);
    if (value22) {
        value8 = udiv((value8 * value17), 255u);
        value7 = udiv((value7 * value19), 255u);
        value5 = udiv((value5 * value18), 255u);
    }
    value1 = value1 & 255u;
    word1 = udiv((value1 * value16), 255u);
    value1 = value21 ? word1 : value1;
    value4 = value2 >> 8;
    value11 = value2 >> 16;
    if (!value20) goto done7;
    if (value1 > 254u) goto done7;
    value8 = udiv((value1 * value8), 255u);
    value5 = udiv((value1 * value5), 255u);
    value7 = udiv((value1 * value7), 255u);
done7:;
    --value13;
    value6 = value2 & 255u;
    value2 = value4 & 255u;
    value4 = value11 & 255u;
    switch (value24) {
        case 0: goto done12;
        case 1: goto done11;
        case 2: goto done8;
        case 3: goto done10;
        case 4: goto done8;
        case 5: goto done8;
        case 6: goto done8;
        case 7: goto done9;
        default: goto done8;
    }
done12:;
    value1 = 255u - value1;
    value4 = value8 + (udiv((value1 * value4), 255u));
    value2 = value5 + (udiv((value1 * value2), 255u));
    value6 = value7 + (udiv((value1 * value6), 255u));
    goto done8;
done11:;
    value1 = value4 + value8;
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value2 + value5;
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value6 + value7;
    value6 = U32(U32(value1 < 255u) ? value1 : 255u);
    goto done8;
done10:;
    value4 = udiv((value4 * value8), 255u);
    value2 = udiv((value2 * value5), 255u);
    value6 = udiv((value6 * value7), 255u);
    goto done8;
done9:;
    value11 = 255u - value1;
    value1 = udiv(((value8 + value11) * value4), 255u);
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value5 + value11) * value2), 255u);
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value7 + value11) * value6), 255u);
    value6 = U32(U32(value1 < 255u) ? value1 : 255u);
done8:;
    store<U32>(value10, 0, (((value2 << 8) | value6) | (value4 << 16)));
    value10 = value10 + 4u;
    value3 = value3 + value14;
    if (value13) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value3 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value12 = value12 + value15;
    value9 = value9 + load<U32>(input, 32);
    if (value3) goto repeat3;
    store<U32>(input, 20, value9);
branch2:;
}

// 原函式 3117
void recordwriters3117(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, word0, word1;
    value3 = load<U32>(input, 28);
    value1 = value3 - 1u;
    store<U32>(input, 28, value1);
    if (!value3) goto branch2;
    value14 = U32(load<U8>(input, 63));
    value15 = U32(load<U8>(input, 62));
    value16 = U32(load<U8>(input, 61));
    value17 = U32(load<U8>(input, 60));
    value3 = load<U32>(input, 52);
    value18 = value3 & 48u;
    value19 = value3 & 2u;
    value20 = value3 & 1u;
    value21 = ((value3 & 240u) - 16u) >> 4;
    value9 = load<U32>(input, 20);
    value10 = load<U32>(input, 0);
repeat3:;
    value11 = value9;
    value3 = value10;
    word0 = input;
    value13 = load<U32>(input, 24);
    if (!value13) goto branch4;
repeat5:;
    value2 = load<U32>(value11, 0);
    value1 = load<U32>(value3, 0);
    value7 = value1 >> 24;
    value8 = (value1 >> 8) & 255u;
    value5 = (value1 >> 16) & 255u;
    if (value20) {
        value8 = udiv((value8 * value15), 255u);
        value7 = udiv((value7 * value17), 255u);
        value5 = udiv((value5 * value16), 255u);
    }
    value1 = value1 & 255u;
    word1 = udiv((value1 * value14), 255u);
    value1 = value19 ? word1 : value1;
    value4 = value2 >> 8;
    value12 = value2 >> 16;
    if (!value18) goto done7;
    if (value1 > 254u) goto done7;
    value8 = udiv((value1 * value8), 255u);
    value5 = udiv((value1 * value5), 255u);
    value7 = udiv((value1 * value7), 255u);
done7:;
    --value13;
    value6 = value2 & 255u;
    value2 = value4 & 255u;
    value4 = value12 & 255u;
    switch (value21) {
        case 0: goto done12;
        case 1: goto done11;
        case 2: goto done8;
        case 3: goto done10;
        case 4: goto done8;
        case 5: goto done8;
        case 6: goto done8;
        case 7: goto done9;
        default: goto done8;
    }
done12:;
    value1 = 255u - value1;
    value4 = value8 + (udiv((value1 * value4), 255u));
    value2 = value5 + (udiv((value1 * value2), 255u));
    value6 = value7 + (udiv((value1 * value6), 255u));
    goto done8;
done11:;
    value1 = value4 + value8;
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value2 + value5;
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value6 + value7;
    value6 = U32(U32(value1 < 255u) ? value1 : 255u);
    goto done8;
done10:;
    value4 = udiv((value4 * value8), 255u);
    value2 = udiv((value2 * value5), 255u);
    value6 = udiv((value6 * value7), 255u);
    goto done8;
done9:;
    value12 = 255u - value1;
    value1 = udiv(((value8 + value12) * value4), 255u);
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value5 + value12) * value2), 255u);
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value7 + value12) * value6), 255u);
    value6 = U32(U32(value1 < 255u) ? value1 : 255u);
done8:;
    store<U32>(value11, 0, (((value2 << 8) | value6) | (value4 << 16)));
    value11 = value11 + 4u;
    value3 = value3 + 4u;
    if (value13) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value3 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value9 = value9 + load<U32>(input, 32);
    value10 = value10 + load<U32>(input, 12);
    if (value3) goto repeat3;
    store<U32>(input, 20, value9);
    store<U32>(input, 0, value10);
branch2:;
}

// 原函式 3118
void recordwriters3118(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, word0;
    U32 word1, word2;
    value1 = load<U32>(input, 28);
    value2 = value1 - 1u;
    store<U32>(input, 28, value2);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value8 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value9 = sdiv<S32>(word0, value1);
    if (value1) {
        value11 = U32(load<U8>(input, 62));
        value12 = U32(load<U8>(input, 61));
        value13 = U32(load<U8>(input, 60));
        value14 = load<U32>(input, 52) & 1u;
        value15 = sdiv<S32>(value8, 2u);
        value5 = sdiv<S32>(value9, 2u);
        value1 = load<U32>(input, 20);
        do {
            word0 = input;
            value6 = load<U32>(input, 24);
            if (value6) {
                value16 = value5 >> 16;
                value17 = load<U32>(input, 0);
                value2 = value1;
                value4 = value15;
                do {
                    word1 = (value17 + (load<U32>(input, 12) * value16)) + ((value4 >> 14) & 262140u);
                    value3 = load<U32>(word1, 0);
                    value10 = value3 >> 24;
                    value7 = (value3 >> 8) & 255u;
                    value3 = (value3 >> 16) & 255u;
                    --value6;
                    word1 = value2;
                    if (value14) {
                        value7 = udiv((value7 * value11), 255u);
                        value3 = udiv((value3 * value12), 255u);
                        word2 = udiv((value10 * value13), 255u);
                        goto done6;
                    }
                    word2 = value10;
                done6:;
                    store<U32>(word1, 0, (word2 | ((value3 << 8) | (value7 << 16))));
                    value2 = value2 + 4u;
                    value4 = value4 + value8;
                } while (value6);
                word1 = load<U32>(input, 28);
                goto done4;
            }
            word1 = value2;
        done4:;
            value4 = word1;
            value2 = word1 - 1u;
            store<U32>(word0, 28, value2);
            value5 = value5 + value9;
            value1 = value1 + load<U32>(input, 32);
        } while (value4);
        store<U32>(input, 20, value1);
    }
}

// 原函式 3119
void recordwriters3119(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 word0, word1;
    value2 = load<U32>(input, 28);
    value1 = value2 - 1u;
    store<U32>(input, 28, value1);
    if (value2) {
        value9 = U32(load<U8>(input, 62));
        value10 = U32(load<U8>(input, 61));
        value11 = U32(load<U8>(input, 60));
        value12 = load<U32>(input, 52) & 1u;
        value3 = load<U32>(input, 20);
        value4 = load<U32>(input, 0);
        do {
            value5 = value3;
            value2 = value4;
            word0 = input;
            value6 = load<U32>(input, 24);
            if (value6) {
                do {
                    --value6;
                    value1 = load<U32>(value2, 0);
                    value7 = value1 >> 24;
                    value8 = (value1 >> 8) & 255u;
                    value1 = (value1 >> 16) & 255u;
                    if (value12) {
                        value8 = udiv((value8 * value9), 255u);
                        value7 = udiv((value7 * value11), 255u);
                        value1 = udiv((value1 * value10), 255u);
                    }
                    store<U32>(value5, 0, (((value1 << 8) | value7) | (value8 << 16)));
                    value5 = value5 + 4u;
                    value2 = value2 + 4u;
                } while (value6);
                word1 = load<U32>(input, 28);
                goto done4;
            }
            word1 = value1;
        done4:;
            value2 = word1;
            value1 = word1 - 1u;
            store<U32>(word0, 28, value1);
            value3 = value3 + load<U32>(input, 32);
            value4 = value4 + load<U32>(input, 12);
        } while (value2);
        store<U32>(input, 20, value3);
        store<U32>(input, 0, value4);
    }
}

// 原函式 3121
void recordwriters3121(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, word0, word1;
    value3 = load<U32>(input, 28);
    value6 = value3 - 1u;
    store<U32>(input, 28, value6);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value15 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value16 = sdiv<S32>(word0, value3);
    if (!value3) goto branch2;
    value3 = load<U32>(input, 52);
    value17 = value3 & 48u;
    value18 = sdiv<S32>(value15, 2u);
    value13 = sdiv<S32>(value16, 2u);
    value19 = ((value3 & 240u) - 16u) >> 4;
    value11 = load<U32>(input, 20);
repeat3:;
    word0 = input;
    value14 = load<U32>(input, 24);
    if (!value14) goto branch4;
    value20 = value13 >> 16;
    value21 = load<U32>(input, 0);
    value6 = value11;
    value3 = value18;
repeat5:;
    word1 = (value21 + (load<U32>(input, 12) * value20)) + ((value3 >> 14) & 262140u);
    value1 = load<U32>(word1, 0);
    value7 = value1 & 255u;
    value8 = value1 >> 24;
    value9 = (value1 >> 8) & 255u;
    value10 = (value1 >> 16) & 255u;
    value2 = load<U32>(value6, 0);
    value12 = value2 >> 8;
    value1 = value2 >> 16;
    if (!value17) goto done6;
    if (value7 == 255u) goto done6;
    value9 = udiv((value7 * value9), 255u);
    value10 = udiv((value7 * value10), 255u);
    value8 = udiv((value7 * value8), 255u);
done6:;
    --value14;
    value4 = value2 & 255u;
    value5 = value12 & 255u;
    value2 = value1 & 255u;
    switch (value19) {
        case 0: goto done11;
        case 1: goto done10;
        case 2: goto done7;
        case 3: goto done9;
        case 4: goto done7;
        case 5: goto done7;
        case 6: goto done7;
        case 7: goto done8;
        default: goto done7;
    }
done11:;
    value1 = value7 ^ 255u;
    value2 = value9 + (udiv((value2 * value1), 255u));
    value5 = value10 + (udiv((value1 * value5), 255u));
    value4 = value8 + (udiv((value1 * value4), 255u));
    goto done7;
done10:;
    value1 = value2 + value9;
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value5 + value10;
    value5 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value4 + value8;
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    goto done7;
done9:;
    value2 = udiv(((value2 * value9) & 65535u), 255u);
    value5 = udiv(((value5 * value10) & 65535u), 255u);
    value4 = udiv(((value4 * value8) & 65535u), 255u);
    goto done7;
done8:;
    value12 = value7 ^ 255u;
    value1 = udiv(((value9 + value12) * value2), 255u);
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value10 + value12) * value5), 255u);
    value5 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value8 + value12) * value4), 255u);
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
done7:;
    store<U32>(value6, 0, (((value5 << 8) | value4) | (value2 << 16)));
    value6 = value6 + 4u;
    value3 = value3 + value15;
    if (value14) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value6;
done4:;
    value3 = word1;
    value6 = word1 - 1u;
    store<U32>(word0, 28, value6);
    value13 = value13 + value16;
    value11 = value11 + load<U32>(input, 32);
    if (value3) goto repeat3;
    store<U32>(input, 20, value11);
branch2:;
}

// 原函式 3122
void recordwriters3122(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, word0, word1;
    value4 = load<U32>(input, 28);
    value1 = value4 - 1u;
    store<U32>(input, 28, value1);
    if (!value4) goto branch2;
    value4 = load<U32>(input, 52);
    value15 = value4 & 48u;
    value16 = ((value4 & 240u) - 16u) >> 4;
    value10 = load<U32>(input, 20);
    value11 = load<U32>(input, 0);
repeat3:;
    value12 = value10;
    value4 = value11;
    word0 = input;
    value14 = load<U32>(input, 24);
    if (!value14) goto branch4;
repeat5:;
    value3 = load<U32>(value4, 0);
    value7 = value3 & 255u;
    value8 = value3 >> 24;
    value1 = load<U32>(value12, 0);
    value13 = value1 >> 8;
    value2 = value1 >> 16;
    value9 = (value3 >> 8) & 255u;
    value3 = (value3 >> 16) & 255u;
    if (!value15) goto done6;
    if (value7 == 255u) goto done6;
    value9 = udiv((value7 * value9), 255u);
    value3 = udiv((value3 * value7), 255u);
    value8 = udiv((value7 * value8), 255u);
done6:;
    --value14;
    value1 = value1 & 255u;
    value5 = value13 & 255u;
    value6 = value2 & 255u;
    switch (value16) {
        case 0: goto done11;
        case 1: goto done10;
        case 2: goto done7;
        case 3: goto done9;
        case 4: goto done7;
        case 5: goto done7;
        case 6: goto done7;
        case 7: goto done8;
        default: goto done7;
    }
done11:;
    value2 = value7 ^ 255u;
    value6 = value9 + (udiv((value6 * value2), 255u));
    value5 = value3 + (udiv((value2 * value5), 255u));
    value1 = value8 + (udiv((value1 * value2), 255u));
    goto done7;
done10:;
    value2 = value6 + value9;
    value6 = U32(U32(value2 < 255u) ? value2 : 255u);
    value2 = value3 + value5;
    value5 = U32(U32(value2 < 255u) ? value2 : 255u);
    value1 = value1 + value8;
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    goto done7;
done9:;
    value6 = udiv(((value6 * value9) & 65535u), 255u);
    value5 = udiv(((value3 * value5) & 65535u), 255u);
    value1 = udiv(((value1 * value8) & 65535u), 255u);
    goto done7;
done8:;
    value13 = value7 ^ 255u;
    value2 = udiv(((value9 + value13) * value6), 255u);
    value6 = U32(U32(value2 < 255u) ? value2 : 255u);
    value2 = udiv(((value3 + value13) * value5), 255u);
    value5 = U32(U32(value2 < 255u) ? value2 : 255u);
    value1 = udiv(((value8 + value13) * value1), 255u);
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
done7:;
    store<U32>(value12, 0, (((value5 << 8) | value1) | (value6 << 16)));
    value12 = value12 + 4u;
    value4 = value4 + 4u;
    if (value14) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value4 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value10 = value10 + load<U32>(input, 32);
    value11 = value11 + load<U32>(input, 12);
    if (value4) goto repeat3;
    store<U32>(input, 20, value10);
    store<U32>(input, 0, value11);
branch2:;
}

// 原函式 3123
void recordwriters3123(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    U32 value25 = 0, value26 = 0, word0, word1;
    value3 = load<U32>(input, 28);
    value1 = value3 - 1u;
    store<U32>(input, 28, value1);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value14 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value15 = sdiv<S32>(word0, value3);
    if (!value3) goto branch2;
    value16 = U32(load<U8>(input, 63));
    value17 = U32(load<U8>(input, 62));
    value18 = U32(load<U8>(input, 61));
    value19 = U32(load<U8>(input, 60));
    value3 = load<U32>(input, 52);
    value20 = value3 & 48u;
    value21 = value3 & 2u;
    value22 = value3 & 1u;
    value23 = sdiv<S32>(value14, 2u);
    value12 = sdiv<S32>(value15, 2u);
    value24 = ((value3 & 240u) - 16u) >> 4;
    value9 = load<U32>(input, 20);
repeat3:;
    word0 = input;
    value13 = load<U32>(input, 24);
    if (!value13) goto branch4;
    value25 = value12 >> 16;
    value26 = load<U32>(input, 0);
    value10 = value9;
    value3 = value23;
repeat5:;
    word1 = (value26 + (load<U32>(input, 12) * value25)) + ((value3 >> 14) & 262140u);
    value1 = load<U32>(word1, 0);
    value7 = value1 >> 24;
    value8 = (value1 >> 8) & 255u;
    value5 = (value1 >> 16) & 255u;
    value2 = load<U32>(value10, 0);
    if (value22) {
        value8 = udiv((value8 * value17), 255u);
        value7 = udiv((value7 * value19), 255u);
        value5 = udiv((value5 * value18), 255u);
    }
    value1 = value1 & 255u;
    word1 = udiv((value1 * value16), 255u);
    value1 = value21 ? word1 : value1;
    value4 = value2 >> 8;
    value11 = value2 >> 16;
    if (!value20) goto done7;
    if (value1 > 254u) goto done7;
    value8 = udiv((value1 * value8), 255u);
    value5 = udiv((value1 * value5), 255u);
    value7 = udiv((value1 * value7), 255u);
done7:;
    --value13;
    value6 = value2 & 255u;
    value2 = value4 & 255u;
    value4 = value11 & 255u;
    switch (value24) {
        case 0: goto done12;
        case 1: goto done11;
        case 2: goto done8;
        case 3: goto done10;
        case 4: goto done8;
        case 5: goto done8;
        case 6: goto done8;
        case 7: goto done9;
        default: goto done8;
    }
done12:;
    value1 = 255u - value1;
    value6 = value8 + (udiv((value1 * value6), 255u));
    value2 = value5 + (udiv((value1 * value2), 255u));
    value4 = value7 + (udiv((value1 * value4), 255u));
    goto done8;
done11:;
    value1 = value6 + value8;
    value6 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value2 + value5;
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value4 + value7;
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    goto done8;
done10:;
    value6 = udiv((value6 * value8), 255u);
    value2 = udiv((value2 * value5), 255u);
    value4 = udiv((value4 * value7), 255u);
    goto done8;
done9:;
    value11 = 255u - value1;
    value1 = udiv(((value8 + value11) * value6), 255u);
    value6 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value5 + value11) * value2), 255u);
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value7 + value11) * value4), 255u);
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
done8:;
    store<U32>(value10, 0, (((value2 << 8) | (value4 << 16)) | value6));
    value10 = value10 + 4u;
    value3 = value3 + value14;
    if (value13) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value3 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value12 = value12 + value15;
    value9 = value9 + load<U32>(input, 32);
    if (value3) goto repeat3;
    store<U32>(input, 20, value9);
branch2:;
}

// 原函式 3124
void recordwriters3124(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, word0, word1;
    value3 = load<U32>(input, 28);
    value1 = value3 - 1u;
    store<U32>(input, 28, value1);
    if (!value3) goto branch2;
    value14 = U32(load<U8>(input, 63));
    value15 = U32(load<U8>(input, 62));
    value16 = U32(load<U8>(input, 61));
    value17 = U32(load<U8>(input, 60));
    value3 = load<U32>(input, 52);
    value18 = value3 & 48u;
    value19 = value3 & 2u;
    value20 = value3 & 1u;
    value21 = ((value3 & 240u) - 16u) >> 4;
    value9 = load<U32>(input, 20);
    value10 = load<U32>(input, 0);
repeat3:;
    value11 = value9;
    value3 = value10;
    word0 = input;
    value13 = load<U32>(input, 24);
    if (!value13) goto branch4;
repeat5:;
    value2 = load<U32>(value11, 0);
    value1 = load<U32>(value3, 0);
    value7 = value1 >> 24;
    value8 = (value1 >> 8) & 255u;
    value5 = (value1 >> 16) & 255u;
    if (value20) {
        value8 = udiv((value8 * value15), 255u);
        value7 = udiv((value7 * value17), 255u);
        value5 = udiv((value5 * value16), 255u);
    }
    value1 = value1 & 255u;
    word1 = udiv((value1 * value14), 255u);
    value1 = value19 ? word1 : value1;
    value4 = value2 >> 8;
    value12 = value2 >> 16;
    if (!value18) goto done7;
    if (value1 > 254u) goto done7;
    value8 = udiv((value1 * value8), 255u);
    value5 = udiv((value1 * value5), 255u);
    value7 = udiv((value1 * value7), 255u);
done7:;
    --value13;
    value6 = value2 & 255u;
    value2 = value4 & 255u;
    value4 = value12 & 255u;
    switch (value21) {
        case 0: goto done12;
        case 1: goto done11;
        case 2: goto done8;
        case 3: goto done10;
        case 4: goto done8;
        case 5: goto done8;
        case 6: goto done8;
        case 7: goto done9;
        default: goto done8;
    }
done12:;
    value1 = 255u - value1;
    value6 = value8 + (udiv((value1 * value6), 255u));
    value2 = value5 + (udiv((value1 * value2), 255u));
    value4 = value7 + (udiv((value1 * value4), 255u));
    goto done8;
done11:;
    value1 = value6 + value8;
    value6 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value2 + value5;
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value4 + value7;
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    goto done8;
done10:;
    value6 = udiv((value6 * value8), 255u);
    value2 = udiv((value2 * value5), 255u);
    value4 = udiv((value4 * value7), 255u);
    goto done8;
done9:;
    value12 = 255u - value1;
    value1 = udiv(((value8 + value12) * value6), 255u);
    value6 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value5 + value12) * value2), 255u);
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value7 + value12) * value4), 255u);
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
done8:;
    store<U32>(value11, 0, (((value2 << 8) | (value4 << 16)) | value6));
    value11 = value11 + 4u;
    value3 = value3 + 4u;
    if (value13) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value3 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value9 = value9 + load<U32>(input, 32);
    value10 = value10 + load<U32>(input, 12);
    if (value3) goto repeat3;
    store<U32>(input, 20, value9);
    store<U32>(input, 0, value10);
branch2:;
}

// 原函式 3125
void recordwriters3125(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, word0;
    U32 word1;
    value1 = load<U32>(input, 28);
    value2 = value1 - 1u;
    store<U32>(input, 28, value2);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value9 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value10 = sdiv<S32>(word0, value1);
    if (value1) {
        value11 = U32(load<U8>(input, 62));
        value12 = U32(load<U8>(input, 61));
        value13 = U32(load<U8>(input, 60));
        value14 = load<U32>(input, 52) & 1u;
        value15 = sdiv<S32>(value9, 2u);
        value6 = sdiv<S32>(value10, 2u);
        value1 = load<U32>(input, 20);
        do {
            word0 = input;
            value7 = load<U32>(input, 24);
            if (value7) {
                value16 = value6 >> 16;
                value17 = load<U32>(input, 0);
                value2 = value1;
                value4 = value15;
                do {
                    word1 = (value17 + (load<U32>(input, 12) * value16)) + ((value4 >> 14) & 262140u);
                    value3 = load<U32>(word1, 0);
                    value5 = value3 >> 24;
                    value8 = (value3 >> 8) & 255u;
                    value3 = (value3 >> 16) & 255u;
                    --value7;
                    if (value14) {
                        value8 = udiv((value8 * value11), 255u);
                        value3 = udiv((value3 * value12), 255u);
                        value5 = udiv((value5 * value13), 255u);
                    }
                    store<U32>(value2, 0, (((value3 << 8) | value8) | (value5 << 16)));
                    value2 = value2 + 4u;
                    value4 = value4 + value9;
                } while (value7);
                word1 = load<U32>(input, 28);
                goto done4;
            }
            word1 = value2;
        done4:;
            value4 = word1;
            value2 = word1 - 1u;
            store<U32>(word0, 28, value2);
            value6 = value6 + value10;
            value1 = value1 + load<U32>(input, 32);
        } while (value4);
        store<U32>(input, 20, value1);
    }
}

// 原函式 3126
void recordwriters3126(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 word0, word1;
    value2 = load<U32>(input, 28);
    value1 = value2 - 1u;
    store<U32>(input, 28, value1);
    if (value2) {
        value9 = U32(load<U8>(input, 62));
        value10 = U32(load<U8>(input, 61));
        value11 = U32(load<U8>(input, 60));
        value12 = load<U32>(input, 52) & 1u;
        value3 = load<U32>(input, 20);
        value4 = load<U32>(input, 0);
        do {
            value5 = value3;
            value2 = value4;
            word0 = input;
            value6 = load<U32>(input, 24);
            if (value6) {
                do {
                    --value6;
                    value1 = load<U32>(value2, 0);
                    value7 = value1 >> 24;
                    value8 = (value1 >> 8) & 255u;
                    value1 = (value1 >> 16) & 255u;
                    if (value12) {
                        value8 = udiv((value8 * value9), 255u);
                        value7 = udiv((value7 * value11), 255u);
                        value1 = udiv((value1 * value10), 255u);
                    }
                    store<U32>(value5, 0, (((value1 << 8) | (value7 << 16)) | value8));
                    value5 = value5 + 4u;
                    value2 = value2 + 4u;
                } while (value6);
                word1 = load<U32>(input, 28);
                goto done4;
            }
            word1 = value1;
        done4:;
            value2 = word1;
            value1 = word1 - 1u;
            store<U32>(word0, 28, value1);
            value3 = value3 + load<U32>(input, 32);
            value4 = value4 + load<U32>(input, 12);
        } while (value2);
        store<U32>(input, 20, value3);
        store<U32>(input, 0, value4);
    }
}

// 原函式 3127
void recordwriters3127(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, word0, word1;
    value3 = load<U32>(input, 28);
    value6 = value3 - 1u;
    store<U32>(input, 28, value6);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value15 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value16 = sdiv<S32>(word0, value3);
    if (!value3) goto branch2;
    value3 = load<U32>(input, 52);
    value17 = value3 & 48u;
    value18 = sdiv<S32>(value15, 2u);
    value13 = sdiv<S32>(value16, 2u);
    value19 = ((value3 & 240u) - 16u) >> 4;
    value11 = load<U32>(input, 20);
repeat3:;
    word0 = input;
    value14 = load<U32>(input, 24);
    if (!value14) goto branch4;
    value20 = value13 >> 16;
    value21 = load<U32>(input, 0);
    value6 = value11;
    value3 = value18;
repeat5:;
    word1 = (value21 + (load<U32>(input, 12) * value20)) + ((value3 >> 14) & 262140u);
    value1 = load<U32>(word1, 0);
    value7 = value1 & 255u;
    value8 = value1 >> 24;
    value9 = (value1 >> 8) & 255u;
    value10 = (value1 >> 16) & 255u;
    value2 = load<U32>(value6, 0);
    value12 = value2 >> 8;
    value1 = value2 >> 16;
    if (!value17) goto done6;
    if (value7 == 255u) goto done6;
    value9 = udiv((value7 * value9), 255u);
    value10 = udiv((value7 * value10), 255u);
    value8 = udiv((value7 * value8), 255u);
done6:;
    --value14;
    value4 = value2 & 255u;
    value5 = value12 & 255u;
    value2 = value1 & 255u;
    switch (value19) {
        case 0: goto done11;
        case 1: goto done10;
        case 2: goto done7;
        case 3: goto done9;
        case 4: goto done7;
        case 5: goto done7;
        case 6: goto done7;
        case 7: goto done8;
        default: goto done7;
    }
done11:;
    value1 = value7 ^ 255u;
    value4 = value9 + (udiv((value1 * value4), 255u));
    value5 = value10 + (udiv((value1 * value5), 255u));
    value2 = value8 + (udiv((value1 * value2), 255u));
    goto done7;
done10:;
    value1 = value4 + value9;
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value5 + value10;
    value5 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value2 + value8;
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    goto done7;
done9:;
    value4 = udiv(((value4 * value9) & 65535u), 255u);
    value5 = udiv(((value5 * value10) & 65535u), 255u);
    value2 = udiv(((value2 * value8) & 65535u), 255u);
    goto done7;
done8:;
    value12 = value7 ^ 255u;
    value1 = udiv(((value9 + value12) * value4), 255u);
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value10 + value12) * value5), 255u);
    value5 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value8 + value12) * value2), 255u);
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
done7:;
    store<U32>(value6, 0, (((value5 << 8) | (value2 << 16)) | value4));
    value6 = value6 + 4u;
    value3 = value3 + value15;
    if (value14) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value6;
done4:;
    value3 = word1;
    value6 = word1 - 1u;
    store<U32>(word0, 28, value6);
    value13 = value13 + value16;
    value11 = value11 + load<U32>(input, 32);
    if (value3) goto repeat3;
    store<U32>(input, 20, value11);
branch2:;
}

// 原函式 3128
void recordwriters3128(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, word0, word1;
    value4 = load<U32>(input, 28);
    value1 = value4 - 1u;
    store<U32>(input, 28, value1);
    if (!value4) goto branch2;
    value4 = load<U32>(input, 52);
    value15 = value4 & 48u;
    value16 = ((value4 & 240u) - 16u) >> 4;
    value10 = load<U32>(input, 20);
    value11 = load<U32>(input, 0);
repeat3:;
    value12 = value10;
    value4 = value11;
    word0 = input;
    value14 = load<U32>(input, 24);
    if (!value14) goto branch4;
repeat5:;
    value3 = load<U32>(value4, 0);
    value7 = value3 & 255u;
    value8 = value3 >> 24;
    value1 = load<U32>(value12, 0);
    value13 = value1 >> 8;
    value2 = value1 >> 16;
    value9 = (value3 >> 8) & 255u;
    value3 = (value3 >> 16) & 255u;
    if (!value15) goto done6;
    if (value7 == 255u) goto done6;
    value9 = udiv((value7 * value9), 255u);
    value3 = udiv((value3 * value7), 255u);
    value8 = udiv((value7 * value8), 255u);
done6:;
    --value14;
    value1 = value1 & 255u;
    value5 = value13 & 255u;
    value6 = value2 & 255u;
    switch (value16) {
        case 0: goto done11;
        case 1: goto done10;
        case 2: goto done7;
        case 3: goto done9;
        case 4: goto done7;
        case 5: goto done7;
        case 6: goto done7;
        case 7: goto done8;
        default: goto done7;
    }
done11:;
    value2 = value7 ^ 255u;
    value1 = value9 + (udiv((value2 * value1), 255u));
    value5 = value3 + (udiv((value2 * value5), 255u));
    value6 = value8 + (udiv((value2 * value6), 255u));
    goto done7;
done10:;
    value1 = value1 + value9;
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value2 = value3 + value5;
    value5 = U32(U32(value2 < 255u) ? value2 : 255u);
    value2 = value6 + value8;
    value6 = U32(U32(value2 < 255u) ? value2 : 255u);
    goto done7;
done9:;
    value1 = udiv(((value1 * value9) & 65535u), 255u);
    value5 = udiv(((value3 * value5) & 65535u), 255u);
    value6 = udiv(((value6 * value8) & 65535u), 255u);
    goto done7;
done8:;
    value13 = value7 ^ 255u;
    value1 = udiv(((value9 + value13) * value1), 255u);
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value2 = udiv(((value3 + value13) * value5), 255u);
    value5 = U32(U32(value2 < 255u) ? value2 : 255u);
    value2 = udiv(((value8 + value13) * value6), 255u);
    value6 = U32(U32(value2 < 255u) ? value2 : 255u);
done7:;
    store<U32>(value12, 0, (((value5 << 8) | (value6 << 16)) | value1));
    value12 = value12 + 4u;
    value4 = value4 + 4u;
    if (value14) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value4 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value10 = value10 + load<U32>(input, 32);
    value11 = value11 + load<U32>(input, 12);
    if (value4) goto repeat3;
    store<U32>(input, 20, value10);
    store<U32>(input, 0, value11);
branch2:;
}

// 原函式 3130
void recordwriters3130(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    U32 value25 = 0, value26 = 0, value27 = 0, value28 = 0, word0, word1;
    value4 = load<U32>(input, 28);
    value1 = value4 - 1u;
    store<U32>(input, 28, value1);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value16 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value17 = sdiv<S32>(word0, value4);
    if (!value4) goto branch2;
    value18 = U32(load<U8>(input, 63));
    value19 = U32(load<U8>(input, 62));
    value20 = U32(load<U8>(input, 61));
    value21 = U32(load<U8>(input, 60));
    value4 = load<U32>(input, 52);
    value22 = value4 & 48u;
    value23 = value4 & 2u;
    value24 = value4 & 1u;
    value25 = sdiv<S32>(value16, 2u);
    value13 = sdiv<S32>(value17, 2u);
    value26 = ((value4 & 240u) - 16u) >> 4;
    value10 = load<U32>(input, 20);
repeat3:;
    word0 = input;
    value14 = load<U32>(input, 24);
    if (!value14) goto branch4;
    value27 = value13 >> 16;
    value28 = load<U32>(input, 0);
    value11 = value10;
    value4 = value25;
repeat5:;
    word1 = (value28 + (load<U32>(input, 12) * value27)) + ((value4 >> 14) & 262140u);
    value1 = load<U32>(word1, 0);
    value8 = value1 & 255u;
    value9 = (value1 >> 8) & 255u;
    value6 = (value1 >> 16) & 255u;
    value2 = load<U32>(value11, 0);
    if (value24) {
        value8 = udiv((value8 * value19), 255u);
        value9 = udiv((value9 * value20), 255u);
        value6 = udiv((value6 * value21), 255u);
    }
    value5 = value1 >> 24;
    word1 = udiv((value5 * value18), 255u);
    value5 = value23 ? word1 : value5;
    value12 = value2 >> 8;
    value3 = value2 >> 16;
    if (!value22) goto done7;
    if (value5 > 254u) goto done7;
    value8 = udiv((value5 * value8), 255u);
    value9 = udiv((value5 * value9), 255u);
    value6 = udiv((value5 * value6), 255u);
done7:;
    --value14;
    value15 = value2 >> 24;
    value1 = value2 & 255u;
    value7 = value12 & 255u;
    value2 = value3 & 255u;
    switch (value26) {
        case 0: goto done12;
        case 1: goto done11;
        case 2: goto done8;
        case 3: goto done10;
        case 4: goto done8;
        case 5: goto done8;
        case 6: goto done8;
        case 7: goto done9;
        default: goto done8;
    }
done12:;
    value3 = 255u - value5;
    value15 = (udiv((value3 * value15), 255u)) + value5;
    value1 = value8 + (udiv((value1 * value3), 255u));
    value7 = value9 + (udiv((value3 * value7), 255u));
    value2 = value6 + (udiv((value2 * value3), 255u));
    goto done8;
done11:;
    value1 = value1 + value8;
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value3 = value7 + value9;
    value7 = U32(U32(value3 < 255u) ? value3 : 255u);
    value3 = value2 + value6;
    value2 = U32(U32(value3 < 255u) ? value3 : 255u);
    goto done8;
done10:;
    value1 = udiv((value1 * value8), 255u);
    value7 = udiv((value7 * value9), 255u);
    value2 = udiv((value2 * value6), 255u);
    goto done8;
done9:;
    value12 = 255u - value5;
    value1 = udiv(((value8 + value12) * value1), 255u);
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value3 = udiv(((value9 + value12) * value7), 255u);
    value7 = U32(U32(value3 < 255u) ? value3 : 255u);
    value3 = udiv(((value6 + value12) * value2), 255u);
    value2 = U32(U32(value3 < 255u) ? value3 : 255u);
done8:;
    store<U32>(value11, 0, ((((value7 << 8) | (value2 << 16)) | value1) | (value15 << 24)));
    value11 = value11 + 4u;
    value4 = value4 + value16;
    if (value14) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value4 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value13 = value13 + value17;
    value10 = value10 + load<U32>(input, 32);
    if (value4) goto repeat3;
    store<U32>(input, 20, value10);
branch2:;
}

// 原函式 3131
void recordwriters3131(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, word0;
    U32 word1;
    value4 = load<U32>(input, 28);
    value1 = value4 - 1u;
    store<U32>(input, 28, value1);
    if (!value4) goto branch2;
    value16 = U32(load<U8>(input, 63));
    value17 = U32(load<U8>(input, 62));
    value18 = U32(load<U8>(input, 61));
    value19 = U32(load<U8>(input, 60));
    value4 = load<U32>(input, 52);
    value20 = value4 & 48u;
    value21 = value4 & 2u;
    value22 = value4 & 1u;
    value23 = ((value4 & 240u) - 16u) >> 4;
    value10 = load<U32>(input, 20);
    value11 = load<U32>(input, 0);
repeat3:;
    value12 = value10;
    value4 = value11;
    word0 = input;
    value14 = load<U32>(input, 24);
    if (!value14) goto branch4;
repeat5:;
    value2 = load<U32>(value12, 0);
    value1 = load<U32>(value4, 0);
    value8 = value1 & 255u;
    value9 = (value1 >> 8) & 255u;
    value6 = (value1 >> 16) & 255u;
    if (value22) {
        value8 = udiv((value8 * value17), 255u);
        value9 = udiv((value9 * value18), 255u);
        value6 = udiv((value6 * value19), 255u);
    }
    value5 = value1 >> 24;
    word1 = udiv((value5 * value16), 255u);
    value5 = value21 ? word1 : value5;
    value13 = value2 >> 8;
    value3 = value2 >> 16;
    if (!value20) goto done7;
    if (value5 > 254u) goto done7;
    value8 = udiv((value5 * value8), 255u);
    value9 = udiv((value5 * value9), 255u);
    value6 = udiv((value5 * value6), 255u);
done7:;
    --value14;
    value15 = value2 >> 24;
    value1 = value2 & 255u;
    value7 = value13 & 255u;
    value2 = value3 & 255u;
    switch (value23) {
        case 0: goto done12;
        case 1: goto done11;
        case 2: goto done8;
        case 3: goto done10;
        case 4: goto done8;
        case 5: goto done8;
        case 6: goto done8;
        case 7: goto done9;
        default: goto done8;
    }
done12:;
    value3 = 255u - value5;
    value15 = (udiv((value3 * value15), 255u)) + value5;
    value1 = value8 + (udiv((value1 * value3), 255u));
    value7 = value9 + (udiv((value3 * value7), 255u));
    value2 = value6 + (udiv((value2 * value3), 255u));
    goto done8;
done11:;
    value1 = value1 + value8;
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value3 = value7 + value9;
    value7 = U32(U32(value3 < 255u) ? value3 : 255u);
    value3 = value2 + value6;
    value2 = U32(U32(value3 < 255u) ? value3 : 255u);
    goto done8;
done10:;
    value1 = udiv((value1 * value8), 255u);
    value7 = udiv((value7 * value9), 255u);
    value2 = udiv((value2 * value6), 255u);
    goto done8;
done9:;
    value13 = 255u - value5;
    value1 = udiv(((value8 + value13) * value1), 255u);
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value3 = udiv(((value9 + value13) * value7), 255u);
    value7 = U32(U32(value3 < 255u) ? value3 : 255u);
    value3 = udiv(((value6 + value13) * value2), 255u);
    value2 = U32(U32(value3 < 255u) ? value3 : 255u);
done8:;
    store<U32>(value12, 0, ((((value7 << 8) | (value2 << 16)) | value1) | (value15 << 24)));
    value12 = value12 + 4u;
    value4 = value4 + 4u;
    if (value14) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value4 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value10 = value10 + load<U32>(input, 32);
    value11 = value11 + load<U32>(input, 12);
    if (value4) goto repeat3;
    store<U32>(input, 20, value10);
    store<U32>(input, 0, value11);
branch2:;
}

// 原函式 3132
void recordwriters3132(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, word0, word1, word3;
    value1 = load<U32>(input, 28);
    value2 = value1 - 1u;
    store<U32>(input, 28, value2);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value10 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value11 = sdiv<S32>(word0, value1);
    if (value1) {
        value12 = U32(load<U8>(input, 63));
        value13 = U32(load<U8>(input, 62));
        value14 = U32(load<U8>(input, 61));
        value15 = U32(load<U8>(input, 60));
        value1 = load<U32>(input, 52);
        value16 = value1 & 2u;
        value17 = value1 & 1u;
        value18 = sdiv<S32>(value10, 2u);
        value5 = sdiv<S32>(value11, 2u);
        value3 = load<U32>(input, 20);
        do {
            word0 = input;
            value6 = load<U32>(input, 24);
            if (value6) {
                value19 = value5 >> 16;
                value20 = load<U32>(input, 0);
                value7 = value3;
                value1 = value18;
                do {
                    word1 = (value20 + (load<U32>(input, 12) * value19)) + ((value1 >> 14) & 262140u);
                    value2 = load<U32>(word1, 0);
                    value8 = value2 & 255u;
                    value9 = (value2 >> 8) & 255u;
                    value4 = (value2 >> 16) & 255u;
                    if (value17) {
                        value8 = udiv((value8 * value13), 255u);
                        value9 = udiv((value9 * value14), 255u);
                        value4 = udiv((value4 * value15), 255u);
                    }
                    value2 = value2 >> 24;
                    --value6;
                    word3 = udiv((value2 * value12), 255u);
                    store<U32>(value7, 0, ((((value9 << 8) | value8) | (value4 << 16)) | ((value16 ? word3 : value2) << 24)));
                    value7 = value7 + 4u;
                    value1 = value1 + value10;
                } while (value6);
                word1 = load<U32>(input, 28);
                goto done4;
            }
            word1 = value2;
        done4:;
            value1 = word1;
            value2 = word1 - 1u;
            store<U32>(word0, 28, value2);
            value5 = value5 + value11;
            value3 = value3 + load<U32>(input, 32);
        } while (value1);
        store<U32>(input, 20, value3);
    }
}

// 原函式 3133
void recordwriters3133(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, word0, word1, word3;
    value1 = load<U32>(input, 28);
    value2 = value1 - 1u;
    store<U32>(input, 28, value2);
    if (value1) {
        value10 = U32(load<U8>(input, 63));
        value11 = U32(load<U8>(input, 62));
        value12 = U32(load<U8>(input, 61));
        value13 = U32(load<U8>(input, 60));
        value1 = load<U32>(input, 52);
        value14 = value1 & 2u;
        value15 = value1 & 1u;
        value3 = load<U32>(input, 20);
        value4 = load<U32>(input, 0);
        do {
            value6 = value3;
            value1 = value4;
            word0 = input;
            value7 = load<U32>(input, 24);
            if (value7) {
                do {
                    value2 = load<U32>(value1, 0);
                    value8 = value2 & 255u;
                    value9 = (value2 >> 8) & 255u;
                    value5 = (value2 >> 16) & 255u;
                    if (value15) {
                        value8 = udiv((value8 * value11), 255u);
                        value9 = udiv((value9 * value12), 255u);
                        value5 = udiv((value5 * value13), 255u);
                    }
                    --value7;
                    value2 = value2 >> 24;
                    word3 = udiv((value2 * value10), 255u);
                    store<U32>(value6, 0, ((((value9 << 8) | (value5 << 16)) | value8) | ((value14 ? word3 : value2) << 24)));
                    value6 = value6 + 4u;
                    value1 = value1 + 4u;
                } while (value7);
                word1 = load<U32>(input, 28);
                goto done4;
            }
            word1 = value2;
        done4:;
            value1 = word1;
            value2 = word1 - 1u;
            store<U32>(word0, 28, value2);
            value3 = value3 + load<U32>(input, 32);
            value4 = value4 + load<U32>(input, 12);
        } while (value1);
        store<U32>(input, 20, value3);
        store<U32>(input, 0, value4);
    }
}

// 原函式 3134
void recordwriters3134(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, word0, word1;
    value5 = load<U32>(input, 28);
    value6 = value5 - 1u;
    store<U32>(input, 28, value6);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value15 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value16 = sdiv<S32>(word0, value5);
    if (!value5) goto branch2;
    value5 = load<U32>(input, 52);
    value17 = value5 & 48u;
    value18 = sdiv<S32>(value15, 2u);
    value12 = sdiv<S32>(value16, 2u);
    value19 = ((value5 & 240u) - 16u) >> 4;
    value5 = load<U32>(input, 20);
repeat3:;
    word0 = input;
    value13 = load<U32>(input, 24);
    if (!value13) goto branch4;
    value20 = value12 >> 16;
    value21 = load<U32>(input, 0);
    value6 = value5;
    value11 = value18;
repeat5:;
    word1 = (value21 + (load<U32>(input, 12) * value20)) + ((value11 >> 14) & 262140u);
    value1 = load<U32>(word1, 0);
    value4 = value1 >> 24;
    value8 = value1 & 255u;
    value9 = (value1 >> 8) & 255u;
    value10 = (value1 >> 16) & 255u;
    value1 = load<U32>(value6, 0);
    value2 = value1 >> 8;
    value3 = value1 >> 16;
    if (!value17) goto done6;
    if (value4 == 255u) goto done6;
    value8 = udiv((value4 * value8), 255u);
    value9 = udiv((value4 * value9), 255u);
    value10 = udiv((value4 * value10), 255u);
done6:;
    --value13;
    value7 = value1 >> 24;
    value1 = value1 & 255u;
    value2 = value2 & 255u;
    value3 = value3 & 255u;
    switch (value19) {
        case 0: goto done11;
        case 1: goto done10;
        case 2: goto done7;
        case 3: goto done9;
        case 4: goto done7;
        case 5: goto done7;
        case 6: goto done7;
        case 7: goto done8;
        default: goto done7;
    }
done11:;
    value14 = value4 ^ 255u;
    value7 = value4 + (udiv((value14 * value7), 255u));
    value1 = value8 + (udiv((value1 * value14), 255u));
    value2 = value9 + (udiv((value2 * value14), 255u));
    value3 = value10 + (udiv((value3 * value14), 255u));
    goto done7;
done10:;
    value1 = value1 + value8;
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value2 = value2 + value9;
    value2 = U32(U32(value2 < 255u) ? value2 : 255u);
    value3 = value3 + value10;
    value3 = U32(U32(value3 < 255u) ? value3 : 255u);
    goto done7;
done9:;
    value1 = udiv(((value1 * value8) & 65535u), 255u);
    value2 = udiv(((value2 * value9) & 65535u), 255u);
    value3 = udiv(((value3 * value10) & 65535u), 255u);
    goto done7;
done8:;
    word1 = value4;
    value4 = value4 ^ 255u;
    value7 = udiv(((word1 + value4) * value7), 255u);
    value7 = U32(U32(value7 < 255u) ? value7 : 255u);
    value1 = udiv(((value4 + value8) * value1), 255u);
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value2 = udiv(((value4 + value9) * value2), 255u);
    value2 = U32(U32(value2 < 255u) ? value2 : 255u);
    value3 = udiv(((value4 + value10) * value3), 255u);
    value3 = U32(U32(value3 < 255u) ? value3 : 255u);
done7:;
    store<U32>(value6, 0, ((((value2 << 8) | (value3 << 16)) | value1) | (value7 << 24)));
    value6 = value6 + 4u;
    value11 = value11 + value15;
    if (value13) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value6;
done4:;
    value11 = word1;
    value6 = word1 - 1u;
    store<U32>(word0, 28, value6);
    value12 = value12 + value16;
    value5 = value5 + load<U32>(input, 32);
    if (value11) goto repeat3;
    store<U32>(input, 20, value5);
branch2:;
}

// 原函式 3135
void recordwriters3135(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, word0, word1;
    value5 = load<U32>(input, 28);
    value1 = value5 - 1u;
    store<U32>(input, 28, value1);
    if (!value5) goto branch2;
    value5 = load<U32>(input, 52);
    value15 = value5 & 48u;
    value16 = ((value5 & 240u) - 16u) >> 4;
    value5 = load<U32>(input, 20);
    value12 = load<U32>(input, 0);
repeat3:;
    value7 = value5;
    value13 = value12;
    word0 = input;
    value14 = load<U32>(input, 24);
    if (!value14) goto branch4;
repeat5:;
    value1 = load<U32>(value13, 0);
    value4 = value1 >> 24;
    value8 = value1 & 255u;
    value2 = load<U32>(value7, 0);
    value3 = value2 >> 8;
    value11 = value2 >> 16;
    value9 = (value1 >> 8) & 255u;
    value10 = (value1 >> 16) & 255u;
    if (!value15) goto done6;
    if (value4 == 255u) goto done6;
    value8 = udiv((value4 * value8), 255u);
    value9 = udiv((value4 * value9), 255u);
    value10 = udiv((value4 * value10), 255u);
done6:;
    --value14;
    value6 = value2 >> 24;
    value1 = value2 & 255u;
    value2 = value3 & 255u;
    value3 = value11 & 255u;
    switch (value16) {
        case 0: goto done11;
        case 1: goto done10;
        case 2: goto done7;
        case 3: goto done9;
        case 4: goto done7;
        case 5: goto done7;
        case 6: goto done7;
        case 7: goto done8;
        default: goto done7;
    }
done11:;
    value11 = value4 ^ 255u;
    value6 = value4 + (udiv((value11 * value6), 255u));
    value1 = value8 + (udiv((value1 * value11), 255u));
    value2 = value9 + (udiv((value2 * value11), 255u));
    value3 = value10 + (udiv((value3 * value11), 255u));
    goto done7;
done10:;
    value1 = value1 + value8;
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value2 = value2 + value9;
    value2 = U32(U32(value2 < 255u) ? value2 : 255u);
    value3 = value3 + value10;
    value3 = U32(U32(value3 < 255u) ? value3 : 255u);
    goto done7;
done9:;
    value1 = udiv(((value1 * value8) & 65535u), 255u);
    value2 = udiv(((value2 * value9) & 65535u), 255u);
    value3 = udiv(((value3 * value10) & 65535u), 255u);
    goto done7;
done8:;
    word1 = value4;
    value4 = value4 ^ 255u;
    value6 = udiv(((word1 + value4) * value6), 255u);
    value6 = U32(U32(value6 < 255u) ? value6 : 255u);
    value1 = udiv(((value4 + value8) * value1), 255u);
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value2 = udiv(((value4 + value9) * value2), 255u);
    value2 = U32(U32(value2 < 255u) ? value2 : 255u);
    value3 = udiv(((value4 + value10) * value3), 255u);
    value3 = U32(U32(value3 < 255u) ? value3 : 255u);
done7:;
    store<U32>(value7, 0, ((((value2 << 8) | (value3 << 16)) | value1) | (value6 << 24)));
    value7 = value7 + 4u;
    value13 = value13 + 4u;
    if (value14) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value7 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value5 = value5 + load<U32>(input, 32);
    value12 = value12 + load<U32>(input, 12);
    if (value7) goto repeat3;
    store<U32>(input, 20, value5);
    store<U32>(input, 0, value12);
branch2:;
}

// 原函式 3136
void recordwriters3136(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    U32 value25 = 0, value26 = 0, word0, word1;
    value3 = load<U32>(input, 28);
    value1 = value3 - 1u;
    store<U32>(input, 28, value1);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value14 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value15 = sdiv<S32>(word0, value3);
    if (!value3) goto branch2;
    value16 = U32(load<U8>(input, 63));
    value17 = U32(load<U8>(input, 62));
    value18 = U32(load<U8>(input, 61));
    value19 = U32(load<U8>(input, 60));
    value3 = load<U32>(input, 52);
    value20 = value3 & 48u;
    value21 = value3 & 2u;
    value22 = value3 & 1u;
    value23 = sdiv<S32>(value14, 2u);
    value12 = sdiv<S32>(value15, 2u);
    value24 = ((value3 & 240u) - 16u) >> 4;
    value9 = load<U32>(input, 20);
repeat3:;
    word0 = input;
    value13 = load<U32>(input, 24);
    if (!value13) goto branch4;
    value25 = value12 >> 16;
    value26 = load<U32>(input, 0);
    value10 = value9;
    value3 = value23;
repeat5:;
    word1 = (value26 + (load<U32>(input, 12) * value25)) + ((value3 >> 14) & 262140u);
    value1 = load<U32>(word1, 0);
    value7 = value1 & 255u;
    value8 = (value1 >> 8) & 255u;
    value5 = (value1 >> 16) & 255u;
    value2 = load<U32>(value10, 0);
    if (value22) {
        value7 = udiv((value7 * value17), 255u);
        value8 = udiv((value8 * value18), 255u);
        value5 = udiv((value5 * value19), 255u);
    }
    value1 = value1 >> 24;
    word1 = udiv((value1 * value16), 255u);
    value1 = value21 ? word1 : value1;
    value4 = value2 >> 8;
    value11 = value2 >> 16;
    if (!value20) goto done7;
    if (value1 > 254u) goto done7;
    value7 = udiv((value1 * value7), 255u);
    value8 = udiv((value1 * value8), 255u);
    value5 = udiv((value1 * value5), 255u);
done7:;
    --value13;
    value6 = value2 & 255u;
    value2 = value4 & 255u;
    value4 = value11 & 255u;
    switch (value24) {
        case 0: goto done12;
        case 1: goto done11;
        case 2: goto done8;
        case 3: goto done10;
        case 4: goto done8;
        case 5: goto done8;
        case 6: goto done8;
        case 7: goto done9;
        default: goto done8;
    }
done12:;
    value1 = 255u - value1;
    value4 = value7 + (udiv((value1 * value4), 255u));
    value2 = value8 + (udiv((value1 * value2), 255u));
    value6 = value5 + (udiv((value1 * value6), 255u));
    goto done8;
done11:;
    value1 = value4 + value7;
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value2 + value8;
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value5 + value6;
    value6 = U32(U32(value1 < 255u) ? value1 : 255u);
    goto done8;
done10:;
    value4 = udiv((value4 * value7), 255u);
    value2 = udiv((value2 * value8), 255u);
    value6 = udiv((value5 * value6), 255u);
    goto done8;
done9:;
    value11 = 255u - value1;
    value1 = udiv(((value7 + value11) * value4), 255u);
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value8 + value11) * value2), 255u);
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value5 + value11) * value6), 255u);
    value6 = U32(U32(value1 < 255u) ? value1 : 255u);
done8:;
    store<U32>(value10, 0, (((value2 << 8) | value6) | (value4 << 16)));
    value10 = value10 + 4u;
    value3 = value3 + value14;
    if (value13) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value3 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value12 = value12 + value15;
    value9 = value9 + load<U32>(input, 32);
    if (value3) goto repeat3;
    store<U32>(input, 20, value9);
branch2:;
}

// 原函式 3137
void recordwriters3137(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, word0, word1;
    value3 = load<U32>(input, 28);
    value1 = value3 - 1u;
    store<U32>(input, 28, value1);
    if (!value3) goto branch2;
    value14 = U32(load<U8>(input, 63));
    value15 = U32(load<U8>(input, 62));
    value16 = U32(load<U8>(input, 61));
    value17 = U32(load<U8>(input, 60));
    value3 = load<U32>(input, 52);
    value18 = value3 & 48u;
    value19 = value3 & 2u;
    value20 = value3 & 1u;
    value21 = ((value3 & 240u) - 16u) >> 4;
    value9 = load<U32>(input, 20);
    value10 = load<U32>(input, 0);
repeat3:;
    value11 = value9;
    value3 = value10;
    word0 = input;
    value13 = load<U32>(input, 24);
    if (!value13) goto branch4;
repeat5:;
    value2 = load<U32>(value11, 0);
    value1 = load<U32>(value3, 0);
    value7 = value1 & 255u;
    value8 = (value1 >> 8) & 255u;
    value5 = (value1 >> 16) & 255u;
    if (value20) {
        value7 = udiv((value7 * value15), 255u);
        value8 = udiv((value8 * value16), 255u);
        value5 = udiv((value5 * value17), 255u);
    }
    value1 = value1 >> 24;
    word1 = udiv((value1 * value14), 255u);
    value1 = value19 ? word1 : value1;
    value4 = value2 >> 8;
    value12 = value2 >> 16;
    if (!value18) goto done7;
    if (value1 > 254u) goto done7;
    value7 = udiv((value1 * value7), 255u);
    value8 = udiv((value1 * value8), 255u);
    value5 = udiv((value1 * value5), 255u);
done7:;
    --value13;
    value6 = value2 & 255u;
    value2 = value4 & 255u;
    value4 = value12 & 255u;
    switch (value21) {
        case 0: goto done12;
        case 1: goto done11;
        case 2: goto done8;
        case 3: goto done10;
        case 4: goto done8;
        case 5: goto done8;
        case 6: goto done8;
        case 7: goto done9;
        default: goto done8;
    }
done12:;
    value1 = 255u - value1;
    value4 = value7 + (udiv((value1 * value4), 255u));
    value2 = value8 + (udiv((value1 * value2), 255u));
    value6 = value5 + (udiv((value1 * value6), 255u));
    goto done8;
done11:;
    value1 = value4 + value7;
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value2 + value8;
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value5 + value6;
    value6 = U32(U32(value1 < 255u) ? value1 : 255u);
    goto done8;
done10:;
    value4 = udiv((value4 * value7), 255u);
    value2 = udiv((value2 * value8), 255u);
    value6 = udiv((value5 * value6), 255u);
    goto done8;
done9:;
    value12 = 255u - value1;
    value1 = udiv(((value7 + value12) * value4), 255u);
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value8 + value12) * value2), 255u);
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value5 + value12) * value6), 255u);
    value6 = U32(U32(value1 < 255u) ? value1 : 255u);
done8:;
    store<U32>(value11, 0, (((value2 << 8) | value6) | (value4 << 16)));
    value11 = value11 + 4u;
    value3 = value3 + 4u;
    if (value13) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value3 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value9 = value9 + load<U32>(input, 32);
    value10 = value10 + load<U32>(input, 12);
    if (value3) goto repeat3;
    store<U32>(input, 20, value9);
    store<U32>(input, 0, value10);
branch2:;
}

// 原函式 3138
void recordwriters3138(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, word0, word1;
    value3 = load<U32>(input, 28);
    value6 = value3 - 1u;
    store<U32>(input, 28, value6);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value15 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value16 = sdiv<S32>(word0, value3);
    if (!value3) goto branch2;
    value3 = load<U32>(input, 52);
    value17 = value3 & 48u;
    value18 = sdiv<S32>(value15, 2u);
    value13 = sdiv<S32>(value16, 2u);
    value19 = ((value3 & 240u) - 16u) >> 4;
    value11 = load<U32>(input, 20);
repeat3:;
    word0 = input;
    value14 = load<U32>(input, 24);
    if (!value14) goto branch4;
    value20 = value13 >> 16;
    value21 = load<U32>(input, 0);
    value6 = value11;
    value3 = value18;
repeat5:;
    word1 = (value21 + (load<U32>(input, 12) * value20)) + ((value3 >> 14) & 262140u);
    value1 = load<U32>(word1, 0);
    value7 = value1 >> 24;
    value8 = value1 & 255u;
    value9 = (value1 >> 8) & 255u;
    value10 = (value1 >> 16) & 255u;
    value2 = load<U32>(value6, 0);
    value12 = value2 >> 8;
    value1 = value2 >> 16;
    if (!value17) goto done6;
    if (value7 == 255u) goto done6;
    value8 = udiv((value7 * value8), 255u);
    value9 = udiv((value7 * value9), 255u);
    value10 = udiv((value7 * value10), 255u);
done6:;
    --value14;
    value4 = value2 & 255u;
    value5 = value12 & 255u;
    value2 = value1 & 255u;
    switch (value19) {
        case 0: goto done11;
        case 1: goto done10;
        case 2: goto done7;
        case 3: goto done9;
        case 4: goto done7;
        case 5: goto done7;
        case 6: goto done7;
        case 7: goto done8;
        default: goto done7;
    }
done11:;
    value1 = value7 ^ 255u;
    value2 = value8 + (udiv((value2 * value1), 255u));
    value5 = value9 + (udiv((value1 * value5), 255u));
    value4 = value10 + (udiv((value1 * value4), 255u));
    goto done7;
done10:;
    value1 = value2 + value8;
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value5 + value9;
    value5 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value4 + value10;
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    goto done7;
done9:;
    value2 = udiv(((value2 * value8) & 65535u), 255u);
    value5 = udiv(((value5 * value9) & 65535u), 255u);
    value4 = udiv(((value4 * value10) & 65535u), 255u);
    goto done7;
done8:;
    value12 = value7 ^ 255u;
    value1 = udiv(((value8 + value12) * value2), 255u);
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value9 + value12) * value5), 255u);
    value5 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value10 + value12) * value4), 255u);
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
done7:;
    store<U32>(value6, 0, (((value5 << 8) | value4) | (value2 << 16)));
    value6 = value6 + 4u;
    value3 = value3 + value15;
    if (value14) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value6;
done4:;
    value3 = word1;
    value6 = word1 - 1u;
    store<U32>(word0, 28, value6);
    value13 = value13 + value16;
    value11 = value11 + load<U32>(input, 32);
    if (value3) goto repeat3;
    store<U32>(input, 20, value11);
branch2:;
}

// 原函式 3139
void recordwriters3139(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, word0, word1;
    value4 = load<U32>(input, 28);
    value1 = value4 - 1u;
    store<U32>(input, 28, value1);
    if (!value4) goto branch2;
    value4 = load<U32>(input, 52);
    value15 = value4 & 48u;
    value16 = ((value4 & 240u) - 16u) >> 4;
    value10 = load<U32>(input, 20);
    value11 = load<U32>(input, 0);
repeat3:;
    value12 = value10;
    value4 = value11;
    word0 = input;
    value14 = load<U32>(input, 24);
    if (!value14) goto branch4;
repeat5:;
    value3 = load<U32>(value4, 0);
    value7 = value3 >> 24;
    value8 = value3 & 255u;
    value1 = load<U32>(value12, 0);
    value13 = value1 >> 8;
    value2 = value1 >> 16;
    value9 = (value3 >> 8) & 255u;
    value3 = (value3 >> 16) & 255u;
    if (!value15) goto done6;
    if (value7 == 255u) goto done6;
    value8 = udiv((value7 * value8), 255u);
    value9 = udiv((value7 * value9), 255u);
    value3 = udiv((value3 * value7), 255u);
done6:;
    --value14;
    value1 = value1 & 255u;
    value5 = value13 & 255u;
    value6 = value2 & 255u;
    switch (value16) {
        case 0: goto done11;
        case 1: goto done10;
        case 2: goto done7;
        case 3: goto done9;
        case 4: goto done7;
        case 5: goto done7;
        case 6: goto done7;
        case 7: goto done8;
        default: goto done7;
    }
done11:;
    value2 = value7 ^ 255u;
    value6 = value8 + (udiv((value6 * value2), 255u));
    value5 = value9 + (udiv((value2 * value5), 255u));
    value1 = value3 + (udiv((value1 * value2), 255u));
    goto done7;
done10:;
    value2 = value6 + value8;
    value6 = U32(U32(value2 < 255u) ? value2 : 255u);
    value2 = value5 + value9;
    value5 = U32(U32(value2 < 255u) ? value2 : 255u);
    value1 = value1 + value3;
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    goto done7;
done9:;
    value6 = udiv(((value6 * value8) & 65535u), 255u);
    value5 = udiv(((value5 * value9) & 65535u), 255u);
    value1 = udiv(((value1 * value3) & 65535u), 255u);
    goto done7;
done8:;
    value13 = value7 ^ 255u;
    value2 = udiv(((value8 + value13) * value6), 255u);
    value6 = U32(U32(value2 < 255u) ? value2 : 255u);
    value2 = udiv(((value9 + value13) * value5), 255u);
    value5 = U32(U32(value2 < 255u) ? value2 : 255u);
    value1 = udiv(((value3 + value13) * value1), 255u);
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
done7:;
    store<U32>(value12, 0, (((value5 << 8) | value1) | (value6 << 16)));
    value12 = value12 + 4u;
    value4 = value4 + 4u;
    if (value14) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value4 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value10 = value10 + load<U32>(input, 32);
    value11 = value11 + load<U32>(input, 12);
    if (value4) goto repeat3;
    store<U32>(input, 20, value10);
    store<U32>(input, 0, value11);
branch2:;
}

// 原函式 3141
void recordwriters3141(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    U32 value25 = 0, value26 = 0, word0, word1;
    value3 = load<U32>(input, 28);
    value1 = value3 - 1u;
    store<U32>(input, 28, value1);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value14 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value15 = sdiv<S32>(word0, value3);
    if (!value3) goto branch2;
    value16 = U32(load<U8>(input, 63));
    value17 = U32(load<U8>(input, 62));
    value18 = U32(load<U8>(input, 61));
    value19 = U32(load<U8>(input, 60));
    value3 = load<U32>(input, 52);
    value20 = value3 & 48u;
    value21 = value3 & 2u;
    value22 = value3 & 1u;
    value23 = sdiv<S32>(value14, 2u);
    value12 = sdiv<S32>(value15, 2u);
    value24 = ((value3 & 240u) - 16u) >> 4;
    value9 = load<U32>(input, 20);
repeat3:;
    word0 = input;
    value13 = load<U32>(input, 24);
    if (!value13) goto branch4;
    value25 = value12 >> 16;
    value26 = load<U32>(input, 0);
    value10 = value9;
    value3 = value23;
repeat5:;
    word1 = (value26 + (load<U32>(input, 12) * value25)) + ((value3 >> 14) & 262140u);
    value1 = load<U32>(word1, 0);
    value7 = value1 & 255u;
    value8 = (value1 >> 8) & 255u;
    value5 = (value1 >> 16) & 255u;
    value2 = load<U32>(value10, 0);
    if (value22) {
        value7 = udiv((value7 * value17), 255u);
        value8 = udiv((value8 * value18), 255u);
        value5 = udiv((value5 * value19), 255u);
    }
    value1 = value1 >> 24;
    word1 = udiv((value1 * value16), 255u);
    value1 = value21 ? word1 : value1;
    value4 = value2 >> 8;
    value11 = value2 >> 16;
    if (!value20) goto done7;
    if (value1 > 254u) goto done7;
    value7 = udiv((value1 * value7), 255u);
    value8 = udiv((value1 * value8), 255u);
    value5 = udiv((value1 * value5), 255u);
done7:;
    --value13;
    value6 = value2 & 255u;
    value2 = value4 & 255u;
    value4 = value11 & 255u;
    switch (value24) {
        case 0: goto done12;
        case 1: goto done11;
        case 2: goto done8;
        case 3: goto done10;
        case 4: goto done8;
        case 5: goto done8;
        case 6: goto done8;
        case 7: goto done9;
        default: goto done8;
    }
done12:;
    value1 = 255u - value1;
    value6 = value7 + (udiv((value1 * value6), 255u));
    value2 = value8 + (udiv((value1 * value2), 255u));
    value4 = value5 + (udiv((value1 * value4), 255u));
    goto done8;
done11:;
    value1 = value6 + value7;
    value6 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value2 + value8;
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value4 + value5;
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    goto done8;
done10:;
    value6 = udiv((value6 * value7), 255u);
    value2 = udiv((value2 * value8), 255u);
    value4 = udiv((value4 * value5), 255u);
    goto done8;
done9:;
    value11 = 255u - value1;
    value1 = udiv(((value7 + value11) * value6), 255u);
    value6 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value8 + value11) * value2), 255u);
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value5 + value11) * value4), 255u);
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
done8:;
    store<U32>(value10, 0, (((value2 << 8) | (value4 << 16)) | value6));
    value10 = value10 + 4u;
    value3 = value3 + value14;
    if (value13) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value3 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value12 = value12 + value15;
    value9 = value9 + load<U32>(input, 32);
    if (value3) goto repeat3;
    store<U32>(input, 20, value9);
branch2:;
}

// 原函式 3142
void recordwriters3142(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, word0, word1;
    value3 = load<U32>(input, 28);
    value1 = value3 - 1u;
    store<U32>(input, 28, value1);
    if (!value3) goto branch2;
    value14 = U32(load<U8>(input, 63));
    value15 = U32(load<U8>(input, 62));
    value16 = U32(load<U8>(input, 61));
    value17 = U32(load<U8>(input, 60));
    value3 = load<U32>(input, 52);
    value18 = value3 & 48u;
    value19 = value3 & 2u;
    value20 = value3 & 1u;
    value21 = ((value3 & 240u) - 16u) >> 4;
    value9 = load<U32>(input, 20);
    value10 = load<U32>(input, 0);
repeat3:;
    value11 = value9;
    value3 = value10;
    word0 = input;
    value13 = load<U32>(input, 24);
    if (!value13) goto branch4;
repeat5:;
    value2 = load<U32>(value11, 0);
    value1 = load<U32>(value3, 0);
    value7 = value1 & 255u;
    value8 = (value1 >> 8) & 255u;
    value5 = (value1 >> 16) & 255u;
    if (value20) {
        value7 = udiv((value7 * value15), 255u);
        value8 = udiv((value8 * value16), 255u);
        value5 = udiv((value5 * value17), 255u);
    }
    value1 = value1 >> 24;
    word1 = udiv((value1 * value14), 255u);
    value1 = value19 ? word1 : value1;
    value4 = value2 >> 8;
    value12 = value2 >> 16;
    if (!value18) goto done7;
    if (value1 > 254u) goto done7;
    value7 = udiv((value1 * value7), 255u);
    value8 = udiv((value1 * value8), 255u);
    value5 = udiv((value1 * value5), 255u);
done7:;
    --value13;
    value6 = value2 & 255u;
    value2 = value4 & 255u;
    value4 = value12 & 255u;
    switch (value21) {
        case 0: goto done12;
        case 1: goto done11;
        case 2: goto done8;
        case 3: goto done10;
        case 4: goto done8;
        case 5: goto done8;
        case 6: goto done8;
        case 7: goto done9;
        default: goto done8;
    }
done12:;
    value1 = 255u - value1;
    value6 = value7 + (udiv((value1 * value6), 255u));
    value2 = value8 + (udiv((value1 * value2), 255u));
    value4 = value5 + (udiv((value1 * value4), 255u));
    goto done8;
done11:;
    value1 = value6 + value7;
    value6 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value2 + value8;
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value4 + value5;
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    goto done8;
done10:;
    value6 = udiv((value6 * value7), 255u);
    value2 = udiv((value2 * value8), 255u);
    value4 = udiv((value4 * value5), 255u);
    goto done8;
done9:;
    value12 = 255u - value1;
    value1 = udiv(((value7 + value12) * value6), 255u);
    value6 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value8 + value12) * value2), 255u);
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value5 + value12) * value4), 255u);
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
done8:;
    store<U32>(value11, 0, (((value2 << 8) | (value4 << 16)) | value6));
    value11 = value11 + 4u;
    value3 = value3 + 4u;
    if (value13) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value3 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value9 = value9 + load<U32>(input, 32);
    value10 = value10 + load<U32>(input, 12);
    if (value3) goto repeat3;
    store<U32>(input, 20, value9);
    store<U32>(input, 0, value10);
branch2:;
}

// 原函式 3143
void recordwriters3143(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, word0, word1;
    value3 = load<U32>(input, 28);
    value6 = value3 - 1u;
    store<U32>(input, 28, value6);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value15 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value16 = sdiv<S32>(word0, value3);
    if (!value3) goto branch2;
    value3 = load<U32>(input, 52);
    value17 = value3 & 48u;
    value18 = sdiv<S32>(value15, 2u);
    value13 = sdiv<S32>(value16, 2u);
    value19 = ((value3 & 240u) - 16u) >> 4;
    value11 = load<U32>(input, 20);
repeat3:;
    word0 = input;
    value14 = load<U32>(input, 24);
    if (!value14) goto branch4;
    value20 = value13 >> 16;
    value21 = load<U32>(input, 0);
    value6 = value11;
    value3 = value18;
repeat5:;
    word1 = (value21 + (load<U32>(input, 12) * value20)) + ((value3 >> 14) & 262140u);
    value1 = load<U32>(word1, 0);
    value7 = value1 >> 24;
    value8 = value1 & 255u;
    value9 = (value1 >> 8) & 255u;
    value10 = (value1 >> 16) & 255u;
    value2 = load<U32>(value6, 0);
    value12 = value2 >> 8;
    value1 = value2 >> 16;
    if (!value17) goto done6;
    if (value7 == 255u) goto done6;
    value8 = udiv((value7 * value8), 255u);
    value9 = udiv((value7 * value9), 255u);
    value10 = udiv((value7 * value10), 255u);
done6:;
    --value14;
    value4 = value2 & 255u;
    value5 = value12 & 255u;
    value2 = value1 & 255u;
    switch (value19) {
        case 0: goto done11;
        case 1: goto done10;
        case 2: goto done7;
        case 3: goto done9;
        case 4: goto done7;
        case 5: goto done7;
        case 6: goto done7;
        case 7: goto done8;
        default: goto done7;
    }
done11:;
    value1 = value7 ^ 255u;
    value4 = value8 + (udiv((value1 * value4), 255u));
    value5 = value9 + (udiv((value1 * value5), 255u));
    value2 = value10 + (udiv((value1 * value2), 255u));
    goto done7;
done10:;
    value1 = value4 + value8;
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value5 + value9;
    value5 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = value2 + value10;
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
    goto done7;
done9:;
    value4 = udiv(((value4 * value8) & 65535u), 255u);
    value5 = udiv(((value5 * value9) & 65535u), 255u);
    value2 = udiv(((value2 * value10) & 65535u), 255u);
    goto done7;
done8:;
    value12 = value7 ^ 255u;
    value1 = udiv(((value8 + value12) * value4), 255u);
    value4 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value9 + value12) * value5), 255u);
    value5 = U32(U32(value1 < 255u) ? value1 : 255u);
    value1 = udiv(((value10 + value12) * value2), 255u);
    value2 = U32(U32(value1 < 255u) ? value1 : 255u);
done7:;
    store<U32>(value6, 0, (((value5 << 8) | (value2 << 16)) | value4));
    value6 = value6 + 4u;
    value3 = value3 + value15;
    if (value14) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value6;
done4:;
    value3 = word1;
    value6 = word1 - 1u;
    store<U32>(word0, 28, value6);
    value13 = value13 + value16;
    value11 = value11 + load<U32>(input, 32);
    if (value3) goto repeat3;
    store<U32>(input, 20, value11);
branch2:;
}

// 原函式 3144
void recordwriters3144(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, word0, word1;
    value4 = load<U32>(input, 28);
    value1 = value4 - 1u;
    store<U32>(input, 28, value1);
    if (!value4) goto branch2;
    value4 = load<U32>(input, 52);
    value15 = value4 & 48u;
    value16 = ((value4 & 240u) - 16u) >> 4;
    value10 = load<U32>(input, 20);
    value11 = load<U32>(input, 0);
repeat3:;
    value12 = value10;
    value4 = value11;
    word0 = input;
    value14 = load<U32>(input, 24);
    if (!value14) goto branch4;
repeat5:;
    value3 = load<U32>(value4, 0);
    value7 = value3 >> 24;
    value8 = value3 & 255u;
    value1 = load<U32>(value12, 0);
    value13 = value1 >> 8;
    value2 = value1 >> 16;
    value9 = (value3 >> 8) & 255u;
    value3 = (value3 >> 16) & 255u;
    if (!value15) goto done6;
    if (value7 == 255u) goto done6;
    value8 = udiv((value7 * value8), 255u);
    value9 = udiv((value7 * value9), 255u);
    value3 = udiv((value3 * value7), 255u);
done6:;
    --value14;
    value1 = value1 & 255u;
    value5 = value13 & 255u;
    value6 = value2 & 255u;
    switch (value16) {
        case 0: goto done11;
        case 1: goto done10;
        case 2: goto done7;
        case 3: goto done9;
        case 4: goto done7;
        case 5: goto done7;
        case 6: goto done7;
        case 7: goto done8;
        default: goto done7;
    }
done11:;
    value2 = value7 ^ 255u;
    value1 = value8 + (udiv((value2 * value1), 255u));
    value5 = value9 + (udiv((value2 * value5), 255u));
    value6 = value3 + (udiv((value2 * value6), 255u));
    goto done7;
done10:;
    value1 = value1 + value8;
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value2 = value5 + value9;
    value5 = U32(U32(value2 < 255u) ? value2 : 255u);
    value2 = value3 + value6;
    value6 = U32(U32(value2 < 255u) ? value2 : 255u);
    goto done7;
done9:;
    value1 = udiv(((value1 * value8) & 65535u), 255u);
    value5 = udiv(((value5 * value9) & 65535u), 255u);
    value6 = udiv(((value3 * value6) & 65535u), 255u);
    goto done7;
done8:;
    value13 = value7 ^ 255u;
    value1 = udiv(((value8 + value13) * value1), 255u);
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value2 = udiv(((value9 + value13) * value5), 255u);
    value5 = U32(U32(value2 < 255u) ? value2 : 255u);
    value2 = udiv(((value3 + value13) * value6), 255u);
    value6 = U32(U32(value2 < 255u) ? value2 : 255u);
done7:;
    store<U32>(value12, 0, (((value5 << 8) | (value6 << 16)) | value1));
    value12 = value12 + 4u;
    value4 = value4 + 4u;
    if (value14) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value4 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value10 = value10 + load<U32>(input, 32);
    value11 = value11 + load<U32>(input, 12);
    if (value4) goto repeat3;
    store<U32>(input, 20, value10);
    store<U32>(input, 0, value11);
branch2:;
}

// 原函式 3145
void recordwriters3145(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    U32 value25 = 0, value26 = 0, value27 = 0, word0, word1;
    value3 = load<U32>(input, 28);
    value1 = value3 - 1u;
    store<U32>(input, 28, value1);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value16 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value17 = sdiv<S32>(word0, value3);
    if (!value3) goto branch2;
    value18 = U32(load<U8>(input, 62));
    value19 = U32(load<U8>(input, 61));
    value20 = U32(load<U8>(input, 60));
    value3 = load<U32>(input, 52);
    word1 = load<U8>(input, 63);
    value10 = (value3 & 2u) ? word1 : 255u;
    value21 = U32(U32((value3 & 48u) != 0u) & U32(value10 != 255u));
    value22 = value3 & 1u;
    value23 = sdiv<S32>(value16, 2u);
    value14 = sdiv<S32>(value17, 2u);
    value9 = value10 ^ 255u;
    value24 = value9 + value10;
    value25 = ((value3 & 240u) - 16u) >> 4;
    value12 = load<U32>(input, 20);
repeat3:;
    word0 = input;
    value15 = load<U32>(input, 24);
    if (!value15) goto branch4;
    value26 = value14 >> 16;
    value27 = load<U32>(input, 0);
    value13 = value12;
    value3 = value23;
repeat5:;
    word1 = (value27 + (load<U32>(input, 12) * value26)) + ((value3 >> 14) & 262140u);
    value1 = load<U32>(word1, 0);
    value7 = value1 & 255u;
    value8 = (value1 >> 8) & 255u;
    value4 = (value1 >> 16) & 255u;
    value2 = load<U32>(value13, 0);
    if (value22) {
        value8 = udiv((value8 * value19), 255u);
        value7 = udiv((value7 * value20), 255u);
        value4 = udiv((value4 * value18), 255u);
    }
    if (value21) {
        value8 = udiv((value8 * value10), 255u);
        value7 = udiv((value7 * value10), 255u);
        value4 = udiv((value4 * value10), 255u);
    }
    --value15;
    value11 = value2 >> 24;
    value1 = value2 & 255u;
    value5 = (value2 >> 8) & 255u;
    value6 = (value2 >> 16) & 255u;
    switch (value25) {
        case 0: goto done12;
        case 1: goto done11;
        case 2: goto done8;
        case 3: goto done10;
        case 4: goto done8;
        case 5: goto done8;
        case 6: goto done8;
        case 7: goto done9;
        default: goto done8;
    }
done12:;
    value11 = (udiv((value9 * value11), 255u)) + value10;
    value1 = value4 + (udiv((value1 * value9), 255u));
    value5 = value8 + (udiv((value5 * value9), 255u));
    value6 = value7 + (udiv((value6 * value9), 255u));
    goto done8;
done11:;
    value1 = value1 + value4;
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value2 = value5 + value8;
    value5 = U32(U32(value2 < 255u) ? value2 : 255u);
    value2 = value6 + value7;
    value6 = U32(U32(value2 < 255u) ? value2 : 255u);
    goto done8;
done10:;
    value1 = udiv((value1 * value4), 255u);
    value5 = udiv((value5 * value8), 255u);
    value6 = udiv((value6 * value7), 255u);
    goto done8;
done9:;
    value2 = udiv((value11 * value24), 255u);
    value11 = U32(U32(value2 < 255u) ? value2 : 255u);
    value1 = udiv(((value4 + value9) * value1), 255u);
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value2 = udiv(((value8 + value9) * value5), 255u);
    value5 = U32(U32(value2 < 255u) ? value2 : 255u);
    value2 = udiv(((value7 + value9) * value6), 255u);
    value6 = U32(U32(value2 < 255u) ? value2 : 255u);
done8:;
    store<U32>(value13, 0, ((((value5 << 8) | (value6 << 16)) | value1) | (value11 << 24)));
    value13 = value13 + 4u;
    value3 = value3 + value16;
    if (value15) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value3 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value14 = value14 + value17;
    value12 = value12 + load<U32>(input, 32);
    if (value3) goto repeat3;
    store<U32>(input, 20, value12);
branch2:;
}

// 原函式 3146
void recordwriters3146(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, word0, word1;
    value3 = load<U32>(input, 28);
    value1 = value3 - 1u;
    store<U32>(input, 28, value1);
    if (!value3) goto branch2;
    value16 = U32(load<U8>(input, 62));
    value17 = U32(load<U8>(input, 61));
    value18 = U32(load<U8>(input, 60));
    value3 = load<U32>(input, 52);
    word1 = load<U8>(input, 63);
    value10 = (value3 & 2u) ? word1 : 255u;
    value19 = U32(U32((value3 & 48u) != 0u) & U32(value10 != 255u));
    value20 = value3 & 1u;
    value9 = value10 ^ 255u;
    value21 = value9 + value10;
    value22 = ((value3 & 240u) - 16u) >> 4;
    value12 = load<U32>(input, 20);
    value13 = load<U32>(input, 0);
repeat3:;
    value14 = value12;
    value3 = value13;
    word0 = input;
    value15 = load<U32>(input, 24);
    if (!value15) goto branch4;
repeat5:;
    value2 = load<U32>(value14, 0);
    value1 = load<U32>(value3, 0);
    value7 = value1 & 255u;
    value8 = (value1 >> 8) & 255u;
    value4 = (value1 >> 16) & 255u;
    if (value20) {
        value8 = udiv((value8 * value17), 255u);
        value7 = udiv((value7 * value18), 255u);
        value4 = udiv((value4 * value16), 255u);
    }
    if (value19) {
        value8 = udiv((value8 * value10), 255u);
        value7 = udiv((value7 * value10), 255u);
        value4 = udiv((value4 * value10), 255u);
    }
    --value15;
    value11 = value2 >> 24;
    value1 = value2 & 255u;
    value5 = (value2 >> 8) & 255u;
    value6 = (value2 >> 16) & 255u;
    switch (value22) {
        case 0: goto done12;
        case 1: goto done11;
        case 2: goto done8;
        case 3: goto done10;
        case 4: goto done8;
        case 5: goto done8;
        case 6: goto done8;
        case 7: goto done9;
        default: goto done8;
    }
done12:;
    value11 = (udiv((value9 * value11), 255u)) + value10;
    value1 = value4 + (udiv((value1 * value9), 255u));
    value5 = value8 + (udiv((value5 * value9), 255u));
    value6 = value7 + (udiv((value6 * value9), 255u));
    goto done8;
done11:;
    value1 = value1 + value4;
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value2 = value5 + value8;
    value5 = U32(U32(value2 < 255u) ? value2 : 255u);
    value2 = value6 + value7;
    value6 = U32(U32(value2 < 255u) ? value2 : 255u);
    goto done8;
done10:;
    value1 = udiv((value1 * value4), 255u);
    value5 = udiv((value5 * value8), 255u);
    value6 = udiv((value6 * value7), 255u);
    goto done8;
done9:;
    value2 = udiv((value11 * value21), 255u);
    value11 = U32(U32(value2 < 255u) ? value2 : 255u);
    value1 = udiv(((value4 + value9) * value1), 255u);
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value2 = udiv(((value8 + value9) * value5), 255u);
    value5 = U32(U32(value2 < 255u) ? value2 : 255u);
    value2 = udiv(((value7 + value9) * value6), 255u);
    value6 = U32(U32(value2 < 255u) ? value2 : 255u);
done8:;
    store<U32>(value14, 0, ((((value5 << 8) | (value6 << 16)) | value1) | (value11 << 24)));
    value14 = value14 + 4u;
    value3 = value3 + 4u;
    if (value15) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value1;
done4:;
    value3 = word1;
    value1 = word1 - 1u;
    store<U32>(word0, 28, value1);
    value12 = value12 + load<U32>(input, 32);
    value13 = value13 + load<U32>(input, 12);
    if (value3) goto repeat3;
    store<U32>(input, 20, value12);
    store<U32>(input, 0, value13);
branch2:;
}

// 原函式 3147
void recordwriters3147(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 word0, word1;
    value1 = load<U32>(input, 28);
    value2 = value1 - 1u;
    store<U32>(input, 28, value2);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value9 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value10 = sdiv<S32>(word0, value1);
    if (value1) {
        value11 = U32(load<U8>(input, 62));
        value12 = U32(load<U8>(input, 61));
        value13 = U32(load<U8>(input, 60));
        word0 = U32(load<U8>(input, 63)) << 24;
        value1 = load<U32>(input, 52);
        value14 = (value1 & 2u) ? word0 : 4278190080u;
        value15 = value1 & 1u;
        value16 = sdiv<S32>(value9, 2u);
        value6 = sdiv<S32>(value10, 2u);
        value1 = load<U32>(input, 20);
        do {
            word0 = input;
            value7 = load<U32>(input, 24);
            if (value7) {
                value17 = value6 >> 16;
                value18 = load<U32>(input, 0);
                value2 = value1;
                value4 = value16;
                do {
                    word1 = (value18 + (load<U32>(input, 12) * value17)) + ((value4 >> 14) & 262140u);
                    value3 = load<U32>(word1, 0);
                    value5 = value3 & 255u;
                    value8 = (value3 >> 8) & 255u;
                    value3 = (value3 >> 16) & 255u;
                    --value7;
                    if (value15) {
                        value3 = udiv((value3 * value11), 255u);
                        value8 = udiv((value8 * value12), 255u);
                        value5 = udiv((value5 * value13), 255u);
                    }
                    store<U32>(value2, 0, (((value3 | value14) | (value8 << 8)) | (value5 << 16)));
                    value2 = value2 + 4u;
                    value4 = value4 + value9;
                } while (value7);
                word1 = load<U32>(input, 28);
                goto done4;
            }
            word1 = value2;
        done4:;
            value4 = word1;
            value2 = word1 - 1u;
            store<U32>(word0, 28, value2);
            value6 = value6 + value10;
            value1 = value1 + load<U32>(input, 32);
        } while (value4);
        store<U32>(input, 20, value1);
    }
}

// 原函式 3148
void recordwriters3148(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, word0, word1, word2;
    value1 = load<U32>(input, 28);
    value2 = value1 - 1u;
    store<U32>(input, 28, value2);
    if (value1) {
        value9 = U32(load<U8>(input, 62));
        value10 = U32(load<U8>(input, 61));
        value11 = U32(load<U8>(input, 60));
        word0 = U32(load<U8>(input, 63)) << 24;
        value1 = load<U32>(input, 52);
        value12 = (value1 & 2u) ? word0 : 4278190080u;
        value13 = value1 & 1u;
        value3 = load<U32>(input, 20);
        value4 = load<U32>(input, 0);
        do {
            value5 = value3;
            value1 = value4;
            word0 = input;
            value6 = load<U32>(input, 24);
            if (value6) {
                do {
                    --value6;
                    value2 = load<U32>(value1, 0);
                    value7 = value2 & 255u;
                    value8 = (value2 >> 8) & 255u;
                    value2 = (value2 >> 16) & 255u;
                    word1 = value5;
                    if (value13) {
                        value8 = udiv((value8 * value10), 255u);
                        value7 = udiv((value7 * value11), 255u);
                        word2 = udiv((value2 * value9), 255u);
                        goto done6;
                    }
                    word2 = value2;
                done6:;
                    store<U32>(word1, 0, (word2 | (((value7 << 16) | value12) | (value8 << 8))));
                    value5 = value5 + 4u;
                    value1 = value1 + 4u;
                } while (value6);
                word1 = load<U32>(input, 28);
                goto done4;
            }
            word1 = value2;
        done4:;
            value1 = word1;
            value2 = word1 - 1u;
            store<U32>(word0, 28, value2);
            value3 = value3 + load<U32>(input, 32);
            value4 = value4 + load<U32>(input, 12);
        } while (value1);
        store<U32>(input, 20, value3);
        store<U32>(input, 0, value4);
    }
}

// 原函式 3149
void recordwriters3149(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 word0, word1;
    value1 = load<U32>(input, 28);
    value4 = value1 - 1u;
    store<U32>(input, 28, value4);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value13 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value14 = sdiv<S32>(word0, value1);
    if (!value1) goto branch2;
    value15 = sdiv<S32>(value13, 2u);
    value9 = sdiv<S32>(value14, 2u);
    value16 = ((load<U32>(input, 52) & 240u) - 16u) >> 4;
    value5 = load<U32>(input, 20);
repeat3:;
    word0 = input;
    value10 = load<U32>(input, 24);
    if (!value10) goto branch4;
    value17 = value9 >> 16;
    value18 = load<U32>(input, 0);
    value4 = value5;
    value11 = value15;
repeat5:;
    word1 = (value18 + (load<U32>(input, 12) * value17)) + ((value11 >> 14) & 262140u);
    value1 = load<U32>(word1, 0);
    value6 = value1 & 255u;
    value7 = (value1 >> 8) & 255u;
    value8 = (value1 >> 16) & 255u;
    --value10;
    value2 = load<U32>(value4, 0);
    value12 = value2 >> 24;
    value1 = value2 & 255u;
    value3 = (value2 >> 8) & 255u;
    value2 = (value2 >> 16) & 255u;
    switch (value16) {
        case 0: goto done10;
        case 1: goto done9;
        case 2: goto done6;
        case 3: goto done8;
        case 4: goto done6;
        case 5: goto done6;
        case 6: goto done6;
        case 7: goto done7;
        default: goto done6;
    }
done10:;
    value12 = 255u;
    value1 = value8;
    value3 = value7;
    value2 = value6;
    goto done6;
done9:;
    value1 = value1 + value8;
    value1 = U32(U32(value1 < 255u) ? value1 : 255u);
    value3 = value3 + value7;
    value3 = U32(U32(value3 < 255u) ? value3 : 255u);
    value2 = value2 + value6;
    value2 = U32(U32(value2 < 255u) ? value2 : 255u);
    goto done6;
done8:;
    value1 = udiv((value1 * value8), 255u);
    value3 = udiv((value3 * value7), 255u);
    value2 = udiv((value2 * value6), 255u);
    goto done6;
done7:;
    value12 = 255u;
    value1 = udiv((value1 * value8), 255u);
    value3 = udiv((value3 * value7), 255u);
    value2 = udiv((value2 * value6), 255u);
done6:;
    store<U32>(value4, 0, (((value1 | (value12 << 24)) | (value3 << 8)) | (value2 << 16)));
    value4 = value4 + 4u;
    value11 = value11 + value13;
    if (value10) goto repeat5;
    word1 = load<U32>(input, 28);
    goto done4;
branch4:;
    word1 = value4;
done4:;
    value1 = word1;
    value4 = word1 - 1u;
    store<U32>(word0, 28, value4);
    value9 = value9 + value14;
    value5 = value5 + load<U32>(input, 32);
    if (value1) goto repeat3;
    store<U32>(input, 20, value5);
branch2:;
}

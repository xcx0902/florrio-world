#include "functions.hpp"

namespace loop {
constexpr U32 previousframetime = 5716216;
constexpr U32 browserwidth = 4615897, browserheight = 4615967;
constexpr U32 fallbackcanvas = 6241096;

// 這個轉場與備用畫布的選擇無關。
inline void updatetransition(F64 elapsed) {
    constexpr U32 enabled = 6241089, amount = 6241084;
    const F64 target = load<U8>(enabled, 0) ? 1.0 : 0.0;
    const F64 current = F64(load<F32>(amount, 0));
    const F64 rate = (-0.017260924347106854);
    const F64 response = expmone(elapsed * rate);
    const F64 weight = response > 0.0 ? 0.0 : __builtin_wasm_min_f64(-response, 1.0);
    F64 next = (target - current) * weight + current;
    if (weight > 0.0 && next == current) next = nextfloat(current, target);
    store<F32>(amount, 0, F32(next));
}

inline void dispatch(U32 game, U32 canvas, F64 timeargument, F32 scale, F32 selector,
                     U32 extenta, U32 extentb) {
    U32 target = canvas;
    if (F64(selector) < 0.0001) {
        resetcanvas(fallbackcanvas);
        target = fallbackcanvas;
    }
    using framecallback = void(*)(U32, U32, F64, U32, U32);
    const U32 callback = load<U32>(load<U32>(game, 0), 12);
    reinterpret_cast<framecallback>(callback)(game, target, timeargument, extenta, extentb);
    // 第二輪固定使用原畫布。
    drawscene(game, canvas, scale, extenta, extentb);
}
}

// 原函式 1925
void drawframe() {
    U32 scratch0 = 0, value1 = 0, value2 = 0, value3 = 0, scratch4 = 0, value5 = 0;
    U32 value6 = 0, value7 = 0, value8 = 0, scratch9 = 0, value10 = 0, value11 = 0;
    U32 copydest;
    U32 copydest2;
    U32 value12 = 0, value13 = 0, value14 = 0, word0, word1, word2;
    U32 word3, word4, word5;
    U32 worldactive2;
    U64 value15 = 0, value16 = 0, value17 = 0, wide1, wide0, wide2;
    F32 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0;
    F32 value24 = 0, value25 = 0, real1, real2;
    F64 value26 = 0, value27 = 0, value28 = 0, value29 = 0, decimal1;
    F64 minimum;
    F64 time_ms;
    F64 time_ms2;
    F64 decimal2, decimal3, decimal4;
    scratch4 = clientmem::pushframe(576);
    // 先取時間，再向瀏覽器查詢尺寸。
    value28 = clockms();
    store<U32>(scratch4, 288, 0);
    value5 = load<U32>(6245128, 0);
    value27 = load<F64>(loop::previousframetime, 0);
    value1 = browserint(loop::browserwidth, 303300, scratch4 + 288);
    store<U32>(scratch4, 272, 0);
    value3 = browserint(loop::browserheight, 303300, scratch4 + 272);

    value8 = load<U32>(6568176u, 0);
    word0 = value8;
    if (!word0) {
        sdlerror(399562u, 0u);
        word0 = 0u;
        goto done2;
    }
    scratch0 = load<U32>(value5, 4);
    if (scratch0) {
        if (load<U32>(scratch0, 0) == (value8 + 388u)) goto done4;
    }
    sdlerror(365336u, 0u);
    word0 = 0u;
    goto done2;
done4:;
    value2 = load<U32>(scratch0, 28);
    word0 = load<U32>(scratch0, 24);
done2:;
    value8 = word0;
    value18 = load<F32>(value5, 16);
    value19 = value18 * F32(S32(value3));
    if (__builtin_fabsf(value19) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value19);
        goto done6;
    }
    word0 = 2147483648u;
done6:;
    scratch0 = word0;
    value18 = value18 * F32(S32(value1));
    if (__builtin_fabsf(value18) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value18);
        goto done8;
    }
    word0 = 2147483648u;
done8:;
    value1 = word0;
    if (load<U8>(5775561u, 0)) {
        value3 = U32(load<U8>(5775560u, 0));
        goto done10;
    }
    store<U32>(scratch4, 256, 0u);
    value3 = browserint(4626125u, 303300u, (scratch4 + 256u));
    store<U8>(5775561u, 0, 1u);
    value3 = value3 != 0u;
    store<U8>(5775560u, 0, value3);
done10:;
    if (!(value3 & 255u)) {
        value3 = value1;
        goto done12;
    }
    store<U32>(scratch4, 240, 0u);
    if (!(browserint(4626617u, 303300u, (scratch4 + 240u)))) {
        value3 = value1;
        goto done12;
    }
    scratch9 = 1u;
    value3 = scratch0;
    scratch0 = value1;
done12:;
    if (U32(value3 == value8) & U32(scratch0 == value2)) goto done15;
    value2 = load<U32>(6568176u, 0);
    word0 = value2;
    if (!word0) {
        sdlerror(399562u, 0u);
        goto done15;
    }
    value1 = load<U32>(value5, 4);
    if (value1) {
        if (load<U32>(value1, 0) == (value2 + 388u)) goto done17;
    }
    sdlerror(365336u, 0u);
    goto done15;
done17:;
    if (S32(value3) <= 0) {
        store<U32>(scratch4, 208, 365533u);
        sdlerror(399335u, (scratch4 + 208u));
        goto done15;
    }
    if (S32(scratch0) <= 0) {
        store<U32>(scratch4, 224, 388833u);
        sdlerror(399335u, (scratch4 + 224u));
        goto done15;
    }
    value8 = load<U32>(value1, 44);
    value7 = load<U32>(value1, 36);
    scratch0 = value7 ? U32(U32(S32(scratch0) < S32(value7)) ? value7 : scratch0) : scratch0;
    value7 = value8 ? U32(U32(S32(scratch0) > S32(value8)) ? value8 : scratch0) : scratch0;
    store<U32>(value1, 72, value7);
    scratch0 = load<U32>(value1, 40);
    value8 = load<U32>(value1, 32);
    value3 = value8 ? U32(U32(S32(value3) < S32(value8)) ? value8 : value3) : value3;
    scratch0 = scratch0 ? U32(U32(S32(scratch0) < S32(value3)) ? scratch0 : value3) : value3;
    store<U32>(value1, 68, scratch0);
    value3 = load<U32>(value1, 48);
    word0 = value3;
    if (word0 & 1u) {
        if ((value3 & 68u) != 4u) goto done15;
        if ((value3 & 4097u) == 4097u) goto done15;
        store<U32>(value1, 52, 0u);
        indirect699(value1, 1u);
        goto done15;
    }
    value3 = load<U32>(value1, 28);
    store<U32>(value1, 28, value7);
    value8 = load<U32>(value1, 24);
    store<U32>(value1, 24, scratch0);
    value7 = load<U32>(value2, 56);
    if (value7) {
        word0 = value2;
        word1 = value1;
        word2 = value7;
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        word0 = load<U32>(value1, 24);
        goto done22;
    }
    word0 = scratch0;
done22:;
    if (word0 == value8) {
        if (load<U32>(value1, 28) == value3) goto done15;
    }
    scratch0 = displayindex(value1);
    store<U32>(value1, 116, 0u);
    if (load<U32>(value1, 124)) goto done15;
    word2 = load<U32>(value1, 24);
    strings646(value1, 6u, word2, load<U32>(value1, 28));
    if (scratch0 == 4294967295u) goto done15;
    if (scratch0 == load<U32>(value1, 56)) goto done15;
    store<U32>(value1, 56, scratch0);
    strings646(value1, 18u, scratch0, 0u);
done15:;
    if (load<U32>(value5, 0) == 2u) {
        word0 = browserint(4616039u, 4601969u, 0u);
    }
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value2 = load<U32>(4649508u, 0);
    scratch0 = clientstate::commandbytes::get();
    store<U64>(4648944u, 0, 0ull);
    value1 = clientstate::commanddata::get();
    clientstate::commanddata::set(0u);
    store<U32>(scratch4, 192, value1);
    store<U32>(scratch4, 196, scratch0);
    word0 = browserint(4625431u, 4423038u, (scratch4 + 192u));
    freeblock(value1);
    store<U64>(4648940u, 0, 0ull);
    value1 = clientstate::commandcapacity::get();
    word0 = value1;
    value3 = scratch0 + (scratch0 >> 4);
    word1 = value3;
    if (word0 < word1) {
        scratch0 = value1 ? (value1 << 1) : 64u;
        do {
            value1 = scratch0;
            scratch0 = value1 << 1;
        } while (value1 < value3);
        scratch0 = clientstate::commanddata::get();
        value3 = allocblock(value1);
        freeblock(scratch0);
        clientstate::commanddata::set(value3);
        clientstate::commandcapacity::set(value1);
    }
    scratch0 = load<U32>(value2, 228);
    store<U32>(scratch4, 184, (value2 + 224u));
    store<U32>(scratch4, 180, (value2 + 220u));
    store<U32>(scratch4, 176, scratch0);
    word0 = browserint(4616309u, 443147u, (scratch4 + 176u));
    if (scratch9 != U32(load<U8>(5189017u, 0))) {
        store<U8>(5189017u, 0, scratch9);
        store<U32>(scratch4, 160, scratch9);
        word0 = browserint(4616412u, 443151u, (scratch4 + 160u));
    }
    scratch0 = load<U32>(6245128u, 0);
    word0 = scratch0;
    if (load<U8>(word0, 36)) {
        store<U8>(scratch0, 36, 0u);
    }
    value27 = value28 - value27;
    if (load<U8>(5442248u, 0)) goto done31;
    word0 = load<U32>(5440264u, 0);
    value2 = load<U8>(5440271u, 0);
    value3 = S32((value2 << 24)) >> (24 & 31);
    value5 = U32(S32(value3) < 0) ? word0 : value2;
    word0 = value5;
    word1 = load<U32>(5440300u, 0);
    scratch0 = load<U8>(5440307u, 0);
    word2 = scratch0;
    scratch0 = S32((scratch0 << 24)) >> (24 & 31);
    word3 = scratch0;
    if (word0 != U32(U32(S32(word3) < 0) ? word1 : word2)) goto done31;
    word0 = load<U32>(5440296u, 0);
    value1 = U32(U32(S32(scratch0) < 0) ? word0 : 5440296u);
    scratch0 = 5440260u;
    value8 = S32(value3) < 0;
    word0 = value8;
    if (!word0) {
        if (!value3) goto done32;
        do {
            word0 = load<U8>(scratch0, 0);
            if (word0 != U32(load<U8>(value1, 0))) goto done31;
            ++value1;
            ++scratch0;
            --value2;
        } while (value2);
        goto done32;
    }
    if (!value5) goto done32;
    word0 = load<U32>(5440260u, 0);
    if ((comparebytes((value8 ? word0 : 5440260u), value1, value5))) goto done31;
done32:;
    word0 = load<U32>(5440276u, 0);
    value2 = load<U8>(5440283u, 0);
    value8 = S32((value2 << 24)) >> (24 & 31);
    value3 = S32(value8) < 0;
    value5 = value3 ? word0 : value2;
    word0 = value5;
    word1 = load<U32>(5440312u, 0);
    scratch0 = load<U8>(5440319u, 0);
    word2 = scratch0;
    scratch0 = S32(S8(scratch0)) < 0;
    word3 = scratch0;
    if (word0 != (word3 ? word1 : word2)) goto done31;
    word0 = load<U32>(5440308u, 0);
    value1 = scratch0 ? word0 : 5440308u;
    scratch0 = 5440272u;
    if (!value3) {
        if (!value8) goto done35;
        do {
            word0 = load<U8>(scratch0, 0);
            if (word0 != U32(load<U8>(value1, 0))) goto done31;
            ++value1;
            ++scratch0;
            --value2;
        } while (value2);
        goto done35;
    }
    if (!value5) goto done35;
    word0 = load<U32>(5440272u, 0);
    if ((comparebytes((value3 ? word0 : 5440272u), value1, value5))) goto done31;
done35:;
    word0 = load<U32>(5440288u, 0);
    value2 = load<U8>(5440295u, 0);
    value8 = S32((value2 << 24)) >> (24 & 31);
    value3 = S32(value8) < 0;
    value5 = value3 ? word0 : value2;
    word0 = value5;
    word1 = load<U32>(5440324u, 0);
    scratch0 = load<U8>(5440331u, 0);
    word2 = scratch0;
    scratch0 = S32(S8(scratch0)) < 0;
    word3 = scratch0;
    if (word0 != (word3 ? word1 : word2)) goto done31;
    word0 = load<U32>(5440320u, 0);
    value1 = scratch0 ? word0 : 5440320u;
    scratch0 = 5440284u;
    if (!value3) {
        if (!value8) goto done38;
        do {
            word0 = load<U8>(scratch0, 0);
            value3 = word0 != U32(load<U8>(value1, 0));
            word0 = value3;
            if (!(!word0)) goto branch41;
            ++value1;
            ++scratch0;
            --value2;
        } while (value2);
    branch41:;
        if (!value3) goto done38;
        goto done31;
    }
    if (!value5) goto done38;
    word0 = load<U32>(5440284u, 0);
    if ((comparebytes((value3 ? word0 : 5440284u), value1, value5))) goto done31;
done38:;
    word2 = load<U8>(clientmem::worldactive, 0);
    scratch0 = word2 ? clientmem::worldbase : 0u;
    word0 = scratch0;
    word1 = load<U32>(scratch0, 0);
    word1 = load<U32>(word1, 20);
    if (!(!reinterpret_cast<U32(*)(U32)>(word1)(word0))) {
        if (load<U8>(5442249u, 0)) {
            store<U8>(5442250u, 0, 1u);
            goto done31;
        }
        word0 = scratch4 + 320u;
        worldactive2 = load<U8>(clientmem::worldactive, 0);
        scratch0 = worldactive2 ? clientmem::worldbase : 0u;
        word1 = scratch0;
        word2 = load<U32>(scratch0, 0);
        word2 = load<U32>(word2, 24);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        if (!load<U8>(scratch4, 328)) goto done31;
        store<U64>(6303172u, 0, load<U64>(scratch4, 320));
        store<U8>(6303180u, 0, U32(load<U8>(scratch4, 328)));
    done31:;
        store<U32>(5442228u, 0, (load<U32>(5442228u, 0) + 1u));
        store<U8>(5442224u, 0, 0u);
        store<U8>(5442248u, 0, 0u);
        recordwriters1415();
        if (load<U8>(clientmem::worldactive, 0)) {
            word1 = load<U32>(clientmem::worldbase, 0);
            word1 = load<U32>(word1, 0);
            word0 = reinterpret_cast<U32(*)(U32)>(word1)(5440336u);
            store<U8>(clientmem::worldactive, 0, 0u);
        }
        recordwriters1415();
        store<U8>(clientmem::worldactive, 0, 1u);
        word0 = fillmemory(5440336u, 0u, 1888u);
        store<U32>(clientmem::worldbase, 0, 4423572u);
        initregistry(5440344u);
        store<U64>(5442176u, 0, 0ull);
        store<U32>(clientmem::worldbase, 0, 4423648u);
        store<U64>(5442104u, 0, 0ull);
        store<U64>(5442112u, 0, 0ull);
        store<U64>(5442120u, 0, 0ull);
        store<U64>(5442128u, 0, 0ull);
        decimal1 = (load<F64>(5442240u, 0) + 5.0) * 1.3;
        minimum = __builtin_wasm_min_f64(decimal1, 120.0);
        store<F64>(5442240u, 0, minimum);
        store<U8>(5442216u, 0, 0u);
        store<U8>(5442208u, 0, 0u);
        store<U8>(5442200u, 0, 0u);
        store<U8>(5442192u, 0, 0u);
        store<U32>(5442184u, 0, 0u);
        store<U8>(5442168u, 0, 0u);
        store<U8>(5442160u, 0, 0u);
        store<U32>(5442152u, 0, 0u);
        store<U8>(5442148u, 0, 0u);
        store<U8>(5442140u, 0, 0u);
        store<U16>(5442136u, 0, 0u);
        store<F64>(5442232u, 0, minimum);
    }
    value27 = __builtin_wasm_max_f64(value27, 0.0);
    word0 = load<U32>(5440276u, 0);
    scratch0 = load<U8>(5440283u, 0);
    word0 = !U32(U32(S32(S8(scratch0)) < 0) ? word0 : scratch0);
    if (!(!word0)) {
        word0 = load<U32>(5440264u, 0);
        scratch0 = load<U8>(5440271u, 0);
        word0 = !U32(U32(S32(S8(scratch0)) < 0) ? word0 : scratch0);
        if (word0) goto done44;
    }
    scratch0 = load<U8>(clientmem::worldactive, 0);
    value1 = scratch0 ? clientmem::worldbase : 0u;
    word0 = !textview{value1, 1768}.size();
    if (!word0) goto branch46;
    value26 = load<F64>(5442232u, 0);
    if (value26 > 0.0) {
        store<F64>(5442232u, 0, (value26 + ((value27 * -60.0) / 1000.0)));
        goto done44;
    }
    if (load<U8>(6303180u, 0)) goto done44;
    if (load<U8>(5442250u, 0)) goto done44;
    if (load<U8>(5442224u, 0)) goto done44;
    if (!load<U8>(5442252u, 0)) {
        store<U32>(scratch4, 144, 0u);
        scratch0 = browserint(4624204u, 303300u, (scratch4 + 144u));
        store<U8>(5442252u, 0, 1u);
        store<U8>(5442251u, 0, U32(scratch0 != 0u));
    }
    store<U8>(5442224u, 0, 1u);
    word0 = load<U32>(5440264u, 0);
    value3 = load<S8>(5440271u, 0);
    word1 = value3;
    if (!(U32(S32(value3) < 0) ? word0 : (word1 & 255u))) goto branch49;
    scratch0 = load<U32>(5442228u, 0) + 1u;
    store<U32>(5442228u, 0, scratch0);
    value5 = load<U32>(5440260u, 0);
    store<U32>(scratch4, 324, scratch0);
    store<U32>(scratch4, 320, 4557160u);
    value2 = scratch4 + 320u;
    store<U32>(scratch4, 336, value2);
    scratch0 = clientmem::pushframe(128);
    value1 = newblock(32u);
    store<U32>(scratch0, 112, value1);
    store<U64>(scratch0, 116, 9223372174293729308ull);
    store<U32>(value1, 24, load<U32>(423583u, 0));
    store<U64>(value1, 16, load<U64>(423575u, 0));
    store<U64>(value1, 8, load<U64>(423567u, 0));
    store<U64>(value1, 0, load<U64>(423559u, 0));
    store<U8>(value1, 28, 0u);
    value5 = appendcstring((scratch0 + 112u), U32(U32(S32(value3) < 0) ? value5 : 5440260u));
    value6 = load<U32>(value5, 0);
    value8 = U32(load<U8>(value5, 11));
    scratch9 = load<U32>(scratch0, 116);
    store<U32>(scratch0, 104, 0u);
    store<U64>(scratch0, 96, 0ull);
    value7 = U32(S32(S8(value8)) < 0);
    value1 = load<U32>(value2, 16);
    word0 = value1;
    if (!word0) {
        store<U32>(scratch0, 64, 0u);
        value3 = newblock(32u);
        store<U32>(value3, 0, 4558088u);
        goto done52;
    }
    if (value1 == value2) {
        value1 = scratch0 + 48u;
        store<U32>(scratch0, 64, value1);
        word0 = value2;
        word1 = value1;
        word2 = load<U32>(value2, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        value1 = load<U32>(scratch0, 64);
        goto done54;
    }
    word2 = load<U32>(value1, 0);
    word2 = load<U32>(word2, 8);
    value1 = reinterpret_cast<U32(*)(U32)>(word2)(value1);
    store<U32>(scratch0, 64, value1);
done54:;
    value3 = newblock(32u);
    store<U32>(value3, 0, 4558088u);
    if (!value1) {
    done52:;
        store<U32>(value3, 24, 0u);
        goto done50;
    }
    if ((scratch0 + 48u) == value1) {
        value1 = value3 + 8u;
        store<U32>(value3, 24, value1);
        word0 = scratch0 + 48u;
        word1 = value1;
        word2 = load<U32>(scratch0, 48);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done50;
    }
    word2 = load<U32>(value1, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(value3, 24, reinterpret_cast<U32(*)(U32)>(word2)(value1));
done50:;
    value8 = value7 ? scratch9 : value8;
    value7 = value7 ? value6 : value5;
    store<U32>(scratch0, 88, value3);
    value1 = load<U32>(value2, 16);
    word0 = value1;
    if (!word0) {
        store<U32>(scratch0, 16, 0u);
        value1 = newblock(32u);
        store<U32>(value1, 0, 4558124u);
        goto done59;
    }
    if (value1 == value2) {
        store<U32>(scratch0, 16, scratch0);
        word0 = value2;
        word1 = scratch0;
        word2 = load<U32>(value2, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        value3 = load<U32>(scratch0, 16);
        goto done61;
    }
    word2 = load<U32>(value1, 0);
    word2 = load<U32>(word2, 8);
    value3 = reinterpret_cast<U32(*)(U32)>(word2)(value1);
    store<U32>(scratch0, 16, value3);
done61:;
    value1 = newblock(32u);
    store<U32>(value1, 0, 4558124u);
    if (!value3) {
    done59:;
        store<U32>(value1, 24, 0u);
        goto done57;
    }
    if (scratch0 == value3) {
        value3 = value1 + 8u;
        store<U32>(value1, 24, value3);
        word0 = scratch0;
        word1 = value3;
        word2 = load<U32>(scratch0, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done57;
    }
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(value1, 24, reinterpret_cast<U32(*)(U32)>(word2)(value3));
done57:;
    store<U32>(scratch0, 40, value1);
    value3 = scratch0 + 24u;
    strings1537((U64(value7) | (U64(value8) << (32ull & 63))), 414812u, 0u, (scratch0 + 96u), (scratch0 + 72u), value3);
    value1 = load<U32>(scratch0, 40);
    word1 = value1;
    if (value3 == word1) {
        value1 = scratch0 + 24u;
        word0 = load<U32>(scratch0, 24) + 16u;
        goto done65;
    }
    if (value1) {
        word0 = load<U32>(value1, 0) + 20u;
    done65:;
        value3 = word0;
        word0 = value1;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value1 = load<U32>(scratch0, 16);
    word1 = value1;
    if (scratch0 == word1) {
        value1 = scratch0;
        word0 = load<U32>(value1, 0) + 16u;
        goto done68;
    }
    if (value1) {
        word0 = load<U32>(value1, 0) + 20u;
    done68:;
        value3 = word0;
        word0 = value1;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value1 = load<U32>(scratch0, 88);
    word0 = value1;
    if (word0 == (scratch0 + 72u)) {
        value1 = scratch0 + 72u;
        word0 = load<U32>(scratch0, 72) + 16u;
        goto done71;
    }
    if (value1) {
        word0 = load<U32>(value1, 0) + 20u;
    done71:;
        value3 = word0;
        word0 = value1;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value1 = load<U32>(scratch0, 64);
    word0 = value1;
    if (word0 == (scratch0 + 48u)) {
        value1 = scratch0 + 48u;
        word0 = load<U32>(scratch0, 48) + 16u;
        goto done74;
    }
    if (value1) {
        word0 = load<U32>(value1, 0) + 20u;
    done74:;
        value3 = word0;
        word0 = value1;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    textview{value5}.release();
    clientmem::popframe(scratch0, 128);
    value1 = load<U32>(scratch4, 336);
    word1 = value1;
    if (value2 == word1) {
        value1 = scratch4 + 320u;
        word0 = load<U32>(scratch4, 320) + 16u;
        goto done77;
    }
    if (!value1) goto done44;
    word0 = load<U32>(value1, 0) + 20u;
done77:;
    scratch0 = word0;
    word0 = value1;
    word1 = load<U32>(scratch0, 0);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    goto done44;
branch49:;
    if (S32(load<S8>(5440283u, 0)) >= 0) {
        store<U32>(scratch4, 528, load<U32>(5440280u, 0));
        store<U64>(scratch4, 520, load<U64>(5440272u, 0));
        goto done79;
    }
    word1 = load<U32>(5440272u, 0);
    initterminatedtext((scratch4 + 520u), word1, load<U32>(5440276u, 0));
done79:;
    value8 = appendcstring((scratch4 + 520u), 384237u);
    scratch0 = load<U32>(5442228u, 0) + 1u;
    store<U32>(5442228u, 0, scratch0);
    word0 = load<U32>(value8, 0);
    word2 = S32(load<S8>(value8, 11)) < 0;
    value1 = word2 ? word0 : value8;
    word0 = load<U32>(5440288u, 0);
    value2 = load<S8>(5440295u, 0);
    word1 = value2;
    value3 = S32(value2) < 0;
    word2 = value3;
    if (!(word2 ? word0 : (word1 & 255u))) {
        store<U32>(scratch4, 324, scratch0);
        store<U32>(scratch4, 320, 4557196u);
        value3 = scratch4 + 320u;
        store<U32>(scratch4, 336, value3);
        scratch0 = clientmem::pushframe(48);
        value2 = load<U32>(value3, 16);
        word0 = value2;
        if (!word0) {
            store<U32>(scratch0, 16, 0u);
            value2 = newblock(32u);
            store<U32>(value2, 0, 4558016u);
            goto done85;
        }
        if (value2 == value3) {
            store<U32>(scratch0, 16, scratch0);
            word0 = value3;
            word1 = scratch0;
            word2 = load<U32>(value3, 0);
            word2 = load<U32>(word2, 12);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            value5 = load<U32>(scratch0, 16);
            goto done87;
        }
        word2 = load<U32>(value2, 0);
        word2 = load<U32>(word2, 8);
        value5 = reinterpret_cast<U32(*)(U32)>(word2)(value2);
        store<U32>(scratch0, 16, value5);
    done87:;
        value2 = newblock(32u);
        store<U32>(value2, 0, 4558016u);
        if (!value5) {
        done85:;
            store<U32>(value2, 24, 0u);
            goto done83;
        }
        if (scratch0 == value5) {
            value5 = value2 + 8u;
            store<U32>(value2, 24, value5);
            word0 = scratch0;
            word1 = value5;
            word2 = load<U32>(scratch0, 0);
            word2 = load<U32>(word2, 12);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            goto done83;
        }
        word2 = load<U32>(value5, 0);
        word2 = load<U32>(word2, 8);
        store<U32>(value2, 24, reinterpret_cast<U32(*)(U32)>(word2)(value5));
    done83:;
        store<U32>(scratch0, 40, value2);
        word0 = value1;
        value1 = scratch0 + 24u;
        strings1414(word0, value1);
        value2 = load<U32>(scratch0, 40);
        word1 = value2;
        if (value1 == word1) {
            value2 = scratch0 + 24u;
            word0 = load<U32>(scratch0, 24) + 16u;
            goto done91;
        }
        if (value2) {
            word0 = load<U32>(value2, 0) + 20u;
        done91:;
            value1 = word0;
            word0 = value2;
            word1 = load<U32>(value1, 0);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        value2 = load<U32>(scratch0, 16);
        word1 = value2;
        if (scratch0 == word1) {
            value2 = scratch0;
            word0 = load<U32>(value2, 0) + 16u;
            goto done94;
        }
        if (value2) {
            word0 = load<U32>(value2, 0) + 20u;
        done94:;
            value1 = word0;
            word0 = value2;
            word1 = load<U32>(value1, 0);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        clientmem::popframe(scratch0, 48);
        scratch0 = load<U32>(scratch4, 336);
        word1 = scratch0;
        if (value3 == word1) {
            scratch0 = scratch4 + 320u;
            word0 = load<U32>(scratch4, 320) + 16u;
            goto done96;
        }
        if (!scratch0) goto done81;
        word0 = load<U32>(scratch0, 0) + 20u;
    done96:;
        value1 = word0;
        word0 = scratch0;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        goto done81;
    }
    value5 = load<U32>(5440284u, 0);
    store<U32>(scratch4, 324, scratch0);
    store<U32>(scratch4, 320, 4557196u);
    value7 = scratch4 + 320u;
    store<U32>(scratch4, 336, value7);
    value2 = value1;
    value1 = stackptr + 4294967232u;
    stackptr = value1;
    value5 = value3 ? value5 : 5440284u;
    value3 = textlength(value5);
    word0 = value3;
    if (word0 < 4294967280u) {
        if (value3 >= 11u) {
            value6 = (value3 + 16u) & 4294967280u;
            scratch0 = newblock(value6);
            store<U32>(value1, 8, (value6 | 2147483648u));
            store<U32>(value1, 0, scratch0);
            store<U32>(value1, 4, value3);
            goto done101;
        }
        store<U8>(value1, 11, value3);
        scratch0 = value1;
        if (value3) {
        done101:;
            word0 = copymemory(scratch0, value5, value3);
        }
        value5 = 0u;
        store<U8>((scratch0 + value3), 0u, 0u);
        scratch0 = value1 + 16u;
        value3 = load<U32>(value7, 16);
        word0 = value3;
        if (!word0) {
            store<U32>(value1, 32, 0u);
            goto done103;
        }
        if (value3 == value7) {
            store<U32>(value1, 32, scratch0);
            word0 = value7;
            word1 = scratch0;
            word2 = load<U32>(value7, 0);
            word2 = load<U32>(word2, 12);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            value5 = load<U32>(value1, 32);
            goto done103;
        }
        word2 = load<U32>(value3, 0);
        word2 = load<U32>(word2, 8);
        value5 = reinterpret_cast<U32(*)(U32)>(word2)(value3);
        store<U32>(value1, 32, value5);
    done103:;
        value3 = newblock(48u);
        store<U32>(value3, 0, 4557800u);
        store<U32>(value3, 16, load<U32>(value1, 8));
        store<U64>(value3, 8, load<U64>(value1, 0));
        store<U32>(value1, 8, 0u);
        store<U64>(value1, 0, 0ull);
        if (!value5) {
            store<U32>(value3, 40, 0u);
            goto done106;
        }
        if (scratch0 == value5) {
            value5 = value3 + 24u;
            store<U32>(value3, 40, value5);
            word0 = scratch0;
            word1 = value5;
            word2 = load<U32>(value1, 16);
            word2 = load<U32>(word2, 12);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            goto done106;
        }
        word2 = load<U32>(value5, 0);
        word2 = load<U32>(word2, 8);
        store<U32>(value3, 40, reinterpret_cast<U32(*)(U32)>(word2)(value5));
    done106:;
        store<U32>(value1, 56, value3);
        word0 = value2;
        value2 = value1 + 40u;
        strings1414(word0, value2);
        value3 = load<U32>(value1, 56);
        word1 = value3;
        if (value2 == word1) {
            value3 = value1 + 40u;
            word0 = load<U32>(value1, 40) + 16u;
            goto done110;
        }
        if (value3) {
            word0 = load<U32>(value3, 0) + 20u;
        done110:;
            value2 = word0;
            word0 = value3;
            word1 = load<U32>(value2, 0);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        value2 = load<U32>(value1, 32);
        word1 = value2;
        if (scratch0 == word1) {
            word0 = load<U32>(value1, 16) + 16u;
            goto done113;
        }
        if (value2) {
            scratch0 = value2;
            word0 = load<U32>(scratch0, 0) + 20u;
        done113:;
            value2 = word0;
            word0 = scratch0;
            word1 = load<U32>(value2, 0);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        textview{value1}.release();
        clientmem::popframe(value1, 64);
        goto done98;
    }
    abortapp();
    __builtin_trap();
done98:;
    scratch0 = load<U32>(scratch4, 336);
    word1 = scratch0;
    if (value7 == word1) {
        scratch0 = scratch4 + 320u;
        word0 = load<U32>(scratch4, 320) + 16u;
        goto done116;
    }
    if (!scratch0) goto done81;
    word0 = load<U32>(scratch0, 0) + 20u;
done116:;
    value1 = word0;
    word0 = scratch0;
    word1 = load<U32>(value1, 0);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done81:;
    if (S32(load<S8>(value8, 11)) >= 0) goto done44;
    freeblock(load<U32>(value8, 0));
    goto done44;
branch46:;
    if (!(load<U32>((scratch0 ? clientmem::worldbase : 0u), 1352u))) goto done44;
    store<U64>(5442232u, 0, 0ull);
    store<U64>(5442240u, 0, 0ull);
done44:;
    if (load<U8>(5775561u, 0)) {
        value1 = U32(load<U8>(5775560u, 0));
        goto done118;
    }
    store<U32>(scratch4, 128, 0u);
    scratch0 = browserint(4626125u, 303300u, (scratch4 + 128u));
    store<U8>(5775561u, 0, 1u);
    value1 = scratch0 != 0u;
    store<U8>(5775560u, 0, value1);
done118:;
    if (!(value1 & 255u)) goto done122;
    store<U32>(scratch4, 112, 0u);
    if (!(browserint(4626617u, 303300u, (scratch4 + 112u)))) goto done122;
    value1 = load<U32>(6568176u, 0);
    word0 = value1;
    if (!word0) {
        value2 = 0u;
        sdlerror(399562u, 0u);
        word0 = 0u;
        goto done123;
    }
    word0 = load<U32>(6245128u, 0);
    scratch0 = load<U32>(word0, 4);
    if (scratch0) {
        if (load<U32>(scratch0, 0) == (value1 + 388u)) goto done125;
    }
    value2 = 0u;
    sdlerror(365336u, 0u);
    word0 = 0u;
    goto done123;
done125:;
    value2 = load<U32>(scratch0, 28);
    word0 = load<U32>(scratch0, 24);
done123:;
    scratch0 = word0;
repeat127:;
    if (!(indirect1924((scratch4 + 320u)))) goto done121;
    value1 = load<U32>(scratch4, 320);
    switch ((value1 - 1024u)) {
        case 0: goto done131;
        case 1: goto done130;
        case 2: goto done130;
        default: goto done132;
    }
done132:;
    if (!((value1 - 1792u) < 3u)) {
        if (value1 != 256u) goto done128;
        goto done120;
    done131:;
        value1 = load<U32>(scratch4, 348);
        store<U32>(scratch4, 348, load<U32>(scratch4, 352));
        store<U32>(scratch4, 352, (0u - value1));
        value1 = load<U32>(scratch4, 340);
        word1 = load<U32>(scratch4, 344) * scratch0;
        store<U32>(scratch4, 340, sdiv<S32>(word1, value2));
        store<U32>(scratch4, 344, (sdiv<S32>(((scratch0 - value1) * value2), scratch0)));
        goto done128;
    done130:;
        value1 = load<U32>(scratch4, 340);
        word1 = load<U32>(scratch4, 344) * scratch0;
        store<U32>(scratch4, 340, sdiv<S32>(word1, value2));
        store<U32>(scratch4, 344, (sdiv<S32>(((scratch0 - value1) * value2), scratch0)));
        goto done128;
    }
    value18 = load<F32>(scratch4, 344);
    store<F32>(scratch4, 344, load<F32>(scratch4, 348));
    value19 = load<F32>(scratch4, 352);
    store<F32>(scratch4, 352, load<F32>(scratch4, 356));
    store<F32>(scratch4, 348, (1.0f - value18));
    store<F32>(scratch4, 356, (-value19));
done128:;
    value1 = scratch4 + 320u;
    browserhooks1932(value1);
    browserhooks1927(value1);
    goto repeat127;
done122:;
repeat133:;
    if (!(indirect1924((scratch4 + 320u)))) goto done121;
    if (load<U32>(scratch4, 320) == 256u) goto done120;
    scratch0 = scratch4 + 320u;
    browserhooks1932(scratch0);
    browserhooks1927(scratch0);
    goto repeat133;
done121:;
    store<U32>(5438104u, 0, (load<U32>(5438104u, 0) + 1u));
    store<U32>(5440144u, 0, 0u);
    value2 = load<U32>(6245128u, 0);
    scratch0 = load<U32>(value2, 8);
    word0 = scratch0;
    if (!word0) {
        value1 = load<U32>(6568176u, 0);
        word0 = value1;
        if (!word0) {
            sdlerror(399562u, 0u);
            goto done136;
        }
        scratch0 = load<U32>(value2, 4);
        if (scratch0) {
            if (load<U32>(scratch0, 0) == (value1 + 388u)) goto done138;
        }
        sdlerror(365336u, 0u);
        goto done136;
    done138:;
        value2 = load<U32>(value1, 212);
        if (value2) {
            word0 = value1;
            word1 = scratch0;
            word2 = scratch4 + 520u;
            word3 = scratch4 + 320u;
            word4 = value2;
            reinterpret_cast<void(*)(U32, U32, U32, U32)>(word4)(word0, word1, word2, word3);
            goto done136;
        }
        store<U32>(scratch4, 520, load<U32>(scratch0, 24));
        store<U32>(scratch4, 320, load<U32>(scratch0, 28));
    done136:;
        store<U32>(scratch4, 524, load<U32>(scratch4, 320));
        goto done134;
    }
    word0 = scratch4;
    if (load<U32>(scratch0, 228) == 4294967295u) {
        store<U32>(scratch4, 520, 0u);
        word1 = 0u;
        goto done141;
    }
    store<U32>(scratch4, 520, load<U32>(scratch0, 220));
    word1 = load<U32>(scratch0, 224);
done141:;
    store<U32>(word0, 524, word1);
done134:;
    value8 = 0u;
    if (load<U8>(5774513u, 0)) {
        store<F64>(5440160u, 0, clockms());
    }
    scratch0 = load<U32>(5438088u, 0);
    word0 = scratch0;
    if (!word0) goto done144;
    if (!load<U8>(scratch0, 445)) goto done144;
    value1 = load<U32>(5438104u, 0);
    word0 = value1 == load<U32>(scratch0, 448);
    if (!U32(word0 & U32(U32(load<U8>(scratch0, 436)) != 0u))) {
        if (!load<U8>(5775025u, 0)) goto done144;
    }
    store<U8>(scratch0, 441, 0u);
    store<U32>(scratch0, 448, value1);
    store<U32>(scratch0, 624, 0u);
    store<U16>(scratch0, 439, 0u);
    store<U8>(scratch0, 437, 0u);
    freeblock(load<U32>(scratch0, 520));
    store<U64>(scratch0, 512, 0ull);
    store<U32>(scratch0, 520, 0u);
    value8 = load<U32>(5438088u, 0);
    store<U8>(value8, 442, 1u);
    if (load<U8>(5774513u, 0)) {
        store<U16>(value8, 436, 257u);
    }
    if (load<U8>(5774514u, 0)) {
        store<U8>(value8, 441, 1u);
    }
    if (!load<U8>(5775025u, 0)) goto done144;
    if (!load<U8>(value8, 436)) goto done144;
    store<U8>(value8, 440, 1u);
    store<U8>(value8, 436, 0u);
done144:;
    store<U32>(5438092u, 0, 0u);
    scratch0 = load<U32>(5438124u, 0);
    if (scratch0) {
        value5 = load<U32>(5438132u, 0);
        scratch0 = value5 + (scratch0 << 2);
        do {
            scratch0 = scratch0 - 4u;
            value1 = load<U32>(scratch0, 0);
            word0 = value1;
            if (word0 == value8) goto done150;
            value2 = load<U32>(5438104u, 0);
            store<U8>(value1, 441, 0u);
            store<U32>(value1, 448, value2);
            store<U32>(value1, 624, 0u);
            store<U16>(value1, 439, 0u);
            store<U8>(value1, 437, 0u);
            freeblock(load<U32>(value1, 520));
            store<U64>(value1, 512, 0ull);
            store<U32>(value1, 520, 0u);
            if (value8) goto done152;
            value3 = value1 + 416u;
            value18 = F32(S32(load<U32>(5773980u, 0)));
            value19 = F32(S32(load<U32>(5773976u, 0)));
            if (!load<U8>(value1, 424)) {
                owners471((scratch4 + 320u), (value1 + 8u), 0u);
                if (!load<U8>(value1, 424)) goto done154;
                value2 = load<U32>(value3, 0);
                word0 = value2;
                if (!word0) goto done154;
                value7 = load<U32>(value2, 0);
                store<U32>(value2, 0, (value7 - 1u));
                if (value7 != 1u) goto done154;
                indirect371((value2 + 4u));
                freeblock(value2);
            done154:;
                value2 = load<U32>(scratch4, 320);
                store<U32>(scratch4, 320, 0u);
                store<U32>(value1, 416, value2);
                value2 = U32(load<U16>(scratch4, 324));
                store<U8>(value1, 424, 1u);
                store<U16>(value1, 420, value2);
            }
            store<F32>(scratch4, 324, value18);
            store<F32>(scratch4, 320, value19);
            store<U64>(scratch4, 104, load<U64>(scratch4, 320));
            if (!(browserhooks949(value3, (scratch4 + 104u)))) goto done152;
            store<U8>(value1, 442, 1u);
            if (load<U8>(5774513u, 0)) {
                store<U16>(value1, 436, 257u);
            }
            if (load<U8>(5774514u, 0)) {
                store<U8>(value1, 441, 1u);
            }
            value8 = value1;
            if (!load<U8>(5775025u, 0)) goto done151;
            if (!load<U8>(value1, 436)) goto done151;
            store<U8>(value1, 440, 1u);
            store<U8>(value1, 436, 0u);
            goto done151;
        done152:;
            store<U8>(value1, 436, 0u);
            store<U8>(value1, 442, 0u);
        done151:;
            if (load<U8>(5774001u, 0)) goto done150;
            store<U16>(value1, 436, 0u);
        done150:;
            if (load<U32>(5438092u, 0)) goto done157;
            word1 = load<U32>(value1, 0);
            word1 = load<U32>(word1, 20);
            if (!reinterpret_cast<U32(*)(U32)>(word1)(value1)) goto done157;
            value3 = value1 + 416u;
            value18 = F32(S32(load<U32>(5773980u, 0)));
            value19 = F32(S32(load<U32>(5773976u, 0)));
            if (!load<U8>(value1, 424)) {
                owners471((scratch4 + 320u), (value1 + 8u), 0u);
                if (!load<U8>(value1, 424)) goto done159;
                value2 = load<U32>(value3, 0);
                word0 = value2;
                if (!word0) goto done159;
                value7 = load<U32>(value2, 0);
                store<U32>(value2, 0, (value7 - 1u));
                if (value7 != 1u) goto done159;
                indirect371((value2 + 4u));
                freeblock(value2);
            done159:;
                value2 = load<U32>(scratch4, 320);
                store<U32>(scratch4, 320, 0u);
                store<U32>(value1, 416, value2);
                value2 = U32(load<U16>(scratch4, 324));
                store<U8>(value1, 424, 1u);
                store<U16>(value1, 420, value2);
            }
            store<F32>(scratch4, 324, value18);
            store<F32>(scratch4, 320, value19);
            store<U64>(scratch4, 96, load<U64>(scratch4, 320));
            if (!(browserhooks949(value3, (scratch4 + 96u)))) goto done157;
            store<U32>(5438092u, 0, value1);
        done157:;
        } while (scratch0 != value5);
    }
    scratch0 = load<U32>(5438160u, 0);
    word0 = scratch0;
    if (!word0) goto done160;
    value1 = load<U32>(5438168u, 0);
    value2 = value1 ? value1 : 5438176u;
    value1 = value2;
    word0 = value1;
    value3 = scratch0 * 48u;
    value5 = value3 - 48u;
    value7 = (udiv(value5, 48u) + 1u) & 7u;
    if (value7) {
        scratch0 = 0u;
        value1 = value2;
        do {
            store<U8>(value1, 24, 0u);
            store<U64>(value1, 16, load<U64>(value1, 8));
            value1 = value1 + 48u;
            ++scratch0;
            word0 = scratch0;
        } while (word0 != value7);
    }
    if (value5 < 336u) goto done160;
    scratch0 = value2 + value3;
    do {
        store<U8>(value1, 24, 0u);
        store<U64>(value1, 16, load<U64>(value1, 8));
        store<U8>(value1, 72, 0u);
        store<U8>(value1, 120, 0u);
        store<U8>(value1, 168, 0u);
        store<U8>(value1, 216, 0u);
        store<U8>(value1, 264, 0u);
        store<U64>((value1 + 64u), 0u, load<U64>(value1, 56));
        store<U64>(value1, 112, load<U64>(value1, 104));
        store<U64>(value1, 160, load<U64>(value1, 152));
        store<U64>(value1, 208, load<U64>(value1, 200));
        store<U64>(value1, 256, load<U64>(value1, 248));
        value15 = load<U64>(value1, 296);
        store<U8>(value1, 312, 0u);
        store<U64>(value1, 304, value15);
        store<U8>(value1, 360, 0u);
        store<U64>(value1, 352, load<U64>(value1, 344));
        value1 = value1 + 384u;
        word0 = value1;
    } while (word0 != scratch0);
done160:;
    scratch0 = load<U32>(5438148u, 0);
    if (!scratch0) goto branch164;
    value5 = load<U32>(5438156u, 0);
    value12 = value5 + (scratch0 * 56u);
repeat165:;
    switch ((load<U32>(value5, 0) - 1792u)) {
        case 0: goto done169;
        case 1: goto done168;
        case 2: goto done167;
        default: goto done166;
    }
done169:;
    value6 = load<U32>(scratch4, 524);
    value18 = load<F32>(value5, 28);
    scratch9 = load<U32>(scratch4, 520);
    value19 = load<F32>(value5, 24);
    value15 = load<U64>(value5, 16);
    value26 = clockms();
    scratch0 = load<U32>(5440148u, 0);
    word0 = scratch0;
    value2 = load<U32>(5440144u, 0);
    value3 = value2 + 1u;
    word1 = value3;
    if (word0 >= word1) {
        scratch0 = load<U32>(5440152u, 0);
        goto done170;
    }
    scratch0 = scratch0 ? (scratch0 << 1) : 8u;
    do {
        value1 = scratch0;
        scratch0 = value1 << 1;
    } while (value1 < value3);
    value7 = load<U32>(5440152u, 0);
    scratch0 = allocblock((value1 << 3));
    copydest = copymemory(scratch0, value7, (value2 << 3));
    freeblock(value7);
    store<U32>(5440152u, 0, copydest);
    store<U32>(5440148u, 0, value1);
done170:;
    store<U64>((scratch0 + (value2 << 3)), 0u, value15);
    store<U32>(5440144u, 0, value3);
    scratch0 = load<U32>(5438124u, 0);
    word0 = scratch0;
    if (!word0) goto done176;
    value18 = value18 * F32(S32(value6));
    value19 = value19 * F32(S32(scratch9));
    value13 = load<U32>(5438132u, 0);
    scratch9 = value13 + (scratch0 << 2);
    value7 = 0u;
    do {
        scratch9 = scratch9 - 4u;
        scratch0 = load<U32>(scratch9, 0);
        value2 = scratch0 + 416u;
        if (!load<U8>(scratch0, 424)) {
            owners471((scratch4 + 320u), (scratch0 + 8u), 0u);
            if (!load<U8>(scratch0, 424)) goto done180;
            value1 = load<U32>(value2, 0);
            word0 = value1;
            if (!word0) goto done180;
            value3 = load<U32>(value1, 0);
            store<U32>(value1, 0, (value3 - 1u));
            if (value3 != 1u) goto done180;
            indirect371((value1 + 4u));
            freeblock(value1);
        done180:;
            value1 = load<U32>(scratch4, 320);
            store<U32>(scratch4, 320, 0u);
            store<U32>(scratch0, 416, value1);
            value1 = U32(load<U16>(scratch4, 324));
            store<U8>(scratch0, 424, 1u);
            store<U16>(scratch0, 420, value1);
        }
        store<F32>(scratch4, 324, value18);
        store<F32>(scratch4, 320, value19);
        store<U64>(scratch4, 80, load<U64>(scratch4, 320));
        if (browserhooks949(value2, (scratch4 + 80u))) {
            value6 = 0u;
            word1 = load<U32>(scratch0, 0);
            word1 = load<U32>(word1, 16);
            if (!(!reinterpret_cast<U32(*)(U32)>(word1)(scratch0))) {
                word0 = load<U32>(scratch0, 572);
                value6 = load<U32>(scratch0, 576);
                value1 = value6 ? word0 : 5u;
                word0 = value1;
                value10 = load<U32>(scratch0, 568);
                value11 = value10 + 1u;
                word1 = value11;
                if (word0 < word1) {
                    do {
                        value2 = value1;
                        value1 = value2 << 1;
                        word0 = value1;
                    } while (word0 < value11);
                    value14 = scratch0 + 584u;
                    value3 = value6 ? value6 : value14;
                    value6 = allocblock((value2 << 4));
                    value2 = copymemory(value6, value3, (value10 << 3));
                    if (value3 != value14) {
                        freeblock(value3);
                    }
                    store<U32>(scratch0, 576, value2);
                    store<U32>(scratch0, 572, value1);
                }
                store<U64>(((value10 << 3) + (value6 ? value6 : (scratch0 + 584u))), 0u, value15);
                store<U32>(scratch0, 568, value11);
                value6 = scratch0;
            }
            if (!value7) {
                word0 = load<U32>(scratch0, 460);
                value7 = load<U32>(scratch0, 464);
                value1 = value7 ? word0 : 5u;
                word0 = value1;
                value10 = load<U32>(scratch0, 456);
                value11 = value10 + 1u;
                word1 = value11;
                if (word0 < word1) {
                    do {
                        value2 = value1;
                        value1 = value2 << 1;
                        word0 = value1;
                    } while (word0 < value11);
                    value14 = scratch0 + 472u;
                    value3 = value7 ? value7 : value14;
                    value7 = allocblock((value2 << 4));
                    value2 = copymemory(value7, value3, (value10 << 3));
                    if (value3 != value14) {
                        freeblock(value3);
                    }
                    store<U32>(scratch0, 464, value2);
                    store<U32>(scratch0, 460, value1);
                }
                store<U64>(((value10 << 3) + (value7 ? value7 : (scratch0 + 472u))), 0u, value15);
                store<U32>(scratch0, 456, value11);
                value7 = scratch0;
            }
            if (value6) goto done177;
        }
    } while (scratch9 != value13);
    value6 = 0u;
    if (!value7) goto done176;
done177:;
    word0 = load<U32>(5438164u, 0);
    value3 = load<U32>(5438168u, 0);
    value1 = value3 ? word0 : 32u;
    word0 = value1;
    scratch9 = load<U32>(5438160u, 0);
    value10 = scratch9 + 1u;
    word1 = value10;
    if (word0 < word1) {
        do {
            scratch0 = value1;
            value1 = scratch0 << 1;
            word0 = value1;
        } while (word0 < value10);
        value2 = value3 ? value3 : 5438176u;
        value3 = allocblock((scratch0 * 96u));
        scratch0 = copymemory(value3, value2, (scratch9 * 48u));
        if (value2 != 5438176u) {
            freeblock(value2);
        }
        store<U32>(5438168u, 0, scratch0);
        store<U32>(5438164u, 0, value1);
    }
    scratch0 = (scratch9 * 48u) + (value3 ? value3 : 5438176u);
    store<F64>(scratch0, 40, value26);
    store<U32>(scratch0, 32, value6);
    store<U32>(scratch0, 28, value7);
    store<U8>(scratch0, 24, 1u);
    store<F32>(scratch0, 20, value18);
    store<F32>(scratch0, 16, value19);
    store<F32>(scratch0, 12, value18);
    store<F32>(scratch0, 8, value19);
    store<U64>(scratch0, 0, value15);
    store<U32>(5438160u, 0, value10);
    if (!value7) goto done176;
    word1 = load<U32>(value7, 0);
    word1 = load<U32>(word1, 24);
    value1 = reinterpret_cast<U32(*)(U32)>(word1)(value7);
    scratch0 = load<U32>(5438096u, 0);
    if (value1) {
        if (scratch0 == value7) goto done166;
        word1 = load<U32>(value7, 0);
        word1 = load<U32>(word1, 24);
        if (!reinterpret_cast<U32(*)(U32)>(word1)(value7)) goto done166;
        scratch0 = load<U32>(5438096u, 0);
        word0 = scratch0;
        if (!word0) goto done173;
        word1 = load<U32>(scratch0, 0);
        word1 = load<U32>(word1, 12);
        if (reinterpret_cast<U32(*)(U32)>(word1)(scratch0)) goto done175;
        goto done174;
    }
    if (!scratch0) goto done166;
    value7 = 0u;
    word1 = load<U32>(scratch0, 0);
    word1 = load<U32>(word1, 12);
    if (reinterpret_cast<U32(*)(U32)>(word1)(scratch0)) goto done175;
    goto done174;
done176:;
    scratch0 = load<U32>(5438096u, 0);
    word0 = scratch0;
    if (!word0) goto done166;
    value7 = 0u;
    word1 = load<U32>(scratch0, 0);
    word1 = load<U32>(word1, 12);
    if (!reinterpret_cast<U32(*)(U32)>(word1)(scratch0)) goto done174;
done175:;
    browserhooks569(load<U32>(5438096u, 0));
done174:;
    store<U8>(load<U32>(5438096u, 0), 438u, 0u);
done173:;
    store<U32>(5438096u, 0, value7);
    goto done166;
done168:;
    scratch0 = load<U32>(5438160u, 0);
    word0 = scratch0;
    if (!word0) goto done166;
    value1 = load<U32>(5438168u, 0);
    value1 = value1 ? value1 : 5438176u;
    scratch0 = value1 + (scratch0 * 48u);
    value15 = load<U64>(value5, 16);
    do {
        if (!(value15 != load<U64>(value1, 0))) goto branch195;
        value1 = value1 + 48u;
        word0 = value1;
    } while (word0 != scratch0);
    goto done166;
branch195:;
    value18 = load<F32>(value5, 24);
    scratch0 = load<U32>(scratch4, 520);
    real1 = load<F32>(value5, 28);
    value19 = real1 * F32(S32(load<U32>(scratch4, 524)));
    store<F32>(value1, 12, value19);
    value18 = value18 * F32(S32(scratch0));
    store<F32>(value1, 8, value18);
    value2 = load<U32>(value1, 28);
    word0 = value2;
    if (!word0) goto done196;
    value3 = load<U32>(value2, 456);
    word0 = value3;
    if (!word0) goto done196;
    scratch0 = load<U32>(value2, 464);
    scratch0 = scratch0 ? scratch0 : (value2 + 472u);
    value3 = scratch0 + (value3 << 3);
    value15 = load<U64>(value5, 16);
    do {
        if (value15 == load<U64>(scratch0, 0)) {
            value7 = value2 + 416u;
            if (!load<U8>(value2, 424)) {
                owners471((scratch4 + 320u), (value2 + 8u), 0u);
                if (!load<U8>(value2, 424)) goto done200;
                value3 = load<U32>(value7, 0);
                word0 = value3;
                if (!word0) goto done200;
                value6 = load<U32>(value3, 0);
                store<U32>(value3, 0, (value6 - 1u));
                if (value6 != 1u) goto done200;
                indirect371((value3 + 4u));
                freeblock(value3);
            done200:;
                value3 = load<U32>(scratch4, 320);
                store<U32>(scratch4, 320, 0u);
                store<U32>(value2, 416, value3);
                value3 = U32(load<U16>(scratch4, 324));
                store<U8>(value2, 424, 1u);
                store<U16>(value2, 420, value3);
            }
            store<F32>(scratch4, 324, value19);
            store<F32>(scratch4, 320, value18);
            store<U64>(scratch4, 88, load<U64>(scratch4, 320));
            if (browserhooks949(value7, (scratch4 + 88u))) {
                value6 = load<U32>(value1, 28);
                word0 = load<U32>(value6, 516);
                value7 = load<U32>(value6, 520);
                value2 = value7 ? word0 : 5u;
                word0 = value2;
                value10 = load<U32>(value6, 512);
                value11 = value10 + 1u;
                word1 = value11;
                if (word0 < word1) {
                    do {
                        value3 = value2;
                        value2 = value3 << 1;
                        word0 = value2;
                    } while (word0 < value11);
                    value13 = value6 + 528u;
                    scratch9 = value7 ? value7 : value13;
                    value7 = allocblock((value3 << 4));
                    value3 = copymemory(value7, scratch9, (value10 << 3));
                    if (scratch9 != value13) {
                        freeblock(scratch9);
                    }
                    store<U32>(value6, 520, value3);
                    store<U32>(value6, 516, value2);
                }
                store<U64>(((value10 << 3) + (value7 ? value7 : (value6 + 528u))), 0u, load<U64>(scratch0, 0));
                store<U32>(value6, 512, value11);
            }
            value3 = scratch0 + 8u;
            word0 = value3;
            value2 = load<U32>(value1, 28);
            value7 = load<U32>(value2, 464);
            word1 = value7 ? value7 : (value2 + 472u);
            value7 = load<U32>(value2, 456);
            value6 = word1 + (value7 << 3);
            word1 = value6;
            if (word0 != word1) {
                word0 = buffers447(scratch0, value3, (((value6 - scratch0) - 8u) & 4294967288u));
            }
            store<U32>(value2, 456, (value7 - 1u));
            goto done196;
        }
        scratch0 = scratch0 + 8u;
        word0 = scratch0;
    } while (word0 != value3);
done196:;
    value2 = load<U32>(value1, 32);
    word0 = value2;
    if (!word0) goto done206;
    value7 = load<U32>(value2, 568);
    word0 = value7;
    if (!word0) goto done206;
    scratch0 = load<U32>(value2, 576);
    scratch0 = scratch0 ? scratch0 : (value2 + 584u);
    value3 = scratch0 + (value7 << 3);
    value15 = load<U64>(value5, 16);
    do {
        if (value15 == load<U64>(scratch0, 0)) {
            value6 = scratch0 + 8u;
            word1 = value6;
            if (value3 != word1) {
                word0 = buffers447(scratch0, value6, (((value3 - scratch0) - 8u) & 4294967288u));
            }
            store<U32>(value2, 568, (value7 - 1u));
            goto done206;
        }
        scratch0 = scratch0 + 8u;
        word0 = scratch0;
    } while (word0 != value3);
done206:;
    word0 = 5438160u;
    scratch0 = load<U32>(5438168u, 0);
    scratch0 = scratch0 ? scratch0 : 5438176u;
    value1 = scratch0 + ((sdiv<S32>((value1 - scratch0), 48u)) * 48u);
    value2 = value1 + 48u;
    word1 = value2;
    value3 = load<U32>(5438160u, 0);
    scratch0 = scratch0 + (value3 * 48u);
    word2 = scratch0;
    if (word1 != word2) {
        scratch0 = (scratch0 - value1) - 96u;
        word3 = (scratch0 - urem(scratch0, 48u)) + 48u;
        word1 = buffers447(value1, value2, word3);
        word1 = load<U32>(5438160u, 0);
        goto done210;
    }
    word1 = value3;
done210:;
    store<U32>(word0, 0, (word1 - 1u));
    goto done166;
done167:;
    scratch0 = load<U32>(5438160u, 0);
    word0 = scratch0;
    if (!word0) goto done166;
    value1 = load<U32>(5438168u, 0);
    value1 = value1 ? value1 : 5438176u;
    scratch0 = value1 + (scratch0 * 48u);
    value15 = load<U64>(value5, 16);
    do {
        if (!(value15 != load<U64>(value1, 0))) goto branch212;
        value1 = value1 + 48u;
        word0 = value1;
    } while (word0 != scratch0);
    goto done166;
branch212:;
    value18 = load<F32>(value5, 24);
    scratch0 = load<U32>(scratch4, 520);
    real1 = load<F32>(value5, 28);
    store<F32>(value1, 12, (real1 * F32(S32(load<U32>(scratch4, 524)))));
    store<F32>(value1, 8, (value18 * F32(S32(scratch0))));
done166:;
    value5 = value5 + 56u;
    word0 = value5;
    if (word0 != value12) goto repeat165;
branch164:;
    store<U32>(5438148u, 0, 0u);
    scratch0 = load<U32>(5438124u, 0);
    if (scratch0) {
        value3 = load<U32>(5438132u, 0);
        value7 = value3 + (scratch0 << 2);
        scratch0 = load<U32>(5438168u, 0);
        value2 = scratch0 ? scratch0 : 5438176u;
        value6 = value2 + (load<U32>(5438160u, 0) * 48u);
        do {
            value5 = load<U32>(value3, 0);
            word0 = value5;
            if (load<U32>(word0, 568) >= 2u) {
                scratch0 = load<U32>(value5, 576);
                scratch0 = scratch0 ? scratch0 : (value5 + 584u);
                value15 = load<U64>(scratch0, 0);
                value1 = value2;
                do {
                    if (load<U64>(value1, 0) == value15) goto done216;
                    value1 = value1 + 48u;
                    word0 = value1;
                } while (word0 != value6);
                value1 = 0u;
            done216:;
                value15 = load<U64>(scratch0, 8);
                wide0 = value15;
                scratch0 = value2;
                word1 = scratch0;
                if (wide0 != load<U64>(word1, 0)) {
                    do {
                        value16 = load<U64>(scratch0, 48);
                        scratch0 = scratch0 + 48u;
                    } while (value15 != value16);
                }
                real1 = load<F32>(value5, 624);
                decimal2 = F64(load<F32>(value1, 8));
                value26 = decimal2 - F64(load<F32>(scratch0, 8));
                decimal2 = value26 * value26;
                decimal3 = F64(load<F32>(value1, 12));
                value26 = decimal3 - F64(load<F32>(scratch0, 12));
                real2 = F32((__builtin_sqrt((decimal2 + (value26 * value26)))));
                decimal3 = F64(load<F32>(value1, 16));
                value26 = decimal3 - F64(load<F32>(scratch0, 16));
                decimal3 = value26 * value26;
                decimal4 = F64(load<F32>(value1, 20));
                value26 = decimal4 - F64(load<F32>(scratch0, 20));
                store<F32>(value5, 624, (real1 + (real2 - (F32((__builtin_sqrt((decimal3 + (value26 * value26)))))))));
            }
            value3 = value3 + 4u;
            word0 = value3;
        } while (word0 != value7);
    }
    if (!value8) {
        store<U32>(5438116u, 0, 1u);
        if (load<U32>(5438112u, 0)) goto done220;
        if (load<U32>(5438108u, 0) == 1u) goto done220;
        store<U32>(5438108u, 0, 1u);
        word0 = 4620506u;
        goto done221;
    }
    word1 = load<U32>(value8, 0);
    word1 = load<U32>(word1, 12);
    if (!(!reinterpret_cast<U32(*)(U32)>(word1)(value8))) {
        store<U32>(5438116u, 0, 3u);
        if (load<U32>(5438112u, 0)) goto done220;
        if (load<U32>(5438108u, 0) == 3u) goto done220;
        store<U32>(5438108u, 0, 3u);
        word0 = 4620634u;
        goto done221;
    }
    word4 = load<U32>(value8, 0);
    word4 = load<U32>(word4, 8);
    value1 = reinterpret_cast<U32(*)(U32)>(word4)(value8);
    scratch0 = value1 ? 2u : 1u;
    store<U32>(5438116u, 0, scratch0);
    if (load<U32>(5438112u, 0)) goto done220;
    if (load<U32>(5438108u, 0) == scratch0) goto done220;
    store<U32>(5438108u, 0, scratch0);
    word0 = value1 ? 4620570u : 4620506u;
done221:;
    scratch0 = word0;
    store<U32>(scratch4, 64, 0u);
    word0 = browserint(scratch0, 303300u, (scratch4 + 64u));
done220:;
    if (!load<U8>(5774553u, 0)) goto done224;
    scratch0 = load<U32>(5438096u, 0);
    word0 = scratch0;
    if (!word0) goto done224;
    word1 = load<U32>(scratch0, 0);
    word1 = load<U32>(word1, 12);
    if (!(!reinterpret_cast<U32(*)(U32)>(word1)(scratch0))) {
        browserhooks569(load<U32>(5438096u, 0));
    }
    store<U8>(load<U32>(5438096u, 0), 438u, 0u);
    store<U32>(5438096u, 0, 0u);
done224:;
    if (load<U8>(5775561u, 0)) {
        value1 = U32(load<U8>(5775560u, 0));
        goto done226;
    }
    store<U32>(scratch4, 48, 0u);
    scratch0 = browserint(4626125u, 303300u, (scratch4 + 48u));
    store<U8>(5775561u, 0, 1u);
    value1 = scratch0 != 0u;
    store<U8>(5775560u, 0, value1);
done226:;
    if ((value1 & 255u)) goto done233;
    word0 = !load<U8>(5775536u, 0);
    word0 = word0 & U32(S32(load<U32>(6568132u, 0)) <= 0);
    if (!U32(word0 | U32(U32(load<U8>(5775537u, 0)) != 0u))) goto done233;
    if (!load<U8>(5774513u, 0)) goto done233;
    if (value8) {
        word1 = load<U32>(value8, 0);
        word1 = load<U32>(word1, 24);
        value1 = reinterpret_cast<U32(*)(U32)>(word1)(value8);
        scratch0 = load<U32>(5438096u, 0);
        if (value1) {
            value1 = value8;
            word1 = value1;
            if (scratch0 == word1) goto done232;
            word1 = load<U32>(value8, 0);
            word1 = load<U32>(word1, 24);
            if (!reinterpret_cast<U32(*)(U32)>(word1)(value8)) goto done233;
            scratch0 = load<U32>(5438096u, 0);
            if (scratch0) {
                word1 = load<U32>(scratch0, 0);
                word1 = load<U32>(word1, 12);
                if (!(!reinterpret_cast<U32(*)(U32)>(word1)(scratch0))) {
                    browserhooks569(load<U32>(5438096u, 0));
                }
                store<U8>(load<U32>(5438096u, 0), 438u, 0u);
            }
            store<U32>(5438096u, 0, value8);
            goto done232;
        }
        if (!scratch0) goto done229;
        word1 = load<U32>(scratch0, 0);
        word1 = load<U32>(word1, 12);
        if (!reinterpret_cast<U32(*)(U32)>(word1)(scratch0)) goto done230;
        goto done231;
    }
    scratch0 = load<U32>(5438096u, 0);
    word0 = scratch0;
    if (!word0) goto done229;
    word1 = load<U32>(scratch0, 0);
    word1 = load<U32>(word1, 12);
    if (reinterpret_cast<U32(*)(U32)>(word1)(scratch0)) goto done231;
    goto done230;
done233:;
    value1 = load<U32>(5438096u, 0);
    word0 = value1;
    if (!word0) goto done229;
done232:;
    word0 = load<U32>(value1, 448);
    if (word0 != load<U32>(5438104u, 0)) {
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 12);
        if (reinterpret_cast<U32(*)(U32)>(word1)(value1)) goto done231;
        goto done230;
    }
    if (load<U8>(5774552u, 0)) goto done240;
    if (load<U8>(5774670u, 0)) goto done240;
    if (!(!load<U8>(5774600u, 0))) {
    done240:;
        store<U16>(value1, 438, 257u);
    }
    if (load<U8>(5774040u, 0)) goto done241;
    if (load<U8>(5774158u, 0)) goto done241;
    if (load<U8>(5774088u, 0)) goto done241;
    store<U8>(value1, 438, 0u);
done241:;
    word1 = load<U32>(value1, 0);
    word1 = load<U32>(word1, 12);
    if (!reinterpret_cast<U32(*)(U32)>(word1)(value1)) goto done229;
    scratch0 = load<U32>(5438096u, 0);
    word0 = scratch0;
    if (!word0) goto done229;
    if (load<U32>(5438100u, 0) == scratch0) goto done228;
    store<U32>(5438100u, 0, scratch0);
    strings752(771u, 1u);
    strings752(770u, 1u);
    value2 = load<U32>(6568176u, 0);
    word0 = value2;
    if (!word0) goto done242;
    value1 = load<U32>(value2, 380);
    word0 = value1;
    if (!word0) goto done243;
    do {
        if (!(!(U32(load<U8>(value1, 49)) & 2u))) goto branch246;
        value1 = load<U32>(value1, 172);
    } while (value1);
    goto done244;
branch246:;
    value3 = load<U32>(value2, 312);
    word0 = value3;
    if (!word0) goto done243;
    word0 = value2;
    word1 = value1;
    word2 = value3;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    value2 = load<U32>(6568176u, 0);
done244:;
    if (!value2) goto done242;
done243:;
    value1 = load<U32>(value2, 288);
    word0 = value1;
    if (!word0) goto done242;
    word0 = value2;
    word1 = value1;
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done242:;
    if (load<U8>(scratch0, 424)) {
        value1 = load<U32>(scratch0, 416);
        goto done247;
    }
    owners471((scratch4 + 320u), (scratch0 + 8u), 0u);
    if (load<U8>(scratch0, 424)) {
        value1 = load<U32>(scratch0, 416);
        word0 = value1;
        if (!word0) goto done250;
        value2 = load<U32>(value1, 0);
        store<U32>(value1, 0, (value2 - 1u));
        if (value2 != 1u) goto done250;
        indirect371((value1 + 4u));
        freeblock(value1);
    done250:;
        store<U8>(scratch0, 424, 0u);
    }
    value1 = load<U32>(scratch4, 320);
    store<U32>(scratch4, 320, 0u);
    store<U32>(scratch0, 416, value1);
    value2 = U32(load<U16>(scratch4, 324));
    store<U8>(scratch0, 424, 1u);
    store<U16>(scratch0, 420, value2);
done247:;
    recordwriters940((scratch4 + 320u), value1);
    value18 = load<F32>(scratch4, 324);
    value20 = load<F32>(scratch4, 332);
    value19 = load<F32>(scratch4, 320);
    value22 = load<F32>(scratch4, 328);
    scratch0 = 0u;
    value2 = load<U32>(6568176u, 0);
    word0 = value2;
    if (!word0) {
        sdlerror(399562u, 0u);
        word0 = 0u;
        goto done251;
    }
    word0 = load<U32>(6245128u, 0);
    value1 = load<U32>(word0, 4);
    if (value1) {
        if (load<U32>(value1, 0) == (value2 + 388u)) goto done253;
    }
    sdlerror(365336u, 0u);
    word0 = 0u;
    goto done251;
done253:;
    scratch0 = load<U32>(value1, 28);
    word0 = load<U32>(value1, 24);
done251:;
    value5 = word0;
    value3 = load<U32>(6245128u, 0);
    value1 = load<U32>(value3, 8);
    word0 = value1;
    if (!word0) {
        value2 = load<U32>(6568176u, 0);
        word0 = value2;
        if (!word0) {
            sdlerror(399562u, 0u);
            goto done257;
        }
        value1 = load<U32>(value3, 4);
        if (value1) {
            if (load<U32>(value1, 0) == (value2 + 388u)) goto done259;
        }
        sdlerror(365336u, 0u);
        goto done257;
    done259:;
        value3 = load<U32>(value2, 212);
        if (value3) {
            word0 = value2;
            word1 = value1;
            word2 = scratch4 + 304u;
            word3 = scratch4 + 320u;
            word4 = value3;
            reinterpret_cast<void(*)(U32, U32, U32, U32)>(word4)(word0, word1, word2, word3);
            goto done257;
        }
        store<U32>(scratch4, 304, load<U32>(value1, 24));
        store<U32>(scratch4, 320, load<U32>(value1, 28));
    done257:;
        value1 = load<U32>(scratch4, 320);
        store<U32>(scratch4, 308, value1);
        value3 = load<U32>(scratch4, 304);
        goto done255;
    }
    word0 = scratch4;
    if (load<U32>(value1, 228) == 4294967295u) {
        value3 = 0u;
        store<U32>(scratch4, 304, 0u);
        word1 = 0u;
        goto done262;
    }
    value3 = load<U32>(value1, 220);
    store<U32>(scratch4, 304, value3);
    word1 = load<U32>(value1, 224);
done262:;
    value1 = word1;
    store<U32>(word0, 308, word1);
done255:;
    value20 = value20 - value18;
    word0 = scratch4;
    real1 = value19;
    value21 = viewscale(value3, value1) * 20.0f;
    real2 = value21;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value21);
        goto done265;
    }
    word2 = 2147483648u;
done265:;
    value1 = word2;
    value21 = F32(S32(word2));
    value23 = F32(S32(value5));
    value24 = F32(S32(load<U32>(scratch4, 304)));
    value25 = ((real1 - value21) * value23) / value24;
    real1 = value25;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value25);
        goto done264;
    }
    word1 = 2147483648u;
done264:;
    store<U32>(word0, 320, word1);
    value19 = value22 - value19;
    word0 = scratch4;
    real1 = value18 - value21;
    value18 = F32(S32(scratch0));
    value22 = F32(S32(load<U32>(scratch4, 308)));
    value21 = (real1 * value18) / value22;
    real1 = value21;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value21);
        goto done268;
    }
    word1 = 2147483648u;
done268:;
    store<U32>(word0, 324, word1);
    word0 = scratch4;
    real1 = value20;
    value20 = F32(S32((value1 << 1)));
    value18 = ((real1 + value20) * value18) / value22;
    real1 = value18;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value18);
        goto done270;
    }
    word1 = 2147483648u;
done270:;
    store<U32>(word0, 332, word1);
    word0 = scratch4;
    value18 = ((value19 + value20) * value23) / value24;
    real1 = value18;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value18);
        goto done272;
    }
    word1 = 2147483648u;
done272:;
    store<U32>(word0, 328, word1);
    scratch0 = load<U32>(6568176u, 0);
    word0 = scratch0;
    if (!word0) goto done228;
    value1 = load<U32>(scratch0, 296);
    word0 = value1;
    if (!word0) goto done228;
    word0 = scratch0;
    word1 = scratch4 + 320u;
    word2 = value1;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    goto done228;
done231:;
    browserhooks569(load<U32>(5438096u, 0));
done230:;
    store<U8>(load<U32>(5438096u, 0), 438u, 0u);
    store<U32>(5438096u, 0, 0u);
done229:;
    scratch0 = load<U32>(5438100u, 0);
    word0 = scratch0;
    if (!word0) goto done228;
    browserhooks569(scratch0);
    store<U32>(5438100u, 0, 0u);
    scratch0 = load<U32>(6568176u, 0);
    word0 = scratch0;
    if (!word0) goto done274;
    value1 = load<U32>(scratch0, 292);
    if (value1) {
        word0 = scratch0;
        word1 = value1;
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        scratch0 = load<U32>(6568176u, 0);
        word0 = scratch0;
        if (!word0) goto done274;
    }
    value1 = load<U32>(scratch0, 380);
    word0 = value1;
    if (!word0) goto done274;
    do {
        if (!(!(U32(load<U8>(value1, 49)) & 2u))) goto branch277;
        value1 = load<U32>(value1, 172);
    } while (value1);
    goto done274;
branch277:;
    value2 = load<U32>(scratch0, 316);
    word0 = value2;
    if (!word0) goto done274;
    word0 = scratch0;
    word1 = value1;
    word2 = value2;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
done274:;
    strings752(771u, 0u);
    strings752(770u, 0u);
    scratch0 = load<U32>(6568176u, 0);
    word0 = scratch0;
    if (!word0) goto done228;
    value1 = load<U32>(scratch0, 296);
    word0 = value1;
    if (!word0) goto done228;
    word0 = scratch0;
    word1 = 0u;
    word2 = value1;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
done228:;
    store<U32>(5438088u, 0, value8);
    word0 = 5438121u;
    if (!value8) {
        value1 = 0u;
        word1 = 0u;
        goto done278;
    }
    value1 = U32(load<U8>(value8, 443));
    word1 = U32(load<U8>(value8, 444)) != 0u;
done278:;
    store<U8>(word0, 0, word1);
    store<U8>(5438120u, 0, value1);
    store<U32>(scratch4, 340, 0u);
    store<U32>(scratch4, 332, 0u);
    store<U64>(scratch4, 324, 0ull);
    store<U32>(scratch4, 320, 4432048u);
    value1 = load<U32>(5438144u, 0);
    value2 = 8u;
    scratch0 = load<U32>(5438136u, 0);
    word0 = scratch0;
    if (word0 != 7u) {
        value2 = scratch0 + (U32((sdiv<S64>((U64(scratch0) - 1ull), 7ull))));
        word0 = value2;
        if (!word0) goto done280;
    }
    rehashwordset((scratch4 + 320u), (4294967295u >> (U32(__builtin_clzg(value2, 32)) & 31)));
done280:;
    if (!scratch0) goto branch282;
    value13 = value1 + (scratch0 << 2);
    value5 = load<U32>(scratch4, 324);
    value3 = load<U32>(scratch4, 320);
    scratch0 = load<U32>(scratch4, 332);
repeat283:;
    value6 = load<U32>(value1, 0);
    value2 = value6 * 1540483477u;
    value2 = (((value2 >> 24) ^ value2) * 1540483477u) ^ 1866966612u;
    value2 = ((value2 >> 13) ^ value2) * 1540483477u;
    value15 = (U64(((value2 >> 15) ^ value2))) * 3432918353ull;
    value15 = (value15 >> (32ull & 63)) ^ value15;
    value17 = (value15 & 127ull) * 72340172838076673ull;
    value7 = U32(value15);
    value2 = value7 >> 7;
    value8 = 0u;
repeat286:;
    value2 = scratch0 & value2;
    value16 = load<U64>((value3 + value2), 0u);
    value15 = value16 ^ value17;
    value15 = ((value15 ^ 18446744073709551615ull) & (value15 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value15)) {
        do {
            scratch9 = ((U32(U64(__builtin_ctzg(value15, 64))) >> 3) + value2) & scratch0;
            word1 = scratch9;
            if ((load<U32>((value5 + (word1 << 2)), 0u)) == value6) goto done287;
            value15 = (value15 - 1ull) & value15;
            wide0 = value15;
        } while (wide0 != 0ull);
    }
    word0 = ((value16 & ((value16 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (!(word0)) {
        value8 = value8 + 8u;
        value2 = value8 + value2;
        goto repeat286;
    done287:;
        if (scratch9 != 4294967295u) goto done284;
    }
    value2 = 0u;
    scratch9 = clientmem::pushframe(16);
    value3 = scratch4 + 320u;
    value5 = load<U32>(value3, 0);
    value8 = load<U32>(value3, 12);
    scratch0 = value8 & (value7 >> 7);
    value15 = load<U64>((value5 + scratch0), 0u);
    value15 = (value15 & ((value15 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value15) {
        do {
            value2 = value2 + 8u;
            scratch0 = (value2 + scratch0) & value8;
            value15 = load<U64>((value5 + scratch0), 0u);
            value15 = (value15 & ((value15 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide0 = value15;
        } while (!wide0);
    }
    scratch0 = ((U32(U64(__builtin_ctzg(value15, 64))) >> 3) + scratch0) & value8;
    value2 = load<U32>(value3, 20);
    if (value2) goto done292;
    value2 = 0u;
    if (U32(load<U8>((scratch0 + value5), 0u)) == 254u) goto done292;
    scratch0 = load<U32>(value3, 12);
    word0 = scratch0;
    if (!word0) {
        rehashwordset(value3, 1u);
        goto done293;
    }
    word0 = load<U32>(value3, 8);
    if (word0 <= U32(U32(scratch0 == 7u) ? 3u : ((scratch0 - (scratch0 >> 3)) >> 1))) {
        value2 = load<U32>(value3, 0);
        value8 = load<U32>(value3, 12);
        value5 = value2 + value8;
        value6 = value5 + 1u;
        word0 = value6;
        if (word0 == value2) goto done296;
        scratch0 = value2;
        value10 = value8 - 7u;
        value11 = ((value10 >> 3) + 1u) & 3u;
        if (value11) {
            value8 = 0u;
            do {
                value15 = load<U64>(scratch0, 0) & 9259542123273814144ull;
                store<U64>(scratch0, 0, (((value15 >> (7ull & 63)) + (value15 ^ 18446744073709551615ull)) & 18374403900871474942ull));
                scratch0 = scratch0 + 8u;
                ++value8;
                word0 = value8;
            } while (word0 != value11);
        }
        if (value10 < 24u) goto done296;
        do {
            value15 = load<U64>(scratch0, 0) & 9259542123273814144ull;
            store<U64>(scratch0, 0, (((value15 >> (7ull & 63)) + (value15 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value15 = load<U64>(scratch0, 8) & 9259542123273814144ull;
            store<U64>(scratch0, 8, (((value15 >> (7ull & 63)) + (value15 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value15 = load<U64>(scratch0, 16) & 9259542123273814144ull;
            store<U64>(scratch0, 16, (((value15 >> (7ull & 63)) + (value15 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value15 = load<U64>(scratch0, 24) & 9259542123273814144ull;
            store<U64>(scratch0, 24, (((value15 >> (7ull & 63)) + (value15 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            scratch0 = scratch0 + 32u;
            word0 = scratch0;
        } while (word0 != value6);
    done296:;
        value15 = load<U64>(value2, 0);
        store<U8>(value5, 0, 255u);
        store<U64>(value5, 1, value15);
        word0 = value3;
        value6 = load<U32>(value3, 12);
        if (value6) {
            value5 = 0u;
            do {
                value10 = load<U32>(value3, 0);
                value14 = value10 + value5;
                word1 = value14;
                if (U32(load<U8>(word1, 0)) != 254u) goto done302;
                value11 = value5 << 2;
                word1 = value11 + load<U32>(value3, 4);
                scratch0 = load<U32>(word1, 0) * 1540483477u;
                scratch0 = (((scratch0 >> 24) ^ scratch0) * 1540483477u) ^ 1866966612u;
                scratch0 = ((scratch0 >> 13) ^ scratch0) * 1540483477u;
                value15 = (U64(((scratch0 >> 15) ^ scratch0))) * 3432918353ull;
                value12 = U32(((value15 >> (32ull & 63)) ^ value15));
                value2 = (value12 >> 7) & value6;
                scratch0 = value2;
                word1 = scratch0;
                value15 = load<U64>((value2 + value10), 0u);
                value15 = (value15 & ((value15 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                if (!value15) {
                    value8 = 0u;
                    scratch0 = value2;
                    do {
                        value8 = value8 + 8u;
                        scratch0 = (value8 + scratch0) & value6;
                        value15 = load<U64>((value10 + scratch0), 0u);
                        value15 = (value15 & ((value15 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                        wide1 = value15;
                    } while (!wide1);
                }
                scratch0 = ((U32(U64(__builtin_ctzg(value15, 64))) >> 3) + scratch0) & value6;
                word1 = scratch0;
                if ((((word1 - value2) ^ (value5 - value2)) & value6) <= 7u) {
                    scratch0 = value12 & 127u;
                    store<U8>(value14, 0, scratch0);
                    word1 = load<U32>(value3, 0);
                    value2 = load<U32>(value3, 12);
                    store<U8>((word1 + ((value2 & (value5 - 8u)) + (value2 & 7u))), 1u, scratch0);
                    goto done302;
                }
                value2 = scratch0 + value10;
                value8 = U32(load<U8>(value2, 0));
                word1 = value2;
                value2 = value12 & 127u;
                store<U8>(word1, 0, value2);
                word1 = load<U32>(value3, 0);
                value6 = load<U32>(value3, 12);
                store<U8>((word1 + ((value6 & (scratch0 - 8u)) + (value6 & 7u))), 1u, value2);
                value2 = load<U32>(value3, 4);
                if (value8 == 128u) {
                    store<U32>((value2 + (scratch0 << 2)), 0u, (load<U32>((value2 + value11), 0u)));
                    store<U8>((load<U32>(value3, 0) + value5), 0u, 128u);
                    word1 = load<U32>(value3, 0);
                    scratch0 = load<U32>(value3, 12);
                    store<U8>((word1 + ((scratch0 & (value5 - 8u)) + (scratch0 & 7u))), 1u, 128u);
                    goto done302;
                }
                value8 = value2 + value11;
                value6 = load<U32>(value8, 0);
                scratch0 = scratch0 << 2;
                store<U32>(value8, 0, (load<U32>((value2 + scratch0), 0u)));
                store<U32>((load<U32>(value3, 4) + scratch0), 0u, value6);
                --value5;
            done302:;
                ++value5;
                word1 = value5;
                value6 = load<U32>(value3, 12);
                word2 = value6;
            } while (word1 != word2);
            word1 = U32(value5 == 7u) ? 6u : (value5 - (value5 >> 3));
            goto done300;
        }
        word1 = 0u;
    done300:;
        store<U32>(word0, 20, (word1 - load<U32>(value3, 8)));
        goto done293;
    }
    rehashwordset(value3, ((scratch0 << 1) | 1u));
done293:;
    value5 = load<U32>(value3, 0);
    probehashslot((scratch9 + 8u), value5, load<U32>(value3, 12), value7);
    scratch0 = load<U32>(scratch9, 8);
    value2 = load<U32>(value3, 20);
done292:;
    store<U32>(value3, 8, (load<U32>(value3, 8) + 1u));
    store<U32>(value3, 20, U32(value2 - U32(U32(load<U8>((scratch0 + value5), 0u)) == 128u)));
    clientmem::popframe(scratch9, 16);
    value2 = scratch0;
    value5 = load<U32>(scratch4, 324);
    store<U32>((value5 + (value2 << 2)), 0u, load<U32>(value1, 0));
    value3 = load<U32>(scratch4, 320);
    value8 = value7 & 127u;
    store<U8>((value2 + value3), 0u, value8);
    scratch0 = load<U32>(scratch4, 332);
    store<U8>((value3 + ((scratch0 & (value2 - 8u)) + (scratch0 & 7u))), 1u, value8);
done284:;
    value1 = value1 + 4u;
    word0 = value1;
    if (word0 != value13) goto repeat283;
branch282:;
    scratch0 = load<U32>(5438124u, 0);
    word0 = scratch0;
    if (!word0) {
        scratch0 = load<U32>(scratch4, 324);
        value5 = load<U32>(scratch4, 320);
        goto done307;
    }
    value6 = load<U32>(5438132u, 0);
    value11 = value6 + (scratch0 << 2);
    value1 = load<U32>(scratch4, 332);
    value12 = value1 & 7u;
    value8 = load<U32>(scratch4, 340);
    value3 = load<U32>(scratch4, 328);
    scratch0 = load<U32>(scratch4, 324);
    value5 = load<U32>(scratch4, 320);
    do {
        value10 = load<U32>(value6, 0);
        value2 = value10 * 1540483477u;
        value2 = (((value2 >> 24) ^ value2) * 1540483477u) ^ 1866966612u;
        value2 = ((value2 >> 13) ^ value2) * 1540483477u;
        value15 = (U64(((value2 >> 15) ^ value2))) * 3432918353ull;
        value15 = (value15 >> (32ull & 63)) ^ value15;
        value17 = (value15 & 127ull) * 72340172838076673ull;
        value2 = U32(value15) >> 7;
        value7 = 0u;
    repeat311:;
        value2 = value1 & value2;
        value16 = load<U64>((value5 + value2), 0u);
        value15 = value16 ^ value17;
        value15 = ((value15 ^ 18446744073709551615ull) & (value15 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value15)) {
            do {
                scratch9 = ((U32(U64(__builtin_ctzg(value15, 64))) >> 3) + value2) & value1;
                word1 = scratch9;
                if ((load<U32>((scratch0 + (word1 << 2)), 0u)) == value10) goto done312;
                value15 = (value15 - 1ull) & value15;
                wide0 = value15;
            } while (wide0 != 0ull);
        }
        word0 = ((value16 & ((value16 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
        if (word0) goto done310;
        value7 = value7 + 8u;
        value2 = value7 + value2;
        goto repeat311;
    done312:;
        if (value1 == scratch9) goto done310;
        value10 = value5 + scratch9;
        value2 = 254u;
        value7 = 0u;
        scratch9 = (scratch9 - 8u) & value1;
        value15 = load<U64>((value5 + scratch9), 0u);
        value15 = (value15 & ((value15 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull;
        if (!value15) goto done315;
        value16 = load<U64>(value10, 0);
        value16 = (value16 & ((value16 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull;
        if (!value16) goto done315;
        word2 = U32(U64(__builtin_clzg(value15, 64))) >> 3;
        value7 = (word2 + (U32(U64(__builtin_ctzg(value16, 64))) >> 3)) < 8u;
        value2 = value7 ? 4294967168u : 4294967294u;
    done315:;
        --value3;
        store<U8>(value10, 0, value2);
        store<U8>(((scratch9 + value12) + value5), 1u, value2);
        value8 = value7 + value8;
    done310:;
        value6 = value6 + 4u;
        word0 = value6;
    } while (word0 != value11);
    store<U32>(scratch4, 340, value8);
    store<U32>(scratch4, 328, value3);
done307:;
    if (S32(load<S8>(value5, 0)) > (-2)) {
        value2 = value5;
        goto done316;
    }
    value2 = value5;
    do {
        value15 = load<U64>(value2, 0);
        wide1 = (((value15 >> (7ull & 63)) & (value15 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
        value1 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
        scratch0 = scratch0 + (value1 << 2);
        value2 = value1 + value2;
        word0 = value2;
    } while (S32(load<S8>(word0, 0)) < (-1));
done316:;
    value3 = load<U32>(scratch4, 332);
    value8 = value5 + value3;
    word0 = value8;
    if (word0 != value2) {
        do {
            value1 = load<U32>(scratch0, 0);
            word0 = value1;
            word1 = load<U32>(value1, 0);
            word1 = load<U32>(word1, 28);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            scratch0 = scratch0 + 4u;
            value1 = value2 + 1u;
            if (S32(load<S8>(value2, 1)) <= (-2)) {
                do {
                    value15 = load<U64>(value1, 0);
                    wide1 = (((value15 >> (7ull & 63)) & (value15 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
                    value2 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
                    scratch0 = scratch0 + (value2 << 2);
                    value1 = value1 + value2;
                    word0 = value1;
                } while (S32(load<S8>(word0, 0)) < (-1));
            }
            value2 = value1;
            word1 = value2;
        } while (value8 != word1);
    }
    value15 = load<U64>(5438140u, 0);
    store<U64>(5438136u, 0, load<U64>(5438124u, 0));
    scratch0 = load<U32>(5438132u, 0);
    store<U64>(5438128u, 0, value15);
    store<U32>(5438144u, 0, scratch0);
    store<U32>(5438124u, 0, 0u);
    if (value3) {
        freeblock(value5);
    }
    time_ms = clockms();
    store<U64>(scratch4, 312, load<U64>(6236056u, 0));
    store<U8>(6236056u, 0, 1u);
    value15 = load<U64>(6236048u, 0);
    store<F64>(6236048u, 0, time_ms);
    store<U64>(scratch4, 304, value15);
    if (!(U32(load<U8>(6245124u, 0)) & 1u)) {
        browserhooks588();
        store<U8>(6245124u, 0, 1u);
    }
    scratch0 = load<U32>(6245128u, 0);
    value18 = load<F32>(scratch0, 16);
    if (!load<U8>(6245088u, 0)) {
        value19 = 0.5f;
        if (value18 != 0.5f) goto done326;
        goto done325;
    }
    value19 = 1.0f;
    if (value18 == 1.0f) goto done325;
done326:;
    store<F32>(scratch0, 16, value19);
done325:;
    value3 = 0u;
    value8 = 0u;
    if (load<U8>(6245084u, 0)) {
        if (load<U8>(5775561u, 0)) {
            scratch0 = U32(load<U8>(5775560u, 0));
            goto done329;
        }
        store<U32>(scratch4, 32, 0u);
        scratch0 = browserint(4626125u, 303300u, (scratch4 + 32u));
        store<U8>(5775561u, 0, 1u);
        scratch0 = scratch0 != 0u;
        store<U8>(5775560u, 0, scratch0);
    done329:;
        word0 = 5775537u;
        word1 = 0u;
        if ((scratch0 & 255u)) goto done331;
        if (S32(load<U32>(6568132u, 0)) <= 0) {
            word1 = 1u;
            if (!load<U8>(5775536u, 0)) goto done331;
        }
        word1 = !load<U8>(6245076u, 0);
    done331:;
        store<U8>(word0, 0, word1);
        word0 = load<U32>(6245128u, 0);
        goto done328;
    }
    word0 = scratch0;
done328:;
    value7 = load<U32>(word0, 8);
    word0 = value7;
    if (load<U32>(word0, 228) != 4294967295u) {
        value8 = load<U32>(value7, 224);
        value3 = load<U32>(value7, 220);
    }
    resetcanvas(value7);
    if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
        paths451();
        store<U8>(6243840u, 0, 1u);
    }
    value6 = load<U8>(clientmem::worldactive, 0);
    value5 = value6 ? clientmem::worldbase : 0u;
    word0 = value5;
    word1 = load<U32>(value5, 0);
    word1 = load<U32>(word1, 16);
    if (!(!reinterpret_cast<U32(*)(U32)>(word1)(word0))) {
        if (load<U8>(6241089u, 0)) goto done335;
        store<U8>(6241089u, 0, 1u);
        if (load<U8>(6243808u, 0)) {
            scratch0 = load<U8>(6241376u, 0);
            word0 = scratch0;
            if (!word0) goto done338;
            value1 = 6241384u;
            if (scratch0 & 1u) {
                value1 = load<U32>(6241440u, 0);
                word0 = value1;
                if (word0 != 6241424u) {
                    if (!value1) goto done340;
                    word0 = load<U32>(value1, 0) + 20u;
                    goto done341;
                }
                value1 = 6241424u;
                word0 = load<U32>(6241424u, 0) + 16u;
            done341:;
                value2 = word0;
                word0 = value1;
                word1 = load<U32>(value2, 0);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            done340:;
                value1 = 6241456u;
            }
            if (!((scratch0 - 1u) & 536870911u)) goto done338;
            scratch9 = (scratch0 * 72u) + 6241384u;
            do {
                scratch0 = load<U32>(value1, 56);
                word0 = scratch0;
                value2 = value1 + 40u;
                word1 = value2;
                if (word0 == word1) {
                    word0 = load<U32>(value2, 0) + 16u;
                    goto done345;
                }
                if (scratch0) {
                    value2 = scratch0;
                    word0 = load<U32>(value2, 0) + 20u;
                done345:;
                    scratch0 = word0;
                    word0 = value2;
                    word1 = load<U32>(scratch0, 0);
                    reinterpret_cast<void(*)(U32)>(word1)(word0);
                }
                value2 = load<U32>(value1, 128);
                word0 = value2;
                scratch0 = value1 + 112u;
                word1 = scratch0;
                if (word0 != word1) {
                    if (!value2) goto done347;
                    word0 = load<U32>(value2, 0) + 20u;
                    goto done348;
                }
                value2 = scratch0;
                word0 = load<U32>(value2, 0) + 16u;
            done348:;
                scratch0 = word0;
                word0 = value2;
                word1 = load<U32>(scratch0, 0);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            done347:;
                value1 = value1 + 144u;
                word0 = value1;
            } while (word0 != scratch9);
        done338:;
            store<U8>(6243808u, 0, 0u);
        }
        store<U64>(6243700u, 0, 0ull);
        scratch0 = value6 ? 5440344u : 8u;
        store<U32>(6243696u, 0, scratch0);
        store<U32>(6243688u, 0, scratch0);
        store<U32>(6241368u, 0, scratch0);
        store<U8>(6241376u, 0, 0u);
        store<U16>(6243708u, 0, 0u);
        store<F64>(6243712u, 0, clockms());
        store<U64>(6243744u, 0, 0ull);
        store<U8>(6243732u, 0, 1u);
        store<U64>(6243752u, 0, 0ull);
        store<U64>(6243760u, 0, 0ull);
        store<U64>(6243768u, 0, 0ull);
        store<U64>(6243776u, 0, 0ull);
        store<U8>(6243808u, 0, 1u);
        scratch0 = load<U32>(6241368u, 0);
        store<U32>(6243736u, 0, scratch0);
        store<U32>(6243728u, 0, scratch0);
        store<U32>(6243796u, 0, scratch0);
        store<U32>(6243792u, 0, scratch0);
        store<U32>(6243788u, 0, scratch0);
        store<U16>(6243720u, 0, 0u);
        store<U8>(6243740u, 0, 0u);
        store<U32>(6243784u, 0, 0u);
        store<U32>(6243804u, 0, 0u);
        store<U8>(6243802u, 0, 0u);
        store<U16>(6243800u, 0, 0u);
        goto done335;
    }
    store<U8>(6241089u, 0, 0u);
done335:;
    word1 = load<U32>(value5, 0);
    word1 = load<U32>(word1, 16);
    value2 = reinterpret_cast<U32(*)(U32)>(word1)(value5);
    scratch0 = U32(load<U8>(6243808u, 0));
    value1 = 0u;
    if (!value2) goto done350;
    if (load<U8>((scratch0 ? 6243802u : 2434u), 0u)) goto done350;
    if ((U32(load<U8>(5455692u, 0)) & 1u)) goto done350;
    value2 = load<U32>(6241368u, 0);
    scratch9 = load<U32>(value2, 576);
    word0 = scratch9;
    if (!word0) goto done351;
    word0 = load<U32>(value2, 584);
    value10 = load<U32>(word0, 0);
    word0 = value10;
    if (!word0) goto done351;
    value1 = 1u;
    if (load<U32>(value10, 12)) goto done350;
done351:;
    value1 = 1u;
    if (load<U8>(value2, 5)) goto done350;
    value1 = 0u;
    if (!U32(load<U8>((scratch0 ? 6243800u : 2432u), 0u))) goto done350;
    if (!scratch9) goto done353;
    word0 = load<U32>(value2, 584);
    value2 = load<U32>(word0, 0);
    word0 = value2;
    if (!word0) goto done353;
    value2 = load<U32>(value2, 12);
    word0 = value2;
    if (!word0) goto done352;
    word0 = load<U32>(value2, 64);
    if (!load<U8>(word0, 12)) goto done352;
    goto done350;
done353:;
    if (!U32(load<U8>((scratch0 ? 6243801u : 2433u), 0u))) goto done350;
done352:;
    value1 = 1u;
done350:;
    store<U8>(6241088u, 0, value1);
    word0 = 6241080u;
    real1 = 0.0f;
    value18 = F32(value27);
    value29 = F64(value18);
    decimal2 = value29 / 1000.0;
    decimal3 = 1.0;
    decimal4 = (-1.0);
    if (scratch0) {
        word5 = value1;
        goto done354;
    }
    store<U64>(6243700u, 0, 0ull);
    scratch0 = value6 ? 5440344u : 8u;
    store<U32>(6243696u, 0, scratch0);
    store<U32>(6243688u, 0, scratch0);
    store<U32>(6241368u, 0, scratch0);
    store<U8>(6241376u, 0, 0u);
    store<U16>(6243708u, 0, 0u);
    store<F64>(6243712u, 0, clockms());
    store<U64>(6243744u, 0, 0ull);
    store<U8>(6243732u, 0, 1u);
    store<U64>(6243752u, 0, 0ull);
    store<U64>(6243760u, 0, 0ull);
    store<U64>(6243768u, 0, 0ull);
    store<U64>(6243776u, 0, 0ull);
    store<U8>(6243808u, 0, 1u);
    scratch0 = load<U32>(6241368u, 0);
    store<U32>(6243736u, 0, scratch0);
    store<U32>(6243728u, 0, scratch0);
    store<U32>(6243796u, 0, scratch0);
    store<U32>(6243792u, 0, scratch0);
    store<U32>(6243788u, 0, scratch0);
    store<U16>(6243720u, 0, 0u);
    store<U8>(6243740u, 0, 0u);
    store<U32>(6243784u, 0, 0u);
    store<U32>(6243804u, 0, 0u);
    store<U8>(6243802u, 0, 0u);
    store<U16>(6243800u, 0, 0u);
    word5 = load<U8>(6241088u, 0);
done354:;
    value19 = F32(((decimal2 * ((word5 & 255u) ? decimal3 : decimal4)) + F64(load<F32>(6241080u, 0))));
    real2 = __builtin_wasm_min_f32(value19, 1.0f);
    value19 = U32(value19 < 0.0f) ? real1 : real2;
    store<F32>(word0, 0, value19);
    loop::updatetransition(value29);
    loop::dispatch(value5, value7, value29, value18, value19, value3, value8);
    if (!load<U8>(5777136u, 0)) {
        store<U64>(5776964u, 0, 1065353216ull);
        store<U8>(5776952u, 0, 1u);
        store<U64>(5776944u, 0, 0ull);
        store<U64>(5776936u, 0, 4575657221408423936ull);
        store<U64>(5776928u, 0, 1065353216ull);
        store<U64>(5776920u, 0, 0ull);
        store<U64>(5776912u, 0, 4575657221408423936ull);
        store<U64>(5776904u, 0, 1065353216ull);
        store<U64>(5777016u, 0, 4575657221408423936ull);
        store<U64>(5777008u, 0, 1065353216ull);
        store<U64>(5777000u, 0, 0ull);
        store<U64>(5776992u, 0, 4575657221408423936ull);
        store<U64>(5776984u, 0, 1065353216ull);
        store<U32>(5776976u, 0, 1092616192u);
        store<U8>(5776960u, 0, 0u);
        store<U32>(5776956u, 0, 0u);
        store<U16>(5776972u, 0, 0u);
        store<U16>(5776980u, 0, 0u);
        store<U64>(5777032u, 0, 0ull);
        store<U64>(5777024u, 0, 0ull);
        store<U32>(5777088u, 0, 1167867904u);
        store<U64>(5777040u, 0, 18446744073709551615ull);
        store<U64>(5777100u, 0, 0ull);
        store<U16>(5777092u, 0, 256u);
        store<U64>(5777072u, 0, 4607182418800017408ull);
        store<U8>(5777096u, 0, 0u);
        store<U8>(5777081u, 0, 0u);
        store<U32>(5777064u, 0, 0u);
        store<U8>(5777060u, 0, 0u);
        store<U8>(5777052u, 0, 0u);
        store<U8>(5777048u, 0, 0u);
        time_ms2 = clockms();
        store<U64>(5777128u, 0, 18446744069414584321ull);
        store<U64>(5777120u, 0, 4294967296ull);
        store<F64>(5777112u, 0, time_ms2);
        store<U8>(5777136u, 0, 1u);
    }
    if (!load<U8>(5777152u, 0)) {
        store<U64>(5777140u, 0, 0ull);
        store<U32>(5777148u, 0, 0u);
        store<U8>(5777152u, 0, 1u);
    }
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done368;
    scratch9 = load<U32>(5650740u, 0);
    value2 = load<U8>(5650747u, 0);
    value3 = S32((value2 << 24)) >> (24 & 31);
    value5 = U32(S32(value3) < 0) ? scratch9 : value2;
    word0 = value5;
    word1 = load<U32>(5777144u, 0);
    scratch0 = load<U8>(5777151u, 0);
    word2 = scratch0;
    value6 = S32((scratch0 << 24)) >> (24 & 31);
    word3 = value6;
    if (word0 != U32(U32(S32(word3) < 0) ? word1 : word2)) goto done369;
    word0 = load<U32>(5777140u, 0);
    value1 = U32(U32(S32(value6) < 0) ? word0 : 5777140u);
    scratch0 = 5650736u;
    value10 = S32(value3) < 0;
    word0 = value10;
    if (!word0) {
        if (!value3) goto done368;
        do {
            word0 = load<U8>(scratch0, 0);
            if (word0 != U32(load<U8>(value1, 0))) goto done369;
            ++value1;
            ++scratch0;
            --value2;
        } while (value2);
        goto done368;
    }
    if (!value5) goto done368;
    word0 = load<U32>(5650736u, 0);
    if (!(comparebytes((value10 ? word0 : 5650736u), value1, value5))) goto done368;
done369:;
    if (S32(value6) >= 0) {
        if (S32(value3) >= 0) {
            store<U32>(5777148u, 0, load<U32>(5650744u, 0));
            store<U64>(5777140u, 0, load<U64>(5650736u, 0));
            goto done372;
        }
        word1 = load<U32>(5650736u, 0);
        word0 = assigninlinetext(5777140u, word1, scratch9);
        goto done372;
    }
    word1 = load<U32>(5650736u, 0);
    word0 = assignheaptext(5777140u, U32(U32(S32(value3) < 0) ? word1 : 5650736u), value5);
done372:;
    value2 = load<U32>(5777132u, 0);
    word0 = value2;
    if (word0 == 4294967295u) goto done365;
    scratch0 = load<U32>(5777104u, 0);
    if (scratch0) {
        store<U32>(scratch0, 196, load<U32>(5777100u, 0));
        goto done367;
    }
    if (load<U32>(clientmem::activehead, 0) != 5776904u) goto done367;
    value1 = load<U32>(5777100u, 0);
    store<U32>(clientmem::activehead, 0, value1);
    goto done366;
done368:;
    if (load<U32>(5777132u, 0) != 4294967295u) goto done364;
    goto done365;
done367:;
    value1 = load<U32>(5777100u, 0);
done366:;
    if (value1) {
        store<U32>(value1, 200, scratch0);
    }
    store<U64>(5777100u, 0, 0ull);
    releasecanvasid(value2);
    store<U32>(5777132u, 0, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done365:;
    word0 = load<U32>(5777144u, 0);
    scratch0 = load<U8>(5777151u, 0);
    word0 = !U32(U32(S32(S8(scratch0)) < 0) ? word0 : scratch0);
    if (word0) goto done363;
    newcanvas(5776904u, 43u, 1u);
    resetcanvas(5776904u);
    value16 = 0ull;
    word0 = load<U32>(5777144u, 0);
    scratch0 = load<S8>(5777151u, 0);
    word1 = scratch0;
    scratch0 = S32(scratch0) < 0;
    value6 = scratch0 ? word0 : (word1 & 255u);
    word0 = value6;
    if (!word0) {
        value15 = 0ull;
        goto done377;
    }
    value2 = value6 - 2u;
    word0 = load<U32>(5777140u, 0);
    value5 = scratch0 ? word0 : 5777140u;
    scratch9 = value5 + value6;
    scratch0 = 0u;
    value3 = 4294967295u;
    value1 = value5;
    do {
        if (U32(load<U8>(value1, 0)) == 45u) goto done379;
        --value2;
        ++value3;
        ++scratch0;
        ++value1;
        word0 = value1;
    } while (word0 != scratch9);
    value15 = 0ull;
    goto done377;
done379:;
    if (value1 == scratch9) {
        value15 = 0ull;
        goto done377;
    }
    value15 = 0ull;
    value10 = value1 - value5;
    word0 = value10;
    if (word0 == 4294967295u) goto done377;
    value11 = value10 + 1u;
    word1 = value11;
    if (value6 <= word1) goto done383;
    value1 = value5 + value11;
    do {
        if (!(U32(load<U8>(value1, 0)) != 45u)) goto branch385;
        ++value1;
        word0 = value1;
    } while (word0 != scratch9);
    goto done383;
branch385:;
    if (value1 == scratch9) goto done383;
    if (!((value1 - value5) != 4294967295u)) {
    done383:;
        value15 = load<S8>(value5, 0);
        word2 = S64(value15) > S64(96ull);
        wide0 = U64(word2 ? 4294967235ull : U64(U32(S64(value15) > S64(64ull)) ? 4294967241ull : 4294967248ull)) + value15;
        value15 = wide0 & 4294967295ull;
        if (value10 < 2u) goto done386;
        value1 = 1u;
        if (value10 != 2u) {
            value1 = value10 - 1u;
            scratch9 = value1 & 1u;
            value10 = value1 & 4294967294u;
            value12 = (value3 - 2u) & 4294967294u;
            value3 = 0u;
            value1 = 1u;
            do {
                value13 = value1 + value5;
                value16 = load<S8>(value13, 1);
                word2 = S64(value16) > S64(96ull);
                wide0 = U64(word2 ? 4294967235ull : U64(U32(S64(value16) > S64(64ull)) ? 4294967241ull : 4294967248ull)) + value16;
                wide1 = value15 * 62ull;
                value15 = load<S8>(value13, 0);
                word4 = S64(value15) > S64(96ull);
                wide2 = U64(word4 ? 4294967235ull : U64(U32(S64(value15) > S64(64ull)) ? 4294967241ull : 4294967248ull)) + value15;
                value15 = (wide0 & 4294967295ull) + ((wide1 + (wide2 & 4294967295ull)) * 62ull);
                value1 = value1 + 2u;
                value3 = value3 + 2u;
                word0 = value3;
            } while (word0 != value10);
            if (!scratch9) goto done386;
            value1 = value12 + 3u;
        }
        wide0 = value15 * 62ull;
        value15 = load<S8>((value1 + value5), 0u);
        word3 = S64(value15) > S64(96ull);
        wide1 = U64(word3 ? 4294967235ull : U64(U32(S64(value15) > S64(64ull)) ? 4294967241ull : 4294967248ull)) + value15;
        value15 = wide0 + (wide1 & 4294967295ull);
    done386:;
        value3 = value5 + value11;
        value16 = load<S8>(value3, 0);
        word2 = S64(value16) > S64(96ull);
        wide0 = U64(word2 ? 4294967235ull : U64(U32(S64(value16) > S64(64ull)) ? 4294967241ull : 4294967248ull)) + value16;
        value16 = wide0 & 4294967295ull;
        if ((value6 - value11) < 2u) goto done377;
        value1 = 1u;
        value5 = (value6 - scratch0) - 2u;
        scratch9 = value5 & 1u;
        if (scratch0 != (value6 - 3u)) {
            value5 = value5 & 4294967294u;
            value2 = (value2 - 2u) & 4294967294u;
            scratch0 = 0u;
            do {
                value6 = value1 + value3;
                value17 = load<S8>(value6, 1);
                word2 = S64(value17) > S64(96ull);
                wide0 = U64(word2 ? 4294967235ull : U64(U32(S64(value17) > S64(64ull)) ? 4294967241ull : 4294967248ull)) + value17;
                wide1 = value16 * 62ull;
                value16 = load<S8>(value6, 0);
                word4 = S64(value16) > S64(96ull);
                wide2 = U64(word4 ? 4294967235ull : U64(U32(S64(value16) > S64(64ull)) ? 4294967241ull : 4294967248ull)) + value16;
                value16 = (wide0 & 4294967295ull) + ((wide1 + (wide2 & 4294967295ull)) * 62ull);
                value1 = value1 + 2u;
                scratch0 = scratch0 + 2u;
                word0 = scratch0;
            } while (word0 != value5);
            value1 = value2 + 3u;
        }
        if (!scratch9) goto done377;
        wide0 = value16 * 62ull;
        value16 = load<S8>((value1 + value3), 0u);
        word3 = S64(value16) > S64(96ull);
        wide1 = U64(word3 ? 4294967235ull : U64(U32(S64(value16) > S64(64ull)) ? 4294967241ull : 4294967248ull)) + value16;
        value16 = wide0 + (wide1 & 4294967295ull);
        goto done377;
    }
    if (value6 < 4294967280u) {
        if (value6 >= 11u) {
            scratch0 = (value6 + 16u) & 4294967280u;
            value1 = newblock(scratch0);
            store<U32>(scratch4, 528, (scratch0 | 2147483648u));
            store<U32>(scratch4, 520, value1);
            store<U32>(scratch4, 524, value6);
            goto done395;
        }
        store<U8>(scratch4, 531, value6);
        value1 = scratch4 + 520u;
    done395:;
        store<U8>((copymemory(value1, value5, value6) + value6), 0u, 0u);
        store<U32>(scratch4, 384, 4598368u);
        store<U32>(scratch4, 320, 4598348u);
        store<U32>(scratch4, 328, 4598308u);
        store<U32>(scratch4, 324, 0u);
        value5 = scratch4 + 384u;
        scratch0 = scratch4 + 332u;
        buffers735(value5, scratch0);
        store<U32>(scratch4, 384, 4598328u);
        store<U32>(scratch4, 320, 4598288u);
        store<U64>(scratch4, 456, 18446744069414584320ull);
        store<U32>(scratch4, 328, 4598308u);
        scratch0 = recordwriters734(scratch0);
        store<U32>(scratch0, 0, 4597800u);
        store<U64>(scratch4, 372, 0ull);
        store<U64>(scratch4, 364, 0ull);
        store<U32>(scratch4, 380, 24u);
        value1 = scratch0 + 32u;
        word0 = value1;
        value2 = scratch4 + 520u;
        word1 = value2;
        if (word0 != word1) {
            if (!((U32(load<U8>(value1, 11)) & 128u) >> 7)) {
                value3 = load<U8>(value2, 11);
                word0 = value3;
                if (!((word0 & 128u) >> 7)) {
                    store<U64>(value1, 0, load<U64>(value2, 0));
                    store<U32>(value1, 8, load<U32>(value2, 8));
                    goto done398;
                }
                word1 = load<U32>(value2, 0);
                word3 = (U32(load<U8>(value2, 11)) & 128u) >> 7;
                word2 = load<U32>(value2, 4);
                word0 = assigninlinetext(value1, (word3 ? word1 : value2), (((value3 & 128u) >> 7) ? word2 : (value3 & 255u)));
                goto done398;
            }
            word1 = load<U32>(value2, 0);
            value3 = load<U8>(value2, 11);
            word1 = ((value3 & 128u) >> 7) ? word1 : value2;
            word2 = load<U32>(value2, 4);
            value2 = value3;
            word0 = assignheaptext(value1, word1, (((value2 & 128u) >> 7) ? word2 : value2));
        done398:;
        }
        store<U32>(scratch0, 44, 0u);
        value2 = load<U32>(scratch0, 48);
        word0 = value2;
        if (word0 & 8u) {
            word1 = load<U32>(value1, 0);
            word3 = (U32(load<U8>(value1, 11)) & 128u) >> 7;
            word2 = load<U32>(scratch0, 36);
            value2 = load<U8>(scratch0, 43);
            value3 = (word3 ? word1 : value1) + (((value2 & 128u) >> 7) ? word2 : value2);
            store<U32>(scratch0, 44, value3);
            value2 = textview{value1}.data();
            store<U32>(scratch0, 16, value3);
            store<U32>(scratch0, 12, value2);
            store<U32>(scratch0, 8, value2);
            word0 = load<U32>(scratch0, 48);
            goto done402;
        }
        word0 = value2;
    done402:;
        if (!(word0 & 16u)) goto done401;
        value2 = textview{scratch0, 32}.size();
        word2 = load<U32>(value1, 0);
        word4 = (U32(load<U8>(value1, 11)) & 128u) >> 7;
        store<U32>(scratch0, 44, (value2 + (word4 ? word2 : value1)));
        word0 = value1;
        word1 = textview{value1}.capacity();
        resizetext(word0, word1);
        value1 = textview{value1}.data();
        word2 = load<U32>(scratch0, 36);
        value3 = load<U8>(scratch0, 43);
        store<U32>(scratch0, 28, (value1 + (((value3 & 128u) >> 7) ? word2 : value3)));
        store<U32>(scratch0, 20, value1);
        store<U32>(scratch0, 24, value1);
        if (!(U32(load<U8>(scratch0, 48)) & 3u)) goto done401;
    repeat404:;
        if (S32(value2) < 0) {
            store<U32>(scratch0, 24, (load<U32>(scratch0, 24) + 2147483647u));
            value2 = value2 - 2147483647u;
            goto repeat404;
        }
        if (!value2) goto done401;
        store<U32>(scratch0, 24, (load<U32>(scratch0, 24) + value2));
    done401:;
        value1 = scratch4 + 320u;
        word1 = load<U32>(scratch4, 320) - 12u;
        value2 = value1 + load<U32>(word1, 0);
        store<U32>(value2, 4, ((load<U32>(value2, 4) & 4294967221u) | 8u));
        value1 = indirect1028(value1, (scratch4 + 568u));
        word0 = indirect1027((scratch4 + 560u), value1);
        if (!load<U8>(word0, 0)) goto done391;
        word1 = load<U32>(value1, 0) - 12u;
        word0 = value1 + load<U32>(word1, 0);
        value2 = load<U32>(word0, 24);
        value3 = load<U32>(value2, 12);
        word0 = value3;
        if (word0 != load<U32>(value2, 16)) {
            store<U32>(value2, 12, (value3 + 1u));
            goto done393;
        }
        word1 = load<U32>(value2, 0);
        word1 = load<U32>(word1, 40);
        if (reinterpret_cast<U32(*)(U32)>(word1)(value2) != 4294967295u) goto done393;
        word0 = 6u;
        goto done392;
    }
    abortapp();
    __builtin_trap();
done393:;
    word0 = 0u;
done392:;
    value2 = word0;
    word1 = load<U32>(value1, 0) - 12u;
    value3 = value1 + load<U32>(word1, 0);
    recordwriters897(value3, (load<U32>(value3, 16) | value2));
done391:;
    value1 = indirect1028(value1, (scratch4 + 560u));
    word0 = indirect1027((scratch4 + 552u), value1);
    if (load<U8>(word0, 0)) {
        word1 = load<U32>(value1, 0) - 12u;
        word0 = value1 + load<U32>(word1, 0);
        value2 = load<U32>(word0, 24);
        value3 = load<U32>(value2, 12);
        word0 = value3;
        if (word0 != load<U32>(value2, 16)) {
            store<U32>(value2, 12, (value3 + 1u));
            goto done409;
        }
        word1 = load<U32>(value2, 0);
        word1 = load<U32>(word1, 40);
        if (reinterpret_cast<U32(*)(U32)>(word1)(value2) != 4294967295u) goto done409;
        word0 = 6u;
        goto done408;
    done409:;
        word0 = 0u;
    done408:;
        value2 = word0;
        word1 = load<U32>(value1, 0) - 12u;
        value3 = value1 + load<U32>(word1, 0);
        recordwriters897(value3, (load<U32>(value3, 16) | value2));
    }
    value1 = indirect1028(value1, (scratch4 + 552u));
    word0 = indirect1027((scratch4 + 544u), value1);
    if (load<U8>(word0, 0)) {
        word1 = load<U32>(value1, 0) - 12u;
        word0 = value1 + load<U32>(word1, 0);
        value2 = load<U32>(word0, 24);
        value3 = load<U32>(value2, 12);
        word0 = value3;
        if (word0 != load<U32>(value2, 16)) {
            store<U32>(value2, 12, (value3 + 1u));
            goto done413;
        }
        word1 = load<U32>(value2, 0);
        word1 = load<U32>(word1, 40);
        if (reinterpret_cast<U32(*)(U32)>(word1)(value2) != 4294967295u) goto done413;
        word0 = 6u;
        goto done412;
    done413:;
        word0 = 0u;
    done412:;
        value2 = word0;
        word1 = load<U32>(value1, 0) - 12u;
        value3 = value1 + load<U32>(word1, 0);
        recordwriters897(value3, (load<U32>(value3, 16) | value2));
    }
    value1 = indirect1028(value1, (scratch4 + 544u));
    word0 = indirect1027((scratch4 + 536u), value1);
    if (load<U8>(word0, 0)) {
        word1 = load<U32>(value1, 0) - 12u;
        word0 = value1 + load<U32>(word1, 0);
        value2 = load<U32>(word0, 24);
        value3 = load<U32>(value2, 12);
        word0 = value3;
        if (word0 != load<U32>(value2, 16)) {
            store<U32>(value2, 12, (value3 + 1u));
            goto done417;
        }
        word1 = load<U32>(value2, 0);
        word1 = load<U32>(word1, 40);
        if (reinterpret_cast<U32(*)(U32)>(word1)(value2) != 4294967295u) goto done417;
        word0 = 6u;
        goto done416;
    done417:;
        word0 = 0u;
    done416:;
        value2 = word0;
        word1 = load<U32>(value1, 0) - 12u;
        value3 = value1 + load<U32>(word1, 0);
        recordwriters897(value3, (load<U32>(value3, 16) | value2));
    }
    value1 = indirect1028(value1, (scratch4 + 536u));
    word1 = load<U32>(value1, 0) - 12u;
    word0 = value1 + load<U32>(word1, 0);
    if ((load<U32>(word0, 16) & 7u) == 2u) {
        wide0 = load<U64>(scratch4, 536);
        value16 = wide0 | (load<U64>(scratch4, 544) << (48ull & 63));
        wide0 = load<U64>(scratch4, 552);
        wide1 = load<U64>(scratch4, 560) << (16ull & 63);
        value15 = wide0 | (wide1 | (load<U64>(scratch4, 568) << (32ull & 63)));
    }
    store<U32>(value1, 0, 4598288u);
    store<U32>(scratch4, 328, 4598308u);
    store<U32>(scratch4, 384, 4598328u);
    store<U32>(scratch0, 0, 4597800u);
    if (S32(load<S8>(value1, 55)) < 0) {
        freeblock(load<U32>(scratch4, 364));
    }
    word0 = indirect669(scratch0);
    actions685(value5);
    textview{scratch4, 520}.release();
done377:;
    store<U64>(scratch4, 528, value15);
    store<U64>(scratch4, 520, value16);
    value1 = 0u;
    do {
        scratch0 = scratch4 + 520u;
        value2 = scratch0 + (value1 >> 3);
        value3 = load<U8>(value2, 0);
        value5 = value1 & 7u;
        store<U8>(value2, 0, (value3 & U32(__builtin_rotateleft32(4294967294u, value5))));
        scratch9 = 1u << (value5 & 31);
        value10 = value3 & scratch9;
        value6 = 127u - value1;
        value5 = scratch0 + (value6 >> 3);
        scratch0 = load<U8>(value5, 0);
        word0 = scratch0;
        value6 = 1u << ((value6 & 7u) & 31);
        word1 = value6;
        if (word0 & word1) {
            store<U8>(value2, 0, (value3 | scratch9));
            scratch0 = U32(load<U8>(value5, 0));
        }
        store<U8>(value5, 0, (value10 ? (scratch0 | value6) : (scratch0 & (value6 ^ 4294967295u))));
        ++value1;
        word0 = value1;
    } while (word0 != 64u);
    word0 = fillmemory((scratch4 + 320u), 0u, 172u);
    value1 = 0u;
    do {
        scratch0 = (scratch4 + 320u) + ((udiv((value1 & 255u), 3u)) << 2);
        value2 = scratch4 + 520u;
        word3 = (U32(load<U8>((value2 + (value1 >> 3)), 0u)) >> ((value1 & 7u) & 31)) & 1u;
        store<U8>(scratch0, 0, (word3 ? 255u : 0u));
        value3 = value1 + 1u;
        word3 = (U32(load<U8>((value2 + (value3 >> 3)), 0u)) >> ((value3 & 7u) & 31)) & 1u;
        store<U8>(scratch0, 1, (word3 ? 255u : 0u));
        value2 = 0u;
        if (value1 <= 125u) {
            value2 = value1 + 2u;
            value2 = (U32(load<U8>(((scratch4 + 520u) + (value2 >> 3)), 0u)) >> ((value2 & 7u) & 31)) & 1u;
        }
        store<U8>(scratch0, 3, 1u);
        store<U8>(scratch0, 2, (0u - value2));
        scratch0 = U32(value1 < 125u);
        value1 = value1 + 3u;
    } while (scratch0);
    applytransform(5776904u);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    scratch9 = load<U32>(5777132u, 0);
    scratch0 = clientstate::commandcapacity::get();
    word0 = scratch0;
    value2 = clientstate::commandbytes::get();
    value3 = value2 + 1u;
    word1 = value3;
    if (word0 >= word1) {
        scratch0 = clientstate::commanddata::get();
        goto done426;
    }
    scratch0 = scratch0 ? (scratch0 << 1) : 64u;
    do {
        value1 = scratch0;
        scratch0 = value1 << 1;
    } while (value1 < value3);
    value5 = clientstate::commanddata::get();
    scratch0 = allocblock(value1);
    value6 = copymemory(scratch0, value5, value2);
    freeblock(value5);
    clientstate::commanddata::set(value6);
    clientstate::commandcapacity::set(value1);
done426:;
    store<U8>((scratch0 + value2), 0u, 51u);
    clientstate::commandbytes::set(value3);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    scratch0 = clientstate::commandcapacity::get();
    word0 = scratch0;
    value5 = value2 + 5u;
    word1 = value5;
    if (word0 >= word1) {
        scratch0 = clientstate::commanddata::get();
        goto done430;
    }
    scratch0 = scratch0 ? (scratch0 << 1) : 64u;
    do {
        value1 = scratch0;
        scratch0 = value1 << 1;
    } while (value1 < value5);
    value6 = clientstate::commanddata::get();
    scratch0 = allocblock(value1);
    copydest2 = copymemory(scratch0, value6, value3);
    freeblock(value6);
    clientstate::commanddata::set(copydest2);
    clientstate::commandcapacity::set(value1);
done430:;
    store<U32>((scratch0 + value3), 0u, scratch9);
    clientstate::commandbytes::set(value5);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    scratch0 = clientstate::commandcapacity::get();
    word0 = scratch0;
    value3 = value2 + 9u;
    word1 = value3;
    if (word0 >= word1) {
        scratch0 = clientstate::commanddata::get();
        goto done434;
    }
    scratch0 = scratch0 ? (scratch0 << 1) : 64u;
    do {
        value1 = scratch0;
        scratch0 = value1 << 1;
    } while (value1 < value3);
    value6 = clientstate::commanddata::get();
    scratch0 = allocblock(value1);
    scratch9 = copymemory(scratch0, value6, value5);
    freeblock(value6);
    clientstate::commanddata::set(scratch9);
    clientstate::commandcapacity::set(value1);
done434:;
    store<U32>((scratch0 + value5), 0u, 43u);
    clientstate::commandbytes::set(value3);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    scratch0 = clientstate::commandcapacity::get();
    word0 = scratch0;
    value5 = value2 + 13u;
    word1 = value5;
    if (word0 >= word1) {
        scratch0 = clientstate::commanddata::get();
        goto done438;
    }
    scratch0 = scratch0 ? (scratch0 << 1) : 64u;
    do {
        value1 = scratch0;
        scratch0 = value1 << 1;
    } while (value1 < value5);
    value6 = clientstate::commanddata::get();
    scratch0 = allocblock(value1);
    scratch9 = copymemory(scratch0, value6, value3);
    freeblock(value6);
    clientstate::commanddata::set(scratch9);
    clientstate::commandcapacity::set(value1);
done438:;
    store<U32>((scratch0 + value3), 0u, 1u);
    clientstate::commandbytes::set(value5);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    scratch0 = clientstate::commandcapacity::get();
    word0 = scratch0;
    value3 = value2 + 17u;
    word1 = value3;
    if (word0 >= word1) {
        scratch0 = clientstate::commanddata::get();
        goto done442;
    }
    scratch0 = scratch0 ? (scratch0 << 1) : 64u;
    do {
        value1 = scratch0;
        scratch0 = value1 << 1;
    } while (value1 < value3);
    value6 = clientstate::commanddata::get();
    scratch0 = allocblock(value1);
    scratch9 = copymemory(scratch0, value6, value5);
    freeblock(value6);
    clientstate::commanddata::set(scratch9);
    clientstate::commandcapacity::set(value1);
done442:;
    store<U32>((scratch0 + value5), 0u, 0u);
    clientstate::commandbytes::set(value3);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    scratch0 = clientstate::commandcapacity::get();
    word0 = scratch0;
    value5 = value2 + 21u;
    word1 = value5;
    if (word0 >= word1) {
        scratch0 = clientstate::commanddata::get();
        goto done446;
    }
    scratch0 = scratch0 ? (scratch0 << 1) : 64u;
    do {
        value1 = scratch0;
        scratch0 = value1 << 1;
    } while (value1 < value5);
    value6 = clientstate::commanddata::get();
    scratch0 = allocblock(value1);
    scratch9 = copymemory(scratch0, value6, value3);
    freeblock(value6);
    clientstate::commanddata::set(scratch9);
    clientstate::commandcapacity::set(value1);
done446:;
    store<U32>((scratch0 + value3), 0u, 0u);
    clientstate::commandbytes::set(value5);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    scratch0 = clientstate::commandcapacity::get();
    word0 = scratch0;
    value2 = value2 + 193u;
    word1 = value2;
    if (word0 >= word1) {
        scratch0 = clientstate::commanddata::get();
        goto done450;
    }
    scratch0 = scratch0 ? (scratch0 << 1) : 64u;
    do {
        value1 = scratch0;
        scratch0 = value1 << 1;
    } while (value1 < value2);
    value3 = clientstate::commanddata::get();
    scratch0 = allocblock(value1);
    value6 = copymemory(scratch0, value3, value5);
    freeblock(value3);
    clientstate::commanddata::set(value6);
    clientstate::commandcapacity::set(value1);
done450:;
    word0 = copymemory((scratch0 + value5), (scratch4 + 320u), 172u);
    clientstate::commandbytes::set(value2);
    if (load<U32>(5777132u, 0) == 4294967295u) goto done363;
done364:;
    savecanvas(load<U32>(value7, 228));
    scratch0 = copymemory(((scratch4 + 320u) | 4u), value7, 184u);
    setsmoothing(load<U32>(value7, 228), 0u);
    if (U32(load<U8>(value7, 177)) != 9u) {
        store<U8>(value7, 177, 9u);
        setcomposite(load<U32>(value7, 228), 9u);
    }
    if (load<U32>(5777132u, 0) == 4294967295u) goto done454;
    applytransform(value7);
    word0 = load<U32>(value7, 228);
    drawscaledcanvas(word0, load<U32>(5777132u, 0), 10.0f, 0.0f, 86.0f, 2.0f);
    store<F64>(5777112u, 0, clockms());
    if (load<U32>(5777132u, 0) == 4294967295u) goto done454;
    applytransform(value7);
    word0 = load<U32>(value7, 228);
    drawscaledcanvas(word0, load<U32>(5777132u, 0), 10.0f, (F32(S32((value8 - 1u)))), 86.0f, 2.0f);
    store<F64>(5777112u, 0, clockms());
done454:;
    if (load<U8>(value7, 177)) {
        store<U8>(value7, 177, 0u);
        setcomposite(load<U32>(value7, 228), 0u);
    }
    setsmoothing(load<U32>(value7, 228), 1u);
    scratch0 = copymemory(value7, scratch0, 178u);
    beginpath(load<U32>(scratch0, 228));
    restorecanvas(load<U32>(scratch0, 228));
done363:;
    store<U64>(6236048u, 0, load<U64>(scratch4, 304));
    store<U8>(6236056u, 0, U32(load<U8>(scratch4, 312)));
    store<U64>(5773992u, 0, 0ull);
    word0 = fillmemory(5774512u, 0u, 1024u);
    if (load<U8>(5775561u, 0)) {
        value1 = U32(load<U8>(5775560u, 0));
        goto done456;
    }
    store<U32>(scratch4, 16, 0u);
    scratch0 = browserint(4626125u, 303300u, (scratch4 + 16u));
    store<U8>(5775561u, 0, 1u);
    value1 = scratch0 != 0u;
    store<U8>(5775560u, 0, value1);
done456:;
    if (!(value1 & 255u)) goto done458;
    if (load<U8>(5774001u, 0)) goto done458;
    store<U64>(5773976u, 0, 18446739783037221912ull);
done458:;
    store<U64>(5773984u, 0, 0ull);
    scratch0 = load<U32>(clientmem::activehead, 0);
    if (scratch0) {
        do {
            value1 = scratch0;
            scratch0 = load<U32>(value1, 196);
            value18 = load<F32>(value1, 184);
            if (!U32(value18 >= 0.0f)) goto done461;
            if (!U32(F64(value18) < (value28 - load<F64>(value1, 208)))) goto done461;
            value3 = load<U32>(value1, 228);
            word0 = value3;
            if (word0 == 4294967295u) goto done461;
            value2 = load<U32>(value1, 200);
            if (value2) {
                store<U32>(value2, 196, scratch0);
                word0 = load<U32>(value1, 196);
                goto done462;
            }
            word0 = scratch0;
            if (load<U32>(clientmem::activehead, 0) != value1) goto done462;
            store<U32>(clientmem::activehead, 0, scratch0);
            word0 = scratch0;
        done462:;
            value5 = word0;
            if (!(!word0)) {
                store<U32>(value5, 200, value2);
            }
            store<U64>(value1, 196, 0ull);
            releasecanvasid(value3);
            store<U32>(value1, 228, 4294967295u);
            store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
        done461:;
        } while (scratch0);
    }
    scratch0 = load<U32>(6245128u, 0);
    value1 = load<U32>(scratch0, 0);
    word0 = value1;
    if (word0 == 2u) {
        if (!load<U8>(scratch0, 12)) goto done465;
        store<U8>(scratch0, 12, 0u);
        browsercall41(1u);
        browsercall14(0u);
        word0 = load<U32>(scratch0, 0);
        goto done466;
    }
    word0 = value1;
done466:;
    if (word0 != 1u) goto done465;
    value2 = load<U32>(6568176u, 0);
    word0 = value2;
    if (!word0) {
        sdlerror(399562u, 0u);
        goto done465;
    }
    scratch0 = load<U32>(scratch0, 4);
    if (scratch0) {
        if (load<U32>(scratch0, 0) == (value2 + 388u)) goto done468;
    }
    sdlerror(365336u, 0u);
    goto done465;
done468:;
    if (!(U32(load<U8>(scratch0, 48)) & 2u)) {
        sdlerror(365351u, 0u);
        goto done465;
    }
    value3 = 0u;
    value1 = load<U32>(6567996u, 0);
    word0 = value1;
    if (!word0) goto done471;
    value5 = load<U32>(value2, 784);
    do {
        if (!load<U32>(value1, 0)) goto branch473;
        value1 = load<U32>(value1, 8);
    } while (value1);
    goto done471;
branch473:;
    if (!value5) goto done471;
    value1 = load<U32>(value1, 4);
    word0 = value1;
    if (!word0) goto done471;
    if (load<U32>(value1, 0) < value5) goto done471;
    value3 = load<U32>((((value5 << 3) + value1) - 4u), 0u);
done471:;
    if (scratch0 != value3) {
        sdlerror(370378u, 0u);
        goto done465;
    }
    word2 = load<U32>(value2, 224);
    word0 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, scratch0);
done465:;
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    scratch0 = clientstate::commandbytes::get();
    store<U64>(4648944u, 0, 0ull);
    value1 = clientstate::commanddata::get();
    clientstate::commanddata::set(0u);
    store<U32>(scratch4, 0, value1);
    store<U32>(scratch4, 4, scratch0);
    word0 = browserint(4625431u, 4423038u, scratch4);
    freeblock(value1);
    store<U64>(4648940u, 0, 0ull);
    value1 = clientstate::commandcapacity::get();
    word0 = value1;
    value2 = scratch0 + (scratch0 >> 4);
    word1 = value2;
    if (word0 < word1) {
        scratch0 = value1 ? (value1 << 1) : 64u;
        do {
            value1 = scratch0;
            scratch0 = value1 << 1;
        } while (value1 < value2);
        scratch0 = clientstate::commanddata::get();
        value2 = allocblock(value1);
        freeblock(scratch0);
        clientstate::commanddata::set(value2);
        clientstate::commandcapacity::set(value1);
    }
    store<F64>(loop::previousframetime, 0, value28);
    clientmem::popframe(scratch4, 576);
    return;
done120:;
    browsercall97(0u);
    __builtin_trap();
    __builtin_unreachable();
}

#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"

// 原函式 1558
void drawworldentity(U32 entity, U32 canvas, U32 state, F32 elapsed) {
    U32 value4 = 0, value5 = 0, scratch6 = 0, scratch7 = 0, scratch8 = 0, scratch9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, frame = 0, value14 = 0, value15 = 0;
    U32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    U32 value22 = 0, value23 = 0, value24 = 0, word0, word1, word2;
    U32 canvasid;
    U32 canvasid2;
    U32 canvasid3;
    U32 canvasid4;
    U32 canvasid5;
    U32 canvasid6;
    U32 word3, word4;
    F32 value25 = 0, value26 = 0, value27 = 0, value28 = 0, value29 = 0, value30 = 0;
    F32 canvasb;
    F32 canvasc;
    F32 canvasd2;
    F32 canvasb3;
    F32 canvasa3;
    F32 canvasb4;
    F32 canvasparentd;
    F32 canvasparentd2;
    F32 canvasb7;
    F32 canvasa6;
    F32 canvasd6;
    F32 canvasd7;
    F32 value31 = 0, value32 = 0, value33 = 0, value34 = 0, value35 = 0, value36 = 0;
    F32 canvasd;
    F32 canvasa;
    F32 canvasb2;
    F32 canvastranslatex;
    F32 canvasa2;
    F32 canvasc2;
    F32 canvasd3;
    F32 canvasparenttranslatex;
    F32 canvasparentb;
    F32 canvasd4;
    F32 canvasparenttranslatex2;
    F32 canvasparentb2;
    F32 canvasd5;
    F32 canvasb8;
    F32 canvasa7;
    F32 canvasb9;
    F32 value37 = 0, value38 = 0, value39 = 0, value40 = 0, value41 = 0, value42 = 0;
    F32 canvasa4;
    F32 canvasb5;
    F32 canvasparenta;
    F32 canvasparentc;
    F32 canvasa5;
    F32 canvasb6;
    F32 canvasparenta2;
    F32 canvasparentc2;
    F32 value43 = 0, real0, real1, real2, real3, real4;
    F32 canvasc3;
    F32 canvasc4;
    F32 real5;
    F64 value44 = 0, value45 = 0, value46 = 0, value48 = 0, decimal0;
    F64 time_ms;
    F64 canvasopacity;
    F64 canvasopacity2;
    F64 decimal1, decimal2;
    F64 minimum;
    F64 maximum;
    F64 minimum2;
    F64 minimum3;
    F64 maximum2;
    F64 minimum4;
    F64 minimum5;
    F64 minimum6;
    F64 minimum7;
    F64 minimum8;
    F64 minimum9;
    F64 minimum10;
    F64 minimum11;
    U64 value49 = 0, value50 = 0, wide1, wide0;
    frame = clientmem::pushframe(272);
    scratch6 = load<U32>((entity - 24936u), 0u);
    word0 = scratch6;
    if (!load<U32>(word0, 576)) goto done3;
    word0 = load<U32>(scratch6, 584);
    value5 = load<U32>(word0, 0);
    word0 = value5;
    if (!word0) goto done3;
    value4 = 1u;
    if (load<U32>(value5, 12) == state) goto done2;
    scratch7 = load<U32>(value5, 80);
    word0 = scratch7;
    if (!word0) goto done3;
    value5 = load<U32>(value5, 88);
    scratch7 = value5 + (scratch7 * 12u);
    do {
        if (load<U32>(value5, 0) == state) goto done2;
        value5 = value5 + 12u;
        word0 = value5;
    } while (word0 != scratch7);
done3:;
    value4 = 0u;
    if (!load<U32>(scratch6, 1096)) goto done2;
    word0 = load<U32>((scratch6 + 1104u), 0u);
    scratch7 = load<U32>(word0, 0);
    word0 = scratch7;
    if (!word0) goto done2;
    value5 = load<U32>(state, 68);
    word0 = value5;
    if (!word0) goto done2;
    value4 = matchescomponent(scratch7, value5);
done2:;
    value5 = load<U32>(state, 100);
    if (value5) {
        value5 = load<U16>(value5, 12);
        word0 = value5;
        if ((word0 & 254u) == 34u) {
            word1 = load<U32>(entity, 132);
            word2 = load<U32>(entity, 136);
            value4 = value4 | (recordreaders2525(word1, word2, state) ^ 1u);
        }
        value4 = U32(value4 | U32((value5 & 255u) == 68u));
    }
    value22 = entities::entityview{state}.radius();
    if (!value22) goto done8;
    value5 = recordwriters1250(value22);
    if (value4) goto done8;
    value26 = load<F32>(entity, 32) + -100.0f;
    real0 = value26;
    value25 = load<F32>(value5, 0);
    real1 = value25;
    if (real0 > (real1 + load<F32>(value5, 8))) goto done7;
    if ((value26 + (load<F32>(entity, 40) + 200.0f)) < value25) goto done7;
    value26 = load<F32>(entity, 36) + -100.0f;
    real0 = value26;
    value25 = load<F32>(value5, 4);
    real1 = value25;
    if (real0 > (real1 + load<F32>(value5, 12))) goto done7;
    if ((value26 + (load<F32>(entity, 44) + 200.0f)) < value25) goto done7;
done8:;
    savecanvas(canvasview{canvas}.id());
    value24 = copymemory((frame | 4u), canvas, 184u);
    value44 = clockms();
    value21 = entities::entityview{state}.flash();
    if (!load<U8>(value21, 24)) goto done9;
    store<F64>(value21, 32, value44);
    if (load<U8>(value21, 40)) goto done9;
    store<U8>(value21, 40, 1u);
done9:;
    value23 = entities::entityview{state}.pose();
    recordwriters2548((frame + 224u), value23);
    value45 = load<F64>(frame, 224);
    value44 = load<F64>(frame, 232);
    canvasview{canvas}.setdirty(1u);
    value29 = canvasview{canvas}.translatey();
    value26 = value29 * 0.0f;
    canvasb = canvasview{canvas}.b();
    canvasd = canvasview{canvas}.d();
    canvasview{canvas}.setd((value26 + ((canvasb * 0.0f) + canvasd)));
    value27 = canvasview{canvas}.translatex();
    value25 = value27 * 0.0f;
    canvasa = canvasview{canvas}.a();
    canvasc = canvasview{canvas}.c();
    canvasview{canvas}.setc((value25 + ((canvasa * 0.0f) + canvasc)));
    canvasview{canvas}.setb((value26 + (canvasb + (canvasd * 0.0f))));
    canvasview{canvas}.seta((value25 + (canvasa + (canvasc * 0.0f))));
    value26 = F32(value45);
    value25 = F32(value44);
    canvasview{canvas}.settranslatey((value29 + ((canvasb * value26) + (canvasd * value25))));
    canvasview{canvas}.settranslatex((value27 + ((canvasa * value26) + (canvasc * value25))));
    value44 = recordreaders994((value23 + 128u));
    canvasview{canvas}.setdirty(1u);
    value26 = canvasview{canvas}.translatey();
    canvasb2 = canvasview{canvas}.b();
    canvasd2 = canvasview{canvas}.d();
    canvasview{canvas}.settranslatey((value26 + ((canvasb2 * 0.0f) + (canvasd2 * 0.0f))));
    value25 = canvasview{canvas}.translatex();
    value29 = canvasview{canvas}.a();
    value27 = canvasview{canvas}.c();
    canvasview{canvas}.settranslatex((value25 + ((value29 * 0.0f) + (value27 * 0.0f))));
    value26 = value26 * 0.0f;
    value28 = F32(trigcosine(value44));
    value32 = F32(trigsine(value44));
    canvasview{canvas}.setd((value26 + ((canvasd2 * value28) - (canvasb2 * value32))));
    value25 = value25 * 0.0f;
    canvasview{canvas}.setc((value25 + ((value27 * value28) - (value29 * value32))));
    canvasview{canvas}.setb((value26 + ((canvasb2 * value28) + (canvasd2 * value32))));
    canvasview{canvas}.seta((value25 + ((value29 * value28) + (value27 * value32))));
    recordwriters2549(value21, canvas);
    value4 = state * 1540483477u;
    value4 = (((value4 >> 24) ^ value4) * 1540483477u) ^ 1866966612u;
    value4 = ((value4 >> 13) ^ value4) * 1540483477u;
    value19 = (value4 >> 15) ^ value4;
    value10 = load<U32>(entity, 116);
    word0 = value10;
    if (!word0) goto done10;
    word0 = load<U32>(entity, 112);
    word1 = (value10 - 1u) & value19;
    scratch7 = __builtin_popcountg(value10);
    word2 = scratch7;
    if (word2 <= 1u) goto done11;
    word1 = value19;
    if (value10 > value19) goto done11;
    word1 = urem(value19, value10);
done11:;
    scratch6 = word1;
    value4 = load<U32>((word0 + (word1 << 2)), 0u);
    word0 = value4;
    if (!word0) goto done10;
    value5 = load<U32>(value4, 0);
    word0 = value5;
    if (!word0) goto done10;
    if (scratch7 <= 1u) {
        scratch7 = value10 - 1u;
        do {
            value4 = load<U32>(value5, 4);
            word1 = value4;
            if (value19 != word1) {
                if ((value4 & scratch7) == scratch6) goto done15;
                goto done10;
            }
            if (load<U32>(value5, 8) == state) goto done12;
        done15:;
            value5 = load<U32>(value5, 0);
        } while (value5);
        goto done10;
    }
    do {
        value4 = load<U32>(value5, 4);
        word1 = value4;
        if (value19 != word1) {
            if (value4 >= value10) {
                word0 = urem(value4, value10);
                goto done20;
            }
            word0 = value4;
        done20:;
            if (word0 == scratch6) goto done18;
            goto done10;
        }
        if (load<U32>(value5, 8) == state) goto done12;
    done18:;
        value5 = load<U32>(value5, 0);
    } while (value5);
    goto done10;
done12:;
    value4 = value5;
    do {
        value4 = load<U32>(value4, 0);
        word0 = value4;
        if (!word0) {
            value4 = 0u;
            goto done22;
        }
    } while (load<U32>(value4, 8) == state);
done22:;
    if (value4 == value5) goto done10;
    do {
        scratch6 = load<U32>(value5, 12);
        scratch7 = load<U32>(scratch6, 80);
        if (scratch7) {
            if ((U32(load<U8>(scratch7, 13)) & 2u)) goto done25;
        }
        drawworldentity(entity, canvas, scratch6, elapsed);
    done25:;
        value5 = load<U32>(value5, 0);
        word0 = value5;
    } while (word0 != value4);
done10:;
    word0 = load<U32>(value21, 0);
    value4 = load<U32>(word0, 96);
    if (value4) {
        value10 = 1u;
        if ((U32(load<U8>(value4, 12)) & 8u)) goto done27;
    }
    value10 = 1u;
    if (U32(load<U8>(value21, 12)) == 5u) goto done27;
    value12 = load<U32>(state, 104);
    if (!value12) goto branch29;
    value5 = load<U32>(value12, 24);
    if (value5) goto done30;
    switch ((U32(load<U8>(value12, 12)) - 2u)) {
        case 0: goto done44;
        case 1: goto done42;
        case 2: goto done41;
        case 3: goto done40;
        case 4: goto done39;
        case 5: goto done38;
        case 6: goto done37;
        case 7: goto done36;
        case 8: goto done35;
        case 9: goto done34;
        case 10: goto done33;
        case 11: goto done32;
        default: goto done43;
    }
done44:;
    value5 = newblock(136u);
    store<U64>(value5, 8, 0ull);
    store<U8>(value5, 4, 2u);
    store<U32>(value5, 0, 4432908u);
    store<U64>(value5, 16, 0ull);
    value11 = value5 + 24u;
    value4 = 19780503u;
    scratch7 = 0u;
    do {
        value10 = udiv(value4, 53668u);
        scratch6 = (value4 + (value10 * 4294913628u)) * 40014u;
        value4 = value10 * 12211u;
        value4 = U32(U32(scratch6 < value4) ? 2147483563u : 0u) + (scratch6 - value4);
        store<U32>((value11 + (scratch7 << 2)), 0u, (value4 & 16777215u));
        ++scratch7;
        word0 = scratch7;
    } while (word0 != 24u);
    store<U64>(value5, 124, 0ull);
    store<U32>(value5, 120, U32(!load<U32>(value5, 116)));
    goto done31;
done43:;
    value5 = newblock(4u);
    store<U32>(value5, 0, 4557572u);
    goto done31;
done42:;
    value5 = newblock(4u);
    store<U32>(value5, 0, 4433184u);
    goto done31;
done41:;
    value5 = newblock(4u);
    store<U32>(value5, 0, 4432428u);
    goto done31;
done40:;
    value5 = newblock(8u);
    store<U32>(value5, 4, 0u);
    store<U32>(value5, 0, 4557592u);
    goto done31;
done39:;
    value5 = newblock(4u);
    store<U32>(value5, 0, 4557612u);
    goto done31;
done38:;
    value5 = newblock(136u);
    store<U64>(value5, 8, 0ull);
    store<U8>(value5, 4, 7u);
    store<U32>(value5, 0, 4432908u);
    store<U64>(value5, 16, 0ull);
    value11 = value5 + 24u;
    value4 = 19780503u;
    scratch7 = 0u;
    do {
        value10 = udiv(value4, 53668u);
        scratch6 = (value4 + (value10 * 4294913628u)) * 40014u;
        value4 = value10 * 12211u;
        value4 = U32(U32(scratch6 < value4) ? 2147483563u : 0u) + (scratch6 - value4);
        store<U32>((value11 + (scratch7 << 2)), 0u, (value4 & 16777215u));
        ++scratch7;
        word0 = scratch7;
    } while (word0 != 24u);
    store<U64>(value5, 124, 0ull);
    store<U32>(value5, 120, U32(!load<U32>(value5, 116)));
    goto done31;
done37:;
    value5 = newblock(4u);
    store<U32>(value5, 0, 4557632u);
    goto done31;
done36:;
    value5 = newblock(136u);
    store<U64>(value5, 8, 0ull);
    store<U8>(value5, 4, 9u);
    store<U32>(value5, 0, 4432908u);
    store<U64>(value5, 16, 0ull);
    value11 = value5 + 24u;
    value4 = 19780503u;
    scratch7 = 0u;
    do {
        value10 = udiv(value4, 53668u);
        scratch6 = (value4 + (value10 * 4294913628u)) * 40014u;
        value4 = value10 * 12211u;
        value4 = U32(U32(scratch6 < value4) ? 2147483563u : 0u) + (scratch6 - value4);
        store<U32>((value11 + (scratch7 << 2)), 0u, (value4 & 16777215u));
        ++scratch7;
        word0 = scratch7;
    } while (word0 != 24u);
    store<U64>(value5, 124, 0ull);
    store<U32>(value5, 120, U32(!load<U32>(value5, 116)));
    goto done31;
done35:;
    value5 = newblock(16u);
    store<U64>(value5, 8, 0ull);
    store<U32>(value5, 4, 0u);
    store<U32>(value5, 0, 4557652u);
    goto done31;
done34:;
    value5 = newblock(136u);
    store<U64>(value5, 8, 0ull);
    store<U8>(value5, 4, 11u);
    store<U32>(value5, 0, 4432908u);
    store<U64>(value5, 16, 0ull);
    value11 = value5 + 24u;
    value4 = 19780503u;
    scratch7 = 0u;
    do {
        value10 = udiv(value4, 53668u);
        scratch6 = (value4 + (value10 * 4294913628u)) * 40014u;
        value4 = value10 * 12211u;
        value4 = U32(U32(scratch6 < value4) ? 2147483563u : 0u) + (scratch6 - value4);
        store<U32>((value11 + (scratch7 << 2)), 0u, (value4 & 16777215u));
        ++scratch7;
        word0 = scratch7;
    } while (word0 != 24u);
    store<U64>(value5, 124, 0ull);
    store<U32>(value5, 120, U32(!load<U32>(value5, 116)));
    goto done31;
done33:;
    value5 = newblock(96u);
    store<U64>(value5, 40, 0ull);
    store<U64>(value5, 88, 0ull);
    store<U64>(value5, 80, 0ull);
    store<U64>(value5, 72, 0ull);
    scratch7 = value5 + 64u;
    store<U64>(scratch7, 0, 0ull);
    store<U64>(value5, 56, 0ull);
    value4 = value5 + 48u;
    store<U64>(value4, 0, 0ull);
    store<U64>(value5, 4, 0ull);
    store<U32>(value5, 0, 4557672u);
    store<U64>(value5, 12, 0ull);
    store<U32>(value5, 20, 0u);
    store<U32>(frame, 228, 633u);
    store<U32>(frame, 224, 4429056u);
    store<U32>(frame, 240, (frame + 224u));
    store<U32>(scratch7, 0, value4);
    store<U32>(value5, 40, 0u);
    store<U64>(value5, 32, 0ull);
    store<U64>(value5, 24, 4417130516512768000ull);
    store<U32>(value5, 52, 633u);
    store<U32>(value5, 48, 4429056u);
    store<F64>(value5, 72, clockms());
    store<F64>(value5, 80, clockms());
    store<F64>(value5, 88, clockms());
    goto done31;
done32:;
    value5 = newblock(4u);
    store<U32>(value5, 0, 4557692u);
done31:;
    value4 = load<U32>(value12, 24);
    store<U32>(value12, 24, value5);
    if (!value4) goto done30;
    word0 = value4;
    word1 = load<U32>(value4, 0);
    word1 = load<U32>(word1, 4);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    value5 = load<U32>(value12, 24);
done30:;
    word0 = value5;
    word1 = canvas;
    real2 = elapsed;
    word3 = state;
    word4 = load<U32>(value5, 0);
    word4 = load<U32>(word4, 8);
    reinterpret_cast<void(*)(U32, U32, F32, U32)>(word4)(word0, word1, real2, word3);
    value10 = 0u;
    goto done27;
branch29:;
    scratch7 = load<U32>(state, 72);
    if (scratch7) {
        value4 = load<U32>(scratch7, 0);
        value5 = load<U32>(value4, 84);
        value4 = load<U32>(value4, 80);
        store<U8>(frame, 252, 0u);
        store<U8>(frame, 264, 0u);
        store<U64>(frame, 244, 0ull);
        store<U8>(frame, 240, 0u);
        store<U32>(frame, 236, 16777217u);
        store<U64>(frame, 228, 0ull);
        store<U64>(frame, 256, 0ull);
        store<F32>(frame, 224, elapsed);
        composeflash((frame + 232u), value4);
        store<U8>(frame, 236, 0u);
        if (load<U8>(value5, 352)) {
            store<F32>(frame, 244, F32(load<F64>(value5, 360)));
            goto done50;
        }
        mathusers452(value5);
        value4 = U32(load<U8>(value5, 352));
        store<F32>(frame, 244, F32(load<F64>(value5, 360)));
        if (value4) goto done50;
        mathusers452(value5);
    done50:;
        store<F32>(frame, 248, F32(load<F64>(value5, 368)));
        store<U32>(frame, 228, load<U32>(scratch7, 0));
        value4 = load<U32>(scratch7, 24);
        word0 = value4;
        if (!word0) {
            value4 = U32(load<U8>(scratch7, 13));
            initpetals();
            initpetals();
            value5 = load<U32>(((value4 * 40u) + 5716288u), 0u);
            value4 = U32(load<U16>(scratch7, 13));
            store<U64>(frame, 201, 0ull);
            store<U8>(frame, 216, 0u);
            store<U32>(frame, 212, 0u);
            store<U16>(frame, 192, value4);
            store<U64>(frame, 194, 0ull);
            value4 = reinterpret_cast<U32(*)(U32)>(value5)((frame + 192u));
            value5 = load<U32>(scratch7, 24);
            store<U32>(scratch7, 24, value4);
            if (value5) {
                word0 = value5;
                word1 = load<U32>(value5, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                value4 = load<U32>(scratch7, 24);
            }
            word0 = value4;
            word1 = load<U32>(scratch7, 0);
            word2 = load<U32>(value4, 0);
            word2 = load<U32>(word2, 164);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            value4 = load<U32>(scratch7, 24);
        }
        word0 = value4;
        word1 = canvas;
        word2 = frame + 224u;
        word3 = load<U32>(value4, 0);
        word3 = load<U32>(word3, 168);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        value10 = 0u;
        goto done27;
    }
    if (S32(load<S8>(state, 58)) >= 0) goto done54;
    value12 = entities::entityview{state}.handle();
    value49 = (U64(((value12 & 32767u) ^ (value12 >> 15)))) * 3432918353ull;
    value49 = (value49 >> (32ull & 63)) ^ value49;
    value50 = (value49 & 127ull) * 72340172838076673ull;
    value5 = U32(value49) >> 7;
    value4 = entities::entityview{state}.registry();
    scratch6 = load<U32>(value4, 736);
    value11 = load<U32>(value4, 744);
    scratch7 = load<U32>(value4, 732);
    value10 = 0u;
repeat55:;
    value5 = value5 & value11;
    value49 = (load<U64>((scratch7 + value5), 0u)) ^ value50;
    value49 = ((value49 ^ 18446744073709551615ull) & (value49 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value49)) {
        do {
            value4 = scratch6 + ((((U32(U64(__builtin_ctzg(value49, 64))) >> 3) + value5) & value11) << 3);
            word0 = value4;
            if (load<U32>(word0, 0) == value12) goto done56;
            value49 = (value49 - 1ull) & value49;
            wide0 = value49;
        } while (wide0 != 0ull);
    }
    value10 = value10 + 8u;
    value5 = value10 + value5;
    goto repeat55;
done56:;
    value14 = load<U32>(value4, 4);
    word0 = value14;
    if (!word0) goto done54;
    scratch6 = clientmem::pushframe(432);
    scratch7 = load<U32>(value14, 0);
    word0 = load<U32>(scratch7, 80);
    if (!load<U8>(word0, 24)) goto done60;
    if ((U32(load<U8>(scratch7, 56)) & 1u)) goto done60;
    store<U32>(value14, 20, 1065353216u);
    value34 = 1.0f;
    goto done59;
done60:;
    value45 = F64(load<F32>(value14, 20));
    value44 = expmone((F64(elapsed) * -0.021400496636323946));
    minimum = __builtin_wasm_min_f64((-value44), 1.0);
    value44 = U32(value44 > 0.0) ? 0.0 : minimum;
    value46 = ((1.0 - value45) * value44) + value45;
    if (!U32(value44 > 0.0)) goto done61;
    if (value45 != value46) goto done61;
    value46 = nextfloat(value45, 1.0);
done61:;
    value34 = F32(value46);
    store<F32>(value14, 20, value34);
done59:;
    if (load<U8>(5442712u, 0)) {
        real0 = value34;
        goto done62;
    }
    scratch8 = clientmem::pushframe(16);
    store<U16>(scratch6, 404, 0u);
    store<U32>(scratch6, 400, 4294967295u);
    store<U16>(scratch6, 388, 0u);
    store<U64>(scratch6, 260, 274877906944ull);
    store<U8>(scratch6, 420, 0u);
    store<U8>(scratch6, 408, 0u);
    store<U64>(scratch6, 392, 4ull);
    store<U8>(scratch6, 406, 0u);
    store<U32>(scratch6, 376, (scratch6 + 312u));
    value15 = scratch6 + 300u;
    store<U32>(value15, 0, (scratch6 + 268u));
    store<U64>(scratch6, 380, 137438953472ull);
    store<U64>(scratch6, 304, 274877906944ull);
    store<U8>(scratch6, 424, 0u);
    store<U8>(scratch6, 416, 0u);
    store<U32>(scratch6, 256, scratch6);
    value18 = scratch6 + 256u;
    value16 = 10u;
repeat65:;
    store<U32>(scratch8, 4, 0u);
    value28 = F32(S32(value16));
    store<F32>(scratch8, 0, value28);
    value4 = load<U32>(scratch6, 304);
    word0 = value4;
    if (!word0) goto done67;
    word0 = (value4 + load<U32>(value15, 0)) - 1u;
    if (load<U8>(word0, 0)) goto done67;
    value4 = load<U32>(scratch6, 260);
    word0 = value4;
    if (!word0) goto done64;
    word0 = (load<U32>(value18, 0) + (value4 << 3)) - 8u;
    store<U64>(word0, 0, load<U64>(scratch8, 0));
    goto done66;
done67:;
    store<U32>(scratch6, 400, load<U32>(scratch6, 260));
    browserhooks395(value18, scratch8);
    store<U8>(scratch8, 15, 0u);
    browserhooks380(value15, (scratch8 + 15u));
    if (((U32(load<U8>(scratch6, 404)) - 1u) & 255u) <= 1u) {
        store<U8>(scratch6, 404, 0u);
    }
    store<U32>(scratch6, 392, 4u);
done66:;
    if (load<U8>(scratch6, 416)) {
        value5 = load<U32>(scratch6, 408);
        word0 = value5;
        if (!word0) goto done70;
        value4 = load<U32>(value5, 0);
        store<U32>(value5, 0, (value4 - 1u));
        if (value4 != 1u) goto done70;
        indirect371((value5 + 4u));
        freeblock(value5);
    done70:;
        store<U8>(scratch6, 416, 0u);
    }
    if (load<U8>(scratch6, 424)) {
        value4 = load<U32>(scratch6, 420);
        word0 = value4;
        if (word0 != 4294967295u) {
            releasepathid(value4);
            store<U32>(scratch6, 420, 4294967295u);
        }
        store<U8>(scratch6, 424, 0u);
    }
    value17 = 0u;
    do {
        value26 = F32(((F64(S32(value17)) * 6.283185307179586) / 13.0));
        real0 = sinef(value26) * value28;
        ++value17;
        value25 = F32(((F64(S32(value17)) * 6.283185307179586) / 13.0));
        value29 = sinef(value25) * value28;
        value32 = real0 + value29;
        value27 = value32 * 0.5f;
        real0 = cosinef(value26) * value28;
        value26 = cosinef(value25) * value28;
        value31 = real0 + value26;
        value25 = value31 * 0.5f;
        recordwriters387(scratch6);
        value4 = browserhooks421(value18, 2u);
        word0 = value4;
        real1 = value27;
        value44 = F64(value31);
        decimal2 = value44 * value44;
        value44 = F64(value32);
        value30 = F32((__builtin_sqrt((decimal2 + (value44 * value44)))));
        if (value30 < 1.1920928955078125e-07f) {
            value27 = 1.0f;
            real2 = 0.0f;
            goto done74;
        }
        value27 = value31 / value30;
        real2 = value32 / value30;
    done74:;
        store<F32>(word0, 4, (real1 - (real2 * 5.0f)));
        store<F32>(value4, 0, (value25 - (value27 * 5.0f)));
        wide1 = U64(U32(__builtin_bit_cast(U32, value26)));
        store<U64>(value4, 8, (wide1 | (U64(U32(__builtin_bit_cast(U32, value29))) << (32ull & 63))));
        store<U8>(scratch8, 0, 2u);
        browserhooks380(value15, scratch8);
        store<U32>(scratch6, 396, (load<U32>(scratch6, 396) | 2u));
        if (load<U8>(scratch6, 416)) {
            value5 = load<U32>(scratch6, 408);
            word0 = value5;
            if (!word0) goto done77;
            value4 = load<U32>(value5, 0);
            store<U32>(value5, 0, (value4 - 1u));
            if (value4 != 1u) goto done77;
            indirect371((value5 + 4u));
            freeblock(value5);
        done77:;
            store<U8>(scratch6, 416, 0u);
        }
        if (load<U8>(scratch6, 424)) {
            value20 = load<U32>(scratch6, 420);
            if (value20 != 4294967295u) {
                if (clientstate::commandpending::get()) {
                    clientstate::commandpending::set(0u);
                }
                value4 = clientstate::commandcapacity::get();
                word0 = value4;
                value11 = clientstate::commandbytes::get();
                value12 = value11 + 1u;
                word1 = value12;
                if (word0 >= word1) {
                    value4 = clientstate::commanddata::get();
                    goto done81;
                }
                value4 = value4 ? (value4 << 1) : 64u;
                do {
                    value5 = value4;
                    value4 = value5 << 1;
                } while (value5 < value12);
                value10 = clientstate::commanddata::get();
                value4 = allocblock(value5);
                scratch7 = copymemory(value4, value10, value11);
                freeblock(value10);
                clientstate::commanddata::set(scratch7);
                clientstate::commandcapacity::set(value5);
            done81:;
                store<U8>((value4 + value11), 0u, 62u);
                clientstate::commandbytes::set(value12);
                if (clientstate::commandpending::get()) {
                    clientstate::commandpending::set(0u);
                }
                value4 = clientstate::commandcapacity::get();
                word0 = value4;
                value11 = value11 + 5u;
                if (word0 >= value11) {
                    value4 = clientstate::commanddata::get();
                    goto done85;
                }
                value4 = value4 ? (value4 << 1) : 64u;
                do {
                    value5 = value4;
                    value4 = value5 << 1;
                } while (value5 < value11);
                value10 = clientstate::commanddata::get();
                value4 = allocblock(value5);
                scratch7 = copymemory(value4, value10, value12);
                freeblock(value10);
                clientstate::commanddata::set(scratch7);
                clientstate::commandcapacity::set(value5);
            done85:;
                store<U32>((value4 + value12), 0u, value20);
                clientstate::commandbytes::set(value11);
                value4 = clientstate::pathfreecapacity::get();
                word0 = value4;
                value12 = clientstate::pathfreecount::get();
                value11 = value12 + 1u;
                if (word0 >= value11) {
                    value4 = clientstate::pathfreeids::get();
                    goto done88;
                }
                value4 = value4 ? (value4 << 1) : 16u;
                do {
                    value5 = value4;
                    value4 = value5 << 1;
                } while (value5 < value11);
                value10 = clientstate::pathfreeids::get();
                value4 = allocblock((value5 << 2));
                scratch7 = copymemory(value4, value10, (value12 << 2));
                freeblock(value10);
                clientstate::pathfreeids::set(scratch7);
                clientstate::pathfreecapacity::set(value5);
            done88:;
                store<U32>((value4 + (value12 << 2)), 0u, value20);
                clientstate::pathfreecount::set(value11);
                store<U32>(scratch6, 420, 4294967295u);
            }
            store<U8>(scratch6, 424, 0u);
        }
    } while (value17 != 13u);
    value4 = load<U32>(scratch6, 304);
    word0 = value4;
    if (!word0) goto done91;
    word0 = (value4 + load<U32>(value15, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done91;
    recordwriters387(scratch6);
    store<U8>(scratch8, 0, 5u);
    browserhooks380(value15, scratch8);
done91:;
    if (load<U8>(scratch6, 416)) {
        value5 = load<U32>(scratch6, 408);
        word0 = value5;
        if (!word0) goto done93;
        value4 = load<U32>(value5, 0);
        store<U32>(value5, 0, (value4 - 1u));
        if (value4 != 1u) goto done93;
        indirect371((value5 + 4u));
        freeblock(value5);
    done93:;
        store<U8>(scratch6, 416, 0u);
    }
    if (load<U8>(scratch6, 424)) {
        value4 = load<U32>(scratch6, 420);
        word0 = value4;
        if (word0 != 4294967295u) {
            releasepathid(value4);
            store<U32>(scratch6, 420, 4294967295u);
        }
        store<U8>(scratch6, 424, 0u);
    }
    value4 = U32(value16 > 40u);
    value16 = value16 + 10u;
    if (!value4) goto repeat65;
    value5 = 0u;
    do {
        store<U64>(scratch8, 0, 0ull);
        value4 = load<U32>(scratch6, 304);
        if (value4) {
            word0 = (value4 + load<U32>(value15, 0)) - 1u;
            if (!load<U8>(word0, 0)) goto done98;
        }
        store<U32>(scratch6, 400, load<U32>(scratch6, 260));
        browserhooks395(value18, scratch8);
        store<U8>(scratch8, 15, 0u);
        browserhooks380(value15, (scratch8 + 15u));
        if (((U32(load<U8>(scratch6, 404)) - 1u) & 255u) <= 1u) {
            store<U8>(scratch6, 404, 0u);
        }
        store<U32>(scratch6, 392, 4u);
        goto done97;
    done98:;
        value4 = load<U32>(scratch6, 260);
        word0 = value4;
        if (!word0) goto done64;
        word0 = (load<U32>(value18, 0) + (value4 << 3)) - 8u;
        store<U64>(word0, 0, load<U64>(scratch8, 0));
    done97:;
        if (load<U8>(scratch6, 416)) {
            scratch7 = load<U32>(scratch6, 408);
            word0 = scratch7;
            if (!word0) goto done102;
            value4 = load<U32>(scratch7, 0);
            store<U32>(scratch7, 0, (value4 - 1u));
            if (value4 != 1u) goto done102;
            indirect371((scratch7 + 4u));
            freeblock(scratch7);
        done102:;
            store<U8>(scratch6, 416, 0u);
        }
        if (load<U8>(scratch6, 424)) {
            value4 = load<U32>(scratch6, 420);
            word0 = value4;
            if (word0 != 4294967295u) {
                releasepathid(value4);
                store<U32>(scratch6, 420, 4294967295u);
            }
            store<U8>(scratch6, 424, 0u);
        }
        value25 = F32(((F64(S32(value5)) * 6.283185307179586) / 13.0));
        store<F32>(scratch8, 4, (sinef(value25) * 55.0f));
        store<F32>(scratch8, 0, (cosinef(value25) * 55.0f));
        recordwriters387(scratch6);
        browserhooks395(value18, scratch8);
        store<U8>(scratch8, 15, 1u);
        browserhooks380(value15, (scratch8 + 15u));
        store<U32>(scratch6, 396, (load<U32>(scratch6, 396) | 1u));
        if (load<U8>(scratch6, 416)) {
            scratch7 = load<U32>(scratch6, 408);
            word0 = scratch7;
            if (!word0) goto done106;
            value4 = load<U32>(scratch7, 0);
            store<U32>(scratch7, 0, (value4 - 1u));
            if (value4 != 1u) goto done106;
            indirect371((scratch7 + 4u));
            freeblock(scratch7);
        done106:;
            store<U8>(scratch6, 416, 0u);
        }
        if (load<U8>(scratch6, 424)) {
            value4 = load<U32>(scratch6, 420);
            word0 = value4;
            if (word0 != 4294967295u) {
                releasepathid(value4);
                store<U32>(scratch6, 420, 4294967295u);
            }
            store<U8>(scratch6, 424, 0u);
        }
        ++value5;
        word0 = value5;
    } while (word0 != 13u);
    clientmem::popframe(scratch8, 16);
    goto done63;
done64:;
    __builtin_trap();
done63:;
    browserhooks403(5442284u, scratch6, 3.0f, 1u, 1u, 1.0f);
    owners443(scratch6);
    store<U8>(5442712u, 0, 1u);
    scratch7 = load<U32>(value14, 0);
    real0 = load<F32>(value14, 20);
done62:;
    value45 = F64(real0);
    value4 = load<U32>(scratch7, 76);
    word0 = value4;
    if (!load<U8>(word0, 32)) {
        real0 = load<F32>(value4, 16);
        goto done109;
    }
    value44 = clockms();
    real0 = load<F32>(value4, 16);
    value25 = load<F32>(value4, 20);
    decimal1 = (value44 - load<F64>(value4, 24)) / 120.0;
    maximum = __builtin_wasm_max_f64(decimal1, 0.0);
    real0 = F32((((F64((real0 - value25))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(value25)));
done109:;
    value36 = real0;
    canvasview{canvas}.setdirty(1u);
    canvastranslatex = canvasview{canvas}.translatex();
    canvasa2 = canvasview{canvas}.a();
    value28 = canvasa2 * 0.0f;
    canvasc2 = canvasview{canvas}.c();
    value31 = canvasc2 * 0.0f;
    canvasview{canvas}.settranslatex((canvastranslatex + (value28 + value31)));
    value26 = canvasview{canvas}.translatey();
    canvasb3 = canvasview{canvas}.b();
    value29 = canvasb3 * 0.0f;
    value25 = canvasview{canvas}.d();
    value27 = value25 * 0.0f;
    canvasview{canvas}.settranslatey((value26 + (value29 + value27)));
    value26 = value26 * 0.0f;
    real2 = value29;
    value29 = F32(((value45 * F64(value36)) / 50.0));
    canvasview{canvas}.setd((value26 + (real2 + (value25 * value29))));
    value25 = canvastranslatex * 0.0f;
    canvasview{canvas}.setc((value25 + (value28 + (canvasc2 * value29))));
    canvasview{canvas}.setb((value26 + ((canvasb3 * value29) + value27)));
    canvasview{canvas}.seta((value25 + ((canvasa2 * value29) + value31)));
    value44 = F64(load<F32>(value14, 20)) * 0.5;
    decimal0 = value44;
    if (decimal0 != 1.0) {
        value44 = value44 * canvasview{canvas}.opacity();
        minimum2 = __builtin_wasm_min_f64(value44, 1.0);
        value44 = U32(value44 < 0.0) ? 0.0 : minimum2;
        canvasview{canvas}.setopacity(value44);
        setopacity(canvasview{canvas}.id(), F32(value44));
    }
    if (!load<U8>(5442816u, 0)) {
        store<U64>(5442741u, 0, 0ull);
        store<U64>(5442736u, 0, 0ull);
        store<U64>(5442728u, 0, 0ull);
        store<U64>(5442720u, 0, 0ull);
        store<U64>(5442752u, 0, 0ull);
        store<U64>(5442760u, 0, 0ull);
        store<U64>(5442768u, 0, 0ull);
        store<U64>(5442773u, 0, 0ull);
        store<U64>(5442784u, 0, 0ull);
        store<U64>(5442792u, 0, 0ull);
        store<U64>(5442800u, 0, 0ull);
        store<U64>(5442805u, 0, 0ull);
        store<U8>(5442816u, 0, 1u);
    }
    paths2391(canvas, (U32(load<U8>(value14, 12)) & 1u));
    if (U32(load<U8>(value14, 12)) & 2u) {
        value25 = load<F32>(value14, 24) + elapsed;
        store<F32>(value14, 24, value25);
        value44 = ((F64((F32((((trigcosine((F64(value25) * 0.01))) * -0.5) + 0.5))))) * 0.5) + 0.25;
        decimal0 = value44;
        if (decimal0 != 1.0) {
            value44 = value44 * canvasview{canvas}.opacity();
            minimum3 = __builtin_wasm_min_f64(value44, 1.0);
            value44 = U32(value44 < 0.0) ? 0.0 : minimum3;
            canvasview{canvas}.setopacity(value44);
            setopacity(canvasview{canvas}.id(), F32(value44));
        }
        paths2391(canvas, 2u);
    }
    clientmem::popframe(scratch6, 432);
    value10 = 0u;
    goto done27;
done54:;
    if (const U32 mob = load<U32>(state, 100)) {
        renderer::drawworldmob(mob, canvas, elapsed);
        value10 = 0;
        goto done27;
    }
    if (U32(load<U8>(state, 59)) & 8u) {
        value12 = entities::entityview{state}.handle();
        value49 = (U64(((value12 & 32767u) ^ (value12 >> 15)))) * 3432918353ull;
        value49 = (value49 >> (32ull & 63)) ^ value49;
        value50 = (value49 & 127ull) * 72340172838076673ull;
        value5 = U32(value49) >> 7;
        value4 = entities::entityview{state}.registry();
        value10 = load<U32>(value4, 928);
        value11 = load<U32>(value4, 936);
        scratch6 = load<U32>(value4, 924);
        scratch7 = 0u;
    repeat119:;
        value5 = value5 & value11;
        value49 = (load<U64>((scratch6 + value5), 0u)) ^ value50;
        value49 = ((value49 ^ 18446744073709551615ull) & (value49 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value49)) {
            do {
                value4 = value10 + ((((U32(U64(__builtin_ctzg(value49, 64))) >> 3) + value5) & value11) << 3);
                word0 = value4;
                if (load<U32>(word0, 0) == value12) goto done120;
                value49 = (value49 - 1ull) & value49;
                wide0 = value49;
            } while (wide0 != 0ull);
        }
        scratch7 = scratch7 + 8u;
        value5 = scratch7 + value5;
        goto repeat119;
    done120:;
        word0 = load<U32>(value4, 4);
        goto done118;
    }
    word0 = 0u;
done118:;
    scratch8 = word0;
    if (!word0) goto branch123;
    value10 = 0u;
    value14 = 0u;
    scratch9 = clientmem::pushframe(208);
    value48 = F64(elapsed);
    store<F64>(scratch8, 24, (load<F64>(scratch8, 24) + value48));
    canvasview{canvas}.savetransform(scratch9, 160);
    word0 = load<U32>(scratch8, 0);
    value4 = load<U32>(word0, 76);
    word0 = value4;
    if (!load<U8>(word0, 32)) {
        real0 = load<F32>(value4, 16);
        goto done124;
    }
    value44 = clockms();
    real0 = load<F32>(value4, 16);
    value25 = load<F32>(value4, 20);
    decimal1 = (value44 - load<F64>(value4, 24)) / 120.0;
    maximum2 = __builtin_wasm_max_f64(decimal1, 0.0);
    real0 = F32((((F64((real0 - value25))) * __builtin_wasm_min_f64(maximum2, 1.0)) + F64(value25)));
done124:;
    value31 = real0;
    canvasview{canvas}.setdirty(1u);
    value25 = canvasview{canvas}.translatex();
    canvasa3 = canvasview{canvas}.a();
    value29 = canvasa3 * 0.0f;
    value27 = canvasview{canvas}.c();
    value26 = value27 * 0.0f;
    canvasview{canvas}.settranslatex((value25 + (value29 + value26)));
    value25 = value25 * 0.0f;
    canvasview{canvas}.setc((value25 + (value29 + (value31 * value27))));
    canvasview{canvas}.seta((value25 + ((canvasa3 * value31) + value26)));
    value25 = canvasview{canvas}.translatey();
    canvasb4 = canvasview{canvas}.b();
    value29 = canvasb4 * 0.0f;
    value27 = canvasview{canvas}.d();
    value26 = value27 * 0.0f;
    canvasview{canvas}.settranslatey((value25 + (value29 + value26)));
    value25 = value25 * 0.0f;
    canvasview{canvas}.setd((value25 + (value29 + (value31 * value27))));
    canvasview{canvas}.setb((value25 + ((canvasb4 * value31) + value26)));
    if (!U32(load<U8>((scratch8 + 5164u), 0u))) {
        applytransform(canvas);
        canvasid = canvasview{canvas}.id();
        value5 = radialgradient(canvasid, 1.0f);
        if (load<U8>(scratch8, 5164)) {
            value4 = load<U32>(scratch8, 5160);
            word0 = value4;
            if (word0 == 4294967295u) goto done127;
            releasegradientid(value4);
            goto done127;
        }
        store<U8>(scratch8, 5164, 1u);
    done127:;
        store<U32>(scratch8, 5160, value5);
        word2 = load<U8>(scratch8, 12);
        word3 = load<U8>(scratch8, 13);
        addgradientstop(value5, 0.20000000298023224f, word2, word3, U32(load<U8>(scratch8, 14)), 255u);
        word0 = load<U32>(scratch8, 5160);
        word2 = load<U8>(scratch8, 12);
        word3 = load<U8>(scratch8, 13);
        addgradientstop(word0, 0.699999988079071f, word2, word3, U32(load<U8>(scratch8, 14)), 0u);
    }
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    arcpath(canvasview{canvas}.id(), 0.0f, 0.0f, 1.0f, 0.0f, 6.2831854820251465f, 0u);
    store<U8>(canvas, 76, 1u);
    canvasid2 = canvasview{canvas}.id();
    setfillgradient(canvasid2, load<U32>(scratch8, 5160));
    fillpath(canvasview{canvas}.id());
    if (load<U8>(scratch8, 12)) goto done129;
    if (load<U8>(scratch8, 13)) goto done129;
    if (load<U8>(scratch8, 14)) goto done129;
    value15 = load<U32>(scratch8, 0);
    if (load<U32>(scratch8, 5156)) goto done130;
    word0 = scratch9;
    if (value15) {
        value4 = load<U32>(value15, 28);
        word1 = (value4 & 32767u) ^ (value4 >> 15);
        goto done131;
    }
    word1 = 0u;
done131:;
    value4 = urem(word1, 2147483647u);
    store<U32>(word0, 24, (value4 ? value4 : 1u));
    scratch6 = newblock(508u);
    store<U8>(scratch6, 0, 0u);
    store<U32>(scratch8, 5156, scratch6);
    scratch7 = recordwriters988((scratch9 + 24u), 4u, 5u);
    if (scratch7) {
        value5 = scratch6 + 4u;
        do {
            store<U8>((value5 + (value10 * 84u)), 0u, 0u);
            ++value10;
            value4 = value10 & 255u;
            word1 = value4;
        } while (scratch7 > word1);
        store<U8>(scratch6, 0, value10);
        if (value4 <= scratch7) goto done132;
        value5 = scratch6 + 4u;
        do {
            --value10;
            value4 = value10 & 255u;
            store<U8>((value5 + (value4 * 84u)), 0u, 0u);
        } while (value4 > scratch7);
    }
    store<U8>(scratch6, 0, value10);
done132:;
    value5 = load<U32>(scratch9, 24);
    value4 = udiv(value5, 44488u);
    value5 = ((value4 * 4294922808u) + value5) * 48271u;
    value4 = value4 * 3399u;
    value4 = U32(U32(value5 < value4) ? 2147483647u : 0u) + (value5 - value4);
    store<U32>(scratch9, 24, value4);
    if (!(value10 & 255u)) goto done130;
    value17 = scratch6 + 4u;
    value44 = F64(((((F32((value4 - 1u))) * 4.656613e-10f) * 6.2831854820251465f) + 0.0f));
    scratch7 = value10;
    do {
        value4 = value10;
        value18 = recordwriters988((scratch9 + 24u), 5u, 10u);
        if (value18) {
            value16 = value17 + (value14 * 84u);
            value20 = value16 + 4u;
            value34 = F32((((6.283185307179586 / (F64((scratch7 & 255u)))) * F64(value14)) + value44));
            value4 = load<U32>(scratch9, 24);
            scratch6 = U32(load<U8>(value16, 0));
            value25 = F32(value18);
            value5 = 0u;
            value37 = 0.0f;
            do {
                value11 = value20 + ((scratch6 & 255u) << 3);
                store<F32>(value11, 4, (value37 * sinef(value34)));
                store<F32>(value11, 0, (value37 * cosinef(value34)));
                value12 = udiv(value4, 44488u);
                value11 = (value4 + (value12 * 4294922808u)) * 48271u;
                value4 = value12 * 3399u;
                value12 = U32(U32(value11 < value4) ? 2147483647u : 0u) + (value11 - value4);
                value4 = udiv(value12, 44488u);
                value11 = ((value4 * 4294922808u) + value12) * 48271u;
                value4 = value4 * 3399u;
                value4 = U32(U32(value11 < value4) ? 2147483647u : 0u) + (value11 - value4);
                real0 = (((F32((value4 - 1u))) * 4.656613e-10f) * 1.5707963705062866f) + -0.7853981852531433f;
                value34 = (real0 * ((F32((value18 - value5))) / value25)) + value34;
                real1 = (((F32((value12 - 1u))) * 4.656613e-10f) * 0.20000000298023224f) + 0.20000000298023224f;
                value37 = value37 + real1;
                ++scratch6;
                ++value5;
                word0 = value5;
            } while (word0 != value18);
            store<U8>(value16, 0, scratch6);
            store<U32>(scratch9, 24, value4);
            value4 = scratch7;
        }
        ++value14;
        word0 = value14;
        scratch7 = value4;
        word1 = scratch7;
    } while (word0 < (word1 & 255u));
done130:;
    word0 = load<U32>(value15, 80);
    if (!load<U8>(word0, 24)) goto done140;
    if ((U32(load<U8>(value15, 56)) & 1u)) goto done140;
    store<U32>(scratch8, 5168, 1065353216u);
    goto done139;
done140:;
    value45 = F64(load<F32>(scratch8, 5168));
    value44 = expmone((value48 * -0.0030775976632530346));
    minimum4 = __builtin_wasm_min_f64((-value44), 1.0);
    value44 = U32(value44 > 0.0) ? 0.0 : minimum4;
    value46 = ((1.0 - value45) * value44) + value45;
    if (!U32(value44 > 0.0)) goto done141;
    if (value45 != value46) goto done141;
    value46 = nextfloat(value45, 1.0);
done141:;
    store<F32>(scratch8, 5168, F32(value46));
done139:;
    store<U8>(scratch9, 22, 0u);
    store<U8>(scratch9, 154, 0u);
    store<U16>(scratch9, 152, 0u);
    store<U16>(scratch9, 20, 0u);
    setfillcolor(canvas, (scratch9 + 20u));
    value5 = load<U32>(scratch8, 5156);
    value4 = load<U8>(value5, 0);
    word0 = value4;
    if (!word0) goto done129;
    value10 = value5 + 4u;
    value20 = value10 + (value4 * 84u);
    value16 = canvas + 24u;
    value17 = (scratch9 + 24u) | 4u;
repeat142:;
    scratch6 = load<U8>(value10, 0);
    word0 = scratch6;
    if (!word0) {
        value4 = 0u;
        goto done143;
    }
    value25 = load<F32>(scratch8, 5168);
    value45 = F64(value25);
    minimum5 = __builtin_wasm_min_f64(value45, 1.0);
    value44 = U32(value25 < 0.0f) ? 0.0 : minimum5;
    value46 = F64((F32((((1.0 - value44) * 3.0) + value44))));
    scratch7 = value10 + 4u;
    value45 = F64((F32((value45 * 0.2))));
    value44 = F64(scratch6);
    value4 = 0u;
repeat145:;
    value34 = F32(((powerof((((F64((scratch6 - value4))) + -1.0) / value44), value46)) * value45));
    switch (value4) {
        case 0: goto done148;
        case 1: goto done147;
        default: goto done146;
    }
done148:;
    value34 = 0.0f;
    goto done146;
done147:;
    value34 = value34 * 0.5f;
done146:;
    value49 = load<U64>((scratch7 + (value4 << 3)), 0u);
    value5 = value17 + (value4 * 12u);
    store<F32>(value5, 8, value34);
    store<U64>(value5, 0, value49);
    ++value4;
    word0 = value4;
    if (word0 != scratch6) goto repeat145;
done143:;
    beginpath(canvasview{canvas}.id());
    value11 = value4 & 255u;
    if (!value11) goto branch149;
    value32 = load<F32>(scratch9, 40);
    value34 = load<F32>(scratch9, 28);
    value26 = value32 - value34;
    value44 = F64(value26);
    decimal0 = value44 * value44;
    value31 = load<F32>(scratch9, 44);
    value37 = load<F32>(scratch9, 32);
    value25 = value31 - value37;
    value44 = F64(value25);
    value27 = F32((__builtin_sqrt((decimal0 + (value44 * value44)))));
    real0 = value27;
    if (real0 < 1.1920928955078125e-07f) {
        value28 = 0.0f;
        real0 = 1.0f;
        goto done150;
    }
    value28 = value25 / value27;
    real0 = value26 / value27;
done150:;
    value25 = real0;
    scratch6 = value11 - 1u;
    value40 = load<F32>(scratch9, 36);
    applytransform(canvas);
    movepath(canvasview{canvas}.id(), (value34 + (value28 * value40)), (value37 - (value25 * value40)));
    value5 = 1u;
    if ((value4 & 255u) != 1u) {
        do {
            scratch7 = value17 + (value5 * 12u);
            value4 = U32(value5 == scratch6) ? scratch7 : (scratch7 + 12u);
            value26 = load<F32>(value4, 0) - value34;
            value44 = F64(value26);
            decimal0 = value44 * value44;
            value25 = load<F32>(value4, 4) - value37;
            value44 = F64(value25);
            value27 = F32((__builtin_sqrt((decimal0 + (value44 * value44)))));
            real0 = value27;
            if (real0 < 1.1920928955078125e-07f) {
                value28 = 0.0f;
                real0 = 1.0f;
                goto done154;
            }
            value28 = value25 / value27;
            real0 = value26 / value27;
        done154:;
            value25 = real0;
            ++value5;
            value37 = load<F32>(scratch7, 4);
            real1 = value25;
            value25 = load<F32>(scratch7, 8);
            value30 = value37 - (real1 * value25);
            value34 = load<F32>(scratch7, 0);
            value29 = (value28 * value25) + value34;
            if (!canvasview{canvas}.dirty()) goto done156;
            canvasview{canvas}.setdirty(0u);
            if (canvasview{canvas}.hasparent()) {
                canvasa4 = canvasview{canvas}.a();
                canvasb5 = canvasview{canvas}.b();
                canvasc3 = canvasview{canvas}.c();
                canvasd3 = canvasview{canvas}.d();
                canvasparenttranslatex = canvasview{canvas}.parenttranslatex();
                canvasparenta = canvasview{canvas}.parenta();
                canvasparentc = canvasview{canvas}.parentc();
                value27 = canvasview{canvas}.parenttranslatey();
                canvasparentb = canvasview{canvas}.parentb();
                value26 = canvasview{canvas}.translatex();
                canvasparentd = canvasview{canvas}.parentd();
                value25 = canvasview{canvas}.translatey();
                store<F32>(scratch9, 204, (value27 + ((canvasparentb * value26) + (canvasparentd * value25))));
                store<F32>(scratch9, 200, (canvasparenttranslatex + ((canvasparenta * value26) + (canvasparentc * value25))));
                value26 = value27 * 0.0f;
                store<F32>(scratch9, 196, (value26 + ((canvasparentb * canvasc3) + (canvasparentd * canvasd3))));
                value25 = canvasparenttranslatex * 0.0f;
                store<F32>(scratch9, 192, (value25 + ((canvasparenta * canvasc3) + (canvasparentc * canvasd3))));
                store<F32>(scratch9, 188, (value26 + ((canvasparentb * canvasa4) + (canvasparentd * canvasb5))));
                store<F32>(scratch9, 184, (value25 + ((canvasparenta * canvasa4) + (canvasparentc * canvasb5))));
                goto done157;
            }
            canvasview{canvas}.savetransform(scratch9, 184);
        done157:;
            if (!(comparebytes(value16, (scratch9 + 184u), 24u))) goto done156;
            store<U64>(value16, 0, load<U64>(scratch9, 184));
            store<U64>(value16, 16, load<U64>(scratch9, 200));
            store<U64>(value16, 8, load<U64>(scratch9, 192));
            canvasid3 = canvasview{canvas}.id();
            real1 = load<F32>(scratch9, 184);
            real2 = load<F32>(scratch9, 188);
            real3 = load<F32>(scratch9, 192);
            real4 = load<F32>(scratch9, 196);
            real5 = load<F32>(scratch9, 200);
            settransform(canvasid3, real1, real2, real3, real4, real5, load<F32>(scratch9, 204));
        done156:;
            linepath(canvasview{canvas}.id(), value29, value30);
        } while (value5 != value11);
    }
    value4 = value17 + (scratch6 * 12u);
    value5 = value11;
    if (scratch6) {
        do {
            scratch7 = scratch6;
            value12 = value17 + (value5 * 12u);
            scratch6 = U32(value5 == value11) ? value4 : value12;
            real0 = load<F32>(scratch6, 0);
            value5 = value12 - 24u;
            value26 = real0 - load<F32>(value5, 0);
            value44 = F64(value26);
            decimal0 = value44 * value44;
            real1 = load<F32>(scratch6, 4);
            value25 = real1 - load<F32>(value5, 4);
            value44 = F64(value25);
            value27 = F32((__builtin_sqrt((decimal0 + (value44 * value44)))));
            real0 = value27;
            if (real0 < 1.1920928955078125e-07f) {
                value37 = 0.0f;
                real0 = 1.0f;
                goto done161;
            }
            value37 = value25 / value27;
            real0 = value26 / value27;
        done161:;
            value25 = load<F32>((value17 + (scratch7 * 12u)), 8u);
            value30 = (real0 * value25) + load<F32>(value4, 4);
            value29 = load<F32>(value4, 0) - (value37 * value25);
            if (!canvasview{canvas}.dirty()) goto done163;
            canvasview{canvas}.setdirty(0u);
            if (canvasview{canvas}.hasparent()) {
                canvasa5 = canvasview{canvas}.a();
                canvasb6 = canvasview{canvas}.b();
                canvasc4 = canvasview{canvas}.c();
                canvasd4 = canvasview{canvas}.d();
                canvasparenttranslatex2 = canvasview{canvas}.parenttranslatex();
                canvasparenta2 = canvasview{canvas}.parenta();
                canvasparentc2 = canvasview{canvas}.parentc();
                value27 = canvasview{canvas}.parenttranslatey();
                canvasparentb2 = canvasview{canvas}.parentb();
                value26 = canvasview{canvas}.translatex();
                canvasparentd2 = canvasview{canvas}.parentd();
                value25 = canvasview{canvas}.translatey();
                store<F32>(scratch9, 204, (value27 + ((canvasparentb2 * value26) + (canvasparentd2 * value25))));
                store<F32>(scratch9, 200, (canvasparenttranslatex2 + ((canvasparenta2 * value26) + (canvasparentc2 * value25))));
                value26 = value27 * 0.0f;
                store<F32>(scratch9, 196, (value26 + ((canvasparentb2 * canvasc4) + (canvasparentd2 * canvasd4))));
                value25 = canvasparenttranslatex2 * 0.0f;
                store<F32>(scratch9, 192, (value25 + ((canvasparenta2 * canvasc4) + (canvasparentc2 * canvasd4))));
                store<F32>(scratch9, 188, (value26 + ((canvasparentb2 * canvasa5) + (canvasparentd2 * canvasb6))));
                store<F32>(scratch9, 184, (value25 + ((canvasparenta2 * canvasa5) + (canvasparentc2 * canvasb6))));
                goto done164;
            }
            canvasview{canvas}.savetransform(scratch9, 184);
        done164:;
            if (!(comparebytes(value16, (scratch9 + 184u), 24u))) goto done163;
            store<U64>(value16, 0, load<U64>(scratch9, 184));
            store<U64>(value16, 16, load<U64>(scratch9, 200));
            store<U64>(value16, 8, load<U64>(scratch9, 192));
            canvasid4 = canvasview{canvas}.id();
            real1 = load<F32>(scratch9, 184);
            real2 = load<F32>(scratch9, 188);
            real3 = load<F32>(scratch9, 192);
            real4 = load<F32>(scratch9, 196);
            real5 = load<F32>(scratch9, 200);
            settransform(canvasid4, real1, real2, real3, real4, real5, load<F32>(scratch9, 204));
        done163:;
            linepath(canvasview{canvas}.id(), value29, value30);
            scratch6 = scratch7 - 1u;
            value4 = value17 + (scratch6 * 12u);
            value5 = scratch7;
        } while (scratch6);
    }
    value29 = load<F32>(value4, 0);
    value27 = value32 - value29;
    value44 = F64(value27);
    decimal0 = value44 * value44;
    value26 = load<F32>(value4, 4);
    value25 = value31 - value26;
    value44 = F64(value25);
    value30 = F32((__builtin_sqrt((decimal0 + (value44 * value44)))));
    if (value30 < 1.1920928955078125e-07f) {
        value28 = 0.0f;
        real0 = 1.0f;
        goto done166;
    }
    value28 = value25 / value30;
    real0 = value27 / value30;
done166:;
    value25 = real0;
    applytransform(canvas);
    movepath(canvasview{canvas}.id(), (value29 - (value40 * value28)), (value26 + (value40 * value25)));
branch149:;
    fillpath(canvasview{canvas}.id());
    value10 = value10 + 84u;
    word0 = value10;
    if (word0 != value20) goto repeat142;
done129:;
    if (!(!load<U8>(5443272u, 0))) goto branch168;
    scratch7 = clientmem::pushframe(16);
    store<U32>(5443244u, 0, 4294967295u);
    store<U32>(5443220u, 0, 5443156u);
    store<U32>(5443144u, 0, 5443112u);
    store<U32>(5443100u, 0, 5442844u);
    store<U64>(5443236u, 0, 4ull);
    store<U64>(5443224u, 0, 137438953472ull);
    store<U64>(5443148u, 0, 274877906944ull);
    store<U64>(5443104u, 0, 274877906944ull);
    store<U8>(5443250u, 0, 0u);
    store<U16>(5443232u, 0, 0u);
    store<U16>(5443248u, 0, 0u);
    store<U8>(5443268u, 0, 0u);
    store<U8>(5443264u, 0, 0u);
    store<U8>(5443260u, 0, 0u);
    store<U8>(5443252u, 0, 0u);
    store<U32>(5443244u, 0, 0u);
    store<U64>(scratch7, 0, 1065353216ull);
    browserhooks395(5443100u, scratch7);
    store<U8>(scratch7, 15, 0u);
    browserhooks380(5443144u, (scratch7 + 15u));
    if (((U32(load<U8>(5443248u, 0)) - 1u) & 255u) <= 1u) {
        store<U8>(5443248u, 0, 0u);
    }
    store<U32>(5443236u, 0, 4u);
    if (load<U8>(5443260u, 0)) {
        value5 = load<U32>(5443252u, 0);
        word0 = value5;
        if (!word0) goto done171;
        value4 = load<U32>(value5, 0);
        store<U32>(value5, 0, (value4 - 1u));
        if (value4 != 1u) goto done171;
        indirect371((value5 + 4u));
        freeblock(value5);
    done171:;
        store<U8>(5443260u, 0, 0u);
    }
    if (load<U8>(5443268u, 0)) {
        value4 = load<U32>(5443264u, 0);
        word0 = value4;
        if (word0 != 4294967295u) {
            releasepathid(value4);
            store<U32>(5443264u, 0, 4294967295u);
        }
        store<U8>(5443268u, 0, 0u);
    }
    store<U64>(scratch7, 0, 4566003338574823423ull);
    recordwriters387(5442844u);
    browserhooks395(5443100u, scratch7);
    store<U8>(scratch7, 15, 1u);
    browserhooks380(5443144u, (scratch7 + 15u));
    store<U32>(5443240u, 0, (load<U32>(5443240u, 0) | 1u));
    if (load<U8>(5443260u, 0)) {
        value5 = load<U32>(5443252u, 0);
        word0 = value5;
        if (!word0) goto done175;
        value4 = load<U32>(value5, 0);
        store<U32>(value5, 0, (value4 - 1u));
        if (value4 != 1u) goto done175;
        indirect371((value5 + 4u));
        freeblock(value5);
    done175:;
        store<U8>(5443260u, 0, 0u);
    }
    if (load<U8>(5443268u, 0)) {
        value4 = load<U32>(5443264u, 0);
        word0 = value4;
        if (word0 != 4294967295u) {
            releasepathid(value4);
            store<U32>(5443264u, 0, 4294967295u);
        }
        store<U8>(5443268u, 0, 0u);
    }
    store<U64>(scratch7, 0, 4566003336427339777ull);
    recordwriters387(5442844u);
    browserhooks395(5443100u, scratch7);
    store<U8>(scratch7, 15, 1u);
    browserhooks380(5443144u, (scratch7 + 15u));
    store<U32>(5443240u, 0, (load<U32>(5443240u, 0) | 1u));
    if (load<U8>(5443260u, 0)) {
        value5 = load<U32>(5443252u, 0);
        word0 = value5;
        if (!word0) goto done179;
        value4 = load<U32>(value5, 0);
        store<U32>(value5, 0, (value4 - 1u));
        if (value4 != 1u) goto done179;
        indirect371((value5 + 4u));
        freeblock(value5);
    done179:;
        store<U8>(5443260u, 0, 0u);
    }
    if (load<U8>(5443268u, 0)) {
        value4 = load<U32>(5443264u, 0);
        word0 = value4;
        if (word0 != 4294967295u) {
            releasepathid(value4);
            store<U32>(5443264u, 0, 4294967295u);
        }
        store<U8>(5443268u, 0, 0u);
    }
    store<U64>(scratch7, 0, 12951153161912975360ull);
    recordwriters387(5442844u);
    browserhooks395(5443100u, scratch7);
    store<U8>(scratch7, 15, 1u);
    browserhooks380(5443144u, (scratch7 + 15u));
    store<U32>(5443240u, 0, (load<U32>(5443240u, 0) | 1u));
    if (load<U8>(5443260u, 0)) {
        value5 = load<U32>(5443252u, 0);
        word0 = value5;
        if (!word0) goto done183;
        value4 = load<U32>(value5, 0);
        store<U32>(value5, 0, (value4 - 1u));
        if (value4 != 1u) goto done183;
        indirect371((value5 + 4u));
        freeblock(value5);
    done183:;
        store<U8>(5443260u, 0, 0u);
    }
    if (load<U8>(5443268u, 0)) {
        value4 = load<U32>(5443264u, 0);
        word0 = value4;
        if (word0 != 4294967295u) {
            releasepathid(value4);
            store<U32>(5443264u, 0, 4294967295u);
        }
        store<U8>(5443268u, 0, 0u);
    }
    store<U64>(scratch7, 0, 13789375377577082877ull);
    recordwriters387(5442844u);
    browserhooks395(5443100u, scratch7);
    store<U8>(scratch7, 15, 1u);
    browserhooks380(5443144u, (scratch7 + 15u));
    store<U32>(5443240u, 0, (load<U32>(5443240u, 0) | 1u));
    if (load<U8>(5443260u, 0)) {
        value5 = load<U32>(5443252u, 0);
        word0 = value5;
        if (!word0) goto done187;
        value4 = load<U32>(value5, 0);
        store<U32>(value5, 0, (value4 - 1u));
        if (value4 != 1u) goto done187;
        indirect371((value5 + 4u));
        freeblock(value5);
    done187:;
        store<U8>(5443260u, 0, 0u);
    }
    if (load<U8>(5443268u, 0)) {
        value4 = load<U32>(5443264u, 0);
        word0 = value4;
        if (word0 != 4294967295u) {
            releasepathid(value4);
            store<U32>(5443264u, 0, 4294967295u);
        }
        store<U8>(5443268u, 0, 0u);
    }
    store<U64>(scratch7, 0, 13789375375429599229ull);
    recordwriters387(5442844u);
    browserhooks395(5443100u, scratch7);
    store<U8>(scratch7, 15, 1u);
    browserhooks380(5443144u, (scratch7 + 15u));
    store<U32>(5443240u, 0, (load<U32>(5443240u, 0) | 1u));
    if (load<U8>(5443260u, 0)) {
        value5 = load<U32>(5443252u, 0);
        word0 = value5;
        if (!word0) goto done191;
        value4 = load<U32>(value5, 0);
        store<U32>(value5, 0, (value4 - 1u));
        if (value4 != 1u) goto done191;
        indirect371((value5 + 4u));
        freeblock(value5);
    done191:;
        store<U8>(5443260u, 0, 0u);
    }
    if (load<U8>(5443268u, 0)) {
        value4 = load<U32>(5443264u, 0);
        word0 = value4;
        if (word0 != 4294967295u) {
            releasepathid(value4);
            store<U32>(5443264u, 0, 4294967295u);
        }
        store<U8>(5443268u, 0, 0u);
    }
    value4 = load<U32>(5443148u, 0);
    word0 = value4;
    if (!word0) goto done194;
    word0 = (value4 + load<U32>(5443144u, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done194;
    recordwriters387(5442844u);
    store<U8>(scratch7, 0, 5u);
    browserhooks380(5443144u, scratch7);
done194:;
    if (load<U8>(5443260u, 0)) {
        value5 = load<U32>(5443252u, 0);
        word0 = value5;
        if (!word0) goto done196;
        value4 = load<U32>(value5, 0);
        store<U32>(value5, 0, (value4 - 1u));
        if (value4 != 1u) goto done196;
        indirect371((value5 + 4u));
        freeblock(value5);
    done196:;
        store<U8>(5443260u, 0, 0u);
    }
    if (load<U8>(5443268u, 0)) {
        value4 = load<U32>(5443264u, 0);
        word0 = value4;
        if (word0 != 4294967295u) {
            releasepathid(value4);
            store<U32>(5443264u, 0, 4294967295u);
        }
        store<U8>(5443268u, 0, 0u);
    }
    clientmem::popframe(scratch7, 16);
    store<U8>(5443272u, 0, 1u);
branch168:;
    if (U32(canvasview{canvas}.linejoin()) != 1u) {
        canvasview{canvas}.setlinejoin(1u);
        setlinejoin(canvasview{canvas}.id(), 1u);
    }
    if (canvasview{canvas}.linecap() != 1u) {
        canvasview{canvas}.setlinecap(1u);
        setlinecap(canvasview{canvas}.id(), 1u);
    }
    canvasview{canvas}.setlinewidthbits(1050253722u);
    setlinewidth(canvasview{canvas}.id(), 0.30000001192092896f);
    if (U32(load<U16>(scratch8, 32)) > 255u) goto done202;
    value4 = scratch8 + 36u;
    do {
        value44 = clockms();
        value5 = U32(load<U16>(scratch8, 32));
        if (value44 < load<F64>(scratch8, 5176)) goto done204;
        scratch7 = value4 + (value5 * 20u);
        store<U64>(scratch7, 0, 0ull);
        store<U32>(scratch7, 16, 0u);
        store<U64>(scratch7, 8, 0ull);
        store<U16>(scratch8, 32, (value5 + 1u));
        value26 = owners425(1.0f, 4.0f);
        value25 = owners425(0.0f, 1.0f);
        store<U32>(scratch7, 16, 1065353216u);
        value25 = F32((F64(value25) * 6.283185307179586));
        store<F32>(scratch7, 12, (value26 * sinef(value25)));
        store<F32>(scratch7, 8, (value26 * cosinef(value25)));
        value44 = clockms();
        value45 = load<F64>(scratch8, 5176) + 10.0;
        value44 = value44 + -200.0;
        store<F64>(scratch8, 5176, (U32(value44 < value45) ? value45 : value44));
    } while (U32(load<U16>(scratch8, 32)) <= 255u);
    goto done202;
done204:;
    if (value5 < 256u) goto done201;
done202:;
    time_ms = clockms();
    if (!U32(time_ms > load<F64>(scratch8, 5176))) goto done201;
    store<F64>(scratch8, 5176, clockms());
done201:;
    store<U8>(scratch9, 18, U32(load<U8>(scratch8, 14)));
    store<U16>(scratch9, 16, U32(load<U16>(scratch8, 12)));
    setfillcolor(canvas, (scratch9 + 16u));
    value4 = U32(load<U16>(scratch8, 32));
    value46 = value48 / 1000.0;
    value48 = powerof(0.1, value46);
    scratch7 = scratch8 + 36u;
    value5 = scratch7;
    word0 = value5;
    if (!value4) goto done205;
    value5 = scratch7 + (value4 * 20u);
    value4 = scratch7;
    do {
        canvasopacity = canvasview{canvas}.opacity();
        canvasview{canvas}.savetransform(scratch9, 24);
        value26 = load<F32>(value4, 12);
        store<F32>(value4, 12, (F32((value48 * F64(value26)))));
        value25 = load<F32>(value4, 8);
        value34 = ((value25 * elapsed) / 1000.0f) + load<F32>(value4, 0);
        store<F32>(value4, 0, value34);
        value37 = ((value26 * elapsed) / 1000.0f) + load<F32>(value4, 4);
        store<F32>(value4, 4, value37);
        store<F32>(value4, 8, (F32((value48 * F64(value25)))));
        value44 = F64(load<F32>(value4, 16));
        value36 = F32((value44 * 0.1));
        value44 = trigsine((value44 * 3.141592653589793));
        decimal0 = value44;
        if (decimal0 != 1.0) {
            value44 = canvasopacity * value44;
            minimum6 = __builtin_wasm_min_f64(value44, 1.0);
            value44 = U32(value44 < 0.0) ? 0.0 : minimum6;
            canvasview{canvas}.setopacity(value44);
            setopacity(canvasview{canvas}.id(), F32(value44));
            value34 = load<F32>(value4, 0);
            value37 = load<F32>(value4, 4);
        }
        value25 = canvasview{canvas}.translatey();
        canvasb7 = canvasview{canvas}.b();
        canvasd5 = canvasview{canvas}.d();
        value31 = value25 + ((canvasb7 * value34) + (value37 * canvasd5));
        canvasview{canvas}.settranslatey(value31);
        value27 = value25 * 0.0f;
        value33 = value27 + (canvasd5 + (canvasb7 * 0.0f));
        canvasview{canvas}.setd(value33);
        value26 = canvasview{canvas}.translatex();
        value25 = value26 * 0.0f;
        canvasa6 = canvasview{canvas}.a();
        value29 = canvasview{canvas}.c();
        value35 = value25 + ((canvasa6 * 0.0f) + value29);
        canvasview{canvas}.setc(value35);
        value28 = value27 + (canvasb7 + (canvasd5 * 0.0f));
        canvasview{canvas}.setb(value28);
        value27 = value26 + ((canvasa6 * value34) + (value37 * value29));
        canvasview{canvas}.settranslatex(value27);
        value32 = value25 + (canvasa6 + (value29 * 0.0f));
        canvasview{canvas}.seta(value32);
        value25 = load<F32>(value4, 16);
        canvasview{canvas}.setdirty(1u);
        canvasview{canvas}.settranslatey((value31 + ((value28 * 0.0f) + (value33 * 0.0f))));
        canvasview{canvas}.settranslatex((value27 + ((value32 * 0.0f) + (value35 * 0.0f))));
        value45 = F64(value25) * 12.566370614359172;
        value44 = trigsine(value45);
        value26 = value31 * 0.0f;
        value30 = F32(trigcosine(value45));
        value29 = F32(value44);
        canvasview{canvas}.setd((value26 + ((value33 * value30) - (value28 * value29))));
        value25 = value27 * 0.0f;
        canvasview{canvas}.setc((value25 + ((value35 * value30) - (value32 * value29))));
        canvasview{canvas}.setb((value26 + ((value28 * value30) + (value33 * value29))));
        canvasview{canvas}.seta((value25 + ((value32 * value30) + (value35 * value29))));
        applytransform(canvas);
        value25 = value36 * -0.5f;
        fillrect(canvasview{canvas}.id(), value25, value25, value36, value36);
        store<F32>(value4, 16, (F32((F64(load<F32>(value4, 16)) - value46))));
        canvasview{canvas}.restoretransform(scratch9, 24);
        canvasview{canvas}.setdirty(1u);
        minimum7 = __builtin_wasm_min_f64(canvasopacity, 1.0);
        value44 = U32(canvasopacity < 0.0) ? 0.0 : minimum7;
        canvasview{canvas}.setopacity(value44);
        setopacity(canvasview{canvas}.id(), F32(value44));
        value4 = value4 + 20u;
        word0 = value4;
    } while (word0 != value5);
    value5 = load<U16>(scratch8, 32);
    value10 = scratch7 + (value5 * 20u);
    value4 = scratch7;
    if (!value5) goto done208;
    do {
        if (load<F32>(value4, 16) <= 0.0f) goto done208;
        value4 = value4 + 20u;
        word0 = value4;
    } while (word0 != value10);
    value5 = value10;
    goto done205;
done208:;
    if (value4 == value10) {
        value5 = value4;
        goto done205;
    }
    scratch6 = value4 + 20u;
    word1 = scratch6;
    if (value10 == word1) {
        value5 = value4;
        goto done205;
    }
    value5 = value4;
    do {
        if (!U32(load<F32>(value4, 36) <= 0.0f)) {
            store<U64>(value5, 0, load<U64>(scratch6, 0));
            store<U32>(value5, 16, load<U32>(scratch6, 16));
            store<U64>(value5, 8, load<U64>(scratch6, 8));
            value5 = value5 + 20u;
        }
        value4 = scratch6;
        scratch6 = value4 + 20u;
        word0 = scratch6;
    } while (word0 != value10);
done205:;
    store<U16>(scratch8, 32, (sdiv<S32>((value5 - scratch7), 20u)));
    if (!(!load<U8>(5447984u, 0))) goto branch214;
    scratch7 = 0u;
    scratch6 = clientmem::pushframe(432);
    store<U32>(5443652u, 0, 5443588u);
    store<U32>(5443576u, 0, 5443544u);
    store<U32>(5443532u, 0, 5443276u);
    store<U32>(5443676u, 0, 4294967295u);
    store<U64>(5443656u, 0, 137438953472ull);
    store<U64>(5443580u, 0, 274877906944ull);
    store<U64>(5443536u, 0, 274877906944ull);
    store<U32>(5444088u, 0, 32u);
    store<U32>(5444080u, 0, 5444016u);
    store<U32>(5444012u, 0, 64u);
    store<U32>(5444004u, 0, 5443972u);
    store<U32>(5443968u, 0, 64u);
    store<U32>(5443960u, 0, 5443704u);
    store<U64>(5443668u, 0, 4ull);
    store<U8>(5443682u, 0, 0u);
    store<U16>(5443680u, 0, 0u);
    store<U16>(5443664u, 0, 0u);
    store<U16>(5444109u, 0, 0u);
    store<U8>(5443700u, 0, 0u);
    store<U8>(5443696u, 0, 0u);
    store<U8>(5443692u, 0, 0u);
    store<U8>(5443684u, 0, 0u);
    store<U64>(5444100u, 0, 18446744069414584320ull);
    store<U32>(5444096u, 0, 4u);
    store<U32>(5444388u, 0, 5444132u);
    store<U32>(5444396u, 0, 64u);
    store<U32>(5444432u, 0, 5444400u);
    store<U32>(5444440u, 0, 64u);
    store<U32>(5444508u, 0, 5444444u);
    store<U32>(5444516u, 0, 32u);
    store<U8>(5444108u, 0, 0u);
    store<U16>(5444092u, 0, 0u);
    store<U32>(5444084u, 0, 0u);
    store<U32>(5444008u, 0, 0u);
    store<U32>(5443964u, 0, 0u);
    store<U16>(5444537u, 0, 0u);
    store<U8>(5444128u, 0, 0u);
    store<U8>(5444124u, 0, 0u);
    store<U8>(5444120u, 0, 0u);
    store<U8>(5444112u, 0, 0u);
    store<U64>(5444528u, 0, 18446744069414584320ull);
    store<U8>(5444536u, 0, 0u);
    store<U16>(5444520u, 0, 0u);
    store<U32>(5444512u, 0, 0u);
    store<U32>(5444436u, 0, 0u);
    store<U32>(5444392u, 0, 0u);
    store<U32>(5444944u, 0, 32u);
    store<U32>(5444936u, 0, 5444872u);
    store<U32>(5444868u, 0, 64u);
    store<U32>(5444860u, 0, 5444828u);
    store<U32>(5444824u, 0, 64u);
    store<U32>(5444816u, 0, 5444560u);
    store<U32>(5444524u, 0, 4u);
    store<U16>(5444965u, 0, 0u);
    store<U8>(5444556u, 0, 0u);
    store<U8>(5444552u, 0, 0u);
    store<U8>(5444548u, 0, 0u);
    store<U8>(5444540u, 0, 0u);
    store<U64>(5444956u, 0, 18446744069414584320ull);
    store<U8>(5444964u, 0, 0u);
    store<U16>(5444948u, 0, 0u);
    store<U32>(5444940u, 0, 0u);
    store<U32>(5444864u, 0, 0u);
    store<U32>(5444820u, 0, 0u);
    store<U32>(5445372u, 0, 32u);
    store<U32>(5445364u, 0, 5445300u);
    store<U32>(5445296u, 0, 64u);
    store<U32>(5445288u, 0, 5445256u);
    store<U32>(5445252u, 0, 64u);
    store<U32>(5445244u, 0, 5444988u);
    store<U32>(5444952u, 0, 4u);
    store<U16>(5445393u, 0, 0u);
    store<U8>(5444984u, 0, 0u);
    store<U8>(5444980u, 0, 0u);
    store<U8>(5444976u, 0, 0u);
    store<U8>(5444968u, 0, 0u);
    store<U64>(5445384u, 0, 18446744069414584320ull);
    store<U8>(5445392u, 0, 0u);
    store<U16>(5445376u, 0, 0u);
    store<U32>(5445368u, 0, 0u);
    store<U32>(5445292u, 0, 0u);
    store<U32>(5445248u, 0, 0u);
    store<U32>(5445800u, 0, 32u);
    store<U32>(5445792u, 0, 5445728u);
    store<U32>(5445724u, 0, 64u);
    store<U32>(5445716u, 0, 5445684u);
    store<U32>(5445680u, 0, 64u);
    store<U32>(5445672u, 0, 5445416u);
    store<U32>(5445380u, 0, 4u);
    store<U16>(5445821u, 0, 0u);
    store<U8>(5445412u, 0, 0u);
    store<U8>(5445408u, 0, 0u);
    store<U8>(5445404u, 0, 0u);
    store<U8>(5445396u, 0, 0u);
    store<U64>(5445812u, 0, 18446744069414584320ull);
    store<U8>(5445820u, 0, 0u);
    store<U16>(5445804u, 0, 0u);
    store<U32>(5445796u, 0, 0u);
    store<U32>(5445720u, 0, 0u);
    store<U32>(5445676u, 0, 0u);
    store<U32>(5446228u, 0, 32u);
    store<U32>(5446220u, 0, 5446156u);
    store<U32>(5446152u, 0, 64u);
    store<U32>(5446144u, 0, 5446112u);
    store<U32>(5446108u, 0, 64u);
    store<U32>(5446100u, 0, 5445844u);
    store<U32>(5445808u, 0, 4u);
    store<U16>(5446249u, 0, 0u);
    store<U8>(5445840u, 0, 0u);
    store<U8>(5445836u, 0, 0u);
    store<U8>(5445832u, 0, 0u);
    store<U8>(5445824u, 0, 0u);
    store<U64>(5446240u, 0, 18446744069414584320ull);
    store<U8>(5446248u, 0, 0u);
    store<U16>(5446232u, 0, 0u);
    store<U32>(5446224u, 0, 0u);
    store<U32>(5446148u, 0, 0u);
    store<U32>(5446104u, 0, 0u);
    store<U32>(5446656u, 0, 32u);
    store<U32>(5446648u, 0, 5446584u);
    store<U32>(5446580u, 0, 64u);
    store<U32>(5446572u, 0, 5446540u);
    store<U32>(5446536u, 0, 64u);
    store<U32>(5446528u, 0, 5446272u);
    store<U32>(5446236u, 0, 4u);
    store<U16>(5446677u, 0, 0u);
    store<U8>(5446268u, 0, 0u);
    store<U8>(5446264u, 0, 0u);
    store<U8>(5446260u, 0, 0u);
    store<U8>(5446252u, 0, 0u);
    store<U64>(5446668u, 0, 18446744069414584320ull);
    store<U8>(5446676u, 0, 0u);
    store<U16>(5446660u, 0, 0u);
    store<U32>(5446652u, 0, 0u);
    store<U32>(5446576u, 0, 0u);
    store<U32>(5446532u, 0, 0u);
    store<U32>(5447084u, 0, 32u);
    store<U32>(5447076u, 0, 5447012u);
    store<U32>(5447008u, 0, 64u);
    store<U32>(5447000u, 0, 5446968u);
    store<U32>(5446964u, 0, 64u);
    store<U32>(5446956u, 0, 5446700u);
    store<U32>(5446664u, 0, 4u);
    store<U16>(5447105u, 0, 0u);
    store<U8>(5446696u, 0, 0u);
    store<U8>(5446692u, 0, 0u);
    store<U8>(5446688u, 0, 0u);
    store<U8>(5446680u, 0, 0u);
    store<U64>(5447096u, 0, 18446744069414584320ull);
    store<U8>(5447104u, 0, 0u);
    store<U16>(5447088u, 0, 0u);
    store<U32>(5447080u, 0, 0u);
    store<U32>(5447004u, 0, 0u);
    store<U32>(5446960u, 0, 0u);
    store<U32>(5447512u, 0, 32u);
    store<U32>(5447504u, 0, 5447440u);
    store<U32>(5447436u, 0, 64u);
    store<U32>(5447428u, 0, 5447396u);
    store<U32>(5447392u, 0, 64u);
    store<U32>(5447384u, 0, 5447128u);
    store<U32>(5447092u, 0, 4u);
    store<U16>(5447533u, 0, 0u);
    store<U8>(5447124u, 0, 0u);
    store<U8>(5447120u, 0, 0u);
    store<U8>(5447116u, 0, 0u);
    store<U8>(5447108u, 0, 0u);
    store<U64>(5447524u, 0, 18446744069414584320ull);
    store<U8>(5447532u, 0, 0u);
    store<U16>(5447516u, 0, 0u);
    store<U32>(5447508u, 0, 0u);
    store<U32>(5447432u, 0, 0u);
    store<U32>(5447388u, 0, 0u);
    store<U32>(5447940u, 0, 32u);
    store<U32>(5447932u, 0, 5447868u);
    store<U32>(5447864u, 0, 64u);
    store<U32>(5447856u, 0, 5447824u);
    store<U32>(5447820u, 0, 64u);
    store<U32>(5447812u, 0, 5447556u);
    store<U32>(5447520u, 0, 4u);
    store<U16>(5447961u, 0, 0u);
    store<U8>(5447552u, 0, 0u);
    store<U8>(5447548u, 0, 0u);
    store<U8>(5447544u, 0, 0u);
    store<U8>(5447536u, 0, 0u);
    store<U64>(5447952u, 0, 18446744069414584320ull);
    store<U8>(5447960u, 0, 0u);
    store<U16>(5447944u, 0, 0u);
    store<U32>(5447936u, 0, 0u);
    store<U32>(5447860u, 0, 0u);
    store<U32>(5447816u, 0, 0u);
    store<U32>(5447948u, 0, 4u);
    store<U8>(5447980u, 0, 0u);
    store<U8>(5447976u, 0, 0u);
    store<U8>(5447972u, 0, 0u);
    store<U8>(5447964u, 0, 0u);
    do {
        browserhooks403(scratch6, 5442844u, (F32((1.2 - (F64((F32(((F64(scratch7) * -0.1) + 1.0)))))))), 1u, 1u, 1.0f);
        word0 = owners516(((scratch7 * 428u) + 5443276u), scratch6);
        if (!load<U8>(scratch6, 424)) goto done216;
        value4 = load<U32>(scratch6, 420);
        word0 = value4;
        if (word0 == 4294967295u) goto done216;
        releasepathid(value4);
        store<U32>(scratch6, 420, 4294967295u);
    done216:;
        if (!load<U8>(scratch6, 416)) goto done217;
        value5 = load<U32>(scratch6, 408);
        word0 = value5;
        if (!word0) goto done217;
        value4 = load<U32>(value5, 0);
        store<U32>(value5, 0, (value4 - 1u));
        if (value4 != 1u) goto done217;
        indirect371((value5 + 4u));
        freeblock(value5);
    done217:;
        if (!(U32(load<U8>(scratch6, 384)) & 1u)) goto done218;
        value4 = load<U32>(scratch6, 376);
        word0 = value4;
        if (!word0) goto done218;
        freeblock(value4);
    done218:;
        if (!(U32(load<U8>(scratch6, 308)) & 1u)) goto done219;
        value4 = load<U32>(scratch6, 300);
        word0 = value4;
        if (!word0) goto done219;
        freeblock(value4);
    done219:;
        if (!(U32(load<U8>(scratch6, 264)) & 1u)) goto done220;
        value4 = load<U32>(scratch6, 256);
        word0 = value4;
        if (!word0) goto done220;
        freeblock(value4);
    done220:;
        ++scratch7;
        word0 = scratch7;
    } while (word0 != 11u);
    clientmem::popframe(scratch6, 432);
    store<U8>(5447984u, 0, 1u);
branch214:;
    value5 = 0u;
    scratch6 = 1u;
    do {
        canvasopacity2 = canvasview{canvas}.opacity();
        canvasview{canvas}.savetransform(scratch9, 24);
        value44 = canvasopacity2 * 0.5;
        minimum8 = __builtin_wasm_min_f64(value44, 1.0);
        value44 = U32(value44 < 0.0) ? 0.0 : minimum8;
        canvasview{canvas}.setopacity(value44);
        setopacity(canvasview{canvas}.id(), F32(value44));
        value45 = load<F64>(scratch8, 24);
        value44 = F64((F32(((F64(value5) * -0.1) + 1.0))));
        value36 = F32((1.2 - value44));
        store<F32>(canvas, 60, value36);
        canvasview{canvas}.setdirty(1u);
        value26 = canvasview{canvas}.translatey();
        canvasb8 = canvasview{canvas}.b();
        value35 = canvasb8 * 0.0f;
        canvasd6 = canvasview{canvas}.d();
        value32 = canvasd6 * 0.0f;
        canvasview{canvas}.settranslatey((value26 + (value35 + value32)));
        value25 = canvasview{canvas}.translatex();
        canvasa7 = canvasview{canvas}.a();
        value30 = canvasa7 * 0.0f;
        value29 = canvasview{canvas}.c();
        value27 = value29 * 0.0f;
        canvasview{canvas}.settranslatex((value25 + (value30 + value27)));
        value26 = value26 * 0.0f;
        real3 = canvasd6;
        value28 = F32((((trigsine((value45 * 0.01))) * 0.05) + value44));
        canvasview{canvas}.setd((value26 + (value35 + (real3 * value28))));
        value25 = value25 * 0.0f;
        canvasview{canvas}.setc((value25 + (value30 + (value29 * value28))));
        canvasview{canvas}.setb((value26 + ((canvasb8 * value28) + value32)));
        canvasview{canvas}.seta((value25 + ((canvasa7 * value28) + value27)));
        setlinewidth(canvasview{canvas}.id(), value36);
        value44 = load<F64>(scratch8, 24);
        canvasview{canvas}.setdirty(1u);
        value26 = canvasview{canvas}.translatey();
        canvasb9 = canvasview{canvas}.b();
        canvasd7 = canvasview{canvas}.d();
        canvasview{canvas}.settranslatey((value26 + ((canvasb9 * 0.0f) + (canvasd7 * 0.0f))));
        value25 = canvasview{canvas}.translatex();
        value29 = canvasview{canvas}.a();
        value27 = canvasview{canvas}.c();
        canvasview{canvas}.settranslatex((value25 + ((value29 * 0.0f) + (value27 * 0.0f))));
        value45 = values453((value44 * (F64(S32(scratch6)) * 0.003)), 6.283185307179586);
        value44 = trigsine(value45);
        value26 = value26 * 0.0f;
        value28 = F32(trigcosine(value45));
        value32 = F32(value44);
        canvasview{canvas}.setd((value26 + ((canvasd7 * value28) - (canvasb9 * value32))));
        value25 = value25 * 0.0f;
        canvasview{canvas}.setc((value25 + ((value27 * value28) - (value29 * value32))));
        canvasview{canvas}.setb((value26 + ((canvasb9 * value28) + (canvasd7 * value32))));
        canvasview{canvas}.seta((value25 + ((value29 * value28) + (value27 * value32))));
        store<U8>(scratch9, 14, U32(load<U8>(scratch8, 14)));
        store<U16>(scratch9, 12, U32(load<U16>(scratch8, 12)));
        setfillcolor(canvas, (scratch9 + 12u));
        scratch7 = (value5 * 428u) + 5443276u;
        value4 = owners382(scratch7);
        word0 = value4;
        if (load<U32>(word0, 0) != 4294967295u) {
            applytransform(canvas);
            canvasid5 = canvasview{canvas}.id();
            word1 = load<U32>(value4, 0);
            fillstoredpath(canvasid5, word1, U32(!load<U8>(scratch7, 388)));
        }
        canvasview{canvas}.setmatrixab(load<U64>(scratch9, 24));
        canvasview{canvas}.settranslationbits(load<U64>(scratch9, 40));
        canvasview{canvas}.setmatrixcd(load<U64>(scratch9, 32));
        canvasview{canvas}.setdirty(1u);
        minimum9 = __builtin_wasm_min_f64(canvasopacity2, 1.0);
        value44 = U32(canvasopacity2 < 0.0) ? 0.0 : minimum9;
        canvasview{canvas}.setopacity(value44);
        setopacity(canvasview{canvas}.id(), F32(value44));
        scratch6 = 0u - scratch6;
        ++value5;
        word0 = value5;
    } while (word0 != 11u);
    canvasview{canvas}.setmatrixab(load<U64>(scratch9, 160));
    canvasview{canvas}.settranslationbits(load<U64>(scratch9, 176));
    canvasview{canvas}.setmatrixcd(load<U64>(scratch9, 168));
    canvasview{canvas}.setdirty(1u);
    clientmem::popframe(scratch9, 208);
    value10 = 0u;
    goto done27;
branch123:;
    value10 = 0u;
    value14 = load<U32>(state, 68);
    word0 = value14;
    if (!word0) goto done27;
    scratch8 = clientmem::pushframe(400);
    worldlayers855(scratch8, value14, F64(elapsed));
    if (!((load<U32>(scratch8, 24) - 9u) <= 4u)) goto branch223;
    if (!load<U8>(5329064u, 0)) {
        store<U64>(5328892u, 0, 1065353216ull);
        store<U8>(5328880u, 0, 1u);
        store<U64>(5328872u, 0, 0ull);
        store<U64>(5328864u, 0, 4575657221408423936ull);
        store<U64>(5328856u, 0, 1065353216ull);
        store<U64>(5328848u, 0, 0ull);
        store<U64>(5328840u, 0, 4575657221408423936ull);
        store<U64>(5328832u, 0, 1065353216ull);
        store<U64>(5328944u, 0, 4575657221408423936ull);
        store<U64>(5328936u, 0, 1065353216ull);
        store<U64>(5328928u, 0, 0ull);
        store<U64>(5328920u, 0, 4575657221408423936ull);
        store<U64>(5328912u, 0, 1065353216ull);
        store<U32>(5328904u, 0, 1092616192u);
        store<U8>(5328888u, 0, 0u);
        store<U32>(5328884u, 0, 0u);
        store<U16>(5328900u, 0, 0u);
        store<U16>(5328908u, 0, 0u);
        store<U64>(5328960u, 0, 0ull);
        store<U64>(5328952u, 0, 0ull);
        store<U32>(5329016u, 0, 1148846080u);
        store<U64>(5328968u, 0, 18446744073709551615ull);
        store<U64>(5329028u, 0, 0ull);
        store<U16>(5329020u, 0, 256u);
        store<U64>(5329000u, 0, 4607182418800017408ull);
        store<U8>(5329024u, 0, 0u);
        store<U8>(5329009u, 0, 0u);
        store<U32>(5328992u, 0, 0u);
        store<U8>(5328988u, 0, 0u);
        store<U8>(5328980u, 0, 0u);
        store<U8>(5328976u, 0, 0u);
        value44 = clockms();
        store<U64>(5329056u, 0, 18446744069414584321ull);
        store<U64>(5329048u, 0, 4294967296ull);
        store<F64>(5329040u, 0, value44);
        store<U8>(5329064u, 0, 1u);
    }
    value45 = canvasview{canvas}.opacity();
    value44 = value45 * 0.3;
    minimum10 = __builtin_wasm_min_f64(value44, 1.0);
    value44 = U32(value44 < 0.0) ? 0.0 : minimum10;
    canvasview{canvas}.setopacity(value44);
    setopacity(canvasview{canvas}.id(), F32(value44));
    value26 = load<F32>(scratch8, 4);
    value25 = value26 * -2.5f;
    value27 = value26 * 1.5f;
    value4 = value25 > value27;
    value38 = value4 ? value27 : value25;
    value41 = (value4 ? value25 : value27) - value38;
    value25 = value26 * -1.5f;
    value4 = value25 > value27;
    value39 = value4 ? value27 : value25;
    value35 = value4 ? value25 : value27;
    if (!canvasview{canvas}.hasparent()) {
        value34 = canvasview{canvas}.d();
        value33 = canvasview{canvas}.c();
        value31 = canvasview{canvas}.b();
        real0 = canvasview{canvas}.a();
        goto done225;
    }
    value28 = load<F32>(canvas, 100) * 0.0f;
    value32 = load<F32>(canvas, 84);
    value26 = canvasview{canvas}.c();
    value31 = load<F32>(canvas, 92);
    value25 = canvasview{canvas}.d();
    value34 = value28 + ((value32 * value26) + (value31 * value25));
    value30 = load<F32>(canvas, 96) * 0.0f;
    value29 = load<F32>(canvas, 80);
    value27 = load<F32>(canvas, 88);
    value33 = value30 + ((value29 * value26) + (value27 * value25));
    value26 = canvasview{canvas}.a();
    value25 = canvasview{canvas}.b();
    value31 = value28 + ((value32 * value26) + (value31 * value25));
    real0 = value30 + ((value29 * value26) + (value27 * value25));
done225:;
    value29 = real0;
    value42 = value35 - value39;
    value26 = __builtin_fabsf(value33);
    value25 = __builtin_fabsf(value31);
    value27 = U32(value25 < value26) ? value26 : value25;
    value26 = __builtin_fabsf(value34);
    value25 = __builtin_fabsf(value29);
    value25 = U32(value25 < value26) ? value26 : value25;
    value40 = U32(value25 < value27) ? value27 : value25;
    value43 = value41 * value40;
    if (__builtin_fabsf(value43) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value43);
        goto done227;
    }
    word0 = 2147483648u;
done227:;
    value5 = word0;
    value4 = U32(S32(word0) > 1);
    scratch7 = value4 ? value5 : 1u;
    value36 = value42 * value40;
    if (__builtin_fabsf(value36) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value36);
        goto done229;
    }
    word0 = 2147483648u;
done229:;
    value4 = word0;
    value5 = U32(U32(S32(value4) > 1) ? word0 : 1u);
    value4 = load<U32>(5329060u, 0);
    word0 = value4;
    if (word0 != 4294967295u) {
        if (value5 == load<U32>(5329052u, 0)) {
            if (load<U32>(5329056u, 0) == scratch7) goto done231;
        }
        resizecanvas(value4, value5, scratch7);
        store<U32>(5329056u, 0, scratch7);
        store<U32>(5329052u, 0, value5);
        registercanvas(5328832u);
        goto done231;
    }
    newcanvas(5328832u, value5, scratch7);
done231:;
    resetcanvas(5328832u);
    savecanvas(load<U32>(5329060u, 0));
    scratch7 = copymemory(((scratch8 + 40u) | 4u), 5328832u, 184u);
    resetcanvas(5328832u);
    store<U8>(5328880u, 0, 1u);
    value25 = load<F32>(5328852u, 0);
    value30 = load<F32>(5328836u, 0);
    value29 = value30 * 0.0f;
    value27 = load<F32>(5328844u, 0);
    value26 = value27 * 0.0f;
    value28 = value25 + (value29 + value26);
    value25 = value25 * 0.0f;
    value33 = value25 + ((value30 * value40) + value26);
    value32 = -value39;
    value35 = value25 + (value29 + (value40 * value27));
    store<F32>(5328852u, 0, (value28 + ((value33 * value32) - (value35 * value38))));
    value25 = load<F32>(5328848u, 0);
    value31 = load<F32>(5328832u, 0);
    value30 = value31 * 0.0f;
    value29 = load<F32>(5328840u, 0);
    value26 = value29 * 0.0f;
    value27 = value25 + (value30 + value26);
    value25 = value25 * 0.0f;
    value31 = value25 + ((value31 * value40) + value26);
    value29 = value25 + (value30 + (value40 * value29));
    store<F32>(5328848u, 0, (value27 + ((value31 * value32) - (value29 * value38))));
    value26 = value28 * 0.0f;
    store<F32>(5328844u, 0, (value26 + ((value33 * 0.0f) + value35)));
    value25 = value27 * 0.0f;
    store<F32>(5328840u, 0, (value25 + ((value31 * 0.0f) + value29)));
    store<F32>(5328836u, 0, (value26 + (value33 + (value35 * 0.0f))));
    store<F32>(5328832u, 0, (value25 + (value31 + (value29 * 0.0f))));
    value4 = scratch8 + 272u;
    word0 = copymemory(value4, (value14 + 272u), 128u);
    store<U64>(scratch8, 256, load<U64>(scratch8, 24));
    store<U32>(scratch8, 264, load<U32>(scratch8, 32));
    store<U64>(scratch8, 248, load<U64>(scratch8, 16));
    store<U64>(scratch8, 240, load<U64>(scratch8, 8));
    store<U32>(scratch8, 256, 0u);
    store<U64>(scratch8, 232, load<U64>(scratch8, 0));
    paths616(5328832u, value4, (scratch8 + 232u));
    value5 = 4294967295u;
    if (load<U32>(5329060u, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid6 = canvasview{canvas}.id();
        drawcanvasregion(canvasid6, load<U32>(5329060u, 0), 0.0f, 0.0f, value36, value43, value39, value38, value42, value41);
        store<F64>(5329040u, 0, clockms());
        value5 = load<U32>(5329060u, 0);
    }
    word0 = copymemory(5328832u, scratch7, 178u);
    beginpath(value5);
    restorecanvas(load<U32>(5329060u, 0));
    minimum11 = __builtin_wasm_min_f64(value45, 1.0);
    value44 = U32(value45 < 0.0) ? 0.0 : minimum11;
    canvasview{canvas}.setopacity(value44);
    setopacity(canvasview{canvas}.id(), F32(value44));
branch223:;
    paths616(canvas, (value14 + 272u), scratch8);
    renderer::worldparticles::emitlivingplayerparticles(value14);
    clientmem::popframe(scratch8, 400);
done27:;
    renderer::worldparticles::updatestyleparticles(entity, value21, value22, value23, value10);
    value10 = load<U32>(entity, 116);
    word0 = value10;
    if (!word0) goto done253;
    word0 = load<U32>(entity, 112);
    word1 = (value10 - 1u) & value19;
    scratch7 = __builtin_popcountg(value10);
    word2 = scratch7;
    if (word2 <= 1u) goto done254;
    word1 = value19;
    if (value10 > value19) goto done254;
    word1 = urem(value19, value10);
done254:;
    scratch6 = word1;
    value4 = load<U32>((word0 + (word1 << 2)), 0u);
    word0 = value4;
    if (!word0) goto done253;
    value5 = load<U32>(value4, 0);
    word0 = value5;
    if (!word0) goto done253;
    if (scratch7 <= 1u) {
        scratch7 = value10 - 1u;
        do {
            value4 = load<U32>(value5, 4);
            word1 = value4;
            if (value19 != word1) {
                if ((value4 & scratch7) == scratch6) goto done258;
                goto done253;
            }
            if (load<U32>(value5, 8) == state) goto done255;
        done258:;
            value5 = load<U32>(value5, 0);
        } while (value5);
        goto done253;
    }
    do {
        value4 = load<U32>(value5, 4);
        word1 = value4;
        if (value19 != word1) {
            if (value4 >= value10) {
                word0 = urem(value4, value10);
                goto done263;
            }
            word0 = value4;
        done263:;
            if (word0 == scratch6) goto done261;
            goto done253;
        }
        if (load<U32>(value5, 8) == state) goto done255;
    done261:;
        value5 = load<U32>(value5, 0);
    } while (value5);
    goto done253;
done255:;
    value4 = value5;
    do {
        value4 = load<U32>(value4, 0);
        word0 = value4;
        if (!word0) {
            value4 = 0u;
            goto done265;
        }
    } while (load<U32>(value4, 8) == state);
done265:;
    if (value4 == value5) goto done253;
    do {
        scratch7 = load<U32>(value5, 12);
        state = load<U32>(scratch7, 80);
        if (state) {
            if (!(U32(load<U8>(state, 13)) & 2u)) goto done268;
        }
        drawworldentity(entity, canvas, scratch7, elapsed);
    done268:;
        value5 = load<U32>(value5, 0);
        word0 = value5;
    } while (word0 != value4);
done253:;
    store<U8>(value21, 24, 0u);
    entity = copymemory(canvas, value24, 178u);
    beginpath(load<U32>(entity, 228));
    restorecanvas(load<U32>(entity, 228));
done7:;
    clientmem::popframe(frame, 272);
}

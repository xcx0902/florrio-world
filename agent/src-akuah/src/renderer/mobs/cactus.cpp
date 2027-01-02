#include "functions.hpp"

// 世界繪製共用類型：cactus

// 原函式 7370
void artcactus(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, word0, word1;
    U32 canvasid;
    U32 canvasid2;
    F64 value12 = 0, value13 = 0, value14 = 0, decimal1;
    F64 time_ms;
    F64 maximum;
    F32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    F32 canvasa;
    F32 canvastranslatey;
    F32 canvasd;
    F32 value21 = 0, value22 = 0, real0, real1;
    U64 wide1;
    frame = clientmem::pushframe(464);
    if (entity) {
        value5 = entities::entityview{entity}.radius();
        word0 = value5;
        if (!entities::radiusview{word0}.interpolating()) {
            real0 = entities::radiusview{value5}.target();
            goto done3;
        }
        time_ms = clockms();
        real0 = entities::radiusview{value5}.target();
        elapsed = entities::radiusview{value5}.start();
        decimal1 = (time_ms - entities::radiusview{value5}.starttime()) / 120.0;
        maximum = __builtin_wasm_max_f64(decimal1, 0.0);
        real0 = F32((((F64((real0 - elapsed))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(elapsed)));
        goto done3;
    }
    word1 = load<U32>(body, 0);
    word1 = load<U32>(word1, 48);
    real0 = reinterpret_cast<F32(*)(U32)>(word1)(body);
done3:;
    elapsed = real0 * 1.0499999523162842f;
    value12 = (F64(elapsed) / 7.0) + 3.0;
    if (U32(value12 < 4294967296.0) & U32(value12 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value12);
        goto done2;
    }
    word0 = 0u;
done2:;
    value8 = word0;
    value9 = body + 8u;
    if (load<U8>(body, 436)) goto done7;
    store<U8>(body, 436, 1u);
    store<U8>(body, 414, 0u);
    store<U32>(body, 384, (body + 320u));
    value7 = body + 308u;
    store<U32>(value7, 0, (body + 276u));
    value10 = body + 264u;
    store<U32>(value10, 0, value9);
    store<U16>(body, 412, 0u);
    store<U32>(body, 408, 4294967295u);
    store<U16>(body, 396, 0u);
    store<U64>(body, 388, 137438953472ull);
    store<U64>(body, 312, 274877906944ull);
    store<U64>(body, 268, 274877906944ull);
    store<U8>(body, 432, 0u);
    store<U8>(body, 428, 0u);
    store<U8>(body, 424, 0u);
    store<U8>(body, 416, 0u);
    store<U64>(body, 400, 4ull);
    value12 = F64(value8);
    value5 = 0u;
    do {
        value16 = F32(((F64(value5) * 6.283185307179586) / value12));
        value15 = elapsed * sinef(value16);
        value16 = elapsed * cosinef(value16);
        if (!value5) {
            store<F32>(frame, 36, value15);
            store<F32>(frame, 32, value16);
            value6 = load<U32>(body, 312);
            if (!value6) goto done16;
            word0 = (value6 + load<U32>(value7, 0)) - 1u;
            if (load<U8>(word0, 0)) goto done16;
            value6 = load<U32>(body, 268);
            if (!value6) goto done10;
            word0 = (load<U32>(value10, 0) + (value6 << 3)) - 8u;
            store<U64>(word0, 0, load<U64>(frame, 32));
            goto done15;
        done16:;
            store<U32>(body, 408, load<U32>(body, 268));
            browserhooks395(value10, (frame + 32u));
            store<U8>(frame, 463, 0u);
            browserhooks380(value7, (frame + 463u));
            if (((U32(load<U8>(body, 412)) - 1u) & 255u) <= 1u) {
                store<U8>(body, 412, 0u);
            }
            store<U32>(body, 400, 4u);
        done15:;
            if (load<U8>(body, 424)) {
                value6 = load<U32>(body, 416);
                if (!value6) goto done19;
                value11 = load<U32>(value6, 0);
                store<U32>(value6, 0, (value11 - 1u));
                if (value11 != 1u) goto done19;
                indirect371((value6 + 4u));
                freeblock(value6);
            done19:;
                store<U8>(body, 424, 0u);
            }
            if (!load<U8>(body, 432)) goto done11;
            value6 = load<U32>(body, 428);
            if (value6 != 4294967295u) goto done13;
            goto done12;
        }
        recordwriters387(value9);
        value6 = browserhooks421(value10, 2u);
        wide1 = U64(U32(__builtin_bit_cast(U32, value16)));
        store<U64>(value6, 8, (wide1 | (U64(U32(__builtin_bit_cast(U32, value15))) << (32ull & 63))));
        real1 = value15;
        value15 = F32((((F64((value5 - 1u))) * 6.283185307179586) / value12));
        store<F32>(value6, 4, (F32(((F64((real1 + (elapsed * sinef(value15))))) * 0.45))));
        store<F32>(value6, 0, (F32(((F64((value16 + (elapsed * cosinef(value15))))) * 0.45))));
        store<U8>(frame, 32, 2u);
        browserhooks380(value7, (frame + 32u));
        store<U32>(body, 404, (load<U32>(body, 404) | 2u));
        if (load<U8>(body, 424)) {
            value6 = load<U32>(body, 416);
            if (!value6) goto done21;
            value11 = load<U32>(value6, 0);
            store<U32>(value6, 0, (value11 - 1u));
            if (value11 != 1u) goto done21;
            indirect371((value6 + 4u));
            freeblock(value6);
        done21:;
            store<U8>(body, 424, 0u);
        }
        if (!load<U8>(body, 432)) goto done11;
        value6 = load<U32>(body, 428);
        if (value6 == 4294967295u) goto done12;
    done13:;
        releasepathid(value6);
        store<U32>(body, 428, 4294967295u);
    done12:;
        store<U8>(body, 432, 0u);
    done11:;
        ++value5;
        word1 = value5;
    } while (value8 >= word1);
    goto done8;
done10:;
    __builtin_trap();
done8:;
    value5 = load<U32>(body, 312);
    word0 = value5;
    if (!word0) goto done22;
    word0 = (value5 + load<U32>(value7, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done22;
    recordwriters387(value9);
    store<U8>(frame, 32, 5u);
    browserhooks380(value7, (frame + 32u));
done22:;
    if (load<U8>(body, 424)) {
        value5 = load<U32>(body, 416);
        word0 = value5;
        if (!word0) goto done24;
        value6 = load<U32>(value5, 0);
        store<U32>(value5, 0, (value6 - 1u));
        if (value6 != 1u) goto done24;
        indirect371((value5 + 4u));
        freeblock(value5);
    done24:;
        store<U8>(body, 424, 0u);
    }
    if (load<U8>(body, 432)) {
        value5 = load<U32>(body, 428);
        word0 = value5;
        if (word0 != 4294967295u) {
            releasepathid(value5);
            store<U32>(body, 428, 4294967295u);
        }
        store<U8>(body, 432, 0u);
    }
    browserhooks403((frame + 32u), value9, 7.0f, 1u, 1u, 1.0f);
    value5 = body + 440u;
    if (load<U8>(body, 868)) {
        word0 = owners516(value5, (frame + 32u));
        value5 = U32(load<U8>(frame, 456));
        goto done27;
    }
    store<U64>(body, 700, 274877906944ull);
    value6 = body + 696u;
    store<U32>(value6, 0, value5);
    word0 = browserhooks502(value6, (frame + 288u));
    store<U64>(body, 744, 274877906944ull);
    value5 = body + 740u;
    store<U32>(value5, 0, (body + 708u));
    word0 = browserhooks501(value5, (frame + 332u));
    store<U64>(body, 820, 137438953472ull);
    value5 = body + 816u;
    store<U32>(value5, 0, (body + 752u));
    word0 = browserhooks500(value5, (frame + 408u));
    store<U32>(body, 843, load<U32>(frame, 435));
    store<U64>(body, 836, load<U64>(frame, 428));
    store<U64>(body, 828, load<U64>(frame, 420));
    store<U8>(body, 856, 0u);
    store<U8>(body, 848, 0u);
    if (load<U8>(frame, 448)) {
        value5 = load<U32>(frame, 440);
        store<U32>(frame, 440, 0u);
        store<U32>(body, 848, value5);
        value5 = U32(load<U16>(frame, 444));
        store<U8>(body, 856, 1u);
        store<U16>(body, 852, value5);
    }
    store<U8>(body, 864, 0u);
    store<U8>(body, 860, 0u);
    value5 = load<U8>(frame, 456);
    if (value5) {
        store<U32>(body, 860, load<U32>(frame, 452));
        store<U32>(frame, 452, 4294967295u);
        store<U8>(body, 864, 1u);
    }
    store<U8>(body, 868, 1u);
done27:;
    if (!(value5 & 255u)) goto done31;
    value5 = load<U32>(frame, 452);
    word0 = value5;
    if (word0 == 4294967295u) goto done31;
    releasepathid(value5);
    store<U32>(frame, 452, 4294967295u);
done31:;
    if (!load<U8>(frame, 448)) goto done32;
    value5 = load<U32>(frame, 440);
    word0 = value5;
    if (!word0) goto done32;
    value6 = load<U32>(value5, 0);
    store<U32>(value5, 0, (value6 - 1u));
    if (value6 != 1u) goto done32;
    indirect371((value5 + 4u));
    freeblock(value5);
done32:;
    if (!(U32(load<U8>(frame, 416)) & 1u)) goto done33;
    value5 = load<U32>(frame, 408);
    word0 = value5;
    if (!word0) goto done33;
    freeblock(value5);
done33:;
    if (!(U32(load<U8>(frame, 340)) & 1u)) goto done34;
    value5 = load<U32>(frame, 332);
    word0 = value5;
    if (!word0) goto done34;
    freeblock(value5);
done34:;
    if (!(U32(load<U8>(frame, 296)) & 1u)) goto done7;
    value5 = load<U32>(frame, 288);
    word0 = value5;
    if (!word0) goto done7;
    freeblock(value5);
done7:;
    if (!entity) {
        entity = 82u;
        value6 = 168u;
        word0 = 50u;
        goto done35;
    }
    value5 = frame + 32u;
    entity = entities::entityview{entity}.flash();
    composeflash(value5, entity);
    composeflash(value5, entity);
    value15 = 1.0f - (F32((F64(U32(load<U8>(frame, 35))) / 255.0)));
    value16 = ((value15 * 0.32156863808631897f) + (F32((F64(U32(load<U8>(frame, 34))) / 255.0)))) * 255.0f;
    real0 = value16;
    if (U32(real0 < 4294967296.0f) & U32(value16 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value16);
        goto done37;
    }
    word0 = 0u;
done37:;
    entity = word0;
    value16 = ((value15 * 0.658823549747467f) + (F32((F64(U32(load<U8>(frame, 33))) / 255.0)))) * 255.0f;
    real0 = value16;
    if (U32(real0 < 4294967296.0f) & U32(value16 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value16);
        goto done39;
    }
    word0 = 0u;
done39:;
    value6 = word0;
    value15 = ((value15 * 0.19607843458652496f) + (F32((F64(U32(load<U8>(frame, 32))) / 255.0)))) * 255.0f;
    real0 = value15;
    if (U32(real0 < 4294967296.0f) & U32(value15 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value15);
        goto done35;
    }
    word0 = 0u;
done35:;
    value7 = word0;
    if (value8) {
        value12 = F64(value8);
        value5 = 0u;
        do {
            canvasview{canvas}.savetransform(frame, 32);
            canvasview{canvas}.setdirty(1u);
            value15 = canvasview{canvas}.c();
            value13 = (F64(value5) * 6.283185307179586) / value12;
            value14 = trigsine(value13);
            value13 = trigcosine(value13);
            value16 = canvasview{canvas}.translatex();
            canvasa = canvasview{canvas}.a();
            value19 = value16 + ((canvasa * 0.0f) + (value15 * 0.0f));
            value20 = value19 * 0.0f;
            value21 = value16 * 0.0f;
            value16 = F32(value13);
            value22 = F32(value14);
            value18 = value21 + ((canvasa * value16) + (value15 * value22));
            value15 = value21 + ((value15 * value16) - (canvasa * value22));
            value17 = value15 * 0.0f;
            canvasview{canvas}.seta((value20 + (value18 + value17)));
            canvasview{canvas}.setc((value20 + ((value18 * 0.0f) + value15)));
            canvasview{canvas}.settranslatex((value19 + ((value18 * elapsed) + value17)));
            canvastranslatey = canvasview{canvas}.translatey();
            value15 = canvasview{canvas}.b();
            canvasd = canvasview{canvas}.d();
            value19 = canvastranslatey + ((value15 * 0.0f) + (canvasd * 0.0f));
            value20 = value19 * 0.0f;
            value21 = canvastranslatey * 0.0f;
            value18 = value21 + ((value15 * value16) + (canvasd * value22));
            value15 = value21 + ((canvasd * value16) - (value15 * value22));
            value16 = value15 * 0.0f;
            canvasview{canvas}.setb((value20 + (value18 + value16)));
            canvasview{canvas}.setd((value20 + ((value18 * 0.0f) + value15)));
            canvasview{canvas}.settranslatey((value19 + ((value18 * elapsed) + value16)));
            if (!(U32(load<U8>(6305028u, 0)) & 1u)) {
                store<U8>(6305028u, 0, 1u);
            }
            worldlayers2520(canvas, canvas, value15, 0u);
            canvasview{canvas}.restoretransform(frame, 32);
            canvasview{canvas}.setdirty(1u);
            ++value5;
            word0 = value5;
        } while (word0 != value8);
    }
    if (U32(canvasview{canvas}.linejoin()) != 1u) {
        canvasview{canvas}.setlinejoin(1u);
        setlinejoin(canvasview{canvas}.id(), 1u);
    }
    store<U8>(frame, 14, entity);
    store<U8>(frame, 25, value6);
    store<U8>(frame, 24, value7);
    store<U8>(frame, 26, entity);
    store<U16>(frame, 12, U32(load<U16>(frame, 24)));
    setfillcolor(canvas, (frame + 12u));
    value5 = owners382(value9);
    word0 = value5;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid = canvasview{canvas}.id();
        word1 = load<U32>(value5, 0);
        fillstoredpath(canvasid, word1, U32(!load<U8>(body, 396)));
    }
    word0 = frame;
    value12 = (__builtin_sqrt((F64(entity) / 255.0))) * 0.8999999985098839;
    value12 = values379(((value12 * value12) * 255.0));
    if (U32(value12 < 4294967296.0) & U32(value12 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value12);
        goto done47;
    }
    word1 = 0u;
done47:;
    entity = word1;
    store<U8>(word0, 10, word1);
    word0 = frame;
    value12 = (__builtin_sqrt((F64(value6) / 255.0))) * 0.8999999985098839;
    value12 = values379(((value12 * value12) * 255.0));
    if (U32(value12 < 4294967296.0) & U32(value12 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value12);
        goto done49;
    }
    word1 = 0u;
done49:;
    store<U8>(word0, 17, word1);
    word0 = frame;
    value12 = (__builtin_sqrt((F64(value7) / 255.0))) * 0.8999999985098839;
    value12 = values379(((value12 * value12) * 255.0));
    if (U32(value12 < 4294967296.0) & U32(value12 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value12);
        goto done51;
    }
    word1 = 0u;
done51:;
    store<U8>(word0, 16, word1);
    store<U8>(frame, 18, entity);
    store<U16>(frame, 8, U32(load<U16>(frame, 16)));
    setfillcolor(canvas, (frame + 8u));
    entity = owners382((body + 440u));
    if (load<U32>(entity, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid2 = canvasview{canvas}.id();
        word1 = load<U32>(entity, 0);
        fillstoredpath(canvasid2, word1, U32(!load<U8>(body, 828)));
    }
    clientmem::popframe(frame, 464);
}

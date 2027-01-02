#include "functions.hpp"

// 世界繪製共用類型：rock

// 原函式 7364
void artrock(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 value4 = 0, frame = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, word0, word1;
    U32 canvasid;
    U32 canvasid2;
    F64 value13 = 0, decimal1;
    F64 time_ms;
    F64 maximum;
    F32 value14 = 0, real0;
    frame = clientmem::pushframe(464);
    value9 = body + 8u;
    if (load<U8>(body, 436)) goto done3;
    store<U8>(body, 436, 1u);
    store<U8>(body, 414, 0u);
    store<U32>(body, 384, (body + 320u));
    value7 = body + 308u;
    store<U32>(value7, 0, (body + 276u));
    value12 = body + 264u;
    store<U32>(value12, 0, value9);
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
    if (entity) {
        value4 = entities::entityview{entity}.radius();
        if (!entities::radiusview{value4}.interpolating()) {
            real0 = entities::radiusview{value4}.target();
            goto done5;
        }
        time_ms = clockms();
        real0 = entities::radiusview{value4}.target();
        elapsed = entities::radiusview{value4}.start();
        decimal1 = (time_ms - entities::radiusview{value4}.starttime()) / 120.0;
        maximum = __builtin_wasm_max_f64(decimal1, 0.0);
        real0 = F32((((F64((real0 - elapsed))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(elapsed)));
        goto done5;
    }
    word1 = load<U32>(body, 0);
    word1 = load<U32>(word1, 48);
    real0 = reinterpret_cast<F32(*)(U32)>(word1)(body);
done5:;
    elapsed = real0;
    value13 = ((__builtin_sqrt((F64(real0) / 7.0))) * 1.889822365046136) + 3.0;
    if (U32(value13 < 4294967296.0) & U32(value13 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value13);
        goto done4;
    }
    word0 = 0u;
done4:;
    value11 = word0;
    if (entity) {
        value4 = entities::entityview{entity}.handle();
        word0 = (value4 & 32767u) ^ (value4 >> 15);
        goto done9;
    }
    word0 = 0u;
done9:;
    value4 = word0;
    if (!value11) goto done10;
    value4 = value4 ? value4 : 1u;
    value6 = udiv(value4, 44488u);
    value4 = ((value6 * 4294922808u) + value4) * 48271u;
    value6 = value6 * 3399u;
    value4 = U32(U32(value4 < value6) ? 2147483647u : 0u) + (value4 - value6);
    value6 = udiv(value4, 44488u);
    value8 = ((value6 * 4294922808u) + value4) * 48271u;
    value6 = value6 * 3399u;
    value6 = U32(U32(value8 < value6) ? 2147483647u : 0u) + (value8 - value6);
    decimal1 = (((F64((value6 - 1u))) * 2147483646.0) + (F64((value4 - 1u)))) / 4.6116860098374533e+18;
    value13 = F64(value11);
    value14 = F32((0.0 / value13));
    store<F32>(frame, 32, (F32((((decimal1 * 0.20000000000000007) + 0.85) * (F64((elapsed * cosinef(value14))))))));
    value4 = udiv(value6, 44488u);
    value6 = ((value4 * 4294922808u) + value6) * 48271u;
    value4 = value4 * 3399u;
    value6 = U32(U32(value6 < value4) ? 2147483647u : 0u) + (value6 - value4);
    value4 = udiv(value6, 44488u);
    value8 = ((value4 * 4294922808u) + value6) * 48271u;
    value4 = value4 * 3399u;
    value4 = U32(U32(value8 < value4) ? 2147483647u : 0u) + (value8 - value4);
    decimal1 = (((F64((value4 - 1u))) * 2147483646.0) + (F64((value6 - 1u)))) / 4.6116860098374533e+18;
    store<F32>(frame, 36, (F32((((decimal1 * 0.20000000000000007) + 0.85) * (F64((elapsed * sinef(value14))))))));
    value6 = load<U32>(body, 312);
    if (!value6) goto done12;
    word0 = (value6 + load<U32>(value7, 0)) - 1u;
    if (load<U8>(word0, 0)) goto done12;
    value6 = load<U32>(body, 268);
    if (!value6) goto done2;
    word0 = (load<U32>(value12, 0) + (value6 << 3)) - 8u;
    store<U64>(word0, 0, load<U64>(frame, 32));
    goto done11;
done12:;
    store<U32>(body, 408, load<U32>(body, 268));
    browserhooks395(value12, (frame + 32u));
    store<U8>(frame, 463, 0u);
    browserhooks380(value7, (frame + 463u));
    if (((U32(load<U8>(body, 412)) - 1u) & 255u) <= 1u) {
        store<U8>(body, 412, 0u);
    }
    store<U32>(body, 400, 4u);
done11:;
    if (load<U8>(body, 424)) {
        value6 = load<U32>(body, 416);
        if (!value6) goto done15;
        value8 = load<U32>(value6, 0);
        store<U32>(value6, 0, (value8 - 1u));
        if (value8 != 1u) goto done15;
        indirect371((value6 + 4u));
        freeblock(value6);
    done15:;
        store<U8>(body, 424, 0u);
    }
    if (load<U8>(body, 432)) {
        value6 = load<U32>(body, 428);
        if (value6 != 4294967295u) {
            releasepathid(value6);
            store<U32>(body, 428, 4294967295u);
        }
        store<U8>(body, 432, 0u);
    }
    if (value11 == 1u) goto done10;
    value8 = 1u;
    do {
        value6 = udiv(value4, 44488u);
        value4 = (value4 + (value6 * 4294922808u)) * 48271u;
        value6 = value6 * 3399u;
        value4 = U32(U32(value4 < value6) ? 2147483647u : 0u) + (value4 - value6);
        value6 = udiv(value4, 44488u);
        value10 = ((value6 * 4294922808u) + value4) * 48271u;
        value6 = value6 * 3399u;
        value6 = U32(U32(value10 < value6) ? 2147483647u : 0u) + (value10 - value6);
        decimal1 = (((F64((value6 - 1u))) * 2147483646.0) + (F64((value4 - 1u)))) / 4.6116860098374533e+18;
        value14 = F32(((F64(value8) * 6.283185307179586) / value13));
        store<F32>(frame, 32, (F32((((decimal1 * 0.20000000000000007) + 0.85) * (F64((elapsed * cosinef(value14))))))));
        value4 = udiv(value6, 44488u);
        value6 = ((value4 * 4294922808u) + value6) * 48271u;
        value4 = value4 * 3399u;
        value6 = U32(U32(value6 < value4) ? 2147483647u : 0u) + (value6 - value4);
        value4 = udiv(value6, 44488u);
        value10 = ((value4 * 4294922808u) + value6) * 48271u;
        value4 = value4 * 3399u;
        value4 = U32(U32(value10 < value4) ? 2147483647u : 0u) + (value10 - value4);
        decimal1 = (((F64((value4 - 1u))) * 2147483646.0) + (F64((value6 - 1u)))) / 4.6116860098374533e+18;
        store<F32>(frame, 36, (F32((((decimal1 * 0.20000000000000007) + 0.85) * (F64((elapsed * sinef(value14))))))));
        recordwriters387(value9);
        browserhooks395(value12, (frame + 32u));
        store<U8>(frame, 463, 1u);
        browserhooks380(value7, (frame + 463u));
        store<U32>(body, 404, (load<U32>(body, 404) | 1u));
        if (load<U8>(body, 424)) {
            value6 = load<U32>(body, 416);
            if (!value6) goto done20;
            value10 = load<U32>(value6, 0);
            store<U32>(value6, 0, (value10 - 1u));
            if (value10 != 1u) goto done20;
            indirect371((value6 + 4u));
            freeblock(value6);
        done20:;
            store<U8>(body, 424, 0u);
        }
        if (load<U8>(body, 432)) {
            value6 = load<U32>(body, 428);
            if (value6 != 4294967295u) {
                releasepathid(value6);
                store<U32>(body, 428, 4294967295u);
            }
            store<U8>(body, 432, 0u);
        }
        ++value8;
        word0 = value8;
    } while (word0 != value11);
done10:;
    value4 = load<U32>(body, 312);
    if (!value4) goto done23;
    word0 = (value4 + load<U32>(value7, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done23;
    recordwriters387(value9);
    store<U8>(frame, 32, 5u);
    browserhooks380(value7, (frame + 32u));
done23:;
    if (load<U8>(body, 424)) {
        value4 = load<U32>(body, 416);
        if (!value4) goto done25;
        value7 = load<U32>(value4, 0);
        store<U32>(value4, 0, (value7 - 1u));
        if (value7 != 1u) goto done25;
        indirect371((value4 + 4u));
        freeblock(value4);
    done25:;
        store<U8>(body, 424, 0u);
    }
    if (load<U8>(body, 432)) {
        value4 = load<U32>(body, 428);
        if (value4 != 4294967295u) {
            releasepathid(value4);
            store<U32>(body, 428, 4294967295u);
        }
        store<U8>(body, 432, 0u);
    }
    browserhooks403((frame + 32u), value9, 7.0f, 1u, 1u, 1.0f);
    value4 = body + 440u;
    if (load<U8>(body, 868)) {
        word0 = owners516(value4, (frame + 32u));
        value4 = U32(load<U8>(frame, 456));
        goto done28;
    }
    store<U64>(body, 700, 274877906944ull);
    value7 = body + 696u;
    store<U32>(value7, 0, value4);
    word0 = browserhooks502(value7, (frame + 288u));
    store<U64>(body, 744, 274877906944ull);
    value4 = body + 740u;
    store<U32>(value4, 0, (body + 708u));
    word0 = browserhooks501(value4, (frame + 332u));
    store<U64>(body, 820, 137438953472ull);
    value4 = body + 816u;
    store<U32>(value4, 0, (body + 752u));
    word0 = browserhooks500(value4, (frame + 408u));
    store<U32>(body, 843, load<U32>(frame, 435));
    store<U64>(body, 836, load<U64>(frame, 428));
    store<U64>(body, 828, load<U64>(frame, 420));
    store<U8>(body, 856, 0u);
    store<U8>(body, 848, 0u);
    if (load<U8>(frame, 448)) {
        value4 = load<U32>(frame, 440);
        store<U32>(frame, 440, 0u);
        store<U32>(body, 848, value4);
        value4 = U32(load<U16>(frame, 444));
        store<U8>(body, 856, 1u);
        store<U16>(body, 852, value4);
    }
    store<U8>(body, 864, 0u);
    store<U8>(body, 860, 0u);
    value4 = load<U8>(frame, 456);
    if (value4) {
        store<U32>(body, 860, load<U32>(frame, 452));
        store<U32>(frame, 452, 4294967295u);
        store<U8>(body, 864, 1u);
    }
    store<U8>(body, 868, 1u);
done28:;
    if (!(value4 & 255u)) goto done32;
    value4 = load<U32>(frame, 452);
    if (value4 == 4294967295u) goto done32;
    releasepathid(value4);
    store<U32>(frame, 452, 4294967295u);
done32:;
    if (!load<U8>(frame, 448)) goto done33;
    value4 = load<U32>(frame, 440);
    if (!value4) goto done33;
    value7 = load<U32>(value4, 0);
    store<U32>(value4, 0, (value7 - 1u));
    if (value7 != 1u) goto done33;
    indirect371((value4 + 4u));
    freeblock(value4);
done33:;
    if (!(U32(load<U8>(frame, 416)) & 1u)) goto done34;
    value4 = load<U32>(frame, 408);
    if (!value4) goto done34;
    freeblock(value4);
done34:;
    if (!(U32(load<U8>(frame, 340)) & 1u)) goto done35;
    value4 = load<U32>(frame, 332);
    if (!value4) goto done35;
    freeblock(value4);
done35:;
    if (!(U32(load<U8>(frame, 296)) & 1u)) goto done3;
    value4 = load<U32>(frame, 288);
    if (!value4) goto done3;
    freeblock(value4);
done3:;
    if (!entity) {
        entity = 119u;
        value4 = 119u;
        word0 = 119u;
        goto done36;
    }
    composeflash((frame + 32u), entities::entityview{entity}.flash());
    elapsed = (1.0f - (F32((F64(U32(load<U8>(frame, 35))) / 255.0)))) * 0.46666666865348816f;
    value14 = (elapsed + (F32((F64(U32(load<U8>(frame, 34))) / 255.0)))) * 255.0f;
    if (U32(value14 < 4294967296.0f) & U32(value14 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value14);
        goto done38;
    }
    word0 = 0u;
done38:;
    value4 = word0;
    value14 = (elapsed + (F32((F64(U32(load<U8>(frame, 33))) / 255.0)))) * 255.0f;
    if (U32(value14 < 4294967296.0f) & U32(value14 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value14);
        goto done40;
    }
    word0 = 0u;
done40:;
    entity = word0;
    elapsed = (elapsed + (F32((F64(U32(load<U8>(frame, 32))) / 255.0)))) * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done36;
    }
    word0 = 0u;
done36:;
    value7 = word0;
    store<U8>(frame, 14, value4);
    store<U8>(frame, 25, entity);
    store<U8>(frame, 24, value7);
    store<U8>(frame, 26, value4);
    store<U16>(frame, 12, U32(load<U16>(frame, 24)));
    setfillcolor(canvas, (frame + 12u));
    value9 = owners382(value9);
    if (load<U32>(value9, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid = canvasview{canvas}.id();
        word1 = load<U32>(value9, 0);
        fillstoredpath(canvasid, word1, U32(!load<U8>(body, 396)));
    }
    word0 = frame;
    value13 = (__builtin_sqrt((F64(value4) / 255.0))) * 0.8999999985098839;
    value13 = values379(((value13 * value13) * 255.0));
    if (U32(value13 < 4294967296.0) & U32(value13 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value13);
        goto done44;
    }
    word1 = 0u;
done44:;
    value4 = word1;
    store<U8>(word0, 10, word1);
    word0 = frame;
    value13 = (__builtin_sqrt((F64(entity) / 255.0))) * 0.8999999985098839;
    value13 = values379(((value13 * value13) * 255.0));
    if (U32(value13 < 4294967296.0) & U32(value13 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value13);
        goto done46;
    }
    word1 = 0u;
done46:;
    store<U8>(word0, 17, word1);
    word0 = frame;
    value13 = (__builtin_sqrt((F64(value7) / 255.0))) * 0.8999999985098839;
    value13 = values379(((value13 * value13) * 255.0));
    if (U32(value13 < 4294967296.0) & U32(value13 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value13);
        goto done48;
    }
    word1 = 0u;
done48:;
    store<U8>(word0, 16, word1);
    store<U8>(frame, 18, value4);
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
    return;
done2:;
    __builtin_trap();
    __builtin_unreachable();
}

#include "functions.hpp"

// 世界繪製共用類型：sponge

// 原函式 7419
void artsponge(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 scratch4 = 0, scratch5 = 0, frame = 0, value7 = 0, value8 = 0, word0;
    U32 framebase;
    U32 canvasid;
    U32 canvasid2;
    U32 canvasid3;
    U32 word1, word2;
    F32 value9 = 0, value10 = 0, value11 = 0, value13 = 0, real0;
    F32 canvastranslatex;
    F32 canvasa;
    F32 canvasc;
    F32 canvastranslatey;
    F32 canvasb;
    F32 canvasd;
    F64 value14 = 0, decimal1, decimal2, decimal3, decimal4;
    F64 time_ms;
    F64 maximum;
    frame = clientmem::pushframe(48);
    if (!(U32(load<U8>(6332416u, 0)) & 1u)) {
        framebase = clientmem::pushframe(16);
        store<U32>(6332364u, 0, 6332300u);
        store<U32>(6332288u, 0, 6332256u);
        store<U32>(6332244u, 0, 6331988u);
        store<U32>(6332388u, 0, 4294967295u);
        store<U64>(6332368u, 0, 137438953472ull);
        store<U64>(6332292u, 0, 274877906944ull);
        store<U64>(6332248u, 0, 274877906944ull);
        store<U64>(6332380u, 0, 4ull);
        store<U8>(6332394u, 0, 0u);
        store<U16>(6332392u, 0, 0u);
        store<U16>(6332376u, 0, 0u);
        store<U8>(6332412u, 0, 0u);
        store<U8>(6332408u, 0, 0u);
        store<U8>(6332404u, 0, 0u);
        store<U8>(6332396u, 0, 0u);
        do {
            elapsed = F32(((F64(scratch5) * 6.283185307179586) / 15.0));
            value10 = sinef(elapsed);
            ++scratch5;
            value9 = F32(((F64(scratch5) * 6.283185307179586) / 15.0));
            value11 = sinef(value9);
            elapsed = cosinef(elapsed) * 30.0f;
            value9 = cosinef(value9) * 30.0f;
            value10 = value10 * 30.0f;
            value11 = value11 * 30.0f;
            decimal2 = F64(((value10 + value11) * 0.5f));
            value14 = F64(elapsed) - F64(value9);
            decimal3 = value14 * value14;
            value14 = F64(value10) - F64(value11);
            decimal3 = (__builtin_sqrt((decimal3 + (value14 * value14)))) * 0.5;
            decimal4 = F64((recordreaders651((value10 - value11), (elapsed - value9))));
            owners677(6331988u, (F64(((elapsed + value9) * 0.5f))), decimal2, decimal3, decimal4, (F64((recordreaders651((value11 - value10), (value9 - elapsed))))));
        } while (scratch5 != 15u);
        scratch5 = load<U32>(6332292u, 0);
        word0 = scratch5;
        if (!word0) goto done4;
        word0 = (scratch5 + load<U32>(6332288u, 0)) - 1u;
        if (U32(load<U8>(word0, 0)) == 5u) goto done4;
        recordwriters387(6331988u);
        store<U8>(framebase, 15, 5u);
        browserhooks380(6332288u, (framebase + 15u));
    done4:;
        if (load<U8>(6332404u, 0)) {
            scratch5 = load<U32>(6332396u, 0);
            word0 = scratch5;
            if (!word0) goto done6;
            value8 = load<U32>(scratch5, 0);
            store<U32>(scratch5, 0, (value8 - 1u));
            if (value8 != 1u) goto done6;
            indirect371((scratch5 + 4u));
            freeblock(scratch5);
        done6:;
            store<U8>(6332404u, 0, 0u);
        }
        if (load<U8>(6332412u, 0)) {
            scratch5 = load<U32>(6332408u, 0);
            word0 = scratch5;
            if (word0 != 4294967295u) {
                releasepathid(scratch5);
                store<U32>(6332408u, 0, 4294967295u);
            }
            store<U8>(6332412u, 0, 0u);
        }
        clientmem::popframe(framebase, 16);
        store<U8>(6332416u, 0, 1u);
    }
    if (!(U32(load<U8>(6332848u, 0)) & 1u)) {
        browserhooks403(6332420u, 6331988u, 4.0f, 1u, 1u, 1.0f);
        store<U8>(6332848u, 0, 1u);
    }
    if (!(!(U32(load<U8>(6333280u, 0)) & 1u))) goto branch10;
    value8 = 0u;
    scratch5 = clientmem::pushframe(32);
    store<U32>(6333228u, 0, 6333164u);
    store<U32>(6333152u, 0, 6333120u);
    store<U32>(6333108u, 0, 6332852u);
    store<U32>(6333252u, 0, 4294967295u);
    store<U64>(6333232u, 0, 137438953472ull);
    store<U64>(6333156u, 0, 274877906944ull);
    store<U64>(6333112u, 0, 274877906944ull);
    store<U64>(6333244u, 0, 4ull);
    store<U8>(6333258u, 0, 0u);
    store<U16>(6333256u, 0, 0u);
    store<U16>(6333240u, 0, 0u);
    store<U8>(6333276u, 0, 0u);
    store<U8>(6333272u, 0, 0u);
    store<U8>(6333268u, 0, 0u);
    store<U8>(6333260u, 0, 0u);
repeat13:;
    value9 = F32(((F64(value8) * 6.283185307179586) / 5.0));
    elapsed = sinef(value9);
    value10 = elapsed * 5.0f;
    store<F32>(scratch5, 12, value10);
    value9 = cosinef(value9);
    value11 = value9 * 5.0f;
    store<F32>(scratch5, 8, value11);
    scratch4 = load<U32>(6333156u, 0);
    if (!scratch4) goto done15;
    word0 = (scratch4 + load<U32>(6333152u, 0)) - 1u;
    if (load<U8>(word0, 0)) goto done15;
    scratch4 = load<U32>(6333112u, 0);
    if (!scratch4) goto done12;
    word0 = (load<U32>(6333108u, 0) + (scratch4 << 3)) - 8u;
    store<U64>(word0, 0, load<U64>(scratch5, 8));
    goto done14;
done15:;
    store<U32>(6333252u, 0, load<U32>(6333112u, 0));
    browserhooks395(6333108u, (scratch5 + 8u));
    store<U8>(scratch5, 31, 0u);
    browserhooks380(6333152u, (scratch5 + 31u));
    if (((U32(load<U8>(6333256u, 0)) - 1u) & 255u) <= 1u) {
        store<U8>(6333256u, 0, 0u);
    }
    store<U32>(6333244u, 0, 4u);
done14:;
    if (load<U8>(6333268u, 0)) {
        scratch4 = load<U32>(6333260u, 0);
        if (!scratch4) goto done18;
        value7 = load<U32>(scratch4, 0);
        store<U32>(scratch4, 0, (value7 - 1u));
        if (value7 != 1u) goto done18;
        indirect371((scratch4 + 4u));
        freeblock(scratch4);
    done18:;
        store<U8>(6333268u, 0, 0u);
    }
    if (load<U8>(6333276u, 0)) {
        scratch4 = load<U32>(6333272u, 0);
        if (scratch4 != 4294967295u) {
            releasepathid(scratch4);
            store<U32>(6333272u, 0, 4294967295u);
        }
        store<U8>(6333276u, 0, 0u);
    }
    value10 = value10 + -3.0f;
    store<F32>(scratch5, 12, value10);
    store<F32>(scratch5, 20, (value10 + 6.0f));
    value10 = value11 + -3.0f;
    store<F32>(scratch5, 8, value10);
    store<F32>(scratch5, 16, (value10 + 6.0f));
    scratch4 = scratch5 + 8u;
    word0 = mathusers483(6332852u, scratch4, 0.0f, 180.0f);
    word0 = mathusers483(6332852u, scratch4, 180.0f, 180.0f);
    if (load<U8>(6333268u, 0)) {
        scratch4 = load<U32>(6333260u, 0);
        if (!scratch4) goto done22;
        value7 = load<U32>(scratch4, 0);
        store<U32>(scratch4, 0, (value7 - 1u));
        if (value7 != 1u) goto done22;
        indirect371((scratch4 + 4u));
        freeblock(scratch4);
    done22:;
        store<U8>(6333268u, 0, 0u);
    }
    if (load<U8>(6333276u, 0)) {
        scratch4 = load<U32>(6333272u, 0);
        if (scratch4 != 4294967295u) {
            releasepathid(scratch4);
            store<U32>(6333272u, 0, 4294967295u);
        }
        store<U8>(6333276u, 0, 0u);
    }
    value10 = elapsed * 12.0f;
    store<F32>(scratch5, 12, value10);
    value11 = value9 * 12.0f;
    store<F32>(scratch5, 8, value11);
    scratch4 = load<U32>(6333156u, 0);
    if (!scratch4) goto done26;
    word0 = (scratch4 + load<U32>(6333152u, 0)) - 1u;
    if (load<U8>(word0, 0)) goto done26;
    scratch4 = load<U32>(6333112u, 0);
    if (!scratch4) goto done12;
    word0 = (load<U32>(6333108u, 0) + (scratch4 << 3)) - 8u;
    store<U64>(word0, 0, load<U64>(scratch5, 8));
    goto done25;
done26:;
    store<U32>(6333252u, 0, load<U32>(6333112u, 0));
    browserhooks395(6333108u, (scratch5 + 8u));
    store<U8>(scratch5, 31, 0u);
    browserhooks380(6333152u, (scratch5 + 31u));
    if (((U32(load<U8>(6333256u, 0)) - 1u) & 255u) <= 1u) {
        store<U8>(6333256u, 0, 0u);
    }
    store<U32>(6333244u, 0, 4u);
done25:;
    if (load<U8>(6333268u, 0)) {
        scratch4 = load<U32>(6333260u, 0);
        if (!scratch4) goto done29;
        value7 = load<U32>(scratch4, 0);
        store<U32>(scratch4, 0, (value7 - 1u));
        if (value7 != 1u) goto done29;
        indirect371((scratch4 + 4u));
        freeblock(scratch4);
    done29:;
        store<U8>(6333268u, 0, 0u);
    }
    if (load<U8>(6333276u, 0)) {
        scratch4 = load<U32>(6333272u, 0);
        if (scratch4 != 4294967295u) {
            releasepathid(scratch4);
            store<U32>(6333272u, 0, 4294967295u);
        }
        store<U8>(6333276u, 0, 0u);
    }
    value10 = value10 + -4.0f;
    store<F32>(scratch5, 12, value10);
    store<F32>(scratch5, 20, (value10 + 8.0f));
    value10 = value11 + -4.0f;
    store<F32>(scratch5, 8, value10);
    store<F32>(scratch5, 16, (value10 + 8.0f));
    scratch4 = scratch5 + 8u;
    word0 = mathusers483(6332852u, scratch4, 0.0f, 180.0f);
    word0 = mathusers483(6332852u, scratch4, 180.0f, 180.0f);
    if (load<U8>(6333268u, 0)) {
        scratch4 = load<U32>(6333260u, 0);
        if (!scratch4) goto done33;
        value7 = load<U32>(scratch4, 0);
        store<U32>(scratch4, 0, (value7 - 1u));
        if (value7 != 1u) goto done33;
        indirect371((scratch4 + 4u));
        freeblock(scratch4);
    done33:;
        store<U8>(6333268u, 0, 0u);
    }
    if (load<U8>(6333276u, 0)) {
        scratch4 = load<U32>(6333272u, 0);
        if (scratch4 != 4294967295u) {
            releasepathid(scratch4);
            store<U32>(6333272u, 0, 4294967295u);
        }
        store<U8>(6333276u, 0, 0u);
    }
    elapsed = elapsed * 22.0f;
    store<F32>(scratch5, 12, elapsed);
    value9 = value9 * 22.0f;
    store<F32>(scratch5, 8, value9);
    scratch4 = load<U32>(6333156u, 0);
    if (!scratch4) goto done37;
    word0 = (scratch4 + load<U32>(6333152u, 0)) - 1u;
    if (load<U8>(word0, 0)) goto done37;
    scratch4 = load<U32>(6333112u, 0);
    if (!scratch4) goto done12;
    word0 = (load<U32>(6333108u, 0) + (scratch4 << 3)) - 8u;
    store<U64>(word0, 0, load<U64>(scratch5, 8));
    goto done36;
done37:;
    store<U32>(6333252u, 0, load<U32>(6333112u, 0));
    browserhooks395(6333108u, (scratch5 + 8u));
    store<U8>(scratch5, 31, 0u);
    browserhooks380(6333152u, (scratch5 + 31u));
    if (((U32(load<U8>(6333256u, 0)) - 1u) & 255u) <= 1u) {
        store<U8>(6333256u, 0, 0u);
    }
    store<U32>(6333244u, 0, 4u);
done36:;
    if (load<U8>(6333268u, 0)) {
        scratch4 = load<U32>(6333260u, 0);
        if (!scratch4) goto done40;
        value7 = load<U32>(scratch4, 0);
        store<U32>(scratch4, 0, (value7 - 1u));
        if (value7 != 1u) goto done40;
        indirect371((scratch4 + 4u));
        freeblock(scratch4);
    done40:;
        store<U8>(6333268u, 0, 0u);
    }
    if (load<U8>(6333276u, 0)) {
        scratch4 = load<U32>(6333272u, 0);
        if (scratch4 != 4294967295u) {
            releasepathid(scratch4);
            store<U32>(6333272u, 0, 4294967295u);
        }
        store<U8>(6333276u, 0, 0u);
    }
    elapsed = elapsed + -5.0f;
    store<F32>(scratch5, 12, elapsed);
    store<F32>(scratch5, 20, (elapsed + 10.0f));
    elapsed = value9 + -5.0f;
    store<F32>(scratch5, 8, elapsed);
    store<F32>(scratch5, 16, (elapsed + 10.0f));
    scratch4 = scratch5 + 8u;
    word0 = mathusers483(6332852u, scratch4, 0.0f, 180.0f);
    word0 = mathusers483(6332852u, scratch4, 180.0f, 180.0f);
    if (load<U8>(6333268u, 0)) {
        scratch4 = load<U32>(6333260u, 0);
        if (!scratch4) goto done44;
        value7 = load<U32>(scratch4, 0);
        store<U32>(scratch4, 0, (value7 - 1u));
        if (value7 != 1u) goto done44;
        indirect371((scratch4 + 4u));
        freeblock(scratch4);
    done44:;
        store<U8>(6333268u, 0, 0u);
    }
    if (load<U8>(6333276u, 0)) {
        scratch4 = load<U32>(6333272u, 0);
        if (scratch4 != 4294967295u) {
            releasepathid(scratch4);
            store<U32>(6333272u, 0, 4294967295u);
        }
        store<U8>(6333276u, 0, 0u);
    }
    ++value8;
    word0 = value8;
    if (word0 != 5u) goto repeat13;
    clientmem::popframe(scratch5, 32);
    goto done11;
done12:;
    __builtin_trap();
done11:;
    store<U8>(6333280u, 0, 1u);
branch10:;
    if (entity) {
        scratch5 = entities::entityview{entity}.radius();
        word0 = scratch5;
        if (!entities::radiusview{word0}.interpolating()) {
            real0 = entities::radiusview{scratch5}.target();
            goto done48;
        }
        time_ms = clockms();
        real0 = entities::radiusview{scratch5}.target();
        elapsed = entities::radiusview{scratch5}.start();
        decimal1 = (time_ms - entities::radiusview{scratch5}.starttime()) / 120.0;
        maximum = __builtin_wasm_max_f64(decimal1, 0.0);
        real0 = F32((((F64((real0 - elapsed))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(elapsed)));
    done48:;
        word2 = load<U32>(body, 0);
        word2 = load<U32>(word2, 48);
        real0 = real0 / reinterpret_cast<F32(*)(U32)>(word2)(body);
        goto done47;
    }
    real0 = 1.0f;
done47:;
    elapsed = real0;
    canvasview{canvas}.setdirty(1u);
    canvastranslatex = canvasview{canvas}.translatex();
    canvasa = canvasview{canvas}.a();
    value11 = canvasa * 0.0f;
    canvasc = canvasview{canvas}.c();
    value13 = canvasc * 0.0f;
    canvasview{canvas}.settranslatex((canvastranslatex + (value11 + value13)));
    value9 = canvastranslatex * 0.0f;
    canvasview{canvas}.setc((value9 + (value11 + (elapsed * canvasc))));
    canvasview{canvas}.seta((value9 + ((canvasa * elapsed) + value13)));
    canvastranslatey = canvasview{canvas}.translatey();
    canvasb = canvasview{canvas}.b();
    value11 = canvasb * 0.0f;
    canvasd = canvasview{canvas}.d();
    value13 = canvasd * 0.0f;
    canvasview{canvas}.settranslatey((canvastranslatey + (value11 + value13)));
    value9 = canvastranslatey * 0.0f;
    canvasview{canvas}.setd((value9 + (value11 + (elapsed * canvasd))));
    canvasview{canvas}.setb((value9 + ((canvasb * elapsed) + value13)));
    if (!entity) {
        entity = 154u;
        body = 201u;
        word0 = 239u;
        goto done50;
    }
    body = U32(load<U16>(entity, 28));
    composeflash((frame + 40u), entities::entityview{entity}.flash());
    elapsed = 1.0f - (F32((F64(U32(load<U8>(frame, 43))) / 255.0)));
    scratch5 = (urem((body & 32767u), 3u)) * 3u;
    real0 = elapsed * (F32(((F64(U32(load<U8>((scratch5 + 4434378u), 0u)))) / 255.0)));
    value9 = (real0 + (F32((F64(U32(load<U8>(frame, 42))) / 255.0)))) * 255.0f;
    if (U32(value9 < 4294967296.0f) & U32(value9 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value9);
        goto done52;
    }
    word0 = 0u;
done52:;
    entity = word0;
    real0 = elapsed * (F32(((F64(U32(load<U8>((scratch5 + 4434377u), 0u)))) / 255.0)));
    value9 = (real0 + (F32((F64(U32(load<U8>(frame, 41))) / 255.0)))) * 255.0f;
    if (U32(value9 < 4294967296.0f) & U32(value9 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value9);
        goto done54;
    }
    word0 = 0u;
done54:;
    body = word0;
    real0 = elapsed * (F32(((F64(U32(load<U8>((scratch5 + 4434376u), 0u)))) / 255.0)));
    elapsed = (real0 + (F32((F64(U32(load<U8>(frame, 40))) / 255.0)))) * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done50;
    }
    word0 = 0u;
done50:;
    scratch5 = word0;
    store<U8>(frame, 14, entity);
    store<U8>(frame, 33, body);
    store<U8>(frame, 32, scratch5);
    store<U8>(frame, 34, entity);
    store<U16>(frame, 12, U32(load<U16>(frame, 32)));
    setfillcolor(canvas, (frame + 12u));
    scratch4 = owners382(6331988u);
    if (load<U32>(scratch4, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid = canvasview{canvas}.id();
        word1 = load<U32>(scratch4, 0);
        fillstoredpath(canvasid, word1, U32(!load<U8>(6332376u, 0)));
    }
    word0 = frame;
    value14 = (__builtin_sqrt((F64(entity) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done58;
    }
    word1 = 0u;
done58:;
    entity = word1;
    store<U8>(word0, 10, word1);
    word0 = frame;
    value14 = (__builtin_sqrt((F64(body) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done60;
    }
    word1 = 0u;
done60:;
    body = word1;
    store<U8>(word0, 25, word1);
    word0 = frame;
    value14 = (__builtin_sqrt((F64(scratch5) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done62;
    }
    word1 = 0u;
done62:;
    scratch5 = word1;
    store<U8>(word0, 24, word1);
    store<U8>(frame, 26, entity);
    store<U16>(frame, 8, U32(load<U16>(frame, 24)));
    setfillcolor(canvas, (frame + 8u));
    scratch4 = owners382(6332420u);
    if (load<U32>(scratch4, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid2 = canvasview{canvas}.id();
        word1 = load<U32>(scratch4, 0);
        fillstoredpath(canvasid2, word1, U32(!load<U8>(6332808u, 0)));
    }
    store<U8>(frame, 6, entity);
    store<U8>(frame, 17, body);
    store<U8>(frame, 16, scratch5);
    store<U8>(frame, 18, entity);
    store<U16>(frame, 4, U32(load<U16>(frame, 16)));
    setfillcolor(canvas, (frame + 4u));
    body = owners382(6332852u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid3 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid3, word1, U32(!load<U8>(6333240u, 0)));
    }
    clientmem::popframe(frame, 48);
}

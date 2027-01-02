#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"

// 世界繪製共用類型：assembler

// 原函式 7608
void artassembler(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 frame = 0, value5 = 0, value6 = 0, word0, word1, word2;
    F32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    F32 canvastranslatex;
    F32 canvasc;
    F32 canvastranslatey;
    F32 canvasd;
    F32 value14 = 0, value15 = 0, value16 = 0, real0;
    F32 canvasa;
    F32 canvasb;
    F64 decimal1;
    F64 time_ms;
    F64 maximum;
    frame = clientmem::pushframe(784);
    store<F32>(frame, 776, elapsed);
    store<U32>(frame, 780, canvas);
    canvasview{canvas}.savetransform(frame, 752);
    if (entity) {
        value6 = entities::entityview{entity}.radius();
        if (!entities::radiusview{value6}.interpolating()) {
            real0 = entities::radiusview{value6}.target();
            goto done3;
        }
        time_ms = clockms();
        real0 = entities::radiusview{value6}.target();
        value7 = entities::radiusview{value6}.start();
        decimal1 = (time_ms - entities::radiusview{value6}.starttime()) / 120.0;
        maximum = __builtin_wasm_max_f64(decimal1, 0.0);
        real0 = F32((((F64((real0 - value7))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(value7)));
    done3:;
        word2 = load<U32>(body, 0);
        word2 = load<U32>(word2, 48);
        real0 = real0 / reinterpret_cast<F32(*)(U32)>(word2)(body);
        goto done2;
    }
    real0 = 1.0f;
done2:;
    value10 = real0;
    canvastranslatex = canvasview{canvas}.translatex();
    canvasa = canvasview{canvas}.a();
    value14 = canvasa * 0.0f;
    canvasc = canvasview{canvas}.c();
    value8 = canvasc * 0.0f;
    value15 = canvastranslatex + (value14 + value8);
    canvasview{canvas}.settranslatex(value15);
    value7 = canvastranslatex * 0.0f;
    value11 = value7 + (value14 + (value10 * canvasc));
    canvasview{canvas}.setc(value11);
    value12 = value7 + ((canvasa * value10) + value8);
    canvasview{canvas}.seta(value12);
    canvastranslatey = canvasview{canvas}.translatey();
    canvasb = canvasview{canvas}.b();
    value14 = canvasb * 0.0f;
    canvasd = canvasview{canvas}.d();
    value8 = canvasd * 0.0f;
    value16 = canvastranslatey + (value14 + value8);
    canvasview{canvas}.settranslatey(value16);
    value7 = canvastranslatey * 0.0f;
    value9 = value7 + (value14 + (value10 * canvasd));
    canvasview{canvas}.setd(value9);
    value8 = value7 + ((canvasb * value10) + value8);
    canvasview{canvas}.setb(value8);
    if (entity) {
        decimal1 = F64((F32(((F64(elapsed) * 0.003) + F64(load<F32>(body, 8))))));
        store<F32>(body, 8, F32(values453(decimal1, 6.283185307179586)));
        value16 = canvasview{canvas}.translatey();
        value15 = canvasview{canvas}.translatex();
        value11 = canvasview{canvas}.c();
        value12 = canvasview{canvas}.a();
        value9 = canvasview{canvas}.d();
        value8 = canvasview{canvas}.b();
    }
    canvasview{canvas}.setdirty(1u);
    canvasview{canvas}.settranslatey((value16 + ((value8 * -100.0f) + (value9 * -100.0f))));
    canvasview{canvas}.settranslatex((value15 + ((value12 * -100.0f) + (value11 * -100.0f))));
    value7 = value16 * 0.0f;
    canvasview{canvas}.setd((value7 + ((value8 * 0.0f) + value9)));
    elapsed = value15 * 0.0f;
    canvasview{canvas}.setc((elapsed + ((value12 * 0.0f) + value11)));
    canvasview{canvas}.setb((value7 + (value8 + (value9 * 0.0f))));
    canvasview{canvas}.seta((elapsed + (value12 + (value11 * 0.0f))));
    if (!(U32(load<U8>(6344700u, 0)) & 1u)) {
        indirect410(6344272u, 303704u);
        store<U8>(6344700u, 0, 1u);
    }
    if (!(U32(load<U8>(6345132u, 0)) & 1u)) {
        browserhooks403(6344704u, 6344272u, 3.5f, 1u, 1u, 1.0f);
        store<U8>(6345132u, 0, 1u);
    }
    store<U8>(frame, 110, 102u);
    store<U8>(frame, 746, 102u);
    store<U16>(frame, 744, 26214u);
    store<U16>(frame, 108, 26214u);
    setfillcolor(canvas, (frame + 108u));
    value5 = load<U32>(frame, 780);
    value6 = owners382(6344272u);
    if (load<U32>(value6, 0) != 4294967295u) {
        applytransform(value5);
        word0 = load<U32>(value5, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6344660u, 0)));
    }
    store<U8>(frame, 106, 82u);
    store<U8>(frame, 738, 82u);
    store<U16>(frame, 736, 21074u);
    store<U16>(frame, 104, 21074u);
    setfillcolor(value5, (frame + 104u));
    value5 = load<U32>(frame, 780);
    value6 = owners382(6344704u);
    if (load<U32>(value6, 0) != 4294967295u) {
        applytransform(value5);
        word0 = load<U32>(value5, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6345092u, 0)));
    }
    if (!(U32(load<U8>(6345564u, 0)) & 1u)) {
        indirect410(6345136u, 411421u);
        store<U8>(6345564u, 0, 1u);
    }
    if (!(U32(load<U8>(6345996u, 0)) & 1u)) {
        browserhooks403(6345568u, 6345136u, 3.25f, 1u, 1u, 1.0f);
        store<U8>(6345996u, 0, 1u);
    }
    store<U32>(frame, 276, body);
    store<U32>(frame, 272, (frame + 780u));
    value6 = frame + 272u;
    mathusers2532(value6, 168.78599548339844f, 78.73600006103516f, 1.0f);
    mathusers2532(value6, 168.1060028076172f, 114.0790023803711f, -1.0f);
    if (!(U32(load<U8>(6346428u, 0)) & 1u)) {
        indirect410(6346000u, 305443u);
        store<U8>(6346428u, 0, 1u);
    }
    if (!(U32(load<U8>(6346860u, 0)) & 1u)) {
        browserhooks403(6346432u, 6346000u, 3.25f, 1u, 1u, 1.0f);
        store<U8>(6346860u, 0, 1u);
    }
    store<U8>(frame, 102, 110u);
    store<U16>(frame, 728, 33418u);
    store<U8>(frame, 730, 110u);
    store<U16>(frame, 100, 33418u);
    setfillcolor(load<U32>(frame, 780), (frame + 100u));
    value5 = load<U32>(frame, 780);
    value6 = owners382(6346000u);
    if (load<U32>(value6, 0) != 4294967295u) {
        applytransform(value5);
        word0 = load<U32>(value5, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6346388u, 0)));
    }
    store<U8>(frame, 98, 89u);
    store<U16>(frame, 720, 26992u);
    store<U8>(frame, 722, 89u);
    store<U16>(frame, 96, 26992u);
    setfillcolor(load<U32>(frame, 780), (frame + 96u));
    value5 = load<U32>(frame, 780);
    value6 = owners382(6346432u);
    if (load<U32>(value6, 0) != 4294967295u) {
        applytransform(value5);
        word0 = load<U32>(value5, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6346820u, 0)));
    }
    if (!(U32(load<U8>(6347292u, 0)) & 1u)) {
        indirect410(6346864u, 337000u);
        store<U8>(6347292u, 0, 1u);
    }
    if (!(U32(load<U8>(6347724u, 0)) & 1u)) {
        browserhooks403(6347296u, 6346864u, 3.5f, 1u, 1u, 1.0f);
        store<U8>(6347724u, 0, 1u);
    }
    store<U8>(frame, 94, 77u);
    store<U16>(frame, 712, 19789u);
    store<U8>(frame, 714, 77u);
    store<U16>(frame, 92, 19789u);
    setfillcolor(load<U32>(frame, 780), (frame + 92u));
    value5 = load<U32>(frame, 780);
    value6 = owners382(6346864u);
    if (load<U32>(value6, 0) != 4294967295u) {
        applytransform(value5);
        word0 = load<U32>(value5, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6347252u, 0)));
    }
    store<U8>(frame, 90, 62u);
    store<U16>(frame, 704, 15934u);
    store<U8>(frame, 706, 62u);
    store<U16>(frame, 88, 15934u);
    setfillcolor(load<U32>(frame, 780), (frame + 88u));
    value5 = load<U32>(frame, 780);
    value6 = owners382(6347296u);
    if (load<U32>(value6, 0) != 4294967295u) {
        applytransform(value5);
        word0 = load<U32>(value5, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6347684u, 0)));
    }
    if (!(U32(load<U8>(6348156u, 0)) & 1u)) {
        value6 = frame + 272u;
        indirect410(value6, 423070u);
        browserhooks403(6347728u, value6, 3.5f, 1u, 1u, 1.0f);
        owners443(value6);
        store<U8>(6348156u, 0, 1u);
    }
    store<U8>(frame, 86, 62u);
    store<U16>(frame, 264, 15934u);
    store<U8>(frame, 266, 62u);
    store<U16>(frame, 84, 15934u);
    setfillcolor(load<U32>(frame, 780), (frame + 84u));
    value5 = load<U32>(frame, 780);
    value6 = owners382(6347728u);
    if (load<U32>(value6, 0) != 4294967295u) {
        applytransform(value5);
        word0 = load<U32>(value5, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6348116u, 0)));
    }
    if (!(U32(load<U8>(6348588u, 0)) & 1u)) {
        indirect410(6348160u, 413295u);
        store<U8>(6348588u, 0, 1u);
    }
    if (!(U32(load<U8>(6349020u, 0)) & 1u)) {
        browserhooks403(6348592u, 6348160u, 3.5f, 1u, 1u, 1.0f);
        store<U8>(6349020u, 0, 1u);
    }
    store<U8>(frame, 82, 153u);
    store<U16>(frame, 256, 39321u);
    store<U8>(frame, 258, 153u);
    store<U16>(frame, 80, 39321u);
    setfillcolor(load<U32>(frame, 780), (frame + 80u));
    value5 = load<U32>(frame, 780);
    value6 = owners382(6348160u);
    if (load<U32>(value6, 0) != 4294967295u) {
        applytransform(value5);
        word0 = load<U32>(value5, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6348548u, 0)));
    }
    store<U8>(frame, 78, 122u);
    store<U16>(frame, 248, 31354u);
    store<U8>(frame, 250, 122u);
    store<U16>(frame, 76, 31354u);
    setfillcolor(load<U32>(frame, 780), (frame + 76u));
    value5 = load<U32>(frame, 780);
    value6 = owners382(6348592u);
    if (load<U32>(value6, 0) != 4294967295u) {
        applytransform(value5);
        word0 = load<U32>(value5, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6348980u, 0)));
    }
    if (!(U32(load<U8>(6349452u, 0)) & 1u)) {
        indirect410(6349024u, 330151u);
        store<U8>(6349452u, 0, 1u);
    }
    if (!(U32(load<U8>(6349884u, 0)) & 1u)) {
        browserhooks403(6349456u, 6349024u, 2.0f, 1u, 1u, 1.0f);
        store<U8>(6349884u, 0, 1u);
    }
    store<U8>(frame, 74, 0u);
    store<U16>(frame, 240, 65280u);
    store<U8>(frame, 242, 0u);
    store<U16>(frame, 72, 65280u);
    setfillcolor(load<U32>(frame, 780), (frame + 72u));
    value5 = load<U32>(frame, 780);
    value6 = owners382(6349024u);
    if (load<U32>(value6, 0) != 4294967295u) {
        applytransform(value5);
        word0 = load<U32>(value5, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6349412u, 0)));
    }
    store<U8>(frame, 70, 0u);
    store<U16>(frame, 232, 52224u);
    store<U8>(frame, 234, 0u);
    store<U16>(frame, 68, 52224u);
    setfillcolor(load<U32>(frame, 780), (frame + 68u));
    value5 = load<U32>(frame, 780);
    value6 = owners382(6349456u);
    if (load<U32>(value6, 0) != 4294967295u) {
        applytransform(value5);
        word0 = load<U32>(value5, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6349844u, 0)));
    }
    if (!(U32(load<U8>(6350316u, 0)) & 1u)) {
        indirect410(6349888u, 329398u);
        store<U8>(6350316u, 0, 1u);
    }
    store<U8>(frame, 66, 122u);
    store<U16>(frame, 224, 31354u);
    store<U8>(frame, 226, 122u);
    store<U16>(frame, 64, 31354u);
    setfillcolor(load<U32>(frame, 780), (frame + 64u));
    value5 = load<U32>(frame, 780);
    value6 = owners382(6349888u);
    if (load<U32>(value6, 0) != 4294967295u) {
        applytransform(value5);
        word0 = load<U32>(value5, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6350276u, 0)));
    }
    if (!(U32(load<U8>(6350748u, 0)) & 1u)) {
        indirect410(6350320u, 403882u);
        store<U8>(6350748u, 0, 1u);
    }
    if (!(U32(load<U8>(6351180u, 0)) & 1u)) {
        browserhooks403(6350752u, 6350320u, 3.5f, 1u, 1u, 1.0f);
        store<U8>(6351180u, 0, 1u);
    }
    store<U8>(frame, 62, 153u);
    store<U16>(frame, 216, 39321u);
    store<U8>(frame, 218, 153u);
    store<U16>(frame, 60, 39321u);
    setfillcolor(load<U32>(frame, 780), (frame + 60u));
    value5 = load<U32>(frame, 780);
    value6 = owners382(6350320u);
    if (load<U32>(value6, 0) != 4294967295u) {
        applytransform(value5);
        word0 = load<U32>(value5, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6350708u, 0)));
    }
    store<U8>(frame, 58, 122u);
    store<U16>(frame, 208, 31354u);
    store<U8>(frame, 210, 122u);
    store<U16>(frame, 56, 31354u);
    setfillcolor(load<U32>(frame, 780), (frame + 56u));
    value5 = load<U32>(frame, 780);
    value6 = owners382(6350752u);
    if (load<U32>(value6, 0) != 4294967295u) {
        applytransform(value5);
        word0 = load<U32>(value5, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6351140u, 0)));
    }
    if (!(U32(load<U8>(6351612u, 0)) & 1u)) {
        indirect410(6351184u, 305982u);
        store<U8>(6351612u, 0, 1u);
    }
    if (!(U32(load<U8>(6352044u, 0)) & 1u)) {
        browserhooks403(6351616u, 6351184u, 3.5f, 1u, 1u, 1.0f);
        store<U8>(6352044u, 0, 1u);
    }
    store<U8>(frame, 54, 153u);
    store<U16>(frame, 200, 39321u);
    store<U8>(frame, 202, 153u);
    store<U16>(frame, 52, 39321u);
    setfillcolor(load<U32>(frame, 780), (frame + 52u));
    value5 = load<U32>(frame, 780);
    value6 = owners382(6351184u);
    if (load<U32>(value6, 0) != 4294967295u) {
        applytransform(value5);
        word0 = load<U32>(value5, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6351572u, 0)));
    }
    store<U8>(frame, 50, 122u);
    store<U16>(frame, 192, 31354u);
    store<U8>(frame, 194, 122u);
    store<U16>(frame, 48, 31354u);
    setfillcolor(load<U32>(frame, 780), (frame + 48u));
    value5 = load<U32>(frame, 780);
    value6 = owners382(6351616u);
    if (load<U32>(value6, 0) != 4294967295u) {
        applytransform(value5);
        word0 = load<U32>(value5, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6352004u, 0)));
    }
    if (!(U32(load<U8>(6352476u, 0)) & 1u)) {
        indirect410(6352048u, 356222u);
        store<U8>(6352476u, 0, 1u);
    }
    store<U8>(frame, 46, 51u);
    store<U16>(frame, 184, 13107u);
    store<U8>(frame, 186, 51u);
    store<U16>(frame, 44, 13107u);
    setfillcolor(load<U32>(frame, 780), (frame + 44u));
    value5 = load<U32>(frame, 780);
    value6 = owners382(6352048u);
    if (load<U32>(value6, 0) != 4294967295u) {
        applytransform(value5);
        word0 = load<U32>(value5, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6352436u, 0)));
    }
    if (!(U32(load<U8>(6352908u, 0)) & 1u)) {
        value6 = frame + 272u;
        indirect410(value6, 422709u);
        browserhooks403(6352480u, value6, 3.5f, 1u, 1u, 1.0f);
        owners443(value6);
        store<U8>(6352908u, 0, 1u);
    }
    store<U8>(frame, 42, 122u);
    store<U16>(frame, 176, 31354u);
    store<U8>(frame, 178, 122u);
    store<U16>(frame, 40, 31354u);
    setfillcolor(load<U32>(frame, 780), (frame + 40u));
    value5 = load<U32>(frame, 780);
    value6 = owners382(6352480u);
    if (load<U32>(value6, 0) != 4294967295u) {
        applytransform(value5);
        word0 = load<U32>(value5, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6352868u, 0)));
    }
    if (!(U32(load<U8>(6353340u, 0)) & 1u)) {
        indirect410(6352912u, 363195u);
        store<U8>(6353340u, 0, 1u);
    }
    if (!(U32(load<U8>(6353772u, 0)) & 1u)) {
        browserhooks403(6353344u, 6352912u, 2.0f, 1u, 1u, 1.0f);
        store<U8>(6353772u, 0, 1u);
    }
    store<U8>(frame, 38, 229u);
    store<U16>(frame, 168, 58853u);
    store<U8>(frame, 170, 229u);
    store<U16>(frame, 36, 58853u);
    setfillcolor(load<U32>(frame, 780), (frame + 36u));
    value5 = load<U32>(frame, 780);
    value6 = owners382(6352912u);
    if (load<U32>(value6, 0) != 4294967295u) {
        applytransform(value5);
        word0 = load<U32>(value5, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6353300u, 0)));
    }
    store<U8>(frame, 34, 51u);
    store<U16>(frame, 160, 13107u);
    store<U8>(frame, 162, 51u);
    store<U16>(frame, 32, 13107u);
    setfillcolor(load<U32>(frame, 780), (frame + 32u));
    value5 = load<U32>(frame, 780);
    value6 = owners382(6353344u);
    if (load<U32>(value6, 0) != 4294967295u) {
        applytransform(value5);
        word0 = load<U32>(value5, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6353732u, 0)));
    }
    if (!(U32(load<U8>(6354204u, 0)) & 1u)) {
        value6 = frame + 272u;
        indirect410(value6, 420915u);
        browserhooks403(6353776u, value6, 2.0f, 1u, 1u, 1.0f);
        owners443(value6);
        store<U8>(6354204u, 0, 1u);
    }
    store<U8>(frame, 30, 0u);
    store<U16>(frame, 152, 255u);
    store<U8>(frame, 154, 0u);
    store<U16>(frame, 28, 255u);
    store<U32>(frame, 276, (frame + 780u));
    store<U32>(frame, 272, (frame + 776u));
    setfillcolor(load<U32>(frame, 780), (frame + 28u));
    if (entity) {
        entity = frame + 272u;
        mathusers2531(entity, (body + 16u), 74.25f);
        mathusers2531(entity, (body + 32u), 88.75f);
        goto done49;
    }
    entity = load<U32>(frame, 780);
    body = owners382(6353776u);
    if (load<U32>(body, 0) == 4294967295u) goto done49;
    applytransform(entity);
    word0 = load<U32>(entity, 228);
    word1 = load<U32>(body, 0);
    fillstoredpath(word0, word1, U32(!load<U8>(6354164u, 0)));
done49:;
    if (!(U32(load<U8>(6354636u, 0)) & 1u)) {
        indirect410(6354208u, 333331u);
        store<U8>(6354636u, 0, 1u);
    }
    if (!(U32(load<U8>(6355068u, 0)) & 1u)) {
        browserhooks403(6354640u, 6354208u, 3.5f, 1u, 1u, 1.0f);
        store<U8>(6355068u, 0, 1u);
    }
    store<U8>(frame, 26, 153u);
    store<U16>(frame, 144, 39321u);
    store<U8>(frame, 146, 153u);
    store<U16>(frame, 24, 39321u);
    setfillcolor(load<U32>(frame, 780), (frame + 24u));
    entity = load<U32>(frame, 780);
    body = owners382(6354208u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(entity);
        word0 = load<U32>(entity, 228);
        word1 = load<U32>(body, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6354596u, 0)));
    }
    store<U8>(frame, 22, 122u);
    store<U16>(frame, 136, 31354u);
    store<U8>(frame, 138, 122u);
    store<U16>(frame, 20, 31354u);
    setfillcolor(load<U32>(frame, 780), (frame + 20u));
    entity = load<U32>(frame, 780);
    body = owners382(6354640u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(entity);
        word0 = load<U32>(entity, 228);
        word1 = load<U32>(body, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6355028u, 0)));
    }
    if (!(U32(load<U8>(6355500u, 0)) & 1u)) {
        body = frame + 272u;
        indirect410(body, 318971u);
        browserhooks403(6355072u, body, 3.5f, 1u, 1u, 1.0f);
        owners443(body);
        store<U8>(6355500u, 0, 1u);
    }
    store<U8>(frame, 18, 122u);
    store<U16>(frame, 128, 31354u);
    store<U8>(frame, 130, 122u);
    store<U16>(frame, 16, 31354u);
    setfillcolor(load<U32>(frame, 780), (frame + 16u));
    entity = load<U32>(frame, 780);
    body = owners382(6355072u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(entity);
        word0 = load<U32>(entity, 228);
        word1 = load<U32>(body, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6355460u, 0)));
    }
    if (!(U32(load<U8>(6355932u, 0)) & 1u)) {
        indirect410(6355504u, 362720u);
        store<U8>(6355932u, 0, 1u);
    }
    if (!(U32(load<U8>(6356364u, 0)) & 1u)) {
        browserhooks403(6355936u, 6355504u, 3.5f, 1u, 1u, 1.0f);
        store<U8>(6356364u, 0, 1u);
    }
    store<U8>(frame, 14, 0u);
    store<U16>(frame, 120, 0u);
    store<U8>(frame, 122, 0u);
    store<U16>(frame, 12, 0u);
    setfillcolor(load<U32>(frame, 780), (frame + 12u));
    entity = load<U32>(frame, 780);
    body = owners382(6355504u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(entity);
        word0 = load<U32>(entity, 228);
        word1 = load<U32>(body, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6355892u, 0)));
    }
    store<U8>(frame, 10, 122u);
    store<U16>(frame, 112, 31354u);
    store<U8>(frame, 114, 122u);
    store<U16>(frame, 8, 31354u);
    setfillcolor(load<U32>(frame, 780), (frame + 8u));
    entity = load<U32>(frame, 780);
    body = owners382(6355936u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(entity);
        word0 = load<U32>(entity, 228);
        word1 = load<U32>(body, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6356324u, 0)));
    }
    canvasview{canvas}.setmatrixab(load<U64>(frame, 752));
    canvasview{canvas}.settranslationbits(load<U64>(frame, 768));
    canvasview{canvas}.setmatrixcd(load<U64>(frame, 760));
    canvasview{canvas}.setdirty(1u);
    clientmem::popframe(frame, 784);
}

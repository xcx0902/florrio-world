#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"
#include "ui/inventorygrid.hpp"

// 世界繪製共用類型：crystal

// 原函式 7747
void artcrystal(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F32 canvastranslatey;
    F32 canvasb;
    F32 canvasd;
    F32 canvastranslatey2;
    F32 canvasb2;
    F32 canvastranslatex2;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value15 = 0;
    F32 canvastranslatex;
    F32 canvasa;
    F32 canvasc;
    F32 canvasa2;
    F32 value16 = 0, real0;
    U32 value17 = 0, value18 = 0, word0, word1, word2;
    F64 value19 = 0, value20 = 0, decimal1, decimal4;
    F64 time_ms;
    F64 maximum;
    value17 = stackptr + 4294967232u;
    stackptr = value17;
    canvasview{canvas}.savetransform(value17, 40);
    if (entity) {
        value18 = entities::entityview{entity}.radius();
        if (!entities::radiusview{value18}.interpolating()) {
            real0 = entities::radiusview{value18}.target();
            goto done3;
        }
        time_ms = clockms();
        real0 = entities::radiusview{value18}.target();
        elapsed = entities::radiusview{value18}.start();
        decimal1 = (time_ms - entities::radiusview{value18}.starttime()) / 120.0;
        maximum = __builtin_wasm_max_f64(decimal1, 0.0);
        real0 = F32((((F64((real0 - elapsed))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(elapsed)));
    done3:;
        word2 = load<U32>(body, 0);
        word2 = load<U32>(word2, 48);
        real0 = real0 / reinterpret_cast<F32(*)(U32)>(word2)(body);
        goto done2;
    }
    real0 = 1.0f;
done2:;
    elapsed = real0;
    canvasview{canvas}.setdirty(1u);
    canvastranslatey = canvasview{canvas}.translatey();
    canvasb = canvasview{canvas}.b();
    value6 = canvasb * 0.0f;
    canvasd = canvasview{canvas}.d();
    value10 = canvasd * 0.0f;
    value5 = canvastranslatey + (value6 + value10);
    canvasview{canvas}.settranslatey(value5);
    canvastranslatex = canvasview{canvas}.translatex();
    canvasa = canvasview{canvas}.a();
    value13 = canvasa * 0.0f;
    canvasc = canvasview{canvas}.c();
    value15 = canvasc * 0.0f;
    value4 = canvastranslatex + (value13 + value15);
    canvasview{canvas}.settranslatex(value4);
    value16 = canvastranslatey * 0.0f;
    value7 = value16 + (value6 + (elapsed * canvasd));
    canvasview{canvas}.setd(value7);
    value9 = canvastranslatex * 0.0f;
    value6 = value9 + (value13 + (elapsed * canvasc));
    canvasview{canvas}.setc(value6);
    value8 = value16 + ((canvasb * elapsed) + value10);
    canvasview{canvas}.setb(value8);
    elapsed = value9 + ((canvasa * elapsed) + value15);
    canvasview{canvas}.seta(elapsed);
    canvasview{canvas}.savetransform(value17, 16);
    if (!(U32(load<U8>(6363808u, 0)) & 1u)) {
        recordwriters547((value17 + 8u), 388947u);
        word1 = load<U32>(value17, 8);
        word2 = load<U32>(value17, 12);
        word0 = browserhooks507(6363800u, word1, word2);
        store<U8>(6363808u, 0, 1u);
        value5 = canvasview{canvas}.translatey();
        value7 = canvasview{canvas}.d();
        value8 = canvasview{canvas}.b();
        value4 = canvasview{canvas}.translatex();
        value6 = canvasview{canvas}.c();
        elapsed = canvasview{canvas}.a();
    }
    canvasview{canvas}.setdirty(1u);
    value9 = value8 * 0.0f;
    value10 = value7 * 0.0f;
    value11 = value5 + (value9 + value10);
    value12 = value5 * 0.0f;
    value5 = value12 + ((value8 * 0.3499999940395355f) + value10);
    value7 = value12 + (value9 + (value7 * 0.3499999940395355f));
    canvasview{canvas}.settranslatey((value11 + ((value5 * -150.0f) + (value7 * -155.0f))));
    value8 = elapsed * 0.0f;
    value9 = value6 * 0.0f;
    value10 = value4 + (value8 + value9);
    value4 = value4 * 0.0f;
    elapsed = value4 + ((elapsed * 0.3499999940395355f) + value9);
    value4 = value4 + (value8 + (value6 * 0.3499999940395355f));
    canvasview{canvas}.settranslatex((value10 + ((elapsed * -150.0f) + (value4 * -155.0f))));
    value6 = value11 * 0.0f;
    canvasview{canvas}.setd((value6 + ((value5 * 0.0f) + value7)));
    value8 = value10 * 0.0f;
    canvasview{canvas}.setc((value8 + ((elapsed * 0.0f) + value4)));
    canvasview{canvas}.setb((value6 + (value5 + (value7 * 0.0f))));
    canvasview{canvas}.seta((value8 + (elapsed + (value4 * 0.0f))));
    indirect678(load<U32>(6363800u, 0), canvas);
    canvasview{canvas}.restoretransform(value17, 16);
    canvasview{canvas}.setdirty(1u);
    canvastranslatey2 = canvasview{canvas}.translatey();
    canvasb2 = canvasview{canvas}.b();
    value7 = canvasb2 * 0.0f;
    elapsed = canvasview{canvas}.d();
    value6 = canvastranslatey2 + (value7 + (elapsed * -25.0f));
    value5 = canvastranslatey2 * 0.0f;
    value4 = value5 + (canvasb2 + (elapsed * 0.0f));
    value8 = value4 * 0.0f;
    value5 = value5 + (value7 + elapsed);
    value7 = value5 * 0.0f;
    canvasview{canvas}.settranslatey((value6 + (value8 + value7)));
    canvastranslatex2 = canvasview{canvas}.translatex();
    canvasa2 = canvasview{canvas}.a();
    value11 = canvasa2 * 0.0f;
    elapsed = canvasview{canvas}.c();
    value12 = canvastranslatex2 + (value11 + (elapsed * -25.0f));
    value9 = canvastranslatex2 * 0.0f;
    value10 = value9 + (canvasa2 + (elapsed * 0.0f));
    value13 = value10 * 0.0f;
    elapsed = value9 + (value11 + elapsed);
    value9 = elapsed * 0.0f;
    canvasview{canvas}.settranslatex((value12 + (value13 + value9)));
    value6 = value6 * 0.0f;
    canvasview{canvas}.setd((value6 + (value8 + (value5 * 0.4000000059604645f))));
    value5 = value12 * 0.0f;
    canvasview{canvas}.setc((value5 + (value13 + (elapsed * 0.4000000059604645f))));
    canvasview{canvas}.setb((value6 + ((value4 * 0.4000000059604645f) + value7)));
    canvasview{canvas}.seta((value5 + ((value10 * 0.4000000059604645f) + value9)));
    value20 = clockms();
    if (load<U8>(4648928u, 0)) {
        value19 = load<F64>(4648920u, 0);
        goto done6;
    }
    if (!load<U8>(4648913u, 0)) {
        store<U32>(value17, 0, 0u);
        body = browserint(4614215u, 303300u, value17);
        store<U8>(4648913u, 0, 1u);
        body = body != 0u;
        store<U8>(4648912u, 0, body);
        goto done8;
    }
    body = U32(load<U8>(4648912u, 0));
done8:;
    value19 = browserdouble((body ? 4614279u : 4614309u), 4601969u, 0u);
    store<U8>(4648928u, 0, 1u);
    store<F64>(4648920u, 0, value19);
done6:;
    canvasview{canvas}.setdirty(1u);
    const F32 canvastranslatey3 = canvasview{canvas}.translatey();
    const F32 canvasb3 = canvasview{canvas}.b();
    value7 = canvasb3 * 0.0f;
    elapsed = canvasview{canvas}.d();
    decimal4 = values453(((value20 - value19) * 0.002), 6.283185307179586);
    value8 = F32((trigsine(decimal4) * 5.0));
    value9 = canvastranslatey3 + (value7 + (elapsed * value8));
    value6 = canvastranslatey3 * 0.0f;
    value5 = value6 + (canvasb3 + (elapsed * 0.0f));
    elapsed = value6 + (value7 + elapsed);
    canvasview{canvas}.settranslatey((value9 + ((value5 * -60.0f) + (elapsed * -85.0f))));
    const F32 canvastranslatex3 = canvasview{canvas}.translatex();
    value6 = canvastranslatex3 * 0.0f;
    const F32 canvasa3 = canvasview{canvas}.a();
    const F32 canvasc2 = canvasview{canvas}.c();
    value7 = value6 + (canvasa3 + (canvasc2 * 0.0f));
    value11 = canvasa3 * 0.0f;
    value6 = value6 + (value11 + canvasc2);
    value4 = canvastranslatex3 + (value11 + (canvasc2 * value8));
    canvasview{canvas}.settranslatex((((value7 * -60.0f) + (value6 * -85.0f)) + value4));
    value8 = value9 * 0.0f;
    canvasview{canvas}.setd((value8 + ((value5 * 0.0f) + elapsed)));
    value4 = value4 * 0.0f;
    canvasview{canvas}.setc((value4 + ((value7 * 0.0f) + value6)));
    canvasview{canvas}.setb((value8 + (value5 + (elapsed * 0.0f))));
    canvasview{canvas}.seta((value4 + (value7 + (value6 * 0.0f))));
    mathusers2553();
    if (entity) {
        if (!(U32(load<U8>(6363880u, 0)) & 1u)) {
            recordwriters2552(6363816u);
            store<U8>(6363880u, 0, 1u);
        }
        recordwriters2551(canvas, 6363816u, 0.0, 0u);
    }
    canvasview{canvas}.setmatrixab(load<U64>(value17, 40));
    canvasview{canvas}.settranslationbits(load<U64>(value17, 56));
    canvasview{canvas}.setmatrixcd(load<U64>(value17, 48));
    canvasview{canvas}.setdirty(1u);
    clientmem::popframe(value17, 64);
}

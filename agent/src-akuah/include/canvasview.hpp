#pragma once

// 位址視圖：不建立原生指標，保留線性記憶體的範圍檢查與未對齊讀寫。
struct canvasview {
    U32 base;
    // 逐對保留矩陣的原始位元，包括負零。
    INLINE U64 matrixab() const { return load<U64>(base, 0); }
    INLINE void setmatrixab(U64 v) const { store<U64>(base, 0, v); }
    INLINE U64 matrixcd() const { return load<U64>(base, 8); }
    INLINE void setmatrixcd(U64 v) const { store<U64>(base, 8, v); }
    INLINE U64 translationbits() const { return load<U64>(base, 16); }
    INLINE void settranslationbits(U64 v) const { store<U64>(base, 16, v); }

    // 保留原始基址；三次存取各自檢查位址溢位，順序固定為平移、CD、AB。
    INLINE void savetransform(U32 dest, U32 offset) const {
        store<U64>(dest, offset + 16, translationbits());
        store<U64>(dest, offset + 8, matrixcd());
        store<U64>(dest, offset, matrixab());
    }
    INLINE void restoretransform(U32 src, U32 offset) const {
        settranslationbits(load<U64>(src, offset + 16));
        setmatrixcd(load<U64>(src, offset + 8));
        setmatrixab(load<U64>(src, offset));
    }

    INLINE U32 linecap() const { return load<U32>(base, 52); }
    INLINE void setlinecap(U32 v) const { store<U32>(base, 52, v); }
    INLINE U8 linejoin() const { return load<U8>(base, 56); }
    INLINE void setlinejoin(U8 v) const { store<U8>(base, 56, v); }
    INLINE U32 linewidthbits() const { return load<U32>(base, 60); }
    INLINE void setlinewidthbits(U32 v) const { store<U32>(base, 60, v); }
    INLINE U8 composite() const { return load<U8>(base, 177); }
    INLINE void setcomposite(U8 v) const { store<U8>(base, 177, v); }
    INLINE U32 tintbits() const { return load<U32>(base, 216); }
    INLINE void settintbits(U32 v) const { store<U32>(base, 216, v); }
    INLINE F32 a() const { return load<F32>(base, clientmem::canvasfield::a); }
    INLINE void seta(F32 v) const { store<F32>(base, clientmem::canvasfield::a, v); }
    INLINE F32 b() const { return load<F32>(base, clientmem::canvasfield::b); }
    INLINE void setb(F32 v) const { store<F32>(base, clientmem::canvasfield::b, v); }
    INLINE F32 c() const { return load<F32>(base, clientmem::canvasfield::c); }
    INLINE void setc(F32 v) const { store<F32>(base, clientmem::canvasfield::c, v); }
    INLINE F32 d() const { return load<F32>(base, clientmem::canvasfield::d); }
    INLINE void setd(F32 v) const { store<F32>(base, clientmem::canvasfield::d, v); }
    INLINE F32 translatex() const { return load<F32>(base, clientmem::canvasfield::translatex); }
    INLINE void settranslatex(F32 v) const { store<F32>(base, clientmem::canvasfield::translatex, v); }
    INLINE F32 translatey() const { return load<F32>(base, clientmem::canvasfield::translatey); }
    INLINE void settranslatey(F32 v) const { store<F32>(base, clientmem::canvasfield::translatey, v); }
    INLINE U8 dirty() const { return load<U8>(base, clientmem::canvasfield::dirty); }
    INLINE void setdirty(U8 v) const { store<U8>(base, clientmem::canvasfield::dirty, v); }
    INLINE F32 parenta() const { return load<F32>(base, 104); }
    INLINE void setparenta(F32 v) const { store<F32>(base, 104, v); }
    INLINE F32 parentb() const { return load<F32>(base, 108); }
    INLINE void setparentb(F32 v) const { store<F32>(base, 108, v); }
    INLINE F32 parentc() const { return load<F32>(base, 112); }
    INLINE void setparentc(F32 v) const { store<F32>(base, 112, v); }
    INLINE F32 parentd() const { return load<F32>(base, 116); }
    INLINE void setparentd(F32 v) const { store<F32>(base, 116, v); }
    INLINE F32 parenttranslatex() const { return load<F32>(base, 120); }
    INLINE void setparenttranslatex(F32 v) const { store<F32>(base, 120, v); }
    INLINE F32 parenttranslatey() const { return load<F32>(base, 124); }
    INLINE void setparenttranslatey(F32 v) const { store<F32>(base, 124, v); }
    INLINE U8 hasparent() const { return load<U8>(base, 144); }
    INLINE void sethasparent(U8 v) const { store<U8>(base, 144, v); }
    INLINE F64 opacity() const { return load<F64>(base, clientmem::canvasfield::opacity); }
    INLINE void setopacity(F64 v) const { store<F64>(base, clientmem::canvasfield::opacity, v); }
    INLINE U8 grayscale() const { return load<U8>(base, 192); }
    INLINE void setgrayscale(U8 v) const { store<U8>(base, 192, v); }
    INLINE U8 tintred() const { return load<U8>(base, 216); }
    INLINE void settintred(U8 v) const { store<U8>(base, 216, v); }
    INLINE U8 tintgreen() const { return load<U8>(base, 217); }
    INLINE void settintgreen(U8 v) const { store<U8>(base, 217, v); }
    INLINE U8 tintblue() const { return load<U8>(base, 218); }
    INLINE void settintblue(U8 v) const { store<U8>(base, 218, v); }
    INLINE U8 tintalpha() const { return load<U8>(base, 219); }
    INLINE void settintalpha(U8 v) const { store<U8>(base, 219, v); }
    INLINE U32 id() const { return load<U32>(base, clientmem::canvasfield::id); }
    INLINE void setid(U32 v) const { store<U32>(base, clientmem::canvasfield::id, v); }
};

#pragma once

// 共享記憶體的位址視圖。每次存取均保留原本的 volatile 讀寫與位址檢查。
namespace entities {
struct entityview {
    U32 base;
    INLINE U32 registry() const { return load<U32>(base, 0); }
    INLINE void setregistry(U32 v) const { store<U32>(base, 0, v); }
    INLINE U32 referenceowner() const { return load<U32>(base, 4); }
    INLINE void setreferenceowner(U32 v) const { store<U32>(base, 4, v); }
    INLINE U32 referencenext() const { return load<U32>(base, 8); }
    INLINE void setreferencenext(U32 v) const { store<U32>(base, 8, v); }
    INLINE U32 referenceprev() const { return load<U32>(base, 12); }
    INLINE void setreferenceprev(U32 v) const { store<U32>(base, 12, v); }
    INLINE U32 handle() const { return load<U32>(base, 28); }
    INLINE void sethandle(U32 v) const { store<U32>(base, 28, v); }
    INLINE U32 activeowner() const { return load<U32>(base, 32); }
    INLINE void setactiveowner(U32 v) const { store<U32>(base, 32, v); }
    INLINE U32 activeprev() const { return load<U32>(base, 36); }
    INLINE void setactiveprev(U32 v) const { store<U32>(base, 36, v); }
    INLINE U32 activenext() const { return load<U32>(base, 40); }
    INLINE void setactivenext(U32 v) const { store<U32>(base, 40, v); }
    INLINE U32 secondaryowner() const { return load<U32>(base, 44); }
    INLINE void setsecondaryowner(U32 v) const { store<U32>(base, 44, v); }
    INLINE U8 snapshotflags() const { return load<U8>(base, 56); }
    INLINE void setsnapshotflags(U8 v) const { store<U8>(base, 56, v); }
    INLINE U8 parentflags() const { return load<U8>(base, 60); }
    INLINE void setparentflags(U8 v) const { store<U8>(base, 60, v); }
    INLINE U32 radius() const { return load<U32>(base, 76); }
    INLINE void setradius(U32 v) const { store<U32>(base, 76, v); }
    INLINE U32 flash() const { return load<U32>(base, 80); }
    INLINE void setflash(U32 v) const { store<U32>(base, 80, v); }
    INLINE U32 pose() const { return load<U32>(base, 84); }
    INLINE void setpose(U32 v) const { store<U32>(base, 84, v); }
    INLINE U32 parent() const { return load<U32>(base, 136); }
    INLINE void setparent(U32 v) const { store<U32>(base, 136, v); }
};

struct radiusview {
    U32 base;
    INLINE U32 owner() const { return load<U32>(base, 0); }
    INLINE void setowner(U32 v) const { store<U32>(base, 0, v); }
    INLINE F32 target() const { return load<F32>(base, 16); }
    INLINE void settarget(F32 v) const { store<F32>(base, 16, v); }
    INLINE F32 start() const { return load<F32>(base, 20); }
    INLINE void setstart(F32 v) const { store<F32>(base, 20, v); }
    INLINE F64 starttime() const { return load<F64>(base, 24); }
    INLINE void setstarttime(F64 v) const { store<F64>(base, 24, v); }
    INLINE U8 interpolating() const { return load<U8>(base, 32); }
    INLINE void setinterpolating(U8 v) const { store<U8>(base, 32, v); }
    INLINE F32 scale() const { return load<F32>(base, 92); }
    INLINE void setscale(F32 v) const { store<F32>(base, 92, v); }
};

struct poseview {
    U32 base;
    INLINE U32 owner() const { return load<U32>(base, 0); }
    INLINE void setowner(U32 v) const { store<U32>(base, 0, v); }
    INLINE U8 ready() const { return load<U8>(base, 352); }
    INLINE void setready(U8 v) const { store<U8>(base, 352, v); }
    INLINE F64 worldx() const { return load<F64>(base, 360); }
    INLINE void setworldx(F64 v) const { store<F64>(base, 360, v); }
    INLINE F64 worldy() const { return load<F64>(base, 368); }
    INLINE void setworldy(F64 v) const { store<F64>(base, 368, v); }
    INLINE F64 worldangle() const { return load<F64>(base, 376); }
    INLINE void setworldangle(F64 v) const { store<F64>(base, 376, v); }
};

struct flashview {
    U32 base;
    INLINE U32 count() const { return load<U32>(base, 68); }
    INLINE void setcount(U32 v) const { store<U32>(base, 68, v); }
    INLINE U32 capacity() const { return load<U32>(base, 72); }
    INLINE void setcapacity(U32 v) const { store<U32>(base, 72, v); }
    INLINE U32 entries() const { return load<U32>(base, 76); }
    INLINE void setentries(U32 v) const { store<U32>(base, 76, v); }
};

// owners783 回傳 owner + 104。增量更新以元件為基準，完整快照以 owner 為基準。
struct rosterlayout {
    static constexpr U32 inowner = 104, count = 10;
    static constexpr U32 handles = 12, values = 96, texts = 188;
};

struct rosterownerview {
    U32 base;
    INLINE void setvalue(U32 index, U32 value) const {
        store<U32>(base, rosterlayout::inowner + rosterlayout::values + index * 4u, value);
    }
    INLINE U32 texts() const { return base + (rosterlayout::inowner + rosterlayout::texts); }
};

// owners899 的兩組資料各有四筆；完整快照分別讀取，保留中間的間隔。
struct pairedlayout {
    static constexpr U32 count = 4;
    static constexpr U32 firsthandles = 12, secondhandles = 44;
    static constexpr U32 firsttexts = 76, secondtexts = 140, bytes = 204;
    static constexpr U32 firsttext(U32 i) { return firsttexts + i * 12u; }
    static constexpr U32 secondtext(U32 i) { return secondtexts + i * 12u; }
};

struct mobview {
    U32 base;
    INLINE U32 owner() const { return load<U32>(base, 0); }
    INLINE void setowner(U32 v) const { store<U32>(base, 0, v); }
    INLINE U8 kind() const { return load<U8>(base, 12); }
    INLINE void setkind(U8 v) const { store<U8>(base, 12, v); }
    INLINE U32 renderer() const { return load<U32>(base, 32); }
    INLINE void setrenderer(U32 v) const { store<U32>(base, 32, v); }
};

}

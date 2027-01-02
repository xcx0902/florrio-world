#pragma once
#include "entities/registry.hpp"
#include "entities/textstorage.hpp"

namespace entities {
// 呼叫端已確認長度且將游標推進至 pos + 1；第一個位元組仍在此讀取。
// 保留兩種位址運算順序。posFirst 是編譯期常數，不增加執行期分支。
template<bool posFirst> INLINE U32 handlepayload(U32 reader, U32 data, U32 pos) {
    U32 raw = load<U8>(data + pos, 0);
    store<U32>(reader, 8, pos + 2);
    raw |= U32(load<U8>(posFirst ? (pos + 1) + data : data + pos + 1, 0)) << 8;
    store<U32>(reader, 8, pos + 3);
    raw |= U32(load<U8>(posFirst ? (pos + 2) + data : data + pos + 2, 0)) << 16;
    store<U32>(reader, 8, pos + 4);
    raw |= U32(load<U8>(posFirst ? (pos + 3) + data : data + pos + 3, 0)) << 24;
    return __builtin_rotateleft32(raw, 15);
}

inline U32 readhandlebytes(U32 reader, U32 data, U32 pos) {
    return handlepayload<false>(reader, data, pos);
}

// 快照讀取器佔用共享框架前 16 位元組；元件解碼器可透過同一地址推進游標。
struct snapshotreader {
    U32 base;
    INLINE U32 data() const { return load<U32>(base, 0); }
    INLINE U32 length() const { return load<U32>(base, 4); }
    INLINE U32 position() const { return load<U32>(base, 8); }
    INLINE U32 bitoffset() const { return load<U32>(base, 12); }
    INLINE void setdata(U32 p) const { store<U32>(base, 0, p); }
    INLINE void setlength(U32 n) const { store<U32>(base, 4, n); }
    INLINE void seek(U32 pos) const { store<U32>(base, 8, pos); }
    INLINE void setbitoffset(U32 bit) const { store<U32>(base, 12, bit); }
    INLINE void resetcursor() const { store<U64>(base, 8, 0ull); }

    INLINE U32 alignbyte() const {
        if (!bitoffset()) return position();
        setbitoffset(0);
        const U32 next = position() + 1u;
        seek(next);
        return next;
    }

    INLINE U32 readbyte(U32 pos) const {
        const U32 next = pos + 1u;
        if (next > length()) return 0u;
        seek(next);
        return load<U8>(data() + pos, 0);
    }

    // 每組首項沿用 alignbyte，其餘逐一處理，保留每次寫入和溢位檢查。
    template<U32 Count, U32 Index = 0>
    INLINE void readhandles(U32 dest, U32 offset) const {
        const U32 handle = Index == 0 ? readhandleat(alignbyte()) : readhandle();
        store<U32>(dest, offset + Index * 4u, handle);
        if constexpr (Index + 1 < Count) readhandles<Count, Index + 1>(dest, offset);
    }

    INLINE void readrosterhandles(U32 owner) const {
        readhandles<rosterlayout::count>(owner, rosterlayout::inowner + rosterlayout::handles);
    }
    INLINE void readpairedhandles(U32 component) const {
        readhandles<pairedlayout::count>(component, pairedlayout::firsthandles);
        readhandles<pairedlayout::count>(component, pairedlayout::secondhandles);
    }

    // 呼叫端已檢查長度上限。短字串的長度標記位於暫存區末端。
    static INLINE U32 shorttext(U32 scratch, U32 size) {
        store<U8>(scratch, 19, size);
        return scratch + 8u;
    }
    static INLINE U32 longtext(U32 scratch, U32 size) {
        const U32 capacity = (size + 16u) & 0xfffffff0u;
        const U32 ptr = newblock(capacity);
        store<U32>(scratch, 16, capacity | 0x80000000u);
        store<U32>(scratch, 8, ptr);
        store<U32>(scratch, 12, size);
        return ptr;
    }

    // 呼叫端已確認 pos < limit；遇到零仍須消耗這個位元組。
    INLINE U8 readtextbyte(U32 bytes, U32 pos) const {
        seek(pos + 1u);
        return load<U8>(pos + bytes, 0);
    }

    // 保留逐位元組的讀寫次序，以及後續程式可能重用的前綴長度。
    static INLINE U32 copytext(U32 dest, U32 src, U32 end, U32 pos, U32 bytes) {
        const U32 prefix = (end - src) & 7u;
        if (src != end) {
            if (prefix) {
                U32 copied = 0;
                do {
                    store<U8>(dest, 0, load<U8>(src, 0));
                    ++dest;
                    ++src;
                } while (++copied != prefix);
            }
            // (end - bytes - pos) - 1；保持原有無號運算順序。
            if (((~pos + end) - bytes) >= 7u) {
                do {
                    store<U8>(dest, 0, load<U8>(src, 0));
                    store<U8>(dest, 1, load<U8>(src, 1));
                    store<U8>(dest, 2, load<U8>(src, 2));
                    store<U8>(dest, 3, load<U8>(src, 3));
                    store<U8>(dest, 4, load<U8>(src, 4));
                    store<U8>(dest, 5, load<U8>(src, 5));
                    store<U8>(dest, 6, load<U8>(src, 6));
                    store<U8>(dest, 7, load<U8>(src, 7));
                    dest += 8u;
                    src += 8u;
                } while (src != end);
            }
        }
        store<U8>(dest, 0, 0u);
        return prefix;
    }

    // 釋放原本的長字串，再接收暫存區中的 12 位元組字串（含所有權）。
    static INLINE void taketext(U32 dest, U32 offset, U32 scratch) {
        releasetext(dest, offset);
        store<U64>(dest, offset, load<U64>(scratch, 8));
        store<U32>(dest, offset + 8u, load<U32>(scratch, 16));
    }

    INLINE U32 readbyte() const { return readbyte(alignbyte()); }

    // 保留先判斷未對齊的分支；已對齊或外部已取得位置時用 readhandleat。
    INLINE U32 readhandle() const {
        U32 pos;
        if (bitoffset()) {
            setbitoffset(0u);
            pos = position() + 1u;
            seek(pos);
        } else {
            pos = position();
        }
        return readhandleat(pos);
    }

    INLINE U32 readhandleat(U32 pos) const {
        if (pos + 4u > length()) return 0u;
        seek(pos + 1u);
        return handlepayload<true>(base, data(), pos);
    }

    // 迴圈已保存資料地址和長度，沿用呼叫端的位置，不重複對齊。
    INLINE U32 readcachedhandle(U32 pos, U32 bytes, U32 limit) const {
        if (limit >= pos + 4u) {
            seek(pos + 1u);
            return handlepayload<true>(base, bytes, pos);
        }
        return 0u;
    }

    // 續接位元組的低 7 位承載資料，最高位表示後面還有位元組。
    static INLINE bool morevarbytes(U32 byte) { return S32(S8(byte)) < 0; }
    static INLINE U32 appendvarbyte(U32 value, U32 byte, U32 shift) {
        return ((byte & 127u) << (shift & 31u)) | value;
    }

    // 呼叫端已檢查長度。沿用快取的資料地址，先更新游標，再讀取原始位元組。
    INLINE U32 varpayload(U32 bytes, U32 pos, U32 next) const {
        seek(next);
        return load<U8>(pos + bytes, 0);
    }

    enum class rollover { seekfirst, resetfirst };
    INLINE bool readbit(rollover order = rollover::seekfirst) const {
        const U32 pos = position();
        const U32 next = pos + 1u;
        if (next > length()) return false;
        const U32 byte = load<U8>(data() + pos, 0);
        const U32 bit = bitoffset();
        setbitoffset(bit + 1u);
        const bool result = (byte & (1u << (bit & 31))) != 0;
        if (bit + 1u == 8u) {
            // 原始兩條路徑在跨位元組時的寫入順序不同。
            if (order == rollover::seekfirst) {
                seek(next);
                setbitoffset(0u);
            } else {
                setbitoffset(0u);
                seek(next);
            }
        }
        return result;
    }

    // 先對齊。剩餘資料不足時保留對齊後的游標。非正規數、零、無窮和 NaN 回傳正零。
    INLINE F32 readfloat() const {
        const U32 pos = alignbyte();
        const U32 next = pos + 4u;
        if (next > length()) return 0.0f;
        return readfloatpayload(pos);
    }

    // 呼叫端已確認 pos + 4u <= length()。先讀取，再推進共用游標。
    INLINE F32 readfloatpayload(U32 pos) const {
        const F32 value = load<F32>(data() + pos, 0);
        seek(pos + 4u);
        const F32 magnitude = __builtin_fabsf(value);
        const bool infinite = magnitude >= __builtin_inff();
        const bool tiny = magnitude < 1.1754944e-38f;
        return tiny ? 0.0f : (value == value ? (infinite ? 0.0f : value) : 0.0f);
    }

    INLINE F64 readdouble() const {
        const U32 pos = alignbyte();
        const U32 next = pos + 8u;
        if (next > length()) return 0.0;
        const F64 value = load<F64>(data() + pos, 0);
        seek(next);
        const F64 magnitude = __builtin_fabs(value);
        const bool infinite = magnitude >= __builtin_inf();
        const bool tiny = magnitude < 2.2250738585072014e-308;
        return tiny ? 0.0 : (value == value ? (infinite ? 0.0 : value) : 0.0);
    }

};

inline U32 pagepointer(U32 world, U32 handle) {
    return world + 8 + pagebase + ((handle >> 9) & 63) * 4;
}

void releasesnapshotslot(U32 world, U32 entity, U32 frame);
U32 acquiresnapshotslot(U32 world, U32 handle, U32 frame);

// 標頭以 203 進行互斥或，分別判斷新到達、略過清單與完整更新。
inline U32 applysnapshotheader(U32 entity, U32 wire) {
    const U32 flags = (wire ^ 203u) & 255u;
    if (flags & 128u) entities::entityview{entity}.setsnapshotflags(entities::entityview{entity}.snapshotflags() | 1u);
    return flags;
}

inline void installsnapshotcomponents(U32 entity, U32 reader, U32 flags) {
    if (!(flags & 64u)) installcomponents(entity, reader, flags);
}
}

#pragma once

// 線性記憶體欄位：不快取值，不合併相鄰的 volatile 操作。
namespace clientstate {
template<class T, U32 Address> struct slot {
    static constexpr U32 address = Address;
    static INLINE T get() { return load<T>(Address, 0); }
    static INLINE void set(T value) { store<T>(Address, 0, value); }
};

using allocatehook = slot<U32, 4611644>;
using callochook = slot<U32, 4611648>;
using reallochook = slot<U32, 4611652>;
using freehook = slot<U32, 4611656>;
using allocations = slot<U32, 4611660>;
using commandpending = slot<U32, 4648940>;
using commandbytes = slot<U32, 4648944>;
using commandcapacity = slot<U32, 4648948>;
using commanddata = slot<U32, 4648952>;
using discoveryactive = slot<U8, 5662544>;
using discoveryinit = slot<U8, 5662552>;
using discoveryloaded = slot<U8, 5662553>;
using canvasnextid = slot<U32, 4648956>;
using canvasfreecount = slot<U32, 4648960>;
using canvasfreecapacity = slot<U32, 4648964>;
using canvasfreeids = slot<U32, 4648968>;
using gradientnextid = slot<U32, 4648972>;
using gradientfreecount = slot<U32, 4648976>;
using gradientfreecapacity = slot<U32, 4648980>;
using gradientfreeids = slot<U32, 4648984>;
using imagenextid = slot<U32, 4649004>;
using imagefreecount = slot<U32, 4649008>;
using imagefreecapacity = slot<U32, 4649012>;
using imagefreeids = slot<U32, 4649016>;
using pathnextid = slot<U32, 4649020>;
using pathfreecount = slot<U32, 4649024>;
using pathfreecapacity = slot<U32, 4649028>;
using pathfreeids = slot<U32, 4649032>;

INLINE void ensurediscovery() {
    if (!discoveryinit::get()) discoveryinit::set(1);
    if (!discoveryloaded::get()) {
        strings394();
        discoveryloaded::set(1);
    }
}
}

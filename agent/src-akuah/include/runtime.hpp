#pragma once
// 瀏覽器與用戶端共用線性記憶體，指標以位元組為單位。
using U8 = unsigned char; using S8 = signed char;
using U16 = unsigned short; using S16 = short;
using U32 = unsigned; using S32 = int;
using U64 = unsigned long long; using S64 = long long;
using F32 = float; using F64 = double;
static_assert(sizeof(void*) == 4 && sizeof(U64)==8);
extern volatile U32 __attribute__((address_space(1))) stackptr asm("client_sp");
// 保留未對齊存取、讀寫順序及越界中斷。
template<class T> struct __attribute__((packed,may_alias)) cell { T value; };
#define INLINE inline __attribute__((always_inline))
#include "clientmem.hpp"
INLINE U32 address(U32 base, U32 offset) {
    U32 p = base + offset;
    if (p < base) __builtin_trap();
    return p;
}
template<class T> INLINE T load(U32 base, U32 offset) {
    return reinterpret_cast<volatile cell<T> *>(address(base, offset))->value;
}
template<class T> INLINE void store(U32 base, U32 offset, T value) {
    reinterpret_cast<volatile cell<T> *>(address(base, offset))->value = value;
}
#include "canvasview.hpp"
#include "entities/views.hpp"
template<class T> INLINE T udiv(T a, T b) { if (!b) __builtin_trap(); return a/b; }
template<class T> INLINE T urem(T a, T b) { if (!b) __builtin_trap(); return a%b; }
template<class S,class T> INLINE T sdiv(T a, T b) {
    if (!b || (b==~T(0) && a==(T(1)<<(sizeof(T)*8-1)))) __builtin_trap();
    return T(S(a)/S(b));
}
template<class S,class T> INLINE T srem(T a, T b) {
    if (!b) __builtin_trap();
    return b==~T(0) ? 0 : T(S(a)%S(b));
}

#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"

// 原函式 1428
void indirect1428(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7) {
    U32 value7 = 0, value8 = 0, value9 = 0, frame = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, word0;
    U32 word1;
    F32 value18 = 0, value19 = 0, value20 = 0, real0;
    frame = clientmem::pushframe(32);
    if (!arg5) goto done2;
repeat3:;
    if (S32(arg4) <= S32(arg7)) goto done5;
    if (S32(arg5) <= S32(arg7)) goto done5;
    if (!arg4) goto done2;
    value18 = load<F32>(arg2, 8);
    do {
        value19 = load<F32>(arg1, 8);
        if (value19 != value18) {
            if (!U32(value18 < value19)) goto done7;
            goto done4;
        }
        real0 = load<F32>(arg2, 0);
        if (real0 < load<F32>(arg1, 0)) goto done4;
    done7:;
        arg1 = arg1 + 24u;
        --arg4;
    } while (arg4);
    goto done2;
done5:;
    if (S32(arg4) <= S32(arg5)) {
        if (arg1 == arg2) goto done2;
        value9 = 0u;
        arg4 = arg6;
        value7 = arg1;
        do {
            arg5 = arg4;
            store<U64>(arg5, 0, load<U64>(value7, 0));
            store<U32>(arg5, 16, load<U32>(value7, 16));
            store<U64>(arg5, 8, load<U64>(value7, 8));
            arg4 = load<U32>(value7, 20);
            store<U32>(value7, 20, 0u);
            store<U32>(arg5, 20, arg4);
            arg4 = arg5 + 24u;
            ++value9;
            value7 = value7 + 24u;
            word0 = value7;
        } while (word0 != arg2);
        if (arg4 == arg6) goto done9;
        value7 = arg6;
        do {
            if (arg2 == arg3) {
                do {
                    store<U64>(arg1, 0, load<U64>(value7, 0));
                    store<U32>(arg1, 16, load<U32>(value7, 16));
                    store<U64>(arg1, 8, load<U64>(value7, 8));
                    arg3 = load<U32>(value7, 20);
                    store<U32>(value7, 20, 0u);
                    arg2 = load<U32>(arg1, 20);
                    store<U32>(arg1, 20, arg3);
                    if (arg2) {
                        word0 = arg2;
                        word1 = load<U32>(arg2, 0);
                        word1 = load<U32>(word1, 4);
                        reinterpret_cast<void(*)(U32)>(word1)(word0);
                    }
                    arg1 = arg1 + 24u;
                    arg2 = U32(arg5 == value7);
                    value7 = value7 + 24u;
                } while (!arg2);
                goto done9;
            }
            value18 = load<F32>((arg2 + 8u), 0u);
            real0 = value18;
            value19 = load<F32>((value7 + 8u), 0u);
            if (real0 != value19) {
                if (value18 < value19) goto done18;
                goto done17;
            }
            real0 = load<F32>(arg2, 0);
            if (!U32(real0 < load<F32>(value7, 0))) goto done17;
        done18:;
            store<U64>(arg1, 0, load<U64>(arg2, 0));
            store<U32>(arg1, 16, load<U32>(arg2, 16));
            store<U64>(arg1, 8, load<U64>(arg2, 8));
            value8 = load<U32>(arg2, 20);
            store<U32>(arg2, 20, 0u);
            arg7 = load<U32>(arg1, 20);
            store<U32>(arg1, 20, value8);
            if (arg7) {
                word0 = arg7;
                word1 = load<U32>(arg7, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            arg2 = arg2 + 24u;
            goto done16;
        done17:;
            store<U64>(arg1, 0, load<U64>(value7, 0));
            store<U32>(arg1, 16, load<U32>(value7, 16));
            store<U64>(arg1, 8, load<U64>(value7, 8));
            value8 = load<U32>(value7, 20);
            store<U32>(value7, 20, 0u);
            arg7 = load<U32>(arg1, 20);
            store<U32>(arg1, 20, value8);
            if (arg7) {
                word0 = arg7;
                word1 = load<U32>(arg7, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            value7 = value7 + 24u;
        done16:;
            arg1 = arg1 + 24u;
        } while (arg4 != value7);
        goto done9;
    }
    if (arg2 == arg3) goto done2;
    value9 = 0u;
    value7 = arg6;
    value8 = arg2;
    do {
        store<U64>(value7, 0, load<U64>(value8, 0));
        store<U32>(value7, 16, load<U32>(value8, 16));
        store<U64>(value7, 8, load<U64>(value8, 8));
        arg4 = load<U32>(value8, 20);
        store<U32>(value8, 20, 0u);
        store<U32>(value7, 20, arg4);
        value7 = value7 + 24u;
        ++value9;
        value8 = value8 + 24u;
        word0 = value8;
    } while (word0 != arg3);
    if (arg6 == value7) goto done9;
    do {
        if (arg1 == arg2) {
            do {
                arg3 = arg3 - 24u;
                value7 = value7 - 24u;
                store<U64>(arg3, 0, load<U64>(value7, 0));
                store<U32>(arg3, 16, load<U32>(value7, 16));
                store<U64>(arg3, 8, load<U64>(value7, 8));
                arg2 = load<U32>((value7 + 20u), 0u);
                store<U32>(value7, 20, 0u);
                arg1 = load<U32>((arg3 + 20u), 0u);
                store<U32>(arg3, 20, arg2);
                if (arg1) {
                    word0 = arg1;
                    word1 = load<U32>(arg1, 0);
                    word1 = load<U32>(word1, 4);
                    reinterpret_cast<void(*)(U32)>(word1)(word0);
                }
            } while (arg6 != value7);
            goto done9;
        }
        arg5 = value7 - 24u;
        arg4 = arg5;
        value18 = load<F32>((arg4 + 8u), 0u);
        real0 = value18;
        value8 = arg2 - 24u;
        arg7 = value8;
        value19 = load<F32>((arg7 + 8u), 0u);
        if (real0 != value19) {
            if (value18 < value19) goto done29;
            goto done28;
        }
        real0 = load<F32>(arg5, 0);
        if (!U32(real0 < load<F32>(value8, 0))) goto done28;
    done29:;
        arg5 = arg3 - 24u;
        store<U64>(arg5, 0, load<U64>(value8, 0));
        store<U32>(arg5, 16, load<U32>(value8, 16));
        store<U64>(arg5, 8, load<U64>(arg7, 8));
        arg2 = arg2 - 4u;
        arg7 = load<U32>(arg2, 0);
        store<U32>(arg2, 0, 0u);
        arg4 = load<U32>(arg5, 20);
        store<U32>(arg5, 20, arg7);
        arg2 = value8;
        goto done27;
    done28:;
        arg7 = arg3 - 24u;
        store<U64>(arg7, 0, load<U64>(arg5, 0));
        store<U32>(arg7, 16, load<U32>(arg5, 16));
        store<U64>(arg7, 8, load<U64>(arg4, 8));
        arg4 = value7 - 4u;
        value7 = load<U32>(arg4, 0);
        store<U32>(arg4, 0, 0u);
        arg4 = load<U32>(arg7, 20);
        store<U32>(arg7, 20, value7);
        value8 = arg2;
        value7 = arg5;
    done27:;
        if (arg4) {
            word0 = arg4;
            word1 = load<U32>(arg4, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            arg2 = value8;
        }
        arg3 = arg3 - 24u;
    } while (arg6 != value7);
done9:;
    if (!arg6) goto done2;
    value8 = 0u;
    do {
        arg1 = load<U32>(arg6, 20);
        store<U32>(arg6, 20, 0u);
        if (arg1) {
            word0 = arg1;
            word1 = load<U32>(arg1, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        arg6 = arg6 + 24u;
        ++value8;
        word0 = value8;
    } while (word0 < value9);
    goto done2;
done4:;
    if (S32(arg4) < S32(arg5)) {
        value14 = sdiv<S32>(arg5, 2u);
        value11 = arg2 + (value14 * 24u);
        if (arg1 == arg2) {
            value12 = arg2;
            word0 = value12;
            goto done36;
        }
        value19 = load<F32>(value11, 0);
        value18 = load<F32>(value11, 8);
        value7 = sdiv<S32>((arg2 - arg1), 24u);
        value12 = arg1;
        do {
            value8 = value7 >> 1;
            value9 = value12 + (value8 * 24u);
            value20 = load<F32>(value9, 8);
            if (value18 != value20) {
                if (!U32(value18 < value20)) goto done40;
                word0 = value8;
                goto done39;
            }
            if (!U32(load<F32>(value9, 0) > value19)) goto done40;
            word0 = value8;
            goto done39;
        done40:;
            value12 = value9 + 24u;
            word0 = value7 + (value8 ^ 4294967295u);
        done39:;
            value7 = word0;
        } while (word0);
        word0 = arg1;
    done36:;
        value15 = sdiv<S32>((value12 - word0), 24u);
        goto done34;
    }
    if (arg4 == 1u) {
        store<U32>(frame, 24, (load<U32>((arg1 + 16u), 0u)));
        store<U64>(frame, 16, (load<U64>((arg1 + 8u), 0u)));
        store<U64>(frame, 8, load<U64>(arg1, 0));
        arg4 = load<U32>(arg1, 20);
        store<U32>(arg1, 20, 0u);
        store<U64>(arg1, 0, load<U64>(arg2, 0));
        store<U64>(arg1, 8, (load<U64>((arg2 + 8u), 0u)));
        store<U32>(arg1, 16, (load<U32>((arg2 + 16u), 0u)));
        arg5 = load<U32>(arg2, 20);
        store<U32>(arg2, 20, 0u);
        arg3 = load<U32>(arg1, 20);
        store<U32>(arg1, 20, arg5);
        if (arg3) {
            word0 = arg3;
            word1 = load<U32>(arg3, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        store<U64>(arg2, 0, load<U64>(frame, 8));
        store<U32>(arg2, 16, load<U32>(frame, 24));
        store<U64>(arg2, 8, load<U64>(frame, 16));
        arg1 = load<U32>(arg2, 20);
        store<U32>(arg2, 20, arg4);
        if (!arg1) goto done2;
        word0 = arg1;
        word1 = load<U32>(arg1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        goto done2;
    }
    value15 = sdiv<S32>(arg4, 2u);
    value12 = arg1 + (value15 * 24u);
    if (arg2 == arg3) {
        value11 = arg3;
        word0 = value11;
        goto done44;
    }
    value19 = load<F32>(value12, 0);
    value18 = load<F32>(value12, 8);
    value7 = sdiv<S32>((arg3 - arg2), 24u);
    value11 = arg2;
    do {
        value8 = value7 >> 1;
        value9 = value11 + (value8 * 24u);
        value20 = load<F32>(value9, 8);
        if (value18 != value20) {
            if (value18 > value20) goto done48;
            word0 = value8;
            goto done47;
        }
        if (load<F32>(value9, 0) < value19) goto done48;
        word0 = value8;
        goto done47;
    done48:;
        value11 = value9 + 24u;
        word0 = value7 + (value8 ^ 4294967295u);
    done47:;
        value7 = word0;
    } while (word0);
    word0 = arg2;
done44:;
    value14 = sdiv<S32>((value11 - word0), 24u);
done34:;
    arg5 = arg5 - value14;
    arg4 = arg4 - value15;
    word0 = value11;
    if (arg2 == value12) goto done50;
    value8 = arg2;
    value7 = value12;
    word0 = value7;
    if (arg2 == value11) goto done50;
repeat51:;
    store<U32>(frame, 24, (load<U32>((value7 + 16u), 0u)));
    store<U64>(frame, 16, (load<U64>((value7 + 8u), 0u)));
    store<U64>(frame, 8, load<U64>(value7, 0));
    value13 = load<U32>(value7, 20);
    store<U32>(value7, 20, 0u);
    store<U64>(value7, 0, load<U64>(value8, 0));
    store<U64>(value7, 8, (load<U64>((value8 + 8u), 0u)));
    store<U32>(value7, 16, (load<U32>((value8 + 16u), 0u)));
    value16 = load<U32>(value8, 20);
    store<U32>(value8, 20, 0u);
    value9 = load<U32>(value7, 20);
    store<U32>(value7, 20, value16);
    if (value9) {
        word0 = value9;
        word1 = load<U32>(value9, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U64>(value8, 0, load<U64>(frame, 8));
    store<U32>(value8, 16, load<U32>(frame, 24));
    store<U64>(value8, 8, load<U64>(frame, 16));
    value9 = load<U32>(value8, 20);
    store<U32>(value8, 20, value13);
    if (value9) {
        word0 = value9;
        word1 = load<U32>(value9, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value7 = value7 + 24u;
    value8 = value8 + 24u;
    word1 = value8;
    if (value11 != word1) {
        arg2 = U32(U32(arg2 == value7) ? value8 : arg2);
        goto repeat51;
    }
    value8 = value7;
    value9 = arg2;
    word0 = value9;
    if (arg2 == value7) goto done50;
repeat55:;
    store<U32>(frame, 24, (load<U32>((value8 + 16u), 0u)));
    store<U64>(frame, 16, (load<U64>((value8 + 8u), 0u)));
    store<U64>(frame, 8, load<U64>(value8, 0));
    value16 = load<U32>(value8, 20);
    store<U32>(value8, 20, 0u);
    store<U64>(value8, 0, load<U64>(value9, 0));
    store<U64>(value8, 8, (load<U64>((value9 + 8u), 0u)));
    store<U32>(value8, 16, (load<U32>((value9 + 16u), 0u)));
    value17 = load<U32>(value9, 20);
    store<U32>(value9, 20, 0u);
    value13 = load<U32>(value8, 20);
    store<U32>(value8, 20, value17);
    if (value13) {
        word0 = value13;
        word1 = load<U32>(value13, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U64>(value9, 0, load<U64>(frame, 8));
    store<U32>(value9, 16, load<U32>(frame, 24));
    store<U64>(value9, 8, load<U64>(frame, 16));
    value13 = load<U32>(value9, 20);
    store<U32>(value9, 20, value16);
    if (value13) {
        word0 = value13;
        word1 = load<U32>(value13, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value8 = value8 + 24u;
    value9 = value9 + 24u;
    word1 = value9;
    if (value11 == word1) {
        value9 = arg2;
        if (arg2 != value8) goto repeat55;
        word0 = value7;
        goto done58;
    }
    arg2 = U32(U32(arg2 == value8) ? value9 : arg2);
    goto repeat55;
done58:;
done50:;
    value9 = word0;
    if (S32((value14 + value15)) < S32((arg4 + arg5))) {
        indirect1428(arg1, value12, value9, value15, value14, arg6, arg7);
        arg1 = value9;
        word0 = value11;
        goto done59;
    }
    indirect1428(value9, value11, arg3, arg4, arg5, arg6, arg7);
    arg5 = value14;
    arg4 = value15;
    arg3 = value9;
    word0 = value12;
done59:;
    arg2 = word0;
    if (arg5) goto repeat3;
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 1431
void indirect1431(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0, word1;
    U32 word2, word3;
    U64 value12 = 0, value13 = 0;
    F32 value14 = 0;
    frame = clientmem::pushframe(16);
    value2 = load<U32>(arg1, 4);
    word0 = value2;
    value8 = load<U32>(arg1, 0);
    value9 = value8 + 1u;
    if (word0 >= value9) {
        value6 = load<U32>(arg1, 8);
        goto done2;
    }
    value3 = value2 ? (value2 << 1) : 1u;
    do {
        value2 = value3;
        value3 = value2 << 1;
    } while (value2 < value9);
    value10 = load<U32>(arg1, 8);
    value6 = allocblock((value2 * 924u));
    if (value8) {
        value12 = load<U64>(4554600u, 0);
        value13 = load<U64>(4554192u, 0);
        do {
            value3 = value7 * 924u;
            value5 = value6 + value3;
            store<U8>(value5, 920, 255u);
            store<U8>(value5, 0, 0u);
            value3 = value3 + value10;
            value11 = load<U8>(value3, 920);
            if (value11 == 255u) goto done7;
            store<U64>(frame, 8, value12);
            word0 = frame;
            word1 = value5;
            word2 = value3;
            word3 = load<U32>(((frame + 8u) + (value11 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
            store<U8>(value5, 920, U32(load<U8>(value3, 920)));
            value5 = load<U8>(value3, 920);
            if (value5 == 255u) goto done7;
            store<U64>(frame, 8, value13);
            word0 = frame;
            word1 = value3;
            word2 = load<U32>(((frame + 8u) + (value5 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        done7:;
            store<U8>(value3, 920, 255u);
            ++value7;
            word0 = value7;
        } while (word0 < load<U32>(arg1, 0));
    }
    freeblock(value10);
    store<U32>(arg1, 8, value6);
    store<U32>(arg1, 4, value2);
done2:;
    value2 = value6 + (value8 * 924u);
    store<U64>(value2, 0, load<U64>(arg2, 0));
    store<U64>(value2, 8, load<U64>(arg2, 8));
    value14 = load<F32>(arg2, 16);
    store<U32>(value2, 28, 0u);
    store<U64>(value2, 20, 0ull);
    store<F32>(value2, 16, value14);
    store<U32>(value2, 20, load<U32>(arg2, 20));
    store<U32>(value2, 24, load<U32>(arg2, 24));
    store<U32>(value2, 28, load<U32>(arg2, 28));
    store<U32>(arg2, 28, 0u);
    store<U64>(arg2, 20, 0ull);
    store<U8>(value2, 920, 1u);
    store<U32>(arg1, 0, value9);
    clientmem::popframe(frame, 16);
}

// 原函式 1435
void indirect1435(U32 input) {
    U32 value1 = 0, word0, word1;
    store<U32>(input, 0, 4553380u);
    value1 = load<U32>(input, 8);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(input, 0, 4552996u);
    value1 = load<U32>(input, 4);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    freeblock(input);
}

// 原函式 1440
U32 indirect1440(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    U32 allocatedblock;
    U32 allocatedblock2;
    allocatedblock = newblock(4u);
    store<U32>(allocatedblock, 0, 4552920u);
    value3 = newblock(8u);
    store<U32>(value3, 0, 4552972u);
    store<U32>(value3, 4, allocatedblock);
    allocatedblock2 = newblock(16u);
    store<U32>(allocatedblock2, 12, value3);
    store<U32>(allocatedblock2, 0, 4552944u);
    store<U64>(allocatedblock2, 4, 0ull);
    store<U32>(arg1, 28, value3);
    value3 = load<U32>(arg1, 32);
    store<U32>(arg1, 32, allocatedblock2);
    if (!value3) goto done2;
    value5 = load<U32>(value3, 4);
    store<U32>(value3, 4, (value5 - 1u));
    if (value5) goto done2;
    word0 = value3;
    word1 = load<U32>(value3, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(value3);
done2:;
    value5 = load<U32>(arg1, 28);
    store<U32>(arg1, 36, value5);
    value3 = load<U32>(arg1, 12) & 1008u;
    word0 = value3;
    if (!(word0 <= 127u)) goto branch8;
    switch ((value3 - 16u)) {
        case 0: goto done5;
        case 1: goto done6;
        case 2: goto done6;
        case 3: goto done6;
        case 4: goto done6;
        case 5: goto done6;
        case 6: goto done6;
        case 7: goto done6;
        case 8: goto done6;
        case 9: goto done6;
        case 10: goto done6;
        case 11: goto done6;
        case 12: goto done6;
        case 13: goto done6;
        case 14: goto done6;
        case 15: goto done6;
        case 16: goto done3;
        default: goto done7;
    }
branch8:;
    if (value3 != 128u) {
        if (value3 == 256u) goto done9;
        if (value3 != 512u) goto done6;
        return owners1438(arg1, arg2, arg3);
    }
    if (arg2 == arg3) goto done12;
    value3 = arg2;
    do {
        if (U32(load<U8>(value3, 0)) == 10u) goto done13;
        ++value3;
        word0 = value3;
    } while (word0 != arg3);
    value3 = arg3;
done13:;
    if (arg2 == value3) goto done12;
    word0 = owners1437(arg1, arg2, value3);
    arg2 = value3;
    goto done11;
done12:;
    value3 = newblock(8u);
    value4 = load<U32>(value5, 4);
    store<U32>(value3, 0, 4552972u);
    store<U32>(value3, 4, value4);
    store<U32>(value5, 4, value3);
    word1 = load<U32>(arg1, 36);
    store<U32>(arg1, 36, load<U32>(word1, 4));
done11:;
    arg2 = arg2 + U32(arg2 != arg3);
    if (arg2 == arg3) goto done4;
    do {
        value3 = arg2;
        do {
            if (U32(load<U8>(value3, 0)) == 10u) goto done16;
            ++value3;
            word0 = value3;
        } while (word0 != arg3);
        value3 = arg3;
    done16:;
        value4 = load<U32>(arg1, 36);
        if (arg2 != value3) {
            word0 = owners1437(arg1, arg2, value3);
            goto done18;
        }
        arg2 = newblock(8u);
        value6 = load<U32>(value4, 4);
        store<U32>(arg2, 0, 4552972u);
        store<U32>(arg2, 4, value6);
        store<U32>(value4, 4, arg2);
        word1 = load<U32>(arg1, 36);
        store<U32>(arg1, 36, load<U32>(word1, 4));
    done18:;
        arg2 = newblock(12u);
        value6 = load<U32>(value5, 4);
        store<U32>(arg2, 8, load<U32>(value4, 4));
        store<U32>(arg2, 4, value6);
        store<U32>(arg2, 0, 4553428u);
        store<U32>(value5, 4, arg2);
        store<U32>(value4, 4, 0u);
        arg2 = newblock(8u);
        word0 = load<U32>(arg1, 36);
        value6 = load<U32>(word0, 4);
        store<U32>(arg2, 0, 4552972u);
        store<U32>(arg2, 4, value6);
        store<U32>(value4, 4, arg2);
        store<U32>(load<U32>(arg1, 36), 4u, 0u);
        arg2 = newblock(8u);
        value6 = load<U32>(value4, 4);
        store<U32>(arg2, 0, 4553452u);
        store<U32>(arg2, 4, value6);
        store<U32>(load<U32>(arg1, 36), 4u, arg2);
        store<U32>(arg1, 36, load<U32>(value4, 4));
        arg2 = value3 + U32(arg3 != value3);
        word0 = arg2;
    } while (word0 != arg3);
    goto done4;
done9:;
    if (arg2 == arg3) goto done21;
    value3 = arg2;
    do {
        if (U32(load<U8>(value3, 0)) == 10u) goto done22;
        ++value3;
        word0 = value3;
    } while (word0 != arg3);
    value3 = arg3;
done22:;
    if (arg2 == value3) goto done21;
    word0 = owners1185(arg1, arg2, value3);
    arg2 = value3;
    goto done20;
done21:;
    value3 = newblock(8u);
    value4 = load<U32>(value5, 4);
    store<U32>(value3, 0, 4552972u);
    store<U32>(value3, 4, value4);
    store<U32>(value5, 4, value3);
    word1 = load<U32>(arg1, 36);
    store<U32>(arg1, 36, load<U32>(word1, 4));
done20:;
    arg2 = arg2 + U32(arg2 != arg3);
    if (arg2 == arg3) goto done4;
    do {
        value3 = arg2;
        do {
            if (U32(load<U8>(value3, 0)) == 10u) goto done25;
            ++value3;
            word0 = value3;
        } while (word0 != arg3);
        value3 = arg3;
    done25:;
        value4 = load<U32>(arg1, 36);
        if (arg2 != value3) {
            word0 = owners1185(arg1, arg2, value3);
            goto done27;
        }
        arg2 = newblock(8u);
        value6 = load<U32>(value4, 4);
        store<U32>(arg2, 0, 4552972u);
        store<U32>(arg2, 4, value6);
        store<U32>(value4, 4, arg2);
        word1 = load<U32>(arg1, 36);
        store<U32>(arg1, 36, load<U32>(word1, 4));
    done27:;
        arg2 = newblock(12u);
        value6 = load<U32>(value5, 4);
        store<U32>(arg2, 8, load<U32>(value4, 4));
        store<U32>(arg2, 4, value6);
        store<U32>(arg2, 0, 4553428u);
        store<U32>(value5, 4, arg2);
        store<U32>(value4, 4, 0u);
        arg2 = newblock(8u);
        word0 = load<U32>(arg1, 36);
        value6 = load<U32>(word0, 4);
        store<U32>(arg2, 0, 4552972u);
        store<U32>(arg2, 4, value6);
        store<U32>(value4, 4, arg2);
        store<U32>(load<U32>(arg1, 36), 4u, 0u);
        arg2 = newblock(8u);
        value6 = load<U32>(value4, 4);
        store<U32>(arg2, 0, 4553452u);
        store<U32>(arg2, 4, value6);
        store<U32>(load<U32>(arg1, 36), 4u, arg2);
        store<U32>(arg1, 36, load<U32>(value4, 4));
        arg2 = value3 + U32(arg3 != value3);
        word0 = arg2;
    } while (word0 != arg3);
    goto done4;
done7:;
    if (value3 == 64u) goto done3;
done6:;
    browserhooks413();
    __builtin_trap();
done5:;
    arg3 = owners1437(arg1, arg2, arg3);
done4:;
    return arg3;
done3:;
    return owners1185(arg1, arg2, arg3);
}

// 原函式 1445
void indirect1445(U32 input) {
    U32 value1 = 0, word0, word1;
    value1 = load<U32>(5438096u, 0);
    if (input == value1) {
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 12);
        if (!(!reinterpret_cast<U32(*)(U32)>(word1)(input))) {
            browserhooks569(load<U32>(5438096u, 0));
        }
        store<U8>(load<U32>(5438096u, 0), 438u, 0u);
        store<U32>(5438096u, 0, 0u);
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 32);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        value1 = load<U32>(5438096u, 0);
    }
    if ((input + 656u) == value1) {
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 12);
        if (!(!reinterpret_cast<U32(*)(U32)>(word1)(value1))) {
            browserhooks569(load<U32>(5438096u, 0));
        }
        store<U8>(load<U32>(5438096u, 0), 438u, 0u);
        store<U32>(5438096u, 0, 0u);
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 32);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        value1 = load<U32>(5438096u, 0);
    }
    if ((input + 1440u) == value1) {
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 12);
        if (!(!reinterpret_cast<U32(*)(U32)>(word1)(value1))) {
            browserhooks569(load<U32>(5438096u, 0));
        }
        store<U8>(load<U32>(5438096u, 0), 438u, 0u);
        store<U32>(5438096u, 0, 0u);
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 32);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        value1 = load<U32>(5438096u, 0);
    }
    if ((input + 2096u) == value1) {
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 12);
        if (!(!reinterpret_cast<U32(*)(U32)>(word1)(value1))) {
            browserhooks569(load<U32>(5438096u, 0));
        }
        store<U8>(load<U32>(5438096u, 0), 438u, 0u);
        store<U32>(5438096u, 0, 0u);
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 32);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
}

// 原函式 1460
void indirect1460(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0, word1;
    U32 word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(32);
    value4 = load<U32>(arg2, 28);
    arg2 = load<U32>(arg2, 20);
    value3 = load<U32>(arg1, 0);
    arg1 = load<U32>(value3, 0);
    word1 = load<U32>(value3, 4);
    store<U32>(frame, 12, load<U32>(word1, 0));
    if (arg2) {
        arg2 = value4 + (arg2 << 2);
        value6 = load<U64>(4428608u, 0);
        do {
            value3 = load<U32>(value4, 0);
            store<U32>(frame, 4, (frame + 12u));
            store<U32>(frame, 0, arg1);
            value3 = load<U32>(arg1, 8) + (value3 * 924u);
            value5 = load<U8>(value3, 920);
            if (value5 == 255u) goto done2;
            store<U32>(frame, 16, frame);
            store<U64>(frame, 24, value6);
            word0 = frame + 16u;
            word1 = value3;
            word2 = load<U32>(((frame + 24u) + (value5 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            value4 = value4 + 4u;
            word0 = value4;
        } while (word0 != arg2);
    }
    clientmem::popframe(frame, 32);
    return;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1484
void indirect1484(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2, word3;
    F32 value7 = 0, value8 = 0, real1;
    frame = clientmem::pushframe(32);
    value4 = load<U8>(arg1, 0);
    if (value4) {
        value5 = arg1 + 4u;
        value6 = value5 + (value4 << 2);
        arg1 = load<U32>(arg2, 8);
        do {
            value4 = load<U32>(value5, 0);
            value3 = load<U32>(arg2, 0);
            word0 = value3;
            value3 = load<U32>(value3, 0) + 1u;
            store<U32>(word0, 0, value3);
            value3 = load<U32>(arg2, 4) + (value3 * 40u);
            store<U64>(value3, 32, load<U64>(arg1, 8));
            store<U64>(value3, 24, load<U64>(arg1, 0));
            word0 = frame + 8u;
            word1 = value4;
            word2 = load<U32>(arg2, 8);
            word3 = load<U32>(value4, 0);
            word3 = load<U32>(word3, 8);
            reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
            word0 = load<U32>(arg2, 4);
            word1 = load<U32>(arg2, 0);
            arg1 = word0 + (load<U32>(word1, 0) * 40u);
            store<U64>(arg1, 56, load<U64>(frame, 24));
            store<U64>(arg1, 48, load<U64>(frame, 16));
            store<U64>(arg1, 40, load<U64>(frame, 8));
            arg1 = load<U32>(arg2, 12);
            value7 = load<F32>(frame, 8);
            value8 = load<F32>(arg1, 0);
            store<F32>(arg1, 0, (U32(value7 > value8) ? value7 : value8));
            value7 = load<F32>(frame, 24);
            value8 = load<F32>(arg1, 16);
            store<F32>(arg1, 16, (U32(value7 > value8) ? value7 : value8));
            value7 = load<F32>(frame, 16);
            value8 = load<F32>(arg1, 8);
            store<F32>(arg1, 8, (U32(value7 > value8) ? value7 : value8));
            real1 = load<F32>(frame, 12);
            store<F32>(arg1, 4, (real1 + load<F32>(arg1, 4)));
            real1 = load<F32>(frame, 28);
            store<F32>(arg1, 20, (real1 + load<F32>(arg1, 20)));
            real1 = load<F32>(frame, 20);
            store<F32>(arg1, 12, (real1 + load<F32>(arg1, 12)));
            arg1 = load<U32>(arg2, 8);
            real1 = load<F32>(arg1, 4);
            real1 = real1 - load<F32>(frame, 12);
            store<F32>(arg1, 4, __builtin_wasm_max_f32(real1, 0.0f));
            real1 = load<F32>(arg1, 12);
            real1 = real1 - load<F32>(frame, 28);
            store<F32>(arg1, 12, __builtin_wasm_max_f32(real1, 0.0f));
            value5 = value5 + 4u;
            word0 = value5;
        } while (word0 != value6);
    }
    clientmem::popframe(frame, 32);
}

// 原函式 1485
void indirect1485(U32 input) {
    U32 word0, word1;
    input = load<U32>(input, 4);
    word0 = input;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 16);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
}

// 原函式 1486
void indirect1486(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word1, word2;
    U32 word3;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 real1;
    frame = clientmem::pushframe(112);
    value4 = load<U32>(arg2, 24);
    store<U64>(frame, 104, (load<U64>((value4 + 16u), 0u)));
    store<U64>(frame, 96, load<U64>(value4, 8));
    store<U64>(frame, 88, load<U64>(value4, 0));
    word0 = frame + 64u;
    value3 = load<U32>(arg1, 4);
    word1 = value3;
    word2 = arg2;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    value6 = load<F32>(arg2, 0);
    value7 = load<F32>(arg2, 4);
    value11 = load<F32>(frame, 64);
    value12 = load<F32>(frame, 68);
    value3 = load<U32>(arg2, 24);
    store<U8>(value3, 48, 1u);
    value13 = load<F32>(value3, 20);
    value14 = value13 * 0.0f;
    value5 = load<F32>(value3, 4);
    value8 = load<F32>(value3, 12);
    store<F32>(value3, 12, (value14 + ((value5 * 0.0f) + value8)));
    value15 = load<F32>(value3, 16);
    value16 = value15 * 0.0f;
    value9 = load<F32>(value3, 0);
    value10 = load<F32>(value3, 8);
    store<F32>(value3, 8, (value16 + ((value9 * 0.0f) + value10)));
    store<F32>(value3, 0, (value16 + (value9 + (value10 * 0.0f))));
    value6 = (value6 * 0.5f) - (value11 * 0.5f);
    value7 = (value7 * 0.5f) - (value12 * 0.5f);
    store<F32>(value3, 20, (value13 + ((value5 * value6) + (value8 * value7))));
    store<F32>(value3, 16, (value15 + ((value9 * value6) + (value10 * value7))));
    store<F32>(value3, 4, (value14 + (value5 + (value8 * 0.0f))));
    arg1 = load<U32>(arg1, 4);
    store<U64>(frame, 56, load<U64>(arg2, 56));
    store<U64>(frame, 48, load<U64>(arg2, 48));
    store<U64>(frame, 40, load<U64>(arg2, 40));
    store<U64>(frame, 32, load<U64>(arg2, 32));
    store<U64>(frame, 24, load<U64>(arg2, 24));
    store<U64>(frame, 16, load<U64>(arg2, 16));
    store<U64>(frame, 8, load<U64>(arg2, 8));
    store<U64>(frame, 0, load<U64>(arg2, 0));
    value5 = load<F32>(arg2, 4);
    real1 = load<F32>(arg2, 0) * 0.5f;
    real1 = real1 - (load<F32>(frame, 64) * 0.5f);
    store<F32>(frame, 44, (real1 + load<F32>(frame, 44)));
    real1 = (value5 * 0.5f) - (load<F32>(frame, 68) * 0.5f);
    store<F32>(frame, 48, (real1 + load<F32>(frame, 48)));
    word0 = arg1;
    word1 = frame;
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 12);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U64>(value4, 16, load<U64>(frame, 104));
    store<U64>(value4, 8, load<U64>(frame, 96));
    store<U64>(value4, 0, load<U64>(frame, 88));
    store<U8>(value4, 48, 1u);
    clientmem::popframe(frame, 112);
}

// 原函式 1487
void indirect1487(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0;
    U32 word0, word1, word2, word3;
    word0 = arg1;
    arg2 = load<U32>(arg2, 4);
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(arg2, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    value3 = load<F32>(arg3, 0);
    store<F32>(arg1, 0, value3);
    store<F32>(arg1, 16, load<F32>(arg3, 8));
    value4 = load<F32>(arg1, 8);
    store<F32>(arg1, 8, (U32(value3 < value4) ? value4 : value3));
    value3 = load<F32>(arg3, 4);
    store<F32>(arg1, 4, value3);
    store<F32>(arg1, 20, load<F32>(arg3, 12));
    value4 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (U32(value3 < value4) ? value4 : value3));
}

// 原函式 1500
void indirect1500(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, word0, word1;
    U32 word2, word3;
    F32 value5 = 0, value6 = 0, real1;
    frame = clientmem::pushframe(32);
    value3 = load<U32>(input, 0);
    value1 = load<U32>(value3, 0);
    word0 = value1;
    value1 = load<U32>(value1, 0) + 1u;
    store<U32>(word0, 0, value1);
    value1 = load<U32>(value3, 4) + (value1 * 40u);
    value4 = load<U32>(value3, 8);
    store<U64>(value1, 32, load<U64>(value4, 8));
    store<U64>(value1, 24, load<U64>(value4, 0));
    word0 = load<U32>(value3, 4);
    word1 = load<U32>(value3, 0);
    value1 = word0 + (load<U32>(word1, 0) * 40u);
    store<U64>(value1, 56, 4728779608739020800ull);
    store<U64>(value1, 48, 4728779608739020800ull);
    store<U64>(value1, 40, 4728779608739020800ull);
    value1 = load<U32>(value3, 12);
    real1 = load<F32>(value1, 0);
    store<F32>(value1, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value1, 16);
    store<F32>(value1, 16, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value1, 8);
    store<F32>(value1, 8, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(value1, 4, (load<F32>(value1, 4) + 20.0f));
    store<F32>(value1, 20, (load<F32>(value1, 20) + 20.0f));
    store<F32>(value1, 12, (load<F32>(value1, 12) + 20.0f));
    value1 = load<U32>(value3, 8);
    real1 = load<F32>(value1, 4) + -20.0f;
    store<F32>(value1, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value1, 12) + -20.0f;
    store<F32>(value1, 12, __builtin_wasm_max_f32(real1, 0.0f));
    value3 = load<U32>(5456472u, 0);
    value1 = load<U32>(input, 0);
    input = load<U32>(value1, 0);
    word0 = input;
    input = load<U32>(input, 0) + 1u;
    store<U32>(word0, 0, input);
    input = load<U32>(value1, 4) + (input * 40u);
    value4 = load<U32>(value1, 8);
    store<U64>(input, 32, load<U64>(value4, 8));
    store<U64>(input, 24, load<U64>(value4, 0));
    word0 = frame + 8u;
    word1 = value3;
    word2 = load<U32>(value1, 8);
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    word0 = load<U32>(value1, 4);
    word1 = load<U32>(value1, 0);
    input = word0 + (load<U32>(word1, 0) * 40u);
    store<U64>(input, 56, load<U64>(frame, 24));
    store<U64>(input, 48, load<U64>(frame, 16));
    store<U64>(input, 40, load<U64>(frame, 8));
    input = load<U32>(value1, 12);
    value5 = load<F32>(frame, 8);
    value6 = load<F32>(input, 0);
    store<F32>(input, 0, (U32(value5 > value6) ? value5 : value6));
    value5 = load<F32>(frame, 24);
    value6 = load<F32>(input, 16);
    store<F32>(input, 16, (U32(value5 > value6) ? value5 : value6));
    value5 = load<F32>(frame, 16);
    value6 = load<F32>(input, 8);
    store<F32>(input, 8, (U32(value5 > value6) ? value5 : value6));
    real1 = load<F32>(frame, 12);
    store<F32>(input, 4, (real1 + load<F32>(input, 4)));
    real1 = load<F32>(frame, 28);
    store<F32>(input, 20, (real1 + load<F32>(input, 20)));
    real1 = load<F32>(frame, 20);
    store<F32>(input, 12, (real1 + load<F32>(input, 12)));
    input = load<U32>(value1, 8);
    real1 = load<F32>(input, 4);
    real1 = real1 - load<F32>(frame, 12);
    store<F32>(input, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(input, 12);
    real1 = real1 - load<F32>(frame, 28);
    store<F32>(input, 12, __builtin_wasm_max_f32(real1, 0.0f));
    clientmem::popframe(frame, 32);
}

// 原函式 1506
void indirect1506(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, word0, word1, word2, word3;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 value17 = 0, value18 = 0, value19 = 0, real0, real1;
    U64 value20 = 0, value21 = 0;
    frame = clientmem::pushframe(80);
    if (load<U8>(arg2, 128)) goto done2;
    value4 = load<U32>(arg2, 12);
    value6 = load<F32>(arg3, 8);
    value5 = load<F32>(arg3, 0);
    value7 = load<F32>(arg3, 4);
    value9 = load<F32>(arg3, 12);
    store<U64>(frame, 32, load<U64>(arg3, 8));
    store<U64>(frame, 24, load<U64>(arg3, 0));
    store<F32>(frame, 52, (__builtin_wasm_max_f32((value9 + -20.0f), 0.0f)));
    store<F32>(frame, 48, (__builtin_wasm_max_f32((value6 + -20.0f), 0.0f)));
    store<F32>(frame, 44, (__builtin_wasm_max_f32((value7 + -20.0f), 0.0f)));
    store<F32>(frame, 40, (__builtin_wasm_max_f32((value5 + -20.0f), 0.0f)));
    arg3 = frame + 56u;
    word1 = value4 + 8u;
    value4 = frame + 40u;
    recordwriters1222(arg3, word1, value4);
    value10 = load<F32>(frame, 76);
    value11 = load<F32>(frame, 68);
    value14 = load<F32>(frame, 64);
    value15 = load<F32>(frame, 60);
    value12 = load<F32>(frame, 56);
    value13 = load<F32>(frame, 72);
    store<F32>(frame, 52, __builtin_wasm_max_f32(value9, 0.0f));
    store<F32>(frame, 44, __builtin_wasm_max_f32(value7, 0.0f));
    value13 = value13 + 20.0f;
    value16 = __builtin_wasm_max_f32((value6 - value13), 0.0f);
    store<F32>(frame, 48, (__builtin_wasm_max_f32((value16 + -40.0f), 0.0f)));
    value12 = value12 + 20.0f;
    value17 = __builtin_wasm_max_f32((value5 - value12), 0.0f);
    store<F32>(frame, 40, (__builtin_wasm_max_f32((value17 + -40.0f), 0.0f)));
    word0 = arg3;
    arg3 = load<U32>(4643872u, 0);
    word2 = load<U32>(arg3, 0);
    word2 = load<U32>(word2, 44);
    arg3 = reinterpret_cast<U32(*)(U32)>(word2)(arg3);
    word1 = arg3;
    word2 = value4;
    word3 = load<U32>(arg3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    value6 = load<F32>(frame, 56);
    real0 = value6;
    value5 = load<F32>(frame, 40);
    real1 = value5;
    if (!U32(real0 > real1)) {
        value5 = load<F32>(frame, 60);
        goto done3;
    }
    value8 = value5 / value6;
    value5 = value8 * load<F32>(frame, 60);
    value6 = value6 * value8;
done3:;
    value8 = load<F32>(frame, 44);
    if (value8 < value5) {
        value6 = value6 * (value8 / value5);
    }
    store<U64>(frame, 16, load<U64>(frame, 32));
    store<U64>(frame, 8, load<U64>(frame, 24));
    value5 = load<F32>(frame, 68);
    value8 = load<F32>(frame, 64);
    value18 = load<F32>(frame, 72) + 40.0f;
    store<F32>(arg2, 40, ((value13 + 0.0f) + value18));
    value14 = value14 + 20.0f;
    value8 = value8 + 40.0f;
    store<F32>(arg2, 32, ((value14 + 0.0f) + value8));
    value19 = value6 + 40.0f;
    store<F32>(arg2, 24, ((value12 + 0.0f) + value19));
    value6 = value10 + 20.0f;
    value10 = U32(value6 > 0.0f) ? value6 : 0.0f;
    store<F32>(arg2, 44, (U32(value9 > value10) ? value9 : value10));
    value5 = value5 + 0.0f;
    value5 = U32(value5 > value7) ? value5 : value7;
    value10 = value11 + 20.0f;
    value11 = U32(value10 > 0.0f) ? value10 : 0.0f;
    store<F32>(arg2, 36, (U32(value5 > value11) ? value5 : value11));
    value11 = value15 + 20.0f;
    value15 = U32(value11 > 0.0f) ? value11 : 0.0f;
    store<F32>(arg2, 28, (U32(value7 > value15) ? value7 : value15));
    value20 = load<U64>(frame, 16);
    value21 = load<U64>(frame, 8);
    store<F32>(arg2, 64, value12);
    store<F32>(arg2, 68, value11);
    store<F32>(arg2, 72, value14);
    store<F32>(arg2, 76, value10);
    store<F32>(arg2, 80, value13);
    store<F32>(arg2, 84, value6);
    store<F32>(arg2, 88, value17);
    store<F32>(arg2, 92, value7);
    store<F32>(arg2, 96, value16);
    store<F32>(arg2, 100, value9);
    store<F32>(arg2, 104, value19);
    store<F32>(arg2, 108, value7);
    store<F32>(arg2, 112, value8);
    store<F32>(arg2, 116, value5);
    store<F32>(arg2, 120, value18);
    store<F32>(arg2, 124, value9);
    store<U64>(arg2, 48, value21);
    store<U64>(arg2, 56, value20);
    if (load<U8>(arg2, 128)) goto done2;
    store<U8>(arg2, 128, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(arg2, 24));
    store<U64>(arg1, 16, load<U64>(arg2, 40));
    store<U64>(arg1, 8, load<U64>(arg2, 32));
    clientmem::popframe(frame, 80);
}

// 原函式 1508
void indirect1508(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word1, word2;
    U32 word3;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 real1;
    frame = clientmem::pushframe(128);
    if (load<U8>(4648772u, 0)) goto done2;
    value4 = load<U32>(4648656u, 0);
    value3 = frame + 64u;
    store<U64>(value3, 0, (load<U64>((arg2 + 8u), 0u)));
    store<U64>(frame, 56, load<U64>(arg2, 0));
    store<U64>(frame, 96, load<U64>(arg2, 8));
    store<U64>(frame, 88, load<U64>(arg2, 0));
    value8 = load<F32>(frame, 68);
    store<F32>(frame, 12, (__builtin_wasm_max_f32((value8 + -20.0f), 0.0f)));
    real1 = load<F32>(value3, 0) + -20.0f;
    store<F32>(frame, 8, __builtin_wasm_max_f32(real1, 0.0f));
    value9 = load<F32>(frame, 60);
    store<F32>(frame, 4, (__builtin_wasm_max_f32((value9 + -20.0f), 0.0f)));
    real1 = load<F32>(frame, 56) + -20.0f;
    store<F32>(frame, 0, __builtin_wasm_max_f32(real1, 0.0f));
    recordwriters1511((frame + 104u), (value4 + 8u), frame);
    real1 = value8;
    value8 = load<F32>(frame, 124) + 20.0f;
    store<F32>(frame, 68, (__builtin_wasm_max_f32((real1 - value8), 0.0f)));
    store<U64>(frame, 80, load<U64>(value3, 0));
    real1 = value9;
    value9 = load<F32>(frame, 108) + 20.0f;
    store<F32>(frame, 60, (__builtin_wasm_max_f32((real1 - value9), 0.0f)));
    store<U64>(frame, 72, load<U64>(frame, 56));
    value10 = load<F32>(frame, 120);
    value11 = load<F32>(frame, 116);
    value5 = load<F32>(frame, 112);
    value13 = load<F32>(frame, 104);
    arg2 = load<U32>(4643872u, 0);
    word0 = arg2;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 56);
    if (!(!reinterpret_cast<U32(*)(U32)>(word1)(word0))) {
        arg2 = 6485564u;
        if (load<U8>(6485692u, 0)) goto done3;
        store<U32>(6485580u, 0, 1u);
        store<U32>(6485572u, 0, 4645016u);
        store<U32>(6485568u, 0, 4645009u);
        store<U32>(6485564u, 0, 4553932u);
        store<U8>(6485692u, 0, 1u);
        store<U8>(6485688u, 0, 0u);
        store<U8>(6485584u, 0, 0u);
        goto done3;
    }
    arg2 = load<U32>(4643872u, 0);
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 44);
    arg2 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
done3:;
    word0 = frame + 104u;
    word1 = arg2;
    word2 = frame + 56u;
    word3 = load<U32>(arg2, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U64>(frame, 16, load<U64>(frame, 120));
    store<U64>(frame, 8, load<U64>(frame, 112));
    store<U64>(frame, 48, load<U64>(frame, 96));
    store<U64>(frame, 32, load<U64>(frame, 80));
    store<U64>(frame, 0, load<U64>(frame, 104));
    store<U64>(frame, 40, load<U64>(frame, 88));
    store<U64>(frame, 24, load<U64>(frame, 72));
    value6 = load<F32>(frame, 112);
    value7 = load<F32>(frame, 120);
    value12 = load<F32>(frame, 104);
    value14 = load<F32>(frame, 108);
    value15 = load<F32>(frame, 116);
    arg2 = U32(load<U8>(4648772u, 0));
    store<F32>(4648688u, 0, ((value8 + 0.0f) + load<F32>(frame, 124)));
    value10 = value10 + 20.0f;
    value16 = U32(value10 > 0.0f) ? value10 : 0.0f;
    store<F32>(4648684u, 0, (U32(value7 > value16) ? value7 : value16));
    value11 = value11 + 20.0f;
    store<F32>(4648680u, 0, (value15 + (value11 + 0.0f)));
    value7 = value5 + 20.0f;
    value5 = U32(value7 > 0.0f) ? value7 : 0.0f;
    store<F32>(4648676u, 0, (U32(value5 < value6) ? value6 : value5));
    store<F32>(4648672u, 0, (value14 + (value9 + 0.0f)));
    value6 = value13 + 20.0f;
    value5 = U32(value6 > 0.0f) ? value6 : 0.0f;
    store<F32>(4648668u, 0, (U32(value5 < value12) ? value12 : value5));
    store<U64>(4648700u, 0, load<U64>(frame, 48));
    store<U64>(4648692u, 0, load<U64>(frame, 40));
    store<F32>(4648728u, 0, value8);
    store<F32>(4648724u, 0, value10);
    store<F32>(4648720u, 0, value11);
    store<F32>(4648716u, 0, value7);
    store<F32>(4648712u, 0, value9);
    store<F32>(4648708u, 0, value6);
    store<U64>(4648740u, 0, load<U64>(frame, 32));
    store<U64>(4648732u, 0, load<U64>(frame, 24));
    store<U64>(4648764u, 0, load<U64>(frame, 16));
    store<U64>(4648756u, 0, load<U64>(frame, 8));
    store<U64>(4648748u, 0, load<U64>(frame, 0));
    if (arg2) goto done2;
    store<U8>(4648772u, 0, 1u);
done2:;
    store<U64>(arg1, 16, load<U64>(4648684u, 0));
    store<U64>(arg1, 8, load<U64>(4648676u, 0));
    store<U64>(arg1, 0, load<U64>(4648668u, 0));
    clientmem::popframe(frame, 128);
}

// 原函式 1510
void indirect1510(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0, word1, word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(16);
    word0 = frame + 8u;
    value1 = load<U32>(4643872u, 0);
    word1 = value1;
    word2 = load<U32>(value1, 0);
    word2 = load<U32>(word2, 48);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    value1 = input + 20u;
    value7 = load<U64>(frame, 8);
    value4 = U32(value7);
    value2 = textview{input, 20}.size(value5);
    word0 = value2;
    value6 = U32((value7 >> (32ull & 63)));
    if (word0 == value6) {
        if (!value2) goto done2;
        word0 = load<U32>(input, 20);
        if (!(comparebytes((value5 ? word0 : value1), value4, value2))) goto done2;
    }
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (load<U8>(input, 16)) {
        store<U8>(input, 16, 0u);
    }
    assigntextbytes(value1, value4, value6);
done2:;
    if (load<F32>(input, 44) == 24.0f) goto done6;
    store<U32>(input, 44, 1103101952u);
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (!load<U8>(input, 16)) goto done6;
    store<U8>(input, 16, 0u);
done6:;
    clientmem::popframe(frame, 16);
}

// 原函式 1513
void indirect1513(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0;
    U32 word1, word2, word3;
    if (load<U32>(input, 104) != 2u) goto done2;
    if (load<U8>(input, 132)) goto done2;
    value2 = load<U32>(input, 164);
    word0 = value2;
    if (!word0) goto done2;
    value3 = load<U32>(input, 140);
    word0 = value3;
    if (!word0) goto done2;
    value1 = load<U32>(input, 148);
    value3 = value1 + (value3 << 2);
    do {
        word0 = load<U32>(value1, 0);
        if (!(load<U32>(word0, 104) != 2u)) goto branch4;
        value1 = value1 + 4u;
        word1 = value1;
    } while (value3 != word1);
    goto done2;
branch4:;
    store<U64>(input, 164, 0ull);
    value3 = load<U32>(input, 172);
    store<U32>(input, 172, 0u);
    value4 = value3 + (value2 * 12u);
    value2 = value3;
    do {
        word0 = load<U32>(value2, 4);
        value1 = load<U8>(value2, 11);
        word1 = value1;
        value1 = S32(S8(value1)) < 0;
        value7 = value1 ? word0 : word1;
        word0 = load<U32>(value2, 0);
        value8 = value1 ? word0 : value2;
        value9 = load<U32>(input, 148);
        value10 = load<U32>(input, 140);
        value11 = load<U32>(input, 136);
        value1 = value11;
        word0 = value1;
        value5 = 0u;
        do {
            value1 = urem((value1 + 1u), value10);
            word1 = value1;
            if (U32(value11 == word1) & value5) goto done6;
            value5 = 1u;
            value6 = load<U32>((value9 + (value1 << 2)), 0u);
            word0 = value6;
        } while (load<U32>(word0, 104) != 2u);
        store<U32>(input, 136, value1);
        word0 = value6;
        word1 = value8;
        word2 = value7;
        word3 = load<U32>(value6, 0);
        word3 = load<U32>(word3, 20);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    done6:;
        value2 = value2 + 12u;
        word0 = value2;
    } while (word0 != value4);
    indirect1224(input);
    value1 = value3;
    do {
        textview{value1}.release();
        value1 = value1 + 12u;
        word0 = value1;
    } while (word0 != value4);
    freeblock(value3);
done2:;
}

// 原函式 1525
void indirect1525() {
    U32 value0 = 0, value1 = 0, value4 = 0;
    U32 worldactive2;
    U32 allocatedblock;
    U32 allocatedblock2;
    U32 worldbase2;
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value11 = 0;
    U32 allocatedblock3;
    U32 value12 = 0, value14 = 0, word0, word1;
    U32 worldbase3;
    F64 value16 = 0;
    F64 time_ms;
    value4 = load<U32>(5736332u, 0);
    if (!load<U8>(value4, 16)) goto done2;
    worldactive2 = U32(load<U8>(clientmem::worldactive, 0));
    time_ms = clockms();
    word0 = load<U32>(5736332u, 0);
    value16 = load<F64>(word0, 24);
    allocatedblock = newblock(28u);
    store<U32>(allocatedblock, 12, 0u);
    store<U32>(allocatedblock, 0, 4429636u);
    store<U64>(allocatedblock, 4, 0ull);
    allocatedblock2 = allocblock(64u);
    store<U32>(allocatedblock, 24, allocatedblock2);
    store<U32>(allocatedblock, 20, 64u);
    store<F32>(allocatedblock2, 1, (F32((time_ms - value16))));
    store<U8>(allocatedblock2, 0, 79u);
    store<U32>(allocatedblock, 16, 5u);
    worldbase2 = worldactive2 ? clientmem::worldbase : 0u;
    value11 = load<U32>(worldbase2, 1428);
    store<U32>(worldbase2, 1428, (value11 + 1u));
    value0 = load<U32>(worldbase2, 1420);
    word0 = value0;
    value12 = load<U32>(worldbase2, 1416);
    value8 = value12 + 1u;
    if (word0 < value8) {
        value1 = value0 ? (value0 << 1) : 4u;
        do {
            value0 = value1;
            value1 = value0 << 1;
        } while (value0 < value8);
        worldbase3 = worldactive2 ? clientmem::worldbase : 0u;
        value9 = load<U32>(worldbase3, 1424);
        allocatedblock3 = allocblock((value0 << 4));
        value14 = load<U32>(worldbase2, 1416);
        if (value14) {
            do {
                value1 = value6 << 4;
                value7 = allocatedblock3 + value1;
                value1 = value1 + value9;
                store<U32>(value7, 0, load<U32>(value1, 0));
                store<U32>(value7, 4, load<U32>(value1, 4));
                store<U32>(value7, 8, load<U32>(value1, 8));
                store<U64>(value1, 4, 0ull);
                store<U8>(value7, 12, U32(load<U8>(value1, 12)));
                ++value6;
                word0 = value6;
            } while (word0 != value14);
        }
        freeblock(value9);
        store<U32>(worldbase2, 1420, value0);
        store<U32>(worldbase3, 1424, allocatedblock3);
    }
    value0 = (load<U32>((worldactive2 ? clientmem::worldbase : 0u), 1424u)) + (value12 << 4);
    store<U32>(value0, 4, (allocatedblock + 12u));
    store<U32>(value0, 0, value11);
    store<U8>(value0, 12, 1u);
    store<U32>(value0, 8, allocatedblock);
    store<U32>(worldbase2, 1416, value8);
    if (!load<U8>(value4, 16)) goto done2;
    value0 = load<U32>(value4, 12);
    store<U32>(value4, 12, 0u);
    if (value0) {
        word0 = value0;
        word1 = load<U32>(value0, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U8>(value4, 16, 0u);
done2:;
}

// 原函式 1527
void indirect1527(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, word0;
    U32 word1;
    value7 = load<U32>(arg3, 0);
    value5 = load<U8>(value7, 7);
    if (value5) {
        value4 = U32(load<U8>(value7, 6));
        goto done2;
    }
    word1 = value7 + (load<U32>(arg3, 4) << 2);
    value7 = load<U32>(word1, 248);
    store<U32>(arg3, 0, value7);
    value5 = load<U8>(value7, 7);
    if (!value5) {
        do {
            word0 = value7 + (U32(load<U8>(value7, 6)) << 2);
            value7 = load<U32>(word0, 248);
            value5 = load<U8>(value7, 7);
            word0 = value5;
        } while (!word0);
        store<U32>(arg3, 0, value7);
    }
    value4 = load<U8>(value7, 6);
    store<U32>(arg3, 4, value4);
done2:;
    value4 = value4 & 255u;
    word0 = value4;
    if (word0 != value5) goto done6;
    if (!(value4 <= 14u)) goto branch7;
    value4 = value5 << 1;
    value4 = U32(value4 < 15u) ? value4 : 15u;
    value7 = newblock(((value4 << 4) | 8u));
    store<U8>(value7, 7, value4);
    store<U8>(value7, 6, 0u);
    store<U16>(value7, 4, 0u);
    store<U32>(value7, 0, value7);
    store<U32>(arg3, 0, value7);
    value13 = load<U32>(arg2, 0);
    value12 = load<U8>(value13, 6);
    if (!value12) goto done8;
    value10 = value13 + 8u;
    value5 = value7 + 8u;
    value11 = (value12 - 1u) & 268435455u;
    value9 = value12 & 3u;
    if (!value9) {
        value4 = value10;
        goto done9;
    }
    value4 = value10;
    do {
        store<U8>(value5, 0, U32(load<U8>(value4, 0)));
        store<U8>(value5, 4, U32(load<U8>(value4, 4)));
        value8 = load<U32>(value4, 12);
        store<U32>(value4, 12, 0u);
        store<U32>(value5, 12, value8);
        value5 = value5 + 16u;
        value4 = value4 + 16u;
        ++value6;
        word0 = value6;
    } while (word0 != value9);
done9:;
    if (value11 >= 3u) {
        value8 = value10 + (value12 << 4);
        do {
            store<U8>(value5, 0, U32(load<U8>(value4, 0)));
            store<U8>(value5, 4, U32(load<U8>(value4, 4)));
            value6 = load<U32>(value4, 12);
            store<U32>(value4, 12, 0u);
            store<U32>(value5, 12, value6);
            store<U8>(value5, 16, U32(load<U8>(value4, 16)));
            store<U8>(value5, 20, U32(load<U8>(value4, 20)));
            value6 = load<U32>(value4, 28);
            store<U32>(value4, 28, 0u);
            store<U32>(value5, 28, value6);
            store<U8>(value5, 32, U32(load<U8>(value4, 32)));
            store<U8>(value5, 36, U32(load<U8>(value4, 36)));
            value6 = load<U32>(value4, 44);
            store<U32>(value4, 44, 0u);
            store<U32>(value5, 44, value6);
            store<U8>(value5, 48, U32(load<U8>(value4, 48)));
            store<U8>(value5, 52, U32(load<U8>(value4, 52)));
            value6 = load<U32>(value4, 60);
            store<U32>(value4, 60, 0u);
            store<U32>(value5, 60, value6);
            value5 = value5 + 64u;
            value4 = value4 + 64u;
            word0 = value4;
        } while (word0 != value8);
    }
    value9 = U32(load<U8>(value7, 6));
    value5 = 0u;
    if (value12 != 1u) {
        value6 = value12 & 254u;
        do {
            value4 = value10 + ((value5 + value9) << 4);
            value8 = load<U32>(value4, 12);
            store<U32>(value4, 12, 0u);
            if (value8) {
                word0 = value8;
                word1 = load<U32>(value8, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            value4 = value10 + (((value5 | 1u) + value9) << 4);
            value8 = load<U32>(value4, 12);
            store<U32>(value4, 12, 0u);
            if (value8) {
                word0 = value8;
                word1 = load<U32>(value8, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            value5 = value5 + 2u;
            word0 = value5;
        } while (word0 != value6);
    }
    if (!(value12 & 1u)) goto done18;
    value4 = value10 + ((value5 + value9) << 4);
    value5 = load<U32>(value4, 12);
    store<U32>(value4, 12, 0u);
    if (!value5) goto done18;
    word0 = value5;
    word1 = load<U32>(value5, 0);
    word1 = load<U32>(word1, 4);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done18:;
    if (load<U8>(value7, 7)) {
        value12 = U32(load<U8>(value13, 6));
        goto done8;
    }
    value10 = value13 + 248u;
    value5 = value10;
    word0 = value5;
    value8 = value7 + 248u;
    value4 = value8;
    word0 = value4;
    value14 = load<U8>(value7, 6);
    value12 = value14 + 1u;
    value11 = value12 & 3u;
    if (value11) {
        value6 = 0u;
        value5 = value10;
        value4 = value8;
        do {
            value9 = load<U32>(value4, 0);
            store<U32>(value4, 0, load<U32>(value5, 0));
            store<U32>(value5, 0, value9);
            value5 = value5 + 4u;
            value4 = value4 + 4u;
            ++value6;
            word0 = value6;
        } while (word0 != value11);
    }
    value6 = 0u;
    if (value14 >= 3u) {
        value11 = value8 + (value12 << 2);
        do {
            value9 = load<U32>(value4, 0);
            store<U32>(value4, 0, load<U32>(value5, 0));
            store<U32>(value5, 0, value9);
            value9 = load<U32>(value4, 4);
            store<U32>(value4, 4, load<U32>(value5, 4));
            store<U32>(value5, 4, value9);
            value9 = load<U32>(value4, 8);
            store<U32>(value4, 8, load<U32>(value5, 8));
            store<U32>(value5, 8, value9);
            value9 = load<U32>(value4, 12);
            store<U32>(value4, 12, load<U32>(value5, 12));
            store<U32>(value5, 12, value9);
            value5 = value5 + 16u;
            value4 = value4 + 16u;
            word0 = value4;
        } while (word0 != value11);
    }
    do {
        value4 = value6;
        value5 = value4 << 2;
        store<U32>((load<U32>((value8 + value5), 0u)), 0u, value7);
        store<U32>((load<U32>((value5 + value10), 0u)), 0u, value13);
        value6 = value4 + 1u;
    } while (value4 < U32(load<U8>(value7, 6)));
    value12 = load<U8>(value13, 6);
    if (value4 >= value12) goto done8;
    do {
        value4 = value6 << 2;
        word0 = value8 + value4;
        value4 = load<U32>((value4 + value10), 0u);
        store<U32>(word0, 0, value4);
        store<U32>(value4, 0, value7);
        store<U8>(value4, 4, value6);
        value12 = load<U8>(value13, 6);
        value4 = U32(value6 < value12);
        ++value6;
    } while (value4);
done8:;
    value4 = U32(load<U8>(value7, 6));
    store<U8>(value7, 6, value12);
    store<U8>(value13, 6, value4);
    value9 = load<U32>(arg2, 0);
    value10 = load<U8>(value9, 6);
    if (value10) {
        value6 = value9 + 8u;
        value4 = 0u;
        do {
            value5 = value6 + (value4 << 4);
            value8 = load<U32>(value5, 12);
            store<U32>(value5, 12, 0u);
            if (value8) {
                word0 = value8;
                word1 = load<U32>(value8, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                value10 = U32(load<U8>(value9, 6));
            }
            ++value4;
            word0 = value4;
        } while (word0 < value10);
    }
    freeblock(value9);
    store<U32>(arg2, 4, value7);
    store<U32>(arg2, 0, value7);
    goto done6;
branch7:;
    owners2331(arg2, arg3);
    value7 = load<U32>(arg3, 0);
done6:;
    value11 = load<U32>(arg3, 4);
    word0 = value11;
    value4 = load<U8>(value7, 6);
    word1 = value4;
    if (word0 >= word1) goto done29;
    value10 = value7 + 8u;
    value6 = value10 + (value4 << 4);
    value5 = value6 - 16u;
    store<U8>(value6, 0, U32(load<U8>(value5, 0)));
    store<U8>(value6, 4, U32(load<U8>(value5, 4)));
    value4 = load<U32>(value5, 12);
    store<U32>(value5, 12, 0u);
    store<U32>(value6, 12, value4);
    value4 = load<U8>(value7, 6);
    value5 = value4 - 1u;
    if (value11 < value5) {
        do {
            value8 = value10 + (value5 << 4);
            value6 = load<U32>(value8, 12);
            store<U32>(value8, 12, 0u);
            if (value6) {
                word0 = value6;
                word1 = load<U32>(value6, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            value6 = ((value4 << 4) + value10) - 32u;
            store<U8>(value8, 0, U32(load<U8>(value6, 0)));
            store<U8>(value8, 4, U32(load<U8>(value6, 4)));
            value4 = load<U32>(value6, 12);
            store<U32>(value6, 12, 0u);
            store<U32>(value8, 12, value4);
            value4 = value5;
            value5 = value4 - 1u;
            word0 = value5;
        } while (word0 > value11);
    }
    value4 = value10 + (value11 << 4);
    value5 = load<U32>(value4, 12);
    store<U32>(value4, 12, 0u);
    if (!value5) goto done29;
    word0 = value5;
    word1 = load<U32>(value5, 0);
    word1 = load<U32>(word1, 4);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done29:;
    value5 = value7 + (value11 << 4);
    store<U8>(value5, 8, U32(load<U8>(arg4, 0)));
    store<U8>(value5, 12, U32(load<U8>(arg4, 4)));
    value4 = load<U32>(arg4, 12);
    store<U32>(arg4, 12, 0u);
    store<U32>(value5, 20, value4);
    arg4 = U32(load<U8>(value7, 6)) + 1u;
    store<U8>(value7, 6, arg4);
    if (load<U8>(value7, 7)) goto done33;
    value8 = value11 + 1u;
    word0 = value8;
    value6 = arg4 & 255u;
    word1 = value6;
    if (U32(word0 >= word1) | U32(S32(value6) <= S32(value8))) goto done33;
    value9 = value7 + 248u;
    value10 = (value6 - value11) - 2u;
    value4 = ((value11 ^ 4294967295u) + value6) & 3u;
    word0 = value4;
    if (!word0) {
        value5 = value6;
        goto done34;
    }
    value7 = 0u;
    do {
        value5 = value6 - 1u;
        arg4 = load<U32>((value9 + (value5 << 2)), 0u);
        store<U32>((value9 + (value6 << 2)), 0u, arg4);
        store<U8>(arg4, 4, value6);
        value6 = value5;
        ++value7;
        word0 = value7;
    } while (word0 != value4);
done34:;
    if (value10 < 3u) goto done33;
    do {
        value6 = value5 - 1u;
        value4 = value9 + (value6 << 2);
        arg4 = load<U32>(value4, 0);
        store<U32>((value9 + (value5 << 2)), 0u, arg4);
        store<U8>(arg4, 4, value5);
        word0 = value4;
        value10 = value5 - 2u;
        value4 = value9 + (value10 << 2);
        arg4 = load<U32>(value4, 0);
        store<U32>(word0, 0, arg4);
        store<U8>(arg4, 4, value6);
        word0 = value4;
        value6 = value5 - 3u;
        value4 = value9 + (value6 << 2);
        arg4 = load<U32>(value4, 0);
        store<U32>(word0, 0, arg4);
        store<U8>(arg4, 4, value10);
        value5 = value5 - 4u;
        arg4 = load<U32>((value9 + (value5 << 2)), 0u);
        store<U32>(value4, 0, arg4);
        store<U8>(arg4, 4, value6);
    } while (S32(value5) > S32(value8));
done33:;
    store<U32>(arg2, 8, (load<U32>(arg2, 8) + 1u));
    store<U64>(arg1, 0, load<U64>(arg3, 0));
}

// 原函式 1528
void indirect1528(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, frame = 0, value8 = 0;
    U32 copydest;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, word0;
    U32 allocatedblock;
    U32 copydest2;
    U32 word1, word2, word3;
    F32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0;
    frame = clientmem::pushframe(48);
    if (!(!load<U8>(arg2, 60))) goto branch2;
    store<U64>(frame, 16, load<U64>(arg3, 8));
    store<U64>(frame, 8, load<U64>(arg3, 0));
    store<U32>(arg2, 64, 0u);
    value16 = load<U32>(arg2, 12);
    if (value16) {
        do {
            if (value3 >= value10) {
                value4 = value10 ? (value10 << 1) : 1u;
                do {
                    value10 = value4;
                    value4 = value10 << 1;
                } while (value3 >= value10);
                allocatedblock = allocblock((value10 * 40u));
                copydest = copymemory(allocatedblock, value12, (value3 * 40u));
                freeblock(value12);
                value12 = copydest;
            }
            value4 = value12 + (value3 * 40u);
            store<U64>(value4, 0, 0ull);
            store<U64>(value4, 32, 0ull);
            store<U64>(value4, 24, 0ull);
            store<U64>(value4, 16, 0ull);
            store<U64>(value4, 8, 0ull);
            ++value3;
            word0 = value3;
        } while (word0 != value16);
    }
    value13 = load<U32>(arg2, 8);
    value14 = U32(load<U8>(value13, 6));
    word2 = load<U32>(arg2, 4);
    value4 = load<U32>(word2, 0);
    word1 = value13 == value4;
    if ((value14 ? 0u : word1)) goto done7;
repeat8:;
    value8 = value15;
    value21 = 0.0f;
    value20 = 0.0f;
repeat11:;
    value22 = value20;
    value5 = value4 + (value6 << 4);
    value3 = load<U32>(value5, 20);
    word0 = value3;
    word1 = load<U32>(value3, 0);
    word1 = load<U32>(word1, 16);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    value3 = value12 + (value8 * 40u);
    store<U64>(value3, 8, load<U64>(frame, 16));
    store<U64>(value3, 0, load<U64>(frame, 8));
    value9 = U32(load<U8>(value5, 12));
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done15;
    if (!(load<U32>(((value9 * 40u) + 5650852u), 0u))) goto done15;
    value9 = load<U8>(value5, 12);
    value11 = value9 - 104u;
    if (((1u << (value11 & 31)) & 16401u) ? U32(value11 <= 14u) : 0u) goto done15;
    if (!value9) goto done15;
    word0 = frame + 24u;
    value5 = load<U32>(value5, 20);
    word1 = value5;
    word2 = frame + 8u;
    word3 = load<U32>(value5, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    goto done14;
done15:;
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 32, 0ull);
    store<U64>(frame, 24, 0ull);
done14:;
    store<U64>(value3, 16, load<U64>(frame, 24));
    store<U64>(value3, 32, load<U64>(frame, 40));
    store<U64>(value3, 24, load<U64>(frame, 32));
    value20 = load<F32>(value3, 16);
    value5 = value8 == value15;
    value20 = value22 + (value5 ? value20 : (value20 + 0.0f));
    if (value5) goto done16;
    if (!U32(value20 > load<F32>(arg3, 0))) goto done16;
    value11 = value8 - 1u;
    if (load<U8>(value4, 7)) {
        value9 = value6 - 1u;
        value3 = value4;
        if (S32(value6) > 0) {
            value5 = value4;
            goto done9;
        }
        do {
            value5 = load<U32>(value3, 0);
            if (!(!load<U8>(value5, 7))) goto branch20;
            value6 = value3;
            value3 = value5;
            value6 = load<U8>(value6, 4);
            word0 = value6;
        } while (!word0);
        goto done10;
    branch20:;
        value5 = value4;
        goto done9;
    }
    value5 = load<U32>((value4 + (value6 << 2)), 248u);
    if (!load<U8>(value5, 7)) {
        do {
            word0 = value5 + (U32(load<U8>(value5, 6)) << 2);
            value5 = load<U32>(word0, 248);
            word0 = value5;
        } while (!load<U8>(word0, 7));
    }
    value9 = U32(load<U8>(value5, 6)) - 1u;
    goto done9;
done16:;
    value22 = load<F32>(value3, 20);
    value11 = U32(value21 < value22);
    value5 = value6 + 1u;
    if (load<U8>(value4, 7)) {
        value3 = value4;
        word0 = value3;
        if (U32(load<U8>(word0, 6)) != value5) {
            value6 = value5;
            goto done23;
        }
        do {
            value9 = load<U32>(value3, 0);
            if (!(!load<U8>(value9, 7))) goto branch28;
            value6 = load<U8>(value3, 4);
            word0 = value6;
            value3 = value9;
            word1 = value3;
        } while (word0 == U32(load<U8>(word1, 6)));
        goto done24;
    branch28:;
        value6 = value5;
        goto done23;
    }
    value3 = (value4 + (value5 << 2)) + 248u;
    do {
        value4 = load<U32>(value3, 0);
        value3 = value4 + 248u;
    } while (!load<U8>(value4, 7));
    value6 = 0u;
    goto done23;
done24:;
    value4 = value3;
done23:;
    value21 = value11 ? value22 : value21;
    ++value8;
    if (value4 != value13) goto repeat11;
    if (value6 != value14) goto repeat11;
    value9 = value14;
    value5 = value13;
    value11 = value8;
    value22 = value20;
    goto done9;
done10:;
    value9 = value6 - 1u;
done9:;
    value3 = load<U32>(arg2, 68);
    word0 = value3;
    value6 = load<U32>(arg2, 64);
    value17 = value6 + 1u;
    if (word0 >= value17) {
        value3 = load<U32>(arg2, 72);
        goto done30;
    }
    value3 = value3 ? (value3 << 1) : 4u;
    do {
        value4 = value3;
        value3 = value4 << 1;
    } while (value4 < value17);
    value18 = load<U32>(arg2, 72);
    value3 = allocblock((value4 << 4));
    copydest2 = copymemory(value3, value18, (value6 << 4));
    freeblock(value18);
    store<U32>(arg2, 72, copydest2);
    store<U32>(arg2, 68, value4);
done30:;
    value3 = value3 + (value6 << 4);
    store<F32>(value3, 12, value21);
    store<F32>(value3, 8, value22);
    store<U32>(value3, 4, value8);
    store<U32>(value3, 0, value15);
    store<U32>(arg2, 64, value17);
    value20 = load<F32>(frame, 20) - value21;
    store<F32>(frame, 20, value20);
    value25 = load<F32>(frame, 12) - value21;
    store<F32>(frame, 12, value25);
    if (value25 < 0.0f) {
        store<U32>(frame, 12, 0u);
    }
    if (value20 < 0.0f) {
        store<U32>(frame, 20, 0u);
    }
    value23 = U32(value22 > value23) ? value22 : value23;
    value24 = value24 + value21;
    if (U32(value5 == value13) & U32(value9 == value14)) goto done7;
    value8 = value9 + 1u;
    if (load<U8>(value5, 7)) {
        value3 = value5;
        word1 = value3;
        if (value8 != U32(load<U8>(word1, 6))) goto done36;
        do {
            value4 = load<U32>(value3, 0);
            if (load<U8>(value4, 7)) goto done36;
            value6 = load<U8>(value3, 4);
            word0 = value6;
            value3 = value4;
            word1 = value3;
        } while (word0 == U32(load<U8>(word1, 6)));
        goto done35;
    }
    value3 = (value5 + (value8 << 2)) + 248u;
    do {
        value4 = load<U32>(value3, 0);
        value3 = value4 + 248u;
    } while (!load<U8>(value4, 7));
    value6 = 0u;
    goto done35;
done36:;
    value6 = value8;
    value4 = value5;
done35:;
    value15 = value11 + 1u;
    if (value4 != value13) goto repeat8;
    if (value6 != value14) goto repeat8;
done7:;
    store<F32>(arg2, 44, value24);
    store<F32>(arg2, 40, value23);
    store<F32>(arg2, 36, value24);
    store<F32>(arg2, 32, value23);
    store<F32>(arg2, 28, value24);
    store<F32>(arg2, 24, value23);
    if (load<U8>(arg2, 60)) {
        store<U32>(arg2, 48, 0u);
        freeblock(load<U32>(arg2, 56));
        goto done40;
    }
    store<U8>(arg2, 60, 1u);
done40:;
    store<U32>(arg2, 56, value12);
    store<U32>(arg2, 52, value10);
    store<U32>(arg2, 48, value16);
branch2:;
    store<U64>(arg1, 0, load<U64>(arg2, 24));
    store<U64>(arg1, 16, load<U64>(arg2, 40));
    store<U64>(arg1, 8, load<U64>(arg2, 32));
    clientmem::popframe(frame, 48);
}

// 原函式 1531
void indirect1531(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0, word1, word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(16);
    value4 = load<U32>(input, 16);
    value1 = load<U32>(input, 8);
    if (value1) {
        value6 = value4 + (value1 << 5);
        value7 = load<U64>(4429136u, 0);
        do {
            value2 = load<U32>(value4, 8);
            value5 = load<U32>(value4, 0);
            if (value5) {
                value1 = value2;
                if (value5 & 1u) {
                    value1 = load<U8>(value2, 52);
                    if (value1 != 255u) {
                        store<U64>(frame, 8, value7);
                        word0 = frame;
                        word1 = value2 + 4u;
                        word2 = load<U32>(((frame + 8u) + (value1 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value2, 52, 255u);
                    value1 = value2 + 56u;
                }
                if ((value5 - 1u) & 536870911u) {
                    value2 = value2 + (value5 * 56u);
                    do {
                        value5 = load<U8>(value1, 52);
                        if (value5 != 255u) {
                            store<U64>(frame, 8, value7);
                            word0 = frame;
                            word1 = value1 + 4u;
                            word2 = load<U32>(((frame + 8u) + (value5 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value1, 52, 255u);
                        value5 = load<U8>(value1, 108);
                        if (value5 != 255u) {
                            store<U64>(frame, 8, value7);
                            word0 = frame;
                            word1 = value1 + 60u;
                            word2 = load<U32>(((frame + 8u) + (value5 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value1, 108, 255u);
                        value1 = value1 + 112u;
                        word0 = value1;
                    } while (word0 != value2);
                }
                value2 = load<U32>(value4, 8);
            }
            store<U32>(value4, 0, 0u);
            freeblock(value2);
            value4 = value4 + 32u;
            word0 = value4;
        } while (word0 != value6);
        value4 = load<U32>(input, 16);
    }
    store<U32>(input, 8, 0u);
    freeblock(value4);
    clientmem::popframe(frame, 16);
}

// 原函式 1569
void indirect1569(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1;
    textview{input, 308}.release();
    word0 = browserhooks398((input + 248u));
    value1 = load<U32>(input, 212);
    store<U32>(input, 212, 0u);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    textview{input, 180}.release();
    textview{input, 128}.release();
    textview{input, 68}.release();
    value2 = load<U32>(input, 36);
    if (value2) {
        store<U32>(value2, 0, (load<U32>(value2, 0) - 1u));
        value1 = load<U32>(input, 44);
        value3 = load<U32>(input, 40);
        if (value3) {
            store<U32>(value3, 8, value1);
            value1 = load<U32>(input, 44);
            goto done8;
        }
        store<U32>(value2, 4, value1);
    done8:;
        store<U32>((value1 ? (value1 + 4u) : (value2 + 8u)), 0u, value3);
        store<U32>(input, 44, 0u);
        store<U64>(input, 36, 0ull);
    }
}

// 原函式 1582
void indirect1582(F32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, word0, word1;
    frame = clientmem::pushframe(48);
    if (!(U32(load<U8>(6245124u, 0)) & 1u)) {
        browserhooks588();
        store<U8>(6245124u, 0, 1u);
    }
    if (load<F32>(6245092u, 0) == input) goto done3;
    store<F32>(6245092u, 0, input);
    if (load<U8>(6245120u, 0)) goto done3;
    store<U8>(6245120u, 0, 1u);
    store<U32>(frame, 4, 6245088u);
    store<U32>(frame, 0, 4559424u);
    store<U32>(frame, 16, frame);
    store<U32>(frame, 28, 6245088u);
    store<U32>(frame, 24, 4559424u);
    value3 = frame + 24u;
    store<U32>(frame, 40, value3);
    browserhooks1084(value3);
    value2 = load<U32>(frame, 40);
    if (value3 == value2) {
        value2 = frame + 24u;
        word0 = load<U32>(frame, 24) + 16u;
        goto done5;
    }
    if (value2) {
        word0 = load<U32>(value2, 0) + 20u;
    done5:;
        value3 = word0;
        word0 = value2;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value2 = load<U32>(frame, 16);
    if (frame == value2) {
        value2 = frame;
        word0 = load<U32>(frame, 0) + 16u;
        goto done7;
    }
    if (!value2) goto done3;
    word0 = load<U32>(value2, 0) + 20u;
done7:;
    value3 = word0;
    word0 = value2;
    word1 = load<U32>(value3, 0);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done3:;
    clientmem::popframe(frame, 48);
}

// 原函式 1583
void indirect1583(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, frame = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 copydest;
    U32 copydest2;
    U32 copydest3;
    U32 copydest4;
    U32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    U32 word0, word1, word2, word3;
    U32 allocatedblock;
    frame = clientmem::pushframe(32);
    if (!arg2) {
        word0 = load<U32>(arg3, 4);
        arg2 = load<U32>(word0, 48);
        if (!arg2) goto done2;
        store<U32>(frame, 8, arg1);
        store<U32>(frame, 24, 0u);
        word0 = arg2;
        word1 = frame + 8u;
        word2 = frame + 24u;
        word3 = load<U32>(arg2, 0);
        word3 = load<U32>(word3, 24);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        goto done2;
    }
    value3 = load<U8>(arg1, 0);
    word0 = value3;
    if (!(word0 != 2u)) goto branch4;
    value8 = load<U32>(arg3, 4);
    word0 = load<U32>(arg3, 0);
    if (!load<U8>(word0, 0)) goto done5;
    switch ((value3 - 1u)) {
        case 0: goto done7;
        case 1: goto done5;
        case 2: goto done5;
        case 3: goto done5;
        case 4: goto done6;
        default: goto done5;
    }
done7:;
    value3 = 1u;
    if (arg2 < 2u) goto done8;
    arg3 = load<S8>(arg1, 1);
    value6 = arg3 & 127u;
    if (S32(arg3) >= 0) {
        value3 = 2u;
        goto done8;
    }
    if (arg2 == 2u) {
        value3 = 2u;
        goto done8;
    }
    arg3 = load<S8>(arg1, 2);
    value6 = ((arg3 & 127u) << 7) | value6;
    value3 = 3u;
    if (S32(arg3) >= 0) goto done8;
    value4 = 3u;
    if (arg2 == 3u) goto done8;
    value3 = 0u;
    if (arg2 >= 4u) {
        value4 = 4u;
        value3 = U32(load<U8>(arg1, 3));
    }
    value6 = ((value3 & 127u) << 14) | value6;
    if (S32(S8(value3)) >= 0) {
        value3 = value4;
        goto done8;
    }
    if (arg2 == value4) {
        value3 = value4;
        goto done8;
    }
    value3 = 0u;
    arg3 = value4 + 1u;
    if (arg2 < arg3) {
        arg3 = value4;
        goto done14;
    }
    value3 = U32(load<U8>((arg1 + value4), 0u));
done14:;
    value6 = ((value3 & 127u) << 21) | value6;
    if (S32(S8(value3)) >= 0) {
        value3 = arg3;
        goto done8;
    }
    if (arg2 == arg3) {
        value3 = arg3;
        goto done8;
    }
    value4 = 0u;
    value3 = arg3 + 1u;
    word1 = value3;
    if (arg2 < word1) {
        value3 = arg3;
        goto done18;
    }
    value4 = U32(load<U8>((arg1 + arg3), 0u));
done18:;
    value6 = (value4 << 28) | value6;
done8:;
    value4 = value3 + 1u;
    if (value4 > arg2) goto done20;
    arg3 = load<S8>((arg1 + value3), 0u);
    value5 = arg3 & 127u;
    if (S32(arg3) >= 0) goto done20;
    if (arg2 == value4) goto done20;
    arg3 = 0u;
    value3 = value3 + 2u;
    word1 = value3;
    if (arg2 < word1) {
        value3 = value4;
        goto done21;
    }
    arg3 = U32(load<U8>((arg1 + value4), 0u));
done21:;
    value5 = ((arg3 & 127u) << 7) | value5;
    if (S32(S8(arg3)) >= 0) goto done20;
    if (arg2 == value3) goto done20;
    value4 = 0u;
    arg3 = value3 + 1u;
    if (arg2 < arg3) {
        arg3 = value3;
        goto done23;
    }
    value4 = U32(load<U8>((arg1 + value3), 0u));
done23:;
    value5 = ((value4 & 127u) << 14) | value5;
    if (S32(S8(value4)) >= 0) goto done20;
    if (arg2 == arg3) goto done20;
    value3 = 0u;
    value4 = arg3 + 1u;
    if (arg2 < value4) {
        value4 = arg3;
        goto done25;
    }
    value3 = U32(load<U8>((arg1 + arg3), 0u));
done25:;
    value5 = ((value3 & 127u) << 21) | value5;
    if (S32(S8(value3)) >= 0) goto done20;
    if (arg2 == value4) goto done20;
    if (arg2 >= (value4 + 1u)) {
        word0 = U32(load<U8>((arg1 + value4), 0u)) << 28;
        goto done27;
    }
    word0 = 0u;
done27:;
    value5 = word0 | value5;
done20:;
    store<U64>(frame, 16, 0ull);
    store<U64>(frame, 8, 0ull);
    word0 = value8;
    word1 = frame + 8u;
    word2 = 2u;
    word3 = load<U32>(value8, 0);
    word3 = load<U32>(word3, 28);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    value3 = 0u;
    do {
        arg3 = value6 > 127u;
        store<U8>(((frame + 24u) + value3), 0u, ((value6 & 127u) | (arg3 << 7)));
        ++value3;
        value6 = value6 >> 7;
    } while (arg3);
    if (load<U32>(frame, 8)) {
        store<U32>(frame, 8, 0u);
    }
    arg3 = load<U32>(frame, 16);
    word0 = arg3;
    value6 = load<U32>(frame, 12);
    value9 = value6 + value3;
    if (word0 >= value9) {
        value4 = load<U32>(frame, 20);
        goto done30;
    }
    value4 = arg3 ? (arg3 << 1) : 64u;
    do {
        arg3 = value4;
        value4 = arg3 << 1;
    } while (arg3 < value9);
    value10 = load<U32>(frame, 20);
    value4 = allocblock(arg3);
    copydest = copymemory(value4, value10, value6);
    freeblock(value10);
    store<U32>(frame, 20, copydest);
    store<U32>(frame, 16, arg3);
done30:;
    word0 = copymemory((value4 + value6), (frame + 24u), value3);
    store<U32>(frame, 12, value9);
    value6 = 0u;
    do {
        arg3 = value5 > 127u;
        store<U8>(((frame + 24u) + value6), 0u, ((value5 & 127u) | (arg3 << 7)));
        ++value6;
        value5 = value5 >> 7;
    } while (arg3);
    if (load<U32>(frame, 8)) {
        store<U32>(frame, 8, 0u);
    }
    arg3 = load<U32>(frame, 16);
    word0 = arg3;
    value4 = value6 + value9;
    if (word0 >= value4) {
        value3 = load<U32>(frame, 20);
        goto done35;
    }
    value3 = arg3 ? (arg3 << 1) : 64u;
    do {
        arg3 = value3;
        value3 = arg3 << 1;
    } while (arg3 < value4);
    value5 = load<U32>(frame, 20);
    value3 = allocblock(arg3);
    copydest2 = copymemory(value3, value5, value9);
    freeblock(value5);
    store<U32>(frame, 20, copydest2);
    store<U32>(frame, 16, arg3);
done35:;
    word0 = copymemory((value3 + value9), (frame + 24u), value6);
    store<U32>(frame, 12, value4);
    word0 = value8;
    word1 = load<U32>(frame, 20);
    word2 = value4;
    word3 = load<U32>(value8, 0);
    word3 = load<U32>(word3, 20);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(frame, 12, 0u);
    freeblock(load<U32>(frame, 20));
    goto done5;
done6:;
    value3 = 1u;
    if (arg2 < 2u) goto done38;
    arg3 = load<S8>(arg1, 1);
    value5 = arg3 & 127u;
    if (S32(arg3) >= 0) {
        value3 = 2u;
        goto done38;
    }
    if (arg2 == 2u) {
        value3 = 2u;
        goto done38;
    }
    arg3 = load<S8>(arg1, 2);
    value5 = ((arg3 & 127u) << 7) | value5;
    value3 = 3u;
    if (S32(arg3) >= 0) goto done38;
    value6 = 3u;
    if (arg2 == 3u) goto done38;
    value3 = 0u;
    if (arg2 >= 4u) {
        value6 = 4u;
        value3 = U32(load<U8>(arg1, 3));
    }
    value5 = ((value3 & 127u) << 14) | value5;
    if (S32(S8(value3)) >= 0) {
        value3 = value6;
        goto done38;
    }
    if (arg2 == value6) {
        value3 = value6;
        goto done38;
    }
    value3 = 0u;
    value4 = value6 + 1u;
    if (arg2 < value4) {
        value4 = value6;
        goto done44;
    }
    value3 = U32(load<U8>((arg1 + value6), 0u));
done44:;
    value5 = ((value3 & 127u) << 21) | value5;
    if (S32(S8(value3)) >= 0) {
        value3 = value4;
        goto done38;
    }
    if (arg2 == value4) {
        value3 = value4;
        goto done38;
    }
    value6 = 0u;
    value3 = value4 + 1u;
    word1 = value3;
    if (arg2 < word1) {
        value3 = value4;
        goto done48;
    }
    value6 = U32(load<U8>((arg1 + value4), 0u));
done48:;
    value5 = (value6 << 28) | value5;
done38:;
    value4 = value3 + 1u;
    if (value4 > arg2) goto done5;
    arg3 = load<S8>((arg1 + value3), 0u);
    value6 = arg3 & 127u;
    if (S32(arg3) >= 0) goto done50;
    if (arg2 == value4) goto done50;
    arg3 = 0u;
    value3 = value3 + 2u;
    word1 = value3;
    if (arg2 < word1) {
        value3 = value4;
        goto done51;
    }
    arg3 = U32(load<U8>((arg1 + value4), 0u));
done51:;
    value6 = ((arg3 & 127u) << 7) | value6;
    if (S32(S8(arg3)) >= 0) goto done50;
    if (arg2 == value3) goto done50;
    value4 = 0u;
    arg3 = value3 + 1u;
    if (arg2 < arg3) {
        arg3 = value3;
        goto done53;
    }
    value4 = U32(load<U8>((arg1 + value3), 0u));
done53:;
    value6 = ((value4 & 127u) << 14) | value6;
    if (S32(S8(value4)) >= 0) goto done50;
    if (arg2 == arg3) goto done50;
    value3 = 0u;
    value4 = arg3 + 1u;
    if (arg2 < value4) {
        value4 = arg3;
        goto done55;
    }
    value3 = U32(load<U8>((arg1 + arg3), 0u));
done55:;
    value6 = ((value3 & 127u) << 21) | value6;
    if (S32(S8(value3)) >= 0) goto done50;
    if (arg2 == value4) goto done50;
    if (arg2 >= (value4 + 1u)) {
        word0 = U32(load<U8>((arg1 + value4), 0u)) << 28;
        goto done57;
    }
    word0 = 0u;
done57:;
    value6 = word0 | value6;
done50:;
    if (!value6) goto done5;
    store<U64>(frame, 16, 0ull);
    store<U64>(frame, 8, 0ull);
    word0 = value8;
    word1 = frame + 8u;
    word2 = 4u;
    word3 = load<U32>(value8, 0);
    word3 = load<U32>(word3, 28);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    value3 = 0u;
    do {
        arg3 = value5 > 127u;
        store<U8>(((frame + 24u) + value3), 0u, ((value5 & 127u) | (arg3 << 7)));
        ++value3;
        value5 = value5 >> 7;
    } while (arg3);
    if (load<U32>(frame, 8)) {
        store<U32>(frame, 8, 0u);
    }
    arg3 = load<U32>(frame, 16);
    word0 = arg3;
    value5 = load<U32>(frame, 12);
    value9 = value5 + value3;
    if (word0 >= value9) {
        value4 = load<U32>(frame, 20);
        goto done60;
    }
    value4 = arg3 ? (arg3 << 1) : 64u;
    do {
        arg3 = value4;
        value4 = arg3 << 1;
    } while (arg3 < value9);
    value10 = load<U32>(frame, 20);
    value4 = allocblock(arg3);
    copydest3 = copymemory(value4, value10, value5);
    freeblock(value10);
    store<U32>(frame, 20, copydest3);
    store<U32>(frame, 16, arg3);
done60:;
    word0 = copymemory((value4 + value5), (frame + 24u), value3);
    store<U32>(frame, 12, value9);
    value5 = 0u;
    do {
        arg3 = value6 > 127u;
        store<U8>(((frame + 24u) + value5), 0u, ((value6 & 127u) | (arg3 << 7)));
        ++value5;
        value6 = value6 >> 7;
    } while (arg3);
    if (load<U32>(frame, 8)) {
        store<U32>(frame, 8, 0u);
    }
    arg3 = load<U32>(frame, 16);
    word0 = arg3;
    value4 = value5 + value9;
    if (word0 >= value4) {
        value3 = load<U32>(frame, 20);
        goto done65;
    }
    value3 = arg3 ? (arg3 << 1) : 64u;
    do {
        arg3 = value3;
        value3 = arg3 << 1;
    } while (arg3 < value4);
    value6 = load<U32>(frame, 20);
    value3 = allocblock(arg3);
    copydest4 = copymemory(value3, value6, value9);
    freeblock(value6);
    store<U32>(frame, 20, copydest4);
    store<U32>(frame, 16, arg3);
done65:;
    word0 = copymemory((value3 + value9), (frame + 24u), value5);
    store<U32>(frame, 12, value4);
    word0 = value8;
    word1 = load<U32>(frame, 20);
    word2 = value4;
    word3 = load<U32>(value8, 0);
    word3 = load<U32>(word3, 20);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(frame, 12, 0u);
    freeblock(load<U32>(frame, 20));
done5:;
    arg3 = load<U32>(value8, 48);
    if (!arg3) goto done2;
    store<U32>(frame, 8, arg1);
    store<U32>(frame, 24, arg2);
    word0 = arg3;
    word1 = frame + 8u;
    word2 = frame + 24u;
    word3 = load<U32>(arg3, 0);
    word3 = load<U32>(word3, 24);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    goto done2;
branch4:;
    value5 = 1u;
    if (arg2 >= 5u) {
        value11 = load<U32>(arg1, 1);
        value5 = 5u;
    }
    allocatedblock = newblock(value11);
    value8 = fillmemory(allocatedblock, 0u, value11);
    value10 = arg1 + value5;
    if (!value11) {
        word0 = 4294967295u;
        if ((arg2 - value5) != 1u) goto done70;
        word2 = load<U8>(value10, 0);
        word0 = word2 ? 4294967295u : 0u;
        goto done70;
    }
    value12 = value8 + value11;
    value16 = value12 - 12u;
    value17 = value12 - 5u;
    value9 = value12 - 7u;
    value13 = arg1 + arg2;
    value18 = value13 - 5u;
    value19 = value13 - 8u;
    value20 = value13 - 15u;
    value6 = value8;
    arg2 = value10;
repeat74:;
    value5 = arg2 + 1u;
    value4 = 15u;
    value14 = load<U8>(arg2, 0);
    arg2 = value14 >> 4;
    if (arg2 == 15u) {
        do {
            value3 = value5 + 1u;
            arg1 = load<U8>(value5, 0);
            value4 = value4 + arg1;
            if (arg1 != 255u) goto done77;
            value5 = value3;
        } while (value3 < value20);
    done77:;
        if (value4 > (value6 ^ 4294967295u)) goto done72;
        value5 = value3;
        arg2 = value4;
        if (arg2 > (value3 ^ 4294967295u)) goto done72;
    }
    value3 = arg2 + value5;
    word0 = value3;
    arg1 = arg2 + value6;
    if (!U32(U32(word0 <= value19) & U32(value16 >= arg1))) {
        if (value3 != value13) {
            value3 = value5;
            goto done72;
        }
        if (arg1 <= value12) goto done78;
        value3 = value5;
        goto done72;
    }
    do {
        store<U64>(value6, 0, load<U64>(value5, 0));
        value5 = value5 + 8u;
        value6 = value6 + 8u;
        word0 = value6;
    } while (word0 < arg1);
    arg2 = value3 + 2u;
    value15 = load<U16>(value3, 0);
    value4 = arg1 - value15;
    if (value4 < value8) goto done73;
    store<U32>(arg1, 0, value15);
    value5 = 15u;
    value6 = value14 & 15u;
    word0 = value6;
    if (word0 == 15u) {
        do {
            value3 = arg2 + 1u;
            word0 = value3;
            if (word0 > value18) goto done72;
            value6 = load<U8>(arg2, 0);
            value5 = value5 + value6;
            arg2 = value3;
        } while (value6 == 255u);
        value6 = value5;
        word0 = value6;
        if (word0 > (arg1 ^ 4294967295u)) goto done72;
    }
    value14 = value6 + 4u;
    value6 = arg1 + value14;
    if (value15 <= 7u) {
        store<U8>(arg1, 0, U32(load<U8>(value4, 0)));
        store<U8>(arg1, 1, U32(load<U8>(value4, 1)));
        store<U8>(arg1, 2, U32(load<U8>(value4, 2)));
        store<U8>(arg1, 3, U32(load<U8>(value4, 3)));
        value3 = value15 << 2;
        value4 = value4 + (load<U32>((value3 + 24944u), 0u));
        store<U32>(arg1, 4, load<U32>(value4, 0));
        word0 = value4 - (load<U32>((value3 + 24976u), 0u));
        goto done84;
    }
    store<U64>(arg1, 0, load<U64>(value4, 0));
    word0 = value4 + 8u;
done84:;
    value5 = word0;
    value3 = arg1 + 8u;
    if (value6 > value16) {
        if (value6 > value17) goto done73;
        value4 = value5;
        arg1 = value3;
        if (value3 < value9) {
            do {
                store<U64>(arg1, 0, load<U64>(value4, 0));
                value4 = value4 + 8u;
                arg1 = arg1 + 8u;
                word0 = arg1;
            } while (word0 < value9);
            value5 = value5 + (value9 - value3);
            value3 = value9;
        }
        if (value3 >= value6) goto repeat74;
        do {
            store<U8>(value3, 0, U32(load<U8>(value5, 0)));
            ++value5;
            ++value3;
            word0 = value3;
        } while (word0 < value6);
        goto repeat74;
    }
    store<U64>(value3, 0, load<U64>(value5, 0));
    if (value14 < 17u) goto repeat74;
    value3 = value3 + 8u;
    do {
        store<U64>(value3, 0, load<U64>(value5, 8));
        value5 = value5 + 8u;
        value3 = value3 + 8u;
        word0 = value3;
    } while (word0 < value6);
    goto repeat74;
done78:;
    word0 = copymemory(value6, value5, arg2);
    word0 = arg1 - value8;
    goto done70;
done73:;
    value3 = arg2;
done72:;
    word0 = (value3 ^ 4294967295u) + value10;
done70:;
    arg1 = word0;
    if (word0 != value11) {
        store<U32>(frame, 4, arg1);
        store<U32>(frame, 0, value11);
        recordwriters861(400978u, frame);
        goto done69;
    }
    indirect1583(value8, value11, arg3);
done69:;
    freeblock(value8);
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 1593
void indirect1593(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, frame = 0, value7 = 0;
    U32 value8 = 0, word0, word1, word2;
    U64 value9 = 0;
    frame = clientmem::pushframe(16);
    store<U8>(arg1, 0, U32(load<U8>(arg2, 0)));
    value5 = arg1 == arg2;
    if (!value5) {
        value4 = load<U32>(arg1, 12);
        value2 = load<U32>(arg1, 4);
        if (value2) {
            value8 = value4 + (value2 << 5);
            value9 = load<U64>(4429136u, 0);
            do {
                value2 = load<U32>(value4, 8);
                value7 = load<U32>(value4, 0);
                if (value7) {
                    value3 = value2;
                    if (value7 & 1u) {
                        value3 = load<U8>(value2, 52);
                        if (value3 != 255u) {
                            store<U64>(frame, 8, value9);
                            word0 = frame;
                            word1 = value2 + 4u;
                            word2 = load<U32>(((frame + 8u) + (value3 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value2, 52, 255u);
                        value3 = value2 + 56u;
                    }
                    if ((value7 - 1u) & 536870911u) {
                        value7 = value2 + (value7 * 56u);
                        do {
                            value2 = load<U8>(value3, 52);
                            if (!(value2 != 255u)) goto branch10;
                            store<U64>(frame, 8, value9);
                            word0 = frame;
                            word1 = value3 + 4u;
                            word2 = load<U32>(((frame + 8u) + (value2 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch10:;
                            store<U8>(value3, 52, 255u);
                            value2 = load<U8>(value3, 108);
                            if (!(value2 != 255u)) goto branch11;
                            store<U64>(frame, 8, value9);
                            word0 = frame;
                            word1 = value3 + 60u;
                            word2 = load<U32>(((frame + 8u) + (value2 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch11:;
                            store<U8>(value3, 108, 255u);
                            value3 = value3 + 112u;
                            word0 = value3;
                        } while (word0 != value7);
                    }
                    value2 = load<U32>(value4, 8);
                }
                store<U32>(value4, 0, 0u);
                freeblock(value2);
                value4 = value4 + 32u;
                word0 = value4;
            } while (word0 != value8);
            value4 = load<U32>(arg1, 12);
        }
        store<U32>(arg1, 4, 0u);
        freeblock(value4);
        store<U32>(arg1, 12, 0u);
        store<U64>(arg1, 4, 0ull);
        store<U32>(arg1, 4, load<U32>(arg2, 4));
        store<U32>(arg1, 8, load<U32>(arg2, 8));
        store<U32>(arg1, 12, load<U32>(arg2, 12));
        store<U32>(arg2, 12, 0u);
        store<U64>(arg2, 4, 0ull);
    }
    store<U64>(arg1, 16, load<U64>(arg2, 16));
    store<U64>(arg1, 24, load<U64>(arg2, 24));
    textview{arg1, 32}.release();
    store<U64>(arg1, 32, load<U64>(arg2, 32));
    store<U32>(arg1, 40, load<U32>(arg2, 40));
    store<U8>(arg2, 32, 0u);
    store<U8>(arg2, 43, 0u);
    store<U32>(arg1, 44, load<U32>(arg2, 44));
    if (!value5) {
        value4 = arg1 + 48u;
        recordwriters2444(value4);
        value5 = arg2 + 48u;
        if (value5 == load<U32>(5438088u, 0)) {
            store<U32>(5438088u, 0, value4);
        }
        if (value5 == load<U32>(5438096u, 0)) {
            store<U32>(5438096u, 0, value4);
        }
        if (value5 == load<U32>(5438100u, 0)) {
            store<U32>(5438100u, 0, value4);
        }
        if (value5 == load<U32>(5438092u, 0)) {
            store<U32>(5438092u, 0, value4);
        }
        value2 = load<U32>(5438124u, 0);
        if (!value2) goto done18;
        value3 = load<U32>(5438132u, 0);
        value2 = value3 + (value2 << 2);
        do {
            if (value5 == load<U32>(value3, 0)) {
                store<U32>(value3, 0, value4);
                goto done18;
            }
            value3 = value3 + 4u;
            word0 = value3;
        } while (word0 != value2);
    done18:;
        value2 = load<U32>(5438136u, 0);
        if (!value2) goto done21;
        value3 = load<U32>(5438144u, 0);
        value2 = value3 + (value2 << 2);
        do {
            if (value5 == load<U32>(value3, 0)) {
                store<U32>(value3, 0, value4);
                goto done21;
            }
            value3 = value3 + 4u;
            word0 = value3;
        } while (word0 != value2);
    done21:;
        value7 = load<U32>(5438160u, 0);
        if (!value7) goto done24;
        value2 = load<U32>(5438168u, 0);
        value8 = value2 ? value2 : 5438176u;
        value3 = value8;
        word0 = value3;
        value7 = value7 * 48u;
        value2 = value7 - 48u;
        if (!(udiv(value2, 48u) & 1u)) {
            if (value5 == load<U32>(value8, 28)) {
                store<U32>(value8, 28, value4);
            }
            if (value5 == load<U32>(value8, 32)) {
                store<U32>(value8, 32, value4);
            }
            value3 = value8 + 48u;
        }
        if (value2 < 48u) goto done24;
        value2 = value7 + value8;
        do {
            if (value5 == load<U32>(value3, 28)) {
                store<U32>(value3, 28, value4);
            }
            if (value5 == load<U32>(value3, 32)) {
                store<U32>(value3, 32, value4);
            }
            if (value5 == load<U32>(value3, 76)) {
                store<U32>(value3, 76, value4);
            }
            if (value5 == load<U32>(value3, 80)) {
                store<U32>(value3, 80, value4);
            }
            value3 = value3 + 96u;
            word0 = value3;
        } while (word0 != value2);
    done24:;
        owners1258(value4, value5);
    }
    store<U16>(arg1, 676, U32(load<U16>(arg2, 676)));
    value2 = load<U8>(arg1, 700);
    if (value2 == U32(load<U8>(arg2, 700))) {
        if (!value2) goto done33;
        textview{arg1, 680}.release();
        store<U64>(arg1, 680, load<U64>(arg2, 680));
        store<U32>(arg1, 688, load<U32>(arg2, 688));
        store<U8>(arg2, 680, 0u);
        store<U8>(arg2, 691, 0u);
        store<F32>(arg1, 692, load<F32>(arg2, 692));
        store<F32>(arg1, 696, load<F32>(arg2, 696));
        goto done33;
    }
    if (value2) {
        textview{arg1, 680}.release();
        store<U8>(arg1, 700, 0u);
        goto done33;
    }
    store<U64>(arg1, 680, load<U64>(arg2, 680));
    store<U32>(arg1, 688, load<U32>(arg2, 688));
    store<U64>(arg2, 680, 0ull);
    store<U32>(arg2, 688, 0u);
    value9 = load<U64>(arg2, 692);
    store<U8>(arg1, 700, 1u);
    store<U64>(arg1, 692, value9);
done33:;
    value3 = arg1 + 704u;
    value2 = load<U8>((arg1 + 1628u), 0u);
    if (value2 == U32(load<U8>((arg2 + 1628u), 0u))) {
        if (!value2) goto done38;
        store<U64>(value3, 0, load<U64>(arg2, 704));
        store<U8>(value3, 16, U32(load<U8>(arg2, 720)));
        store<U64>(value3, 8, load<U64>(arg2, 712));
        textview{arg1, 724}.release();
        store<U32>(arg1, 732, load<U32>(arg2, 732));
        store<U64>(arg1, 724, load<U64>(arg2, 724));
        store<U8>(arg2, 735, 0u);
        store<U8>(arg2, 724, 0u);
        store<U64>(arg1, 744, load<U64>(arg2, 744));
        store<U64>(arg1, 736, load<U64>(arg2, 736));
        store<U64>(arg1, 752, load<U64>(arg2, 752));
        word0 = owners516((arg1 + 760u), (arg2 + 760u));
        word0 = owners516((arg1 + 1188u), (arg2 + 1188u));
        store<U32>((arg1 + 1624u), 0u, (load<U32>((arg2 + 1624u), 0u)));
        store<U64>((arg1 + 1616u), 0u, (load<U64>((arg2 + 1616u), 0u)));
        goto done38;
    }
    if (value2) {
        owners1573(value3);
        store<U8>(arg1, 1628, 0u);
        goto done38;
    }
    store<U64>(value3, 0, load<U64>(arg2, 704));
    store<U8>(value3, 16, U32(load<U8>(arg2, 720)));
    store<U64>(value3, 8, load<U64>(arg2, 712));
    store<U32>(arg1, 732, load<U32>(arg2, 732));
    store<U64>(arg1, 724, load<U64>(arg2, 724));
    store<U64>(arg2, 724, 0ull);
    store<U32>(arg2, 732, 0u);
    store<U64>(arg1, 744, load<U64>(arg2, 744));
    store<U64>(arg1, 736, load<U64>(arg2, 736));
    value9 = load<U64>(arg2, 752);
    store<U64>(arg1, 1020, 274877906944ull);
    value2 = arg1 + 1016u;
    store<U32>(value2, 0, (arg1 + 760u));
    store<U64>(arg1, 752, value9);
    word0 = browserhooks502(value2, (arg2 + 1016u));
    store<U64>((arg1 + 1064u), 0u, 274877906944ull);
    value2 = arg1 + 1060u;
    store<U32>(value2, 0, (arg1 + 1028u));
    word0 = browserhooks501(value2, (arg2 + 1060u));
    store<U64>((arg1 + 1140u), 0u, 137438953472ull);
    value2 = arg1 + 1136u;
    store<U32>(value2, 0, (arg1 + 1072u));
    word0 = browserhooks500(value2, (arg2 + 1136u));
    store<U32>((arg1 + 1163u), 0u, (load<U32>((arg2 + 1163u), 0u)));
    store<U64>((arg1 + 1156u), 0u, (load<U64>((arg2 + 1156u), 0u)));
    store<U64>((arg1 + 1148u), 0u, (load<U64>((arg2 + 1148u), 0u)));
    store<U8>((arg1 + 1176u), 0u, 0u);
    store<U8>((arg1 + 1168u), 0u, 0u);
    if (load<U8>((arg2 + 1176u), 0u)) {
        value3 = arg2 + 1168u;
        value2 = load<U32>(value3, 0);
        store<U32>(value3, 0, 0u);
        store<U32>(arg1, 1168, value2);
        value2 = U32(load<U16>((arg2 + 1172u), 0u));
        store<U8>(arg1, 1176, 1u);
        store<U16>((arg1 + 1172u), 0u, value2);
    }
    store<U8>((arg1 + 1184u), 0u, 0u);
    store<U8>((arg1 + 1180u), 0u, 0u);
    if (load<U8>((arg2 + 1184u), 0u)) {
        value2 = arg2 + 1180u;
        store<U32>(arg1, 1180, load<U32>(value2, 0));
        store<U32>(value2, 0, 4294967295u);
        store<U8>(arg1, 1184, 1u);
    }
    store<U64>((arg1 + 1448u), 0u, 274877906944ull);
    value2 = arg1 + 1444u;
    store<U32>(value2, 0, (arg1 + 1188u));
    word0 = browserhooks502(value2, (arg2 + 1444u));
    store<U64>((arg1 + 1492u), 0u, 274877906944ull);
    value2 = arg1 + 1488u;
    store<U32>(value2, 0, (arg1 + 1456u));
    word0 = browserhooks501(value2, (arg2 + 1488u));
    store<U64>((arg1 + 1568u), 0u, 137438953472ull);
    value2 = arg1 + 1564u;
    store<U32>(value2, 0, (arg1 + 1500u));
    word0 = browserhooks500(value2, (arg2 + 1564u));
    store<U32>((arg1 + 1591u), 0u, (load<U32>((arg2 + 1591u), 0u)));
    store<U64>((arg1 + 1584u), 0u, (load<U64>((arg2 + 1584u), 0u)));
    store<U64>((arg1 + 1576u), 0u, (load<U64>((arg2 + 1576u), 0u)));
    store<U8>((arg1 + 1604u), 0u, 0u);
    store<U8>((arg1 + 1596u), 0u, 0u);
    if (load<U8>((arg2 + 1604u), 0u)) {
        value3 = arg2 + 1596u;
        value2 = load<U32>(value3, 0);
        store<U32>(value3, 0, 0u);
        store<U32>(arg1, 1596, value2);
        value2 = U32(load<U16>((arg2 + 1600u), 0u));
        store<U8>(arg1, 1604, 1u);
        store<U16>((arg1 + 1600u), 0u, value2);
    }
    store<U8>((arg1 + 1612u), 0u, 0u);
    store<U8>((arg1 + 1608u), 0u, 0u);
    if (load<U8>((arg2 + 1612u), 0u)) {
        value2 = arg2 + 1608u;
        store<U32>(arg1, 1608, load<U32>(value2, 0));
        store<U32>(value2, 0, 4294967295u);
        store<U8>(arg1, 1612, 1u);
    }
    store<U32>((arg1 + 1624u), 0u, (load<U32>((arg2 + 1624u), 0u)));
    store<U64>((arg1 + 1616u), 0u, (load<U64>((arg2 + 1616u), 0u)));
    store<U8>(arg1, 1628, 1u);
done38:;
    clientmem::popframe(frame, 16);
}

// 原函式 1616
void indirect1616(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, word0, word1, word2;
    U32 word3;
    frame = clientmem::pushframe(16);
    store<U8>(arg1, 32, 255u);
    store<U8>(arg1, 0, 0u);
    value2 = load<U8>(arg2, 32);
    if (value2 != 255u) {
        store<U64>(frame, 8, load<U64>(4519608u, 0));
        word0 = frame;
        word1 = arg1;
        word2 = arg2;
        word3 = load<U32>(((frame + 8u) + (value2 << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        store<U8>(arg1, 32, U32(load<U8>(arg2, 32)));
    }
    store<U8>(arg1, 40, 0u);
    store<U8>(arg1, 468, 0u);
    if (load<U8>(arg2, 468)) {
        store<U64>(arg1, 300, 274877906944ull);
        value2 = arg1 + 296u;
        store<U32>(value2, 0, (arg1 + 40u));
        word0 = browserhooks502(value2, (arg2 + 296u));
        store<U64>(arg1, 344, 274877906944ull);
        value2 = arg1 + 340u;
        store<U32>(value2, 0, (arg1 + 308u));
        word0 = browserhooks501(value2, (arg2 + 340u));
        store<U64>(arg1, 420, 137438953472ull);
        value2 = arg1 + 416u;
        store<U32>(value2, 0, (arg1 + 352u));
        word0 = browserhooks500(value2, (arg2 + 416u));
        store<U32>(arg1, 443, load<U32>(arg2, 443));
        store<U64>(arg1, 436, load<U64>(arg2, 436));
        store<U64>(arg1, 428, load<U64>(arg2, 428));
        store<U8>(arg1, 456, 0u);
        store<U8>(arg1, 448, 0u);
        if (load<U8>(arg2, 456)) {
            value2 = load<U32>(arg2, 448);
            store<U32>(arg2, 448, 0u);
            store<U32>(arg1, 448, value2);
            value2 = U32(load<U16>(arg2, 452));
            store<U8>(arg1, 456, 1u);
            store<U16>(arg1, 452, value2);
        }
        store<U8>(arg1, 464, 0u);
        store<U8>(arg1, 460, 0u);
        if (load<U8>(arg2, 464)) {
            store<U32>(arg1, 460, load<U32>(arg2, 460));
            store<U32>(arg2, 460, 4294967295u);
            store<U8>(arg1, 464, 1u);
        }
        store<U8>(arg1, 468, 1u);
    }
    store<U8>(arg1, 900, 0u);
    value2 = arg1 + 472u;
    store<U8>(value2, 0, 0u);
    if (load<U8>(arg2, 900)) {
        store<U64>(arg1, 732, 274877906944ull);
        value4 = arg1 + 728u;
        store<U32>(value4, 0, value2);
        word0 = browserhooks502(value4, (arg2 + 728u));
        store<U64>(arg1, 776, 274877906944ull);
        value2 = arg1 + 772u;
        store<U32>(value2, 0, (arg1 + 740u));
        word0 = browserhooks501(value2, (arg2 + 772u));
        store<U64>(arg1, 852, 137438953472ull);
        value2 = arg1 + 848u;
        store<U32>(value2, 0, (arg1 + 784u));
        word0 = browserhooks500(value2, (arg2 + 848u));
        store<U32>(arg1, 875, load<U32>(arg2, 875));
        store<U64>(arg1, 868, load<U64>(arg2, 868));
        store<U64>(arg1, 860, load<U64>(arg2, 860));
        store<U8>(arg1, 888, 0u);
        store<U8>(arg1, 880, 0u);
        if (load<U8>(arg2, 888)) {
            value2 = load<U32>(arg2, 880);
            store<U32>(arg2, 880, 0u);
            store<U32>(arg1, 880, value2);
            value2 = U32(load<U16>(arg2, 884));
            store<U8>(arg1, 888, 1u);
            store<U16>(arg1, 884, value2);
        }
        store<U8>(arg1, 896, 0u);
        store<U8>(arg1, 892, 0u);
        if (load<U8>(arg2, 896)) {
            store<U32>(arg1, 892, load<U32>(arg2, 892));
            store<U32>(arg2, 892, 4294967295u);
            store<U8>(arg1, 896, 1u);
        }
        store<U8>(arg1, 900, 1u);
    }
    clientmem::popframe(frame, 16);
}

// 原函式 1623
void indirect1623(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word1, word2;
    F64 value6 = 0;
    U64 value7 = 0;
    frame = clientmem::pushframe(48);
    store<U32>(frame, 28, arg2);
    arg2 = arg3 + 12u;
    value7 = load<U64>(4557384u, 0);
    do {
        if (!load<U32>(frame, 28)) {
            store<U64>(arg1, 0, 0ull);
            goto done3;
        }
        store<U8>(frame, 27, 0u);
        value4 = frame + 27u;
        store<U32>(frame, 20, value4);
        value5 = frame + 28u;
        store<U32>(frame, 16, value5);
        store<U32>(frame, 12, value4);
        store<U32>(frame, 8, value5);
        value4 = load<U8>(arg3, 8);
        word0 = value4;
        if (word0 == 255u) goto done2;
        store<U32>(frame, 32, (frame + 8u));
        store<U64>(frame, 40, value7);
        word0 = frame + 32u;
        word1 = arg3;
        word2 = load<U32>(((frame + 40u) + (value4 << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        if (load<U8>(frame, 27)) {
            store<U64>(arg1, 0, 0ull);
            goto done3;
        }
        arg3 = arg3 + 12u;
        word0 = arg3;
    } while (word0 != arg2);
    arg2 = load<U32>(frame, 28);
    word0 = arg2;
    if (!word0) {
        store<U64>(arg1, 0, 0ull);
        goto done3;
    }
    arg3 = load<U32>(arg2, 0);
    word0 = arg3;
    if ((word0 & 4294967291u) == 2u) {
        if (arg3 != 6u) {
            value6 = load<F64>(arg2, 8);
            goto done9;
        }
        store<U32>(arg2, 0, 2u);
        value6 = F64(S64(load<U64>(arg2, 8)));
        store<F64>(arg2, 8, value6);
    done9:;
        store<U8>(arg1, 4, 1u);
        if (__builtin_fabs(value6) < 2147483648.0) {
            store<U32>(arg1, 0, U32(__builtin_wasm_trunc_s_i32_f64(value6)));
            goto done3;
        }
        store<U32>(arg1, 0, 2147483648u);
        goto done3;
    }
    if (arg3 == 3u) {
        arg2 = load<U32>(arg2, 8);
        word0 = load<U32>(arg2, 0);
        word2 = S32(load<S8>(arg2, 11)) < 0;
        value6 = values460((word2 ? word0 : arg2));
        store<U8>(arg1, 4, 1u);
        if (__builtin_fabs(value6) < 2147483648.0) {
            store<U32>(arg1, 0, U32(__builtin_wasm_trunc_s_i32_f64(value6)));
            goto done3;
        }
        store<U32>(arg1, 0, 2147483648u);
        goto done3;
    }
    store<U64>(arg1, 0, 0ull);
done3:;
    clientmem::popframe(frame, 48);
    return;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1627
void indirect1627(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, frame = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 copydest;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, word0, word1, word2;
    U32 allocatedblock;
    F32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0;
    F32 roundedup;
    F32 roundedup2;
    F64 value26 = 0, value27 = 0, value28 = 0, value29 = 0, decimal0;
    U64 value30 = 0, value31 = 0;
    frame = clientmem::pushframe(128);
    value14 = load<U32>(input, 128);
    value11 = load<U32>(input, 124);
    value7 = load<U32>(input, 120);
    value16 = load<U32>(input, 116);
    value3 = value7 * value16;
    word0 = value3;
    if (!word0) {
        goto done2;
    }
    value1 = 64u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value3);
    value17 = allocblock(value2);
    word0 = fillmemory(value17, 0u, value3);
done2:;
    value4 = value7;
    value1 = load<U32>(input, 88);
    if (!value1) goto branch6;
    value10 = load<U32>(input, 96);
    value13 = value10 + (value1 * 24u);
    value30 = load<U64>(4519616u, 0);
    value31 = load<U64>(4519600u, 0);
    do {
        if (!value10) goto done8;
        if (load<U8>(value10, 20)) goto done8;
        if (!load<U8>(value10, 16)) {
            if (!load<U8>(value10, 17)) goto done8;
        }
        value8 = load<U32>(value10, 4);
        word0 = value8;
        if (!word0) goto done8;
        value5 = 0u;
        value1 = load<U32>(value10, 0);
        value2 = value1;
        word0 = value2;
        if (!value1) goto done8;
        do {
            value3 = 0u;
            value4 = 0u;
            if (value2) {
                do {
                    value2 = load<U32>(value10, 12) + (((value2 * value5) + value4) * 12u);
                    word0 = value2;
                    if (load<U8>(word0, 8)) {
                        value1 = load<U32>(value2, 0);
                        value9 = 0u;
                        value8 = load<U8>(value10, 16);
                        word0 = value8;
                        if (!word0) goto done14;
                        value12 = load<U32>(input, 116);
                        if (value4 >= value12) goto done14;
                        if (value5 >= load<U32>(input, 120)) goto done14;
                        if (load<U32>(value1, 0) != 1u) goto done14;
                        value15 = load<U16>(value1, 560);
                        if (!value15) goto done14;
                        value18 = load<U16>(value1, 562);
                        if (!value18) goto done14;
                        if (load<U8>(value2, 6)) {
                            word0 = load<U32>(input, 124);
                            if (word0 != load<U32>(input, 128)) goto done14;
                        }
                        value3 = load<U32>(value1, 8);
                        value3 = value3 ? value3 : (value1 + 16u);
                        value19 = load<U8>(value3, 264);
                        if (value19) goto done14;
                        value3 = value19 ? 0u : value3;
                        decimal0 = load<F64>(value3, 0);
                        if (!U32(__builtin_fabs(decimal0) <= 0.009999999776482582)) goto done14;
                        decimal0 = load<F64>(value3, 8);
                        if (!U32(__builtin_fabs(decimal0) <= 0.009999999776482582)) goto done14;
                        decimal0 = load<F64>(value3, 16) - F64(value15);
                        if (!U32(__builtin_fabs(decimal0) <= 0.009999999776482582)) goto done14;
                        decimal0 = load<F64>(value3, 24) - F64(value18);
                        if (!U32(__builtin_fabs(decimal0) <= 0.009999999776482582)) goto done14;
                        value9 = 1u;
                        store<U8>((value17 + ((value5 * value12) + value4)), 0u, 1u);
                    done14:;
                        value3 = load<U32>(input, 128);
                        value12 = load<U32>(input, 124);
                        store<F32>(frame, 108, (F32((value12 * value4))));
                        store<F32>(frame, 104, (F32((value3 * value5))));
                        store<U32>(frame, 92, 0u);
                        store<F32>(frame, 100, (F32(value12) / F32(U32(load<U16>(value1, 560)))));
                        store<F32>(frame, 96, (F32(value3) / F32(U32(load<U16>(value1, 562)))));
                        store<U32>(frame, 80, input);
                        store<U32>(frame, 76, value2);
                        value12 = frame + 104u;
                        store<U32>(frame, 88, value12);
                        value15 = frame + 108u;
                        store<U32>(frame, 84, value15);
                        value18 = frame + 96u;
                        store<U32>(frame, 72, value18);
                        value19 = frame + 100u;
                        store<U32>(frame, 68, value19);
                        value3 = frame + 92u;
                        store<U32>(frame, 64, value3);
                        store<U32>(frame, 48, input);
                        store<U32>(frame, 44, value2);
                        store<U32>(frame, 56, value12);
                        store<U32>(frame, 52, value15);
                        store<U32>(frame, 40, value18);
                        store<U32>(frame, 36, value19);
                        store<U32>(frame, 32, value3);
                        store<U32>(frame, 24, (frame + 64u));
                        value3 = load<U8>(value1, 568);
                        if (value3) {
                            value1 = value1 + 576u;
                            value3 = value1 + (value3 * 40u);
                        repeat17:;
                            store<U32>(frame, 12, input);
                            store<U32>(frame, 4, input);
                            store<U32>(frame, 8, (frame + 64u));
                            store<U32>(frame, 0, (frame + 24u));
                            value12 = load<U8>(value1, 32);
                            if (value12 == 255u) goto done5;
                            store<U32>(frame, 112, frame);
                            store<U64>(frame, 120, value31);
                            word0 = frame + 112u;
                            word1 = value1;
                            word2 = load<U32>(((frame + 120u) + (value12 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                            value1 = value1 + 40u;
                            word0 = value1;
                            if (word0 != value3) goto repeat17;
                        }
                        if ((value9 | U32(!value8))) goto done18;
                        value1 = load<U32>(value2, 0);
                        value2 = load<U32>(value1, 0);
                        word0 = value2;
                        if (!word0) goto done18;
                        value3 = load<U32>(value1, 8);
                        value1 = value3 ? value3 : (value1 + 16u);
                        value2 = value1 + (value2 * 272u);
                        do {
                            store<U32>(frame, 20, input);
                            store<U32>(frame, 8, input);
                            value3 = frame + 32u;
                            store<U32>(frame, 16, value3);
                            store<U32>(frame, 12, value3);
                            store<U32>(frame, 4, (frame + 24u));
                            store<U32>(frame, 0, (frame + 92u));
                            value3 = load<U8>(value1, 264);
                            word0 = value3;
                            if (word0 == 255u) goto done5;
                            store<U32>(frame, 112, frame);
                            store<U64>(frame, 120, value30);
                            word0 = frame + 112u;
                            word1 = value1;
                            word2 = load<U32>(((frame + 120u) + (value3 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                            value1 = value1 + 272u;
                            word0 = value1;
                        } while (word0 != value2);
                    done18:;
                        value1 = load<U32>(value10, 0);
                    }
                    value2 = value1;
                    ++value4;
                    word0 = value4;
                } while (word0 < value1);
                value8 = load<U32>(value10, 4);
                word0 = value1;
                goto done11;
            }
            word0 = 0u;
        done11:;
            value2 = word0;
            ++value5;
            word0 = value5;
        } while (word0 < value8);
    done8:;
        value10 = value10 + 24u;
        word0 = value10;
    } while (word0 != value13);
    value4 = load<U32>(input, 120);
branch6:;
    value13 = value7 * value14;
    value20 = F32((value11 * value16));
    if (!value4) goto done20;
    value1 = load<U32>(input, 116);
    word0 = value1;
    if (!word0) goto done20;
    value5 = 0u;
    value3 = value1;
    do {
        value10 = value5 + 1u;
        value2 = 0u;
        value11 = 1u;
        value9 = 0u;
        if (value3) {
            do {
                value8 = value3 * value5;
                value12 = value8 + value9;
                if (load<U8>((value17 + value12), 0u)) {
                    value4 = U32(value3 > value11) ? value3 : value11;
                    value7 = value4 - 1u;
                    value1 = value9;
                    do {
                        value2 = value1;
                        value1 = value2 + 1u;
                        word1 = value1;
                        if (value3 <= word1) {
                            value2 = value7;
                            value1 = value4;
                            goto done26;
                        }
                    } while (load<U8>((value17 + (value1 + value8)), 0u));
                done26:;
                    value8 = value5;
                    value16 = load<U32>(input, 120);
                    if (value10 >= value16) goto done28;
                    value8 = value16 - 1u;
                    value4 = value10;
                    value7 = value5;
                    if (value2 < value9) goto done28;
                    do {
                        value14 = value7;
                        value7 = value4;
                        value15 = value7 * value3;
                        value4 = value9;
                        do {
                            if (!(load<U8>((value17 + (value4 + value15)), 0u))) goto branch32;
                            ++value4;
                            word1 = value4;
                        } while (value2 >= word1);
                        goto done30;
                    branch32:;
                        value8 = value14;
                        goto done28;
                    done30:;
                        value4 = value7 + 1u;
                        word0 = value4;
                    } while (word0 != value16);
                done28:;
                    if (value5 > value8) goto done33;
                    if (value2 < value9) goto done33;
                    ++value2;
                    value7 = U32(U32(U32(value2 < value11) ? value11 : value2) - value9);
                    value2 = 0u;
                    value4 = value5;
                    do {
                        word0 = fillmemory((value17 + (value12 + (value2 * value3))), 0u, value7);
                        ++value2;
                        ++value4;
                        word0 = value4;
                    } while (word0 <= value8);
                done33:;
                    value2 = load<U32>(input, 128);
                    value21 = F32((value2 * (value8 + 1u)));
                    value26 = F64(value21);
                    word0 = value1;
                    value1 = load<U32>(input, 124);
                    value24 = F32((word0 * value1));
                    value27 = F64(value24);
                    value22 = F32((value2 * value5));
                    value28 = F64(value22);
                    value23 = F32((value1 * value9));
                    value29 = F64(value23);
                    value1 = load<U32>(input, 252);
                    word0 = value1;
                    value3 = load<U32>(input, 248);
                    value4 = value3 + 1u;
                    word1 = value4;
                    if (word0 >= word1) {
                        value2 = load<U32>(input, 256);
                        goto done35;
                    }
                    value2 = value1 ? (value1 << 1) : 1u;
                    do {
                        value1 = value2;
                        value2 = value1 << 1;
                    } while (value1 < value4);
                    value7 = load<U32>(input, 256);
                    value2 = allocblock((value1 * 296u));
                    value8 = copymemory(value2, value7, (value3 * 296u));
                    freeblock(value7);
                    store<U32>(input, 256, value8);
                    store<U32>(input, 252, value1);
                done35:;
                    value1 = value2 + (value3 * 296u);
                    store<U64>(value1, 272, 0ull);
                    store<U64>(value1, 280, 0ull);
                    store<U8>(value1, 264, 0u);
                    store<F64>(value1, 24, value26);
                    store<F64>(value1, 16, value27);
                    store<F64>(value1, 8, value28);
                    store<F64>(value1, 0, value29);
                    store<F32>(value1, 272, value23);
                    store<F32>(value1, 276, value22);
                    store<U8>(value1, 288, 0u);
                    store<F32>(value1, 280, (value24 - value23));
                    store<F32>(value1, 284, (value21 - value22));
                    store<U32>(input, 248, value4);
                    value1 = load<U32>(input, 116);
                }
                ++value11;
                value3 = value1;
                ++value9;
                word0 = value9;
            } while (word0 < value1);
            value4 = load<U32>(input, 120);
            word0 = value1;
            goto done22;
        }
        word0 = 0u;
    done22:;
        value3 = word0;
        value5 = value10;
        word0 = value5;
    } while (word0 < value4);
done20:;
    value22 = F32(value13);
    value23 = value20 + 1000.0f;
    value26 = F64(value23);
    value1 = load<U32>(input, 252);
    word0 = value1;
    value3 = load<U32>(input, 248);
    value4 = value3 + 1u;
    word1 = value4;
    if (word0 >= word1) {
        value2 = load<U32>(input, 256);
        goto done38;
    }
    value2 = value1 ? (value1 << 1) : 1u;
    do {
        value1 = value2;
        value2 = value1 << 1;
    } while (value1 < value4);
    value5 = load<U32>(input, 256);
    value2 = allocblock((value1 * 296u));
    copydest = copymemory(value2, value5, (value3 * 296u));
    freeblock(value5);
    store<U32>(input, 256, copydest);
    store<U32>(input, 252, value1);
done38:;
    value1 = value2 + (value3 * 296u);
    store<U64>((value1 + 280u), 0u, 0ull);
    store<U8>(value1, 264, 0u);
    store<U64>(value1, 24, 0ull);
    store<F64>(value1, 16, value26);
    store<U64>(value1, 8, 13875379345695965184ull);
    store<U64>(value1, 0, 13875379345695965184ull);
    store<U64>(value1, 272, 14157628381888905216ull);
    store<U8>(value1, 288, 0u);
    value24 = value23 + 1000.0f;
    store<F32>(value1, 280, value24);
    store<U32>(value1, 284, 1148846080u);
    store<U32>(input, 248, value4);
    value21 = value22 + 1000.0f;
    value27 = F64(value21);
    value28 = F64(value22);
    value1 = load<U32>(input, 252);
    word0 = value1;
    value5 = value3 + 2u;
    word1 = value5;
    if (word0 >= word1) {
        value2 = load<U32>(input, 256);
        goto done41;
    }
    value2 = value1 ? (value1 << 1) : 1u;
    do {
        value1 = value2;
        value2 = value1 << 1;
    } while (value1 < value5);
    value7 = load<U32>(input, 256);
    value2 = allocblock((value1 * 296u));
    value9 = copymemory(value2, value7, (value4 * 296u));
    freeblock(value7);
    store<U32>(input, 256, value9);
    store<U32>(input, 252, value1);
done41:;
    value1 = value2 + (value4 * 296u);
    store<U64>(value1, 272, 0ull);
    store<U64>(value1, 280, 0ull);
    store<U8>(value1, 264, 0u);
    store<F64>(value1, 24, value27);
    store<F64>(value1, 16, value26);
    store<F64>(value1, 8, value28);
    store<U64>(value1, 0, 13875379345695965184ull);
    store<F32>(value1, 276, value22);
    store<U32>(value1, 272, 3296329728u);
    store<U8>(value1, 288, 0u);
    store<F32>(value1, 280, value24);
    store<F32>(value1, 284, (value21 - value22));
    store<U32>(input, 248, value5);
    value1 = load<U32>(input, 252);
    word0 = value1;
    value4 = value3 + 3u;
    word1 = value4;
    if (word0 >= word1) {
        value2 = load<U32>(input, 256);
        goto done44;
    }
    value2 = value1 ? (value1 << 1) : 1u;
    do {
        value1 = value2;
        value2 = value1 << 1;
    } while (value1 < value4);
    value7 = load<U32>(input, 256);
    value2 = allocblock((value1 * 296u));
    value9 = copymemory(value2, value7, (value5 * 296u));
    freeblock(value7);
    store<U32>(input, 256, value9);
    store<U32>(input, 252, value1);
done44:;
    value1 = value2 + (value5 * 296u);
    store<U64>((value1 + 280u), 0u, 0ull);
    store<U8>(value1, 264, 0u);
    store<F64>(value1, 24, value27);
    store<U64>(value1, 16, 0ull);
    store<U64>(value1, 8, 13875379345695965184ull);
    store<U64>(value1, 0, 13875379345695965184ull);
    store<U64>(value1, 272, 14157628381888905216ull);
    store<U8>(value1, 288, 0u);
    value21 = value21 + 1000.0f;
    store<F32>(value1, 284, value21);
    store<U32>(value1, 280, 1148846080u);
    store<U32>(input, 248, value4);
    value1 = load<U32>(input, 252);
    word0 = value1;
    value14 = value3 + 4u;
    if (word0 >= value14) {
        value2 = load<U32>(input, 256);
        goto done47;
    }
    value2 = value1 ? (value1 << 1) : 1u;
    do {
        value1 = value2;
        value2 = value1 << 1;
    } while (value1 < value14);
    value3 = load<U32>(input, 256);
    value2 = allocblock((value1 * 296u));
    value5 = copymemory(value2, value3, (value4 * 296u));
    freeblock(value3);
    store<U32>(input, 256, value5);
    store<U32>(input, 252, value1);
done47:;
    value1 = value2 + (value4 * 296u);
    store<U64>(value1, 272, 0ull);
    store<U64>(value1, 280, 0ull);
    store<U8>(value1, 264, 0u);
    store<F64>(value1, 24, value27);
    store<F64>(value1, 16, value26);
    store<U64>(value1, 8, 13875379345695965184ull);
    store<F64>(value1, 0, F64(value20));
    store<F32>(value1, 272, value20);
    store<U32>(value1, 276, 3296329728u);
    store<U8>(value1, 288, 0u);
    store<F32>(value1, 280, (value23 - value20));
    store<F32>(value1, 284, value21);
    store<U32>(input, 276, 0u);
    store<U32>(input, 264, 0u);
    store<U64>(input, 296, 0ull);
    store<U32>(input, 248, value14);
    value16 = load<U32>(input, 256);
    store<U32>(input, 260, value16);
    value23 = F32(load<U32>(input, 124)) * 0.5f;
    value23 = U32(value23 > 0.0f) ? (1.0f / value23) : 1.0f;
    store<F32>(input, 308, value23);
    value21 = F32(load<U32>(input, 128)) * 0.5f;
    value21 = U32(value21 > 0.0f) ? value21 : 1.0f;
    store<F32>(input, 304, value21);
    value21 = 1.0f / value21;
    store<F32>(input, 312, value21);
    value1 = 1u;
    word0 = input;
    word1 = 1u;
    value20 = value23 * value20;
    if (!U32(value20 > 1.0f)) goto done50;
    word1 = 32768u;
    if (value20 >= 32768.0f) goto done50;
    roundedup = __builtin_ceilf(value20);
    if (__builtin_fabsf(roundedup) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(roundedup);
        goto done50;
    }
    word1 = 2147483648u;
done50:;
    value2 = word1;
    store<U32>(word0, 288, word1);
    value20 = value21 * value22;
    if (!U32(value20 > 1.0f)) goto done52;
    value1 = 32768u;
    if (value20 >= 32768.0f) goto done52;
    roundedup2 = __builtin_ceilf(value20);
    if (__builtin_fabsf(roundedup2) < 2147483648.0f) {
        value1 = U32(__builtin_wasm_trunc_s_i32_f32(roundedup2));
        goto done52;
    }
    value1 = 2147483648u;
done52:;
    store<U32>(input, 292, value1);
    value7 = value1 * value2;
    if (value7 != 4294967295u) {
        value1 = load<U32>(input, 268);
        value3 = 0u;
        do {
            value4 = value3 + 1u;
            if (value1 > value3) {
                value8 = load<U32>(input, 272);
                goto done57;
            }
            value2 = value1 ? (value1 << 1) : 16u;
            do {
                value1 = value2;
                value2 = value1 << 1;
            } while (value1 <= value3);
            value2 = load<U32>(input, 272);
            value8 = allocblock((value1 << 2));
            value5 = copymemory(value8, value2, (value3 << 2));
            freeblock(value2);
            store<U32>(input, 272, value5);
            store<U32>(input, 268, value1);
        done57:;
            store<U32>((value8 + (value3 << 2)), 0u, 0u);
            store<U32>(input, 264, value4);
            value2 = U32(value3 == value7);
            value3 = value4;
        } while (!value2);
        word0 = fillmemory(value8, 0u, (value3 << 2));
        goto done54;
    }
    value8 = load<U32>(input, 272);
done54:;
    if (value14) {
        value4 = load<U32>(input, 272);
        value22 = load<F32>(input, 312);
        value23 = load<F32>(input, 300);
        value21 = load<F32>(input, 308);
        value24 = load<F32>(input, 296);
        value11 = 0u;
        do {
            word0 = 0u;
            value1 = value16 + (value11 * 296u);
            value25 = load<F32>(value1, 272);
            value20 = (value25 - value24) * value21;
            if (!U32(value20 > 0.0f)) goto done62;
            value2 = load<U32>(input, 288);
            word0 = value2;
            if (F32(S32(word0)) <= value20) {
                word0 = value2 - 1u;
                goto done62;
            }
            if (__builtin_fabsf(value20) < 2147483648.0f) {
                word0 = __builtin_wasm_trunc_s_i32_f32(value20);
                goto done62;
            }
            word0 = 2147483648u;
        done62:;
            value5 = word0;
            value2 = 0u;
            word0 = 0u;
            value20 = value21 * ((value25 + load<F32>(value1, 280)) - value24);
            if (!U32(value20 > 0.0f)) goto done65;
            value3 = load<U32>(input, 288);
            word0 = value3;
            if (F32(S32(word0)) <= value20) {
                word0 = value3 - 1u;
                goto done65;
            }
            if (__builtin_fabsf(value20) < 2147483648.0f) {
                word0 = __builtin_wasm_trunc_s_i32_f32(value20);
                goto done65;
            }
            word0 = 2147483648u;
        done65:;
            value10 = word0;
            value25 = load<F32>(value1, 276);
            value20 = (value25 - value23) * value22;
            if (!U32(value20 > 0.0f)) goto done68;
            value2 = load<U32>(input, 292);
            word0 = value2;
            if (F32(S32(word0)) <= value20) {
                --value2;
                goto done68;
            }
            if (__builtin_fabsf(value20) < 2147483648.0f) {
                value2 = U32(__builtin_wasm_trunc_s_i32_f32(value20));
                goto done68;
            }
            value2 = 2147483648u;
        done68:;
            word0 = 0u;
            value20 = value22 * ((value25 + load<F32>(value1, 284)) - value23);
            if (!U32(value20 > 0.0f)) goto done72;
            value1 = load<U32>(input, 292);
            word0 = value1;
            if (F32(S32(word0)) <= value20) {
                word0 = value1 - 1u;
                goto done72;
            }
            if (__builtin_fabsf(value20) < 2147483648.0f) {
                word0 = __builtin_wasm_trunc_s_i32_f32(value20);
                goto done72;
            }
            word0 = 2147483648u;
        done72:;
            value9 = word0;
            if (S32(word0) < S32(value2)) goto done71;
            if (S32(value5) > S32(value10)) goto done71;
            value3 = value5 + 1u;
            value13 = ((value10 - value5) + 1u) & 1u;
            do {
                value1 = value5;
                if (value13) {
                    value1 = value4 + (((load<U32>(input, 288) * value2) + value3) << 2);
                    store<U32>(value1, 0, (load<U32>(value1, 0) + 1u));
                    value1 = value3;
                }
                if (value5 != value10) {
                    do {
                        value12 = value1 + 1u;
                        value15 = value4 + ((value12 + (load<U32>(input, 288) * value2)) << 2);
                        store<U32>(value15, 0, (load<U32>(value15, 0) + 1u));
                        value1 = value1 + 2u;
                        value15 = value4 + ((value1 + (load<U32>(input, 288) * value2)) << 2);
                        store<U32>(value15, 0, (load<U32>(value15, 0) + 1u));
                    } while (value10 != value12);
                }
                value1 = U32(value2 == value9);
                ++value2;
            } while (!value1);
        done71:;
            ++value11;
            word0 = value11;
        } while (word0 != value14);
    }
    if (!value7) goto done79;
    value3 = value7 & 3u;
    value2 = load<U32>(value8, 0);
    value4 = 0u;
    if ((value7 - 1u) < 3u) {
        value1 = 0u;
        goto done80;
    }
    value9 = value7 & 4294967292u;
    value1 = 0u;
    do {
        value5 = value1 << 2;
        value10 = value8 + (value5 | 4u);
        value2 = load<U32>(value10, 0) + value2;
        store<U32>(value10, 0, value2);
        value10 = value8 + (value5 | 8u);
        value2 = load<U32>(value10, 0) + value2;
        store<U32>(value10, 0, value2);
        value5 = value8 + (value5 | 12u);
        value2 = load<U32>(value5, 0) + value2;
        store<U32>(value5, 0, value2);
        value1 = value1 + 4u;
        value5 = value8 + (value1 << 2);
        value2 = load<U32>(value5, 0) + value2;
        store<U32>(value5, 0, value2);
    } while (value1 != value9);
done80:;
    if (!value3) goto done79;
    do {
        ++value1;
        value5 = value8 + (value1 << 2);
        value2 = load<U32>(value5, 0) + value2;
        store<U32>(value5, 0, value2);
        ++value4;
        word0 = value4;
    } while (word0 != value3);
done79:;
    value5 = load<U32>((value8 + (value7 << 2)), 0u);
    if (value5) {
        value3 = load<U32>(input, 276);
        word1 = value3;
        if (value5 > word1) {
            value1 = load<U32>(input, 280);
            do {
                value4 = value3 + 1u;
                if (value1 > value3) {
                    value2 = load<U32>(input, 284);
                    goto done88;
                }
                value2 = value1 ? (value1 << 1) : 16u;
                do {
                    value1 = value2;
                    value2 = value1 << 1;
                } while (value1 <= value3);
                value9 = load<U32>(input, 284);
                value2 = allocblock((value1 << 2));
                value8 = copymemory(value2, value9, (value3 << 2));
                freeblock(value9);
                store<U32>(input, 284, value8);
                store<U32>(input, 280, value1);
            done88:;
                store<U32>((value2 + (value3 << 2)), 0u, 0u);
                store<U32>(input, 276, value4);
                value3 = value4;
                word0 = value3;
            } while (word0 != value5);
            goto done84;
        }
        if (value3 <= value5) goto done84;
    }
    store<U32>(input, 276, value5);
done84:;
    value3 = 0u;
    if (!value7) goto done91;
    value1 = 0u;
    value4 = 0u;
    do {
        if (value1 <= value4) {
            value2 = value1 ? (value1 << 1) : 16u;
            do {
                value1 = value2;
                value2 = value1 << 1;
            } while (value1 <= value4);
            allocatedblock = allocblock((value1 << 2));
            value2 = copymemory(allocatedblock, value3, (value4 << 2));
            freeblock(value3);
            value3 = value2;
        }
        store<U32>((value3 + (value4 << 2)), 0u, 0u);
        value2 = value4 + 1u;
        value4 = value2;
        word0 = value4;
    } while (value2 != value7);
    value2 = load<U32>(input, 272);
    value8 = 0u;
    value1 = 0u;
    if ((value7 - 1u) >= 3u) {
        value5 = value7 & 4294967292u;
        do {
            value4 = value1 << 2;
            store<U32>((value3 + value4), 0u, (load<U32>((value2 + value4), 0u)));
            value9 = value4 | 4u;
            store<U32>((value3 + value9), 0u, (load<U32>((value2 + value9), 0u)));
            value9 = value4 | 8u;
            store<U32>((value3 + value9), 0u, (load<U32>((value2 + value9), 0u)));
            value4 = value4 | 12u;
            store<U32>((value3 + value4), 0u, (load<U32>((value2 + value4), 0u)));
            value1 = value1 + 4u;
            word0 = value1;
        } while (word0 != value5);
    }
    value4 = value7 & 3u;
    word0 = value4;
    if (!word0) goto done91;
    do {
        value5 = value1 << 2;
        store<U32>((value3 + value5), 0u, (load<U32>((value2 + value5), 0u)));
        ++value1;
        ++value8;
        word0 = value8;
    } while (word0 != value4);
done91:;
    if (value14) {
        value8 = load<U32>(input, 284);
        value22 = load<F32>(input, 312);
        value23 = load<F32>(input, 300);
        value21 = load<F32>(input, 308);
        value24 = load<F32>(input, 296);
        value4 = 0u;
        do {
            word0 = 0u;
            value1 = value16 + (value4 * 296u);
            value25 = load<F32>(value1, 272);
            value20 = (value25 - value24) * value21;
            if (!U32(value20 > 0.0f)) goto done100;
            value2 = load<U32>(input, 288);
            word0 = value2;
            if (F32(S32(word0)) <= value20) {
                word0 = value2 - 1u;
                goto done100;
            }
            if (__builtin_fabsf(value20) < 2147483648.0f) {
                word0 = __builtin_wasm_trunc_s_i32_f32(value20);
                goto done100;
            }
            word0 = 2147483648u;
        done100:;
            value11 = word0;
            value2 = 0u;
            word0 = 0u;
            value20 = value21 * ((value25 + load<F32>(value1, 280)) - value24);
            if (!U32(value20 > 0.0f)) goto done103;
            value5 = load<U32>(input, 288);
            word0 = value5;
            if (F32(S32(word0)) <= value20) {
                word0 = value5 - 1u;
                goto done103;
            }
            if (__builtin_fabsf(value20) < 2147483648.0f) {
                word0 = __builtin_wasm_trunc_s_i32_f32(value20);
                goto done103;
            }
            word0 = 2147483648u;
        done103:;
            value9 = word0;
            value25 = load<F32>(value1, 276);
            value20 = (value25 - value23) * value22;
            if (!U32(value20 > 0.0f)) goto done106;
            value2 = load<U32>(input, 292);
            word0 = value2;
            if (F32(S32(word0)) <= value20) {
                --value2;
                goto done106;
            }
            if (__builtin_fabsf(value20) < 2147483648.0f) {
                value2 = U32(__builtin_wasm_trunc_s_i32_f32(value20));
                goto done106;
            }
            value2 = 2147483648u;
        done106:;
            word0 = 0u;
            value20 = value22 * ((value25 + load<F32>(value1, 284)) - value23);
            if (!U32(value20 > 0.0f)) goto done110;
            value1 = load<U32>(input, 292);
            word0 = value1;
            if (F32(S32(word0)) <= value20) {
                word0 = value1 - 1u;
                goto done110;
            }
            if (__builtin_fabsf(value20) < 2147483648.0f) {
                word0 = __builtin_wasm_trunc_s_i32_f32(value20);
                goto done110;
            }
            word0 = 2147483648u;
        done110:;
            value5 = word0;
            if (S32(word0) < S32(value2)) goto done109;
            if (S32(value9) < S32(value11)) goto done109;
            value7 = value11 + 1u;
            value10 = ((value9 - value11) + 1u) & 1u;
            do {
                value1 = value11;
                if (value10) {
                    value1 = value3 + (((load<U32>(input, 288) * value2) + value11) << 2);
                    word0 = value1;
                    value1 = load<U32>(value1, 0);
                    store<U32>(word0, 0, (value1 + 1u));
                    store<U32>((value8 + (value1 << 2)), 0u, value4);
                    value1 = value7;
                }
                if (value9 != value11) {
                    do {
                        value13 = value3 + (((load<U32>(input, 288) * value2) + value1) << 2);
                        word0 = value13;
                        value13 = load<U32>(value13, 0);
                        store<U32>(word0, 0, (value13 + 1u));
                        store<U32>((value8 + (value13 << 2)), 0u, value4);
                        value13 = value1 + 1u;
                        value12 = value3 + ((value13 + (load<U32>(input, 288) * value2)) << 2);
                        word0 = value12;
                        value12 = load<U32>(value12, 0);
                        store<U32>(word0, 0, (value12 + 1u));
                        store<U32>((value8 + (value12 << 2)), 0u, value4);
                        value1 = value1 + 2u;
                    } while (value9 != value13);
                }
                value1 = U32(value2 == value5);
                ++value2;
            } while (!value1);
        done109:;
            ++value4;
            word0 = value4;
        } while (word0 != value14);
    }
    freeblock(value3);
    freeblock(value17);
    word0 = load<U32>(input, 120);
    value20 = F32((word0 * load<U32>(input, 128)));
    word0 = load<U32>(input, 116);
    value22 = F32((word0 * load<U32>(input, 124)));
    value2 = load<U32>(input, 336);
    value4 = load<U32>(value2, 24);
    word0 = value4;
    if (word0 != 4294967295u) {
        store<U32>((load<U32>(input, 360) + (value4 * 12u)), 0u, 0u);
        value1 = load<U32>(input, 368);
        word0 = value1;
        value5 = load<U32>(input, 364);
        value7 = value5 + 1u;
        if (word0 >= value7) {
            value3 = load<U32>(input, 372);
            goto done118;
        }
        value3 = value1 ? (value1 << 1) : 16u;
        do {
            value1 = value3;
            value3 = value1 << 1;
        } while (value1 < value7);
        value9 = load<U32>(input, 372);
        value3 = allocblock((value1 << 2));
        value8 = copymemory(value3, value9, (value5 << 2));
        freeblock(value9);
        store<U32>(input, 372, value8);
        store<U32>(input, 368, value1);
    done118:;
        store<U32>((value3 + (value5 << 2)), 0u, value4);
        store<U32>(input, 364, value7);
        store<U32>(value2, 24, 4294967295u);
    }
    word0 = value2;
    value2 = input + 328u;
    owners997(word0, value2);
    value1 = load<U32>(input, 336);
    store<U32>(value1, 24, 4294967295u);
    store<U64>(value1, 16, 18446744073709551615ull);
    store<F32>(value1, 12, value20);
    store<F32>(value1, 8, value22);
    store<U64>(value1, 0, 0ull);
    value3 = load<U32>(input, 316);
    if (value3) {
        value1 = load<U32>(input, 324);
        value3 = value1 + (value3 << 4);
        do {
            word0 = load<U32>(input, 336);
            word0 = owners2571(word0, value2, value1);
            value1 = value1 + 16u;
            word0 = value1;
        } while (word0 != value3);
    }
    word0 = load<U32>(input, 120);
    value20 = F32((word0 * load<U32>(input, 128)));
    word0 = load<U32>(input, 116);
    value22 = F32((word0 * load<U32>(input, 124)));
    value2 = load<U32>(input, 408);
    value4 = load<U32>(value2, 24);
    word0 = value4;
    if (word0 != 4294967295u) {
        store<U32>((load<U32>(input, 432) + (value4 * 12u)), 0u, 0u);
        value1 = load<U32>(input, 440);
        word0 = value1;
        value5 = load<U32>(input, 436);
        value7 = value5 + 1u;
        if (word0 >= value7) {
            value3 = load<U32>(input, 444);
            goto done124;
        }
        value3 = value1 ? (value1 << 1) : 16u;
        do {
            value1 = value3;
            value3 = value1 << 1;
        } while (value1 < value7);
        value9 = load<U32>(input, 444);
        value3 = allocblock((value1 << 2));
        value8 = copymemory(value3, value9, (value5 << 2));
        freeblock(value9);
        store<U32>(input, 444, value8);
        store<U32>(input, 440, value1);
    done124:;
        store<U32>((value3 + (value5 << 2)), 0u, value4);
        store<U32>(input, 436, value7);
        store<U32>(value2, 24, 4294967295u);
    }
    word0 = value2;
    value2 = input + 400u;
    owners998(word0, value2);
    value1 = load<U32>(input, 408);
    store<U32>(value1, 24, 4294967295u);
    store<U64>(value1, 16, 18446744073709551615ull);
    store<F32>(value1, 12, value20);
    store<F32>(value1, 8, value22);
    store<U64>(value1, 0, 0ull);
    value3 = load<U32>(input, 388);
    if (value3) {
        value1 = load<U32>(input, 396);
        value3 = value1 + (value3 * 44u);
        do {
            word0 = load<U32>(input, 408);
            word0 = owners2570(word0, value2, value1);
            value1 = value1 + 44u;
            word0 = value1;
        } while (word0 != value3);
    }
    clientmem::popframe(frame, 128);
    return;
done5:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1629
void indirect1629() {
    U32 frame = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0;
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    U32 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0;
    U32 value24 = 0, value25 = 0, value26 = 0, value27 = 0, word0, word1;
    U32 word2, word3, word4;
    F64 value28 = 0, value29 = 0, value30 = 0, value31 = 0, value32 = 0, value33 = 0;
    F64 decimal0, decimal1, decimal2, decimal3;
    U64 value34 = 0, value35 = 0, value36 = 0;
    F32 value37 = 0, value38 = 0, real1, real0;
    frame = clientmem::pushframe(496);
    store<U64>(5634052u, 0, 0ull);
    store<U32>(5634060u, 0, 0u);
    strings788(387097u, (frame + 24u), (frame + 336u));
    value1 = load<U32>(frame, 24);
    if (!value1) goto branch3;
    value2 = load<U32>(frame, 336);
    store<U32>(frame, 304, 0u);
    store<U32>(frame, 296, 0u);
    store<U64>(frame, 288, 0ull);
    value3 = frame + 304u;
    store<U32>(frame, 24, value3);
    value4 = frame + 24u;
    recordwriters1625(value4, value1, value2, (frame + 288u));
    store<U8>(frame, 344, 0u);
    store<U32>(frame, 340, 5u);
    store<U32>(frame, 336, 375653u);
    store<U32>(frame, 328, value3);
    store<U8>(frame, 324, 0u);
    value1 = frame + 324u;
    store<U32>(frame, 36, value1);
    value2 = frame + 328u;
    store<U32>(frame, 32, value2);
    store<U32>(frame, 28, value1);
    store<U32>(frame, 24, value2);
    store<U32>(frame, 464, value4);
    word0 = frame + 464u;
    word1 = frame + 336u;
    value35 = load<U64>(4556768u, 0);
    value20 = U32(value35);
    word2 = value20;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    word0 = load<U32>(frame, 328);
    value1 = load<U32>(word0, 8);
    value17 = load<U32>(value1, 0);
    word0 = value17;
    value22 = load<U32>(value1, 4);
    word1 = value22;
    if (word0 == word1) goto done2;
    value18 = load<U32>(4557352u, 0);
    value23 = frame + 36u;
    value24 = load<U32>(4557344u, 0);
    value21 = load<U32>(4432240u, 0);
    value25 = frame + 160u;
    value12 = frame + 32u;
    value36 = load<U64>(4519608u, 0);
    value34 = load<U64>(4519560u, 0);
repeat5:;
    store<U8>(frame, 344, 0u);
    store<U32>(frame, 340, 2u);
    store<U32>(frame, 336, 399539u);
    indirect801((frame + 24u), value17, (frame + 336u));
    if (!(load<U8>(frame, 32))) goto branch8;
    value6 = load<U32>(5634052u, 0);
    word0 = value6;
    value10 = load<U32>(frame, 24);
    word1 = value10;
    if (word0 > word1) goto done6;
    value8 = value10 + 1u;
    if (!value8) goto branch9;
    if (value6 >= value8) goto done7;
repeat10:;
    value7 = value6 + 1u;
    value1 = load<U32>(5634056u, 0);
    word1 = value1;
    if (value6 < word1) {
        value11 = load<U32>(5634060u, 0);
        goto done11;
    }
    value3 = value1 ? (value1 << 1) : 1u;
    do {
        value4 = value3;
        value3 = value4 << 1;
    } while (value4 <= value6);
    value13 = 0u;
    value15 = load<U32>(5634060u, 0);
    value11 = allocblock((value4 * 920u));
    if (!value6) goto branch14;
repeat15:;
    value1 = value13 * 920u;
    value9 = value11 + value1;
    store<U8>(value9, 912, 0u);
    store<U8>(value9, 0, 0u);
    value5 = value1 + value15;
    word0 = value5;
    if (!load<U8>(word0, 912)) goto done16;
    store<U32>(value9, 8, 0u);
    store<U64>(value9, 0, 0ull);
    value1 = load<U32>(value5, 8);
    if (value1) {
        store<U32>(value9, 0, load<U32>(value5, 0));
        value2 = load<U32>(value5, 4);
        store<U32>(value9, 8, value1);
        store<U32>(value9, 4, value2);
        store<U32>(value5, 8, 0u);
        store<U64>(value5, 0, 0ull);
        goto done17;
    }
    if (!load<U32>(value5, 0)) {
        value1 = 0u;
        word0 = 0u;
        goto done19;
    }
    value2 = value5 + 16u;
    value16 = value9 + 16u;
    value3 = 0u;
    do {
        value1 = value3 * 272u;
        word0 = copymemory((value16 + value1), (value1 + value2), 272u);
        ++value3;
        word0 = value3;
        value1 = load<U32>(value5, 0);
        word1 = value1;
    } while (word0 < word1);
    word0 = load<U32>(value5, 8);
done19:;
    value2 = word0;
    store<U32>(value9, 0, value1);
    freeblock(value2);
    store<U64>(value5, 0, 0ull);
    store<U32>(value5, 8, 0u);
done17:;
    store<U32>(value9, 560, load<U32>(value5, 560));
    value1 = U32(load<U8>(value5, 564));
    store<U8>(value9, 568, 0u);
    store<U8>(value9, 564, value1);
    value2 = value5 + 576u;
    word0 = value9;
    value1 = load<U8>(value5, 568);
    if (value1) {
        value16 = value2 + (value1 * 40u);
        value3 = value9 + 576u;
        value1 = value2;
        do {
            store<U8>(value3, 32, 255u);
            store<U8>(value3, 0, 0u);
            value14 = load<U8>(value1, 32);
            word1 = value14;
            if (word1 != 255u) {
                store<U64>(frame, 24, value36);
                word1 = frame + 336u;
                word2 = value3;
                word3 = value1;
                word4 = load<U32>(((frame + 24u) + (value14 << 2)), 0u);
                reinterpret_cast<void(*)(U32, U32, U32)>(word4)(word1, word2, word3);
                store<U8>(value3, 32, U32(load<U8>(value1, 32)));
            }
            value3 = value3 + 40u;
            value1 = value1 + 40u;
            word1 = value1;
        } while (word1 != value16);
        word1 = load<U8>(value5, 568);
        goto done22;
    }
    word1 = 0u;
done22:;
    store<U8>(word0, 568, word1);
    value1 = load<U8>(value5, 568);
    word0 = value1;
    if (!word0) goto done25;
    value3 = value2;
    if (value1 & 1u) {
        value3 = load<U8>(value2, 32);
        word0 = value3;
        if (word0 != 255u) {
            store<U64>(frame, 24, value34);
            word0 = frame + 336u;
            word1 = value2;
            word2 = load<U32>(((frame + 24u) + (value3 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value2, 32, 255u);
        value3 = value2 + 40u;
    }
    if (!((value1 - 1u) & 536870911u)) goto done25;
    value1 = value2 + (value1 * 40u);
    do {
        value16 = load<U8>(value3, 32);
        word0 = value16;
        if (word0 != 255u) {
            store<U64>(frame, 24, value34);
            word0 = frame + 336u;
            word1 = value3;
            word2 = load<U32>(((frame + 24u) + (value16 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 32, 255u);
        value16 = load<U8>(value3, 72);
        word0 = value16;
        if (word0 != 255u) {
            store<U64>(frame, 24, value34);
            word0 = frame + 336u;
            word1 = value3 + 40u;
            word2 = load<U32>(((frame + 24u) + (value16 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 72, 255u);
        value3 = value3 + 80u;
        word0 = value3;
    } while (word0 != value1);
done25:;
    store<U8>(value5, 568, 0u);
    store<U8>(value9, 904, 0u);
    store<U8>(value9, 896, 0u);
    if (load<U8>(value5, 904)) {
        store<U32>(value9, 896, load<U32>(value5, 896));
        store<U32>(value9, 900, load<U32>(value5, 900));
        store<U64>(value5, 896, 0ull);
        store<U8>(value9, 904, 1u);
    }
    store<U8>(value9, 912, 1u);
    if (!load<U8>(value5, 912)) goto done16;
    if (!load<U8>(value5, 904)) goto done32;
    value1 = load<U32>(value5, 900);
    word0 = value1;
    if (!word0) goto done32;
    value3 = load<U32>(value1, 4);
    store<U32>(value1, 4, (value3 - 1u));
    if (value3) goto done32;
    word0 = value1;
    word1 = load<U32>(value1, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(value1);
done32:;
    value1 = load<U8>(value5, 568);
    word0 = value1;
    if (!word0) goto done33;
    value3 = value2;
    if (value1 & 1u) {
        value3 = load<U8>(value2, 32);
        word0 = value3;
        if (word0 != 255u) {
            store<U64>(frame, 24, value34);
            word0 = frame + 336u;
            word1 = value2;
            word2 = load<U32>(((frame + 24u) + (value3 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value2, 32, 255u);
        value3 = value2 + 40u;
    }
    if (!((value1 - 1u) & 536870911u)) goto done33;
    value1 = value2 + (value1 * 40u);
    do {
        value2 = load<U8>(value3, 32);
        word0 = value2;
        if (word0 != 255u) {
            store<U64>(frame, 24, value34);
            word0 = frame + 336u;
            word1 = value3;
            word2 = load<U32>(((frame + 24u) + (value2 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 32, 255u);
        value2 = load<U8>(value3, 72);
        word0 = value2;
        if (word0 != 255u) {
            store<U64>(frame, 24, value34);
            word0 = frame + 336u;
            word1 = value3 + 40u;
            word2 = load<U32>(((frame + 24u) + (value2 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 72, 255u);
        value3 = value3 + 80u;
        word0 = value3;
    } while (word0 != value1);
done33:;
    store<U8>(value5, 568, 0u);
    freeblock(load<U32>(value5, 8));
    store<U64>(value5, 0, 0ull);
    store<U32>(value5, 8, 0u);
done16:;
    ++value13;
    word0 = value13;
    if (word0 < load<U32>(5634052u, 0)) goto repeat15;
branch14:;
    freeblock(value15);
    store<U32>(5634060u, 0, value11);
    store<U32>(5634056u, 0, value4);
done11:;
    value1 = value11 + (value6 * 920u);
    store<U8>(value1, 912, 0u);
    store<U8>(value1, 0, 0u);
    store<U32>(5634052u, 0, value7);
    value1 = U32(value6 == value10);
    value6 = value7;
    if (!value1) goto repeat10;
    goto done7;
branch9:;
    indirect2572();
    goto done6;
branch8:;
    browserhooks413();
    __builtin_trap();
done7:;
    if (value6 <= value8) goto done6;
    value3 = load<U32>(5634060u, 0);
    do {
        --value6;
        store<U32>(5634052u, 0, value6);
        value1 = value3 + (value6 * 920u);
        word0 = value1;
        if (load<U8>(word0, 912)) {
            if (!load<U8>(value1, 904)) goto done41;
            value2 = load<U32>(value1, 900);
            word0 = value2;
            if (!word0) goto done41;
            value3 = load<U32>(value2, 4);
            store<U32>(value2, 4, (value3 - 1u));
            if (value3) goto done41;
            word0 = value2;
            word1 = load<U32>(value2, 0);
            word1 = load<U32>(word1, 8);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            indirect419(value2);
        done41:;
            value4 = load<U8>(value1, 568);
            word0 = value4;
            if (!word0) goto done42;
            value2 = value1 + 576u;
            value3 = value2;
            word0 = value3;
            if (value4 & 1u) {
                value3 = load<U8>(value2, 32);
                word0 = value3;
                if (word0 != 255u) {
                    store<U64>(frame, 24, value34);
                    word0 = frame + 336u;
                    word1 = value2;
                    word2 = load<U32>(((frame + 24u) + (value3 << 2)), 0u);
                    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                }
                store<U8>(value2, 32, 255u);
                value3 = value2 + 40u;
            }
            if (!((value4 - 1u) & 536870911u)) goto done42;
            value2 = value2 + (value4 * 40u);
            do {
                value4 = load<U8>(value3, 32);
                word0 = value4;
                if (word0 != 255u) {
                    store<U64>(frame, 24, value34);
                    word0 = frame + 336u;
                    word1 = value3;
                    word2 = load<U32>(((frame + 24u) + (value4 << 2)), 0u);
                    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                }
                store<U8>(value3, 32, 255u);
                value4 = load<U8>(value3, 72);
                word0 = value4;
                if (word0 != 255u) {
                    store<U64>(frame, 24, value34);
                    word0 = frame + 336u;
                    word1 = value3 + 40u;
                    word2 = load<U32>(((frame + 24u) + (value4 << 2)), 0u);
                    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                }
                store<U8>(value3, 72, 255u);
                value3 = value3 + 80u;
                word0 = value3;
            } while (word0 != value2);
        done42:;
            store<U8>(value1, 568, 0u);
            freeblock(load<U32>(value1, 8));
            store<U64>(value1, 0, 0ull);
            store<U32>(value1, 8, 0u);
            value6 = load<U32>(5634052u, 0);
            value3 = load<U32>(5634060u, 0);
        }
    } while (value6 > value8);
done6:;
    value1 = load<U32>(5634060u, 0) + (value10 * 920u);
    word0 = value1;
    if (load<U8>(word0, 912)) {
        if (!load<U8>(value1, 904)) goto done49;
        value2 = load<U32>(value1, 900);
        word0 = value2;
        if (!word0) goto done49;
        value3 = load<U32>(value2, 4);
        store<U32>(value2, 4, (value3 - 1u));
        if (value3) goto done49;
        word0 = value2;
        word1 = load<U32>(value2, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        indirect419(value2);
    done49:;
        value4 = load<U8>(value1, 568);
        word0 = value4;
        if (!word0) goto done50;
        value2 = value1 + 576u;
        value3 = value2;
        word0 = value3;
        if (value4 & 1u) {
            value3 = load<U8>(value2, 32);
            word0 = value3;
            if (word0 != 255u) {
                store<U64>(frame, 24, value34);
                word0 = frame + 336u;
                word1 = value2;
                word2 = load<U32>(((frame + 24u) + (value3 << 2)), 0u);
                reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            }
            store<U8>(value2, 32, 255u);
            value3 = value2 + 40u;
        }
        if (!((value4 - 1u) & 536870911u)) goto done50;
        value2 = value2 + (value4 * 40u);
        do {
            value4 = load<U8>(value3, 32);
            word0 = value4;
            if (word0 != 255u) {
                store<U64>(frame, 24, value34);
                word0 = frame + 336u;
                word1 = value3;
                word2 = load<U32>(((frame + 24u) + (value4 << 2)), 0u);
                reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            }
            store<U8>(value3, 32, 255u);
            value4 = load<U8>(value3, 72);
            word0 = value4;
            if (word0 != 255u) {
                store<U64>(frame, 24, value34);
                word0 = frame + 336u;
                word1 = value3 + 40u;
                word2 = load<U32>(((frame + 24u) + (value4 << 2)), 0u);
                reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            }
            store<U8>(value3, 72, 255u);
            value3 = value3 + 80u;
            word0 = value3;
        } while (word0 != value2);
    done50:;
        store<U8>(value1, 568, 0u);
        freeblock(load<U32>(value1, 8));
    }
    value8 = fillmemory(value1, 0u, 912u);
    store<U8>(value8, 912, 1u);
    store<U8>(frame, 344, 0u);
    store<U32>(frame, 340, 10u);
    store<U32>(frame, 336, 388396u);
    value1 = frame + 24u;
    value2 = frame + 336u;
    indirect801(value1, value17, value2);
    word1 = load<U16>(frame, 24);
    word3 = load<U8>(frame, 32);
    store<U16>(value8, 560, (word3 ? word1 : 0u));
    store<U8>(frame, 344, 0u);
    store<U32>(frame, 340, 11u);
    store<U32>(frame, 336, 370727u);
    indirect801(value1, value17, value2);
    word1 = load<U16>(frame, 24);
    word3 = load<U8>(frame, 32);
    store<U16>(value8, 562, (word3 ? word1 : 0u));
    store<U8>(frame, 344, 0u);
    store<U32>(frame, 340, 5u);
    store<U32>(frame, 336, 397294u);
    store<U32>(frame, 328, value17);
    store<U8>(frame, 324, 0u);
    value3 = frame + 324u;
    store<U32>(frame, 36, value3);
    value4 = frame + 328u;
    store<U32>(frame, 32, value4);
    store<U32>(frame, 28, value3);
    store<U32>(frame, 24, value4);
    store<U32>(frame, 464, value1);
    word0 = frame + 464u;
    word1 = value2;
    word2 = value21;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(frame, 324)) goto done56;
    value1 = load<U32>(frame, 328);
    word0 = value1;
    if (!word0) goto done56;
    if (load<U32>(value1, 0) != 3u) goto done56;
    value1 = load<U32>(value1, 8);
    word0 = value1;
    if (!word0) goto done56;
    value3 = load<U32>(value1, 4);
    value2 = U32(load<U8>(value1, 11));
    store<U32>(value12, 0, 0u);
    store<U64>(frame, 24, 0ull);
    value4 = frame + 24u;
    reservetext(value4, U32(U32(U32(S32(S8(value2)) < 0) ? value3 : value2) + 6u));
    word0 = appendcstring(value4, 423552u);
    word1 = load<U32>(value1, 0);
    value2 = load<U8>(value1, 11);
    value3 = S32(S8(value2)) < 0;
    word2 = load<U32>(value1, 4);
    value3 = appendtextbytes(word0, (value3 ? word1 : value1), (value3 ? word2 : value2));
    word0 = load<U32>(value3, 0);
    word2 = S32(load<S8>(frame, 35)) < 0;
    value1 = word2 ? word0 : value3;
    strings788(value1, (frame + 336u), (frame + 464u));
    value4 = load<U32>(frame, 336);
    word0 = value4;
    if (!word0) goto done4;
    value7 = load<U32>(frame, 464) - value4;
    value2 = value8 + 896u;
    word0 = value2;
    if (load<U8>(word0, 8)) {
        value1 = load<U32>(value2, 4);
        word0 = value1;
        if (!word0) goto done58;
        value6 = load<U32>(value1, 4);
        store<U32>(value1, 4, (value6 - 1u));
        if (value6) goto done58;
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        indirect419(value1);
    done58:;
        store<U8>(value2, 8, 0u);
    }
    word0 = browserhooks507(value2, value4, value7);
    store<U8>(value2, 8, 1u);
    if (S32(load<S8>(frame, 35)) >= 0) goto done56;
    freeblock(load<U32>(value3, 0));
done56:;
    store<U8>(frame, 344, 0u);
    store<U32>(frame, 340, 10u);
    store<U32>(frame, 336, 375730u);
    store<U32>(frame, 328, value17);
    store<U8>(frame, 324, 0u);
    value1 = frame + 324u;
    store<U32>(frame, 36, value1);
    value2 = frame + 328u;
    store<U32>(frame, 32, value2);
    store<U32>(frame, 28, value1);
    store<U32>(frame, 24, value2);
    store<U32>(frame, 464, (frame + 24u));
    word0 = frame + 464u;
    word1 = frame + 336u;
    word2 = value20;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(frame, 324)) goto done59;
    value1 = load<U32>(frame, 328);
    word0 = value1;
    if (!word0) goto done59;
    if (load<U32>(value1, 0) != 4u) goto done59;
    value1 = load<U32>(value1, 8);
    word0 = value1;
    if (!word0) goto done59;
    value3 = load<U32>(value1, 0);
    word0 = value3;
    value4 = load<U32>(value1, 4);
    word1 = value4;
    if (word0 == word1) goto done59;
repeat60:;
    value1 = 0u;
    store<U8>(frame, 344, 0u);
    store<U32>(frame, 340, 4u);
    store<U32>(frame, 336, 395326u);
    store<U32>(frame, 328, value3);
    if (!value3) goto done61;
    store<U8>(frame, 324, 0u);
    value2 = frame + 324u;
    store<U32>(frame, 36, value2);
    value7 = frame + 328u;
    store<U32>(frame, 32, value7);
    store<U32>(frame, 28, value2);
    store<U32>(frame, 24, value7);
    store<U32>(frame, 464, (frame + 24u));
    word0 = frame + 464u;
    word1 = frame + 336u;
    word2 = value21;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(frame, 324)) goto done61;
    value2 = load<U32>(frame, 328);
    word0 = value2;
    if (!word0) goto done61;
    if (load<U32>(value2, 0) != 3u) goto done61;
    value1 = load<U32>(value2, 8);
done61:;
    word0 = load<U32>(value1, 4);
    value2 = load<U8>(value1, 11);
    word0 = U32(U32(S32(S8(value2)) < 0) ? word0 : value2) != 17u;
    if (word0) goto done62;
    if (comparetextbytes(value1, 392456u, 17u)) goto done62;
    store<U8>(frame, 344, 0u);
    store<U32>(frame, 340, 5u);
    store<U32>(frame, 336, 393970u);
    store<U32>(frame, 328, value3);
    if (!value3) goto done64;
    store<U8>(frame, 324, 0u);
    value1 = frame + 324u;
    store<U32>(frame, 36, value1);
    value2 = frame + 328u;
    store<U32>(frame, 32, value2);
    store<U32>(frame, 28, value1);
    store<U32>(frame, 24, value2);
    store<U32>(frame, 464, (frame + 24u));
    word0 = frame + 464u;
    word1 = frame + 336u;
    word2 = value24;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(frame, 324)) goto done64;
    value2 = load<U32>(frame, 328);
    word0 = value2;
    if (!word0) goto done64;
    value1 = 0u;
    switch (load<U32>(value2, 0)) {
        case 0: goto done63;
        case 1: goto done69;
        case 2: goto done68;
        case 3: goto done66;
        case 4: goto done65;
        case 5: goto done65;
        case 6: goto done67;
        default: goto done65;
    }
done69:;
    value1 = U32(U32(load<U8>(value2, 8)) != 0u);
    goto done63;
done68:;
    value1 = U32(load<F64>(value2, 8) != 0.0);
    goto done63;
done67:;
    value1 = U32(load<U64>(value2, 8) != 0ull);
    goto done63;
done66:;
    value1 = load<U32>(value2, 8);
    word0 = load<U32>(value1, 4);
    value1 = load<U8>(value1, 11);
    value1 = U32(U32(U32(S32(S8(value1)) < 0) ? word0 : value1) != 0u);
    goto done63;
done65:;
    value1 = 1u;
    goto done63;
done64:;
    value1 = 0u;
done63:;
    store<U8>(value8, 564, value1);
done62:;
    value3 = value3 + 16u;
    word0 = value3;
    if (word0 != value4) goto repeat60;
done59:;
    store<U64>(frame, 40, load<U64>(444532u, 0));
    store<U64>(value12, 0, load<U64>(444524u, 0));
    store<U64>(frame, 24, load<U64>(444516u, 0));
    store<U32>(frame, 324, value17);
    store<U8>(frame, 323, 0u);
    value1 = frame + 323u;
    store<U32>(frame, 348, value1);
    value2 = frame + 324u;
    store<U32>(frame, 344, value2);
    store<U32>(frame, 340, value1);
    store<U32>(frame, 336, value2);
    store<U32>(frame, 328, (frame + 336u));
    word0 = frame + 328u;
    word1 = frame + 24u;
    word2 = value20;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(frame, 323)) goto done71;
    if (!load<U32>(frame, 324)) goto done71;
    store<U8>(frame, 323, 0u);
    value1 = U32(load<U8>(frame, 44));
    value2 = frame + 323u;
    store<U32>(frame, 348, value2);
    value3 = frame + 324u;
    store<U32>(frame, 344, value3);
    store<U32>(frame, 340, value2);
    store<U32>(frame, 336, value3);
    if (value1 == 255u) goto done70;
    store<U32>(frame, 328, (frame + 336u));
    store<U64>(frame, 464, value35);
    word0 = frame + 328u;
    word1 = value23;
    word2 = load<U32>(((frame + 464u) + (value1 << 2)), 0u);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(frame, 323)) goto done71;
    value1 = load<U32>(frame, 324);
    word0 = value1;
    if (!word0) goto done71;
    if (load<U32>(value1, 0) != 4u) goto done71;
    value1 = load<U32>(value1, 8);
    word0 = value1;
    if (!word0) goto done71;
    value15 = load<U32>(value1, 0);
    word0 = value15;
    value26 = load<U32>(value1, 4);
    word1 = value26;
    if (word0 == word1) goto done71;
    value16 = value8 + 576u;
    value13 = value8 + 16u;
repeat72:;
    store<U8>(frame, 344, 0u);
    store<U32>(frame, 340, 1u);
    store<U32>(frame, 336, 365053u);
    store<U32>(frame, 328, value15);
    if (!value15) goto branch82;
    store<U8>(frame, 324, 0u);
    value1 = frame + 324u;
    store<U32>(frame, 36, value1);
    value2 = frame + 328u;
    store<U32>(frame, 32, value2);
    store<U32>(frame, 28, value1);
    store<U32>(frame, 24, value2);
    store<U32>(frame, 464, (frame + 24u));
    word0 = frame + 464u;
    word1 = frame + 336u;
    word2 = value18;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(frame, 324)) goto done84;
    value1 = load<U32>(frame, 328);
    word0 = value1;
    if (!word0) goto done84;
    value2 = load<U32>(value1, 0);
    word0 = value2;
    if ((word0 & 4294967291u) == 2u) {
        if (value2 != 6u) {
            value31 = load<F64>(value1, 8);
            goto done85;
        }
        store<U32>(value1, 0, 2u);
        value31 = F64(S64(load<U64>(value1, 8)));
        store<F64>(value1, 8, value31);
        goto done85;
    }
    if (value2 != 3u) goto done84;
    value1 = load<U32>(value1, 8);
    word0 = load<U32>(value1, 0);
    word2 = S32(load<S8>(value1, 11)) < 0;
    value31 = values460((word2 ? word0 : value1));
done85:;
    store<U8>(frame, 344, 0u);
    store<U32>(frame, 340, 1u);
    store<U32>(frame, 336, 364939u);
    goto done83;
done84:;
    store<U8>(frame, 344, 0u);
    store<U32>(frame, 340, 1u);
    store<U32>(frame, 336, 364939u);
    value31 = 0.0;
done83:;
    store<U32>(frame, 328, value15);
    store<U8>(frame, 324, 0u);
    value1 = frame + 324u;
    store<U32>(frame, 36, value1);
    value2 = frame + 328u;
    store<U32>(frame, 32, value2);
    store<U32>(frame, 28, value1);
    store<U32>(frame, 24, value2);
    store<U32>(frame, 464, (frame + 24u));
    word0 = frame + 464u;
    word1 = frame + 336u;
    word2 = value18;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(frame, 324)) goto done89;
    value1 = load<U32>(frame, 328);
    word0 = value1;
    if (!word0) goto done89;
    value2 = load<U32>(value1, 0);
    word0 = value2;
    if ((word0 & 4294967291u) == 2u) {
        if (value2 != 6u) {
            value28 = load<F64>(value1, 8);
            goto done90;
        }
        store<U32>(value1, 0, 2u);
        value28 = F64(S64(load<U64>(value1, 8)));
        store<F64>(value1, 8, value28);
        goto done90;
    }
    if (value2 != 3u) goto done89;
    value1 = load<U32>(value1, 8);
    word0 = load<U32>(value1, 0);
    word2 = S32(load<S8>(value1, 11)) < 0;
    value28 = values460((word2 ? word0 : value1));
done90:;
    store<U8>(frame, 344, 0u);
    store<U32>(frame, 340, 7u);
    store<U32>(frame, 336, 383566u);
    goto done88;
done89:;
    store<U8>(frame, 344, 0u);
    store<U32>(frame, 340, 7u);
    store<U32>(frame, 336, 383566u);
    value28 = 0.0;
done88:;
    store<U32>(frame, 328, value15);
    store<U8>(frame, 324, 0u);
    value1 = frame + 324u;
    store<U32>(frame, 36, value1);
    value2 = frame + 328u;
    store<U32>(frame, 32, value2);
    store<U32>(frame, 28, value1);
    store<U32>(frame, 24, value2);
    store<U32>(frame, 464, (frame + 24u));
    word0 = frame + 464u;
    word1 = frame + 336u;
    word2 = value20;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(frame, 324)) goto done93;
    value1 = load<U32>(frame, 328);
    word0 = value1;
    if (!word0) goto done93;
    if (load<U32>(value1, 0) != 4u) goto done93;
    value1 = load<U32>(value1, 8);
    word0 = value1;
    if (!word0) goto done93;
    value11 = 0u;
    value4 = load<U32>(value1, 0);
    word0 = value4;
    value6 = load<U32>(value1, 4);
    word1 = value6;
    if (word0 == word1) {
        value3 = 0u;
        value9 = 0u;
        store<U32>(frame, 24, 0u);
        goto done74;
    }
    value32 = value31 + 0.0;
    value9 = 0u;
    value3 = 0u;
    value5 = 0u;
    do {
        value7 = value5;
        store<U8>(frame, 344, 0u);
        store<U32>(frame, 340, 1u);
        store<U32>(frame, 336, 365053u);
        store<U32>(frame, 328, value4);
        if (value4) {
            store<U8>(frame, 324, 0u);
            value1 = frame + 324u;
            store<U32>(frame, 36, value1);
            value2 = frame + 328u;
            store<U32>(frame, 32, value2);
            store<U32>(frame, 28, value1);
            store<U32>(frame, 24, value2);
            store<U32>(frame, 464, (frame + 24u));
            word0 = frame + 464u;
            word1 = frame + 336u;
            word2 = value18;
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            if (load<U8>(frame, 324)) goto done100;
            value1 = load<U32>(frame, 328);
            word0 = value1;
            if (!word0) goto done100;
            value2 = load<U32>(value1, 0);
            word0 = value2;
            if ((word0 & 4294967291u) == 2u) {
                if (value2 != 6u) {
                    value30 = load<F64>(value1, 8);
                    goto done101;
                }
                store<U32>(value1, 0, 2u);
                value30 = F64(S64(load<U64>(value1, 8)));
                store<F64>(value1, 8, value30);
                goto done101;
            }
            if (value2 != 3u) goto done100;
            value1 = load<U32>(value1, 8);
            word0 = load<U32>(value1, 0);
            word2 = S32(load<S8>(value1, 11)) < 0;
            value30 = values460((word2 ? word0 : value1));
        done101:;
            store<U8>(frame, 472, 0u);
            store<U32>(frame, 468, 1u);
            store<U32>(frame, 464, 364939u);
            decimal0 = value31 + value30;
            goto done99;
        done100:;
            store<U8>(frame, 472, 0u);
            store<U32>(frame, 468, 1u);
            store<U32>(frame, 464, 364939u);
            decimal0 = value32;
        done99:;
            value29 = decimal0;
            store<U32>(frame, 324, value4);
            store<U8>(frame, 323, 0u);
            value1 = frame + 323u;
            store<U32>(frame, 36, value1);
            value2 = frame + 324u;
            store<U32>(frame, 32, value2);
            store<U32>(frame, 28, value1);
            store<U32>(frame, 24, value2);
            store<U32>(frame, 328, (frame + 24u));
            word0 = frame + 328u;
            word1 = frame + 464u;
            word2 = value18;
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            if (load<U8>(frame, 323)) goto done97;
            value1 = load<U32>(frame, 324);
            word0 = value1;
            if (!word0) goto done97;
            value2 = load<U32>(value1, 0);
            word0 = value2;
            if ((word0 & 4294967291u) == 2u) {
                if (value2 != 6u) {
                    value30 = load<F64>(value1, 8);
                    goto done96;
                }
                store<U32>(value1, 0, 2u);
                value30 = F64(S64(load<U64>(value1, 8)));
                store<F64>(value1, 8, value30);
                goto done96;
            }
            if (value2 != 3u) goto done97;
            value1 = load<U32>(value1, 8);
            word0 = load<U32>(value1, 0);
            word2 = S32(load<S8>(value1, 11)) < 0;
            value30 = values460((word2 ? word0 : value1));
            goto done96;
        }
        store<U8>(frame, 472, 0u);
        store<U32>(frame, 468, 1u);
        store<U32>(frame, 464, 364939u);
        value29 = value32;
    done97:;
        value30 = 0.0;
    done96:;
        value5 = value7 + 1u;
        word0 = value5;
        if (word0 > value3) {
            value1 = value3 ? (value3 << 1) : 8u;
            do {
                value3 = value1;
                value1 = value3 << 1;
            } while (value3 < value5);
            word0 = allocblock((value3 << 3));
            value1 = copymemory(word0, value9, (value7 << 3));
            freeblock(value9);
            value9 = value1;
        }
        value1 = value9 + (value7 << 3);
        store<F32>(value1, 4, (F32((value28 + value30))));
        store<F32>(value1, 0, F32(value29));
        value4 = value4 + 16u;
        word0 = value4;
    } while (word0 != value6);
    if (value5 >= 9u) goto done108;
    if (!value5) goto done76;
    value6 = 0u;
    value11 = 1u;
    value2 = 0u;
    value4 = 0u;
    do {
        value1 = value4;
        value4 = value1 + 1u;
        value10 = value9 + U32(U32(U32(value1 == value7) ? 0u : value4) << 3);
        value37 = load<F32>(value10, 0);
        value14 = value9 + (value1 << 3);
        real0 = value37 - load<F32>(value14, 0);
        value19 = value9 + ((urem((value1 + 2u), value5)) << 3);
        real1 = load<F32>(value19, 4);
        value38 = load<F32>(value10, 4);
        real0 = real0 * (real1 - value38);
        real1 = load<F32>(value19, 0) - value37;
        value37 = real0 - (real1 * (value38 - load<F32>(value14, 4)));
        if (value37 == 0.0f) goto done111;
        if (!value6) {
            value2 = U32(value37 > 0.0f);
            value6 = 1u;
            goto done111;
        }
        value6 = 1u;
        if (U32(value2 ^ U32(value37 > 0.0f)) & 1u) goto done110;
    done111:;
        value11 = U32(value4 < value5);
    } while (value1 != value7);
done110:;
    if (value11) goto done108;
    store<U32>(frame, 24, value5);
    if (!value7) {
        value1 = 0u;
        goto done78;
    }
    value2 = value5 & 1u;
    value4 = value5 & 4294967294u;
    value1 = 0u;
    do {
        value7 = value12 + (value1 << 4);
        value6 = value9 + (value1 << 3);
        store<F64>(value7, 0, F64(load<F32>(value6, 0)));
        store<F64>(value7, 8, F64(load<F32>(value6, 4)));
        value7 = value1 | 1u;
        value6 = value12 + (value7 << 4);
        value7 = value9 + (value7 << 3);
        store<F64>(value6, 0, F64(load<F32>(value7, 0)));
        store<F64>(value6, 8, F64(load<F32>(value7, 4)));
        value1 = value1 + 2u;
        word0 = value1;
    } while (word0 != value4);
    goto done79;
done108:;
    store<U32>(frame, 344, value9);
    store<U32>(frame, 340, value3);
    store<U32>(frame, 336, value5);
    store<U64>(value12, 0, 0ull);
    store<U64>(frame, 80, 0ull);
    store<U64>(frame, 24, 0ull);
    store<U32>(frame, 108, 0u);
    store<U64>(frame, 100, 0ull);
    store<U32>(frame, 88, 0u);
    store<U32>(frame, 36, 0u);
    value1 = (value5 * 3u) >> 1;
    value1 = U32(value1 > 1u) ? value1 : 1u;
    store<U32>(frame, 96, value1);
    store<U32>(frame, 92, value1);
    value4 = 16u;
    value2 = value5 << 1;
    if (value2) {
        do {
            value1 = value4;
            value4 = value1 << 1;
        } while (value1 < value2);
        value2 = allocblock((value1 << 2));
        freeblock(0u);
        store<U32>(frame, 32, value2);
        store<U32>(frame, 28, value1);
    }
    value2 = recordwriters2582((frame + 24u), (frame + 336u));
    word0 = value2;
    if (!word0) goto done117;
    value1 = load<U32>(value2, 28);
    word0 = value1;
    if (word0 == load<U32>(value2, 24)) goto done117;
    store<U8>(frame, 40, U32(S32(value5) > 80));
    if (S32(value5) >= 81) {
        value30 = load<F64>(value2, 16);
        value29 = value30;
        decimal0 = value29;
        value28 = load<F64>(value2, 8);
        value32 = value28;
        decimal0 = value32;
        do {
            value31 = load<F64>(value1, 16);
            value30 = U32(value30 < value31) ? value31 : value30;
            value33 = load<F64>(value1, 8);
            value28 = U32(value28 < value33) ? value33 : value28;
            value29 = U32(value29 > value31) ? value31 : value29;
            value32 = U32(value32 > value33) ? value33 : value32;
            value1 = load<U32>(value1, 28);
            word0 = value1;
        } while (word0 != value2);
        store<F64>(frame, 72, value30);
        store<F64>(frame, 64, value29);
        store<F64>(frame, 56, value28);
        store<F64>(frame, 48, value32);
        value29 = value30 - value29;
        value28 = value28 - value32;
        value28 = U32(value28 < value29) ? value29 : value28;
        store<F64>(frame, 80, (U32(value28 != 0.0) ? (32767.0 / value28) : 0.0));
    }
    owners1290((frame + 24u), value2);
    value2 = load<U32>(frame, 100);
    if (value2) {
        value1 = load<U32>(frame, 108);
        value2 = value1 + (value2 << 2);
        do {
            freeblock(load<U32>(value1, 0));
            value1 = value1 + 4u;
            word0 = value1;
        } while (word0 != value2);
    }
    store<U32>(frame, 100, 0u);
done117:;
    store<U64>(frame, 464, load<U64>(frame, 24));
    value19 = load<U32>(frame, 32);
    store<U32>(frame, 472, value19);
    value2 = load<U32>(frame, 108);
    value1 = load<U32>(frame, 100);
    if (value1) {
        value4 = value2 + (value1 << 2);
        value1 = value2;
        do {
            freeblock(load<U32>(value1, 0));
            value1 = value1 + 4u;
            word0 = value1;
        } while (word0 != value4);
    }
    freeblock(value2);
    freeblock(0u);
    owners2580((frame + 24u), (frame + 336u), (frame + 464u));
    value2 = load<U32>(frame, 32);
    value1 = load<U32>(frame, 24);
    if (value1) {
        value27 = value2 + (value1 * 264u);
        value11 = load<U32>(value8, 0);
        value4 = value2;
        do {
            word0 = load<U32>(value8, 4);
            value6 = load<U32>(value8, 8);
            value1 = value6 ? word0 : 2u;
            word0 = value1;
            value7 = value11 + 1u;
            word1 = value7;
            if (word0 < word1) {
                do {
                    value10 = value1;
                    value1 = value10 << 1;
                    word0 = value1;
                } while (word0 < value7);
                value14 = value6 ? value6 : value13;
                value6 = allocblock((value10 * 544u));
                value10 = copymemory(value6, value14, (value11 * 272u));
                if (value13 != value14) {
                    freeblock(value14);
                }
                store<U32>(value8, 8, value10);
                store<U32>(value8, 4, value1);
            }
            store<U8>((copymemory(((value11 * 272u) + (value6 ? value6 : value13)), value4, 264u)), 264u, 1u);
            store<U32>(value8, 0, value7);
            value11 = value7;
            value4 = value4 + 264u;
            word0 = value4;
        } while (word0 != value27);
    }
    freeblock(value2);
    value2 = load<U8>(value8, 568);
    value1 = value16 + (value2 * 40u);
    store<U8>(value1, 32, 1u);
    store<U32>(value1, 8, value9);
    store<U32>(value1, 4, value3);
    store<U32>(value1, 0, value5);
    store<U8>(value8, 568, (value2 + 1u));
    freeblock(value19);
    freeblock(0u);
    goto done73;
done93:;
    store<U8>(frame, 344, 0u);
    store<U32>(frame, 340, 5u);
    store<U32>(frame, 336, 388414u);
    store<U32>(frame, 328, value15);
    store<U8>(frame, 324, 0u);
    value1 = frame + 324u;
    store<U32>(frame, 36, value1);
    value2 = frame + 328u;
    store<U32>(frame, 32, value2);
    store<U32>(frame, 28, value1);
    store<U32>(frame, 24, value2);
    store<U32>(frame, 464, (frame + 24u));
    word0 = frame + 464u;
    word1 = frame + 336u;
    word2 = value18;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(frame, 324)) goto done130;
    value1 = load<U32>(frame, 328);
    word0 = value1;
    if (!word0) goto done130;
    value2 = load<U32>(value1, 0);
    word0 = value2;
    if ((word0 & 4294967291u) == 2u) {
        if (value2 != 6u) {
            value30 = load<F64>(value1, 8);
            goto done131;
        }
        store<U32>(value1, 0, 2u);
        value30 = F64(S64(load<U64>(value1, 8)));
        store<F64>(value1, 8, value30);
        goto done131;
    }
    if (value2 != 3u) goto done130;
    value1 = load<U32>(value1, 8);
    word0 = load<U32>(value1, 0);
    word2 = S32(load<S8>(value1, 11)) < 0;
    value30 = values460((word2 ? word0 : value1));
done131:;
    store<U8>(frame, 344, 0u);
    store<U32>(frame, 340, 6u);
    store<U32>(frame, 336, 370732u);
    goto done129;
done130:;
    store<U8>(frame, 344, 0u);
    store<U32>(frame, 340, 6u);
    store<U32>(frame, 336, 370732u);
    value30 = 0.0;
done129:;
    store<U32>(frame, 328, value15);
    store<U8>(frame, 324, 0u);
    value1 = frame + 324u;
    store<U32>(frame, 36, value1);
    value2 = frame + 328u;
    store<U32>(frame, 32, value2);
    store<U32>(frame, 28, value1);
    store<U32>(frame, 24, value2);
    store<U32>(frame, 464, (frame + 24u));
    word0 = frame + 464u;
    word1 = frame + 336u;
    word2 = value18;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    value30 = value31 + value30;
    if (load<U8>(frame, 324)) goto done81;
    value1 = load<U32>(frame, 328);
    word0 = value1;
    if (!word0) goto done81;
    value2 = load<U32>(value1, 0);
    word0 = value2;
    if ((word0 & 4294967291u) == 2u) {
        if (value2 != 6u) {
            value29 = load<F64>(value1, 8);
            goto done80;
        }
        store<U32>(value1, 0, 2u);
        value29 = F64(S64(load<U64>(value1, 8)));
        store<F64>(value1, 8, value29);
        goto done80;
    }
    if (value2 != 3u) goto done81;
    value1 = load<U32>(value1, 8);
    word0 = load<U32>(value1, 0);
    word2 = S32(load<S8>(value1, 11)) < 0;
    value29 = values460((word2 ? word0 : value1));
    goto done80;
branch82:;
    value30 = 0.0;
    value28 = 0.0;
    value31 = 0.0;
done81:;
    value29 = 0.0;
done80:;
    word0 = load<U32>(value8, 4);
    value4 = load<U32>(value8, 8);
    value3 = value4 ? word0 : 2u;
    word0 = value3;
    value7 = load<U32>(value8, 0);
    value6 = value7 + 1u;
    word1 = value6;
    if (word0 < word1) {
        do {
            value1 = value3;
            value3 = value1 << 1;
            word0 = value3;
        } while (word0 < value6);
        value2 = value4 ? value4 : value13;
        value4 = allocblock((value1 * 544u));
        value1 = copymemory(value4, value2, (value7 * 272u));
        if (value2 != value13) {
            freeblock(value2);
        }
        store<U32>(value8, 8, value1);
        store<U32>(value8, 4, value3);
    }
    value1 = (value7 * 272u) + (value4 ? value4 : value13);
    store<U8>(value1, 264, 0u);
    value29 = value28 + value29;
    store<F64>(value1, 24, value29);
    store<F64>(value1, 16, value30);
    store<F64>(value1, 8, value28);
    store<F64>(value1, 0, value31);
    store<U32>(value8, 0, value6);
    value2 = load<U8>(value8, 568);
    value1 = value16 + (value2 * 40u);
    store<U8>(value1, 32, 0u);
    store<F64>(value1, 24, value29);
    store<F64>(value1, 16, value30);
    store<F64>(value1, 8, value28);
    store<F64>(value1, 0, value31);
    store<U8>(value8, 568, (value2 + 1u));
    goto done73;
done79:;
    if (value2) {
    done78:;
        value2 = (frame + 24u) + (value1 << 4);
        value1 = value9 + (value1 << 3);
        store<F64>(value2, 8, F64(load<F32>(value1, 0)));
        store<F64>(value2, 16, F64(load<F32>(value1, 4)));
    }
    if (!(S32(value5) > 2)) {
        value11 = value5;
    done76:;
        store<U32>(frame, 24, 0u);
        goto done74;
    }
    value1 = U32(S32(value5) < 8);
    value4 = 1u;
    value29 = load<F64>(frame, 48);
    decimal0 = value29;
    value28 = load<F64>(frame, 32);
    decimal1 = value28;
    if (decimal0 > decimal1) {
        value28 = value29;
        goto done139;
    }
    if (value28 == value29) {
        decimal0 = load<F64>(frame, 56);
        if (decimal0 < load<F64>(frame, 40)) goto done139;
    }
    value4 = 0u;
done139:;
    value10 = value1 ? value5 : 8u;
    value2 = 2u;
    value29 = load<F64>(frame, 64);
    decimal1 = value29;
    if (value28 < decimal1) {
        value28 = value29;
        goto done142;
    }
    if (value28 == value29) {
        decimal0 = load<F64>(frame, 72);
        if (decimal0 < (load<F64>((value12 + (value4 << 4)), 8u))) goto done142;
    }
    value2 = value4;
done142:;
    if (value10 == 3u) goto done145;
    value1 = 3u;
    value29 = load<F64>(frame, 80);
    decimal1 = value29;
    if (value28 < decimal1) {
        value28 = value29;
        goto done146;
    }
    if (value28 == value29) {
        decimal0 = load<F64>(frame, 88);
        if (decimal0 < (load<F64>((value12 + (value2 << 4)), 8u))) goto done146;
    }
    value1 = value2;
done146:;
    if (value10 == 4u) {
        value2 = value1;
        goto done145;
    }
    value2 = 4u;
    value29 = load<F64>(frame, 96);
    decimal1 = value29;
    if (value28 < decimal1) {
        value28 = value29;
        goto done150;
    }
    if (value28 == value29) {
        decimal0 = load<F64>(frame, 104);
        if (decimal0 < (load<F64>((value12 + (value1 << 4)), 8u))) goto done150;
    }
    value2 = value1;
done150:;
    if (value10 == 5u) goto done145;
    value1 = 5u;
    value29 = load<F64>(frame, 112);
    decimal1 = value29;
    if (value28 < decimal1) {
        value28 = value29;
        goto done153;
    }
    if (value28 == value29) {
        decimal0 = load<F64>(frame, 120);
        if (decimal0 < (load<F64>((value12 + (value2 << 4)), 8u))) goto done153;
    }
    value1 = value2;
done153:;
    if (value10 == 6u) {
        value2 = value1;
        goto done145;
    }
    value2 = 6u;
    value29 = load<F64>(frame, 128);
    decimal1 = value29;
    if (value28 < decimal1) {
        value28 = value29;
        goto done157;
    }
    if (value28 == value29) {
        decimal0 = load<F64>(frame, 136);
        if (decimal0 < (load<F64>((value12 + (value1 << 4)), 8u))) goto done157;
    }
    value2 = value1;
done157:;
    if (value10 == 7u) goto done145;
    value29 = load<F64>(frame, 144);
    decimal1 = value29;
    if (value28 < decimal1) {
        value2 = 7u;
        goto done145;
    }
    if (value28 != value29) goto done145;
    decimal0 = load<F64>(frame, 152);
    if (!U32(decimal0 < (load<F64>((value12 + (value2 << 4)), 8u)))) goto done145;
    value2 = 7u;
done145:;
    value4 = 0u;
    value6 = value2;
    do {
        value11 = value4;
        store<U32>(((frame + 464u) + (value11 << 2)), 0u, value6);
        value14 = value12 + (value6 << 4);
        value1 = 1u;
        value7 = 0u;
        do {
            value4 = value7;
            value7 = value1;
            if (value4 == value6) goto done163;
            word1 = value4;
            value4 = value12 + (value4 << 4);
            decimal2 = load<F64>(value4, 0);
            value32 = load<F64>(value14, 0);
            value28 = decimal2 - value32;
            value7 = value12 + (value1 << 4);
            decimal3 = load<F64>(value7, 8);
            value30 = load<F64>(value14, 8);
            value29 = decimal3 - value30;
            value32 = load<F64>(value7, 0) - value32;
            value30 = load<F64>(value4, 8) - value30;
            value31 = (value28 * value29) - (value32 * value30);
            value7 = U32(U32(value31 < 0.0) ? value1 : word1);
            if (value31 != 0.0) goto done163;
            if (!U32(((value32 * value32) + (value29 * value29)) > ((value28 * value28) + (value30 * value30)))) goto done163;
            value7 = value1;
        done163:;
            ++value1;
            word0 = value1;
        } while (word0 != value10);
        value4 = value11 + 1u;
        value6 = value7;
        word1 = value6;
    } while (value2 != word1);
    if (!value11) {
        value1 = 0u;
        goto done165;
    }
    value2 = value4 & 1u;
    value7 = value4 & 4294967294u;
    value1 = 0u;
    do {
        value6 = frame + 336u;
        value10 = value6 + (value1 << 4);
        value14 = frame + 464u;
        value19 = value12 + ((load<U32>((value14 + (value1 << 2)), 0u)) << 4);
        store<U64>(value10, 0, load<U64>(value19, 0));
        store<U64>(value10, 8, load<U64>(value19, 8));
        word0 = value6;
        value6 = value1 | 1u;
        value10 = word0 + (value6 << 4);
        value6 = value12 + ((load<U32>(((value6 << 2) + value14), 0u)) << 4);
        store<U64>(value10, 0, load<U64>(value6, 0));
        store<U64>(value10, 8, load<U64>(value6, 8));
        value1 = value1 + 2u;
        word0 = value1;
    } while (word0 != value7);
    if (value2) {
    done165:;
        value2 = (frame + 336u) + (value1 << 4);
        value1 = value12 + ((load<U32>(((frame + 464u) + (value1 << 2)), 0u)) << 4);
        store<U64>(value2, 0, load<U64>(value1, 0));
        store<U64>(value2, 8, load<U64>(value1, 8));
    }
    value7 = copymemory(value12, (frame + 336u), (value4 << 4));
    store<U32>(frame, 24, value4);
    value1 = 0u;
    do {
        value4 = value1 << 4;
        value6 = value25 + value4;
        value2 = value1 + 1u;
        value10 = value7 + U32(U32(U32(value1 < value11) ? value2 : 0u) << 4);
        decimal2 = load<F64>(value10, 8);
        value4 = value4 + value7;
        value28 = decimal2 - load<F64>(value4, 8);
        decimal3 = load<F64>(value10, 0);
        value29 = decimal3 - load<F64>(value4, 0);
        value32 = 1.0 / (F64((__builtin_sqrtf((F32(((value28 * value28) + (value29 * value29))))))));
        store<F64>(value6, 8, (value32 * (-value29)));
        store<F64>(value6, 0, (value28 * value32));
        value4 = U32(value1 != value11);
        value1 = value2;
    } while (value4);
    value11 = value5;
done74:;
    word0 = load<U32>(value8, 4);
    value7 = load<U32>(value8, 8);
    value1 = value7 ? word0 : 2u;
    word0 = value1;
    value6 = load<U32>(value8, 0);
    value5 = value6 + 1u;
    word1 = value5;
    if (word0 < word1) {
        do {
            value2 = value1;
            value1 = value2 << 1;
            word0 = value1;
        } while (word0 < value5);
        value4 = value7 ? value7 : value13;
        value7 = allocblock((value2 * 544u));
        value2 = copymemory(value7, value4, (value6 * 272u));
        if (value4 != value13) {
            freeblock(value4);
        }
        store<U32>(value8, 8, value2);
        store<U32>(value8, 4, value1);
    }
    store<U8>((copymemory(((value6 * 272u) + (value7 ? value7 : value13)), (frame + 24u), 264u)), 264u, 1u);
    store<U32>(value8, 0, value5);
    value2 = load<U8>(value8, 568);
    value1 = value16 + (value2 * 40u);
    store<U8>(value1, 32, 1u);
    store<U32>(value1, 8, value9);
    store<U32>(value1, 4, value3);
    store<U32>(value1, 0, value11);
    store<U8>(value8, 568, (value2 + 1u));
done73:;
    value15 = value15 + 16u;
    word0 = value15;
    if (word0 != value26) goto repeat72;
done71:;
    value17 = value17 + 16u;
    word0 = value17;
    if (word0 != value22) goto repeat5;
    goto done2;
done70:;
    browserhooks413();
    __builtin_trap();
done4:;
    store<U32>(frame, 16, value1);
    browserhooks436(377788u, (frame + 16u));
    __builtin_trap();
branch3:;
    store<U32>(frame, 0, 387097u);
    browserhooks436(377788u, frame);
    __builtin_trap();
done2:;
    textview{frame, 288}.release();
    word0 = owners420((frame + 304u));
    clientmem::popframe(frame, 496);
}

// 原函式 1632
void indirect1632(U32 input) {
    U32 frame = 0, value2 = 0, word0, word3;
    frame = clientmem::pushframe(16);
    store<U8>(frame, 15, 10u);
    value2 = load<U32>(input, 16);
    if (value2) {
        word0 = value2;
        goto done4;
    }
    if (recordwriters1450(input)) goto done2;
    word0 = load<U32>(input, 16);
done4:;
    value2 = load<U32>(input, 20);
    if (word0 == value2) goto done3;
    if (load<U32>(input, 80) == 10u) goto done3;
    store<U32>(input, 20, (value2 + 1u));
    store<U8>(value2, 0, 10u);
    goto done2;
done3:;
    word3 = load<U32>(input, 36);
    if ((reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(input, (frame + 15u), 1u)) != 1u) goto done2;
    word0 = load<U8>(frame, 15);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 1649
void indirect1649(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 word0, word1, word2, word3, word4;
    word0 = arg1;
    word1 = arg3;
    word2 = 0u;
    if (!arg4) goto done2;
    arg3 = S32(arg2) >> (8 & 31);
    word2 = arg3;
    if (!(arg2 & 1u)) goto done2;
    word2 = arg3 + load<U32>(arg4, 0);
    word2 = load<U32>(word2, 0);
done2:;
    word2 = word2 + arg4;
    word3 = (arg2 & 2u) ? arg5 : 2u;
    word4 = load<U32>(arg1, 0);
    word4 = load<U32>(word4, 28);
    reinterpret_cast<void(*)(U32, U32, U32, U32)>(word4)(word0, word1, word2, word3);
}

// 原函式 1655
U32 indirect1655(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0, word1;
    U32 word2;
    store<U32>(input, 0, 4602184u);
    value1 = input + 8u;
repeat2:;
    word1 = load<U32>(input, 12);
    value2 = load<U32>(input, 8);
    if (value3 < U32(S32((word1 - value2)) >> (2 & 31))) {
        value2 = load<U32>((value2 + (value3 << 2)), 0u);
        if (value2) {
            value4 = load<U32>(value2, 4) - 1u;
            store<U32>(value2, 4, value4);
            if (value4 == 4294967295u) {
                word0 = value2;
                word1 = load<U32>(value2, 0);
                word1 = load<U32>(word1, 8);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
        }
        ++value3;
        goto repeat2;
    }
    word0 = releasetextbuffer((input + 152u));
    if (load<U32>(value1, 0)) {
        store<U32>(value1, 4, load<U32>(value1, 0));
        word1 = load<U32>(value1, 0);
        word2 = load<U32>(value1, 8);
        owners1672((value1 + 16u), word1, U32(S32((word2 - load<U32>(value1, 0))) >> (2 & 31)));
    }
    return input;
}

// 原函式 1676
void indirect1676(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7, U32 arg8, U32 arg9, U32 arg10, U32 arg11, U32 arg12, U32 arg13, U32 arg14, U32 arg15) {
    U32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    U32 value21 = 0, value22 = 0, value23 = 0, word0, word1, word2;
    U32 word3;
    store<U32>(arg3, 0, arg1);
    value21 = arg4 & 512u;
    value22 = arg8 << 2;
repeat2:;
    if (value20 == 4u) {
        word0 = load<U32>(arg14, 4);
        arg5 = load<U8>(arg14, 11);
        word1 = arg5;
        if ((((arg5 & 128u) >> 7) ? word0 : word1) > 1u) {
            arg6 = recordwriters659(arg14);
            arg5 = clientmem::pushframe(16);
            store<U32>(arg5, 8, arg6);
            store<U32>(arg5, 8, (load<U32>(arg5, 8) + 4u));
            arg6 = load<U32>(arg5, 8);
            clientmem::popframe(arg5, 16);
            word2 = recordwriters807(arg14);
            word3 = load<U32>(arg3, 0);
            store<U32>(arg3, 0, values1109(arg6, word2, word3));
        }
        arg4 = arg4 & 176u;
        word0 = arg4;
        if (word0 != 16u) {
            word0 = arg2;
            if (arg4 == 32u) {
                word1 = load<U32>(arg3, 0);
                goto done6;
            }
            word1 = arg1;
        done6:;
            store<U32>(word0, 0, word1);
        }
        goto done3;
    }
    switch (U32(load<S8>((arg9 + value20), 0u))) {
        case 0: goto done12;
        case 1: goto done11;
        case 2: goto done9;
        case 3: goto done10;
        case 4: goto done8;
        default: goto done7;
    }
done12:;
    store<U32>(arg2, 0, load<U32>(arg3, 0));
    goto done7;
done11:;
    store<U32>(arg2, 0, load<U32>(arg3, 0));
    word2 = load<U32>(arg7, 0);
    word2 = load<U32>(word2, 44);
    arg8 = reinterpret_cast<U32(*)(U32, U32)>(word2)(arg7, 32u);
    value15 = load<U32>(arg3, 0);
    store<U32>(arg3, 0, (value15 + 4u));
    store<U32>(value15, 0, arg8);
    goto done7;
done10:;
    if (!textview{arg14}.size()) goto done7;
    word0 = load<U32>(arg14, 0);
    word2 = (U32(load<U8>(arg14, 11)) & 128u) >> 7;
    arg8 = load<U32>((word2 ? word0 : arg14), 0u);
    value15 = load<U32>(arg3, 0);
    store<U32>(arg3, 0, (value15 + 4u));
    store<U32>(value15, 0, arg8);
    goto done7;
done9:;
    arg8 = !textview{arg13}.size();
    if (!value21) goto done7;
    if (arg8) goto done7;
    word1 = recordwriters659(arg13);
    word2 = recordwriters807(arg13);
    word3 = load<U32>(arg3, 0);
    store<U32>(arg3, 0, values1109(word1, word2, word3));
    goto done7;
done8:;
    value23 = load<U32>(arg3, 0);
    arg5 = arg5 + value22;
    arg8 = arg5;
    word0 = arg8;
repeat13:;
    if (arg6 <= arg8) goto done14;
    word2 = load<U32>(arg8, 0);
    word3 = load<U32>(arg7, 0);
    word3 = load<U32>(word3, 12);
    if (!reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(arg7, 64u, word2)) goto done14;
    arg8 = arg8 + 4u;
    goto repeat13;
done14:;
    if (S32(arg15) > 0) {
        value15 = load<U32>(arg3, 0);
        value16 = arg15;
    repeat16:;
        if (arg5 >= arg8) goto done17;
        if (!value16) goto done17;
        arg8 = arg8 - 4u;
        value17 = load<U32>(arg8, 0);
        value18 = value15 + 4u;
        store<U32>(arg3, 0, value18);
        store<U32>(value15, 0, value17);
        --value16;
        value15 = value18;
        goto repeat16;
    done17:;
        if (!value16) {
            value17 = 0u;
            goto done18;
        }
        word2 = load<U32>(arg7, 0);
        word2 = load<U32>(word2, 44);
        value17 = reinterpret_cast<U32(*)(U32, U32)>(word2)(arg7, 48u);
        value15 = load<U32>(arg3, 0);
    done18:;
    repeat20:;
        value18 = value15 + 4u;
        if (S32(value16) > 0) {
            store<U32>(value15, 0, value17);
            --value16;
            value15 = value18;
            goto repeat20;
        }
        store<U32>(arg3, 0, value18);
        store<U32>(value15, 0, arg10);
    }
    if (arg5 == arg8) {
        word2 = load<U32>(arg7, 0);
        word2 = load<U32>(word2, 44);
        value15 = reinterpret_cast<U32(*)(U32, U32)>(word2)(arg7, 48u);
        value16 = load<U32>(arg3, 0);
        arg8 = value16 + 4u;
        store<U32>(arg3, 0, arg8);
        store<U32>(value16, 0, value15);
        goto done22;
    }
    word0 = load<U32>(arg12, 4);
    value15 = load<U8>(arg12, 11);
    word1 = value15;
    if (!(((value15 & 128u) >> 7) ? word0 : word1)) {
        value17 = 4294967295u;
        word0 = 0u;
        goto done24;
    }
    word0 = load<U32>(arg12, 0);
    word2 = (U32(load<U8>(arg12, 11)) & 128u) >> 7;
    value17 = U32(load<S8>((word2 ? word0 : arg12), 0u));
    word0 = 0u;
done24:;
    value16 = word0;
    value19 = 0u;
repeat26:;
    if (arg5 != arg8) {
        value18 = load<U32>(arg3, 0);
        if (value16 != value17) {
            value15 = value18;
            value18 = value16;
            goto done28;
        }
        value15 = value18 + 4u;
        store<U32>(arg3, 0, value15);
        store<U32>(value18, 0, arg11);
        value18 = 0u;
        ++value19;
        word0 = value19;
        word1 = load<U32>(arg12, 4);
        value17 = load<U8>(arg12, 11);
        word2 = value17;
        if (word0 >= (((value17 & 128u) >> 7) ? word1 : word2)) {
            value17 = value16;
            goto done28;
        }
        value17 = 4294967295u;
        word1 = load<U32>(arg12, 0);
        word3 = (U32(load<U8>(arg12, 11)) & 128u) >> 7;
        if (U32(load<U8>((value19 + (word3 ? word1 : arg12)), 0u)) == 127u) goto done28;
        word1 = load<U32>(arg12, 0);
        word3 = (U32(load<U8>(arg12, 11)) & 128u) >> 7;
        value17 = U32(load<S8>((value19 + (word3 ? word1 : arg12)), 0u));
    done28:;
        arg8 = arg8 - 4u;
        value16 = load<U32>(arg8, 0);
        store<U32>(arg3, 0, (value15 + 4u));
        store<U32>(value15, 0, value16);
        value16 = value18 + 1u;
        goto repeat26;
    }
    arg8 = load<U32>(arg3, 0);
done22:;
    recordwriters1117(value23, arg8);
done7:;
    ++value20;
    goto repeat2;
done3:;
}

// 原函式 1677
void indirect1677(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7, U32 arg8, U32 arg9, U32 arg10) {
    U32 frame = 0, word0, word1, word2, word3;
    frame = clientmem::pushframe(16);
    word0 = arg10;
    if (arg1) {
        arg1 = values1682(arg3);
        if (arg2) {
            word1 = frame;
            word2 = arg1;
            word3 = load<U32>(arg1, 0);
            word3 = load<U32>(word3, 44);
            reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
            store<U32>(arg4, 0, load<U32>(frame, 0));
            word1 = frame;
            word2 = arg1;
            word3 = load<U32>(arg1, 0);
            word3 = load<U32>(word3, 32);
            reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
            goto done4;
        }
        word1 = frame;
        word2 = arg1;
        word3 = load<U32>(arg1, 0);
        word3 = load<U32>(word3, 40);
        reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
        store<U32>(arg4, 0, load<U32>(frame, 0));
        word1 = frame;
        word2 = arg1;
        word3 = load<U32>(arg1, 0);
        word3 = load<U32>(word3, 28);
        reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
    done4:;
        owners744(arg9, frame);
        word1 = owners536(frame);
        word3 = load<U32>(arg1, 0);
        word3 = load<U32>(word3, 12);
        store<U32>(arg5, 0, reinterpret_cast<U32(*)(U32)>(word3)(arg1));
        word3 = load<U32>(arg1, 0);
        word3 = load<U32>(word3, 16);
        store<U32>(arg6, 0, reinterpret_cast<U32(*)(U32)>(word3)(arg1));
        word1 = frame;
        word2 = arg1;
        word3 = load<U32>(arg1, 0);
        word3 = load<U32>(word3, 20);
        reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
        owners601(arg7, frame);
        word1 = releasetextbuffer(frame);
        word1 = frame;
        word2 = arg1;
        word3 = load<U32>(arg1, 0);
        word3 = load<U32>(word3, 24);
        reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
        owners744(arg8, frame);
        word1 = owners536(frame);
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 36);
        word1 = reinterpret_cast<U32(*)(U32)>(word2)(arg1);
        goto done2;
    }
    arg1 = values1681(arg3);
    if (arg2) {
        word1 = frame;
        word2 = arg1;
        word3 = load<U32>(arg1, 0);
        word3 = load<U32>(word3, 44);
        reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
        store<U32>(arg4, 0, load<U32>(frame, 0));
        word1 = frame;
        word2 = arg1;
        word3 = load<U32>(arg1, 0);
        word3 = load<U32>(word3, 32);
        reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
        goto done6;
    }
    word1 = frame;
    word2 = arg1;
    word3 = load<U32>(arg1, 0);
    word3 = load<U32>(word3, 40);
    reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
    store<U32>(arg4, 0, load<U32>(frame, 0));
    word1 = frame;
    word2 = arg1;
    word3 = load<U32>(arg1, 0);
    word3 = load<U32>(word3, 28);
    reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
done6:;
    owners744(arg9, frame);
    word1 = owners536(frame);
    word3 = load<U32>(arg1, 0);
    word3 = load<U32>(word3, 12);
    store<U32>(arg5, 0, reinterpret_cast<U32(*)(U32)>(word3)(arg1));
    word3 = load<U32>(arg1, 0);
    word3 = load<U32>(word3, 16);
    store<U32>(arg6, 0, reinterpret_cast<U32(*)(U32)>(word3)(arg1));
    word1 = frame;
    word2 = arg1;
    word3 = load<U32>(arg1, 0);
    word3 = load<U32>(word3, 20);
    reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
    owners601(arg7, frame);
    word1 = releasetextbuffer(frame);
    word1 = frame;
    word2 = arg1;
    word3 = load<U32>(arg1, 0);
    word3 = load<U32>(word3, 24);
    reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
    owners744(arg8, frame);
    word1 = owners536(frame);
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 36);
    word1 = reinterpret_cast<U32(*)(U32)>(word2)(arg1);
done2:;
    store<U32>(word0, 0, word1);
    clientmem::popframe(frame, 16);
}

// 原函式 1678
void indirect1678(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7, U32 arg8, U32 arg9, U32 arg10, U32 arg11, U32 arg12, U32 arg13, U32 arg14, U32 arg15) {
    U32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    U32 value21 = 0, value22 = 0, value23 = 0, word0, word1, word2;
    U32 word3;
    store<U32>(arg3, 0, arg1);
    value21 = arg4 & 512u;
repeat2:;
    if (value20 == 4u) {
        word0 = load<U32>(arg14, 4);
        arg5 = load<U8>(arg14, 11);
        word1 = arg5;
        if ((((arg5 & 128u) >> 7) ? word0 : word1) > 1u) {
            arg6 = recordwriters659(arg14);
            arg5 = clientmem::pushframe(16);
            store<U32>(arg5, 8, arg6);
            store<U32>(arg5, 8, (load<U32>(arg5, 8) + 1u));
            arg6 = load<U32>(arg5, 8);
            clientmem::popframe(arg5, 16);
            word2 = recordwriters809(arg14);
            word3 = load<U32>(arg3, 0);
            store<U32>(arg3, 0, values1109(arg6, word2, word3));
        }
        arg4 = arg4 & 176u;
        word0 = arg4;
        if (word0 != 16u) {
            word0 = arg2;
            if (arg4 == 32u) {
                word1 = load<U32>(arg3, 0);
                goto done6;
            }
            word1 = arg1;
        done6:;
            store<U32>(word0, 0, word1);
        }
        return;
    }
    switch (U32(load<S8>((arg9 + value20), 0u))) {
        case 0: goto done12;
        case 1: goto done11;
        case 2: goto done9;
        case 3: goto done10;
        case 4: goto done8;
        default: goto done7;
    }
done12:;
    store<U32>(arg2, 0, load<U32>(arg3, 0));
    goto done7;
done11:;
    store<U32>(arg2, 0, load<U32>(arg3, 0));
    word2 = load<U32>(arg7, 0);
    word2 = load<U32>(word2, 28);
    value15 = reinterpret_cast<U32(*)(U32, U32)>(word2)(arg7, 32u);
    value16 = load<U32>(arg3, 0);
    store<U32>(arg3, 0, (value16 + 1u));
    store<U8>(value16, 0, value15);
    goto done7;
done10:;
    if (!textview{arg14}.size()) goto done7;
    word0 = load<U32>(arg14, 0);
    word2 = (U32(load<U8>(arg14, 11)) & 128u) >> 7;
    value15 = U32(load<U8>((word2 ? word0 : arg14), 0u));
    value16 = load<U32>(arg3, 0);
    store<U32>(arg3, 0, (value16 + 1u));
    store<U8>(value16, 0, value15);
    goto done7;
done9:;
    value15 = !textview{arg13}.size();
    if (!value21) goto done7;
    if (value15) goto done7;
    word1 = recordwriters659(arg13);
    word2 = recordwriters809(arg13);
    word3 = load<U32>(arg3, 0);
    store<U32>(arg3, 0, values1109(word1, word2, word3));
    goto done7;
done8:;
    value15 = load<U32>(arg7, 8);
    value22 = load<U32>(arg3, 0);
    arg5 = arg5 + arg8;
    value17 = arg5;
    word0 = value17;
repeat13:;
    if (arg6 <= value17) goto done14;
    value16 = load<S8>(value17, 0);
    word0 = value16;
    if (S32(word0) >= 0) {
        word0 = ((load<U32>((value15 + ((value16 & 255u) << 2)), 0u)) & 64u) != 0u;
        goto done15;
    }
    word0 = 0u;
done15:;
    if (!word0) goto done14;
    ++value17;
    goto repeat13;
done14:;
    value15 = arg15;
    word0 = value15;
    if (S32(word0) > 0) {
    repeat17:;
        if (arg5 >= value17) goto done18;
        if (!value15) goto done18;
        --value17;
        value16 = U32(load<U8>(value17, 0));
        value18 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, (value18 + 1u));
        store<U8>(value18, 0, value16);
        --value15;
        goto repeat17;
    done18:;
        if (value15) {
            word2 = load<U32>(arg7, 0);
            word2 = load<U32>(word2, 28);
            word0 = reinterpret_cast<U32(*)(U32, U32)>(word2)(arg7, 48u);
            goto done19;
        }
        word0 = 0u;
    done19:;
        value18 = word0;
    repeat20:;
        value16 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, (value16 + 1u));
        if (S32(value15) > 0) {
            store<U8>(value16, 0, value18);
            --value15;
            goto repeat20;
        }
        store<U8>(value16, 0, arg10);
    }
    if (arg5 == value17) {
        word2 = load<U32>(arg7, 0);
        word2 = load<U32>(word2, 28);
        value15 = reinterpret_cast<U32(*)(U32, U32)>(word2)(arg7, 48u);
        value16 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, (value16 + 1u));
        store<U8>(value16, 0, value15);
        goto done22;
    }
    word0 = load<U32>(arg12, 4);
    value15 = load<U8>(arg12, 11);
    word1 = value15;
    if (!(((value15 & 128u) >> 7) ? word0 : word1)) {
        value16 = 4294967295u;
        word0 = 0u;
        goto done24;
    }
    word0 = load<U32>(arg12, 0);
    word2 = (U32(load<U8>(arg12, 11)) & 128u) >> 7;
    value16 = U32(load<S8>((word2 ? word0 : arg12), 0u));
    word0 = 0u;
done24:;
    value15 = word0;
    value19 = 0u;
repeat26:;
    if (arg5 == value17) goto done22;
    if (value15 != value16) {
        value18 = value15;
        goto done27;
    }
    value16 = load<U32>(arg3, 0);
    store<U32>(arg3, 0, (value16 + 1u));
    store<U8>(value16, 0, arg11);
    value18 = 0u;
    ++value19;
    word0 = value19;
    word1 = load<U32>(arg12, 4);
    value16 = load<U8>(arg12, 11);
    word2 = value16;
    if (word0 >= (((value16 & 128u) >> 7) ? word1 : word2)) {
        value16 = value15;
        goto done27;
    }
    value16 = 4294967295u;
    word1 = load<U32>(arg12, 0);
    word3 = (U32(load<U8>(arg12, 11)) & 128u) >> 7;
    if (U32(load<U8>((value19 + (word3 ? word1 : arg12)), 0u)) == 127u) goto done27;
    word1 = load<U32>(arg12, 0);
    word3 = (U32(load<U8>(arg12, 11)) & 128u) >> 7;
    value16 = U32(load<S8>((value19 + (word3 ? word1 : arg12)), 0u));
done27:;
    --value17;
    value15 = U32(load<U8>(value17, 0));
    value23 = load<U32>(arg3, 0);
    store<U32>(arg3, 0, (value23 + 1u));
    store<U8>(value23, 0, value15);
    value15 = value18 + 1u;
    goto repeat26;
done22:;
    recordwriters862(value22, load<U32>(arg3, 0));
done7:;
    ++value20;
    goto repeat2;
    __builtin_unreachable();
}

// 原函式 1679
void indirect1679(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7, U32 arg8, U32 arg9, U32 arg10) {
    U32 frame = 0, word0, word1, word2, word3;
    frame = clientmem::pushframe(16);
    word0 = arg10;
    if (arg1) {
        arg1 = values1687(arg3);
        if (arg2) {
            word1 = frame;
            word2 = arg1;
            word3 = load<U32>(arg1, 0);
            word3 = load<U32>(word3, 44);
            reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
            store<U32>(arg4, 0, load<U32>(frame, 0));
            word1 = frame;
            word2 = arg1;
            word3 = load<U32>(arg1, 0);
            word3 = load<U32>(word3, 32);
            reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
            goto done4;
        }
        word1 = frame;
        word2 = arg1;
        word3 = load<U32>(arg1, 0);
        word3 = load<U32>(word3, 40);
        reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
        store<U32>(arg4, 0, load<U32>(frame, 0));
        word1 = frame;
        word2 = arg1;
        word3 = load<U32>(arg1, 0);
        word3 = load<U32>(word3, 28);
        reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
    done4:;
        owners601(arg9, frame);
        word1 = releasetextbuffer(frame);
        word3 = load<U32>(arg1, 0);
        word3 = load<U32>(word3, 12);
        store<U8>(arg5, 0, reinterpret_cast<U32(*)(U32)>(word3)(arg1));
        word3 = load<U32>(arg1, 0);
        word3 = load<U32>(word3, 16);
        store<U8>(arg6, 0, reinterpret_cast<U32(*)(U32)>(word3)(arg1));
        word1 = frame;
        word2 = arg1;
        word3 = load<U32>(arg1, 0);
        word3 = load<U32>(word3, 20);
        reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
        owners601(arg7, frame);
        word1 = releasetextbuffer(frame);
        word1 = frame;
        word2 = arg1;
        word3 = load<U32>(arg1, 0);
        word3 = load<U32>(word3, 24);
        reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
        owners601(arg8, frame);
        word1 = releasetextbuffer(frame);
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 36);
        word1 = reinterpret_cast<U32(*)(U32)>(word2)(arg1);
        goto done2;
    }
    arg1 = values1686(arg3);
    if (arg2) {
        word1 = frame;
        word2 = arg1;
        word3 = load<U32>(arg1, 0);
        word3 = load<U32>(word3, 44);
        reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
        store<U32>(arg4, 0, load<U32>(frame, 0));
        word1 = frame;
        word2 = arg1;
        word3 = load<U32>(arg1, 0);
        word3 = load<U32>(word3, 32);
        reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
        goto done6;
    }
    word1 = frame;
    word2 = arg1;
    word3 = load<U32>(arg1, 0);
    word3 = load<U32>(word3, 40);
    reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
    store<U32>(arg4, 0, load<U32>(frame, 0));
    word1 = frame;
    word2 = arg1;
    word3 = load<U32>(arg1, 0);
    word3 = load<U32>(word3, 28);
    reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
done6:;
    owners601(arg9, frame);
    word1 = releasetextbuffer(frame);
    word3 = load<U32>(arg1, 0);
    word3 = load<U32>(word3, 12);
    store<U8>(arg5, 0, reinterpret_cast<U32(*)(U32)>(word3)(arg1));
    word3 = load<U32>(arg1, 0);
    word3 = load<U32>(word3, 16);
    store<U8>(arg6, 0, reinterpret_cast<U32(*)(U32)>(word3)(arg1));
    word1 = frame;
    word2 = arg1;
    word3 = load<U32>(arg1, 0);
    word3 = load<U32>(word3, 20);
    reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
    owners601(arg7, frame);
    word1 = releasetextbuffer(frame);
    word1 = frame;
    word2 = arg1;
    word3 = load<U32>(arg1, 0);
    word3 = load<U32>(word3, 24);
    reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
    owners601(arg8, frame);
    word1 = releasetextbuffer(frame);
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 36);
    word1 = reinterpret_cast<U32(*)(U32)>(word2)(arg1);
done2:;
    store<U32>(word0, 0, word1);
    clientmem::popframe(frame, 16);
}

// 原函式 1684
U32 indirect1684(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7, U32 arg8, U32 arg9, U32 arg10, U32 arg11) {
    U32 frame = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    U32 value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0;
    U32 word0, word1, word2, word3, word4;
    frame = clientmem::pushframe(560);
    store<U32>(frame, 548, arg11);
    store<U32>(frame, 552, arg2);
    if (values564(arg1, (frame + 552u))) {
        store<U32>(arg6, 0, (load<U32>(arg6, 0) | 4u));
        arg1 = 0u;
        goto done2;
    }
    store<U32>(frame, 96, 1818u);
    arg2 = frame + 136u;
    store<U32>(arg2, 0, (frame + 144u));
    arg11 = frame + 96u;
    store<U32>(arg2, 4, load<U32>(arg11, 0));
    value17 = arg2;
    arg2 = load<U32>(value17, 0);
    store<U32>(frame, 132, arg2);
    store<U32>(frame, 128, (arg2 + 400u));
    value19 = zerothreewords(arg11);
    value16 = zerothreewords((frame + 80u));
    value13 = zerothreewords((frame + 64u));
    value12 = zerothreewords((frame + 48u));
    value18 = zerothreewords((frame + 32u));
    arg11 = load<U32>(arg4, 0);
    arg4 = clientmem::pushframe(16);
    word0 = frame;
    if (arg3) {
        word1 = arg4;
        arg3 = values1682(arg11);
        word2 = arg3;
        word3 = load<U32>(arg3, 0);
        word3 = load<U32>(word3, 44);
        reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
        store<U32>(frame, 120, load<U32>(arg4, 0));
        word1 = arg4;
        word2 = arg3;
        word3 = load<U32>(arg3, 0);
        word3 = load<U32>(word3, 32);
        reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
        owners744(value12, arg4);
        word1 = owners536(arg4);
        word1 = arg4;
        word2 = arg3;
        word3 = load<U32>(arg3, 0);
        word3 = load<U32>(word3, 28);
        reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
        owners744(value13, arg4);
        word1 = owners536(arg4);
        word3 = load<U32>(arg3, 0);
        word3 = load<U32>(word3, 12);
        store<U32>(frame, 116, reinterpret_cast<U32(*)(U32)>(word3)(arg3));
        word3 = load<U32>(arg3, 0);
        word3 = load<U32>(word3, 16);
        store<U32>(frame, 112, reinterpret_cast<U32(*)(U32)>(word3)(arg3));
        word1 = arg4;
        word2 = arg3;
        word3 = load<U32>(arg3, 0);
        word3 = load<U32>(word3, 20);
        reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
        owners601(value19, arg4);
        word1 = releasetextbuffer(arg4);
        word1 = arg4;
        word2 = arg3;
        word3 = load<U32>(arg3, 0);
        word3 = load<U32>(word3, 24);
        reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
        owners744(value16, arg4);
        word1 = owners536(arg4);
        word2 = load<U32>(arg3, 0);
        word2 = load<U32>(word2, 36);
        word1 = reinterpret_cast<U32(*)(U32)>(word2)(arg3);
        goto done4;
    }
    word1 = arg4;
    arg3 = values1681(arg11);
    word2 = arg3;
    word3 = load<U32>(arg3, 0);
    word3 = load<U32>(word3, 44);
    reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
    store<U32>(frame, 120, load<U32>(arg4, 0));
    word1 = arg4;
    word2 = arg3;
    word3 = load<U32>(arg3, 0);
    word3 = load<U32>(word3, 32);
    reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
    owners744(value12, arg4);
    word1 = owners536(arg4);
    word1 = arg4;
    word2 = arg3;
    word3 = load<U32>(arg3, 0);
    word3 = load<U32>(word3, 28);
    reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
    owners744(value13, arg4);
    word1 = owners536(arg4);
    word3 = load<U32>(arg3, 0);
    word3 = load<U32>(word3, 12);
    store<U32>(frame, 116, reinterpret_cast<U32(*)(U32)>(word3)(arg3));
    word3 = load<U32>(arg3, 0);
    word3 = load<U32>(word3, 16);
    store<U32>(frame, 112, reinterpret_cast<U32(*)(U32)>(word3)(arg3));
    word1 = arg4;
    word2 = arg3;
    word3 = load<U32>(arg3, 0);
    word3 = load<U32>(word3, 20);
    reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
    owners601(value19, arg4);
    word1 = releasetextbuffer(arg4);
    word1 = arg4;
    word2 = arg3;
    word3 = load<U32>(arg3, 0);
    word3 = load<U32>(word3, 24);
    reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
    owners744(value16, arg4);
    word1 = owners536(arg4);
    word2 = load<U32>(arg3, 0);
    word2 = load<U32>(word2, 36);
    word1 = reinterpret_cast<U32(*)(U32)>(word2)(arg3);
done4:;
    store<U32>(word0, 28, word1);
    clientmem::popframe(arg4, 16);
    store<U32>(arg10, 0, load<U32>(arg9, 0));
    value21 = arg5 & 512u;
    value22 = value21 >> 9;
    value14 = load<U32>(frame, 28);
    arg3 = 0u;
repeat6:;
    if (arg3 == 4u) goto done11;
    if (!(values617(arg1, (frame + 552u)))) goto done11;
    switch (U32(load<S8>(((frame + 120u) + arg3), 0u))) {
        case 0: goto done16;
        case 1: goto done17;
        case 2: goto done13;
        case 3: goto done14;
        case 4: goto done12;
        default: goto done7;
    }
done17:;
    if (arg3 == 3u) goto done7;
    word0 = arg8;
    word1 = 1u;
    arg4 = load<U32>(arg1, 0);
    arg5 = load<U32>(arg4, 12);
    word2 = arg5;
    if (word2 == load<U32>(arg4, 16)) {
        word3 = load<U32>(arg4, 0);
        word3 = load<U32>(word3, 36);
        word2 = reinterpret_cast<U32(*)(U32)>(word3)(arg4);
        goto done18;
    }
    word2 = load<U32>(arg5, 0);
done18:;
    word3 = load<U32>(arg8, 0);
    word3 = load<U32>(word3, 12);
    if (!(!reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(word0, word1, word2))) {
        recordwriters1683((frame + 16u), arg1);
        recordwriters1316(value18, load<U32>(frame, 16));
        goto done15;
    }
    store<U32>(arg6, 0, (load<U32>(arg6, 0) | 4u));
    arg1 = 0u;
    goto done8;
done16:;
    if (arg3 == 3u) goto done7;
done15:;
repeat21:;
    if (!(values617(arg1, (frame + 552u)))) goto done7;
    word0 = arg8;
    word1 = 1u;
    arg4 = load<U32>(arg1, 0);
    arg5 = load<U32>(arg4, 12);
    word2 = arg5;
    if (word2 == load<U32>(arg4, 16)) {
        word3 = load<U32>(arg4, 0);
        word3 = load<U32>(word3, 36);
        word2 = reinterpret_cast<U32(*)(U32)>(word3)(arg4);
        goto done22;
    }
    word2 = load<U32>(arg5, 0);
done22:;
    word3 = load<U32>(arg8, 0);
    word3 = load<U32>(word3, 12);
    if (!reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(word0, word1, word2)) goto done7;
    recordwriters1683((frame + 16u), arg1);
    recordwriters1316(value18, load<U32>(frame, 16));
    goto repeat21;
done14:;
    if (!textview{value13}.size()) goto done24;
    arg4 = load<U32>(arg1, 0);
    arg5 = load<U32>(arg4, 12);
    word0 = arg5;
    if (word0 == load<U32>(arg4, 16)) {
        word1 = load<U32>(arg4, 0);
        word1 = load<U32>(word1, 36);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg4);
        goto done25;
    }
    word0 = load<U32>(arg5, 0);
done25:;
    word1 = load<U32>(value13, 0);
    word3 = (U32(load<U8>(value13, 11)) & 128u) >> 7;
    if (word0 != (load<U32>((word3 ? word1 : value13), 0u))) goto done24;
    word0 = recordreaders582(arg1);
    store<U8>(arg7, 0, 0u);
    word2 = load<U32>(value13, 4);
    arg4 = load<U8>(value13, 11);
    value15 = U32(U32((((arg4 & 128u) >> 7) ? word2 : arg4) > 1u) ? value13 : value15);
    goto done7;
done24:;
    if (!textview{value12}.size()) goto done27;
    arg4 = load<U32>(arg1, 0);
    arg5 = load<U32>(arg4, 12);
    word0 = arg5;
    if (word0 == load<U32>(arg4, 16)) {
        word1 = load<U32>(arg4, 0);
        word1 = load<U32>(word1, 36);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg4);
        goto done28;
    }
    word0 = load<U32>(arg5, 0);
done28:;
    word1 = load<U32>(value12, 0);
    word3 = (U32(load<U8>(value12, 11)) & 128u) >> 7;
    if (word0 != (load<U32>((word3 ? word1 : value12), 0u))) goto done27;
    word0 = recordreaders582(arg1);
    store<U8>(arg7, 0, 1u);
    word2 = load<U32>(value12, 4);
    arg4 = load<U8>(value12, 11);
    value15 = U32(U32((((arg4 & 128u) >> 7) ? word2 : arg4) > 1u) ? value12 : value15);
    goto done7;
done27:;
    arg4 = textview{value13}.size();
    word0 = arg4;
    if (!word0) goto done30;
    if (!textview{value12}.size()) goto done30;
    store<U32>(frame, 28, value14);
    store<U32>(arg6, 0, (load<U32>(arg6, 0) | 4u));
    arg1 = 0u;
    goto done8;
done30:;
    arg5 = textview{value12}.size();
    word1 = arg5;
    if (!(arg4 | word1)) goto done7;
    store<U8>(arg7, 0, U32(!arg5));
    goto done7;
done13:;
    if (value15) goto done31;
    if (arg3 < 2u) goto done31;
    if (U32(U32(arg3 == 2u) & U32(U32(load<U8>(frame, 123)) != 0u)) | value22) goto done31;
    value15 = 0u;
    goto done7;
done31:;
    store<U32>(frame, 16, recordwriters659(value16));
    if (!arg3) goto done32;
    if (U32(load<U8>((arg3 + frame), 119u)) > 1u) goto done32;
repeat33:;
    word0 = recordwriters807(value16);
    arg4 = load<U32>(frame, 16);
    word1 = arg4;
    if (word0 == word1) goto done34;
    word2 = load<U32>(arg4, 0);
    word3 = load<U32>(arg8, 0);
    word3 = load<U32>(word3, 12);
    if (!reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(arg8, 1u, word2)) goto done34;
    store<U32>(frame, 16, (load<U32>(frame, 16) + 4u));
    goto repeat33;
done34:;
    arg4 = recordwriters659(value16);
    arg5 = S32((load<U32>(frame, 16) - arg4)) >> (2 & 31);
    word0 = arg5;
    word1 = load<U32>(value18, 4);
    arg4 = load<U8>(value18, 11);
    word2 = arg4;
    if (word0 <= (((arg4 & 128u) >> 7) ? word1 : word2)) {
        arg11 = recordwriters807(value18);
        arg4 = clientmem::pushframe(16);
        store<U32>(arg4, 8, arg11);
        store<U32>(arg4, 8, (load<U32>(arg4, 8) + ((0u - arg5) << 2)));
        arg5 = load<U32>(arg4, 8);
        clientmem::popframe(arg4, 16);
        arg11 = recordwriters807(value18);
        value20 = recordwriters659(value16);
        arg4 = clientmem::pushframe(16);
        store<U32>(arg4, 0, value20);
        store<U32>(arg4, 8, arg5);
    repeat36:;
        value20 = arg5 != arg11;
        word0 = value20;
        if (!word0) goto done37;
        word0 = load<U32>(arg5, 0);
        word1 = load<U32>(arg4, 0);
        if (word0 != load<U32>(word1, 0)) goto done37;
        store<U32>(arg4, 8, (load<U32>(arg4, 8) + 4u));
        store<U32>(arg4, 0, (load<U32>(arg4, 0) + 4u));
        arg5 = load<U32>(arg4, 8);
        goto repeat36;
    done37:;
        clientmem::popframe(arg4, 16);
        if (!value20) goto done32;
    }
    store<U32>(frame, 8, recordwriters659(value16));
    store<U32>(frame, 16, load<U32>(frame, 8));
done32:;
    store<U32>(frame, 8, load<U32>(frame, 16));
repeat38:;
    word0 = recordwriters807(value16);
    if (word0 == load<U32>(frame, 8)) goto done39;
    if (!(values617(arg1, (frame + 552u)))) goto done39;
    arg4 = load<U32>(arg1, 0);
    arg5 = load<U32>(arg4, 12);
    word0 = arg5;
    if (word0 == load<U32>(arg4, 16)) {
        word1 = load<U32>(arg4, 0);
        word1 = load<U32>(word1, 36);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg4);
        goto done40;
    }
    word0 = load<U32>(arg5, 0);
done40:;
    word1 = load<U32>(frame, 8);
    if (word0 != load<U32>(word1, 0)) goto done39;
    word0 = recordreaders582(arg1);
    store<U32>(frame, 8, (load<U32>(frame, 8) + 4u));
    goto repeat38;
done39:;
    if (!value21) goto done7;
    word0 = recordwriters807(value16);
    if (word0 == load<U32>(frame, 8)) goto done7;
    store<U32>(frame, 28, value14);
    store<U32>(arg6, 0, (load<U32>(arg6, 0) | 4u));
    arg1 = 0u;
    goto done8;
done12:;
    arg11 = 0u;
    value20 = load<U32>(frame, 112);
repeat42:;
    if (!(values617(arg1, (frame + 552u)))) goto done43;
    word0 = arg8;
    word1 = 64u;
    arg4 = load<U32>(arg1, 0);
    arg5 = load<U32>(arg4, 12);
    word2 = arg5;
    if (word2 == load<U32>(arg4, 16)) {
        word3 = load<U32>(arg4, 0);
        word3 = load<U32>(word3, 36);
        word2 = reinterpret_cast<U32(*)(U32)>(word3)(arg4);
        goto done45;
    }
    word2 = load<U32>(arg5, 0);
done45:;
    arg5 = word2;
    word3 = load<U32>(arg8, 0);
    word3 = load<U32>(word3, 12);
    if (!(!reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(word0, word1, word2))) {
        arg4 = load<U32>(arg10, 0);
        word0 = arg4;
        if (word0 == load<U32>(frame, 548)) {
            indirect918(arg9, arg10, (frame + 548u));
            arg4 = load<U32>(arg10, 0);
        }
        store<U32>(arg10, 0, (arg4 + 4u));
        store<U32>(arg4, 0, arg5);
        word0 = arg11 + 1u;
        goto done44;
    }
    if (!textview{value19}.size()) goto done43;
    if (!arg11) goto done43;
    if (arg5 != value20) goto done43;
    if (load<U32>(frame, 128) == arg2) {
        indirect918(value17, (frame + 132u), (frame + 128u));
        arg2 = load<U32>(frame, 132);
    }
    arg4 = arg2 + 4u;
    store<U32>(frame, 132, arg4);
    store<U32>(arg2, 0, arg11);
    arg2 = arg4;
    word0 = 0u;
done44:;
    arg11 = word0;
    word0 = recordreaders582(arg1);
    goto repeat42;
done43:;
    if (load<U32>(value17, 0) == arg2) goto done10;
    if (!arg11) goto done10;
    if (load<U32>(frame, 128) == arg2) {
        indirect918(value17, (frame + 132u), (frame + 128u));
        arg2 = load<U32>(frame, 132);
    }
    arg5 = arg2 + 4u;
    store<U32>(frame, 132, arg5);
    store<U32>(arg2, 0, arg11);
    goto done9;
done11:;
    store<U32>(frame, 28, value14);
    if (!value15) goto done51;
    arg11 = 1u;
repeat52:;
    word1 = load<U32>(value15, 4);
    arg3 = load<U8>(value15, 11);
    word2 = arg3;
    if (arg11 >= (((arg3 & 128u) >> 7) ? word1 : word2)) goto done51;
    if (!(values564(arg1, (frame + 552u)))) {
        arg3 = load<U32>(arg1, 0);
        arg4 = load<U32>(arg3, 12);
        word0 = arg4;
        if (word0 == load<U32>(arg3, 16)) {
            word1 = load<U32>(arg3, 0);
            word1 = load<U32>(word1, 36);
            word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg3);
            goto done55;
        }
        word0 = load<U32>(arg4, 0);
    done55:;
        word2 = load<U32>(value15, 0);
        word4 = (U32(load<U8>(value15, 11)) & 128u) >> 7;
        if (word0 == (load<U32>(((arg11 << 2) + (word4 ? word2 : value15)), 0u))) goto done53;
    }
    store<U32>(arg6, 0, (load<U32>(arg6, 0) | 4u));
    arg1 = 0u;
    goto done8;
done53:;
    word0 = recordreaders582(arg1);
    ++arg11;
    goto repeat52;
done51:;
    arg1 = 1u;
    arg3 = load<U32>(value17, 0);
    word0 = arg3;
    if (word0 == arg2) goto done8;
    arg1 = 0u;
    store<U32>(frame, 16, 0u);
    recordwriters600(value19, arg3, arg2, (frame + 16u));
    if (load<U32>(frame, 16)) {
        store<U32>(arg6, 0, (load<U32>(arg6, 0) | 4u));
        goto done8;
    }
    arg1 = 1u;
    goto done8;
done10:;
    arg5 = arg2;
done9:;
    if (S32(value14) <= 0) goto done58;
    if (!(values564(arg1, (frame + 552u)))) {
        arg2 = load<U32>(arg1, 0);
        arg4 = load<U32>(arg2, 12);
        word0 = arg4;
        if (word0 == load<U32>(arg2, 16)) {
            word1 = load<U32>(arg2, 0);
            word1 = load<U32>(word1, 36);
            word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
            goto done61;
        }
        word0 = load<U32>(arg4, 0);
    done61:;
        if (word0 == load<U32>(frame, 116)) goto done59;
    }
    store<U32>(frame, 28, value14);
    store<U32>(arg6, 0, (load<U32>(arg6, 0) | 4u));
    arg1 = 0u;
    goto done8;
done59:;
repeat63:;
    arg2 = recordreaders582(arg1);
    if (S32(value14) <= 0) {
        value14 = 0u;
        goto done58;
    }
    if (!(values564(arg2, (frame + 552u)))) {
        word0 = arg8;
        word1 = 64u;
        arg4 = load<U32>(arg2, 0);
        arg11 = load<U32>(arg4, 12);
        word2 = arg11;
        if (word2 == load<U32>(arg4, 16)) {
            word3 = load<U32>(arg4, 0);
            word3 = load<U32>(word3, 36);
            word2 = reinterpret_cast<U32(*)(U32)>(word3)(arg4);
            goto done67;
        }
        word2 = load<U32>(arg11, 0);
    done67:;
        word3 = load<U32>(arg8, 0);
        word3 = load<U32>(word3, 12);
        if (reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(word0, word1, word2)) goto done65;
    }
    store<U32>(frame, 28, value14);
    store<U32>(arg6, 0, (load<U32>(arg6, 0) | 4u));
    arg1 = 0u;
    goto done8;
done65:;
    word0 = load<U32>(arg10, 0);
    if (word0 == load<U32>(frame, 548)) {
        indirect918(arg9, arg10, (frame + 548u));
    }
    arg2 = load<U32>(arg2, 0);
    arg4 = load<U32>(arg2, 12);
    word0 = arg4;
    if (word0 == load<U32>(arg2, 16)) {
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 36);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
        goto done70;
    }
    word0 = load<U32>(arg4, 0);
done70:;
    arg2 = word0;
    arg4 = load<U32>(arg10, 0);
    store<U32>(arg10, 0, (arg4 + 4u));
    store<U32>(arg4, 0, arg2);
    --value14;
    goto repeat63;
done58:;
    word0 = load<U32>(arg10, 0);
    if (word0 != load<U32>(arg9, 0)) {
        arg2 = arg5;
        goto done7;
    }
    store<U32>(frame, 28, value14);
    store<U32>(arg6, 0, (load<U32>(arg6, 0) | 4u));
    arg1 = 0u;
done8:;
    word0 = owners536(value18);
    word0 = owners536(value12);
    word0 = owners536(value13);
    word0 = owners536(value16);
    word0 = releasetextbuffer(value19);
    arg2 = load<U32>(value17, 0);
    store<U32>(value17, 0, 0u);
    if (arg2) {
        word0 = arg2;
        word1 = load<U32>(value17, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    goto done2;
done7:;
    ++arg3;
    goto repeat6;
done2:;
    clientmem::popframe(frame, 560);
    return arg1;
}

// 原函式 1685
U32 indirect1685(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1;
    value3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, 0u);
    value2 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, value3);
    if (value2) {
        word0 = value2;
        word1 = load<U32>(arg1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(arg1, 4, (load<U32>((arg2 + 4u), 0u)));
    return arg1;
}

// 原函式 1688
void indirect1688(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 word0, word1;
    frame = clientmem::pushframe(16);
    value8 = load<U32>(arg2, 0);
    value7 = load<U32>(arg1, 0);
    value5 = load<U32>(arg1, 4) == 1818u;
    value3 = load<U32>(arg3, 0) - value7;
    value6 = value3 << 1;
    value6 = U32(value3 < 2147483647u) ? (value6 ? value6 : 1u) : 4294967295u;
    value3 = owners778((value5 ? 0u : value7), value6);
    if (value3) {
        if (!value5) {
            word0 = load<U32>(arg1, 0);
            store<U32>(arg1, 0, 0u);
        }
        store<U32>(frame, 4, 1815u);
        word0 = arg1;
        arg1 = frame + 8u;
        store<U32>(arg1, 0, value3);
        store<U32>(arg1, 4, load<U32>(frame, 4));
        value5 = indirect1685(word0, arg1);
        value3 = load<U32>(arg1, 0);
        store<U32>(arg1, 0, 0u);
        if (value3) {
            word0 = value3;
            word1 = load<U32>(arg1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        store<U32>(arg2, 0, (load<U32>(value5, 0) + (value8 - value7)));
        store<U32>(arg3, 0, (load<U32>(value5, 0) + value6));
        clientmem::popframe(frame, 16);
        return;
    }
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1690
U32 indirect1690(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7, U32 arg8, U32 arg9, U32 arg10, U32 arg11) {
    U32 frame = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    U32 value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0;
    U32 value23 = 0, value24 = 0, value25 = 0, word0, word1, word2;
    U32 word3, word4;
    frame = clientmem::pushframe(544);
    store<U32>(frame, 532, arg11);
    store<U32>(frame, 536, arg2);
    if (values553(arg1, (frame + 536u))) {
        store<U32>(arg6, 0, (load<U32>(arg6, 0) | 4u));
        arg1 = 0u;
        goto done2;
    }
    store<U32>(frame, 88, 1818u);
    arg2 = frame + 120u;
    store<U32>(arg2, 0, (frame + 128u));
    arg11 = frame + 88u;
    store<U32>(arg2, 4, load<U32>(arg11, 0));
    value17 = arg2;
    value12 = load<U32>(value17, 0);
    store<U32>(frame, 116, value12);
    store<U32>(frame, 112, (value12 + 400u));
    value19 = zerothreewords(arg11);
    value16 = zerothreewords((frame + 72u));
    value15 = zerothreewords((frame + 56u));
    value13 = zerothreewords((frame + 40u));
    value18 = zerothreewords((frame + 24u));
    arg4 = load<U32>(arg4, 0);
    arg2 = clientmem::pushframe(16);
    word0 = frame;
    if (arg3) {
        word1 = arg2;
        arg3 = values1687(arg4);
        word2 = arg3;
        word3 = load<U32>(arg3, 0);
        word3 = load<U32>(word3, 44);
        reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
        store<U32>(frame, 104, load<U32>(arg2, 0));
        word1 = arg2;
        word2 = arg3;
        word3 = load<U32>(arg3, 0);
        word3 = load<U32>(word3, 32);
        reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
        owners601(value13, arg2);
        word1 = releasetextbuffer(arg2);
        word1 = arg2;
        word2 = arg3;
        word3 = load<U32>(arg3, 0);
        word3 = load<U32>(word3, 28);
        reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
        owners601(value15, arg2);
        word1 = releasetextbuffer(arg2);
        word3 = load<U32>(arg3, 0);
        word3 = load<U32>(word3, 12);
        store<U8>(frame, 103, reinterpret_cast<U32(*)(U32)>(word3)(arg3));
        word3 = load<U32>(arg3, 0);
        word3 = load<U32>(word3, 16);
        store<U8>(frame, 102, reinterpret_cast<U32(*)(U32)>(word3)(arg3));
        word1 = arg2;
        word2 = arg3;
        word3 = load<U32>(arg3, 0);
        word3 = load<U32>(word3, 20);
        reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
        owners601(value19, arg2);
        word1 = releasetextbuffer(arg2);
        word1 = arg2;
        word2 = arg3;
        word3 = load<U32>(arg3, 0);
        word3 = load<U32>(word3, 24);
        reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
        owners601(value16, arg2);
        word1 = releasetextbuffer(arg2);
        word2 = load<U32>(arg3, 0);
        word2 = load<U32>(word2, 36);
        word1 = reinterpret_cast<U32(*)(U32)>(word2)(arg3);
        goto done4;
    }
    word1 = arg2;
    arg3 = values1686(arg4);
    word2 = arg3;
    word3 = load<U32>(arg3, 0);
    word3 = load<U32>(word3, 44);
    reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
    store<U32>(frame, 104, load<U32>(arg2, 0));
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(arg3, 0);
    word3 = load<U32>(word3, 32);
    reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
    owners601(value13, arg2);
    word1 = releasetextbuffer(arg2);
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(arg3, 0);
    word3 = load<U32>(word3, 28);
    reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
    owners601(value15, arg2);
    word1 = releasetextbuffer(arg2);
    word3 = load<U32>(arg3, 0);
    word3 = load<U32>(word3, 12);
    store<U8>(frame, 103, reinterpret_cast<U32(*)(U32)>(word3)(arg3));
    word3 = load<U32>(arg3, 0);
    word3 = load<U32>(word3, 16);
    store<U8>(frame, 102, reinterpret_cast<U32(*)(U32)>(word3)(arg3));
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(arg3, 0);
    word3 = load<U32>(word3, 20);
    reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
    owners601(value19, arg2);
    word1 = releasetextbuffer(arg2);
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(arg3, 0);
    word3 = load<U32>(word3, 24);
    reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
    owners601(value16, arg2);
    word1 = releasetextbuffer(arg2);
    word2 = load<U32>(arg3, 0);
    word2 = load<U32>(word2, 36);
    word1 = reinterpret_cast<U32(*)(U32)>(word2)(arg3);
done4:;
    store<U32>(word0, 20, word1);
    clientmem::popframe(arg2, 16);
    store<U32>(arg10, 0, load<U32>(arg9, 0));
    value21 = arg5 & 512u;
    value22 = value21 >> 9;
    arg3 = load<U32>(frame, 20);
    value23 = U32(load<U8>(frame, 107));
    value24 = U32(load<U8>(frame, 102));
    value25 = U32(load<U8>(frame, 103));
    arg4 = 0u;
    arg11 = 0u;
repeat6:;
    if (arg4 == 4u) goto done11;
    if (!(values602(arg1, (frame + 536u)))) goto done11;
    arg2 = 0u;
    switch (U32(load<S8>(((frame + 104u) + arg4), 0u))) {
        case 0: goto done16;
        case 1: goto done17;
        case 2: goto done13;
        case 3: goto done14;
        case 4: goto done12;
        default: goto done7;
    }
done17:;
    if (arg4 == 3u) goto done7;
    arg2 = load<U32>(arg1, 0);
    arg5 = load<U32>(arg2, 12);
    word0 = arg5;
    if (word0 == load<U32>(arg2, 16)) {
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 36);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
        goto done18;
    }
    word0 = load<U8>(arg5, 0);
done18:;
    arg2 = U32(S32((word0 << 24)) >> (24 & 31));
    arg5 = load<U32>(arg8, 8);
    if (S32(arg2) >= 0) {
        word0 = (load<U32>((arg5 + ((arg2 & 255u) << 2)), 0u)) & 1u;
        goto done20;
    }
    word0 = 0u;
done20:;
    if (!(!word0)) {
        recordwriters1689((frame + 8u), arg1);
        appendtextbyte(value18, U32(load<S8>(frame, 8)));
        goto done15;
    }
    store<U32>(arg6, 0, (load<U32>(arg6, 0) | 4u));
    arg1 = 0u;
    goto done8;
done16:;
    if (arg4 == 3u) goto done7;
done15:;
repeat22:;
    if (!(values602(arg1, (frame + 536u)))) goto done7;
    arg2 = load<U32>(arg1, 0);
    arg5 = load<U32>(arg2, 12);
    word0 = arg5;
    if (word0 == load<U32>(arg2, 16)) {
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 36);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
        goto done23;
    }
    word0 = load<U8>(arg5, 0);
done23:;
    arg2 = U32(S32((word0 << 24)) >> (24 & 31));
    arg5 = load<U32>(arg8, 8);
    if (S32(arg2) >= 0) {
        word0 = (load<U32>((arg5 + ((arg2 & 255u) << 2)), 0u)) & 1u;
        goto done25;
    }
    word0 = 0u;
done25:;
    if (!word0) goto done7;
    recordwriters1689((frame + 8u), arg1);
    appendtextbyte(value18, U32(load<S8>(frame, 8)));
    goto repeat22;
done14:;
    if (!textview{value15}.size()) goto done26;
    arg2 = load<U32>(arg1, 0);
    arg5 = load<U32>(arg2, 12);
    word0 = arg5;
    if (word0 == load<U32>(arg2, 16)) {
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 36);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
        goto done27;
    }
    word0 = load<U8>(arg5, 0);
done27:;
    word1 = load<U32>(value15, 0);
    word3 = (U32(load<U8>(value15, 11)) & 128u) >> 7;
    word0 = (U32(S32((word0 << 24)) >> (24 & 31)) & 255u) != U32(load<U8>((word3 ? word1 : value15), 0u));
    if (word0) goto done26;
    word0 = recordreaders571(arg1);
    store<U8>(arg7, 0, 0u);
    word2 = load<U32>(value15, 4);
    arg2 = load<U8>(value15, 11);
    arg11 = U32(U32((((arg2 & 128u) >> 7) ? word2 : arg2) > 1u) ? value15 : arg11);
    goto done7;
done26:;
    if (!textview{value13}.size()) goto done29;
    arg2 = load<U32>(arg1, 0);
    arg5 = load<U32>(arg2, 12);
    word0 = arg5;
    if (word0 == load<U32>(arg2, 16)) {
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 36);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
        goto done30;
    }
    word0 = load<U8>(arg5, 0);
done30:;
    word1 = load<U32>(value13, 0);
    word3 = (U32(load<U8>(value13, 11)) & 128u) >> 7;
    word0 = (U32(S32((word0 << 24)) >> (24 & 31)) & 255u) != U32(load<U8>((word3 ? word1 : value13), 0u));
    if (word0) goto done29;
    word0 = recordreaders571(arg1);
    store<U8>(arg7, 0, 1u);
    word2 = load<U32>(value13, 4);
    arg2 = load<U8>(value13, 11);
    arg11 = U32(U32((((arg2 & 128u) >> 7) ? word2 : arg2) > 1u) ? value13 : arg11);
    goto done7;
done29:;
    arg2 = textview{value15}.size();
    word0 = arg2;
    if (!word0) goto done32;
    if (!textview{value13}.size()) goto done32;
    store<U32>(frame, 20, arg3);
    store<U32>(arg6, 0, (load<U32>(arg6, 0) | 4u));
    arg1 = 0u;
    goto done8;
done32:;
    arg5 = textview{value13}.size();
    word1 = arg5;
    if (!(arg2 | word1)) goto done7;
    store<U8>(arg7, 0, U32(!arg5));
    goto done7;
done13:;
    if (arg11) goto done33;
    if (arg4 < 2u) goto done33;
    if (U32(U32(arg4 == 2u) & U32(value23 != 0u)) | value22) goto done33;
    arg11 = 0u;
    goto done7;
done33:;
    store<U32>(frame, 8, recordwriters659(value16));
    if (!arg4) goto done34;
    if (U32(load<U8>((arg4 + frame), 103u)) > 1u) goto done34;
repeat35:;
    word0 = recordwriters809(value16);
    arg2 = load<U32>(frame, 8);
    word1 = arg2;
    if (word0 == word1) goto done36;
    arg5 = load<U32>(arg8, 8);
    arg2 = load<S8>(arg2, 0);
    word0 = arg2;
    if (S32(word0) >= 0) {
        word0 = (load<U32>((arg5 + ((arg2 & 255u) << 2)), 0u)) & 1u;
        goto done37;
    }
    word0 = 0u;
done37:;
    if (!word0) goto done36;
    store<U32>(frame, 8, (load<U32>(frame, 8) + 1u));
    goto repeat35;
done36:;
    arg2 = recordwriters659(value16);
    arg5 = load<U32>(frame, 8) - arg2;
    word0 = arg5;
    word1 = load<U32>(value18, 4);
    arg2 = load<U8>(value18, 11);
    word2 = arg2;
    if (word0 <= (((arg2 & 128u) >> 7) ? word1 : word2)) {
        value14 = recordwriters809(value18);
        arg2 = clientmem::pushframe(16);
        store<U32>(arg2, 8, value14);
        store<U32>(arg2, 8, (load<U32>(arg2, 8) - arg5));
        arg5 = load<U32>(arg2, 8);
        clientmem::popframe(arg2, 16);
        value14 = recordwriters809(value18);
        value20 = recordwriters659(value16);
        arg2 = clientmem::pushframe(16);
        store<U32>(arg2, 0, value20);
        store<U32>(arg2, 8, arg5);
    repeat39:;
        value20 = arg5 != value14;
        word0 = value20;
        if (!word0) goto done40;
        word0 = load<U8>(arg5, 0);
        word1 = load<U32>(arg2, 0);
        if (word0 != U32(load<U8>(word1, 0))) goto done40;
        store<U32>(arg2, 8, (load<U32>(arg2, 8) + 1u));
        store<U32>(arg2, 0, (load<U32>(arg2, 0) + 1u));
        arg5 = load<U32>(arg2, 8);
        goto repeat39;
    done40:;
        clientmem::popframe(arg2, 16);
        if (!value20) goto done34;
    }
    store<U32>(frame, 0, recordwriters659(value16));
    store<U32>(frame, 8, load<U32>(frame, 0));
done34:;
    store<U32>(frame, 0, load<U32>(frame, 8));
repeat41:;
    word0 = recordwriters809(value16);
    if (word0 == load<U32>(frame, 0)) goto done42;
    if (!(values602(arg1, (frame + 536u)))) goto done42;
    arg2 = load<U32>(arg1, 0);
    arg5 = load<U32>(arg2, 12);
    word0 = arg5;
    if (word0 == load<U32>(arg2, 16)) {
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 36);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
        goto done43;
    }
    word0 = load<U8>(arg5, 0);
done43:;
    word1 = load<U32>(frame, 0);
    word0 = (U32(S32((word0 << 24)) >> (24 & 31)) & 255u) != U32(load<U8>(word1, 0));
    if (word0) goto done42;
    word0 = recordreaders571(arg1);
    store<U32>(frame, 0, (load<U32>(frame, 0) + 1u));
    goto repeat41;
done42:;
    if (!value21) goto done7;
    word0 = recordwriters809(value16);
    if (word0 == load<U32>(frame, 0)) goto done7;
    store<U32>(frame, 20, arg3);
    store<U32>(arg6, 0, (load<U32>(arg6, 0) | 4u));
    arg1 = 0u;
    goto done8;
done12:;
repeat45:;
    if (!(values602(arg1, (frame + 536u)))) goto done46;
    arg5 = load<U32>(arg1, 0);
    value14 = load<U32>(arg5, 12);
    word0 = value14;
    if (word0 == load<U32>(arg5, 16)) {
        word1 = load<U32>(arg5, 0);
        word1 = load<U32>(word1, 36);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg5);
        goto done47;
    }
    word0 = load<U8>(value14, 0);
done47:;
    value14 = U32(S32((word0 << 24)) >> (24 & 31));
    arg5 = load<U32>(arg8, 8);
    if (S32(value14) >= 0) {
        word0 = (load<U32>((arg5 + ((value14 & 255u) << 2)), 0u)) & 64u;
        goto done50;
    }
    word0 = 0u;
done50:;
    if (!(!word0)) {
        arg5 = load<U32>(arg10, 0);
        word0 = arg5;
        if (word0 == load<U32>(frame, 532)) {
            indirect1688(arg9, arg10, (frame + 532u));
            arg5 = load<U32>(arg10, 0);
        }
        store<U32>(arg10, 0, (arg5 + 1u));
        store<U8>(arg5, 0, value14);
        word0 = arg2 + 1u;
        goto done49;
    }
    if (!textview{value19}.size()) goto done46;
    if (!arg2) goto done46;
    if ((value14 & 255u) != value24) goto done46;
    if (load<U32>(frame, 112) == value12) {
        indirect918(value17, (frame + 116u), (frame + 112u));
        value12 = load<U32>(frame, 116);
    }
    arg5 = value12 + 4u;
    store<U32>(frame, 116, arg5);
    store<U32>(value12, 0, arg2);
    value12 = arg5;
    word0 = 0u;
done49:;
    arg2 = word0;
    word0 = recordreaders571(arg1);
    goto repeat45;
done46:;
    if (load<U32>(value17, 0) == value12) goto done10;
    if (!arg2) goto done10;
    if (load<U32>(frame, 112) == value12) {
        indirect918(value17, (frame + 116u), (frame + 112u));
        value12 = load<U32>(frame, 116);
    }
    arg5 = value12 + 4u;
    store<U32>(frame, 116, arg5);
    store<U32>(value12, 0, arg2);
    goto done9;
done11:;
    store<U32>(frame, 20, arg3);
    if (!arg11) goto done55;
    arg2 = arg11;
    arg11 = 1u;
repeat56:;
    word1 = load<U32>(arg2, 4);
    arg3 = load<U8>(arg2, 11);
    word2 = arg3;
    if (arg11 >= (((arg3 & 128u) >> 7) ? word1 : word2)) goto done55;
    if (!(values553(arg1, (frame + 536u)))) {
        arg3 = load<U32>(arg1, 0);
        arg4 = load<U32>(arg3, 12);
        word0 = arg4;
        if (word0 == load<U32>(arg3, 16)) {
            word1 = load<U32>(arg3, 0);
            word1 = load<U32>(word1, 36);
            word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg3);
            goto done59;
        }
        word0 = load<U8>(arg4, 0);
    done59:;
        word0 = U32(S32((word0 << 24)) >> (24 & 31)) & 255u;
        word2 = load<U32>(arg2, 0);
        word4 = (U32(load<U8>(arg2, 11)) & 128u) >> 7;
        if (word0 == U32(load<U8>((arg11 + (word4 ? word2 : arg2)), 0u))) goto done57;
    }
    store<U32>(arg6, 0, (load<U32>(arg6, 0) | 4u));
    arg1 = 0u;
    goto done8;
done57:;
    word0 = recordreaders571(arg1);
    ++arg11;
    goto repeat56;
done55:;
    arg1 = 1u;
    arg2 = load<U32>(value17, 0);
    word0 = arg2;
    if (word0 == value12) goto done8;
    arg1 = 0u;
    store<U32>(frame, 8, 0u);
    recordwriters600(value19, arg2, value12, (frame + 8u));
    if (load<U32>(frame, 8)) {
        store<U32>(arg6, 0, (load<U32>(arg6, 0) | 4u));
        goto done8;
    }
    arg1 = 1u;
    goto done8;
done10:;
    arg5 = value12;
done9:;
    if (S32(arg3) <= 0) goto done62;
    if (!(values553(arg1, (frame + 536u)))) {
        arg2 = load<U32>(arg1, 0);
        value12 = load<U32>(arg2, 12);
        word0 = value12;
        if (word0 == load<U32>(arg2, 16)) {
            word1 = load<U32>(arg2, 0);
            word1 = load<U32>(word1, 36);
            word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
            goto done65;
        }
        word0 = load<U8>(value12, 0);
    done65:;
        if ((U32(S32((word0 << 24)) >> (24 & 31)) & 255u) == value25) goto done63;
    }
    store<U32>(frame, 20, arg3);
    store<U32>(arg6, 0, (load<U32>(arg6, 0) | 4u));
    arg1 = 0u;
    goto done8;
done63:;
repeat67:;
    arg2 = recordreaders571(arg1);
    if (S32(arg3) <= 0) {
        arg3 = 0u;
        goto done62;
    }
    if (!(values553(arg2, (frame + 536u)))) {
        value12 = load<U32>(arg2, 0);
        value14 = load<U32>(value12, 12);
        word0 = value14;
        if (word0 == load<U32>(value12, 16)) {
            word1 = load<U32>(value12, 0);
            word1 = load<U32>(word1, 36);
            word0 = reinterpret_cast<U32(*)(U32)>(word1)(value12);
            goto done71;
        }
        word0 = load<U8>(value14, 0);
    done71:;
        value12 = U32(S32((word0 << 24)) >> (24 & 31));
        value14 = load<U32>(arg8, 8);
        if (S32(value12) >= 0) {
            word0 = (load<U32>((value14 + ((value12 & 255u) << 2)), 0u)) & 64u;
            goto done73;
        }
        word0 = 0u;
    done73:;
        if (word0) goto done69;
    }
    store<U32>(frame, 20, arg3);
    store<U32>(arg6, 0, (load<U32>(arg6, 0) | 4u));
    arg1 = 0u;
    goto done8;
done69:;
    word0 = load<U32>(arg10, 0);
    if (word0 == load<U32>(frame, 532)) {
        indirect1688(arg9, arg10, (frame + 532u));
    }
    arg2 = load<U32>(arg2, 0);
    value12 = load<U32>(arg2, 12);
    word0 = value12;
    if (word0 == load<U32>(arg2, 16)) {
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 36);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
        goto done75;
    }
    word0 = load<U8>(value12, 0);
done75:;
    arg2 = U32(S32((word0 << 24)) >> (24 & 31));
    value12 = load<U32>(arg10, 0);
    store<U32>(arg10, 0, (value12 + 1u));
    store<U8>(value12, 0, arg2);
    --arg3;
    goto repeat67;
done62:;
    word0 = load<U32>(arg10, 0);
    if (word0 != load<U32>(arg9, 0)) {
        value12 = arg5;
        goto done7;
    }
    store<U32>(frame, 20, arg3);
    store<U32>(arg6, 0, (load<U32>(arg6, 0) | 4u));
    arg1 = 0u;
done8:;
    word0 = releasetextbuffer(value18);
    word0 = releasetextbuffer(value13);
    word0 = releasetextbuffer(value15);
    word0 = releasetextbuffer(value16);
    word0 = releasetextbuffer(value19);
    arg2 = load<U32>(value17, 0);
    store<U32>(value17, 0, 0u);
    if (arg2) {
        word0 = arg2;
        word1 = load<U32>(value17, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    goto done2;
done7:;
    ++arg4;
    goto repeat6;
done2:;
    clientmem::popframe(frame, 544);
    return arg1;
}

// 原函式 1696
void indirect1696(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 word1, word3;
    word3 = load<U32>(arg1, 8);
    word3 = load<U32>(word3, 4);
    arg1 = reinterpret_cast<U32(*)(U32)>(word3)((arg1 + 8u));
    arg1 = (indirect1116(arg3, arg4, arg1, (arg1 + 288u), arg6, arg5, 0u)) - arg1;
    if (S32(arg1) <= 287) {
        word1 = sdiv<S32>(arg1, 12u);
        store<U32>(arg2, 0, srem<S32>(word1, 12u));
    }
}

// 原函式 1697
void indirect1697(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 word1, word3;
    word3 = load<U32>(arg1, 8);
    word3 = load<U32>(word3, 0);
    arg1 = reinterpret_cast<U32(*)(U32)>(word3)((arg1 + 8u));
    arg1 = (indirect1116(arg3, arg4, arg1, (arg1 + 168u), arg6, arg5, 0u)) - arg1;
    if (S32(arg1) <= 167) {
        word1 = sdiv<S32>(arg1, 12u);
        store<U32>(arg2, 0, srem<S32>(word1, 7u));
    }
}

// 原函式 1699
void indirect1699(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 word1, word3;
    word3 = load<U32>(arg1, 8);
    word3 = load<U32>(word3, 4);
    arg1 = reinterpret_cast<U32(*)(U32)>(word3)((arg1 + 8u));
    arg1 = (indirect1118(arg3, arg4, arg1, (arg1 + 288u), arg6, arg5, 0u)) - arg1;
    if (S32(arg1) <= 287) {
        word1 = sdiv<S32>(arg1, 12u);
        store<U32>(arg2, 0, srem<S32>(word1, 12u));
    }
}

// 原函式 1700
void indirect1700(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 word1, word3;
    word3 = load<U32>(arg1, 8);
    word3 = load<U32>(word3, 0);
    arg1 = reinterpret_cast<U32(*)(U32)>(word3)((arg1 + 8u));
    arg1 = (indirect1118(arg3, arg4, arg1, (arg1 + 168u), arg6, arg5, 0u)) - arg1;
    if (S32(arg1) <= 167) {
        word1 = sdiv<S32>(arg1, 12u);
        store<U32>(arg2, 0, srem<S32>(word1, 7u));
    }
}

// 原函式 1701
void indirect1701(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7) {
    U32 value7 = 0, value8 = 0, value9 = 0, frame = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, word0, word1;
    U32 word2, word3, word4;
    frame = clientmem::pushframe(16);
    word0 = load<U32>(arg7, 0);
    value9 = values631(word0);
    word0 = frame;
    word1 = load<U32>(arg7, 0);
    value12 = values920(word1);
    arg7 = value12;
    word1 = arg7;
    word2 = load<U32>(arg7, 0);
    word2 = load<U32>(word2, 20);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg6, 0, arg4);
    value7 = arg1;
    arg7 = load<U8>(value7, 0);
    switch ((arg7 - 43u)) {
        case 0: goto done3;
        case 1: goto done2;
        case 2: goto done3;
        default: goto done2;
    }
done3:;
    word2 = load<U32>(value9, 0);
    word2 = load<U32>(word2, 44);
    arg7 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value9, U32(S32((arg7 << 24)) >> (24 & 31)));
    value7 = load<U32>(arg6, 0);
    store<U32>(arg6, 0, (value7 + 4u));
    store<U32>(value7, 0, arg7);
    value7 = arg1 + 1u;
done2:;
    arg7 = value7;
    word1 = arg7;
    if (S32((arg3 - word1)) < 2) goto done5;
    if (U32(load<U8>(value7, 0)) != 48u) goto done5;
    if ((U32(load<U8>(value7, 1)) | 32u) != 120u) goto done5;
    word2 = load<U32>(value9, 0);
    word2 = load<U32>(word2, 44);
    arg7 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value9, 48u);
    value8 = load<U32>(arg6, 0);
    store<U32>(arg6, 0, (value8 + 4u));
    store<U32>(value8, 0, arg7);
    word1 = load<S8>(value7, 1);
    word2 = load<U32>(value9, 0);
    word2 = load<U32>(word2, 44);
    arg7 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value9, word1);
    value8 = load<U32>(arg6, 0);
    store<U32>(arg6, 0, (value8 + 4u));
    store<U32>(value8, 0, arg7);
    value7 = value7 + 2u;
    arg7 = value7;
    word0 = arg7;
repeat6:;
    if (arg3 <= arg7) goto done4;
    value8 = U32(load<S8>(arg7, 0));
    word0 = owners505();
    if (!U32(U32((value8 - 48u) < 10u) | U32(((value8 | 32u) - 97u) < 6u))) goto done4;
    ++arg7;
    goto repeat6;
done5:;
repeat7:;
    if (arg3 <= arg7) goto done4;
    value8 = U32(load<S8>(arg7, 0));
    word0 = owners505();
    if ((value8 - 48u) >= 10u) goto done4;
    ++arg7;
    goto repeat7;
done4:;
    word0 = load<U32>(frame, 4);
    value8 = load<U8>(frame, 11);
    word1 = value8;
    if (!(((value8 & 128u) >> 7) ? word0 : word1)) {
        word3 = load<U32>(arg6, 0);
        word4 = load<U32>(value9, 0);
        word4 = load<U32>(word4, 48);
        word0 = reinterpret_cast<U32(*)(U32, U32, U32, U32)>(word4)(value9, value7, arg7, word3);
        store<U32>(arg6, 0, (load<U32>(arg6, 0) + ((arg7 - value7) << 2)));
        goto done8;
    }
    recordwriters862(value7, arg7);
    word1 = load<U32>(value12, 0);
    word1 = load<U32>(word1, 16);
    value14 = reinterpret_cast<U32(*)(U32)>(word1)(value12);
    value8 = value7;
repeat10:;
    if (arg7 <= value8) {
        recordwriters1117((arg4 + ((value7 - arg1) << 2)), load<U32>(arg6, 0));
        goto done11;
    }
    word1 = load<U32>(frame, 0);
    word3 = (U32(load<U8>(frame, 11)) & 128u) >> 7;
    if (S32(U32(load<S8>((value13 + (word3 ? word1 : frame)), 0u))) <= 0) goto done12;
    word2 = load<U32>(frame, 0);
    word4 = (U32(load<U8>(frame, 11)) & 128u) >> 7;
    if (value11 != U32(load<S8>((value13 + (word4 ? word2 : frame)), 0u))) goto done12;
    value11 = load<U32>(arg6, 0);
    store<U32>(arg6, 0, (value11 + 4u));
    store<U32>(value11, 0, value14);
    word2 = load<U32>(frame, 4);
    value11 = load<U8>(frame, 11);
    value13 = U32(value13 + U32(value13 < ((((value11 & 128u) >> 7) ? word2 : value11) - 1u)));
    value11 = 0u;
done12:;
    word1 = load<S8>(value8, 0);
    word2 = load<U32>(value9, 0);
    word2 = load<U32>(word2, 44);
    value15 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value9, word1);
    value16 = load<U32>(arg6, 0);
    store<U32>(arg6, 0, (value16 + 4u));
    store<U32>(value16, 0, value15);
    ++value8;
    ++value11;
    goto repeat10;
done11:;
done8:;
repeat15:;
    if (!(arg3 <= arg7)) {
        value7 = load<U8>(arg7, 0);
        word0 = value7;
        if (word0 != 46u) {
            word2 = load<U32>(value9, 0);
            word2 = load<U32>(word2, 44);
            value7 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value9, U32(S32((value7 << 24)) >> (24 & 31)));
            value8 = load<U32>(arg6, 0);
            store<U32>(arg6, 0, (value8 + 4u));
            store<U32>(value8, 0, value7);
            ++arg7;
            goto repeat15;
        }
        word1 = load<U32>(value12, 0);
        word1 = load<U32>(word1, 12);
        value7 = reinterpret_cast<U32(*)(U32)>(word1)(value12);
        value12 = load<U32>(arg6, 0);
        value8 = value12 + 4u;
        store<U32>(arg6, 0, value8);
        store<U32>(value12, 0, value7);
        ++arg7;
        goto done13;
    }
    value8 = load<U32>(arg6, 0);
done13:;
    word4 = load<U32>(value9, 0);
    word4 = load<U32>(word4, 48);
    word0 = reinterpret_cast<U32(*)(U32, U32, U32, U32)>(word4)(value9, arg7, arg3, value8);
    word0 = arg6;
    arg6 = load<U32>(arg6, 0) + ((arg3 - arg7) << 2);
    store<U32>(word0, 0, arg6);
    store<U32>(arg5, 0, U32(U32(arg2 == arg3) ? arg6 : (arg4 + ((arg2 - arg1) << 2))));
    word0 = releasetextbuffer(frame);
    clientmem::popframe(frame, 16);
}

// 原函式 1703
void indirect1703(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7) {
    U32 value7 = 0, value8 = 0, value9 = 0, frame = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, word0, word1;
    U32 word2, word3, word4;
    frame = clientmem::pushframe(16);
    word0 = load<U32>(arg7, 0);
    value9 = values618(word0);
    word0 = frame;
    word1 = load<U32>(arg7, 0);
    value12 = values922(word1);
    arg7 = value12;
    word1 = arg7;
    word2 = load<U32>(arg7, 0);
    word2 = load<U32>(word2, 20);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg6, 0, arg4);
    value7 = arg1;
    arg7 = load<U8>(value7, 0);
    switch ((arg7 - 43u)) {
        case 0: goto done3;
        case 1: goto done2;
        case 2: goto done3;
        default: goto done2;
    }
done3:;
    word2 = load<U32>(value9, 0);
    word2 = load<U32>(word2, 28);
    arg7 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value9, U32(S32((arg7 << 24)) >> (24 & 31)));
    value7 = load<U32>(arg6, 0);
    store<U32>(arg6, 0, (value7 + 1u));
    store<U8>(value7, 0, arg7);
    value7 = arg1 + 1u;
done2:;
    arg7 = value7;
    word1 = arg7;
    if (S32((arg3 - word1)) < 2) goto done5;
    if (U32(load<U8>(value7, 0)) != 48u) goto done5;
    if ((U32(load<U8>(value7, 1)) | 32u) != 120u) goto done5;
    word2 = load<U32>(value9, 0);
    word2 = load<U32>(word2, 28);
    arg7 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value9, 48u);
    value8 = load<U32>(arg6, 0);
    store<U32>(arg6, 0, (value8 + 1u));
    store<U8>(value8, 0, arg7);
    word1 = load<S8>(value7, 1);
    word2 = load<U32>(value9, 0);
    word2 = load<U32>(word2, 28);
    arg7 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value9, word1);
    value8 = load<U32>(arg6, 0);
    store<U32>(arg6, 0, (value8 + 1u));
    store<U8>(value8, 0, arg7);
    value7 = value7 + 2u;
    arg7 = value7;
    word0 = arg7;
repeat6:;
    if (arg3 <= arg7) goto done4;
    value8 = U32(load<S8>(arg7, 0));
    word0 = owners505();
    if (!U32(U32((value8 - 48u) < 10u) | U32(((value8 | 32u) - 97u) < 6u))) goto done4;
    ++arg7;
    goto repeat6;
done5:;
repeat7:;
    if (arg3 <= arg7) goto done4;
    value8 = U32(load<S8>(arg7, 0));
    word0 = owners505();
    if ((value8 - 48u) >= 10u) goto done4;
    ++arg7;
    goto repeat7;
done4:;
    word0 = load<U32>(frame, 4);
    value8 = load<U8>(frame, 11);
    word1 = value8;
    if (!(((value8 & 128u) >> 7) ? word0 : word1)) {
        word3 = load<U32>(arg6, 0);
        word4 = load<U32>(value9, 0);
        word4 = load<U32>(word4, 32);
        word0 = reinterpret_cast<U32(*)(U32, U32, U32, U32)>(word4)(value9, value7, arg7, word3);
        store<U32>(arg6, 0, (load<U32>(arg6, 0) + (arg7 - value7)));
        goto done8;
    }
    recordwriters862(value7, arg7);
    word1 = load<U32>(value12, 0);
    word1 = load<U32>(word1, 16);
    value14 = reinterpret_cast<U32(*)(U32)>(word1)(value12);
    value8 = value7;
repeat10:;
    if (arg7 <= value8) {
        recordwriters862((arg4 + (value7 - arg1)), load<U32>(arg6, 0));
        goto done11;
    }
    word1 = load<U32>(frame, 0);
    word3 = (U32(load<U8>(frame, 11)) & 128u) >> 7;
    if (S32(U32(load<S8>((value13 + (word3 ? word1 : frame)), 0u))) <= 0) goto done12;
    word2 = load<U32>(frame, 0);
    word4 = (U32(load<U8>(frame, 11)) & 128u) >> 7;
    if (value11 != U32(load<S8>((value13 + (word4 ? word2 : frame)), 0u))) goto done12;
    value11 = load<U32>(arg6, 0);
    store<U32>(arg6, 0, (value11 + 1u));
    store<U8>(value11, 0, value14);
    word2 = load<U32>(frame, 4);
    value11 = load<U8>(frame, 11);
    value13 = U32(value13 + U32(value13 < ((((value11 & 128u) >> 7) ? word2 : value11) - 1u)));
    value11 = 0u;
done12:;
    word1 = load<S8>(value8, 0);
    word2 = load<U32>(value9, 0);
    word2 = load<U32>(word2, 28);
    value15 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value9, word1);
    value16 = load<U32>(arg6, 0);
    store<U32>(arg6, 0, (value16 + 1u));
    store<U8>(value16, 0, value15);
    ++value8;
    ++value11;
    goto repeat10;
done11:;
done8:;
repeat13:;
    if (arg3 > arg7) {
        value7 = load<U8>(arg7, 0);
        word0 = value7;
        if (word0 != 46u) goto done14;
        word1 = load<U32>(value12, 0);
        word1 = load<U32>(word1, 12);
        value7 = reinterpret_cast<U32(*)(U32)>(word1)(value12);
        value8 = load<U32>(arg6, 0);
        store<U32>(arg6, 0, (value8 + 1u));
        store<U8>(value8, 0, value7);
        ++arg7;
    }
    word3 = load<U32>(arg6, 0);
    word4 = load<U32>(value9, 0);
    word4 = load<U32>(word4, 32);
    word0 = reinterpret_cast<U32(*)(U32, U32, U32, U32)>(word4)(value9, arg7, arg3, word3);
    word0 = arg6;
    arg6 = load<U32>(arg6, 0) + (arg3 - arg7);
    store<U32>(word0, 0, arg6);
    store<U32>(arg5, 0, U32(U32(arg2 == arg3) ? arg6 : (arg4 + (arg2 - arg1))));
    word0 = releasetextbuffer(frame);
    clientmem::popframe(frame, 16);
    return;
done14:;
    word2 = load<U32>(value9, 0);
    word2 = load<U32>(word2, 28);
    value7 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value9, U32(S32((value7 << 24)) >> (24 & 31)));
    value8 = load<U32>(arg6, 0);
    store<U32>(arg6, 0, (value8 + 1u));
    store<U8>(value8, 0, value7);
    ++arg7;
    goto repeat13;
    __builtin_unreachable();
}

// 原函式 1705
U32 indirect1705(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, word0, word1;
    U32 word2, word6, word7;
    arg1 = clientmem::pushframe(352);
    store<U32>(arg1, 336, arg3);
    store<U32>(arg1, 344, arg2);
    word0 = load<U32>(arg4, 4);
    value7 = values748(word0);
    word0 = load<U32>(arg4, 28);
    value6 = indirect1011(word0, (arg1 + 224u));
    indirect1009((arg1 + 208u), load<U32>(arg4, 28), (arg1 + 332u));
    arg2 = zerothreewords((arg1 + 192u));
    word0 = arg2;
    word1 = textview{arg2}.capacity();
    resizetext(word0, word1);
    arg4 = textview{arg2}.data();
    store<U32>(arg1, 188, arg4);
    store<U32>(arg1, 12, (arg1 + 16u));
    store<U32>(arg1, 8, 0u);
    value8 = load<U32>(arg1, 332);
repeat3:;
    if (!(values617((arg1 + 344u), (arg1 + 336u)))) goto done4;
    word0 = load<U32>(arg1, 188);
    arg3 = textview{arg2}.size();
    word2 = arg3;
    if (word0 == (arg4 + word2)) {
        resizetext(arg2, (arg3 << 1));
        word0 = arg2;
        word1 = textview{arg2}.capacity();
        resizetext(word0, word1);
        arg4 = textview{arg2}.data();
        store<U32>(arg1, 188, (arg4 + arg3));
    }
    arg3 = load<U32>(arg1, 344);
    value9 = load<U32>(arg3, 12);
    word0 = value9;
    if (word0 == load<U32>(arg3, 16)) {
        word1 = load<U32>(arg3, 0);
        word1 = load<U32>(word1, 36);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg3);
        goto done7;
    }
    word0 = load<U32>(value9, 0);
done7:;
    word6 = load<U32>(arg1, 212);
    word7 = load<U8>(arg1, 219);
    word0 = recordwriters919(word0, value7, arg4, (arg1 + 188u), (arg1 + 8u), value8, word6, word7, (arg1 + 16u), (arg1 + 12u), value6);
    if (word0) goto done4;
    word0 = recordreaders582((arg1 + 344u));
    goto repeat3;
done4:;
    arg3 = load<U32>(arg1, 12);
    if (!textview{arg1, 208}.size()) goto done9;
    if (S32((arg3 - (arg1 + 16u))) > 159) goto done9;
    store<U32>(arg3, 0, load<U32>(arg1, 8));
    arg3 = arg3 + 4u;
done9:;
    word2 = load<U32>(arg1, 188);
    store<U32>(arg6, 0, recordwriters1711(arg4, word2, arg5, value7));
    recordwriters600((arg1 + 208u), (arg1 + 16u), arg3, arg5);
    if (values564((arg1 + 344u), (arg1 + 336u))) {
        store<U32>(arg5, 0, (load<U32>(arg5, 0) | 2u));
    }
    arg3 = load<U32>(arg1, 344);
    word0 = releasetextbuffer(arg2);
    word0 = releasetextbuffer((arg1 + 208u));
    clientmem::popframe(arg1, 352);
    return arg3;
}

// 原函式 1712
U32 indirect1712(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, value8 = 0, word0, word1, word2;
    U32 word6, word7;
    value6 = load<U32>(arg4, 4);
    arg4 = load<U32>(arg4, 28);
    arg1 = clientmem::pushframe(240);
    store<U32>(arg1, 224, arg3);
    store<U32>(arg1, 232, arg2);
    value6 = values748(value6);
    indirect1012((arg1 + 208u), arg4, (arg1 + 223u));
    arg2 = zerothreewords((arg1 + 192u));
    word0 = arg2;
    word1 = textview{arg2}.capacity();
    resizetext(word0, word1);
    arg4 = textview{arg2}.data();
    store<U32>(arg1, 188, arg4);
    store<U32>(arg1, 12, (arg1 + 16u));
    store<U32>(arg1, 8, 0u);
    value7 = U32(load<S8>(arg1, 223));
repeat3:;
    if (!(values602((arg1 + 232u), (arg1 + 224u)))) goto done4;
    word0 = load<U32>(arg1, 188);
    arg3 = textview{arg2}.size();
    word2 = arg3;
    if (word0 == (arg4 + word2)) {
        resizetext(arg2, (arg3 << 1));
        word0 = arg2;
        word1 = textview{arg2}.capacity();
        resizetext(word0, word1);
        arg4 = textview{arg2}.data();
        store<U32>(arg1, 188, (arg4 + arg3));
    }
    arg3 = load<U32>(arg1, 232);
    value8 = load<U32>(arg3, 12);
    word0 = value8;
    if (word0 == load<U32>(arg3, 16)) {
        word1 = load<U32>(arg3, 0);
        word1 = load<U32>(word1, 36);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg3);
        goto done7;
    }
    word0 = load<U8>(value8, 0);
done7:;
    word0 = S32((word0 << 24)) >> (24 & 31);
    word6 = load<U32>(arg1, 212);
    word7 = load<U8>(arg1, 219);
    word0 = recordwriters921(word0, value6, arg4, (arg1 + 188u), (arg1 + 8u), value7, word6, word7, (arg1 + 16u), (arg1 + 12u), 4601936u);
    if (word0) goto done4;
    word0 = recordreaders571((arg1 + 232u));
    goto repeat3;
done4:;
    arg3 = load<U32>(arg1, 12);
    if (!textview{arg1, 208}.size()) goto done9;
    if (S32((arg3 - (arg1 + 16u))) > 159) goto done9;
    store<U32>(arg3, 0, load<U32>(arg1, 8));
    arg3 = arg3 + 4u;
done9:;
    word2 = load<U32>(arg1, 188);
    store<U32>(arg6, 0, recordwriters1711(arg4, word2, arg5, value6));
    recordwriters600((arg1 + 208u), (arg1 + 16u), arg3, arg5);
    if (values553((arg1 + 232u), (arg1 + 224u))) {
        store<U32>(arg5, 0, (load<U32>(arg5, 0) | 2u));
    }
    arg3 = load<U32>(arg1, 232);
    word0 = releasetextbuffer(arg2);
    word0 = releasetextbuffer((arg1 + 208u));
    clientmem::popframe(arg1, 240);
    return arg3;
}

// 原函式 1721
void indirect1721(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word2;
    value2 = load<U32>(arg1, 0);
    if (!value2) goto done2;
    value3 = load<U32>(value2, 24);
    if (value3 == load<U32>(value2, 28)) {
        word2 = load<U32>(value2, 0);
        word2 = load<U32>(word2, 52);
        word0 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
        goto done3;
    }
    store<U32>(value2, 24, (value3 + 4u));
    store<U32>(value3, 0, arg2);
    word0 = arg2;
done3:;
    if (word0 != 4294967295u) goto done2;
    store<U32>(arg1, 0, 0u);
done2:;
}

// 原函式 1722
U32 indirect1722(U32 input) {
    U32 value1 = 0, word1;
    value1 = load<U32>(input, 12);
    if (value1 == load<U32>(input, 16)) {
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 40);
        return reinterpret_cast<U32(*)(U32)>(word1)(input);
    }
    store<U32>(input, 12, (value1 + 4u));
    return load<U32>(value1, 0);
}

// 原函式 1723
U32 indirect1723(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    value1 = load<U32>(input, 0);
    if (value1) {
        value2 = load<U32>(value1, 12);
        if (value2 == load<U32>(value1, 16)) {
            word1 = load<U32>(value1, 0);
            word1 = load<U32>(word1, 36);
            word0 = reinterpret_cast<U32(*)(U32)>(word1)(value1);
            goto done3;
        }
        word0 = load<U32>(value2, 0);
    done3:;
        if (word0 != 4294967295u) {
            return U32(!load<U32>(input, 0));
        }
        store<U32>(input, 0, 0u);
    }
    return 1u;
}

// 原函式 1726
U32 indirect1726(U32 arg1, U32 arg2) {
    U32 value2 = 0, word2;
    value2 = load<U32>(arg1, 24);
    if (value2 == load<U32>(arg1, 28)) {
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 52);
        return (reinterpret_cast<U32(*)(U32, U32)>(word2)(arg1, (arg2 & 255u)));
    }
    store<U32>(arg1, 24, (value2 + 1u));
    store<U8>(value2, 0, arg2);
    return (arg2 & 255u);
}

// 原函式 1727
U32 indirect1727(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    value1 = load<U32>(input, 0);
    if (value1) {
        value2 = load<U32>(value1, 12);
        if (value2 == load<U32>(value1, 16)) {
            word1 = load<U32>(value1, 0);
            word1 = load<U32>(word1, 36);
            word0 = reinterpret_cast<U32(*)(U32)>(word1)(value1);
            goto done3;
        }
        word0 = load<U8>(value2, 0);
    done3:;
        if (word0 != 4294967295u) {
            return U32(!load<U32>(input, 0));
        }
        store<U32>(input, 0, 0u);
    }
    return 1u;
}

// 原函式 1728
U32 indirect1728(U32 input) {
    U32 value1 = 0, word1;
    value1 = load<U32>(input, 12);
    if (value1 == load<U32>(input, 16)) {
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 40);
        return reinterpret_cast<U32(*)(U32)>(word1)(input);
    }
    store<U32>(input, 12, (value1 + 1u));
    return U32(load<U8>(value1, 0));
}

// 原函式 1731
void indirect1731(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, word0, word1;
    frame = clientmem::pushframe(16);
    word1 = load<U32>(input, 0) - 12u;
    word0 = input + load<U32>(word1, 0);
    if (load<U32>(word0, 24)) {
        value2 = recordwriters728((frame + 8u), input);
        if (!load<U8>(value2, 0)) goto done3;
        word1 = load<U32>(input, 0) - 12u;
        word0 = input + load<U32>(word1, 0);
        value3 = load<U32>(word0, 24);
        word0 = value3;
        word1 = load<U32>(value3, 0);
        word1 = load<U32>(word1, 24);
        if (reinterpret_cast<U32(*)(U32)>(word1)(word0) != 4294967295u) goto done3;
        word1 = load<U32>(input, 0) - 12u;
        recordreaders672((input + load<U32>(word1, 0)), 1u);
    done3:;
        indirect726(value2);
    }
    clientmem::popframe(frame, 16);
}

// 原函式 1738
void indirect1738(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    switch ((arg2 - 9u)) {
        case 0: goto done14;
        case 1: goto done4;
        case 2: goto done3;
        case 3: goto done2;
        case 4: goto done4;
        case 5: goto done3;
        case 6: goto done12;
        case 7: goto done11;
        case 8: goto done10;
        case 9: goto done9;
        case 10: goto done2;
        case 11: goto done3;
        case 12: goto done2;
        case 13: goto done2;
        case 14: goto done4;
        case 15: goto done3;
        case 16: goto done7;
        case 17: goto done6;
        default: goto done5;
    }
done14:;
    arg2 = load<U32>(arg3, 0);
    store<U32>(arg3, 0, (arg2 + 4u));
    store<U32>(arg1, 0, load<U32>(arg2, 0));
    return;
done12:;
    arg2 = load<U32>(arg3, 0);
    store<U32>(arg3, 0, (arg2 + 4u));
    store<U64>(arg1, 0, U64(load<S16>(arg2, 0)));
    return;
done11:;
    arg2 = load<U32>(arg3, 0);
    store<U32>(arg3, 0, (arg2 + 4u));
    store<U64>(arg1, 0, U64(load<U16>(arg2, 0)));
    return;
done10:;
    arg2 = load<U32>(arg3, 0);
    store<U32>(arg3, 0, (arg2 + 4u));
    store<U64>(arg1, 0, U64(load<S8>(arg2, 0)));
    return;
done9:;
    arg2 = load<U32>(arg3, 0);
    store<U32>(arg3, 0, (arg2 + 4u));
    store<U64>(arg1, 0, U64(load<U8>(arg2, 0)));
    return;
done7:;
    arg2 = (load<U32>(arg3, 0) + 7u) & 4294967288u;
    store<U32>(arg3, 0, (arg2 + 8u));
    store<F64>(arg1, 0, load<F64>(arg2, 0));
    return;
done6:;
    reinterpret_cast<void(*)(U32, U32)>(arg4)(arg1, arg3);
done5:;
    return;
done4:;
    arg2 = load<U32>(arg3, 0);
    store<U32>(arg3, 0, (arg2 + 4u));
    store<U64>(arg1, 0, U64(load<S32>(arg2, 0)));
    return;
done3:;
    arg2 = load<U32>(arg3, 0);
    store<U32>(arg3, 0, (arg2 + 4u));
    store<U64>(arg1, 0, U64(load<U32>(arg2, 0)));
    return;
done2:;
    arg2 = (load<U32>(arg3, 0) + 7u) & 4294967288u;
    store<U32>(arg3, 0, (arg2 + 8u));
    store<U64>(arg1, 0, load<U64>(arg2, 0));
}

// 原函式 1740
U32 indirect1740(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7) {
    U32 value7 = 0, frame = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    U32 word0, word1;
    U64 value25 = 0;
    F64 decimal1;
    frame = clientmem::pushframe(80);
    store<U32>(frame, 76, arg2);
    value23 = frame + 55u;
    value18 = frame + 56u;
repeat6:;
    value12 = arg2;
    if (S32(value7) > S32((value14 ^ 2147483647u))) goto done5;
    value14 = value7 + value14;
    value7 = value12;
    value9 = load<U8>(value7, 0);
    if (!value9) goto branch10;
repeat11:;
    arg2 = value9 & 255u;
    if (!arg2) {
        arg2 = value7;
        goto done13;
    }
    if (arg2 != 37u) goto done12;
    value9 = value7;
    do {
        if (U32(load<U8>(value9, 1)) != 37u) {
            arg2 = value9;
            goto done13;
        }
        ++value7;
        value11 = U32(load<U8>(value9, 2));
        arg2 = value9 + 2u;
        value9 = arg2;
        word0 = value9;
    } while (value11 == 37u);
done13:;
    value7 = value7 - value12;
    word0 = value7;
    value24 = value14 ^ 2147483647u;
    if (S32(word0) > S32(value24)) goto done5;
    if (arg1) {
        recordreaders591(arg1, value12, value7);
    }
    if (value7) goto repeat6;
    store<U32>(frame, 76, arg2);
    value7 = arg2 + 1u;
    value15 = 4294967295u;
    value11 = load<S8>(arg2, 1);
    if ((value11 - 48u) >= 10u) goto done18;
    if (U32(load<U8>(arg2, 2)) != 36u) goto done18;
    value7 = arg2 + 3u;
    value15 = value11 - 48u;
    value19 = 1u;
done18:;
    store<U32>(frame, 76, value7);
    value13 = 0u;
    value9 = load<S8>(value7, 0);
    arg2 = value9 - 32u;
    if (arg2 > 31u) {
        value11 = value7;
        goto done19;
    }
    value11 = value7;
    arg2 = 1u << (arg2 & 31);
    if (!(arg2 & 75913u)) goto done19;
    do {
        value11 = value7 + 1u;
        store<U32>(frame, 76, value11);
        value13 = arg2 | value13;
        value9 = load<S8>(value7, 1);
        arg2 = value9 - 32u;
        if (arg2 >= 32u) goto done19;
        value7 = value11;
        arg2 = 1u << (arg2 & 31);
        word0 = arg2;
    } while ((word0 & 75913u));
done19:;
    if (value9 == 42u) {
        arg2 = load<S8>(value11, 1);
        if ((arg2 - 48u) >= 10u) goto done25;
        if (U32(load<U8>(value11, 2)) != 36u) goto done25;
        store<U32>((((arg2 << 2) + arg5) - 192u), 0u, 10u);
        value9 = value11 + 3u;
        value19 = 1u;
        word0 = ((U32(load<S8>(value11, 1)) << 3) + arg4) - 384u;
        word0 = load<U32>(word0, 0);
        goto done24;
    done25:;
        if (value19) goto done9;
        value9 = value11 + 1u;
        if (!arg1) {
            store<U32>(frame, 76, value9);
            value19 = 0u;
            value16 = 0u;
            goto done22;
        }
        arg2 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, (arg2 + 4u));
        value19 = 0u;
        word0 = load<U32>(arg2, 0);
    done24:;
        value16 = word0;
        store<U32>(frame, 76, value9);
        if (S32(value16) >= 0) goto done22;
        value16 = 0u - value16;
        value13 = value13 | 8192u;
        goto done22;
    }
    value16 = recordwriters1739((frame + 76u));
    word0 = value16;
    if (S32(word0) < 0) goto done5;
    value9 = load<U32>(frame, 76);
done22:;
    value7 = 0u;
    value10 = 4294967295u;
    if (U32(load<U8>(value9, 0)) != 46u) {
        arg2 = value9;
        word0 = 0u;
        goto done27;
    }
    if (U32(load<U8>(value9, 1)) == 42u) {
        arg2 = load<S8>(value9, 2);
        if ((arg2 - 48u) >= 10u) goto done31;
        if (U32(load<U8>(value9, 3)) != 36u) goto done31;
        store<U32>((((arg2 << 2) + arg5) - 192u), 0u, 10u);
        arg2 = value9 + 4u;
        word0 = ((U32(load<S8>(value9, 2)) << 3) + arg4) - 384u;
        word0 = load<U32>(word0, 0);
        goto done30;
    done31:;
        if (value19) goto done9;
        arg2 = value9 + 2u;
        word0 = 0u;
        if (!arg1) goto done30;
        value11 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, (value11 + 4u));
        word0 = load<U32>(value11, 0);
    done30:;
        value10 = word0;
        store<U32>(frame, 76, arg2);
        word0 = (value10 ^ 4294967295u) >> 31;
        goto done27;
    }
    store<U32>(frame, 76, (value9 + 1u));
    value10 = recordwriters1739((frame + 76u));
    arg2 = load<U32>(frame, 76);
    word0 = 1u;
done27:;
    value20 = word0;
    do {
        value21 = value7;
        value11 = 28u;
        value17 = arg2;
        value7 = load<S8>(value17, 0);
        word0 = value7;
        if ((word0 - 123u) < 4294967238u) goto done4;
        arg2 = value17 + 1u;
        value7 = load<U8>(((value7 + (value21 * 58u)) + 4596527u), 0u);
        word0 = value7;
    } while ((word0 - 1u) < 8u);
    store<U32>(frame, 76, arg2);
    if (value7 != 27u) {
        if (!value7) goto done4;
        if (S32(value15) >= 0) {
            store<U32>((arg5 + (value15 << 2)), 0u, value7);
            store<U64>(frame, 64, (load<U64>((arg4 + (value15 << 3)), 0u)));
            goto done34;
        }
        if (!arg1) goto done7;
        indirect1738((frame + 64u), value7, arg3, arg7);
        goto done33;
    }
    if (S32(value15) >= 0) goto done4;
done34:;
    value7 = 0u;
    if (!arg1) goto repeat6;
done33:;
    value9 = value13 & 4294901759u;
    value13 = (value13 & 8192u) ? value9 : value13;
    value15 = 0u;
    value22 = 365021u;
    value11 = value18;
    value7 = load<S8>(value17, 0);
    value7 = value21 ? U32(U32((value7 & 15u) == 3u) ? (value7 & 4294967263u) : value7) : value7;
    switch ((value7 - 88u)) {
        case 0: goto done48;
        case 1: goto done8;
        case 2: goto done8;
        case 3: goto done8;
        case 4: goto done8;
        case 5: goto done8;
        case 6: goto done8;
        case 7: goto done8;
        case 8: goto done8;
        case 9: goto done38;
        case 10: goto done8;
        case 11: goto done37;
        case 12: goto done46;
        case 13: goto done38;
        case 14: goto done38;
        case 15: goto done38;
        case 16: goto done8;
        case 17: goto done46;
        case 18: goto done8;
        case 19: goto done8;
        case 20: goto done8;
        case 21: goto done8;
        case 22: goto done50;
        case 23: goto done47;
        case 24: goto done49;
        case 25: goto done8;
        case 26: goto done8;
        case 27: goto done43;
        case 28: goto done8;
        case 29: goto done51;
        case 30: goto done8;
        case 31: goto done8;
        case 32: goto done48;
        default: goto done52;
    }
done52:;
    switch ((value7 - 65u)) {
        case 0: goto done38;
        case 1: goto done8;
        case 2: goto done41;
        case 3: goto done8;
        case 4: goto done38;
        case 5: goto done38;
        case 6: goto done38;
        default: goto done53;
    }
done53:;
    if (value7 == 83u) goto done42;
    goto done8;
done51:;
    value25 = load<U64>(frame, 64);
    word0 = 365021u;
    goto done45;
done50:;
    value7 = 0u;
    switch ((value21 & 255u)) {
        case 0: goto done60;
        case 1: goto done59;
        case 2: goto done58;
        case 3: goto done57;
        case 4: goto done56;
        case 5: goto repeat6;
        case 6: goto done55;
        case 7: goto done54;
        default: goto repeat6;
    }
done60:;
    store<U32>(load<U32>(frame, 64), 0u, value14);
    goto repeat6;
done59:;
    store<U32>(load<U32>(frame, 64), 0u, value14);
    goto repeat6;
done58:;
    store<U64>(load<U32>(frame, 64), 0u, U64(S32(value14)));
    goto repeat6;
done57:;
    store<U16>(load<U32>(frame, 64), 0u, value14);
    goto repeat6;
done56:;
    store<U8>(load<U32>(frame, 64), 0u, value14);
    goto repeat6;
done55:;
    store<U32>(load<U32>(frame, 64), 0u, value14);
    goto repeat6;
done54:;
    store<U64>(load<U32>(frame, 64), 0u, U64(S32(value14)));
    goto repeat6;
done49:;
    value10 = U32(U32(value10 > 8u) ? value10 : 8u);
    value13 = value13 | 8u;
    value7 = 120u;
done48:;
    value12 = value18;
    value17 = value7 & 32u;
    value25 = load<U64>(frame, 64);
    if (!U32(!value25)) {
        do {
            --value12;
            store<U8>(value12, 0, (U32(load<U8>(((U32(value25) & 15u) + 4597056u), 0u)) | value17));
            value9 = U32(value25 > 15ull);
            value25 = value25 >> (4ull & 63);
        } while (value9);
    }
    if (!load<U64>(frame, 64)) goto done44;
    if (!(value13 & 8u)) goto done44;
    value22 = (value7 >> 4) + 365021u;
    value15 = 2u;
    goto done44;
done47:;
    value7 = value18;
    value25 = load<U64>(frame, 64);
    if (!U32(!value25)) {
        do {
            --value7;
            store<U8>(value7, 0, ((U32(value25) & 7u) | 48u));
            value12 = U32(value25 > 7ull);
            value25 = value25 >> (3ull & 63);
        } while (value12);
    }
    value12 = value7;
    if (!(value13 & 8u)) goto done44;
    value7 = value18 - value12;
    value10 = U32(U32(S32(value7) < S32(value10)) ? value10 : (value7 + 1u));
    goto done44;
done46:;
    value25 = load<U64>(frame, 64);
    if (S64(value25) < S64(0ull)) {
        value25 = 0ull - value25;
        store<U64>(frame, 64, value25);
        value15 = 1u;
        word0 = 365021u;
        goto done45;
    }
    if (value13 & 2048u) {
        value15 = 1u;
        word0 = 365022u;
        goto done45;
    }
    value15 = value13 & 1u;
    word0 = value15 ? 365023u : 365021u;
done45:;
    value22 = word0;
    value12 = recordwriters923(value25, value18);
done44:;
    if (U32(S32(value10) < 0) ? value20 : 0u) goto done5;
    value13 = value20 ? (value13 & 4294901759u) : value13;
    value25 = load<U64>(frame, 64);
    if (value25 != 0ull) goto done67;
    if (value10) goto done67;
    value12 = value18;
    value11 = value12;
    word0 = value11;
    value10 = 0u;
    goto done8;
done67:;
    value7 = U32(!value25) + (value18 - value12);
    value10 = U32(U32(S32(value7) < S32(value10)) ? value10 : value7);
    goto done8;
done43:;
    value7 = load<U32>(frame, 64);
    value12 = value7 ? value7 : 426004u;
    value7 = values1750(value12, U32(U32(value10 < 2147483647u) ? value10 : 2147483647u));
    value11 = value7 + value12;
    if (S32(value10) >= 0) {
        value13 = value9;
        value10 = value7;
        goto done8;
    }
    value13 = value9;
    value10 = value7;
    if (load<U8>(value11, 0)) goto done5;
    goto done8;
done42:;
    if (value10) {
        word0 = load<U32>(frame, 64);
        goto done40;
    }
    value7 = 0u;
    buffers603(arg1, 32u, value16, 0u, value13);
    goto done39;
done41:;
    store<U32>(frame, 12, 0u);
    store<U32>(frame, 8, load<U64>(frame, 64));
    value7 = frame + 8u;
    store<U32>(frame, 64, value7);
    value10 = 4294967295u;
    word0 = value7;
done40:;
    value9 = word0;
    value7 = 0u;
    do {
        value12 = load<U32>(value9, 0);
        word0 = value12;
        if (!word0) goto done70;
        value11 = values1737((frame + 4u), value12);
        value12 = S32(value11) < 0;
        if (value12) goto done72;
        if (value11 > (value10 - value7)) goto done72;
        value9 = value9 + 4u;
        value7 = value7 + value11;
        word1 = value7;
    } while (value10 > word1);
    goto done70;
done72:;
    if (!value12) {
    done70:;
        value11 = 61u;
        if (S32(value7) < 0) goto done4;
        buffers603(arg1, 32u, value16, value7, value13);
        if (!value7) {
            value7 = 0u;
            goto done39;
        }
        value11 = 0u;
        value9 = load<U32>(frame, 64);
        do {
            value12 = load<U32>(value9, 0);
            word0 = value12;
            if (!word0) goto done39;
            value12 = values1737((frame + 4u), value12);
            value11 = value12 + value11;
            if (value11 > value7) goto done39;
            recordreaders591(arg1, (frame + 4u), value12);
            value9 = value9 + 4u;
        } while (value7 > value11);
    done39:;
        buffers603(arg1, 32u, value16, value7, (value13 ^ 8192u));
        value7 = U32(U32(S32(value7) < S32(value16)) ? value16 : value7);
        goto repeat6;
    done38:;
        if (U32(S32(value10) < 0) ? value20 : 0u) goto done5;
        value11 = 61u;
        decimal1 = load<F64>(frame, 64);
        value7 = reinterpret_cast<U32(*)(U32, F64, U32, U32, U32, U32)>(arg6)(arg1, decimal1, value16, value10, value13, value7);
        word0 = value7;
        if (S32(word0) >= 0) goto repeat6;
        goto done4;
    done37:;
        store<U8>(frame, 55, load<U64>(frame, 64));
        value10 = 1u;
        value12 = value23;
        value13 = value9;
        goto done8;
    done12:;
        value9 = U32(load<U8>(value7, 1));
        ++value7;
        goto repeat11;
    branch10:;
        if (arg1) goto done2;
        if (!value19) goto done7;
        value7 = 1u;
        do {
            arg1 = load<U32>((arg5 + (value7 << 2)), 0u);
            if (!arg1) goto branch76;
            indirect1738((arg4 + (value7 << 3)), arg1, arg3, arg7);
            value14 = 1u;
            ++value7;
            word0 = value7;
        } while (word0 != 10u);
        goto done2;
    branch76:;
        value14 = 1u;
        if (value7 >= 10u) goto done2;
        do {
            if ((load<U32>((arg5 + (value7 << 2)), 0u))) goto done9;
            ++value7;
            word0 = value7;
        } while (word0 != 10u);
        goto done2;
    done9:;
        value11 = 28u;
        goto done4;
    done8:;
        value17 = value11 - value12;
        value9 = U32(S32(value10) > S32(value17)) ? value10 : value17;
        word0 = value9;
        if (S32(word0) > S32((value15 ^ 2147483647u))) goto done5;
        value11 = 61u;
        value10 = value9 + value15;
        value7 = U32(S32(value10) < S32(value16)) ? value16 : value10;
        word0 = value7;
        if (S32(word0) > S32(value24)) goto done4;
        buffers603(arg1, 32u, value7, value10, value13);
        recordreaders591(arg1, value22, value15);
        buffers603(arg1, 48u, value7, value10, (value13 ^ 65536u));
        buffers603(arg1, 48u, value9, value17, 0u);
        recordreaders591(arg1, value12, value17);
        buffers603(arg1, 32u, value7, value10, (value13 ^ 8192u));
        goto repeat6;
    done7:;
        value14 = 0u;
        goto done2;
    done5:;
        value11 = 61u;
    done4:;
        store<U32>(6568180u, 0, value11);
    }
    value14 = 4294967295u;
done2:;
    clientmem::popframe(frame, 80);
    return value14;
}

// 原函式 1741
U32 indirect1741(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 frame = 0, value6 = 0, value7 = 0, value8 = 0, word0, word3;
    frame = clientmem::pushframe(208);
    store<U32>(frame, 204, arg3);
    arg3 = frame + 160u;
    word0 = fillmemory(arg3, 0u, 40u);
    store<U32>(frame, 200, load<U32>(frame, 204));
    if (S32((indirect1740(0u, arg2, (frame + 200u), (frame + 80u), arg3, arg4, arg5))) < 0) {
        arg5 = 4294967295u;
        goto done2;
    }
    value6 = U32(S32(load<U32>(arg1, 76)) >= 0);
    value7 = load<U32>(arg1, 0);
    if (S32(load<U32>(arg1, 72)) <= 0) {
        store<U32>(arg1, 0, (value7 & 4294967263u));
    }
    if (!load<U32>(arg1, 48)) {
        store<U32>(arg1, 48, 80u);
        store<U32>(arg1, 28, 0u);
        store<U64>(arg1, 16, 0ull);
        value8 = load<U32>(arg1, 44);
        store<U32>(arg1, 44, frame);
        goto done7;
    }
    if (!(load<U32>(arg1, 16))) {
    done7:;
        word0 = 4294967295u;
        if (recordwriters1450(arg1)) goto done5;
    }
    word0 = indirect1740(arg1, arg2, (frame + 200u), (frame + 80u), (frame + 160u), arg4, arg5);
done5:;
    arg3 = word0;
    if (value8) {
        word3 = load<U32>(arg1, 36);
        word0 = reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(arg1, 0u, 0u);
        store<U32>(arg1, 48, 0u);
        store<U32>(arg1, 44, value8);
        store<U32>(arg1, 28, 0u);
        arg2 = load<U32>(arg1, 20);
        store<U64>(arg1, 16, 0ull);
        arg3 = arg2 ? arg3 : 4294967295u;
    }
    word0 = arg1;
    arg1 = load<U32>(arg1, 0);
    store<U32>(word0, 0, (arg1 | (value7 & 32u)));
    arg5 = (arg1 & 32u) ? 4294967295u : arg3;
    if (!value6) goto done2;
done2:;
    clientmem::popframe(frame, 208);
    return arg5;
}

// 原函式 1754
U64 indirect1754(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word2, word4, word1;
    U64 value3 = 0, wide1, wide0;
    value2 = load<U32>(input, 40);
    value1 = 1u;
    word0 = input;
    wide1 = 0ull;
    if (U32(load<U8>(input, 0)) & 128u) {
        word4 = load<U32>(input, 20);
        word4 = word4 == load<U32>(input, 28);
        word2 = word4 ? 1u : 2u;
        goto done3;
    }
    word2 = 1u;
done3:;
    value3 = reinterpret_cast<U64(*)(U32, U64, U32)>(value2)(word0, wide1, word2);
    if (S64(value3) < S64(0ull)) goto done2;
    wide0 = value3;
    value1 = load<U32>(input, 8);
    if (value1) {
        word1 = input + 4u;
        goto done4;
    }
    value1 = load<U32>(input, 28);
    if (!value1) goto done2;
    word1 = input + 20u;
done4:;
    value3 = wide0 + (U64(S32((load<U32>(word1, 0) - value1))));
done2:;
    return value3;
}

// 原函式 1755
U32 indirect1755(U32 arg1, U64 arg2, U32 arg3) {
    U32 value3 = 0, word0, word3;
    if (arg3 != 1u) goto done2;
    value3 = load<U32>(arg1, 8);
    if (!value3) goto done2;
    arg2 = arg2 - (U64(S32((value3 - load<U32>(arg1, 4)))));
done2:;
    word0 = load<U32>(arg1, 20);
    if (word0 != load<U32>(arg1, 28)) {
        word3 = load<U32>(arg1, 36);
        word0 = reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(arg1, 0u, 0u);
        if (!load<U32>(arg1, 20)) goto done3;
    }
    store<U32>(arg1, 28, 0u);
    store<U64>(arg1, 16, 0ull);
    word3 = load<U32>(arg1, 40);
    if (S64(reinterpret_cast<U64(*)(U32, U64, U32)>(word3)(arg1, arg2, arg3)) < S64(0ull)) goto done3;
    store<U64>(arg1, 4, 0ull);
    store<U32>(arg1, 0, (load<U32>(arg1, 0) & 4294967279u));
    return 0u;
done3:;
    return 4294967295u;
}

// 原函式 1760
U32 indirect1760(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, frame = 0, value12 = 0, value13 = 0, word0;
    U32 word1, word2;
    frame = clientmem::pushframe(16);
    if (!(arg3 ? arg2 : 0u)) {
        store<U32>(frame, 0, 369930u);
        sdlerror(399335u, frame);
        arg3 = 0u;
        goto done2;
    }
    value8 = load<U32>(arg2, 0);
    if (!value8) {
        value8 = load<U32>(arg1, 16);
    }
    value12 = load<U32>(arg2, 12);
    if (!value12) {
        value12 = load<U32>(arg1, 28);
    }
    value13 = (value8 >> 8) & 255u;
    value6 = load<U32>(arg1, 8);
repeat6:;
    if (value6) goto done7;
    value6 = 0u;
    value9 = load<U32>(6568176u, 0);
    value5 = load<U32>(value9, 28);
    if (!value5) goto done7;
    word0 = value9;
    word1 = arg1;
    word2 = value5;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    word0 = load<U32>(arg1, 12);
    recordwriters1761(word0, load<U32>(arg1, 8));
    value6 = load<U32>(arg1, 8);
done7:;
    if (S32(value4) >= S32(value6)) goto done11;
    value7 = load<U32>(arg1, 12);
    value9 = value4 * 20u;
    value5 = value7 + value9;
    value10 = load<U32>(value5, 4);
    if (value10) {
        if (S32(value10) < S32(load<U32>(arg2, 4))) goto done11;
    }
    value9 = value7 + value9;
    value7 = load<U32>(value9, 8);
    if (!value7) goto done10;
    if (S32(value7) >= S32(load<U32>(arg2, 8))) goto done10;
    if (!value10) goto done9;
    if (value10 != load<U32>(arg2, 4)) goto done9;
done11:;
    if (!value3) {
        arg3 = 0u;
        goto done2;
    done10:;
        if (!value3) {
            value3 = value5;
            ++value4;
            goto repeat6;
        }
        if (S32(load<U32>(value3, 4)) > S32(value10)) {
            value3 = value5;
            ++value4;
            goto repeat6;
        }
        if (S32(load<U32>(value3, 8)) > S32(value7)) {
            value3 = value5;
            ++value4;
            goto repeat6;
        }
        value7 = load<U32>(value5, 0);
        if (value7 != load<U32>(value3, 0)) {
            if (value7 == value8) {
                value3 = value5;
                ++value4;
                goto repeat6;
            }
            if (((value7 >> 8) & 255u) < value13) goto done9;
            if (((value7 ^ value8) & 251658240u)) goto done9;
            value3 = value5;
            ++value4;
            goto repeat6;
        }
        word2 = value5;
        value5 = load<U32>(value9, 12);
        word1 = U32(S32(value5) < S32(value12)) ? value3 : word2;
        word2 = value5 == load<U32>(value3, 12);
        value3 = word2 ? value3 : word1;
    done9:;
        ++value4;
        goto repeat6;
    }
    value4 = load<U32>(value3, 0);
    word0 = value4;
    if (!word0) {
        value4 = load<U32>(arg2, 0);
    }
    store<U32>(arg3, 0, value4);
    arg1 = load<U32>(value3, 4);
    if (!arg1) goto done20;
    value6 = load<U32>(value3, 8);
    if (!value6) goto done20;
    store<U32>(arg3, 4, arg1);
    arg1 = 1u;
    word0 = 1u;
    goto done19;
done20:;
    arg1 = load<U32>(arg2, 4);
    store<U32>(arg3, 4, arg1);
    value6 = load<U32>(arg2, 8);
    word0 = value6;
done19:;
    value5 = word0;
    store<U32>(arg3, 8, value6);
    word0 = arg3;
    value6 = load<U32>(value3, 12);
    if (value6) {
        word1 = value6;
        goto done21;
    }
    word1 = load<U32>(arg2, 12);
done21:;
    store<U32>(word0, 12, word1);
    store<U32>(arg3, 16, load<U32>(value3, 16));
    if (!value4) {
        store<U32>(arg3, 0, 370546692u);
    }
    if (!arg1) {
        store<U32>(arg3, 4, 640u);
    }
    if (value5) goto done2;
    store<U32>(arg3, 8, 480u);
done2:;
    clientmem::popframe(frame, 16);
    return arg3;
}

// 原函式 1762
U32 indirect1762(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 word0, word1, word4, word5;
    frame = clientmem::pushframe(800);
    store<U32>(frame, 540, 0u);
    store<U32>(frame, 544, 12324u);
    value3 = load<U32>(arg1, 408);
    store<U32>(frame, 552, 12323u);
    store<U32>(frame, 548, value3);
    value3 = load<U32>(arg1, 412);
    store<U32>(frame, 560, 12322u);
    store<U32>(frame, 556, value3);
    store<U32>(frame, 564, load<U32>(arg1, 416));
    if (arg2) {
        store<U64>(frame, 568, 53017076314151ull);
        word0 = 8u;
        goto done2;
    }
    word0 = 6u;
done2:;
    arg2 = word0;
    value3 = load<U32>(arg1, 420);
    if (value3) {
        value4 = arg2 << 2;
        value5 = frame + 544u;
        store<U32>((value4 + value5), 0u, 12321u);
        store<U32>(((value4 | 4u) + value5), 0u, value3);
        arg2 = arg2 + 2u;
    }
    value3 = load<U32>(arg1, 428);
    if (value3) {
        value4 = (frame + 544u) + (arg2 << 2);
        store<U32>(value4, 0, 12320u);
        store<U32>(value4, 4, value3);
        arg2 = arg2 + 2u;
    }
    value3 = load<U32>(arg1, 424);
    if (value3) {
        value4 = (frame + 544u) + (arg2 << 2);
        store<U32>(value4, 0, 12325u);
        store<U32>(value4, 4, value3);
        arg2 = arg2 + 2u;
    }
    value3 = load<U32>(arg1, 432);
    if (value3) {
        value4 = (frame + 544u) + (arg2 << 2);
        store<U32>(value4, 0, 12326u);
        store<U32>(value4, 4, value3);
        arg2 = arg2 + 2u;
    }
    value3 = load<U32>(arg1, 460);
    if (value3) {
        value4 = (frame + 544u) + (arg2 << 2);
        store<U32>(value4, 0, 12338u);
        store<U32>(value4, 4, value3);
        arg2 = arg2 + 2u;
    }
    value3 = load<U32>(arg1, 464);
    if (value3) {
        value4 = (frame + 544u) + (arg2 << 2);
        store<U32>(value4, 0, 12337u);
        store<U32>(value4, 4, value3);
        arg2 = arg2 + 2u;
    }
    value3 = load<U32>(arg1, 1076);
    word0 = value3;
    if (load<U32>(word0, 36)) {
        store<U64>(((frame + 544u) + (arg2 << 2)), 0u, 4294979635ull);
        arg2 = arg2 + 2u;
    }
    store<U32>(((frame + 544u) + (arg2 << 2)), 0u, 12352u);
    value4 = arg2 + 1u;
    if (load<U32>(arg1, 484) == 4u) {
        value3 = load<U32>(arg1, 472);
        word0 = value3;
        if (S32(word0) >= 3) {
            if (!(!strings926(arg1, 369364u))) {
                store<U32>(((frame + 544u) + (value4 << 2)), 0u, 64u);
                goto done12;
            }
            value3 = load<U32>(arg1, 472);
        }
        value4 = (frame + 544u) + (value4 << 2);
        if (S32(value3) >= 2) {
            store<U32>(value4, 0, 4u);
            goto done12;
        }
        store<U32>(value4, 0, 1u);
    done12:;
        value3 = load<U32>(arg1, 1076);
        word0 = 12448u;
        goto done10;
    }
    store<U32>(((frame + 544u) + (value4 << 2)), 0u, 8u);
    word0 = 12450u;
done10:;
    word1 = load<U32>(value3, 124);
    word0 = reinterpret_cast<U32(*)(U32)>(word1)(word0);
    value4 = arg2 + 2u;
    value5 = frame + 544u;
    word0 = value5;
    value3 = load<U32>(arg1, 1076);
    word1 = value3;
    if (load<U32>(word1, 20)) {
        store<U32>(((frame + 544u) + (value4 << 2)), 0u, 12339u);
        store<U32>(((arg2 << 2) + frame), 556u, load<U32>(value3, 20));
        word1 = arg2 + 4u;
        goto done16;
    }
    word1 = value4;
done16:;
    store<U32>((word0 + (word1 << 2)), 0u, 12344u);
    arg2 = 4294967295u;
    word0 = load<U32>(value3, 8);
    word5 = load<U32>(value3, 68);
    word0 = !(reinterpret_cast<U32(*)(U32, U32, U32, U32, U32)>(word5)(word0, value5, (frame + 16u), 128u, (frame + 540u)));
    if (word0) goto done17;
    value4 = load<U32>(frame, 540);
    if (!value4) goto done17;
    arg2 = load<U32>(arg1, 1076);
    word0 = arg2;
    if (!load<U32>(word0, 32)) {
        value10 = 1u;
        goto done18;
    }
    value10 = 1u;
    if (S32(value4) <= 0) goto done18;
    value3 = 0u;
    do {
        word0 = load<U32>(arg2, 8);
        word1 = load<U32>(((frame + 16u) + (value3 << 2)), 0u);
        word4 = load<U32>(arg2, 112);
        word0 = reinterpret_cast<U32(*)(U32, U32, U32, U32)>(word4)(word0, word1, 12334u, (frame + 536u));
        arg2 = load<U32>(arg1, 1076);
        word0 = load<U32>(arg2, 32);
        value10 = word0 != load<U32>(frame, 536);
        if (!value10) goto done21;
        ++value3;
        word0 = value3;
        value4 = load<U32>(frame, 540);
        word1 = value4;
    } while (S32(word0) < S32(word1));
    goto done18;
done21:;
    value4 = load<U32>(frame, 540);
done18:;
    value7 = 4294967295u;
    if (S32(value4) > 0) {
        value8 = 4294967295u;
        value4 = 4294967295u;
        do {
            arg2 = load<U32>(arg1, 1076);
            if (value10) goto done25;
            if (!load<U32>(arg2, 32)) goto done25;
            word0 = load<U32>(arg2, 8);
            word1 = load<U32>(((frame + 16u) + (value6 << 2)), 0u);
            word4 = load<U32>(arg2, 112);
            word0 = reinterpret_cast<U32(*)(U32, U32, U32, U32)>(word4)(word0, word1, 12334u, (frame + 12u));
            arg2 = load<U32>(arg1, 1076);
            word0 = load<U32>(arg2, 32);
            if (word0 != load<U32>(frame, 12)) goto done24;
        done25:;
            word0 = load<U32>(arg2, 8);
            value9 = (frame + 16u) + (value6 << 2);
            word1 = load<U32>(value9, 0);
            word4 = load<U32>(arg2, 112);
            word0 = reinterpret_cast<U32(*)(U32, U32, U32, U32)>(word4)(word0, word1, 12324u, (frame + 536u));
            value12 = 1u;
            if (load<U32>(frame, 536) != 8u) goto done26;
            arg2 = load<U32>(arg1, 1076);
            word0 = load<U32>(arg2, 8);
            word1 = load<U32>(value9, 0);
            word4 = load<U32>(arg2, 112);
            word0 = reinterpret_cast<U32(*)(U32, U32, U32, U32)>(word4)(word0, word1, 12323u, (frame + 536u));
            if (load<U32>(frame, 536) != 8u) goto done26;
            arg2 = load<U32>(arg1, 1076);
            word0 = load<U32>(arg2, 8);
            word1 = load<U32>(value9, 0);
            word4 = load<U32>(arg2, 112);
            word0 = reinterpret_cast<U32(*)(U32, U32, U32, U32)>(word4)(word0, word1, 12322u, (frame + 536u));
            value12 = U32(load<U32>(frame, 536) != 8u);
        done26:;
            arg2 = 0u;
            value3 = 0u;
            do {
                value5 = value3;
                value11 = value5 << 2;
                value3 = load<U32>((value11 + (frame + 544u)), 0u);
                word0 = value3;
                if (!(word0 != 12344u)) goto branch28;
                value11 = (frame + 544u) + (value11 | 4u);
                if (load<U32>(value11, 0) == 4294967295u) goto done29;
                if ((value3 - 12321u) > 5u) goto done29;
                value13 = load<U32>(arg1, 1076);
                word0 = load<U32>(value13, 8);
                word1 = load<U32>(value9, 0);
                word4 = load<U32>(value13, 112);
                word0 = reinterpret_cast<U32(*)(U32, U32, U32, U32)>(word4)(word0, word1, value3, (frame + 536u));
                word0 = load<U32>(frame, 536) + arg2;
                arg2 = word0 - load<U32>(value11, 0);
            done29:;
                value3 = value5 + 2u;
            } while (value5 < 61u);
        branch28:;
            if (!U32(U32(value4 != 4294967295u) & U32(S32(arg2) >= S32(value4)))) {
                word0 = load<U32>(arg1, 1076);
                store<U32>(word0, 12, load<U32>(value9, 0));
                value4 = arg2;
            }
            if (value12) goto done24;
            value3 = U32(value8 == 4294967295u) | U32(S32(arg2) < S32(value8));
            value7 = value3 ? value6 : value7;
            value8 = value3 ? arg2 : value8;
        done24:;
            ++value6;
            word0 = value6;
        } while (S32(word0) < S32(load<U32>(frame, 540)));
    }
    arg2 = 0u;
    word0 = load<U32>(arg1, 412);
    word1 = load<U32>(arg1, 416);
    if (S32((word0 + (word1 + load<U32>(arg1, 408)))) > 16) goto done17;
    if (value7 == 4294967295u) goto done17;
    word0 = load<U32>(arg1, 1076);
    store<U32>(word0, 12, (load<U32>(((frame + 16u) + (value7 << 2)), 0u)));
done17:;
    clientmem::popframe(frame, 800);
    return arg2;
}

// 原函式 1763
void indirect1763(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, word0, word1;
    U32 word2;
    frame = clientmem::pushframe(16);
    if (!input) {
        store<U32>(frame, 0, 399539u);
        sdlerror(399335u, frame);
        goto done2;
    }
    value1 = load<U32>(6567996u, 0);
    if (!value1) goto done9;
    do {
        if (!load<U32>(value1, 0)) goto branch11;
        value1 = load<U32>(value1, 8);
    } while (value1);
    goto done9;
branch11:;
    value2 = load<U32>(value1, 4);
    if (!value2) {
    done9:;
        word2 = clientstate::reallochook::get();
        value2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(0u, ((input << 3) + 36u));
        if (!value2) goto done7;
        value1 = 0u;
        clientstate::allocations::set((clientstate::allocations::get() + 1u));
        goto done6;
    }
    value1 = load<U32>(value2, 0);
    if (value1 >= input) goto done5;
    word2 = clientstate::reallochook::get();
    value2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, ((input << 3) + 36u));
    if (value2) goto done6;
done7:;
    sdlerror(363739u, 0u);
    goto done2;
done6:;
    value4 = input + 4u;
    store<U32>(value2, 0, value4);
    if (value1 < value4) {
        word0 = fillmemory(((value2 + (value1 << 3)) + 4u), 0u, ((value4 - value1) << 3));
    }
    value1 = load<U32>(6567996u, 0);
    if (!value1) goto done13;
    if (load<U32>(value1, 0)) {
        do {
            value1 = load<U32>(value1, 8);
            if (!value1) goto done13;
        } while (load<U32>(value1, 0));
    }
    store<U32>(value1, 4, value2);
    goto done5;
done13:;
    word1 = clientstate::allocatehook::get();
    value1 = reinterpret_cast<U32(*)(U32)>(word1)(12u);
    if (!(!value1)) {
        clientstate::allocations::set((clientstate::allocations::get() + 1u));
        store<U32>(value1, 4, value2);
        store<U32>(value1, 0, 0u);
        store<U32>(value1, 8, load<U32>(6567996u, 0));
        store<U32>(6567996u, 0, value1);
    done5:;
        store<U64>((((input << 3) + value2) - 4u), 0u, 0ull);
        goto done2;
    }
    sdlerror(363739u, 0u);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 1765
U32 indirect1765(U32 arg1, U32 arg2) {
    U32 value2 = 0, scratch3 = 0, value4 = 0, value5 = 0, scratch6 = 0, value7 = 0;
    U32 framebase;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, scratch12 = 0, value13 = 0;
    U32 frame = 0, scratch15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    U32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0;
    U32 value26 = 0, value27 = 0, value28 = 0, value29 = 0, value30 = 0, word0;
    U32 word1, word2, word3, word4;
    frame = clientmem::pushframe(80);
    if (!arg1) {
        store<U32>(frame, 0, 398489u);
        sdlerror(399335u, frame);
        goto done2;
    }
    value2 = load<U32>(arg2, 4);
    if (value2) {
        value7 = load<U32>(value2, 0);
        word0 = value7;
        if (S32(word0) <= 0) {
            value2 = 0u;
            goto done7;
        }
        scratch3 = load<U32>(value2, 4);
        value2 = 0u;
        do {
            value5 = scratch3 + (value2 << 2);
            word0 = value5;
            if (U32(load<U8>(word0, 0)) != 255u) goto done7;
            if (U32(load<U8>(value5, 1)) != 255u) goto done7;
            if (U32(load<U8>(value5, 2)) != 255u) goto done7;
            ++value2;
            word0 = value2;
        } while (word0 != value7);
        goto done5;
    done7:;
        if (value2 == value7) goto done5;
    }
    word0 = load<U8>(arg2, 8);
    word1 = load<U32>(arg2, 12);
    word2 = load<U32>(arg2, 16);
    word3 = load<U32>(arg2, 20);
    word4 = load<U32>(arg2, 24);
    value2 = values1338(word0, word1, word2, word3, word4);
    if (!value2) {
        sdlerror(371760u, 0u);
        goto done2;
    done5:;
        sdlerror(394139u, 0u);
        goto done2;
    }
    word0 = load<U32>(arg1, 8);
    word1 = load<U32>(arg1, 12);
    value9 = indirect1337(word0, word1, value2);
    if (!value9) {
        value9 = 0u;
        goto done2;
    }
    value2 = load<U32>(arg2, 4);
    word0 = value2;
    if (!word0) goto done11;
    word0 = load<U32>(value9, 4);
    value7 = load<U32>(word0, 4);
    word0 = value7;
    if (!word0) goto done11;
    word0 = load<U32>(value7, 4);
    word1 = load<U32>(value2, 4);
    word2 = load<U32>(value2, 0) << 2;
    word0 = copymemory(word0, word1, word2);
    word0 = load<U32>(value9, 4);
    word0 = load<U32>(word0, 4);
    word1 = load<U32>(arg2, 4);
    store<U32>(word0, 0, load<U32>(word1, 0));
done11:;
    value5 = load<U32>(arg1, 52);
    value22 = U32(load<U8>(value5, 79));
    value23 = U32(load<U8>(value5, 78));
    value24 = U32(load<U8>(value5, 77));
    value25 = U32(load<U8>(value5, 76));
    store<U32>(value5, 76, 4294967295u);
    value19 = load<U32>(value5, 68);
    store<U32>(value5, 68, (value19 & 24576u));
    value2 = load<U32>(value5, 0);
    word0 = value2;
    if (!word0) goto done12;
    value7 = load<U32>(value2, 32);
    word0 = value7;
    if (!word0) goto done12;
    if (value5 == load<U32>(value7, 0)) {
        word0 = value2 + 32u;
        goto done13;
    }
    do {
        value2 = value7;
        value7 = load<U32>(value2, 4);
        word0 = value7;
        if (!word0) goto done12;
    } while (load<U32>(value7, 0) != value5);
    word0 = value2 + 4u;
done13:;
    store<U32>(word0, 0, load<U32>(value7, 4));
    word0 = value7;
    word1 = clientstate::freehook::get();
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    clientstate::allocations::set((clientstate::allocations::get() - 1u));
done12:;
    store<U32>(value5, 0, 0u);
    store<U64>(value5, 80, 0ull);
    value2 = load<U32>((value5 + 64u), 0u);
    if (value2) {
        word0 = value2;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
    store<U32>(value5, 64, 0u);
    store<U64>(frame, 64, 0ull);
    store<U32>(frame, 72, load<U32>(arg1, 8));
    store<U32>(frame, 76, load<U32>(arg1, 12));
    value4 = load<U32>(arg1, 4);
    scratch3 = load<U32>(value4, 4);
    word0 = scratch3;
    if (!word0) {
        value18 = U32(!(value19 & 256u));
        value5 = 1u;
        value7 = 0u;
        scratch3 = 0u;
        goto done16;
    }
    if (!load<U32>(arg2, 24)) goto done20;
    value2 = 1u;
    value11 = load<U32>(scratch3, 0);
    if (S32(value11) <= 0) goto done20;
    value5 = load<U32>(scratch3, 4);
    value18 = load<U8>(value5, 3);
    if (!value18) {
        word0 = value18;
        goto done23;
    }
    if (value18 != 255u) goto done22;
    value2 = 0u;
    do {
        ++value2;
        word0 = value2;
        if (word0 == value11) goto done20;
    } while (U32(load<U8>((value5 + (value2 << 2)), 3u)) == 255u);
    word0 = 0u;
    if (!(S32(value2) >= S32(value11))) {
        value2 = 1u;
        if (value18) goto done22;
        word0 = 0u;
    done23:;
        value2 = word0;
        do {
            scratch6 = 1u;
            ++value2;
            word1 = value2;
            if (value11 == word1) {
                value2 = 0u;
                goto done21;
            }
        } while (!U32(load<U8>((value5 + (value2 << 2)), 3u)));
        value2 = U32(S32(value2) < S32(value11));
    done22:;
        scratch6 = value2 ^ 1u;
    done21:;
        value21 = scratch6 ^ 1u;
        value7 = 0u;
        if (!scratch6) {
            value11 = 0u;
            goto done18;
        }
        if (value2) {
            value11 = 0u;
            goto done18;
        }
        value7 = frame - ((value11 + 15u) & 4294967280u);
        stackptr = value7;
        value2 = 0u;
        if (value11 != 1u) {
            scratch6 = value11 & 1u;
            value8 = value11 & 4294967294u;
            do {
                scratch3 = value2 << 2;
                store<U8>((value2 + value7), 0u, U32(load<U8>((value5 + scratch3), 3u)));
                word0 = load<U32>(value4, 4);
                value5 = load<U32>(word0, 4);
                store<U8>((value5 + scratch3), 3u, 255u);
                scratch3 = value2 | 1u;
                scratch15 = scratch3 << 2;
                store<U8>((value7 + scratch3), 0u, U32(load<U8>((value5 + scratch15), 3u)));
                scratch3 = load<U32>(value4, 4);
                value5 = load<U32>(scratch3, 4);
                store<U8>((scratch15 + value5), 3u, 255u);
                value2 = value2 + 2u;
                word0 = value2;
            } while (word0 != value8);
            if (!scratch6) goto done18;
            value18 = U32(load<U8>((value5 + (value2 << 2)), 3u));
        }
        store<U8>((value2 + value7), 0u, value18);
        scratch3 = load<U32>(value4, 4);
        store<U8>((load<U32>(scratch3, 4) + (value2 << 2)), 3u, 255u);
        goto done18;
    done20:;
        word0 = 0u;
    }
    value21 = word0;
    value7 = 0u;
    value11 = 0u;
done18:;
    value2 = value19 & 256u;
    value18 = U32(!value2);
    value5 = 1u;
    if (!value2) goto done16;
    if (!scratch3) goto done16;
    if (load<U32>(arg2, 4)) goto done16;
    word0 = load<U32>(scratch3, 4);
    word1 = load<U32>(arg1, 52);
    value2 = word0 + (load<U32>(word1, 72) << 2);
    value26 = U32(load<U8>(value2, 3));
    value5 = 0u;
    store<U8>(value2, 3, 0u);
    value21 = 1u;
done16:;
    value2 = load<U32>(arg1, 52);
    word0 = value2;
    if (load<U32>(word0, 0) != value9) goto done34;
    word0 = load<U32>(value9, 4);
    value4 = load<U32>(word0, 4);
    if (value4) {
        word0 = load<U32>(value2, 80);
        if (word0 != load<U32>(value4, 8)) goto done34;
    }
    if (!scratch3) goto done33;
    word0 = load<U32>(value2, 84);
    if (word0 == load<U32>(scratch3, 8)) goto done33;
done34:;
    scratch15 = clientmem::pushframe(1056);
    scratch6 = load<U32>(arg1, 52);
    if (U32(load<U8>(arg1, 0)) & 2u) {
        indirect814(arg1);
    }
    if (scratch6) {
        value2 = load<U32>(scratch6, 0);
        word0 = value2;
        if (!word0) goto done38;
        scratch3 = load<U32>(value2, 32);
        word0 = scratch3;
        if (!word0) goto done38;
        if (scratch6 == load<U32>(scratch3, 0)) {
            word0 = value2 + 32u;
            goto done39;
        }
        do {
            value2 = scratch3;
            scratch3 = load<U32>(value2, 4);
            word0 = scratch3;
            if (!word0) goto done38;
        } while (load<U32>(scratch3, 0) != scratch6);
        word0 = value2 + 4u;
    done39:;
        store<U32>(word0, 0, load<U32>(scratch3, 4));
        word0 = scratch3;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    done38:;
        store<U32>(scratch6, 0, 0u);
        store<U64>(scratch6, 80, 0ull);
        value2 = load<U32>((scratch6 + 64u), 0u);
        if (value2) {
            word0 = value2;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
        }
        store<U32>(scratch6, 64, 0u);
    }
    store<U32>(scratch6, 4, 0u);
    value2 = scratch6 + 4u;
    value4 = load<U32>(value9, 4);
    scratch12 = load<U32>(arg1, 4);
    scratch3 = load<U32>(scratch12, 0);
    word0 = scratch3;
    if (U32((scratch3 & 4026531840u) != 268435456u) ? word0 : 0u) goto done45;
    if ((((scratch3 >> 24) & 15u) - 1u) > 2u) goto done45;
    value8 = load<U32>(value4, 0);
    word0 = value8;
    if (U32((value8 & 4026531840u) != 268435456u) ? word0 : 0u) goto done46;
    scratch3 = 4294967295u;
    if ((((value8 >> 24) & 15u) - 1u) > 2u) goto done46;
    word1 = load<U32>(scratch12, 4);
    word2 = load<U32>(value4, 4);
    value8 = indirect1766(word1, word2, value2);
    store<U32>((scratch6 + 64u), 0u, value8);
    word1 = load<U32>(scratch6, 4);
    if (!(value8 ? 1u : word1)) goto done42;
    word0 = load<U8>(scratch12, 8);
    if (word0 == U32(load<U8>(value4, 8))) goto done44;
    store<U32>(value2, 0, 0u);
    goto done44;
done46:;
    value2 = load<U32>(arg1, 52);
    value27 = U32(load<U8>(value2, 79));
    value28 = U32(load<U8>(value2, 78));
    value29 = U32(load<U8>(value2, 77));
    value30 = U32(load<U8>(value2, 76));
    value16 = load<U32>(scratch12, 4);
    value2 = load<U8>(value4, 9);
    scratch3 = U32(value2 == 3u) ? 4u : value2;
    word2 = clientstate::callochook::get();
    value8 = reinterpret_cast<U32(*)(U32, U32)>(word2)((scratch3 ? 256u : 1u), (scratch3 ? scratch3 : 1u));
    if (value8) {
        clientstate::allocations::set((clientstate::allocations::get() + 1u));
        if (S32(load<U32>(value16, 0)) > 0) goto done47;
        store<U32>((scratch6 + 64u), 0u, value8);
        goto done44;
    }
    sdlerror(363739u, 0u);
    store<U32>((scratch6 + 64u), 0u, 0u);
    goto done43;
done47:;
    value2 = 0u;
repeat49:;
    value13 = load<U32>(value16, 4) + (value2 << 2);
    word0 = U32(load<U8>(value13, 3)) * value27;
    value20 = udiv(word0, 255u);
    word0 = U32(load<U8>(value13, 2)) * value28;
    value10 = udiv(word0, 255u);
    word0 = U32(load<U8>(value13, 1)) * value29;
    value17 = udiv(word0, 255u);
    word0 = U32(load<U8>(value13, 0)) * value30;
    value13 = udiv(word0, 255u);
    switch ((U32(load<U8>(value4, 9)) - 1u)) {
        case 0: goto done54;
        case 1: goto done53;
        case 2: goto done52;
        case 3: goto done51;
        default: goto done50;
    }
done54:;
    word1 = value17 >> (U32(load<U8>(value4, 29)) & 31);
    word1 = word1 << (U32(load<U8>(value4, 33)) & 31);
    word2 = value13 >> (U32(load<U8>(value4, 28)) & 31);
    word1 = word1 | (word2 << (U32(load<U8>(value4, 32)) & 31));
    word2 = value10 >> (U32(load<U8>(value4, 30)) & 31);
    word1 = word1 | (word2 << (U32(load<U8>(value4, 34)) & 31));
    word2 = value20 >> (U32(load<U8>(value4, 31)) & 31);
    store<U8>((value8 + (value2 * scratch3)), 0u, (word1 | (word2 << (U32(load<U8>(value4, 35)) & 31))));
    goto done50;
done53:;
    word1 = value17 >> (U32(load<U8>(value4, 29)) & 31);
    word1 = word1 << (U32(load<U8>(value4, 33)) & 31);
    word2 = value13 >> (U32(load<U8>(value4, 28)) & 31);
    word1 = word1 | (word2 << (U32(load<U8>(value4, 32)) & 31));
    word2 = value10 >> (U32(load<U8>(value4, 30)) & 31);
    word1 = word1 | (word2 << (U32(load<U8>(value4, 34)) & 31));
    word2 = value20 >> (U32(load<U8>(value4, 31)) & 31);
    store<U16>((value8 + (value2 * scratch3)), 0u, (word1 | (word2 << (U32(load<U8>(value4, 35)) & 31))));
    goto done50;
done52:;
    value20 = value8 + (value2 * scratch3);
    store<U8>((value20 + (U32(load<U8>(value4, 32)) >> 3)), 0u, value13);
    store<U8>((value20 + (U32(load<U8>(value4, 33)) >> 3)), 0u, value17);
    store<U8>((value20 + (U32(load<U8>(value4, 34)) >> 3)), 0u, value10);
    goto done50;
done51:;
    word1 = value17 >> (U32(load<U8>(value4, 29)) & 31);
    word1 = word1 << (U32(load<U8>(value4, 33)) & 31);
    word2 = value13 >> (U32(load<U8>(value4, 28)) & 31);
    word1 = word1 | (word2 << (U32(load<U8>(value4, 32)) & 31));
    word2 = value10 >> (U32(load<U8>(value4, 30)) & 31);
    word1 = word1 | (word2 << (U32(load<U8>(value4, 34)) & 31));
    word2 = value20 >> (U32(load<U8>(value4, 31)) & 31);
    store<U32>((value8 + (value2 * scratch3)), 0u, (word1 | (word2 << (U32(load<U8>(value4, 35)) & 31))));
done50:;
    ++value2;
    word0 = value2;
    if (S32(word0) < S32(load<U32>(value16, 0))) goto repeat49;
    store<U32>((scratch6 + 64u), 0u, value8);
    goto done44;
done45:;
    scratch3 = load<U32>(value4, 0);
    word0 = scratch3;
    if (U32((scratch3 & 4026531840u) != 268435456u) ? word0 : 0u) goto done55;
    if ((((scratch3 >> 24) & 15u) - 1u) > 2u) goto done55;
    value17 = load<U32>(value4, 4);
    store<U32>(scratch15, 1040, 256u);
    scratch3 = 0u;
    do {
        value8 = (scratch15 + 16u) + (scratch3 << 2);
        store<U8>(value8, 3, 255u);
        store<U8>(value8, 2, ((scratch3 & 3u) * 85u));
        value10 = scratch3 & 224u;
        store<U8>(value8, 0, (((value10 >> 6) | value10) | (value10 >> 3)));
        word0 = value8;
        value8 = (scratch3 << 3) & 224u;
        store<U8>(word0, 1, (((value8 >> 6) | value8) | (value8 >> 3)));
        ++scratch3;
        word0 = scratch3;
    } while (word0 != 256u);
    store<U32>(scratch15, 1044, (scratch15 + 16u));
    value8 = indirect1766((scratch15 + 1040u), value17, value2);
    store<U32>((scratch6 + 64u), 0u, value8);
    if (!load<U32>(scratch6, 4)) {
        scratch3 = 4294967295u;
        if (!value8) goto done42;
    }
    store<U32>(value2, 0, 0u);
    goto done44;
done55:;
    if (value4 != scratch12) goto done44;
    store<U32>(value2, 0, 1u);
done44:;
    store<U32>(scratch6, 0, value9);
    word1 = clientstate::allocatehook::get();
    value2 = reinterpret_cast<U32(*)(U32)>(word1)(8u);
    word0 = value2;
    if (!word0) {
        sdlerror(363739u, 0u);
        goto done58;
    }
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    store<U32>(value2, 0, scratch6);
    store<U32>(value2, 4, load<U32>(value9, 32));
    store<U32>(value9, 32, value2);
done58:;
    scratch3 = 0u;
    word0 = scratch6;
    value2 = load<U32>(value4, 4);
    if (value2) {
        word1 = load<U32>(value2, 8);
        goto done60;
    }
    word1 = 0u;
done60:;
    store<U32>(word0, 80, word1);
    word0 = scratch6;
    value2 = load<U32>(scratch12, 4);
    if (value2) {
        word1 = load<U32>(value2, 8);
        goto done61;
    }
    word1 = 0u;
done61:;
    store<U32>(word0, 84, word1);
    value8 = load<U32>(arg1, 52);
    scratch12 = load<U32>(value8, 0);
    value2 = load<U32>(scratch12, 4);
    word0 = value2;
    if (U32(load<U8>(word0, 8)) <= 7u) {
        value2 = load<U32>(scratch12, 32);
        word0 = value2;
        if (!word0) goto done63;
        if (value8 == load<U32>(value2, 0)) {
            word0 = scratch12 + 32u;
            goto done64;
        }
        do {
            scratch3 = value2;
            value2 = load<U32>(scratch3, 4);
            word0 = value2;
            if (!word0) goto done63;
        } while (load<U32>(value2, 0) != value8);
        word0 = scratch3 + 4u;
    done64:;
        store<U32>(word0, 0, load<U32>(value2, 4));
        word0 = value2;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    done63:;
        store<U32>(value8, 0, 0u);
        store<U64>(value8, 80, 0ull);
        value2 = load<U32>((value8 + 64u), 0u);
        if (value2) {
            word0 = value2;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
        }
        store<U32>(value8, 64, 0u);
        sdlerror(399797u, 0u);
        goto done43;
    }
    if (U32(load<U8>(arg1, 0)) & 2u) {
        indirect814(arg1);
        value2 = load<U32>(scratch12, 4);
    }
    store<U32>(value8, 8, 1447u);
    store<U32>(value8, 56, load<U32>(arg1, 4));
    value4 = load<U32>(arg1, 16);
    store<U32>(value8, 60, value2);
    store<U32>(value8, 28, value4);
    store<U32>(value8, 48, load<U32>(scratch12, 16));
    if (!(U32(load<U8>(value8, 69)) & 16u)) goto done68;
    if (indirect866(arg1)) goto done68;
    goto done42;
done68:;
    if (!load<U32>(value8, 4)) goto done71;
    if ((load<U32>(value8, 68) & 4294963199u)) goto done71;
    scratch3 = 1448u;
    goto done70;
done71:;
    scratch3 = 1449u;
    value4 = load<U32>(arg1, 4);
    if (U32(load<U8>(value4, 28)) > 8u) goto done70;
    value17 = load<U32>(scratch12, 4);
    if (U32(load<U8>(value17, 28)) > 8u) goto done70;
    if (U32(load<U8>(value4, 8)) > 7u) goto done74;
    value2 = load<U32>(value4, 0);
    word0 = value2;
    if (U32((value2 & 4026531840u) != 268435456u) ? word0 : 0u) goto done74;
    if ((((value2 >> 24) & 15u) - 1u) > 2u) goto done74;
    value4 = 0u;
    value2 = 0u;
    word0 = load<U32>(arg1, 4);
    switch ((U32(load<U8>(word0, 8)) - 1u)) {
        case 0: goto done77;
        case 1: goto done76;
        case 2: goto done76;
        case 3: goto done78;
        default: goto done76;
    }
done78:;
    scratch3 = load<U32>(arg1, 52);
    word0 = load<U32>(scratch3, 0);
    word0 = load<U32>(word0, 4);
    if (U32(load<U8>(word0, 9)) != 4u) goto done76;
    value2 = load<U32>(scratch3, 68) & 4294938623u;
    word0 = value2 ? U32(U32(value2 == 256u) ? 1441u : 0u) : 1442u;
    goto done75;
done77:;
    scratch3 = load<U32>(arg1, 52);
    word0 = load<U32>(scratch3, 0);
    scratch6 = load<U32>(word0, 4);
    if (U32(load<U8>(scratch6, 8)) >= 8u) {
        value4 = U32(load<U8>(scratch6, 9));
    }
    scratch3 = load<U32>(scratch3, 68) & 4294938623u;
    switch (scratch3) {
        case 0: goto done83;
        case 1: goto done76;
        case 2: goto done76;
        case 3: goto done76;
        case 4: goto done76;
        case 5: goto done76;
        case 6: goto done76;
        case 7: goto done76;
        case 8: goto done76;
        case 9: goto done76;
        case 10: goto done76;
        case 11: goto done76;
        case 12: goto done76;
        case 13: goto done76;
        case 14: goto done76;
        case 15: goto done76;
        case 16: goto done76;
        case 17: goto done76;
        case 18: goto done81;
        default: goto done84;
    }
done84:;
    switch ((scratch3 - 256u)) {
        case 0: goto done82;
        case 1: goto done76;
        case 2: goto done76;
        case 3: goto done76;
        case 4: goto done76;
        case 5: goto done76;
        case 6: goto done76;
        case 7: goto done76;
        case 8: goto done76;
        case 9: goto done76;
        case 10: goto done76;
        case 11: goto done76;
        case 12: goto done76;
        case 13: goto done76;
        case 14: goto done76;
        case 15: goto done76;
        case 16: goto done76;
        case 17: goto done76;
        case 18: goto done80;
        default: goto done76;
    }
done83:;
    word0 = load<U32>(((value4 << 2) + 4563712u), 0u);
    goto done75;
done82:;
    word0 = load<U32>(((value4 << 2) + 4563744u), 0u);
    goto done75;
done81:;
    word0 = U32(value4 > 1u) ? 1443u : 0u;
    goto done75;
done80:;
    value2 = U32(U32(value4 > 1u) ? 1444u : 0u);
done76:;
    word0 = value2;
done75:;
    scratch3 = word0;
    goto done73;
done74:;
    value2 = load<U8>(value4, 9);
    word0 = value2;
    if (word0 != 1u) goto done85;
    scratch3 = load<U32>(value4, 0);
    word0 = scratch3;
    if (U32((scratch3 & 4026531840u) != 268435456u) ? word0 : 0u) goto done85;
    if ((((scratch3 >> 24) & 15u) - 1u) > 2u) goto done85;
    value4 = 0u;
    value2 = 0u;
    scratch3 = load<U32>(arg1, 52);
    word0 = load<U32>(scratch3, 0);
    scratch6 = load<U32>(word0, 4);
    if (U32(load<U8>(scratch6, 8)) >= 8u) {
        value4 = U32(load<U8>(scratch6, 9));
    }
    scratch3 = load<U32>(scratch3, 68) & 4294938623u;
    switch (scratch3) {
        case 0: goto done92;
        case 1: goto done88;
        case 2: goto done88;
        case 3: goto done88;
        case 4: goto done88;
        case 5: goto done88;
        case 6: goto done88;
        case 7: goto done88;
        case 8: goto done88;
        case 9: goto done88;
        case 10: goto done88;
        case 11: goto done88;
        case 12: goto done88;
        case 13: goto done88;
        case 14: goto done88;
        case 15: goto done88;
        case 16: goto done88;
        case 17: goto done88;
        case 18: goto done90;
        default: goto done93;
    }
done93:;
    switch ((scratch3 - 256u)) {
        case 0: goto done91;
        case 1: goto done88;
        case 2: goto done88;
        case 3: goto done88;
        case 4: goto done88;
        case 5: goto done88;
        case 6: goto done88;
        case 7: goto done88;
        case 8: goto done88;
        case 9: goto done88;
        case 10: goto done88;
        case 11: goto done88;
        case 12: goto done88;
        case 13: goto done88;
        case 14: goto done88;
        case 15: goto done88;
        case 16: goto done88;
        case 17: goto done88;
        case 18: goto done89;
        default: goto done88;
    }
done92:;
    word0 = load<U32>(((value4 << 2) + 4563776u), 0u);
    goto done86;
done91:;
    word0 = load<U32>(((value4 << 2) + 4563808u), 0u);
    goto done86;
done90:;
    word0 = U32(value4 > 1u) ? 1445u : 0u;
    goto done86;
done89:;
    value2 = U32(U32(value4 > 1u) ? 1446u : 0u);
done88:;
    word0 = value2;
done86:;
    scratch3 = word0;
    goto done73;
done85:;
    value10 = load<U32>(arg1, 52);
    word0 = load<U32>(value10, 0);
    scratch6 = load<U32>(word0, 4);
    scratch3 = load<U32>(value8, 68);
    word0 = scratch3;
    if (!(word0 & 16u)) goto branch95;
    value13 = load<U32>(value10, 68) & 4294938623u;
    switch ((value13 - 16u)) {
        case 0: goto done97;
        case 1: goto done72;
        case 2: goto done96;
        default: goto done98;
    }
done98:;
    if (value13 != 274u) goto done72;
    if (load<U32>(value4, 24)) goto done72;
    scratch3 = 1450u;
    if (U32(load<U8>(scratch6, 9)) != 1u) goto done70;
    word2 = load<U32>(scratch6, 4);
    scratch3 = word2 ? 1451u : 1450u;
    goto done70;
done97:;
    scratch3 = 1452u;
    switch ((U32(load<U8>(scratch6, 9)) - 1u)) {
        case 0: goto done94;
        case 1: goto done100;
        case 2: goto done70;
        case 3: goto done99;
        default: goto done70;
    }
done100:;
    if (value2 != 4u) goto done70;
    if (load<U32>(value4, 24) != 4278190080u) goto done70;
    if (load<U32>(value4, 16) != 65280u) goto done70;
    if (load<U32>(value4, 12) == 255u) {
        if (load<U32>(scratch6, 12) == 31u) goto done101;
    }
    if (load<U32>(value4, 20) != 255u) goto done70;
    if (load<U32>(scratch6, 20) != 31u) goto done70;
done101:;
    value2 = load<U32>(scratch6, 16);
    scratch3 = U32(U32(value2 == 2016u) ? 1453u : U32(U32(value2 == 992u) ? 1454u : 1452u));
    goto done70;
done99:;
    scratch3 = load<U32>(value4, 12);
    word0 = scratch3;
    scratch12 = load<U32>(scratch6, 12);
    if (word0 != scratch12) goto done104;
    word0 = load<U32>(value4, 16);
    if (word0 != load<U32>(scratch6, 16)) goto done104;
    word0 = load<U32>(value4, 20);
    if (word0 != load<U32>(scratch6, 20)) goto done104;
    if (value2 != 4u) goto done104;
    scratch3 = 1455u;
    if (load<U32>(value4, 24) != 4278190080u) goto done103;
    goto done70;
done104:;
    if (scratch3 != load<U32>(scratch6, 20)) goto done103;
    word0 = load<U32>(value4, 16);
    if (word0 != load<U32>(scratch6, 16)) goto done103;
    if (load<U32>(value4, 20) != scratch12) goto done103;
    if (value2 != 4u) goto done103;
    scratch3 = 1456u;
    if (load<U32>(value4, 24) == 4278190080u) goto done70;
done103:;
    scratch3 = 1452u;
    goto done70;
done96:;
    if (load<U32>(value4, 24)) goto done72;
    scratch3 = 1457u;
    switch ((U32(load<U8>(scratch6, 9)) - 1u)) {
        case 0: goto done107;
        case 1: goto done106;
        case 2: goto done70;
        case 3: goto done105;
        default: goto done70;
    }
done107:;
    word2 = load<U32>(scratch6, 4);
    scratch3 = word2 ? 1458u : 1457u;
    goto done70;
done106:;
    if (!load<U32>(value10, 4)) goto done70;
    value2 = load<U32>(scratch6, 16);
    scratch3 = U32(U32(value2 == 2016u) ? 1459u : U32(U32(value2 == 992u) ? 1460u : 1457u));
    goto done70;
done105:;
    scratch12 = load<U32>(value4, 12);
    if (scratch12 != load<U32>(scratch6, 12)) goto done108;
    value10 = load<U32>(value4, 16);
    if (value10 != load<U32>(scratch6, 16)) goto done108;
    value4 = load<U32>(value4, 20);
    if (value4 != load<U32>(scratch6, 20)) goto done108;
    if (value2 != 4u) goto done108;
    scratch3 = 1461u;
    if (((value10 | scratch12) | value4) == 16777215u) goto done70;
done108:;
    scratch3 = 1457u;
    goto done70;
branch95:;
    value13 = load<U8>(scratch6, 8);
    if (value13 < 8u) goto done72;
    value16 = load<U32>(value10, 68) & 4294938623u;
    if (value16 != 256u) {
        if (value16) goto done72;
        if (value13 == 8u) {
            if (value2 != 4u) goto done111;
            value2 = load<U32>(value4, 12);
            word0 = value2;
            if (word0 != 1072693248u) {
                if (value2 != 16711680u) goto done111;
                if (load<U32>(value4, 16) != 65280u) goto done111;
                scratch3 = 1462u;
                if (load<U32>(value4, 20) != 255u) goto done111;
                goto done70;
            }
            if (load<U32>(value4, 16) != 1047552u) goto done111;
            scratch3 = 1463u;
            if (load<U32>(value4, 20) == 1023u) goto done70;
        done111:;
            scratch3 = 1464u;
            goto done70;
        }
        if (load<U32>(scratch6, 24)) {
            word2 = load<U32>(value4, 24);
            word0 = word2 ? 4u : 2u;
            goto done113;
        }
        word0 = 1u;
    done113:;
        value10 = word0;
        value17 = load<U32>(((value2 << 2) + 4563836u), 0u);
        value13 = load<U32>(value17, 12);
        if (!value13) {
            value2 = 0u;
            goto done114;
        }
        value2 = 0u;
        do {
            scratch3 = value17 + (value2 * 40u);
            value16 = load<U32>(scratch3, 0);
            word0 = value16 != load<U32>(value4, 12);
            if ((value16 ? word0 : 0u)) goto done117;
            value16 = load<U32>(scratch3, 4);
            word0 = value16 != load<U32>(value4, 16);
            if ((value16 ? word0 : 0u)) goto done117;
            value16 = load<U32>(scratch3, 8);
            word0 = value16 != load<U32>(value4, 20);
            if ((value16 ? word0 : 0u)) goto done117;
            value16 = load<U32>(scratch3, 16);
            word0 = value16 != load<U32>(scratch6, 12);
            if ((value16 ? word0 : 0u)) goto done117;
            value16 = load<U32>(scratch3, 20);
            word0 = value16 != load<U32>(scratch6, 16);
            if ((value16 ? word0 : 0u)) goto done117;
            value16 = load<U32>(scratch3, 24);
            word0 = value16 != load<U32>(scratch6, 20);
            if ((value16 ? word0 : 0u)) goto done117;
            if (value13 != U32(load<U8>(scratch6, 9))) goto done117;
            if ((load<U32>(scratch3, 36) & value10) != value10) goto done117;
            recordwriters928();
            recordwriters928();
            if (!load<U32>(scratch3, 28)) goto done114;
        done117:;
            ++value2;
            value13 = load<U32>((value17 + (value2 * 40u)), 12u);
        } while (value13);
    done114:;
        scratch3 = load<U32>((value17 + (value2 * 40u)), 32u);
        word0 = scratch3;
        if (word0 != 1465u) goto done73;
        scratch3 = 1466u;
        if (load<U32>(value4, 0) == 372711428u) goto done70;
        scratch3 = 1467u;
        if (load<U32>(scratch6, 0) == 372711428u) goto done70;
        if (U32(load<U8>(value4, 9)) != 4u) goto done118;
        if (U32(load<U8>(scratch6, 9)) != 4u) goto done118;
        word0 = load<U32>(value4, 12);
        if (word0 != load<U32>(scratch6, 12)) goto done118;
        word0 = load<U32>(value4, 16);
        if (word0 != load<U32>(scratch6, 16)) goto done118;
        word0 = load<U32>(value4, 20);
        if (word0 != load<U32>(scratch6, 20)) goto done118;
        scratch3 = 1468u;
        if (value10 != 4u) goto done70;
        word2 = load<U32>(value4, 24);
        word2 = word2 == load<U32>(scratch6, 24);
        scratch3 = word2 ? 1469u : 1470u;
        goto done70;
    done118:;
        scratch3 = U32(U32(value10 == 4u) ? 1470u : 1465u);
        goto done70;
    }
    if (value2 == 2u) {
        scratch3 = 1471u;
        if (load<U32>(value10, 4)) goto done70;
    }
    scratch3 = 1472u;
    if (U32(load<U8>(scratch6, 9)) == 1u) goto done70;
    if (load<U32>(value4, 24)) {
        scratch3 = 1473u;
        if (load<U32>(scratch6, 24)) goto done70;
    }
    scratch3 = 1474u;
    goto done70;
done94:;
    word2 = load<U32>(scratch6, 4);
    scratch3 = word2 ? 1475u : 1452u;
    goto done70;
done73:;
    if (scratch3) goto done70;
    scratch3 = load<U32>(value8, 68);
    value17 = load<U32>(scratch12, 4);
    value4 = load<U32>(arg1, 4);
done72:;
    value2 = 0u;
    value10 = load<U32>(value17, 0);
    value17 = load<U32>(value4, 0);
    if (load<U32>(4611672u, 0) != 2147483647u) goto done121;
    value4 = readenv(415137u);
    store<U32>(4611672u, 0, 0u);
    if (value4) {
        store<U32>(scratch15, 0, 4611672u);
        framebase = clientmem::pushframe(16);
        store<U32>(framebase, 12, scratch15);
        word0 = owners1341(value4, 367041u, scratch15);
        clientmem::popframe(framebase, 16);
        goto done121;
    }
    recordwriters928();
    recordwriters928();
    recordwriters928();
    recordwriters928();
    scratch6 = stackptr - 16u;
    value4 = load<U32>(4611668u, 0);
    if (value4 != 4294967295u) goto done123;
    if (!load<U8>(6567916u, 0)) {
        store<U8>(6567916u, 0, 1u);
    }
    value4 = 0u;
    store<U32>(4611664u, 0, 4u);
    store<U32>(4611668u, 0, 0u);
    store<U32>(scratch6, 12, 0u);
    if (!load<U32>(scratch6, 12)) goto done123;
    store<U32>(4611664u, 0, 16u);
    value4 = 2u;
    store<U32>(4611668u, 0, 2u);
done123:;
    if (!((value4 >> 1) & 1u)) goto done121;
    store<U32>(4611672u, 0, (load<U32>(4611672u, 0) | 16u));
done121:;
    scratch6 = scratch3 & 1011u;
    value13 = load<U32>(4611672u, 0);
    scratch3 = 1476u;
    do {
        value4 = value2 * 20u;
        if ((load<U32>((value4 + 4573040u), 0u)) != value17) goto done126;
        if ((load<U32>((value4 + 4573044u), 0u)) != value10) goto done126;
        if (((load<U32>((value4 + 4573048u), 0u)) & scratch6) != scratch6) goto done126;
        value4 = load<U32>((value4 + 4573052u), 0u);
        if ((value4 & value13) == value4) goto done70;
    done126:;
        ++value2;
        scratch3 = load<U32>(((value2 * 20u) + 4573056u), 0u);
    } while (scratch3);
    word0 = load<U32>(scratch12, 4);
    value2 = load<U32>(word0, 0);
    word0 = load<U32>(arg1, 4);
    scratch3 = load<U32>(word0, 0);
    word0 = scratch3;
    if (U32((scratch3 & 4026531840u) != 268435456u) ? word0 : 0u) goto done69;
    if ((((scratch3 >> 24) & 15u) - 1u) < 3u) goto done69;
    if (U32((value2 & 4026531840u) != 268435456u) ? value2 : 0u) goto done69;
    if ((((value2 >> 24) & 15u) - 1u) < 3u) goto done69;
    store<U32>(value8, 12, 1449u);
    scratch3 = 0u;
    goto done42;
done70:;
    store<U32>(value8, 12, scratch3);
    scratch3 = 0u;
    goto done42;
done69:;
    store<U32>(value8, 12, 0u);
    scratch3 = load<U32>(value8, 0);
    word0 = scratch3;
    if (!word0) goto done127;
    value2 = load<U32>(scratch3, 32);
    word0 = value2;
    if (!word0) goto done127;
    if (value8 == load<U32>(value2, 0)) {
        word0 = scratch3 + 32u;
        goto done128;
    }
    do {
        scratch3 = value2;
        value2 = load<U32>(scratch3, 4);
        word0 = value2;
        if (!word0) goto done127;
    } while (load<U32>(value2, 0) != value8);
    word0 = scratch3 + 4u;
done128:;
    store<U32>(word0, 0, load<U32>(value2, 4));
    word0 = value2;
    word1 = clientstate::freehook::get();
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    clientstate::allocations::set((clientstate::allocations::get() - 1u));
done127:;
    store<U32>(value8, 0, 0u);
    store<U64>(value8, 80, 0ull);
    value2 = load<U32>((value8 + 64u), 0u);
    if (value2) {
        word0 = value2;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
    store<U32>(value8, 64, 0u);
    sdlerror(399797u, 0u);
done43:;
    scratch3 = 4294967295u;
done42:;
    clientmem::popframe(scratch15, 1056);
    word0 = 4294967295u;
    if (!(S32(scratch3) < 0)) {
        value2 = load<U32>(arg1, 52);
    done33:;
        scratch3 = frame + 64u;
        word4 = load<U32>(value2, 8);
        word0 = reinterpret_cast<U32(*)(U32, U32, U32, U32)>(word4)(arg1, scratch3, value9, scratch3);
    }
    value4 = word0;
    if (!value5) {
        word0 = load<U32>(arg1, 4);
        word0 = load<U32>(word0, 4);
        word0 = load<U32>(word0, 4);
        word1 = load<U32>(arg1, 52);
        store<U8>((word0 + (load<U32>(word1, 72) << 2)), 3u, value26);
    }
    if (!value7) goto done132;
    if (S32(value11) <= 0) goto done132;
    word0 = load<U32>(arg1, 4);
    word0 = load<U32>(word0, 4);
    value5 = load<U32>(word0, 4);
    scratch3 = 0u;
    value2 = 0u;
    if ((value11 - 1u) >= 3u) {
        scratch6 = value11 & 4294967292u;
        do {
            store<U8>((value5 + (value2 << 2)), 3u, U32(load<U8>((value2 + value7), 0u)));
            value8 = value2 | 1u;
            store<U8>((value5 + (value8 << 2)), 3u, U32(load<U8>((value7 + value8), 0u)));
            value8 = value2 | 2u;
            store<U8>((value5 + (value8 << 2)), 3u, U32(load<U8>((value7 + value8), 0u)));
            value8 = value2 | 3u;
            store<U8>((value5 + (value8 << 2)), 3u, U32(load<U8>((value7 + value8), 0u)));
            value2 = value2 + 4u;
            word0 = value2;
        } while (word0 != scratch6);
    }
    scratch6 = value11 & 3u;
    if (!scratch6) goto done132;
    do {
        store<U8>((value5 + (value2 << 2)), 3u, U32(load<U8>((value2 + value7), 0u)));
        ++value2;
        ++scratch3;
        word0 = scratch3;
    } while (word0 != scratch6);
done132:;
    value2 = load<U32>(value9, 52);
    store<U8>(value2, 79, value22);
    store<U8>(value2, 78, value23);
    store<U8>(value2, 77, value24);
    store<U8>(value2, 76, value25);
    store<U32>(value2, 68, (value19 & 4294938351u));
    value5 = load<U32>(arg1, 52);
    store<U8>(value5, 79, value22);
    store<U8>(value5, 78, value23);
    store<U8>(value5, 77, value24);
    store<U8>(value5, 76, value25);
    store<U32>(value5, 68, value19);
    value2 = load<U32>(value5, 0);
    word0 = value2;
    if (!word0) goto done136;
    value7 = load<U32>(value2, 32);
    word0 = value7;
    if (!word0) goto done136;
    if (value5 == load<U32>(value7, 0)) {
        word0 = value2 + 32u;
        goto done137;
    }
    do {
        value2 = value7;
        value7 = load<U32>(value2, 4);
        word0 = value7;
        if (!word0) goto done136;
    } while (load<U32>(value7, 0) != value5);
    word0 = value2 + 4u;
done137:;
    store<U32>(word0, 0, load<U32>(value7, 4));
    word0 = value7;
    word1 = clientstate::freehook::get();
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    clientstate::allocations::set((clientstate::allocations::get() - 1u));
done136:;
    store<U32>(value5, 0, 0u);
    store<U64>(value5, 80, 0ull);
    value2 = load<U32>((value5 + 64u), 0u);
    if (value2) {
        word0 = value2;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
    store<U32>(value5, 64, 0u);
    if (S32(value4) < 0) {
        indirect715(value9);
        value9 = 0u;
        goto done2;
    }
    if (value18) goto done141;
    word0 = 0u;
    value2 = load<U32>(arg1, 4);
    value7 = load<U32>(value2, 4);
    word1 = value7;
    if (!word1) goto done142;
    value5 = load<U32>(arg2, 4);
    if (value5) {
        word0 = 0u;
        scratch3 = load<U32>(value7, 0);
        word1 = scratch3;
        if (S32(word1) > S32(load<U32>(value5, 0))) goto done142;
        word0 = 0u;
        word1 = load<U32>(value7, 4);
        word2 = load<U32>(value5, 4);
        if ((comparebytes(word1, word2, (scratch3 << 2)))) goto done142;
        word0 = load<U32>(arg1, 52);
        value2 = load<U32>(word0, 72);
        scratch3 = clientmem::pushframe(16);
        word0 = load<U32>(value9, 4);
        value7 = load<U32>(word0, 4);
        word0 = value7;
        if (!word0) goto done145;
        if (load<U32>(value7, 0) > value2) goto done145;
        store<U32>(scratch3, 0, 364292u);
        sdlerror(399335u, scratch3);
        goto done144;
    done145:;
        value5 = load<U32>(value9, 52);
        store<U32>(value5, 72, value2);
        value2 = load<U32>(value5, 68);
        value7 = value2 | 256u;
        store<U32>(value5, 68, value7);
        if (value2 == value7) goto done144;
        value7 = load<U32>(value5, 0);
        word0 = value7;
        if (!word0) goto done146;
        value2 = load<U32>(value7, 32);
        word0 = value2;
        if (!word0) goto done146;
        if (value5 == load<U32>(value2, 0)) {
            word0 = value7 + 32u;
            goto done147;
        }
        do {
            value7 = value2;
            value2 = load<U32>(value7, 4);
            word0 = value2;
            if (!word0) goto done146;
        } while (load<U32>(value2, 0) != value5);
        word0 = value7 + 4u;
    done147:;
        store<U32>(word0, 0, load<U32>(value2, 4));
        word0 = value2;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    done146:;
        store<U32>(value5, 0, 0u);
        store<U64>(value5, 80, 0ull);
        value2 = load<U32>((value5 + 64u), 0u);
        if (value2) {
            word0 = value2;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
        }
        store<U32>(value5, 64, 0u);
    done144:;
        clientmem::popframe(scratch3, 16);
        goto done141;
    }
    if (load<U32>(arg2, 24)) goto done141;
    word0 = 1u;
done142:;
    value4 = word0;
    store<U32>(frame, 60, 0u);
    word0 = load<U8>(value2, 8);
    word1 = load<U32>(value2, 12);
    word2 = load<U32>(value2, 16);
    word3 = load<U32>(value2, 20);
    word4 = load<U32>(value2, 24);
    value2 = values1338(word0, word1, word2, word3, word4);
    if (value2) {
        value2 = indirect1337(1u, 1u, value2);
        word0 = load<U32>(arg1, 4);
        value7 = load<U32>(word0, 4);
        word0 = value7;
        if (!word0) goto done150;
        if (!value2) goto done151;
        scratch3 = load<U32>(value2, 4);
        word0 = scratch3;
        if (!word0) {
            store<U32>(frame, 48, 371925u);
            sdlerror(399335u, (frame + 48u));
            goto done150;
        }
        word0 = load<U32>(value7, 0);
        if (S32(word0) > S32((1u << (U32(load<U8>(scratch3, 8)) & 31)))) {
            sdlerror(371806u, 0u);
            goto done150;
        }
        value5 = load<U32>(scratch3, 4);
        word1 = value5;
        if (value7 != word1) {
            if (!value5) goto done156;
            scratch6 = load<U32>(value5, 12);
            store<U32>(value5, 12, (scratch6 - 1u));
            if (S32(scratch6) > 1) goto done156;
            scratch6 = load<U32>(value5, 4);
            if (scratch6) {
                word0 = scratch6;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
            }
            word0 = value5;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
        done156:;
            store<U32>(scratch3, 4, value7);
            store<U32>(value7, 12, (load<U32>(value7, 12) + 1u));
        }
        scratch3 = load<U32>(value2, 52);
        word0 = scratch3;
        if (!word0) goto done150;
        value7 = load<U32>(scratch3, 0);
        word0 = value7;
        if (!word0) goto done158;
        value5 = load<U32>(value7, 32);
        word0 = value5;
        if (!word0) goto done158;
        if (scratch3 == load<U32>(value5, 0)) {
            word0 = value7 + 32u;
            goto done159;
        }
        do {
            value7 = value5;
            value5 = load<U32>(value7, 4);
            word0 = value5;
            if (!word0) goto done158;
        } while (load<U32>(value5, 0) != scratch3);
        word0 = value7 + 4u;
    done159:;
        store<U32>(word0, 0, load<U32>(value5, 4));
        word0 = value5;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    done158:;
        store<U32>(scratch3, 0, 0u);
        store<U64>(scratch3, 80, 0ull);
        value7 = load<U32>((scratch3 + 64u), 0u);
        if (value7) {
            word0 = value7;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
        }
        store<U32>(scratch3, 64, 0u);
        goto done150;
    }
    value2 = 0u;
    sdlerror(371760u, 0u);
    word0 = load<U32>(arg1, 4);
    if (!load<U32>(word0, 4)) goto done150;
done151:;
    store<U32>(frame, 32, 398464u);
    sdlerror(399335u, (frame + 32u));
    value2 = 0u;
done150:;
    word1 = load<U32>(arg1, 52);
    indirect1786(value2, load<U32>(word1, 72));
    value7 = load<U32>(value2, 52);
    store<U32>(value7, 68, (load<U32>(value7, 68) & 4294967039u));
    value7 = indirect1765(value2, arg2);
    word1 = load<U32>(value7, 20);
    word2 = load<U32>(value7, 4);
    word2 = load<U8>(word2, 9);
    word0 = copymemory((frame + 60u), word1, word2);
    indirect715(value2);
    indirect715(value7);
    value7 = load<U32>(frame, 60);
    word0 = load<U32>(value9, 4);
    value2 = load<U32>(word0, 4);
    word0 = value2;
    if (!word0) goto done163;
    if (load<U32>(value2, 0) > value7) goto done163;
    store<U32>(frame, 16, 364292u);
    sdlerror(399335u, (frame + 16u));
    goto done162;
done163:;
    value2 = load<U32>(value9, 52);
    store<U32>(value2, 72, value7);
    value7 = load<U32>(value2, 68);
    value5 = value7 | 256u;
    store<U32>(value2, 68, value5);
    if (value5 == value7) goto done162;
    indirect1767(value2);
done162:;
    if (value4) goto done141;
    scratch12 = clientmem::pushframe(16);
    word0 = load<U32>(value9, 52);
    if (!(U32(load<U8>(word0, 69)) & 1u)) goto done164;
    value2 = load<U32>(value9, 4);
    word0 = value2;
    if (!load<U32>(word0, 24)) goto done164;
    value7 = U32(load<U8>(value2, 9));
    value2 = load<U32>(value9, 28);
    if (value2) goto done165;
    value2 = 0u;
    if (!(U32(load<U8>(value9, 0)) & 2u)) goto done165;
    indirect814(value9);
    store<U32>(value9, 0, (load<U32>(value9, 0) | 2u));
    value2 = load<U32>(value9, 28);
done165:;
    value18 = value2 + 1u;
    store<U32>(value9, 28, value18);
    switch ((value7 - 2u)) {
        case 0: goto done168;
        case 1: goto done166;
        case 2: goto done167;
        default: goto done166;
    }
done168:;
    value8 = load<U32>(value9, 12);
    word0 = value8;
    if (!word0) goto done166;
    word0 = load<U32>(value9, 4);
    value11 = U32(load<U16>(word0, 24)) ^ 65535u;
    word1 = load<U32>(value9, 52);
    scratch6 = value11 & load<U32>(word1, 72);
    scratch3 = load<U32>(value9, 8);
    value4 = scratch3 & 4294967292u;
    value10 = scratch3 & 3u;
    value7 = load<U32>(value9, 20);
    word0 = load<U32>(value9, 16);
    value17 = sdiv<S32>(word0, 2u) << 1;
    value13 = U32((scratch3 - 1u) < 3u);
    do {
        --value8;
        if (!scratch3) goto done170;
        scratch15 = 0u;
        value2 = value7;
        value5 = scratch3;
        if (value10) {
            do {
                if (scratch6 == (value11 & U32(load<U16>(value2, 0)))) {
                    store<U16>(value2, 0, scratch6);
                }
                value2 = value2 + 2u;
                ++scratch15;
                word0 = scratch15;
            } while (word0 != value10);
            value5 = value4;
        }
        if (value13) goto done170;
        do {
            if (scratch6 == (value11 & U32(load<U16>(value2, 0)))) {
                store<U16>(value2, 0, scratch6);
            }
            if (scratch6 == (value11 & U32(load<U16>(value2, 2)))) {
                store<U16>(value2, 2, scratch6);
            }
            if (scratch6 == (value11 & U32(load<U16>(value2, 4)))) {
                store<U16>(value2, 4, scratch6);
            }
            value5 = value5 - 4u;
            if (scratch6 == (value11 & U32(load<U16>(value2, 6)))) {
                store<U16>(value2, 6, scratch6);
            }
            value2 = value2 + 8u;
        } while (value5);
    done170:;
        value7 = value7 + value17;
    } while (value8);
    goto done166;
done167:;
    value8 = load<U32>(value9, 12);
    word0 = value8;
    if (!word0) goto done166;
    word0 = load<U32>(value9, 4);
    value4 = load<U32>(word0, 24) ^ 4294967295u;
    word1 = load<U32>(value9, 52);
    scratch3 = value4 & load<U32>(word1, 72);
    value7 = load<U32>(value9, 20);
    do {
        --value8;
        value5 = load<U32>(value9, 8);
        word0 = value5;
        if (!word0) goto done180;
        scratch6 = value5 - 1u;
        value11 = value5 & 3u;
        if (!value11) {
            value2 = value7;
            goto done181;
        }
        value5 = value5 & 4294967292u;
        scratch15 = 0u;
        value2 = value7;
        do {
            if (scratch3 == (load<U32>(value2, 0) & value4)) {
                store<U32>(value2, 0, scratch3);
            }
            value2 = value2 + 4u;
            ++scratch15;
            word0 = scratch15;
        } while (word0 != value11);
    done181:;
        if (scratch6 < 3u) goto done180;
        do {
            if (scratch3 == (load<U32>(value2, 0) & value4)) {
                store<U32>(value2, 0, scratch3);
            }
            if (scratch3 == (load<U32>(value2, 4) & value4)) {
                store<U32>(value2, 4, scratch3);
            }
            if (scratch3 == (load<U32>(value2, 8) & value4)) {
                store<U32>(value2, 8, scratch3);
            }
            value5 = value5 - 4u;
            if (scratch3 == (load<U32>(value2, 12) & value4)) {
                store<U32>(value2, 12, scratch3);
            }
            value2 = value2 + 16u;
        } while (value5);
    done180:;
        word1 = load<U32>(value9, 16);
        value7 = value7 + (sdiv<S32>(word1, 4u) << 2);
    } while (value8);
    value18 = load<U32>(value9, 28);
done166:;
    if (!value18) goto done190;
    store<U32>(value9, 28, (value18 - 1u));
    if (S32(value18) > 1) goto done190;
    value2 = load<U32>(value9, 0);
    word0 = value2;
    if (!(word0 & 2u)) goto done190;
    store<U32>(value9, 0, (value2 & 4294967293u));
    word0 = indirect866(value9);
done190:;
    word0 = load<U32>(value9, 4);
    value2 = load<U32>(word0, 4);
    word0 = value2;
    if (!word0) goto done192;
    if (load<U32>(value2, 0)) goto done192;
    store<U32>(scratch12, 0, 364292u);
    sdlerror(399335u, scratch12);
    goto done191;
done192:;
    value5 = load<U32>(value9, 52);
    value2 = value5;
    word0 = value2;
    value2 = load<U32>(value2, 68);
    value7 = value2 & 4294967039u;
    store<U32>(word0, 68, value7);
    if (value2 == value7) goto done191;
    value7 = load<U32>(value5, 0);
    word0 = value7;
    if (!word0) goto done193;
    value2 = load<U32>(value7, 32);
    word0 = value2;
    if (!word0) goto done193;
    if (value5 == load<U32>(value2, 0)) {
        word0 = value7 + 32u;
        goto done194;
    }
    do {
        value7 = value2;
        value2 = load<U32>(value7, 4);
        word0 = value2;
        if (!word0) goto done193;
    } while (load<U32>(value2, 0) != value5);
    word0 = value7 + 4u;
done194:;
    store<U32>(word0, 0, load<U32>(value2, 4));
    word0 = value2;
    word1 = clientstate::freehook::get();
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    clientstate::allocations::set((clientstate::allocations::get() - 1u));
done193:;
    store<U32>(value5, 0, 0u);
    store<U64>(value5, 80, 0ull);
    value2 = load<U32>((value5 + 64u), 0u);
    if (value2) {
        word0 = value2;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
    store<U32>(value5, 64, 0u);
done191:;
    value5 = load<U32>(value9, 52);
    value2 = value5;
    word0 = value2;
    value2 = load<U32>(value2, 68);
    value7 = (value2 & 4294967055u) | 16u;
    store<U32>(word0, 68, value7);
    if (value2 == value7) goto done164;
    value7 = load<U32>(value5, 0);
    word0 = value7;
    if (!word0) goto done197;
    value2 = load<U32>(value7, 32);
    word0 = value2;
    if (!word0) goto done197;
    if (value5 == load<U32>(value2, 0)) {
        word0 = value7 + 32u;
        goto done198;
    }
    do {
        value7 = value2;
        value2 = load<U32>(value7, 4);
        word0 = value2;
        if (!word0) goto done197;
    } while (load<U32>(value2, 0) != value5);
    word0 = value7 + 4u;
done198:;
    store<U32>(word0, 0, load<U32>(value2, 4));
    word0 = value2;
    word1 = clientstate::freehook::get();
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    clientstate::allocations::set((clientstate::allocations::get() - 1u));
done197:;
    store<U32>(value5, 0, 0u);
    store<U64>(value5, 80, 0ull);
    value2 = load<U32>((value5 + 64u), 0u);
    if (value2) {
        word0 = value2;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
    store<U32>(value5, 64, 0u);
done164:;
    clientmem::popframe(scratch12, 16);
done141:;
    word0 = value9;
    scratch3 = load<U32>(arg1, 44);
    word1 = scratch3;
    if (S32(word1) <= 0) goto done203;
    value4 = load<U32>(arg1, 48);
    if (S32(value4) <= 0) goto done203;
    value2 = load<U32>(value9, 8);
    word1 = value2;
    if (S32(word1) <= 0) goto done203;
    value7 = load<U32>(value9, 12);
    word1 = value7;
    if (!(S32(word1) > 0)) {
    done203:;
        store<U32>(value9, 44, 0u);
        word1 = 0u;
        goto done201;
    }
    value5 = load<U32>(arg1, 36);
    scratch6 = U32(S32(value5) > 0) ? value5 : 0u;
    store<U32>(value9, 36, scratch6);
    value5 = scratch3 + value5;
    store<U32>(value9, 44, U32(U32(U32(S32(value2) < S32(value5)) ? value2 : value5) - scratch6));
    value2 = load<U32>(arg1, 40);
    value5 = U32(S32(value2) > 0) ? value2 : 0u;
    store<U32>(value9, 40, value5);
    value2 = value2 + value4;
    word1 = U32(U32(S32(value2) > S32(value7)) ? value7 : value2) - value5;
done201:;
    store<U32>(word0, 48, word1);
    word0 = load<U32>(arg1, 4);
    if (load<U32>(word0, 24)) {
        if (load<U32>(arg2, 24)) goto done205;
    }
    if (value21) {
        if ((load<U32>(arg2, 24) | (value19 & 2u))) goto done205;
        goto done204;
    }
    if (!(value19 & 2u)) goto done204;
done205:;
    arg2 = load<U32>(value9, 52);
    arg1 = arg2;
    word0 = arg1;
    arg1 = load<U32>(arg1, 68);
    value2 = (arg1 & 4294967055u) | 16u;
    store<U32>(word0, 68, value2);
    if (arg1 == value2) goto done204;
    arg1 = load<U32>(arg2, 0);
    if (!arg1) goto done208;
    value2 = load<U32>(arg1, 32);
    word0 = value2;
    if (!word0) goto done208;
    if (arg2 == load<U32>(value2, 0)) {
        word0 = arg1 + 32u;
        goto done209;
    }
    do {
        arg1 = value2;
        value2 = load<U32>(arg1, 4);
        word0 = value2;
        if (!word0) goto done208;
    } while (load<U32>(value2, 0) != arg2);
    word0 = arg1 + 4u;
done209:;
    store<U32>(word0, 0, load<U32>(value2, 4));
    word0 = value2;
    word1 = clientstate::freehook::get();
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    clientstate::allocations::set((clientstate::allocations::get() - 1u));
done208:;
    store<U32>(arg2, 0, 0u);
    store<U64>(arg2, 80, 0ull);
    arg1 = load<U32>((arg2 + 64u), 0u);
    if (arg1) {
        word0 = arg1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
    store<U32>(arg2, 64, 0u);
done204:;
    if (!(value19 & 4096u)) goto done2;
    arg2 = load<U32>(value9, 52);
    arg1 = arg2;
    word0 = arg1;
    arg1 = load<U32>(arg1, 68);
    value2 = arg1 | 4096u;
    store<U32>(word0, 68, value2);
    if (arg1 == value2) goto done2;
    arg1 = load<U32>(arg2, 0);
    if (!arg1) goto done212;
    value2 = load<U32>(arg1, 32);
    word0 = value2;
    if (!word0) goto done212;
    if (arg2 == load<U32>(value2, 0)) {
        word0 = arg1 + 32u;
        goto done213;
    }
    do {
        arg1 = value2;
        value2 = load<U32>(arg1, 4);
        word0 = value2;
        if (!word0) goto done212;
    } while (load<U32>(value2, 0) != arg2);
    word0 = arg1 + 4u;
done213:;
    store<U32>(word0, 0, load<U32>(value2, 4));
    word0 = value2;
    word1 = clientstate::freehook::get();
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    clientstate::allocations::set((clientstate::allocations::get() - 1u));
done212:;
    store<U32>(arg2, 0, 0u);
    store<U64>(arg2, 80, 0ull);
    arg1 = load<U32>((arg2 + 64u), 0u);
    if (arg1) {
        word0 = arg1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
    store<U32>(arg2, 64, 0u);
done2:;
    clientmem::popframe(frame, 80);
    return value9;
}

// 原函式 1766
U32 indirect1766(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 word0, word1, word2;
    if (arg3) {
        value3 = load<U32>(arg1, 0);
        if (S32(value3) > S32(load<U32>(arg2, 0))) goto done3;
        if (arg1 != arg2) {
            word0 = load<U32>(arg1, 4);
            word1 = load<U32>(arg2, 4);
            if ((comparebytes(word0, word1, (value3 << 2)))) goto done3;
        }
        store<U32>(arg3, 0, 1u);
        return 0u;
    done3:;
        store<U32>(arg3, 0, 0u);
    }
    word2 = clientstate::callochook::get();
    value8 = reinterpret_cast<U32(*)(U32, U32)>(word2)(256u, 1u);
    if (value8) {
        clientstate::allocations::set((clientstate::allocations::get() + 1u));
        if (S32(load<U32>(arg1, 0)) > 0) {
            do {
                value6 = 0u;
                value9 = load<U32>(arg2, 0);
                if (S32(value9) <= 0) goto done8;
                arg3 = load<U32>(arg1, 4) + (value4 << 2);
                value10 = U32(load<U8>(arg3, 3));
                value11 = U32(load<U8>(arg3, 2));
                value12 = U32(load<U8>(arg3, 1));
                value13 = U32(load<U8>(arg3, 0));
                value14 = load<U32>(arg2, 4);
                value3 = 4294967295u;
                value5 = 0u;
                do {
                    value7 = value14 + (value5 << 2);
                    arg3 = U32(load<U8>(value7, 1)) - value12;
                    word1 = arg3 * arg3;
                    arg3 = U32(load<U8>(value7, 0)) - value13;
                    word1 = word1 + (arg3 * arg3);
                    arg3 = U32(load<U8>(value7, 2)) - value11;
                    word1 = word1 + (arg3 * arg3);
                    arg3 = U32(load<U8>(value7, 3)) - value10;
                    arg3 = word1 + (arg3 * arg3);
                    if (value3 > arg3) {
                        value6 = value5;
                        value3 = arg3;
                        if (!value3) goto done8;
                    }
                    ++value5;
                    word0 = value5;
                } while (word0 != value9);
            done8:;
                store<U8>((value4 + value8), 0u, value6);
                ++value4;
                word0 = value4;
            } while (S32(word0) < S32(load<U32>(arg1, 0)));
        }
        return value8;
    }
    sdlerror(363739u, 0u);
    return 0u;
}

// 原函式 1767
void indirect1767(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    if (input) {
        value1 = load<U32>(input, 0);
        if (!value1) goto done3;
        value2 = load<U32>(value1, 32);
        if (!value2) goto done3;
        if (input == load<U32>(value2, 0)) {
            word0 = value1 + 32u;
            goto done4;
        }
        do {
            value1 = value2;
            value2 = load<U32>(value1, 4);
            if (!value2) goto done3;
        } while (load<U32>(value2, 0) != input);
        word0 = value1 + 4u;
    done4:;
        store<U32>(word0, 0, load<U32>(value2, 4));
        word0 = value2;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    done3:;
        store<U32>(input, 0, 0u);
        store<U64>(input, 80, 0ull);
        value1 = load<U32>((input + 64u), 0u);
        if (value1) {
            word0 = value1;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
        }
        store<U32>(input, 64, 0u);
    }
}

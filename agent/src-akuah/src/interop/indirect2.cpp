#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"

// 原函式 946
void indirect946(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, frame = 0, value5 = 0, value6 = 0;
    U32 word0, word1, word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(16);
    textview{input, 1492}.release();
    word0 = owners370((input + 840u));
    value3 = load<U32>(input, 812);
    value1 = load<U32>(input, 804);
    if (value1) {
        value6 = value3 + (value1 << 5);
        value7 = load<U64>(4429136u, 0);
        do {
            value2 = load<U32>(value3, 8);
            value5 = load<U32>(value3, 0);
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
                value2 = load<U32>(value3, 8);
            }
            store<U32>(value3, 0, 0u);
            freeblock(value2);
            value3 = value3 + 32u;
            word0 = value3;
        } while (word0 != value6);
        value3 = load<U32>(input, 812);
    }
    store<U32>(input, 804, 0u);
    freeblock(value3);
    value3 = load<U32>(input, 792);
    value1 = load<U32>(input, 784);
    if (value1) {
        value6 = value3 + (value1 << 5);
        value7 = load<U64>(4429136u, 0);
        do {
            value2 = load<U32>(value3, 8);
            value5 = load<U32>(value3, 0);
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
                value2 = load<U32>(value3, 8);
            }
            store<U32>(value3, 0, 0u);
            freeblock(value2);
            value3 = value3 + 32u;
            word0 = value3;
        } while (word0 != value6);
        value3 = load<U32>(input, 792);
    }
    store<U32>(input, 784, 0u);
    freeblock(value3);
    textview{input, 732}.release();
    word0 = owners370((input + 80u));
    textview{input, 20}.release();
    clientmem::popframe(frame, 16);
}

// 原函式 947
void indirect947(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0, word1, word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(16);
    value4 = load<U32>(input, 2932);
    value1 = load<U32>(input, 2924);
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
        value4 = load<U32>(input, 2932);
    }
    store<U32>(input, 2924, 0u);
    freeblock(value4);
    textview{input, 2876}.release();
    word0 = owners370((input + 2224u));
    textview{input, 2156}.release();
    word0 = owners370((input + 1504u));
    textview{input, 1412}.release();
    word0 = owners370((input + 760u));
    textview{input, 676}.release();
    word0 = owners370((input + 24u));
    clientmem::popframe(frame, 16);
}

// 原函式 959
void indirect959(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    word0 = owners370((input + 176u));
    value1 = load<U32>(input, 160);
    word0 = value1;
    value2 = input + 144u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done3;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value2, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(input, 128, 0u);
    freeblock(load<U32>(input, 136));
    textview{input, 88}.release();
    textview{input, 40}.release();
}

// 原函式 963
void indirect963(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, frame = 0, value9 = 0, word0;
    U32 word1;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, real0;
    U64 value14 = 0;
    frame = clientmem::pushframe(32);
    switch (arg3) {
        case 0: goto done2;
        case 1: goto done2;
        case 2: goto done4;
        default: goto done3;
    }
done4:;
    arg3 = arg2 - 24u;
    value10 = load<F32>(arg3, 8);
    real0 = value10;
    value11 = load<F32>(arg1, 8);
    if (real0 != value11) {
        if (value10 < value11) goto done5;
        goto done2;
    }
    real0 = load<F32>(arg3, 0);
    if (!U32(real0 < load<F32>(arg1, 0))) goto done2;
done5:;
    store<U32>(frame, 24, (load<U32>((arg1 + 16u), 0u)));
    store<U64>(frame, 16, (load<U64>((arg1 + 8u), 0u)));
    store<U64>(frame, 8, load<U64>(arg1, 0));
    arg5 = load<U32>(arg1, 20);
    store<U32>(arg1, 20, 0u);
    store<U64>(arg1, 0, load<U64>(arg3, 0));
    store<U64>(arg1, 8, load<U64>(arg3, 8));
    store<U32>(arg1, 16, load<U32>(arg3, 16));
    arg2 = arg2 - 4u;
    value5 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, 0u);
    arg4 = load<U32>(arg1, 20);
    store<U32>(arg1, 20, value5);
    if (arg4) {
        word0 = arg4;
        word1 = load<U32>(arg4, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U64>(arg3, 0, load<U64>(frame, 8));
    store<U32>(arg3, 16, load<U32>(frame, 24));
    store<U64>(arg3, 8, load<U64>(frame, 16));
    arg1 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, arg5);
    if (!arg1) goto done2;
    word0 = arg1;
    word1 = load<U32>(arg1, 0);
    word1 = load<U32>(word1, 4);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    goto done2;
done3:;
    if (S32(arg3) <= 0) {
        if (arg1 == arg2) goto done2;
        value5 = arg1 + 24u;
        if (value5 == arg2) goto done2;
        arg5 = arg1;
        do {
            value6 = load<U32>((arg5 + 44u), 0u);
            store<U32>(arg5, 44, 0u);
            value14 = load<U64>(arg5, 36);
            value10 = load<F32>(arg5, 32);
            value12 = load<F32>(arg5, 28);
            value11 = load<F32>(arg5, 24);
            arg3 = value5;
            arg5 = arg3;
            word0 = arg5;
            word0 = arg1;
            if (arg1 == arg5) goto done10;
            do {
                arg4 = arg5 - 24u;
                value13 = load<F32>((arg4 + 8u), 0u);
                if (value13 != value10) {
                    if (!U32(value10 < value13)) goto done13;
                    goto done12;
                }
                if (value11 < load<F32>(arg4, 0)) goto done12;
            done13:;
                word0 = arg5;
                goto done10;
            done12:;
                store<U64>(arg5, 0, load<U64>(arg4, 0));
                store<U32>(arg5, 16, load<U32>(arg4, 16));
                store<U64>(arg5, 8, load<U64>(arg4, 8));
                value5 = arg5 - 4u;
                value7 = load<U32>(value5, 0);
                store<U32>(value5, 0, 0u);
                value5 = load<U32>(arg5, 20);
                store<U32>(arg5, 20, value7);
                if (value5) {
                    word0 = value5;
                    word1 = load<U32>(value5, 0);
                    word1 = load<U32>(word1, 4);
                    reinterpret_cast<void(*)(U32)>(word1)(word0);
                }
                arg5 = arg4;
                word0 = arg5;
            } while (word0 != arg1);
            word0 = arg1;
        done10:;
            value5 = word0;
            store<U64>(word0, 12, value14);
            store<F32>(value5, 8, value10);
            store<F32>(value5, 4, value12);
            store<F32>(value5, 0, value11);
            arg4 = load<U32>(value5, 20);
            store<U32>(value5, 20, value6);
            if (arg4) {
                word0 = arg4;
                word1 = load<U32>(arg4, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            arg5 = arg3;
            value5 = arg5 + 24u;
            word1 = value5;
        } while (arg2 != word1);
        goto done2;
    }
    value5 = arg3 >> 1;
    value7 = value5 * 24u;
    value6 = arg1 + value7;
    if (S32(arg3) <= S32(arg5)) {
        indirect1974(arg1, value6, value5, arg4);
        word1 = arg2;
        arg2 = arg4 + value7;
        indirect1974(value6, word1, (arg3 - value5), arg2);
        value6 = arg4 + (arg3 * 24u);
        arg5 = arg4;
        value5 = arg2;
        do {
            if (value5 == value6) {
                if (arg2 == arg5) goto done17;
                do {
                    store<U64>(arg1, 0, load<U64>(arg5, 0));
                    store<U32>(arg1, 16, load<U32>(arg5, 16));
                    store<U64>(arg1, 8, load<U64>(arg5, 8));
                    value6 = load<U32>(arg5, 20);
                    store<U32>(arg5, 20, 0u);
                    value5 = load<U32>(arg1, 20);
                    store<U32>(arg1, 20, value6);
                    if (value5) {
                        word0 = value5;
                        word1 = load<U32>(value5, 0);
                        word1 = load<U32>(word1, 4);
                        reinterpret_cast<void(*)(U32)>(word1)(word0);
                    }
                    arg1 = arg1 + 24u;
                    arg5 = arg5 + 24u;
                    word0 = arg5;
                } while (word0 != arg2);
                goto done17;
            }
            value10 = load<F32>((value5 + 8u), 0u);
            real0 = value10;
            value11 = load<F32>((arg5 + 8u), 0u);
            if (real0 != value11) {
                if (value10 < value11) goto done26;
                goto done25;
            }
            real0 = load<F32>(value5, 0);
            if (!U32(real0 < load<F32>(arg5, 0))) goto done25;
        done26:;
            store<U64>(arg1, 0, load<U64>(value5, 0));
            store<U32>(arg1, 16, load<U32>(value5, 16));
            store<U64>(arg1, 8, load<U64>(value5, 8));
            value9 = load<U32>(value5, 20);
            store<U32>(value5, 20, 0u);
            value7 = load<U32>(arg1, 20);
            store<U32>(arg1, 20, value9);
            if (value7) {
                word0 = value7;
                word1 = load<U32>(value7, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            value5 = value5 + 24u;
            goto done24;
        done25:;
            store<U64>(arg1, 0, load<U64>(arg5, 0));
            store<U32>(arg1, 16, load<U32>(arg5, 16));
            store<U64>(arg1, 8, load<U64>(arg5, 8));
            value9 = load<U32>(arg5, 20);
            store<U32>(arg5, 20, 0u);
            value7 = load<U32>(arg1, 20);
            store<U32>(arg1, 20, value9);
            if (value7) {
                word0 = value7;
                word1 = load<U32>(value7, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            arg5 = arg5 + 24u;
        done24:;
            arg1 = arg1 + 24u;
        } while (arg2 != arg5);
        goto done18;
    }
    indirect963(arg1, value6, value5, arg4, arg5);
    arg3 = arg3 - value5;
    indirect963(value6, arg2, arg3, arg4, arg5);
    indirect1428(arg1, value6, arg2, value5, arg3, arg4, arg5);
    goto done2;
done18:;
    if (value5 == value6) goto done17;
    do {
        store<U64>(arg1, 0, load<U64>(value5, 0));
        store<U32>(arg1, 16, load<U32>(value5, 16));
        store<U64>(arg1, 8, load<U64>(value5, 8));
        arg5 = load<U32>(value5, 20);
        store<U32>(value5, 20, 0u);
        arg2 = load<U32>(arg1, 20);
        store<U32>(arg1, 20, arg5);
        if (arg2) {
            word0 = arg2;
            word1 = load<U32>(arg2, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        arg1 = arg1 + 24u;
        value5 = value5 + 24u;
        word0 = value5;
    } while (word0 != value6);
done17:;
    if (!arg4) goto done2;
    arg1 = U32(arg3 > 1u) ? arg3 : 1u;
    if (arg1 != 1u) {
        arg2 = arg1 & 1u;
        arg3 = arg1 & 4294967294u;
        value5 = 0u;
        do {
            arg1 = load<U32>(arg4, 20);
            store<U32>(arg4, 20, 0u);
            if (arg1) {
                word0 = arg1;
                word1 = load<U32>(arg1, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            arg1 = load<U32>((arg4 + 44u), 0u);
            store<U32>(arg4, 44, 0u);
            if (arg1) {
                word0 = arg1;
                word1 = load<U32>(arg1, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            arg4 = arg4 + 48u;
            value5 = value5 + 2u;
            word0 = value5;
        } while (word0 != arg3);
        if (!arg2) goto done2;
    }
    arg1 = load<U32>(arg4, 20);
    store<U32>(arg4, 20, 0u);
    if (!arg1) goto done2;
    word0 = arg1;
    word1 = load<U32>(arg1, 0);
    word1 = load<U32>(word1, 4);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 968
void indirect968(U32 arg1, F64 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2, word5;
    frame = clientmem::pushframe(32);
    value6 = recordwriters728((frame + 24u), arg1);
    if (!load<U8>(value6, 0)) goto done2;
    word2 = load<U32>(arg1, 0) - 12u;
    word1 = arg1 + load<U32>(word2, 0);
    value2 = load<U32>(word1, 28);
    store<U32>(frame, 16, value2);
    store<U32>(value2, 4, (load<U32>(value2, 4) + 1u));
    word0 = load<U32>(frame, 16);
    value5 = values812(word0);
    value2 = load<U32>(frame, 16);
    value4 = load<U32>(value2, 4) - 1u;
    store<U32>(value2, 4, value4);
    if (value4 == 4294967295u) {
        word0 = value2;
        word1 = load<U32>(value2, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    word2 = load<U32>(arg1, 0) - 12u;
    word1 = arg1 + load<U32>(word2, 0);
    store<U32>(frame, 8, load<U32>(word1, 24));
    word1 = load<U32>(arg1, 0) - 12u;
    value2 = arg1 + load<U32>(word1, 0);
    value4 = indirect811(value2);
    word1 = load<U32>(frame, 8);
    word5 = load<U32>(value5, 0);
    word5 = load<U32>(word5, 32);
    if (reinterpret_cast<U32(*)(U32, U32, U32, U32, F64)>(word5)(value5, word1, value2, value4, arg2)) goto done2;
    word1 = load<U32>(arg1, 0) - 12u;
    recordreaders672((arg1 + load<U32>(word1, 0)), 5u);
done2:;
    indirect726(value6);
    clientmem::popframe(frame, 32);
}

// 原函式 989
void indirect989(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    store<U64>(arg1, 8, 0ull);
    store<U64>(arg1, 0, 4417130516512768000ull);
    store<U32>(arg1, 16, 0u);
    value2 = load<U32>(arg2, 16);
    if (!value2) {
        store<U32>(arg1, 40, 0u);
        return;
    }
    if (arg2 == value2) {
        word0 = arg1;
        arg1 = arg1 + 24u;
        store<U32>(word0, 40, arg1);
        arg2 = load<U32>(arg2, 16);
        word0 = arg2;
        word1 = arg1;
        word2 = load<U32>(arg2, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        return;
    }
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(arg1, 40, reinterpret_cast<U32(*)(U32)>(word2)(value2));
}

// 原函式 1009
void indirect1009(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, word0, word1, word2;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 8, arg2);
    store<U32>(arg2, 4, (load<U32>(arg2, 4) + 1u));
    word1 = load<U32>(frame, 8);
    arg2 = values920(word1);
    word2 = load<U32>(arg2, 0);
    word2 = load<U32>(word2, 16);
    store<U32>(arg3, 0, reinterpret_cast<U32(*)(U32)>(word2)(arg2));
    word0 = arg1;
    word1 = arg2;
    word2 = load<U32>(arg2, 0);
    word2 = load<U32>(word2, 20);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    arg1 = load<U32>(frame, 8);
    arg2 = load<U32>(arg1, 4) - 1u;
    store<U32>(arg1, 4, arg2);
    if (arg2 == 4294967295u) {
        word0 = arg1;
        word1 = load<U32>(arg1, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    clientmem::popframe(frame, 16);
}

// 原函式 1011
U32 indirect1011(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, word0, word1, word4;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 8, arg1);
    store<U32>(arg1, 4, (load<U32>(arg1, 4) + 1u));
    word0 = load<U32>(frame, 8);
    arg1 = values631(word0);
    word4 = load<U32>(arg1, 0);
    word4 = load<U32>(word4, 48);
    word0 = reinterpret_cast<U32(*)(U32, U32, U32, U32)>(word4)(arg1, 4601936u, 4601962u, arg2);
    arg1 = load<U32>(frame, 8);
    value3 = load<U32>(arg1, 4) - 1u;
    store<U32>(arg1, 4, value3);
    if (value3 == 4294967295u) {
        word0 = arg1;
        word1 = load<U32>(arg1, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    clientmem::popframe(frame, 16);
    return arg2;
}

// 原函式 1012
void indirect1012(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, word0, word1, word2;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 8, arg2);
    store<U32>(arg2, 4, (load<U32>(arg2, 4) + 1u));
    word1 = load<U32>(frame, 8);
    arg2 = values922(word1);
    word2 = load<U32>(arg2, 0);
    word2 = load<U32>(word2, 16);
    store<U8>(arg3, 0, reinterpret_cast<U32(*)(U32)>(word2)(arg2));
    word0 = arg1;
    word1 = arg2;
    word2 = load<U32>(arg2, 0);
    word2 = load<U32>(word2, 20);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    arg1 = load<U32>(frame, 8);
    arg2 = load<U32>(arg1, 4) - 1u;
    store<U32>(arg1, 4, arg2);
    if (arg2 == 4294967295u) {
        word0 = arg1;
        word1 = load<U32>(arg1, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    clientmem::popframe(frame, 16);
}

// 原函式 1014
void indirect1014(U64 arg1, U64 arg2, U32 arg3, U32 arg4, F32 arg5, F32 arg6) {
    U32 value6 = 0, value7 = 0, frame = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 word0, word1, word2;
    F32 value12 = 0;
    frame = clientmem::pushframe(80);
    value7 = load<U32>(6568132u, 0);
    if (S32(value7) <= 0) goto done4;
    value9 = load<U32>(6568136u, 0);
    do {
        value10 = load<U32>((value9 + (value6 << 2)), 0u);
        if (!(arg1 != load<U64>(value10, 0))) goto branch6;
        ++value6;
        word0 = value6;
    } while (word0 != value7);
    goto done4;
branch6:;
    if (!(S32(value6) < S32(value7))) {
    done4:;
        arg3 = U32(arg1);
        word0 = load<U32>(6568176u, 0);
        if (load<U32>(word0, 12)) {
            store<U32>(frame, 16, arg3);
            sdlerror(392023u, (frame + 16u));
            arg3 = load<U32>(6568176u, 0);
            word0 = arg3;
            word1 = load<U32>(arg3, 12);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            goto done2;
        }
        store<U32>(frame, 0, arg3);
        sdlerror(370970u, frame);
        goto done2;
    }
    if (arg1 == 18446744073709551615ull) goto done10;
    if (!load<U32>(6567840u, 0)) goto done10;
    if (arg3) {
        value6 = U32(load<U8>(6568140u, 0));
        if (arg4) {
            if ((value6 & 1u)) goto done8;
            value6 = load<U32>(arg3, 28);
            value12 = F32(S32(value6)) * arg6;
            if (__builtin_fabsf(value12) < 2147483648.0f) {
                word0 = __builtin_wasm_trunc_s_i32_f32(value12);
                goto done14;
            }
            word0 = 2147483648u;
        done14:;
            value7 = word0;
            value7 = U32(S32(value7) > 0) ? word0 : 0u;
            value6 = U32(U32(S32(value6) > S32(value7)) ? value7 : (value6 - 1u));
            word0 = arg3;
            value7 = load<U32>(arg3, 24);
            value12 = F32(S32(value7)) * arg5;
            if (__builtin_fabsf(value12) < 2147483648.0f) {
                word1 = __builtin_wasm_trunc_s_i32_f32(value12);
                goto done16;
            }
            word1 = 2147483648u;
        done16:;
            value9 = word1;
            value9 = U32(S32(value9) > 0) ? word1 : 0u;
            value7 = U32(S32(value7) > S32(value9)) ? value9 : (value7 - 1u);
            if (!(!indirect929(word0, value7, value6, 0u))) {
                indirect693(arg3, 4294967295u, 0u, value7, value6);
            }
            indirect1343(arg3, 4294967295u, 1u, 1u);
            goto done11;
        }
        if (!U32(value6 & U32(load<U64>(6568144u, 0) == arg1))) goto done9;
        if (load<U64>(6568152u, 0) != arg2) goto done9;
        indirect1343(arg3, 4294967295u, 0u, 1u);
        goto done9;
    }
    if (!arg4) goto done9;
done11:;
    if (load<U8>(6568140u, 0)) goto done8;
    store<U64>(6568144u, 0, arg1);
    store<U8>(6568140u, 0, 1u);
    store<U64>(6568152u, 0, arg2);
    goto done8;
done10:;
    if (arg1 != 18446744073709551615ull) goto done8;
    if (!load<U32>(6567844u, 0)) goto done2;
    goto done8;
done9:;
    if (!load<U8>(6568140u, 0)) goto done8;
    if (load<U64>(6568144u, 0) != arg1) goto done8;
    if (load<U64>(6568152u, 0) != arg2) goto done8;
    store<U8>(6568140u, 0, 0u);
done8:;
    word0 = 0u;
    value7 = load<U32>(value10, 12);
    if (S32(value7) <= 0) goto done19;
    value9 = load<U32>(value10, 20);
    value6 = 0u;
    do {
        value11 = load<U32>((value9 + (value6 << 2)), 0u);
        if (load<U64>(value11, 0) == arg2) goto done20;
        ++value6;
        word0 = value6;
    } while (word0 != value7);
    word0 = 0u;
    goto done19;
done20:;
    word0 = U32(S32(value6) < S32(value7)) ? value11 : 0u;
done19:;
    value9 = word0;
    if (arg4) {
        if (value9) {
            indirect1014(arg1, arg2, arg3, 0u, arg5, arg6);
            value7 = load<U32>(value10, 12);
        }
        value6 = load<U32>(value10, 20);
        if (load<U32>(value10, 16) == value7) {
            arg4 = (value7 << 2) + 4u;
            word2 = clientstate::reallochook::get();
            arg4 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value6, ((arg4 | value6) ? arg4 : 1u));
            if (value6) goto done27;
            if (!arg4) goto done27;
            clientstate::allocations::set((clientstate::allocations::get() + 1u));
            goto done26;
        done27:;
            if (!arg4) goto done22;
        done26:;
            store<U32>(value10, 20, arg4);
            word1 = clientstate::allocatehook::get();
            arg4 = reinterpret_cast<U32(*)(U32)>(word1)(24u);
            if (arg4) {
                clientstate::allocations::set((clientstate::allocations::get() + 1u));
            }
            value7 = load<U32>(value10, 16);
            value9 = value7 << 2;
            store<U32>((value9 + load<U32>(value10, 20)), 0u, arg4);
            value6 = load<U32>(value10, 20);
            word1 = value6;
            if (!(load<U32>((value9 + word1), 0u))) goto done22;
            store<U32>(value10, 16, (value7 + 1u));
            value7 = load<U32>(value10, 12);
        }
        store<U32>(value10, 12, (value7 + 1u));
        arg4 = load<U32>((value6 + (value7 << 2)), 0u);
        store<U32>(arg4, 16, 1065353216u);
        store<F32>(arg4, 12, arg6);
        store<F32>(arg4, 8, arg5);
        store<U64>(arg4, 0, arg2);
        value6 = 0u;
        arg4 = load<U32>(6563532u, 0);
        if (arg4) {
            if ((U32(load<U8>(arg4, 0)) & 1u)) goto done2;
        }
        store<U32>(frame, 64, 1065353216u);
        store<U64>(frame, 56, 0ull);
        store<F32>(frame, 52, arg6);
        store<F32>(frame, 48, arg5);
        store<U64>(frame, 40, arg2);
        store<U64>(frame, 32, arg1);
        store<U32>(frame, 24, 1792u);
        if (!arg3) goto done30;
        arg4 = load<U32>(6568176u, 0);
        if (!arg4) {
            sdlerror(399562u, 0u);
            goto done30;
        }
        if (load<U32>(arg3, 0) != (arg4 + 388u)) {
            sdlerror(365336u, 0u);
            goto done30;
        }
        value6 = load<U32>(arg3, 4);
    done30:;
        store<U32>(frame, 68, value6);
        word0 = pushevent((frame + 24u));
        goto done2;
    }
    value6 = 0u;
    if (!value9) goto done2;
    arg4 = load<U32>(6563532u, 0);
    if (arg4) {
        if ((U32(load<U8>(arg4, 0)) & 2u)) goto done33;
    }
    store<U64>(frame, 40, arg2);
    store<U64>(frame, 32, arg1);
    store<U32>(frame, 24, 1793u);
    store<F32>(frame, 48, load<F32>(value9, 8));
    arg5 = load<F32>(value9, 12);
    store<U32>(frame, 64, 1065353216u);
    store<U64>(frame, 56, 0ull);
    store<F32>(frame, 52, arg5);
    if (!arg3) goto done35;
    arg4 = load<U32>(6568176u, 0);
    if (!arg4) {
        sdlerror(399562u, 0u);
        goto done35;
    }
    if (load<U32>(arg3, 0) != (arg4 + 388u)) {
        sdlerror(365336u, 0u);
        goto done35;
    }
    value6 = load<U32>(arg3, 4);
done35:;
    store<U32>(frame, 68, value6);
    word0 = pushevent((frame + 24u));
    value7 = load<U32>(value10, 12);
done33:;
    if (S32(value7) <= 0) goto done2;
    arg4 = load<U32>(value10, 20);
    arg3 = 0u;
    do {
        value6 = arg4 + (arg3 << 2);
        value9 = load<U32>(value6, 0);
        if (!(arg2 != load<U64>(value9, 0))) goto branch39;
        ++arg3;
        word0 = arg3;
    } while (word0 != value7);
    goto done2;
branch39:;
    arg3 = value7 - 1u;
    store<U32>(value10, 12, arg3);
    arg3 = arg3 << 2;
    store<U32>(value6, 0, (load<U32>((arg4 + arg3), 0u)));
    store<U32>((load<U32>(value10, 20) + arg3), 0u, value9);
    goto done2;
done22:;
    sdlerror(363739u, 0u);
done2:;
    clientmem::popframe(frame, 80);
}

// 原函式 1015
void indirect1015() {
    U32 value0 = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0;
    U32 value6 = 0, value7 = 0, word0, word1, word2;
    value6 = load<U32>(6567756u, 0);
    if (!value6) goto done2;
    if (!load<U32>(6567856u, 0)) {
        if (!load<U32>(6567852u, 0)) goto done3;
        value2 = load<U32>(6567864u, 0);
        if (S32(value2) <= 0) goto done3;
        value0 = load<U32>(6567868u, 0);
        if ((value2 - 1u) >= 3u) {
            value1 = value2 & 4294967292u;
            do {
                value4 = value5 << 3;
                word0 = load<U32>((value0 + (value4 | 24u)), 4u);
                word1 = load<U32>((value0 + (value4 | 16u)), 4u);
                word2 = load<U32>((value0 + (value4 | 8u)), 4u);
                value3 = word0 | (word1 | (word2 | ((load<U32>((value0 + value4), 4u)) | value3)));
                value5 = value5 + 4u;
                word0 = value5;
            } while (word0 != value1);
        }
        value2 = value2 & 3u;
        if (value2) {
            do {
                value3 = (load<U32>((value0 + (value1 << 3)), 4u)) | value3;
                ++value1;
                ++value7;
                word0 = value7;
            } while (word0 != value2);
        }
        value0 = 0u;
        if (!value3) goto done3;
        if (!load<U32>(6567808u, 0)) goto done4;
        goto done3;
    }
    if (load<U32>(6567808u, 0)) goto done3;
done4:;
    value0 = load<U32>(6564640u, 0);
done3:;
    value1 = load<U32>(6567860u, 0);
    word1 = value1;
    if (value0 == word1) goto done2;
    if (value1) {
        store<U32>(value1, 48, (load<U32>(value1, 48) & 4294950911u));
    }
    if (value0) {
        store<U32>(value0, 48, (load<U32>(value0, 48) | 16384u));
    }
    store<U32>(6567860u, 0, value0);
    if (S32(reinterpret_cast<U32(*)(U32)>(value6)(value0)) >= 0) goto done2;
    if (value1) {
        store<U32>(value1, 48, (load<U32>(value1, 48) | 16384u));
    }
    if (value0) {
        store<U32>(value0, 48, (load<U32>(value0, 48) & 4294950911u));
    }
    store<U32>(6567860u, 0, value1);
done2:;
}

// 原函式 1027
U32 indirect1027(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0, word1, word2;
    frame = clientmem::pushframe(32);
    store<U8>(arg1, 0, 0u);
    word1 = load<U32>(arg2, 0) - 12u;
    value2 = arg2 + load<U32>(word1, 0);
    if (!load<U32>(value2, 16)) {
        value2 = load<U32>(value2, 72);
        if (value2) {
            indirect1731(value2);
        }
        word1 = load<U32>(arg2, 0) - 12u;
        value2 = arg2 + load<U32>(word1, 0);
        if (!(U32(load<U8>(value2, 5)) & 16u)) goto done5;
        value2 = load<U32>(value2, 28);
        store<U32>(frame, 24, value2);
        store<U32>(value2, 4, (load<U32>(value2, 4) + 1u));
        word0 = load<U32>(frame, 24);
        value7 = values618(word0);
        value2 = load<U32>(frame, 24);
        value3 = load<U32>(value2, 4) - 1u;
        store<U32>(value2, 4, value3);
        if (value3 == 4294967295u) {
            word0 = value2;
            word1 = load<U32>(value2, 0);
            word1 = load<U32>(word1, 8);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        value2 = frame + 16u;
        word2 = load<U32>(arg2, 0) - 12u;
        word1 = arg2 + load<U32>(word2, 0);
        store<U32>(value2, 0, load<U32>(word1, 24));
        value6 = frame + 8u;
        store<U32>(value6, 0, 0u);
    repeat7:;
        if (!values602(value2, value6)) goto done8;
        value3 = load<U32>(value2, 0);
        value5 = load<U32>(value3, 12);
        if (value5 == load<U32>(value3, 16)) {
            word1 = load<U32>(value3, 0);
            word1 = load<U32>(word1, 36);
            word0 = reinterpret_cast<U32(*)(U32)>(word1)(value3);
            goto done9;
        }
        word0 = load<U8>(value5, 0);
    done9:;
        value3 = U32(S32((word0 << 24)) >> (24 & 31));
        value5 = load<U32>(value7, 8);
        if (S32(value3) >= 0) {
            word0 = (load<U32>((value5 + ((value3 & 255u) << 2)), 0u)) & 1u;
            goto done11;
        }
        word0 = 0u;
    done11:;
        if (!word0) goto done8;
        word0 = recordreaders571(value2);
        goto repeat7;
    done8:;
        if (!values553(value2, value6)) goto done5;
        word1 = load<U32>(arg2, 0) - 12u;
        recordreaders672((arg2 + load<U32>(word1, 0)), 6u);
    done5:;
        word2 = load<U32>(arg2, 0) - 12u;
        word1 = arg2 + load<U32>(word2, 0);
        store<U8>(arg1, 0, U32(!load<U32>(word1, 16)));
        goto done2;
    }
    recordreaders672(value2, 4u);
done2:;
    clientmem::popframe(frame, 32);
    return arg1;
}

// 原函式 1028
U32 indirect1028(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, word0, word1, word2, word3;
    U32 word4, word6;
    frame = clientmem::pushframe(32);
    store<U32>(frame, 28, 0u);
    word0 = indirect1027((frame + 24u), arg1);
    if (load<U8>(word0, 0)) {
        word2 = load<U32>(arg1, 0) - 12u;
        word1 = arg1 + load<U32>(word2, 0);
        value3 = load<U32>(word1, 28);
        store<U32>(frame, 16, value3);
        store<U32>(value3, 4, (load<U32>(value3, 4) + 1u));
        word0 = load<U32>(frame, 16);
        value3 = recordreaders638(word0, 6579748u);
        word2 = load<U32>(arg1, 0) - 12u;
        word1 = arg1 + load<U32>(word2, 0);
        store<U32>(frame, 8, load<U32>(word1, 24));
        store<U32>(frame, 0, 0u);
        word1 = load<U32>(frame, 8);
        word2 = load<U32>(frame, 0);
        word4 = load<U32>(arg1, 0) - 12u;
        word3 = arg1 + load<U32>(word4, 0);
        word6 = load<U32>(value3, 0);
        word6 = load<U32>(word6, 36);
        word0 = reinterpret_cast<U32(*)(U32, U32, U32, U32, U32, U32)>(word6)(value3, word1, word2, word3, (frame + 28u), arg2);
        arg2 = load<U32>(frame, 16);
        value3 = load<U32>(arg2, 4) - 1u;
        store<U32>(arg2, 4, value3);
        if (value3 == 4294967295u) {
            word0 = arg2;
            word1 = load<U32>(arg2, 0);
            word1 = load<U32>(word1, 8);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        word1 = load<U32>(arg1, 0) - 12u;
        word0 = arg1 + load<U32>(word1, 0);
        recordreaders672(word0, load<U32>(frame, 28));
    }
    clientmem::popframe(frame, 32);
    return arg1;
}

// 原函式 1047
void indirect1047(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0, word1, word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(16);
    value4 = load<U32>(input, 52);
    value2 = load<U32>(input, 44);
    if (value2) {
        value6 = value4 + (value2 << 5);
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
                    value5 = value2 + (value5 * 56u);
                    do {
                        value2 = load<U8>(value1, 52);
                        if (value2 != 255u) {
                            store<U64>(frame, 8, value7);
                            word0 = frame;
                            word1 = value1 + 4u;
                            word2 = load<U32>(((frame + 8u) + (value2 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value1, 52, 255u);
                        value2 = load<U8>(value1, 108);
                        if (value2 != 255u) {
                            store<U64>(frame, 8, value7);
                            word0 = frame;
                            word1 = value1 + 60u;
                            word2 = load<U32>(((frame + 8u) + (value2 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value1, 108, 255u);
                        value1 = value1 + 112u;
                        word0 = value1;
                    } while (word0 != value5);
                }
                value2 = load<U32>(value4, 8);
            }
            store<U32>(value4, 0, 0u);
            freeblock(value2);
            value4 = value4 + 32u;
            word0 = value4;
        } while (word0 != value6);
        value4 = load<U32>(input, 52);
    }
    store<U32>(input, 44, 0u);
    freeblock(value4);
    value1 = load<U32>(input, 32);
    value2 = load<U32>(input, 24);
    if (value2) {
        value2 = value1 + (value2 * 48u);
        do {
            textview{value1, 20}.release();
            value1 = value1 + 48u;
            word0 = value1;
        } while (word0 != value2);
        value1 = load<U32>(input, 32);
    }
    store<U32>(input, 24, 0u);
    freeblock(value1);
    textview{input, 8}.release();
    clientmem::popframe(frame, 16);
}

// 原函式 1054
void indirect1054(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0, word1, word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(16);
    textview{input, 3964}.release();
    textview{input, 3916}.release();
    word0 = owners370((input + 3264u));
    textview{input, 3232}.release();
    textview{input, 3176}.release();
    textview{input, 3128}.release();
    textview{input, 3080}.release();
    textview{input, 2896}.release();
    word0 = owners370((input + 2232u));
    value4 = load<U32>(input, 2208);
    value1 = load<U32>(input, 2200);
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
        value4 = load<U32>(input, 2208);
    }
    store<U32>(input, 2200, 0u);
    freeblock(value4);
    textview{input, 2148}.release();
    word0 = owners370((input + 1496u));
    textview{input, 1428}.release();
    word0 = owners370((input + 776u));
    textview{input, 684}.release();
    word0 = owners370((input + 32u));
    clientmem::popframe(frame, 16);
}

// 原函式 1063
void indirect1063(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2, word5;
    frame = clientmem::pushframe(32);
    value6 = recordwriters728((frame + 24u), arg1);
    if (!load<U8>(value6, 0)) goto done2;
    word2 = load<U32>(arg1, 0) - 12u;
    word1 = arg1 + load<U32>(word2, 0);
    value2 = load<U32>(word1, 28);
    store<U32>(frame, 16, value2);
    store<U32>(value2, 4, (load<U32>(value2, 4) + 1u));
    word0 = load<U32>(frame, 16);
    value5 = values812(word0);
    value2 = load<U32>(frame, 16);
    value4 = load<U32>(value2, 4) - 1u;
    store<U32>(value2, 4, value4);
    if (value4 == 4294967295u) {
        word0 = value2;
        word1 = load<U32>(value2, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    word2 = load<U32>(arg1, 0) - 12u;
    word1 = arg1 + load<U32>(word2, 0);
    store<U32>(frame, 8, load<U32>(word1, 24));
    word1 = load<U32>(arg1, 0) - 12u;
    value2 = arg1 + load<U32>(word1, 0);
    value4 = indirect811(value2);
    word1 = load<U32>(frame, 8);
    word5 = load<U32>(value5, 0);
    word5 = load<U32>(word5, 16);
    if (reinterpret_cast<U32(*)(U32, U32, U32, U32, U32)>(word5)(value5, word1, value2, value4, arg2)) goto done2;
    word1 = load<U32>(arg1, 0) - 12u;
    recordreaders672((arg1 + load<U32>(word1, 0)), 5u);
done2:;
    indirect726(value6);
    clientmem::popframe(frame, 32);
}

// 原函式 1091
U32 indirect1091(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 allocatedblock;
    U32 value9 = 0, value10 = 0, word0, word1;
    value4 = stackptr + 4294967232u;
    stackptr = value4;
    store<U32>(arg1, 0, 0u);
    value3 = load<U32>(arg2, 0);
    if (load<U8>(6563216u, 0)) {
        value6 = load<U32>(6563212u, 0);
        goto done2;
    }
    store<U8>(value4, 48, 0u);
    store<U64>(value4, 16, load<U64>(value4, 40));
    store<U32>(value4, 24, load<U32>(value4, 48));
    store<U8>(value4, 32, 0u);
    store<U64>(value4, 8, load<U64>(value4, 32));
    owners541((value4 + 56u), 0u, 0u, 0u, 0u, 0u, 0u, (value4 + 8u), 0u, 0u);
    store<U8>(6563216u, 0, 1u);
    value6 = load<U32>(value4, 56);
    store<U32>(6563212u, 0, value6);
done2:;
    if (value3 != value6) {
        allocatedblock = newblock(60u);
        value5 = load<U32>(arg2, 0);
        if (value5) {
            store<U32>(value5, 0, (load<U32>(value5, 0) + 1u));
        }
        store<U32>(allocatedblock, 0, value5);
        store<U16>(allocatedblock, 4, U32(load<U16>(arg2, 4)));
        value7 = load<U32>(value5, 56);
        arg2 = load<U32>(arg1, 0);
        value8 = load<U32>(value5, 52);
        value9 = load<U32>(value5, 36);
        value10 = load<U32>(value5, 44);
        store<U64>(allocatedblock, 52, 0ull);
        store<U64>(allocatedblock, 44, 8ull);
        store<U64>(allocatedblock, 36, 0ull);
        store<U64>(allocatedblock, 28, 12ull);
        store<U8>(allocatedblock, 24, arg3);
        store<F32>(allocatedblock, 20, 0.5f);
        store<U32>(allocatedblock, 16, value10);
        store<U32>(allocatedblock, 12, value9);
        store<U32>(allocatedblock, 8, U32(value8 + U32(U32(value5 == value6) ? value7 : 0u)));
        store<U32>(arg1, 0, allocatedblock);
        if (!arg2) goto done4;
        arg3 = load<U32>(arg2, 48);
        if (arg3) {
            freeblock(arg3);
        }
        arg3 = load<U32>(arg2, 32);
        if (arg3) {
            freeblock(arg3);
        }
        arg3 = load<U32>(arg2, 0);
        if (!arg3) goto done5;
        value3 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, (value3 - 1u));
        if (value3 == 1u) goto done6;
        goto done5;
    }
    arg2 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, 0u);
    if (!arg2) goto done4;
    arg3 = load<U32>(arg2, 48);
    if (arg3) {
        freeblock(arg3);
    }
    arg3 = load<U32>(arg2, 32);
    if (arg3) {
        freeblock(arg3);
    }
    arg3 = load<U32>(arg2, 0);
    if (!arg3) goto done5;
    value3 = load<U32>(arg3, 0);
    store<U32>(arg3, 0, (value3 - 1u));
    if (value3 != 1u) goto done5;
done6:;
    indirect371((arg3 + 4u));
    freeblock(arg3);
done5:;
    freeblock(arg2);
done4:;
    store<U32>(arg1, 4, 0u);
    owners1026((value4 + 32u), arg1);
    arg3 = load<U32>(value4, 32);
    store<U32>(value4, 32, 0u);
    arg2 = load<U32>(arg1, 4);
    store<U32>(arg1, 4, arg3);
    if (!arg2) goto done13;
    arg3 = load<U32>(arg2, 4);
    store<U32>(arg2, 4, (arg3 - 1u));
    if (arg3 == 1u) {
        word0 = arg2;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = load<U32>(value4, 32);
    if (!arg2) goto done13;
    arg3 = load<U32>(arg2, 4);
    store<U32>(arg2, 4, (arg3 - 1u));
    if (arg3 != 1u) goto done13;
    word0 = arg2;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done13:;
    clientmem::popframe(value4, 64);
    return arg1;
}

// 原函式 1096
U32 indirect1096(U32 arg1, U64 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2;
    frame = clientmem::pushframe(48);
    store<U32>(frame, 28, arg1);
    value3 = U32((arg2 >> (32ull & 63)));
    if (value3) {
        arg1 = U32(arg2);
        value5 = arg1 + (value3 * 12u);
        value3 = 0u;
        arg2 = load<U64>(4432240u, 0);
        do {
            if (!load<U32>(frame, 28)) goto done3;
            store<U8>(frame, 27, 0u);
            value4 = frame + 27u;
            store<U32>(frame, 20, value4);
            value6 = frame + 28u;
            store<U32>(frame, 16, value6);
            store<U32>(frame, 12, value4);
            store<U32>(frame, 8, value6);
            value4 = load<U8>(arg1, 8);
            if (value4 == 255u) goto done2;
            store<U32>(frame, 32, (frame + 8u));
            store<U64>(frame, 40, arg2);
            word0 = frame + 32u;
            word1 = arg1;
            word2 = load<U32>(((frame + 40u) + (value4 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            if (load<U8>(frame, 27)) goto done3;
            arg1 = arg1 + 12u;
            word0 = arg1;
        } while (word0 != value5);
        arg1 = load<U32>(frame, 28);
        if (!arg1) goto done3;
    }
    value3 = 0u;
    if (load<U32>(arg1, 0) != 3u) goto done3;
    value3 = load<U32>(arg1, 8);
done3:;
    clientmem::popframe(frame, 48);
    return value3;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1097
void indirect1097(U32 arg1, U32 arg2, U64 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    U32 word2;
    frame = clientmem::pushframe(48);
    store<U32>(frame, 28, arg2);
    value4 = U32((arg3 >> (32ull & 63)));
    word0 = value4;
    if (!word0) goto done4;
    arg2 = U32(arg3);
    value4 = arg2 + (value4 * 12u);
    arg3 = load<U64>(4557344u, 0);
    do {
        if (!load<U32>(frame, 28)) {
            store<U16>(arg1, 0, 0u);
            goto done3;
        }
        store<U8>(frame, 27, 0u);
        value5 = frame + 27u;
        store<U32>(frame, 20, value5);
        value6 = frame + 28u;
        store<U32>(frame, 16, value6);
        store<U32>(frame, 12, value5);
        store<U32>(frame, 8, value6);
        value5 = load<U8>(arg2, 8);
        word0 = value5;
        if (word0 == 255u) goto done2;
        store<U32>(frame, 32, (frame + 8u));
        store<U64>(frame, 40, arg3);
        word0 = frame + 32u;
        word1 = arg2;
        word2 = load<U32>(((frame + 40u) + (value5 << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        if (load<U8>(frame, 27)) {
            store<U16>(arg1, 0, 0u);
            goto done3;
        }
        arg2 = arg2 + 12u;
        word0 = arg2;
    } while (word0 != value4);
    arg2 = load<U32>(frame, 28);
    if (arg2) goto done4;
    store<U16>(arg1, 0, 0u);
    goto done3;
done4:;
    value4 = 0u;
    switch (load<U32>(arg2, 0)) {
        case 0: goto done8;
        case 1: goto done13;
        case 2: goto done12;
        case 3: goto done10;
        case 4: goto done9;
        case 5: goto done9;
        case 6: goto done11;
        default: goto done9;
    }
done13:;
    value4 = U32(U32(load<U8>(arg2, 8)) != 0u);
    goto done8;
done12:;
    value4 = U32(load<F64>(arg2, 8) != 0.0);
    goto done8;
done11:;
    value4 = U32(load<U64>(arg2, 8) != 0ull);
    goto done8;
done10:;
    arg2 = load<U32>(arg2, 8);
    word0 = load<U32>(arg2, 4);
    arg2 = load<U8>(arg2, 11);
    value4 = U32(U32(U32(S32(S8(arg2)) < 0) ? word0 : arg2) != 0u);
    goto done8;
done9:;
    value4 = 1u;
done8:;
    store<U8>(arg1, 1, 1u);
    store<U8>(arg1, 0, value4);
done3:;
    clientmem::popframe(frame, 48);
    return;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1098
void indirect1098(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    U32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, word0, word1;
    U32 word2, word3;
    U64 value24 = 0, value25 = 0;
    frame = clientmem::pushframe(32);
    value19 = load<U32>(arg2, 4);
    value3 = load<U32>(arg2, 0);
    value2 = value19 * value3;
    value24 = U64(value2) * 12ull;
    value7 = newblock(((U32((value24 >> (32ull & 63)))) ? 4294967295u : U32(value24)));
    if (value2) {
        value5 = value7 + (value2 * 12u);
        value2 = value7;
        do {
            store<U8>(value2, 8, 0u);
            store<U8>(value2, 0, 0u);
            value2 = value2 + 12u;
            word0 = value2;
        } while (word0 != value5);
    }
    value2 = load<U32>(arg2, 12);
    store<U32>(arg2, 12, value7);
    if (value2) {
        freeblock(value2);
    }
    if (!value19) goto done5;
    if (!value3) goto done5;
    value20 = load<U32>(arg2, 8);
    value2 = value3;
    do {
        value10 = 0u;
        if (value2) {
            do {
                value8 = value7 + (((value3 * value14) + value10) * 12u);
                word0 = value8;
                value2 = load<U32>((value20 + (((value2 * value14) + value10) << 2)), 0u);
                if (value2) {
                    value15 = value2 & 268435455u;
                    value16 = load<U32>(arg1, 104);
                    if (!value16) goto done11;
                    value5 = value2 >> 31;
                    value9 = (value2 >> 28) & 1u;
                    value6 = (value2 >> 29) & 1u;
                    value11 = (value2 >> 30) & 1u;
                    value2 = load<U32>(arg1, 112);
                    value16 = value2 + (value16 << 3);
                    do {
                        value17 = load<U32>(value2, 0);
                        if (value15 < value17) goto done13;
                        value17 = value15 - value17;
                        word1 = value17;
                        value21 = load<U32>(value2, 4);
                        if (word1 >= load<U32>(value21, 0)) goto done13;
                        value2 = load<U32>(value21, 8) + (value17 * 920u);
                        if (!load<U8>(value2, 912)) goto done11;
                        value22 = value2 >> 8;
                        value12 = value9;
                        value13 = value6;
                        value18 = value11;
                        value23 = value5;
                        word1 = 1u;
                        goto done9;
                    done13:;
                        value2 = value2 + 8u;
                        word1 = value2;
                    } while (word1 != value16);
                done11:;
                    store<U32>(frame, 0, value15);
                    recordwriters381(366817u, frame);
                }
                value2 = 0u;
                word1 = 0u;
            done9:;
                store<U8>(word0, 8, word1);
                store<U8>(value8, 7, value12);
                store<U8>(value8, 6, value13);
                store<U8>(value8, 5, value18);
                store<U8>(value8, 4, value23);
                store<U32>(value8, 0, ((value2 & 255u) | (value22 << 8)));
                value2 = value3;
                word0 = value2;
                ++value10;
                word1 = value10;
            } while (word0 != word1);
            word0 = value3;
            goto done7;
        }
        word0 = 0u;
    done7:;
        value2 = word0;
        ++value14;
        word0 = value14;
    } while (word0 < value19);
done5:;
    value2 = load<U32>(arg1, 92);
    word0 = value2;
    value11 = load<U32>(arg1, 88);
    value12 = value11 + 1u;
    if (word0 >= value12) {
        value5 = load<U32>(arg1, 96);
        goto done14;
    }
    value2 = value2 ? (value2 << 1) : 2u;
    do {
        value3 = value2;
        value2 = value3 << 1;
    } while (value3 < value12);
    value13 = load<U32>(arg1, 96);
    value5 = allocblock((value3 * 24u));
    if (value11) {
        value24 = load<U64>(4557376u, 0);
        value25 = load<U64>(4553832u, 0);
        value9 = 0u;
        do {
            value2 = value9 * 24u;
            value6 = value5 + value2;
            store<U8>(value6, 20, 255u);
            store<U8>(value6, 0, 0u);
            value2 = value2 + value13;
            value18 = load<U8>(value2, 20);
            if (value18 == 255u) goto done19;
            store<U64>(frame, 24, value24);
            word0 = frame + 16u;
            word1 = value6;
            word2 = value2;
            word3 = load<U32>(((frame + 24u) + (value18 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
            store<U8>(value6, 20, U32(load<U8>(value2, 20)));
            value6 = load<U8>(value2, 20);
            if (value6 == 255u) goto done19;
            store<U64>(frame, 24, value25);
            word0 = frame + 16u;
            word1 = value2;
            word2 = load<U32>(((frame + 24u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        done19:;
            store<U8>(value2, 20, 255u);
            ++value9;
            word0 = value9;
        } while (word0 < load<U32>(arg1, 88));
    }
    freeblock(value13);
    store<U32>(arg1, 96, value5);
    store<U32>(arg1, 92, value3);
done14:;
    value2 = value5 + (value11 * 24u);
    store<U64>(value2, 0, load<U64>(arg2, 0));
    value3 = load<U32>(arg2, 8);
    store<U32>(value2, 12, value7);
    store<U32>(value2, 8, value3);
    value3 = U32(load<U16>(arg2, 16));
    store<U8>(value2, 20, 0u);
    store<U16>(value2, 16, value3);
    store<U32>(arg1, 88, value12);
    store<U64>(arg2, 8, 0ull);
    clientmem::popframe(frame, 32);
}

// 原函式 1105
void indirect1105(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    U32 value20 = 0, value21 = 0, word0, word1, word2, word3;
    U32 word4;
    F32 value22 = 0, value23 = 0, value24 = 0, value25 = 0, value26 = 0, value27 = 0;
    F32 value28 = 0, value29 = 0, value30 = 0;
    F64 value31 = 0, value32 = 0, decimal0, decimal1, decimal3, decimal2;
    frame = clientmem::pushframe(5488);
    value6 = (U32(load<U8>(arg2, 4)) & 2u) | 1u;
    if (!recordwriters1408(arg2)) goto branch3;
    if (load<U8>(6563224u, 0)) {
        value5 = load<U32>(6563220u, 0);
        goto done4;
    }
    value3 = frame + 1336u;
    store<U8>(value3, 0, 0u);
    store<U64>(frame, 8, (load<U64>((frame + 1328u), 0u)));
    store<U32>(frame, 16, load<U32>(value3, 0));
    store<U8>(frame, 1320, 0u);
    store<U64>(frame, 0, load<U64>(frame, 1320));
    owners541((frame + 48u), 0u, 0u, 0u, 0u, 0u, 0u, frame, 0u, 0u);
    store<U8>(6563224u, 0, 1u);
    value5 = load<U32>(frame, 48);
    store<U32>(6563220u, 0, value5);
done4:;
    if (value5) {
        store<U32>(value5, 0, (load<U32>(value5, 0) + 1u));
    }
    value3 = load<U32>(arg2, 0);
    store<U32>(frame, 1320, load<U32>(value3, 36));
    value4 = load<U32>(value3, 56);
    value9 = load<U32>(value3, 52);
    store<U32>(frame, 1324, value9);
    store<U32>(frame, 1328, (value4 + value9));
    value3 = load<U32>(value3, 44);
    store<U64>((frame + 1344u), 0u, 0ull);
    store<U64>(frame, 1336, 0ull);
    store<U16>(frame, 1384, 1u);
    store<U32>(frame, 1332, (value3 ? (value3 - 4u) : 0u));
    value9 = frame + 1352u;
repeat8:;
    value4 = recordwriters1079((frame + 1320u), value9);
    word0 = value4;
    if (!(word0 != 6u)) goto branch13;
    value3 = U32(load<U8>((value4 + 4559872u), 0u));
    switch (value4) {
        case 0: goto done18;
        case 1: goto done15;
        case 2: goto done16;
        case 3: goto done16;
        case 4: goto done17;
        default: goto repeat8;
    }
done18:;
    if (!value3) goto done14;
    value25 = load<F32>(frame, 1356);
    value22 = load<F32>(frame, 1352);
    value26 = 0.0f;
    value27 = 0.0f;
    goto repeat8;
done17:;
    if (value3 <= 3u) goto done14;
    value24 = load<F32>(frame, 1380);
    value23 = load<F32>(frame, 1376);
    if (value23 != value22) goto done12;
    if (value24 != value25) goto done12;
    value23 = value22;
    value24 = value25;
    value28 = value26;
    goto done11;
done16:;
    value23 = value22;
    value24 = value25;
    value28 = value26;
    if (value3 <= 2u) goto done14;
    goto done11;
done15:;
    if (value3 > 1u) goto done10;
done14:;
    __builtin_trap();
branch13:;
    value3 = value5;
    word0 = 0u;
    goto done7;
done12:;
    value28 = value23 - value22;
    value22 = value28 * value27;
    value27 = value24 - value25;
    if (((value26 * value27) - value22) != 0.0f) goto done9;
done11:;
    value25 = load<F32>(frame, 1372);
    value22 = load<F32>(frame, 1368);
    if (value22 != value23) goto done19;
    if (value24 != value25) goto done19;
    value22 = value23;
    value25 = value24;
    value26 = value28;
    goto done10;
done19:;
    value26 = value22 - value23;
    value23 = value26 * value27;
    value27 = value25 - value24;
    if (((value28 * value27) - value23) != 0.0f) goto done9;
done10:;
    value24 = load<F32>(frame, 1364);
    value23 = load<F32>(frame, 1360);
    if (value23 != value22) goto done21;
    if (value24 != value25) goto done21;
    value23 = value22;
    value24 = value25;
    value28 = value26;
    goto done20;
done21:;
    value28 = value23 - value22;
    value22 = value28 * value27;
    value27 = value24 - value25;
    if (((value26 * value27) - value22) != 0.0f) goto done9;
done20:;
    value29 = load<F32>(frame, 1356);
    value30 = load<F32>(frame, 1352);
    if (value23 == value30) {
        value26 = value28;
        value25 = value24;
        value22 = value23;
        if (value24 == value29) goto repeat8;
    }
    value26 = value30 - value23;
    value23 = value26 * value27;
    value22 = value30;
    value25 = value29;
    value27 = value25 - value24;
    if (((value28 * value27) - value23) == 0.0f) goto repeat8;
done9:;
    value3 = load<U32>(arg2, 0);
    if (value3) {
        store<U32>(value3, 0, (load<U32>(value3, 0) + 1u));
    }
    if (!value5) goto done24;
    value4 = load<U32>(value5, 0);
    store<U32>(value5, 0, (value4 - 1u));
    if (value4 != 1u) goto done24;
    indirect371((value5 + 4u));
    freeblock(value5);
done24:;
    word0 = U32(load<U8>(arg2, 5)) << 8;
done7:;
    arg2 = word0;
    if (value3) {
        store<U32>(value3, 0, (load<U32>(value3, 0) + 1u));
        store<U8>(arg1, 8, 1u);
        store<U16>(arg1, 4, (arg2 | value6));
        store<U32>(arg1, 0, value3);
        arg1 = load<U32>(value3, 0);
        store<U32>(value3, 0, (arg1 - 1u));
        if (arg1 != 1u) goto done2;
        indirect371((value3 + 4u));
        freeblock(value3);
        goto done2;
    }
    store<U8>(arg1, 8, 1u);
    store<U32>(arg1, 0, value3);
    store<U16>(arg1, 4, (arg2 | value6));
    goto done2;
branch3:;
    store<U32>(frame, 5428, 262144u);
    store<U8>(frame, 1324, 0u);
    store<U32>(frame, 1320, 437u);
    value4 = frame + 5416u;
    store<U32>(frame, 5424, value4);
    value3 = (frame + 1320u) | 5u;
    store<U32>(frame, 5420, value3);
    store<U32>(frame, 5416, value3);
    store<U64>((frame + 1240u), 0u, 0ull);
    store<U64>((frame + 1232u), 0u, 0ull);
    store<U64>((frame + 1280u), 0u, 0ull);
    store<U64>((frame + 1288u), 0u, 0ull);
    store<U8>(frame, 1308, 0u);
    store<U32>(frame, 1300, 0u);
    store<U64>(frame, 1272, 0ull);
    value3 = frame + 1056u;
    store<U32>(frame, 1052, value3);
    store<U16>(frame, 1049, 256u);
    store<U32>(frame, 1044, 0u);
    store<U32>(frame, 1032, value4);
    store<U32>(frame, 1040, value3);
    store<U8>((frame + 1024u), 0u, 0u);
    store<U32>(frame, 1020, 0u);
    store<U64>(frame, 1008, 0ull);
    store<U32>(frame, 1036, (frame + 1008u));
    value4 = frame + 1032u;
    store<U32>(frame, 1016, value4);
    store<U8>(frame, 980, 0u);
    store<U64>(frame, 952, 0ull);
    store<U64>(frame, 936, 0ull);
    store<U64>(frame, 920, 0ull);
    store<U64>(frame, 944, 1ull);
    store<U64>(frame, 928, 4ull);
    store<U64>(frame, 912, 8ull);
    store<U16>(frame, 1000, 0u);
    store<U32>(frame, 984, value3);
    store<U32>(frame, 960, value3);
    store<U32>(frame, 904, value4);
    store<U32>(frame, 908, arg2);
    word3 = U32(load<U8>(arg2, 4)) & 1u;
    arg2 = word3 ? 1u : 4294967295u;
    store<U32>(frame, 992, arg2);
    store<U8>(frame, 1002, 0u);
    store<U32>(frame, 988, arg2);
    arg2 = frame + 904u;
    store<U32>(frame, 996, recordwriters1099(arg2));
    if (!recordwriters1296(arg2)) {
        store<U8>(arg1, 8, 0u);
        store<U8>(arg1, 0, 0u);
        goto done26;
    }
    if (!(owners1830((frame + 1052u), 0u, 0u))) {
        if (load<U8>(6563224u, 0)) {
            value3 = load<U32>(6563220u, 0);
            goto done34;
        }
        arg2 = frame + 64u;
        store<U8>(arg2, 0, 0u);
        store<U64>(frame, 32, load<U64>(frame, 56));
        store<U32>(frame, 40, load<U32>(arg2, 0));
        store<U8>(frame, 48, 0u);
        store<U64>(frame, 24, load<U64>(frame, 48));
        owners541((frame + 5440u), 0u, 0u, 0u, 0u, 0u, 0u, (frame + 24u), 0u, 0u);
        store<U8>(6563224u, 0, 1u);
        value3 = load<U32>(frame, 5440);
        store<U32>(6563220u, 0, value3);
    done34:;
        if (!value3) goto done32;
        store<U32>(value3, 0, (load<U32>(value3, 0) + 2u));
        store<U8>(arg1, 8, 1u);
        store<U16>(arg1, 4, value6);
        store<U32>(arg1, 0, value3);
        arg1 = load<U32>(value3, 0);
        store<U32>(value3, 0, (arg1 - 1u));
        if (arg1 != 1u) goto done26;
        indirect371((value3 + 4u));
        freeblock(value3);
        goto done26;
    }
    arg2 = load<U32>(frame, 1052);
    value4 = arg2;
    word0 = value4;
    do {
        value3 = value4;
        do {
            if (!(indirect1893(value4, value3, (frame + 1008u)))) goto branch38;
            value3 = load<U32>(value3, 220);
        } while (value3);
    branch38:;
        value4 = load<U32>(value4, 220);
    } while (value4);
    if (!(indirect1828(arg2, (frame + 1008u)))) {
        store<U8>(arg1, 8, 0u);
        store<U8>(arg1, 0, 0u);
        goto done26;
    }
    store<U8>(frame, 454, 0u);
    store<U32>(frame, 424, (frame + 360u));
    store<U32>(frame, 348, (frame + 316u));
    store<U64>(frame, 428, 137438953472ull);
    store<U64>(frame, 352, 274877906944ull);
    store<U64>(frame, 880, 4294967296ull);
    store<U64>(frame, 872, 1ull);
    store<U16>(frame, 861, 0u);
    store<U32>(frame, 840, 32u);
    store<U32>(frame, 832, (frame + 768u));
    store<U32>(frame, 764, 64u);
    store<U32>(frame, 756, (frame + 724u));
    store<U32>(frame, 720, 64u);
    store<U32>(frame, 712, (frame + 456u));
    store<U16>(frame, 452, 0u);
    store<U8>(frame, 437, 0u);
    store<U64>(frame, 308, 274877906944ull);
    store<U64>(frame, 440, 4ull);
    store<U64>(frame, 864, 0ull);
    store<U8>(frame, 436, value6);
    store<U32>(frame, 304, (frame + 48u));
    store<U32>(frame, 448, 4294967295u);
    store<U8>(frame, 860, 0u);
    store<U64>(frame, 852, 18446744069414584320ull);
    store<U16>(frame, 844, 0u);
    store<U32>(frame, 836, 0u);
    store<U32>(frame, 760, 0u);
    store<U32>(frame, 716, 0u);
    store<U32>(frame, 848, 4u);
    store<U64>(frame, 892, 0ull);
    store<U32>(frame, 888, 0u);
    value20 = load<U32>(frame, 1052);
    word0 = (frame + 988u) + (U32(load<U8>(frame, 1000)) << 2);
    if (load<U32>(word0, 0) == 4294967295u) goto done31;
    value9 = 1000000u;
repeat40:;
    value4 = value20;
    do {
        if (load<U8>(value4, 252)) goto done43;
        value3 = value4 + 8u;
        do {
            word0 = load<U32>(value3, 192);
            if (word0 != load<U32>(value3, 188)) goto done44;
            value3 = load<U32>(value3, 156);
        } while (value3);
        store<U8>(value4, 252, 1u);
        goto done43;
    done44:;
        do {
            if (!load<U8>(value3, 88)) goto done42;
            value3 = load<U32>(value3, 64);
            word0 = value3;
        } while (load<F64>(word0, 0) != 1.0);
    done43:;
        value4 = load<U32>(value4, 220);
    } while (value4);
    goto done30;
done42:;
    if (S32(value9) <= 0) goto done29;
    value13 = load<U32>(value3, 32);
    value5 = load<U32>(value3, 64);
    value6 = value9;
    do {
        value9 = value6 - 1u;
        value8 = value7 & 255u;
        word0 = value8;
        if (!word0) {
            word0 = load<U32>(value13, 192);
            if (word0 == load<U32>(value13, 188)) goto done47;
        }
        store<U32>(frame, 5484, value5);
        decimal3 = load<F64>(value5, 0);
        word3 = decimal3 < load<F64>(value3, 0);
        store<U32>(frame, 5440, (word3 ? 1u : 4294967295u));
        value4 = recordwriters751((frame + 5484u), (frame + 5440u), 0u, 0u);
        if (value4) {
            decimal2 = load<F64>(value5, 0);
            word2 = decimal2 < load<F64>(value3, 0);
            arg2 = word2 ? value5 : value3;
            word0 = arg2;
            if (load<U8>(word0, 88)) goto done47;
            store<U8>(arg2, 88, 1u);
            store<U32>(value13, 192, (load<U32>(value13, 192) + 1u));
            value12 = load<U32>(frame, 5484);
            word3 = S32(load<U32>(frame, 5440)) > 0;
            word0 = load<U32>((value12 + (word3 ? 64u : 44u)), 0u);
            goto done50;
        }
        value31 = load<F64>(value3, 0);
        value32 = load<F64>(value5, 0);
        value10 = load<U32>(U32(value3 + U32(U32(value31 < value32) ? 60u : 40u)), 0u);
        if (value10) {
            if (!load<U8>(value10, 226)) goto done52;
        }
        value7 = 1u;
        arg2 = U32(value31 > value32) ? value5 : value3;
        word0 = arg2;
        if (load<U8>(word0, 88)) goto done47;
        store<U8>(arg2, 88, 1u);
        store<U32>(value13, 192, (load<U32>(value13, 192) + 1u));
        goto done47;
    done52:;
        value4 = load<U32>(value10, 200);
        arg2 = 0u;
        value12 = 0u;
        value11 = 0u;
        do {
            if (!value4) goto done47;
            ++value11;
            if (arg2) {
                if (!(value12 & 1u)) goto done56;
                if (!(value11 & 1u)) goto done56;
            }
            value12 = 1u;
            arg2 = value4;
            value19 = load<U32>(arg2, 208);
            word0 = value19;
            value16 = load<U32>(arg2, 212);
            word1 = value16;
            decimal2 = load<F64>(value19, 0);
            word2 = decimal2 < load<F64>(value16, 0);
            if (load<U8>((word2 ? word0 : word1), 88u)) goto done56;
            goto done55;
        done56:;
            value4 = load<U32>(value4, 200);
            word0 = value4;
        } while (word0 != value10);
    done55:;
        value10 = U32(value31 > value32) ? value5 : value3;
        word0 = value10;
        if (!load<U8>(word0, 88)) {
            value4 = load<U32>(value5, 32);
            store<U8>(value10, 88, 1u);
            store<U32>(value4, 192, (load<U32>(value4, 192) + 1u));
        }
        value12 = load<U32>(arg2, 208);
        store<U32>(frame, 5484, value12);
        value4 = load<U32>(value12, 32);
        word0 = value4;
        if (!word0) goto done47;
        word0 = load<U32>(arg2, 212);
    done50:;
        arg2 = word0;
        if (!(recordwriters741(value13, value5, value3, (frame + 48u)))) goto done29;
        value10 = load<U32>(frame, 892);
        word0 = value10;
        value5 = load<U32>(frame, 896);
        word1 = value5;
        if (word0 == word1) goto done59;
        if (!value5) goto done60;
        value3 = value5;
        if (!value10) goto done60;
        do {
            value3 = load<U32>(value3, 20);
            word1 = value3;
        } while (U32(value5 != word1) & U32(value3 != value10));
        if (value3 != value5) goto done59;
    done60:;
        if (value8) {
            decimal2 = load<F64>(value12, 0);
            word2 = decimal2 < load<F64>(arg2, 0);
            if (load<U8>((word2 ? value12 : arg2), 88u)) goto done59;
        }
        value10 = U32(value6 < 2u);
        value6 = value9;
        value3 = arg2;
        value5 = value12;
        value13 = value4;
    } while (!value10);
    goto done29;
done59:;
    value5 = value12;
    value3 = arg2;
done47:;
    value6 = load<U32>(frame, 892);
    word0 = value6;
    arg2 = load<U32>(frame, 896);
    word1 = arg2;
    if (word0 == word1) goto done63;
    if (!arg2) goto done64;
    value4 = arg2;
    if (!value6) goto done64;
    do {
        value4 = load<U32>(value4, 20);
        word1 = value4;
    } while (U32(arg2 != word1) & U32(value4 != value6));
    if (arg2 != value4) goto done63;
done64:;
    decimal2 = load<F64>(value5, 0);
    word2 = decimal2 < load<F64>(value3, 0);
    if (!U32(load<U8>((word2 ? value5 : value3), 88u))) goto done29;
done63:;
    browserhooks859((frame + 48u));
    goto repeat40;
done32:;
    store<U8>(arg1, 8, 1u);
    store<U16>(arg1, 4, value6);
    store<U32>(arg1, 0, value3);
    goto done26;
done31:;
repeat66:;
    value5 = 0u;
repeat67:;
    arg2 = value20;
repeat68:;
    if (load<U8>(arg2, 252)) goto done69;
    if (!load<U32>(arg2, 244)) goto branch70;
    value11 = arg2 + 8u;
    value4 = 1u;
repeat71:;
    value3 = value11;
    word0 = load<U32>(value3, 192);
    if (!(word0 != load<U32>(value3, 188))) goto branch72;
repeat73:;
    value4 = load<U32>(value3, 64);
    if (load<U8>(value3, 88)) goto done74;
    if (load<U32>(value3, 68) == 2147483649u) {
        if (!browserhooks688(value3, value20)) goto done74;
        value4 = load<U32>(value3, 64);
    }
    value10 = load<U32>(value3, 32);
    store<U32>(frame, 5464, value4);
    store<U32>(frame, 5460, value3);
    store<U64>(frame, 5448, 0ull);
    store<U64>(frame, 5440, 4ull);
    value14 = 0u;
    value6 = 0u;
repeat77:;
    value7 = load<U32>(frame, 5464);
    word0 = value7;
    value8 = load<U32>(frame, 5460);
    word1 = value8;
    if (!recordreaders1358(word0, word1)) goto branch82;
    value3 = value19;
repeat83:;
    if (!(value3 & 255u)) {
        word0 = load<U32>(value10, 192);
        if (word0 == load<U32>(value10, 188)) goto done79;
    }
    store<U32>(frame, 5436, value7);
    decimal3 = load<F64>(value7, 0);
    word3 = decimal3 < load<F64>(value8, 0);
    store<U32>(frame, 5468, (word3 ? 1u : 4294967295u));
    arg2 = recordwriters751((frame + 5436u), (frame + 5468u), 0u, 0u);
    if (arg2) {
        decimal2 = load<F64>(value7, 0);
        word2 = decimal2 < load<F64>(value8, 0);
        value3 = word2 ? value7 : value8;
        word0 = value3;
        if (load<U8>(word0, 88)) goto done80;
        store<U8>(value3, 88, 1u);
        store<U32>(value10, 192, (load<U32>(value10, 192) + 1u));
        value4 = value8;
        value3 = load<U32>(frame, 5436);
        word3 = S32(load<U32>(frame, 5468)) > 0;
        value8 = load<U32>((value3 + (word3 ? 64u : 44u)), 0u);
        word0 = value7;
        goto done85;
    }
    word1 = load<U32>(frame, 5436);
    word4 = S32(load<U32>(frame, 5468)) > 0;
    word1 = load<U32>((word1 + (word4 ? 64u : 44u)), 0u);
    if (recordwriters1839(value7, word1, 0u) == 2147483648u) {
        value19 = 1u;
        decimal2 = load<F64>(value7, 0);
        word2 = decimal2 < load<F64>(value8, 0);
        arg2 = word2 ? value7 : value8;
        word0 = arg2;
        if (load<U8>(word0, 88)) goto done80;
        goto done81;
    }
    value32 = load<F64>(value8, 0);
    value31 = load<F64>(value7, 0);
    arg2 = value32 < value31;
    value16 = load<U32>((value8 + (arg2 ? 60u : 40u)), 0u);
    word0 = value16;
    if (load<U8>(word0, 226)) {
        value19 = 1u;
        arg2 = U32(value31 < value32) ? value7 : value8;
        word0 = arg2;
        if (load<U8>(word0, 88)) goto done80;
        goto done81;
    }
    arg2 = arg2 ? value8 : value7;
    value4 = load<U32>(arg2, 68);
    word0 = value4;
    if (word0 == 2147483649u) {
        word0 = load<U32>(arg2, 32);
        word0 = load<U32>(word0, 152);
        word0 = load<U32>(word0, 0);
        value4 = load<U32>(word0, 8);
        value3 = 0u;
        do {
            if (!(!browserhooks688(arg2, value4))) goto branch93;
            value5 = U32(value3 < 9u);
            ++value3;
        } while (value5);
    branch93:;
        word0 = 2147483649u;
        value4 = load<U32>(arg2, 68);
        word1 = value4;
        if (word1 == 2147483649u) goto done89;
        value31 = load<F64>(value7, 0);
        decimal0 = load<F64>(value8, 0);
        goto done91;
    }
    decimal0 = value32;
done91:;
    if (decimal0 < value31) {
        word0 = 0u - load<U32>(value8, 76);
        goto done90;
    }
    word0 = load<U32>(value7, 76);
done90:;
    arg2 = word0;
    word0 = 0u;
    if (!value4) goto done89;
    arg2 = value4 - arg2;
    word0 = arg2;
    word2 = S32(arg2) < 0;
    value3 = S32(arg2) >> (31 & 31);
    arg2 = (arg2 ^ value3) - value3;
    value3 = S32(value4) >> (31 & 31);
    value3 = (value4 ^ value3) - value3;
    word0 = U32(value4 != 2147483647u) ? U32(U32(U32(arg2 == value3) ? word2 : U32(arg2 < value3)) ? word0 : value4) : value4;
done89:;
    value3 = word0;
    value11 = load<U32>(value16, 200);
    value9 = 0u;
    value15 = 0u;
    value13 = 0u;
    do {
        arg2 = load<U32>(value11, 208);
        value4 = load<U32>(arg2, 32);
        word0 = value3;
        decimal1 = load<F64>(arg2, 0);
        value5 = load<U32>(value11, 212);
        value12 = decimal1 < load<F64>(value5, 0);
        if (value12) {
            word1 = 0u - load<U32>(arg2, 76);
            goto done96;
        }
        word1 = load<U32>(value5, 76);
    done96:;
        value17 = word1;
        value18 = word0 - word1;
        value21 = value3 == 2147483649u;
        word0 = load<U8>(U32(U32(U32(value21 | U32(value3 != value17)) | U32(U32(value3 != 0u) << 1)) + 4560416u), 0u);
        if (!(!word0)) {
            ++value13;
            if (value9) {
                if (!value15) goto done101;
                if (!(value13 & 1u)) goto done101;
            }
            value15 = U32(U32(load<U8>((value12 ? arg2 : value5), 88u)) != 0u);
            value9 = value11;
        done101:;
            word0 = load<U32>(value4, 192);
            if (word0 == load<U32>(value4, 188)) goto done98;
            goto done99;
        }
        value3 = load<U32>(value4, 192);
        word0 = value3;
        if (word0 == load<U32>(value4, 188)) goto done98;
        store<U32>(frame, 5484, arg2);
        store<U32>(frame, 5480, (value12 ? 1u : 4294967295u));
        arg2 = value12 ? arg2 : value5;
        store<U32>(frame, 5476, arg2);
        if (!load<U8>(arg2, 88)) {
            store<U8>(arg2, 88, 1u);
            store<U32>(value4, 192, (value3 + 1u));
        }
        value5 = 0u;
        store<U32>(frame, 5472, 0u);
        value12 = 1000u;
        value3 = 0u;
    repeat104:;
        value4 = recordwriters751((frame + 5484u), (frame + 5480u), (frame + 5476u), (frame + 5472u));
        word0 = value4;
        if (!word0) goto done99;
        --value12;
        word0 = value12;
        if (!word0) goto done99;
        value17 = load<U32>(value4, 192);
        word0 = value17;
        if (word0 == load<U32>(value4, 188)) goto done99;
        arg2 = value3;
        value3 = load<U32>(frame, 5476);
        word1 = value3;
        if (arg2 == word1) goto done99;
        if (value3 == value5) goto done99;
        value5 = arg2;
        if (load<U8>(value3, 88)) goto repeat104;
        store<U8>(value3, 88, 1u);
        store<U32>(value4, 192, (value17 + 1u));
        goto repeat104;
    done99:;
        arg2 = load<U32>(value11, 204);
        word0 = arg2;
        if (!word0) goto done98;
        if (load<U8>(arg2, 53)) goto done98;
        store<U8>(arg2, 53, 1u);
        if (S32(load<U32>(frame, 5448)) > S32(value6)) {
            ++value6;
            store<U32>(frame, 5452, value6);
            goto done105;
        }
        browserhooks506((frame + 5440u), value6, 1u, 0u);
        value6 = load<U32>(frame, 5452);
        value14 = load<U32>(frame, 5444);
    done105:;
        store<U32>(((value14 + (value6 << 2)) - 4u), 0u, arg2);
    done98:;
        value3 = value21 ? 2147483649u : value18;
        value11 = load<U32>(value11, 200);
        word0 = value11;
    } while (word0 != value16);
    decimal2 = load<F64>(value7, 0);
    word2 = decimal2 < load<F64>(value8, 0);
    value3 = word2 ? value7 : value8;
    word0 = value3;
    if (!load<U8>(word0, 88)) {
        arg2 = load<U32>(value7, 32);
        store<U8>(value3, 88, 1u);
        store<U32>(arg2, 192, (load<U32>(arg2, 192) + 1u));
    }
    if (!value9) goto done80;
    value3 = load<U32>(value9, 208);
    store<U32>(frame, 5436, value3);
    arg2 = load<U32>(value3, 32);
    word0 = arg2;
    if (!word0) goto done80;
    value8 = load<U32>(value9, 212);
    value4 = load<U32>(frame, 5460);
    word0 = load<U32>(frame, 5464);
done85:;
    value5 = word0;
    value7 = value3;
    if (!(recordwriters741(value10, value5, value4, (frame + 48u)))) goto done76;
    store<U32>(frame, 5460, value8);
    store<U32>(frame, 5464, value7);
    value5 = load<U32>(frame, 892);
    word0 = value5;
    value4 = load<U32>(frame, 896);
    word1 = value4;
    if (word0 == word1) goto done108;
    if (!value4) goto done109;
    value3 = value4;
    if (!value5) goto done109;
    do {
        value3 = load<U32>(value3, 20);
        word1 = value3;
    } while (U32(value4 != word1) & U32(value3 != value5));
    if (value3 != value4) goto done108;
done109:;
    value3 = 0u;
    value10 = arg2;
    if (!value19) goto repeat83;
    value3 = 1u;
    decimal2 = load<F64>(value7, 0);
    word2 = decimal2 < load<F64>(value8, 0);
    if (!U32(load<U8>((word2 ? value7 : value8), 88u))) goto repeat83;
done108:;
    value10 = arg2;
    goto done79;
branch82:;
    store<U32>(frame, 5484, value7);
    decimal3 = load<F64>(value7, 0);
    arg2 = decimal3 < load<F64>(value8, 0);
    store<U32>(frame, 5480, (arg2 ? 1u : 4294967295u));
    arg2 = arg2 ? value7 : value8;
    store<U32>(frame, 5476, arg2);
    if (!load<U8>(arg2, 88)) {
        store<U8>(arg2, 88, 1u);
        store<U32>(value10, 192, (load<U32>(value10, 192) + 1u));
    }
    arg2 = 0u;
    store<U32>(frame, 5472, 0u);
    value5 = 1000u;
    value3 = 0u;
repeat112:;
    value9 = recordwriters751((frame + 5484u), (frame + 5480u), (frame + 5476u), (frame + 5472u));
    word0 = value9;
    if (!word0) goto done113;
    --value5;
    word0 = value5;
    if (!word0) goto done76;
    value7 = load<U32>(value9, 192);
    word0 = value7;
    if (word0 == load<U32>(value9, 188)) goto done113;
    value4 = value3;
    value3 = load<U32>(frame, 5476);
    word1 = value3;
    if (value4 == word1) goto done78;
    if (arg2 == value3) goto done78;
    arg2 = value4;
    if (load<U8>(value3, 88)) goto repeat112;
    store<U8>(value3, 88, 1u);
    store<U32>(value9, 192, (value7 + 1u));
    goto repeat112;
done113:;
    arg2 = load<U32>(frame, 5472);
    word0 = arg2;
    if (!word0) goto done78;
    if (load<U8>(arg2, 53)) goto done78;
    store<U8>(arg2, 53, 1u);
    if (S32(load<U32>(frame, 5448)) > S32(value6)) {
        ++value6;
        store<U32>(frame, 5452, value6);
        goto done114;
    }
    browserhooks506((frame + 5440u), value6, 1u, 0u);
    value6 = load<U32>(frame, 5452);
    value14 = load<U32>(frame, 5444);
done114:;
    store<U32>(((value14 + (value6 << 2)) - 4u), 0u, arg2);
    goto done78;
done81:;
    store<U8>(arg2, 88, 1u);
    store<U32>(value10, 192, (load<U32>(value10, 192) + 1u));
done80:;
    value8 = load<U32>(frame, 5460);
    value7 = load<U32>(frame, 5464);
done79:;
    if (!recordreaders1358(value7, value8)) goto done116;
    value4 = load<U32>(frame, 892);
    word0 = value4;
    arg2 = load<U32>(frame, 896);
    word1 = arg2;
    if (word0 == word1) goto done116;
    if (!arg2) goto done117;
    value3 = arg2;
    if (!value4) goto done117;
    do {
        value3 = load<U32>(value3, 20);
        word1 = value3;
    } while (U32(arg2 != word1) & U32(value3 != value4));
    if (arg2 != value3) goto done116;
done117:;
    decimal2 = load<F64>(value7, 0);
    word2 = decimal2 < load<F64>(value8, 0);
    arg2 = word2 ? value7 : value8;
    word0 = arg2;
    if (load<U8>(word0, 88)) goto done116;
    if (!(recordwriters741(value10, value7, value8, (frame + 48u)))) goto done76;
    if (load<U8>(arg2, 88)) goto done116;
    store<U8>(arg2, 88, 1u);
    store<U32>(value10, 192, (load<U32>(value10, 192) + 1u));
done116:;
    browserhooks859((frame + 48u));
done78:;
repeat120:;
    value14 = load<U32>(frame, 5444);
    if (!value6) goto done119;
    arg2 = value6 - 1u;
    value17 = load<U32>((value14 + (arg2 << 2)), 0u);
    store<U32>(frame, 5452, arg2);
    word1 = load<U32>(value17, 20);
    value3 = load<U32>(word1, 16);
    store<U32>(frame, 5464, value3);
    store<U32>(frame, 5460, 0u);
    store<U8>(frame, 5480, 1u);
    value3 = recordwriters1846(value3, (frame + 5464u), (frame + 5460u), (frame + 5480u));
    if (value3) {
        store<U32>(frame, 5464, load<U32>(value3, 208));
        store<U32>(frame, 5460, load<U32>(value3, 212));
        if (S32(load<U32>(frame, 5448)) >= S32(value6)) {
            store<U32>(frame, 5452, value6);
            goto done123;
        }
        browserhooks506((frame + 5440u), arg2, 1u, 0u);
        value6 = load<U32>(frame, 5452);
        value14 = load<U32>(frame, 5444);
    done123:;
        store<U32>(((value14 + (value6 << 2)) - 4u), 0u, value17);
        word0 = load<U32>(value3, 208);
        value10 = load<U32>(word0, 32);
        goto done121;
    }
    value13 = 2u;
    if (load<U8>(frame, 5480)) {
        value6 = arg2;
        goto done125;
    }
    value13 = 1u;
    value8 = load<U32>(frame, 5464);
    value7 = load<U32>(frame, 5460);
    decimal1 = load<F64>(value7, 0);
    value15 = recordwriters1831(value8, decimal1, (frame + 5484u), (frame + 5476u));
    word0 = value15;
    if (!word0) {
        value10 = 0u;
        value6 = arg2;
        goto done125;
    }
    if (load<U32>(frame, 5484) == 2147483649u) {
        value6 = arg2;
        value13 = 2u;
        goto done125;
    }
    if (!load<U8>(frame, 5476)) {
        value5 = 0u;
        value3 = load<U32>(value15, 200);
        word0 = value3;
        if (word0 != value15) goto done131;
        goto done129;
    }
    value5 = load<U32>(value15, 208);
    value9 = load<U32>(value15, 212);
    value32 = load<F64>(value5, 0);
    value31 = load<F64>(value9, 0);
    value11 = U32(value32 < value31) ? value5 : value9;
    value4 = load<U32>(value11, 68);
    word0 = value4;
    if (word0 == 2147483649u) {
        word0 = load<U32>(value11, 32);
        word0 = load<U32>(word0, 152);
        word0 = load<U32>(word0, 0);
        value4 = load<U32>(word0, 8);
        value3 = 0u;
        do {
            if (!(!browserhooks688(value11, value4))) goto branch137;
            value12 = U32(value3 < 9u);
            ++value3;
        } while (value12);
    branch137:;
        word0 = 2147483649u;
        value4 = load<U32>(value11, 68);
        word1 = value4;
        if (word1 == 2147483649u) goto done133;
        value31 = load<F64>(value9, 0);
        decimal0 = load<F64>(value5, 0);
        goto done135;
    }
    decimal0 = value32;
done135:;
    if (decimal0 < value31) {
        word0 = 0u - load<U32>(value5, 76);
        goto done134;
    }
    word0 = load<U32>(value9, 76);
done134:;
    value3 = word0;
    word0 = 0u;
    if (!value4) goto done133;
    value3 = value4 - value3;
    word0 = value3;
    word2 = S32(value3) < 0;
    value5 = S32(value3) >> (31 & 31);
    value3 = (value3 ^ value5) - value5;
    value5 = S32(value4) >> (31 & 31);
    value5 = (value4 ^ value5) - value5;
    word0 = U32(value4 != 2147483647u) ? U32(U32(U32(value3 == value5) ? word2 : U32(value3 < value5)) ? word0 : value4) : value4;
done133:;
    value3 = word0;
    value5 = 0u;
    value4 = load<U32>(value15, 200);
    word0 = value4;
    if (word0 == value15) goto done129;
    do {
        word0 = 2147483649u;
        word1 = value3;
        value11 = load<U32>(value4, 208);
        decimal2 = load<F64>(value11, 0);
        value16 = load<U32>(value4, 212);
        word3 = value16;
        if (decimal2 < load<F64>(word3, 0)) {
            value9 = value11;
            word2 = 0u - load<U32>(value9, 76);
            goto done140;
        }
        value9 = value16;
        word2 = load<U32>(value9, 76);
    done140:;
        value12 = U32(U32(value3 == 2147483649u) ? word0 : (word1 - word2));
        if (!load<U8>(value9, 88)) {
            value9 = load<U32>(value11, 32);
            word3 = value3;
            word4 = S32(value3) < 0;
            value18 = S32(value3) >> (31 & 31);
            value3 = (value3 ^ value18) - value18;
            value18 = S32(value12) >> (31 & 31);
            value18 = (value12 ^ value18) - value18;
            word0 = recordwriters1356(value11, value16, U32(U32(U32(value3 == value18) ? word4 : U32(value3 < value18)) ? value12 : word3), 0u);
            value8 = value5 ? value8 : value11;
            value7 = value5 ? value7 : value16;
            value5 = value5 ? value5 : value9;
        }
        value3 = value12;
        value4 = load<U32>(value4, 200);
        word0 = value4;
    } while (word0 != value15);
    goto done130;
done131:;
    do {
        value4 = load<U32>(value3, 208);
        value9 = load<U32>(value3, 212);
        decimal2 = load<F64>(value4, 0);
        word2 = decimal2 < load<F64>(value9, 0);
        value11 = word2 ? value4 : value9;
        word0 = value11;
        if (load<U8>(word0, 88)) goto done144;
        if (value5) goto done144;
        value5 = 0u;
        if (load<U32>(value11, 68) == 2147483649u) goto done144;
        value5 = load<U32>(value4, 32);
        value7 = value9;
        value8 = value4;
    done144:;
        value3 = load<U32>(value3, 200);
        word0 = value3;
    } while (word0 != value15);
done130:;
    store<U32>(frame, 5460, value7);
    store<U32>(frame, 5464, value8);
    if (!value5) {
        value13 = 0u;
        value6 = arg2;
        goto done125;
    }
    if (S32(load<U32>(frame, 5448)) >= S32(value6)) {
        store<U32>(frame, 5452, value6);
        goto done146;
    }
    browserhooks506((frame + 5440u), arg2, 1u, 0u);
    value6 = load<U32>(frame, 5452);
    value14 = load<U32>(frame, 5444);
done146:;
    store<U32>(((value14 + (value6 << 2)) - 4u), 0u, value17);
    value10 = value5;
    goto done125;
done129:;
    value6 = arg2;
    value13 = 0u;
done125:;
    if (value13 != 1u) goto repeat120;
done121:;
    if (value10) goto repeat77;
done119:;
    if (!value14) goto repeat66;
    freeblock(value14);
    goto repeat66;
done76:;
    arg2 = load<U32>(frame, 5444);
    word0 = arg2;
    if (!word0) goto done29;
    freeblock(arg2);
    goto done29;
done74:;
    value3 = value4;
    word0 = value3;
    if (load<F64>(word0, 0) != 1.0) goto repeat73;
    value4 = 0u;
branch72:;
    value11 = load<U32>(value11, 156);
    if (value11) goto repeat71;
    if (!(value4 & 1u)) goto done69;
branch70:;
    store<U8>(arg2, 252, 1u);
done69:;
    arg2 = load<U32>(arg2, 220);
    if (arg2) goto repeat68;
    ++value5;
    word0 = value5;
    if (word0 != 10u) goto repeat67;
done30:;
    arg2 = frame + 48u;
    browserhooks1295(arg2);
    owners471((frame + 5440u), arg2, 0u);
    store<U8>(frame, 452, 0u);
    store<U32>(frame, 448, 4294967295u);
    store<U16>(frame, 436, 0u);
    store<U32>(frame, 428, 0u);
    store<U32>(frame, 352, 0u);
    store<U32>(frame, 308, 0u);
    store<U64>(frame, 440, 4ull);
    arg2 = load<U32>(frame, 5440);
    store<U32>(frame, 5440, 0u);
    store<U32>(arg1, 0, arg2);
    arg2 = U32(load<U16>(frame, 5444));
    store<U8>(arg1, 8, 1u);
    store<U16>(arg1, 4, arg2);
    goto done28;
done29:;
    store<U8>(arg1, 8, 0u);
    store<U8>(arg1, 0, 0u);
done28:;
    if (!(U32(load<U8>(frame, 884)) & 1u)) goto done148;
    arg1 = load<U32>(frame, 876);
    word0 = arg1;
    if (!word0) goto done148;
    freeblock(arg1);
done148:;
    arg1 = load<U32>(frame, 868);
    if (arg1) {
        value3 = load<U32>(frame, 864);
        arg1 = value3 + (arg1 * 408u);
        do {
            if (!(U32(load<U8>(value3, 384)) & 1u)) goto done151;
            arg2 = load<U32>(value3, 376);
            word0 = arg2;
            if (!word0) goto done151;
            freeblock(arg2);
        done151:;
            if (!(U32(load<U8>(value3, 308)) & 1u)) goto done152;
            arg2 = load<U32>(value3, 300);
            word0 = arg2;
            if (!word0) goto done152;
            freeblock(arg2);
        done152:;
            if (!(U32(load<U8>(value3, 264)) & 1u)) goto done153;
            arg2 = load<U32>(value3, 256);
            word0 = arg2;
            if (!word0) goto done153;
            freeblock(arg2);
        done153:;
            value3 = value3 + 408u;
            word0 = value3;
        } while (word0 < arg1);
    }
    if (!(U32(load<U8>(frame, 872)) & 1u)) goto done154;
    arg1 = load<U32>(frame, 864);
    word0 = arg1;
    if (!word0) goto done154;
    freeblock(arg1);
done154:;
    if (!(U32(load<U8>(frame, 840)) & 1u)) goto done155;
    arg1 = load<U32>(frame, 832);
    word0 = arg1;
    if (!word0) goto done155;
    freeblock(arg1);
done155:;
    if (!(U32(load<U8>(frame, 764)) & 1u)) goto done156;
    arg1 = load<U32>(frame, 756);
    word0 = arg1;
    if (!word0) goto done156;
    freeblock(arg1);
done156:;
    if (!(U32(load<U8>(frame, 720)) & 1u)) goto done157;
    arg1 = load<U32>(frame, 712);
    word0 = arg1;
    if (!word0) goto done157;
    freeblock(arg1);
done157:;
    if (!(U32(load<U8>(frame, 432)) & 1u)) goto done158;
    arg1 = load<U32>(frame, 424);
    word0 = arg1;
    if (!word0) goto done158;
    freeblock(arg1);
done158:;
    if (!(U32(load<U8>(frame, 356)) & 1u)) goto done159;
    arg1 = load<U32>(frame, 348);
    word0 = arg1;
    if (!word0) goto done159;
    freeblock(arg1);
done159:;
    if (!(U32(load<U8>(frame, 312)) & 1u)) goto done26;
    arg1 = load<U32>(frame, 304);
    word0 = arg1;
    if (!word0) goto done26;
    freeblock(arg1);
done26:;
    arg1 = load<U32>(frame, 948);
    if (arg1) {
        freeblock(arg1);
    }
    arg1 = load<U32>(frame, 932);
    if (arg1) {
        freeblock(arg1);
    }
    arg1 = load<U32>(frame, 916);
    if (arg1) {
        freeblock(arg1);
    }
    value3 = load<U32>(frame, 5416);
    word0 = value3;
    if (!word0) goto done2;
    do {
        arg1 = U32(load<U8>((value3 - 1u), 0u));
        word1 = load<U32>((value3 - 5u), 0u);
        arg2 = reinterpret_cast<U32(*)(U32)>(word1)(value3);
        value3 = arg2 - arg1;
    } while (arg2);
done2:;
    clientmem::popframe(frame, 5488);
}

// 原函式 1106
void indirect1106(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, word0, word1, word2, word3, word4;
    U32 word5;
    value6 = U32(S32(arg2) >> (8 & 31));
    word0 = arg1;
    word1 = arg3;
    if (arg2 & 1u) {
        word2 = value6 + load<U32>(arg4, 0);
        word2 = load<U32>(word2, 0);
        goto done2;
    }
    word2 = value6;
done2:;
    word2 = word2 + arg4;
    word3 = (arg2 & 2u) ? arg5 : 2u;
    word4 = arg6;
    word5 = load<U32>(arg1, 0);
    word5 = load<U32>(word5, 24);
    reinterpret_cast<void(*)(U32, U32, U32, U32, U32)>(word5)(word0, word1, word2, word3, word4);
}

// 原函式 1113
void indirect1113(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7) {
    U32 value7 = 0, frame = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, word0, word1, word2, word3;
    U32 word4;
    frame = clientmem::pushframe(16);
    word0 = load<U32>(arg7, 0);
    value11 = values631(word0);
    word0 = frame;
    word1 = load<U32>(arg7, 0);
    arg7 = values920(word1);
    word1 = arg7;
    word2 = load<U32>(arg7, 0);
    word2 = load<U32>(word2, 20);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    word0 = load<U32>(frame, 4);
    value7 = load<U8>(frame, 11);
    word1 = value7;
    if (!(((value7 & 128u) >> 7) ? word0 : word1)) {
        word4 = load<U32>(value11, 0);
        word4 = load<U32>(word4, 48);
        word0 = reinterpret_cast<U32(*)(U32, U32, U32, U32)>(word4)(value11, arg1, arg3, arg4);
        arg7 = arg4 + ((arg3 - arg1) << 2);
        store<U32>(arg6, 0, arg7);
        goto done2;
    }
    store<U32>(arg6, 0, arg4);
    value7 = arg1;
    value9 = load<U8>(value7, 0);
    switch ((value9 - 43u)) {
        case 0: goto done5;
        case 1: goto done4;
        case 2: goto done5;
        default: goto done4;
    }
done5:;
    word2 = load<U32>(value11, 0);
    word2 = load<U32>(word2, 44);
    value7 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value11, U32(S32((value9 << 24)) >> (24 & 31)));
    value9 = load<U32>(arg6, 0);
    store<U32>(arg6, 0, (value9 + 4u));
    store<U32>(value9, 0, value7);
    value7 = arg1 + 1u;
done4:;
    if (S32((arg3 - value7)) < 2) goto done6;
    if (U32(load<U8>(value7, 0)) != 48u) goto done6;
    if ((U32(load<U8>(value7, 1)) | 32u) != 120u) goto done6;
    word2 = load<U32>(value11, 0);
    word2 = load<U32>(word2, 44);
    value9 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value11, 48u);
    value10 = load<U32>(arg6, 0);
    store<U32>(arg6, 0, (value10 + 4u));
    store<U32>(value10, 0, value9);
    word1 = load<S8>(value7, 1);
    word2 = load<U32>(value11, 0);
    word2 = load<U32>(word2, 44);
    value9 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value11, word1);
    value10 = load<U32>(arg6, 0);
    store<U32>(arg6, 0, (value10 + 4u));
    store<U32>(value10, 0, value9);
    value7 = value7 + 2u;
done6:;
    recordwriters862(value7, arg3);
    value10 = 0u;
    word1 = load<U32>(arg7, 0);
    word1 = load<U32>(word1, 16);
    value12 = reinterpret_cast<U32(*)(U32)>(word1)(arg7);
    value9 = 0u;
    arg7 = value7;
repeat7:;
    if (arg3 <= arg7) {
        recordwriters1117((arg4 + ((value7 - arg1) << 2)), load<U32>(arg6, 0));
        word0 = load<U32>(arg6, 0);
        goto done8;
    }
    word1 = load<U32>(frame, 0);
    word3 = (U32(load<U8>(frame, 11)) & 128u) >> 7;
    if (!U32(load<U8>((value9 + (word3 ? word1 : frame)), 0u))) goto done9;
    word2 = load<U32>(frame, 0);
    word4 = (U32(load<U8>(frame, 11)) & 128u) >> 7;
    if (value10 != U32(load<S8>((value9 + (word4 ? word2 : frame)), 0u))) goto done9;
    value10 = load<U32>(arg6, 0);
    store<U32>(arg6, 0, (value10 + 4u));
    store<U32>(value10, 0, value12);
    word2 = load<U32>(frame, 4);
    value10 = load<U8>(frame, 11);
    value9 = U32(value9 + U32(value9 < ((((value10 & 128u) >> 7) ? word2 : value10) - 1u)));
    value10 = 0u;
done9:;
    word1 = load<S8>(arg7, 0);
    word2 = load<U32>(value11, 0);
    word2 = load<U32>(word2, 44);
    value13 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value11, word1);
    value14 = load<U32>(arg6, 0);
    store<U32>(arg6, 0, (value14 + 4u));
    store<U32>(value14, 0, value13);
    ++arg7;
    ++value10;
    goto repeat7;
done8:;
    arg7 = word0;
done2:;
    store<U32>(arg5, 0, U32(U32(arg2 == arg3) ? arg7 : (arg4 + ((arg2 - arg1) << 2))));
    word0 = releasetextbuffer(frame);
    clientmem::popframe(frame, 16);
}

// 原函式 1115
void indirect1115(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7) {
    U32 value7 = 0, frame = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, word0, word1, word2, word3;
    U32 word4;
    frame = clientmem::pushframe(16);
    word0 = load<U32>(arg7, 0);
    value11 = values618(word0);
    word0 = frame;
    word1 = load<U32>(arg7, 0);
    arg7 = values922(word1);
    word1 = arg7;
    word2 = load<U32>(arg7, 0);
    word2 = load<U32>(word2, 20);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    word0 = load<U32>(frame, 4);
    value7 = load<U8>(frame, 11);
    word1 = value7;
    if (!(((value7 & 128u) >> 7) ? word0 : word1)) {
        word4 = load<U32>(value11, 0);
        word4 = load<U32>(word4, 32);
        word0 = reinterpret_cast<U32(*)(U32, U32, U32, U32)>(word4)(value11, arg1, arg3, arg4);
        arg7 = arg4 + (arg3 - arg1);
        store<U32>(arg6, 0, arg7);
        goto done2;
    }
    store<U32>(arg6, 0, arg4);
    value7 = arg1;
    value9 = load<U8>(value7, 0);
    switch ((value9 - 43u)) {
        case 0: goto done5;
        case 1: goto done4;
        case 2: goto done5;
        default: goto done4;
    }
done5:;
    word2 = load<U32>(value11, 0);
    word2 = load<U32>(word2, 28);
    value7 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value11, U32(S32((value9 << 24)) >> (24 & 31)));
    value9 = load<U32>(arg6, 0);
    store<U32>(arg6, 0, (value9 + 1u));
    store<U8>(value9, 0, value7);
    value7 = arg1 + 1u;
done4:;
    if (S32((arg3 - value7)) < 2) goto done6;
    if (U32(load<U8>(value7, 0)) != 48u) goto done6;
    if ((U32(load<U8>(value7, 1)) | 32u) != 120u) goto done6;
    word2 = load<U32>(value11, 0);
    word2 = load<U32>(word2, 28);
    value9 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value11, 48u);
    value10 = load<U32>(arg6, 0);
    store<U32>(arg6, 0, (value10 + 1u));
    store<U8>(value10, 0, value9);
    word1 = load<S8>(value7, 1);
    word2 = load<U32>(value11, 0);
    word2 = load<U32>(word2, 28);
    value9 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value11, word1);
    value10 = load<U32>(arg6, 0);
    store<U32>(arg6, 0, (value10 + 1u));
    store<U8>(value10, 0, value9);
    value7 = value7 + 2u;
done6:;
    recordwriters862(value7, arg3);
    value10 = 0u;
    word1 = load<U32>(arg7, 0);
    word1 = load<U32>(word1, 16);
    value12 = reinterpret_cast<U32(*)(U32)>(word1)(arg7);
    value9 = 0u;
    arg7 = value7;
repeat7:;
    if (arg3 <= arg7) {
        recordwriters862((arg4 + (value7 - arg1)), load<U32>(arg6, 0));
        word0 = load<U32>(arg6, 0);
        goto done8;
    }
    word1 = load<U32>(frame, 0);
    word3 = (U32(load<U8>(frame, 11)) & 128u) >> 7;
    if (!U32(load<U8>((value9 + (word3 ? word1 : frame)), 0u))) goto done9;
    word2 = load<U32>(frame, 0);
    word4 = (U32(load<U8>(frame, 11)) & 128u) >> 7;
    if (value10 != U32(load<S8>((value9 + (word4 ? word2 : frame)), 0u))) goto done9;
    value10 = load<U32>(arg6, 0);
    store<U32>(arg6, 0, (value10 + 1u));
    store<U8>(value10, 0, value12);
    word2 = load<U32>(frame, 4);
    value10 = load<U8>(frame, 11);
    value9 = U32(value9 + U32(value9 < ((((value10 & 128u) >> 7) ? word2 : value10) - 1u)));
    value10 = 0u;
done9:;
    word1 = load<S8>(arg7, 0);
    word2 = load<U32>(value11, 0);
    word2 = load<U32>(word2, 28);
    value13 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value11, word1);
    value14 = load<U32>(arg6, 0);
    store<U32>(arg6, 0, (value14 + 1u));
    store<U8>(value14, 0, value13);
    ++arg7;
    ++value10;
    goto repeat7;
done8:;
    arg7 = word0;
done2:;
    store<U32>(arg5, 0, U32(U32(arg2 == arg3) ? arg7 : (arg4 + (arg2 - arg1))));
    word0 = releasetextbuffer(frame);
    clientmem::popframe(frame, 16);
}

// 原函式 1116
U32 indirect1116(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7) {
    U32 value7 = 0, value8 = 0, frame = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, word0;
    U32 word1, word2, word3;
    frame = clientmem::pushframe(128);
    store<U32>(frame, 120, arg2);
    store<U32>(frame, 16, 1815u);
    arg2 = frame + 8u;
    store<U32>(arg2, 0, 0u);
    value8 = frame + 16u;
    store<U32>(arg2, 4, load<U32>(value8, 0));
    value13 = arg2;
    value10 = sdiv<S32>((arg4 - arg3), 12u);
    word0 = value10;
    if (word0 >= 101u) {
        value8 = allocblock(value10);
        word0 = value8;
        if (!word0) goto done2;
        arg2 = load<U32>(value13, 0);
        store<U32>(value13, 0, value8);
        if (arg2) {
            word0 = arg2;
            word1 = load<U32>(value13, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
    }
    value7 = value8;
    arg2 = arg3;
repeat5:;
    if (arg2 == arg4) {
    repeat7:;
        word0 = values617(arg1, (frame + 120u));
        if (!(value10 ? word0 : 0u)) {
            if (!(values564(arg1, (frame + 120u)))) goto done8;
            store<U32>(arg6, 0, (load<U32>(arg6, 0) | 2u));
            goto done8;
        }
        value7 = load<U32>(arg1, 0);
        arg2 = load<U32>(value7, 12);
        word0 = arg2;
        if (word0 == load<U32>(value7, 16)) {
            word1 = load<U32>(value7, 0);
            word1 = load<U32>(word1, 36);
            word0 = reinterpret_cast<U32(*)(U32)>(word1)(value7);
            goto done10;
        }
        word0 = load<U32>(arg2, 0);
    done10:;
        value14 = word0;
        if (!arg7) {
            word2 = load<U32>(arg5, 0);
            word2 = load<U32>(word2, 28);
            value14 = reinterpret_cast<U32(*)(U32, U32)>(word2)(arg5, value14);
        }
        value11 = value16 + 1u;
        value17 = 0u;
        value7 = value8;
        arg2 = arg3;
    repeat13:;
        if (arg2 == arg4) {
            value16 = value11;
            if (!value17) goto repeat7;
            word0 = recordreaders582(arg1);
            value7 = value8;
            arg2 = arg3;
            if ((value10 + value12) < 2u) goto repeat7;
        repeat15:;
            if (arg2 == arg4) {
                goto repeat7;
            }
            if (U32(load<U8>(value7, 0)) != 2u) goto done17;
            word1 = load<U32>(arg2, 4);
            value11 = load<U8>(arg2, 11);
            word2 = value11;
            if (value16 == (((value11 & 128u) >> 7) ? word1 : word2)) goto done17;
            store<U8>(value7, 0, 0u);
            --value12;
        done17:;
            ++value7;
            arg2 = arg2 + 12u;
            goto repeat15;
        }
        if (U32(load<U8>(value7, 0)) != 1u) goto done18;
        word1 = load<U32>(arg2, 0);
        word3 = (U32(load<U8>(arg2, 11)) & 128u) >> 7;
        value15 = load<U32>(((value16 << 2) + (word3 ? word1 : arg2)), 0u);
        if (arg7) {
            word0 = value15;
            goto done20;
        }
        word2 = load<U32>(arg5, 0);
        word2 = load<U32>(word2, 28);
        word0 = reinterpret_cast<U32(*)(U32, U32)>(word2)(arg5, value15);
    done20:;
        if (word0 == value14) {
            value17 = 1u;
            word1 = load<U32>(arg2, 4);
            value15 = load<U8>(arg2, 11);
            word2 = value15;
            if (value11 != (((value15 & 128u) >> 7) ? word1 : word2)) goto done18;
            store<U8>(value7, 0, 2u);
            ++value12;
            goto done19;
        }
        store<U8>(value7, 0, 0u);
    done19:;
        --value10;
    done18:;
        ++value7;
        arg2 = arg2 + 12u;
        goto repeat13;
    done8:;
    repeat24:;
        if (!(arg3 == arg4)) {
            if (U32(load<U8>(value8, 0)) != 2u) {
                ++value8;
                arg3 = arg3 + 12u;
                goto repeat24;
            }
            arg4 = arg3;
            goto done22;
        }
        store<U32>(arg6, 0, (load<U32>(arg6, 0) | 4u));
    done22:;
        arg1 = value13;
        arg2 = load<U32>(arg1, 0);
        store<U32>(arg1, 0, 0u);
        if (arg2) {
            word0 = arg2;
            word1 = load<U32>(arg1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        clientmem::popframe(frame, 128);
        return arg4;
    }
    word0 = load<U32>(arg2, 4);
    value11 = load<U8>(arg2, 11);
    word1 = value11;
    if (((value11 & 128u) >> 7) ? word0 : word1) {
        store<U8>(value7, 0, 1u);
        goto done27;
    }
    store<U8>(value7, 0, 2u);
    ++value12;
    --value10;
done27:;
    ++value7;
    arg2 = arg2 + 12u;
    goto repeat5;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1118
U32 indirect1118(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7) {
    U32 value7 = 0, value8 = 0, frame = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, word0;
    U32 word1, word2, word3;
    frame = clientmem::pushframe(128);
    store<U32>(frame, 120, arg2);
    store<U32>(frame, 16, 1815u);
    arg2 = frame + 8u;
    store<U32>(arg2, 0, 0u);
    value8 = frame + 16u;
    store<U32>(arg2, 4, load<U32>(value8, 0));
    value13 = arg2;
    value10 = sdiv<S32>((arg4 - arg3), 12u);
    word0 = value10;
    if (word0 >= 101u) {
        value8 = allocblock(value10);
        word0 = value8;
        if (!word0) goto done2;
        arg2 = load<U32>(value13, 0);
        store<U32>(value13, 0, value8);
        if (arg2) {
            word0 = arg2;
            word1 = load<U32>(value13, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
    }
    value7 = value8;
    arg2 = arg3;
repeat5:;
    if (arg2 == arg4) {
    repeat7:;
        word0 = values602(arg1, (frame + 120u));
        if (!(value10 ? word0 : 0u)) {
            if (!(values553(arg1, (frame + 120u)))) goto done8;
            store<U32>(arg6, 0, (load<U32>(arg6, 0) | 2u));
            goto done8;
        }
        value7 = load<U32>(arg1, 0);
        arg2 = load<U32>(value7, 12);
        word0 = arg2;
        if (word0 == load<U32>(value7, 16)) {
            word1 = load<U32>(value7, 0);
            word1 = load<U32>(word1, 36);
            word0 = reinterpret_cast<U32(*)(U32)>(word1)(value7);
            goto done10;
        }
        word0 = load<U8>(arg2, 0);
    done10:;
        value14 = U32(S32((word0 << 24)) >> (24 & 31));
        if (!arg7) {
            word2 = load<U32>(arg5, 0);
            word2 = load<U32>(word2, 12);
            value14 = reinterpret_cast<U32(*)(U32, U32)>(word2)(arg5, value14);
        }
        value11 = value16 + 1u;
        value17 = 0u;
        value7 = value8;
        arg2 = arg3;
    repeat13:;
        if (arg2 == arg4) {
            value16 = value11;
            if (!value17) goto repeat7;
            word0 = recordreaders571(arg1);
            value7 = value8;
            arg2 = arg3;
            if ((value10 + value12) < 2u) goto repeat7;
        repeat15:;
            if (arg2 == arg4) {
                goto repeat7;
            }
            if (U32(load<U8>(value7, 0)) != 2u) goto done17;
            word1 = load<U32>(arg2, 4);
            value11 = load<U8>(arg2, 11);
            word2 = value11;
            if (value16 == (((value11 & 128u) >> 7) ? word1 : word2)) goto done17;
            store<U8>(value7, 0, 0u);
            --value12;
        done17:;
            ++value7;
            arg2 = arg2 + 12u;
            goto repeat15;
        }
        if (U32(load<U8>(value7, 0)) != 1u) goto done18;
        word1 = load<U32>(arg2, 0);
        word3 = (U32(load<U8>(arg2, 11)) & 128u) >> 7;
        value15 = U32(load<S8>((value16 + (word3 ? word1 : arg2)), 0u));
        word0 = value14 & 255u;
        if (arg7) {
            word1 = value15;
            goto done20;
        }
        word3 = load<U32>(arg5, 0);
        word3 = load<U32>(word3, 12);
        word1 = reinterpret_cast<U32(*)(U32, U32)>(word3)(arg5, value15);
    done20:;
        if (word0 == (word1 & 255u)) {
            value17 = 1u;
            word1 = load<U32>(arg2, 4);
            value15 = load<U8>(arg2, 11);
            word2 = value15;
            if (value11 != (((value15 & 128u) >> 7) ? word1 : word2)) goto done18;
            store<U8>(value7, 0, 2u);
            ++value12;
            goto done19;
        }
        store<U8>(value7, 0, 0u);
    done19:;
        --value10;
    done18:;
        ++value7;
        arg2 = arg2 + 12u;
        goto repeat13;
    done8:;
    repeat24:;
        if (!(arg3 == arg4)) {
            if (U32(load<U8>(value8, 0)) != 2u) {
                ++value8;
                arg3 = arg3 + 12u;
                goto repeat24;
            }
            arg4 = arg3;
            goto done22;
        }
        store<U32>(arg6, 0, (load<U32>(arg6, 0) | 4u));
    done22:;
        arg1 = value13;
        arg2 = load<U32>(arg1, 0);
        store<U32>(arg1, 0, 0u);
        if (arg2) {
            word0 = arg2;
            word1 = load<U32>(arg1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        clientmem::popframe(frame, 128);
        return arg4;
    }
    word0 = load<U32>(arg2, 4);
    value11 = load<U8>(arg2, 11);
    word1 = value11;
    if (((value11 & 128u) >> 7) ? word0 : word1) {
        store<U8>(value7, 0, 1u);
        goto done27;
    }
    store<U8>(value7, 0, 2u);
    ++value12;
    --value10;
done27:;
    ++value7;
    arg2 = arg2 + 12u;
    goto repeat5;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1122
void indirect1122(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    U32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    U32 value22 = 0, value23 = 0, value24 = 0, value25 = 0, value26 = 0, value27 = 0;
    U32 value28 = 0, value29 = 0, value30 = 0, value31 = 0, value32 = 0, value33 = 0;
    U32 word0, word1, word2, word3, word4, word5;
    F64 value34 = 0, value35 = 0, decimal2, decimal3, decimal0, decimal1;
    F32 value36 = 0, value37 = 0, value38 = 0, value39 = 0, value40 = 0, real0;
    F32 real1;
    U64 value41 = 0, value42 = 0, value43 = 0;
    frame = clientmem::pushframe(5584);
    value7 = U32(load<U8>(arg3, 4));
    value5 = U32(load<U8>(arg2, 4));
    store<U64>((frame + 5520u), 0u, 0ull);
    store<U64>(frame, 5512, 0ull);
    store<U64>((frame + 5504u), 0u, 0ull);
    store<U64>(frame, 5496, 0ull);
    value5 = (value5 >> 1) & 1u;
    word2 = (arg4 << 4) | (value5 << 3);
    arg4 = (value7 >> 1) & 1u;
    value9 = load<U32>(((word2 | (arg4 << 2)) + 4560592u), 0u);
    value5 = load<U8>(((((value9 << 2) | (value5 << 1)) | arg4) + 4560672u), 0u);
    value11 = value5 ? 3u : 1u;
    if (value9 != 1u) goto done3;
    word0 = load<U32>(arg2, 0);
    if (!(recordwriters1409(word0, (frame + 5512u), 0u, 0u))) goto done3;
    word0 = load<U32>(arg3, 0);
    if (!(recordwriters1409(word0, (frame + 5496u), 0u, 0u))) goto done3;
    value36 = load<F32>(frame, 5512);
    value37 = load<F32>(frame, 5496);
    value38 = U32(value36 > value37) ? value36 : value37;
    real0 = value38;
    value36 = load<F32>(frame, 5520);
    value37 = load<F32>(frame, 5504);
    value39 = U32(value36 < value37) ? value36 : value37;
    real1 = value39;
    if (!U32(real0 < real1)) goto done5;
    value36 = load<F32>(frame, 5516);
    value37 = load<F32>(frame, 5500);
    value40 = U32(value36 > value37) ? value36 : value37;
    real0 = value40;
    value36 = load<F32>(frame, 5524);
    value37 = load<F32>(frame, 5508);
    value36 = U32(value36 < value37) ? value36 : value37;
    real1 = value36;
    if (!U32(real0 < real1)) goto done5;
    store<F32>(frame, 5516, value40);
    store<F32>(frame, 5512, value38);
    store<F32>(frame, 5520, value39);
    store<F32>(frame, 5524, value36);
    value37 = (((value38 - value38) * value40) * value39) * value36;
    real0 = value37;
    if (real0 != value37) {
        store<U32>(frame, 1120, 0u);
        goto done6;
    }
    store<U32>((frame + 1404u), 0u, 0u);
    store<U64>((frame + 1396u), 0u, 5ull);
    value41 = load<U64>((frame + 5520u), 0u);
    store<U64>((frame + 1416u), 0u, value41);
    store<U64>(frame, 120, value41);
    value42 = U64(U32(__builtin_bit_cast(U32, value36))) << (32ull & 63);
    value43 = U64(U32(__builtin_bit_cast(U32, value38)));
    store<U64>((frame + 1460u), 0u, (value42 | value43));
    value41 = U64(U32(__builtin_bit_cast(U32, value39)));
    store<U64>((frame + 1452u), 0u, (value42 | value41));
    value42 = U64(U32(__builtin_bit_cast(U32, value40))) << (32ull & 63);
    store<U64>((frame + 1444u), 0u, (value42 | value41));
    store<U32>(frame, 1392, 4559971u);
    store<U32>(frame, 1388, 4u);
    value41 = load<U64>(frame, 5512);
    store<U64>(frame, 1408, value41);
    store<U8>(frame, 1432, 1u);
    store<U32>(frame, 1428, 0u);
    store<U8>(frame, 1424, 0u);
    store<U64>(frame, 112, value41);
    arg2 = frame + 1436u;
    store<U32>(frame, 1384, arg2);
    store<U64>(frame, 1436, (value42 | value43));
    store<U8>(frame, 128, 1u);
    store<U64>(frame, 8, load<U64>(frame, 120));
    store<U32>(frame, 16, load<U32>(frame, 128));
    store<U64>(frame, 0, load<U64>(frame, 112));
    owners541((frame + 1120u), arg2, 4u, 4559971u, 5u, 0u, 0u, frame, 1u, 1u);
done6:;
    owners1904((frame + 1384u), (frame + 1120u), 0u, 0u);
    arg3 = load<U32>(frame, 1120);
    word0 = arg3;
    if (!word0) goto done8;
    arg2 = load<U32>(arg3, 0);
    store<U32>(arg3, 0, (arg2 - 1u));
    if (arg2 != 1u) goto done8;
    indirect371((arg3 + 4u));
    freeblock(arg3);
done8:;
    arg2 = load<U32>(frame, 1384);
    goto done4;
done5:;
    if (load<U8>(6563224u, 0)) {
        arg2 = load<U32>(6563220u, 0);
        goto done9;
    }
    arg2 = frame + 1400u;
    store<U8>(arg2, 0, 0u);
    store<U64>(frame, 32, (load<U64>((frame + 1392u), 0u)));
    store<U32>(frame, 40, load<U32>(arg2, 0));
    store<U8>(frame, 1384, 0u);
    store<U64>(frame, 24, load<U64>(frame, 1384));
    owners541((frame + 112u), 0u, 0u, 0u, 0u, 0u, 0u, (frame + 24u), 0u, 0u);
    store<U8>(6563224u, 0, 1u);
    arg2 = load<U32>(frame, 112);
    store<U32>(6563220u, 0, arg2);
done9:;
    if (arg2) {
        store<U32>(arg2, 0, (load<U32>(arg2, 0) + 1u));
    }
    store<U16>(frame, 1388, 0u);
    store<U32>(frame, 1384, arg2);
done4:;
    if (arg2) {
        store<U32>(arg2, 0, (load<U32>(arg2, 0) + 1u));
    }
    store<U8>(frame, 104, 1u);
    store<U32>(frame, 96, arg2);
    store<U16>(frame, 100, ((U32(load<U8>(frame, 1389)) << 8) | value11));
    arg3 = load<U32>(frame, 1384);
    word0 = arg3;
    if (!word0) goto done2;
    arg2 = load<U32>(arg3, 0);
    store<U32>(arg3, 0, (arg2 - 1u));
    if (arg2 != 1u) goto done2;
    indirect371((arg3 + 4u));
    freeblock(arg3);
    goto done2;
done3:;
    word0 = load<U32>(arg2, 0);
    if (load<U32>(word0, 56)) {
        word0 = load<U32>(arg3, 0);
        if (load<U32>(word0, 56)) goto done13;
    }
    if (load<U8>(6563224u, 0)) {
        arg4 = load<U32>(6563220u, 0);
        goto done15;
    }
    arg4 = frame + 1400u;
    store<U8>(arg4, 0, 0u);
    store<U64>(frame, 56, (load<U64>((frame + 1392u), 0u)));
    store<U32>((frame + 64u), 0u, load<U32>(arg4, 0));
    store<U8>(frame, 1384, 0u);
    store<U64>(frame, 48, load<U64>(frame, 1384));
    owners541((frame + 112u), 0u, 0u, 0u, 0u, 0u, 0u, (frame + 48u), 0u, 0u);
    store<U8>(6563224u, 0, 1u);
    arg4 = load<U32>(frame, 112);
    store<U32>(6563220u, 0, arg4);
done15:;
    if (arg4) {
        store<U32>(arg4, 0, (load<U32>(arg4, 0) + 1u));
    }
    store<U16>(frame, 1388, 0u);
    store<U32>(frame, 1384, arg4);
    switch (value9) {
        case 0: goto done21;
        case 1: goto done18;
        case 2: goto done22;
        case 3: goto done22;
        case 4: goto done20;
        default: goto done18;
    }
done22:;
    word2 = load<U32>(arg2, 0);
    word2 = load<U32>(word2, 56);
    arg2 = word2 ? arg2 : arg3;
    goto done19;
done21:;
    word0 = load<U32>(arg2, 0);
    if (load<U32>(word0, 56)) goto done19;
    goto done18;
done20:;
    arg2 = arg3;
    word0 = load<U32>(arg2, 0);
    if (!load<U32>(word0, 56)) goto done18;
done19:;
    if ((frame + 1384u) == arg2) goto done23;
    arg3 = load<U32>(arg2, 0);
    if (arg3) {
        store<U32>(arg3, 0, (load<U32>(arg3, 0) + 1u));
        arg4 = load<U32>(frame, 1384);
    }
    store<U32>(frame, 1384, arg3);
    if (!arg4) goto done23;
    arg3 = load<U32>(arg4, 0);
    store<U32>(arg4, 0, (arg3 - 1u));
    if (arg3 != 1u) goto done23;
    indirect371((arg4 + 4u));
    freeblock(arg4);
done23:;
    value10 = load<U16>(arg2, 4);
    store<U16>(frame, 1388, value10);
done18:;
    if (((value10 >> 1) & 1u) != value5) {
        store<U8>(frame, 1388, (value10 ^ 2u));
    }
    indirect1105((frame + 96u), (frame + 1384u));
    arg3 = load<U32>(frame, 1384);
    word0 = arg3;
    if (!word0) goto done2;
    arg2 = load<U32>(arg3, 0);
    store<U32>(arg3, 0, (arg2 - 1u));
    if (arg2 != 1u) goto done2;
    indirect371((arg3 + 4u));
    freeblock(arg3);
    goto done2;
done13:;
    store<U32>(frame, 5492, 262144u);
    store<U8>(frame, 1388, 0u);
    store<U32>(frame, 1384, 437u);
    value5 = frame + 5480u;
    store<U32>(frame, 5488, value5);
    arg4 = (frame + 1384u) | 5u;
    store<U32>(frame, 5484, arg4);
    store<U32>(frame, 5480, arg4);
    store<U64>((frame + 1304u), 0u, 0ull);
    store<U64>((frame + 1296u), 0u, 0ull);
    store<U64>((frame + 1344u), 0u, 0ull);
    store<U64>((frame + 1352u), 0u, 0ull);
    store<U8>(frame, 1372, 0u);
    store<U32>(frame, 1364, 0u);
    store<U64>(frame, 1336, 0ull);
    value10 = frame + 1120u;
    store<U32>(frame, 1116, value10);
    store<U16>(frame, 1113, 256u);
    store<U32>(frame, 1108, 0u);
    store<U32>(frame, 1096, value5);
    store<U32>(frame, 1104, value10);
    store<U8>((frame + 1088u), 0u, 0u);
    store<U32>(frame, 1084, 0u);
    store<U64>(frame, 1072, 0ull);
    store<U32>(frame, 1100, (frame + 1072u));
    value5 = frame + 1096u;
    store<U32>(frame, 1080, value5);
    store<U8>((frame + 1044u), 0u, 0u);
    store<U64>(frame, 1016, 0ull);
    store<U64>(frame, 1000, 0ull);
    store<U64>(frame, 984, 0ull);
    store<U64>(frame, 1008, 1ull);
    store<U64>(frame, 992, 4ull);
    store<U64>(frame, 976, 8ull);
    store<U16>(frame, 1064, 0u);
    value7 = value9 == 4u;
    arg4 = value7 ? arg3 : arg2;
    store<U32>(frame, 972, arg4);
    store<U32>(frame, 1048, value10);
    store<U32>(frame, 1024, value10);
    store<U32>(frame, 968, value5);
    word3 = U32(load<U8>(arg4, 4)) & 1u;
    arg4 = word3 ? 1u : 4294967295u;
    store<U32>((frame + 1056u), 0u, arg4);
    store<U8>(frame, 1066, 0u);
    store<U32>(frame, 1052, arg4);
    store<U32>(frame, 1060, (recordwriters1099((frame + 968u))));
    if (load<U8>(frame, 1066)) {
        store<U8>(frame, 104, 0u);
        store<U8>(frame, 96, 0u);
        goto done26;
    }
    arg4 = frame + 1052u;
    word0 = arg4 + (U32(load<U8>(frame, 1064)) << 2);
    value26 = load<U32>(word0, 0);
    store<U32>(frame, 1020, (load<U32>(frame, 1020) - 1u));
    arg2 = value7 ? arg2 : arg3;
    store<U32>(frame, 972, arg2);
    word3 = U32(load<U8>(arg2, 4)) & 1u;
    store<U32>(frame, 1056, (word3 ? 1u : 4294967295u));
    arg2 = frame + 968u;
    word0 = recordwriters1099(arg2);
    if (!recordwriters1296(arg2)) {
        store<U8>(frame, 104, 0u);
        store<U8>(frame, 96, 0u);
        goto done26;
    }
    word2 = arg4 + (U32(load<U8>(frame, 1064)) << 2);
    value28 = load<U32>(word2, 0);
    word2 = value28;
    if (!U32(owners1830((frame + 1116u), U32(value26 == 1u), U32(word2 == 1u)))) {
        if (load<U8>(6563224u, 0)) {
            arg2 = load<U32>(6563220u, 0);
            goto done31;
        }
        store<U8>(frame, 128, 0u);
        store<U64>(frame, 80, load<U64>(frame, 120));
        store<U32>(frame, 88, load<U32>(frame, 128));
        store<U8>(frame, 112, 0u);
        store<U64>(frame, 72, load<U64>(frame, 112));
        owners541((frame + 5536u), 0u, 0u, 0u, 0u, 0u, 0u, (frame + 72u), 0u, 0u);
        store<U8>(6563224u, 0, 1u);
        arg2 = load<U32>(frame, 5536);
        store<U32>(6563220u, 0, arg2);
    done31:;
        if (!arg2) goto done29;
        store<U32>(arg2, 0, (load<U32>(arg2, 0) + 2u));
        store<U16>(frame, 100, value11);
        store<U32>(frame, 96, arg2);
        store<U8>(frame, 104, 1u);
        arg3 = load<U32>(arg2, 0);
        store<U32>(arg2, 0, (arg3 - 1u));
        if (arg3 != 1u) goto done26;
        indirect371((arg2 + 4u));
        freeblock(arg2);
        goto done26;
    }
    arg4 = load<U32>(frame, 1116);
    arg3 = arg4;
    word0 = arg3;
    do {
        arg2 = arg3;
        do {
            if (!(indirect1893(arg3, arg2, (frame + 1072u)))) goto branch35;
            arg2 = load<U32>(arg2, 220);
        } while (arg2);
    branch35:;
        arg3 = load<U32>(arg3, 220);
    } while (arg3);
    if (!(indirect1828(arg4, (frame + 1072u)))) {
        store<U8>(frame, 104, 0u);
        store<U8>(frame, 96, 0u);
        goto done26;
    }
    value33 = value7 ? 0u : value9;
    store<U8>(frame, 518, 0u);
    store<U32>(frame, 488, (frame + 424u));
    store<U32>(frame, 412, (frame + 380u));
    store<U64>(frame, 492, 137438953472ull);
    store<U64>(frame, 416, 274877906944ull);
    store<U64>(frame, 944, 4294967296ull);
    store<U64>(frame, 936, 1ull);
    store<U16>(frame, 925, 0u);
    store<U32>(frame, 904, 32u);
    store<U32>(frame, 896, (frame + 832u));
    store<U32>(frame, 828, 64u);
    store<U32>(frame, 820, (frame + 788u));
    store<U32>(frame, 784, 64u);
    store<U32>(frame, 776, (frame + 520u));
    store<U16>(frame, 516, 0u);
    store<U32>(frame, 512, 4294967295u);
    store<U8>(frame, 501, 0u);
    store<U64>(frame, 372, 274877906944ull);
    store<U64>(frame, 504, 4ull);
    store<U64>(frame, 928, 0ull);
    store<U8>(frame, 500, value11);
    store<U32>(frame, 368, (frame + 112u));
    store<U8>(frame, 924, 0u);
    store<U64>(frame, 916, 18446744069414584320ull);
    store<U16>(frame, 908, 0u);
    store<U32>(frame, 900, 0u);
    store<U32>(frame, 824, 0u);
    store<U32>(frame, 780, 0u);
    store<U32>(frame, 912, 4u);
    store<U64>(frame, 956, 0ull);
    store<U32>(frame, 952, 0u);
    value32 = load<U32>(frame, 1116);
repeat38:;
    value7 = 0u;
repeat39:;
    arg4 = value32;
repeat41:;
    if (load<U8>(arg4, 252)) goto done42;
    if (!load<U32>(arg4, 244)) goto branch43;
    arg3 = arg4 + 8u;
    arg2 = 1u;
repeat44:;
    value21 = arg3;
    word0 = load<U32>(arg3, 192);
    if (!(word0 != load<U32>(arg3, 188))) goto branch45;
repeat46:;
    arg2 = load<U32>(value21, 64);
    if (load<U8>(value21, 88)) goto done47;
    if (load<U32>(value21, 68) == 2147483649u) {
        if (!browserhooks688(value21, value32)) goto done47;
        arg2 = load<U32>(value21, 64);
    }
    value11 = load<U32>(value21, 32);
    store<U32>(frame, 5560, arg2);
    store<U32>(frame, 5556, value21);
    store<U64>(frame, 5544, 0ull);
    store<U64>(frame, 5536, 4ull);
    value17 = 0u;
    value9 = 0u;
repeat50:;
    value8 = load<U32>(frame, 5556);
    value6 = load<U32>(frame, 5560);
    value34 = load<F64>(value8, 0);
    value35 = load<F64>(value6, 0);
    value5 = U32(value34 < value35) ? value8 : value6;
    arg2 = load<U32>(value5, 68);
    word0 = arg2;
    if (word0 == 2147483649u) {
        word0 = load<U32>(value5, 32);
        word0 = load<U32>(word0, 152);
        word0 = load<U32>(word0, 0);
        arg4 = load<U32>(word0, 8);
        arg2 = 0u;
        do {
            if (!(!browserhooks688(value5, arg4))) goto branch54;
            arg3 = U32(arg2 < 9u);
            ++arg2;
        } while (arg3);
    branch54:;
        value35 = load<F64>(value6, 0);
        value34 = load<F64>(value8, 0);
        word0 = 2147483649u;
        arg2 = load<U32>(value5, 68);
        word1 = arg2;
        if (word1 == 2147483649u) goto done51;
    }
    if (value34 < value35) {
        word0 = 0u - load<U32>(value8, 76);
        goto done55;
    }
    word0 = load<U32>(value6, 76);
done55:;
    arg3 = word0;
    word0 = 0u;
    if (!arg2) goto done51;
    arg4 = arg2 - arg3;
    word0 = arg4;
    word2 = S32(arg4) < 0;
    arg3 = S32(arg4) >> (31 & 31);
    arg4 = (arg4 ^ arg3) - arg3;
    arg3 = S32(arg2) >> (31 & 31);
    arg3 = (arg2 ^ arg3) - arg3;
    word0 = U32(arg2 != 2147483647u) ? U32(U32(U32(arg3 == arg4) ? word2 : U32(arg4 < arg3)) ? word0 : arg2) : arg2;
done51:;
    value5 = word0;
    arg3 = value34 < value35;
    arg2 = load<U32>((arg3 ? value8 : value6), 72u);
    if (arg3) {
        word0 = 0u - load<U32>(value8, 80);
        goto done57;
    }
    word0 = load<U32>(value6, 80);
done57:;
    arg3 = word0;
    if (!(!word0)) {
        arg4 = arg2 - arg3;
        word0 = arg4;
        word2 = S32(arg4) < 0;
        arg3 = S32(arg4) >> (31 & 31);
        arg4 = (arg4 ^ arg3) - arg3;
        arg3 = S32(arg2) >> (31 & 31);
        arg3 = (arg2 ^ arg3) - arg3;
        arg2 = U32(U32(arg2 != 2147483647u) ? U32(U32(U32(arg3 == arg4) ? word2 : U32(arg4 < arg3)) ? word0 : arg2) : arg2);
    }
    value23 = value33 << 4;
    word3 = load<U32>(value11, 152);
    value7 = load<U8>(word3, 253);
    arg3 = value7 ? arg2 : value5;
    word0 = value23 | U32(U32((arg3 & value26) != 0u) << 3);
    word1 = arg3;
    arg4 = value34 > value35;
    if (arg4) {
        value10 = 0u - load<U32>(value6, 76);
        word2 = 0u - load<U32>(value6, 80);
        goto done64;
    }
    value10 = load<U32>(value8, 76);
    word2 = load<U32>(value8, 80);
done64:;
    arg3 = word2;
    word0 = word0 | U32(U32(((word1 - (value7 ? word2 : value10)) & value26) != 0u) << 2);
    arg2 = value7 ? value5 : arg2;
    word0 = U32(word0 | U32(U32((arg2 & value28) != 0u) << 1)) | U32(((arg2 - (value7 ? value10 : arg3)) & value28) != 0u);
    if (!(load<U8>((word0 + 4560352u), 0u))) goto branch66;
    value5 = value31;
    arg2 = value27;
repeat67:;
    if ((arg2 & 255u)) goto done68;
    word0 = load<U32>(value11, 192);
    if (word0 != load<U32>(value11, 188)) goto done68;
    value31 = value5;
    goto done61;
done68:;
    store<U32>(frame, 5532, value6);
    decimal3 = load<F64>(value6, 0);
    word3 = decimal3 < load<F64>(value8, 0);
    store<U32>(frame, 5564, (word3 ? 1u : 4294967295u));
    value7 = recordwriters751((frame + 5532u), (frame + 5564u), 0u, 0u);
    value31 = U32(value7 != 0u);
    if (value7) {
        decimal2 = load<F64>(value6, 0);
        word2 = decimal2 < load<F64>(value8, 0);
        arg2 = word2 ? value6 : value8;
        word0 = arg2;
        if (load<U8>(word0, 88)) goto done62;
        store<U8>(arg2, 88, 1u);
        store<U32>(value11, 192, (load<U32>(value11, 192) + 1u));
        arg3 = value8;
        arg2 = load<U32>(frame, 5532);
        word3 = S32(load<U32>(frame, 5564)) > 0;
        value8 = load<U32>((arg2 + (word3 ? 64u : 44u)), 0u);
        word0 = value6;
        goto done69;
    }
    word1 = load<U32>(frame, 5532);
    word4 = S32(load<U32>(frame, 5564)) > 0;
    word1 = load<U32>((word1 + (word4 ? 64u : 44u)), 0u);
    if (recordwriters1839(value6, word1, 3u) == 2147483648u) {
        value27 = 1u;
        decimal2 = load<F64>(value6, 0);
        word2 = decimal2 < load<F64>(value8, 0);
        arg2 = word2 ? value6 : value8;
        word0 = arg2;
        if (load<U8>(word0, 88)) goto done62;
        goto done63;
    }
    value34 = load<F64>(value8, 0);
    value35 = load<F64>(value6, 0);
    arg2 = value34 < value35;
    value29 = load<U32>((value8 + (arg2 ? 60u : 40u)), 0u);
    word0 = value29;
    if (load<U8>(word0, 226)) {
        value27 = 1u;
        arg2 = U32(value34 > value35) ? value6 : value8;
        word0 = arg2;
        if (load<U8>(word0, 88)) goto done62;
        goto done63;
    }
    value7 = arg2 ? value8 : value6;
    arg3 = load<U32>(value7, 68);
    word0 = arg3;
    if (word0 == 2147483649u) {
        word0 = load<U32>(value7, 32);
        word0 = load<U32>(word0, 152);
        word0 = load<U32>(word0, 0);
        arg4 = load<U32>(word0, 8);
        arg2 = 0u;
        do {
            if (!(!browserhooks688(value7, arg4))) goto branch78;
            arg3 = U32(arg2 < 9u);
            ++arg2;
        } while (arg3);
    branch78:;
        arg3 = load<U32>(value7, 68);
        word0 = arg3;
        if (word0 == 2147483649u) {
            value34 = load<F64>(value8, 0);
            value35 = load<F64>(value6, 0);
            goto done74;
        }
        value35 = load<F64>(value6, 0);
        value34 = load<F64>(value8, 0);
    }
    value10 = value34 < value35;
    if (value10) {
        word0 = 0u - load<U32>(value8, 76);
        goto done75;
    }
    word0 = load<U32>(value6, 76);
done75:;
    arg2 = word0;
    if (!arg3) {
        arg3 = 0u;
        goto done73;
    }
    if (arg3 == 2147483647u) goto done73;
    arg2 = arg3 - arg2;
    word0 = arg2;
    arg4 = S32(arg2) >> (31 & 31);
    value7 = (arg2 ^ arg4) - arg4;
    arg4 = S32(arg3) >> (31 & 31);
    arg4 = (arg3 ^ arg4) - arg4;
    word1 = value7 < arg4;
    if (!U32(U32(arg4 == value7) ? U32(S32(word0) < 0) : word1)) goto done73;
    arg3 = arg2;
    word0 = arg3;
    if (word0 != 2147483649u) goto done73;
done74:;
    value27 = 1u;
    arg2 = U32(value34 > value35) ? value6 : value8;
    word0 = arg2;
    if (load<U8>(word0, 88)) goto done62;
    goto done63;
done73:;
    arg2 = load<U32>((value10 ? value8 : value6), 72u);
    if (value10) {
        word0 = 0u - load<U32>(value8, 80);
        goto done82;
    }
    word0 = load<U32>(value6, 80);
done82:;
    arg4 = word0;
    if (!(!word0)) {
        value7 = arg2 - arg4;
        word0 = value7;
        word2 = S32(value7) < 0;
        arg4 = S32(value7) >> (31 & 31);
        value7 = (value7 ^ arg4) - arg4;
        arg4 = S32(arg2) >> (31 & 31);
        arg4 = (arg2 ^ arg4) - arg4;
        arg2 = U32(U32(arg2 != 2147483647u) ? U32(U32(U32(arg4 == value7) ? word2 : U32(value7 < arg4)) ? word0 : arg2) : arg2);
    }
    word2 = load<U32>(value11, 152);
    arg4 = load<U8>(word2, 253);
    value12 = arg4 ? arg3 : arg2;
    value16 = arg4 ? arg2 : arg3;
    arg4 = load<U32>(value29, 200);
    arg3 = 0u;
    value18 = 0u;
    value24 = 0u;
    do {
        value13 = load<U32>(arg4, 208);
        value15 = load<U32>(value13, 32);
        word0 = value23 | U32(U32((value16 & value26) != 0u) << 3);
        word1 = value16;
        decimal2 = load<F64>(value13, 0);
        value14 = load<U32>(arg4, 212);
        value19 = decimal2 < load<F64>(value14, 0);
        if (value19) {
            value10 = 0u - load<U32>(value13, 76);
            word2 = 0u - load<U32>(value13, 80);
            goto done88;
        }
        value10 = load<U32>(value14, 76);
        word2 = load<U32>(value14, 80);
    done88:;
        value7 = word2;
        word4 = load<U32>(value15, 152);
        arg2 = load<U8>(word4, 253);
        value16 = word1 - (arg2 ? word2 : value10);
        word0 = U32(word0 | U32(U32((value16 & value26) != 0u) << 2)) | U32(U32((value12 & value28) != 0u) << 1);
        value12 = value12 - (arg2 ? value10 : value7);
        word1 = value12;
        if (load<U8>(U32(U32(word0 | U32((word1 & value28) != 0u)) + 4560352u), 0u)) {
            ++value24;
            if (arg3) {
                if (!(value18 & 1u)) goto done91;
                if (!(value24 & 1u)) goto done91;
            }
            value18 = U32(U32(load<U8>((value19 ? value13 : value14), 88u)) != 0u);
            arg3 = arg4;
        done91:;
            word0 = load<U32>(value15, 192);
            if (word0 == load<U32>(value15, 188)) goto done86;
            goto done87;
        }
        arg2 = load<U32>(value15, 192);
        word0 = arg2;
        if (word0 == load<U32>(value15, 188)) goto done86;
        store<U32>(frame, 5580, value13);
        store<U32>(frame, 5576, (value19 ? 1u : 4294967295u));
        value7 = value19 ? value13 : value14;
        store<U32>(frame, 5572, value7);
        if (!load<U8>(value7, 88)) {
            store<U8>(value7, 88, 1u);
            store<U32>(value15, 192, (arg2 + 1u));
        }
        value10 = 0u;
        store<U32>(frame, 5568, 0u);
        value14 = 1000u;
        arg2 = 0u;
    repeat94:;
        value15 = recordwriters751((frame + 5580u), (frame + 5576u), (frame + 5572u), (frame + 5568u));
        word0 = value15;
        if (!word0) goto done87;
        --value14;
        word0 = value14;
        if (!word0) goto done87;
        value19 = load<U32>(value15, 192);
        word0 = value19;
        if (word0 == load<U32>(value15, 188)) goto done87;
        value7 = arg2;
        arg2 = load<U32>(frame, 5572);
        word1 = arg2;
        if (value7 == word1) goto done87;
        if (arg2 == value10) goto done87;
        value10 = value7;
        if (load<U8>(arg2, 88)) goto repeat94;
        store<U8>(arg2, 88, 1u);
        store<U32>(value15, 192, (value19 + 1u));
        goto repeat94;
    done87:;
        arg2 = load<U32>(arg4, 204);
        word0 = arg2;
        if (!word0) goto done86;
        if (load<U8>(arg2, 53)) goto done86;
        store<U8>(arg2, 53, 1u);
        if (S32(load<U32>(frame, 5544)) > S32(value9)) {
            ++value9;
            store<U32>(frame, 5548, value9);
            goto done95;
        }
        browserhooks506((frame + 5536u), value9, 1u, 0u);
        value9 = load<U32>(frame, 5548);
        value17 = load<U32>(frame, 5540);
    done95:;
        store<U32>(((value17 + (value9 << 2)) - 4u), 0u, arg2);
    done86:;
        arg4 = load<U32>(arg4, 200);
        word0 = arg4;
    } while (word0 != value29);
    decimal2 = load<F64>(value6, 0);
    word2 = decimal2 < load<F64>(value8, 0);
    arg2 = word2 ? value6 : value8;
    word0 = arg2;
    if (!load<U8>(word0, 88)) {
        arg4 = load<U32>(value6, 32);
        store<U8>(arg2, 88, 1u);
        store<U32>(arg4, 192, (load<U32>(arg4, 192) + 1u));
    }
    if (!arg3) goto done62;
    arg2 = load<U32>(arg3, 208);
    store<U32>(frame, 5532, arg2);
    value7 = load<U32>(arg2, 32);
    word0 = value7;
    if (!word0) goto done62;
    value8 = load<U32>(arg3, 212);
    arg3 = load<U32>(frame, 5556);
    word0 = load<U32>(frame, 5560);
done69:;
    arg4 = word0;
    value6 = arg2;
    if (!(recordwriters741(value11, arg4, arg3, (frame + 112u)))) goto done49;
    store<U32>(frame, 5556, value8);
    store<U32>(frame, 5560, value6);
    arg4 = load<U32>(frame, 956);
    word0 = arg4;
    arg3 = load<U32>(frame, 960);
    word1 = arg3;
    if (word0 == word1) goto done98;
    if (!arg3) goto done99;
    arg2 = arg3;
    if (!arg4) goto done99;
    do {
        arg2 = load<U32>(arg2, 20);
        word1 = arg2;
    } while (U32(arg3 != word1) & U32(arg2 != arg4));
    if (arg2 != arg3) goto done98;
done99:;
    arg2 = 0u;
    value5 = value31;
    value11 = value7;
    if (!value27) goto repeat67;
    arg2 = 1u;
    decimal2 = load<F64>(value6, 0);
    word2 = decimal2 < load<F64>(value8, 0);
    if (!U32(load<U8>((word2 ? value6 : value8), 88u))) goto repeat67;
done98:;
    value11 = value7;
    goto done61;
branch66:;
    store<U32>(frame, 5580, value6);
    store<U32>(frame, 5576, (arg4 ? 1u : 4294967295u));
    arg2 = arg4 ? value6 : value8;
    store<U32>(frame, 5572, arg2);
    if (!load<U8>(arg2, 88)) {
        store<U8>(arg2, 88, 1u);
        store<U32>(value11, 192, (load<U32>(value11, 192) + 1u));
    }
    value7 = 0u;
    store<U32>(frame, 5568, 0u);
    value10 = 1000u;
    arg2 = 0u;
repeat102:;
    value5 = recordwriters751((frame + 5580u), (frame + 5576u), (frame + 5572u), (frame + 5568u));
    word0 = value5;
    if (!word0) goto done103;
    --value10;
    word0 = value10;
    if (!word0) goto done49;
    arg4 = load<U32>(value5, 192);
    word0 = arg4;
    if (word0 == load<U32>(value5, 188)) goto done103;
    arg3 = arg2;
    arg2 = load<U32>(frame, 5572);
    word1 = arg2;
    if (arg3 == word1) goto done60;
    if (arg2 == value7) goto done60;
    value7 = arg3;
    if (load<U8>(arg2, 88)) goto repeat102;
    store<U8>(arg2, 88, 1u);
    store<U32>(value5, 192, (arg4 + 1u));
    goto repeat102;
done103:;
    arg2 = load<U32>(frame, 5568);
    word0 = arg2;
    if (!word0) goto done60;
    if (load<U8>(arg2, 53)) goto done60;
    store<U8>(arg2, 53, 1u);
    if (S32(load<U32>(frame, 5544)) > S32(value9)) {
        ++value9;
        store<U32>(frame, 5548, value9);
        goto done104;
    }
    browserhooks506((frame + 5536u), value9, 1u, 0u);
    value9 = load<U32>(frame, 5548);
    value17 = load<U32>(frame, 5540);
done104:;
    store<U32>(((value17 + (value9 << 2)) - 4u), 0u, arg2);
    goto done60;
done63:;
    store<U8>(arg2, 88, 1u);
    store<U32>(value11, 192, (load<U32>(value11, 192) + 1u));
done62:;
    if (value27) goto done106;
    if (load<U32>(frame, 960)) goto done106;
    if (load<U32>(value11, 196) == 1u) goto done106;
    if (!load<U32>(frame, 956)) goto done106;
    value6 = load<U32>(frame, 5560);
    word1 = value6;
    value8 = load<U32>(frame, 5556);
    word2 = value8;
    if (!(recordwriters741(value11, word1, word2, (frame + 112u)))) goto done49;
    arg4 = load<U32>(frame, 956);
    word0 = arg4;
    arg3 = load<U32>(frame, 960);
    word1 = arg3;
    if (word0 == word1) goto done61;
    if (!arg3) goto done61;
    arg2 = arg3;
    if (!arg4) goto done61;
    do {
        arg2 = load<U32>(arg2, 20);
        word0 = arg2;
        if (word0 == arg3) goto done61;
    } while (arg2 != arg4);
    goto done61;
done106:;
    value8 = load<U32>(frame, 5556);
    value6 = load<U32>(frame, 5560);
    if (!(value5 & 255u)) goto done61;
    if (!(recordwriters741(value11, value6, value8, (frame + 112u)))) goto done49;
done61:;
    if (!recordreaders1358(value6, value8)) goto done108;
    arg4 = load<U32>(frame, 956);
    word0 = arg4;
    arg3 = load<U32>(frame, 960);
    word1 = arg3;
    if (word0 == word1) goto done108;
    if (!arg3) goto done109;
    arg2 = arg3;
    if (!arg4) goto done109;
    do {
        arg2 = load<U32>(arg2, 20);
        word1 = arg2;
    } while (U32(arg3 != word1) & U32(arg2 != arg4));
    if (arg2 != arg3) goto done108;
done109:;
    decimal2 = load<F64>(value6, 0);
    word2 = decimal2 < load<F64>(value8, 0);
    arg2 = word2 ? value6 : value8;
    word0 = arg2;
    if (load<U8>(word0, 88)) goto done108;
    if (!(recordwriters741(value11, value6, value8, (frame + 112u)))) goto done49;
    if (load<U8>(arg2, 88)) goto done108;
    store<U8>(arg2, 88, 1u);
    store<U32>(value11, 192, (load<U32>(value11, 192) + 1u));
done108:;
    browserhooks859((frame + 112u));
done60:;
repeat113:;
    value17 = load<U32>(frame, 5540);
    if (!value9) goto done111;
    value10 = value9 - 1u;
    value19 = load<U32>((value17 + (value10 << 2)), 0u);
    store<U32>(frame, 5548, value10);
    arg2 = value19;
    do {
        arg3 = arg2;
        arg2 = load<U32>(arg3, 20);
        word0 = arg2;
    } while (word0 != value19);
    arg2 = load<U32>(arg3, 16);
    store<U32>(frame, 5560, arg2);
    store<U32>(frame, 5556, 0u);
    store<U8>(frame, 5576, 1u);
    arg2 = recordwriters1846(arg2, (frame + 5560u), (frame + 5556u), (frame + 5576u));
    if (arg2) {
        store<U32>(frame, 5560, load<U32>(arg2, 208));
        store<U32>(frame, 5556, load<U32>(arg2, 212));
        if (S32(load<U32>(frame, 5544)) >= S32(value9)) {
            store<U32>(frame, 5548, value9);
            goto done116;
        }
        browserhooks506((frame + 5536u), value10, 1u, 0u);
        value9 = load<U32>(frame, 5548);
        value17 = load<U32>(frame, 5540);
    done116:;
        store<U32>(((value17 + (value9 << 2)) - 4u), 0u, value19);
        word0 = load<U32>(arg2, 208);
        value11 = load<U32>(word0, 32);
        goto done112;
    }
    word0 = 2u;
    if (load<U8>(frame, 5576)) goto done120;
    value24 = load<U32>(frame, 5560);
    value8 = load<U32>(frame, 5556);
    decimal1 = load<F64>(value8, 0);
    value13 = recordwriters1831(value24, decimal1, (frame + 5580u), (frame + 5572u));
    word0 = value13;
    if (!word0) goto done119;
    word0 = 2u;
    if (load<U32>(frame, 5580) == 2147483649u) goto done120;
    value15 = load<U8>(frame, 5572);
    if (value15) {
        value12 = load<U32>(value13, 208);
        value7 = load<U32>(value12, 32);
        value18 = load<U32>(value13, 212);
        value34 = load<F64>(value12, 0);
        value35 = load<F64>(value18, 0);
        value5 = U32(value34 < value35) ? value12 : value18;
        arg4 = load<U32>(value5, 68);
        word0 = arg4;
        if (word0 == 2147483649u) {
            word0 = load<U32>(value5, 32);
            word0 = load<U32>(word0, 152);
            word0 = load<U32>(word0, 0);
            arg4 = load<U32>(word0, 8);
            arg2 = 0u;
            do {
                if (!(!browserhooks688(value5, arg4))) goto branch125;
                arg3 = U32(arg2 < 9u);
                ++arg2;
            } while (arg3);
        branch125:;
            value20 = 2147483649u;
            arg4 = load<U32>(value5, 68);
            word0 = arg4;
            if (word0 == 2147483649u) goto done119;
            value35 = load<F64>(value18, 0);
            decimal0 = load<F64>(value12, 0);
            goto done123;
        }
        decimal0 = value34;
    done123:;
        if (decimal0 < value35) {
            word0 = 0u - load<U32>(value12, 76);
            goto done122;
        }
        word0 = load<U32>(value18, 76);
    done122:;
        arg2 = word0;
        if (!arg4) {
            arg4 = 0u;
            goto done127;
        }
        if (arg4 == 2147483647u) goto done127;
        arg2 = arg4 - arg2;
        word0 = arg2;
        arg3 = S32(arg2) >> (31 & 31);
        value5 = (arg2 ^ arg3) - arg3;
        arg3 = S32(arg4) >> (31 & 31);
        arg3 = (arg4 ^ arg3) - arg3;
        word1 = value5 < arg3;
        if (!U32(U32(arg3 == value5) ? U32(S32(word0) < 0) : word1)) goto done127;
        value20 = 2147483649u;
        arg4 = arg2;
        word0 = arg4;
        if (word0 == 2147483649u) goto done119;
    done127:;
        value20 = load<U32>(value13, 208);
        value5 = load<U32>(value13, 212);
        decimal2 = load<F64>(value20, 0);
        arg3 = decimal2 < load<F64>(value5, 0);
        arg2 = load<U32>((arg3 ? value20 : value5), 72u);
        value25 = 2147483649u;
        if (arg3) {
            word0 = 0u - load<U32>(value20, 80);
            goto done129;
        }
        word0 = load<U32>(value5, 80);
    done129:;
        arg3 = word0;
        if (!(!word0)) {
            value5 = arg2 - arg3;
            word0 = value5;
            word2 = S32(value5) < 0;
            arg3 = S32(value5) >> (31 & 31);
            value5 = (value5 ^ arg3) - arg3;
            arg3 = S32(arg2) >> (31 & 31);
            arg3 = (arg2 ^ arg3) - arg3;
            arg2 = U32(U32(arg2 != 2147483647u) ? U32(U32(U32(arg3 == value5) ? word2 : U32(value5 < arg3)) ? word0 : arg2) : arg2);
        }
        if (arg2 == 2147483649u) {
            arg2 = 1u;
            value11 = 0u;
            value9 = value10;
            value20 = arg4;
            value30 = 1u;
            goto done118;
        }
        word2 = load<U32>(value7, 152);
        arg3 = load<U8>(word2, 253);
        value20 = arg3 ? arg2 : arg4;
        value25 = arg3 ? arg4 : arg2;
    }
    word0 = 0u;
    arg4 = load<U32>(value13, 200);
    word1 = arg4;
    if (word1 == value13) goto done120;
    value12 = 0u;
repeat134:;
    value23 = load<U32>(arg4, 212);
    value35 = load<F64>(value23, 0);
    value14 = load<U32>(arg4, 208);
    value34 = load<F64>(value14, 0);
    value6 = load<U32>(value14, 32);
    if (!value15) {
        value16 = 0u;
        arg3 = 0u;
        value22 = 0u;
        arg2 = 0u;
        goto done135;
    }
    if (value34 < value35) {
        value22 = 0u - load<U32>(value14, 76);
        word0 = 0u - load<U32>(value14, 80);
        goto done137;
    }
    value22 = load<U32>(value23, 76);
    word0 = load<U32>(value23, 80);
done137:;
    value5 = word0;
    word0 = load<U32>(value6, 152);
    if (load<U8>(word0, 253)) {
        arg2 = value25;
        value22 = arg2 - value22;
        value25 = value22;
        word0 = value25;
        arg3 = value20;
        value16 = arg3 - value5;
        value20 = value16;
        word0 = value20;
        goto done135;
    }
    arg3 = value25;
    value16 = arg3 - value5;
    value25 = value16;
    word0 = value25;
    arg2 = value20;
    value22 = arg2 - value22;
    value20 = value22;
    word0 = value20;
done135:;
    value29 = U32(value34 < value35) ? value14 : value23;
    word0 = value29;
    if (!load<U8>(word0, 88)) {
        value18 = value12 ? value24 : value14;
        value5 = value12 ? value8 : value23;
        value7 = value12 ? value12 : value6;
        if (value12) goto done143;
        if (value15) goto done143;
        value5 = value23;
        value18 = value14;
        value7 = value6;
        if (!(load<U32>(value29, 68) == 2147483649u)) {
        done143:;
            if (!value15) goto done141;
            if (arg3 != value16) {
                word1 = arg3;
                word2 = S32(arg3) < 0;
                value12 = S32(arg3) >> (31 & 31);
                value12 = (arg3 ^ value12) - value12;
                arg3 = S32(value16) >> (31 & 31);
                arg3 = (value16 ^ arg3) - arg3;
                value16 = U32(U32(U32(arg3 == value12) ? word2 : U32(value12 < arg3)) ? value16 : word1);
            }
            word4 = arg2;
            word5 = S32(arg2) < 0;
            arg3 = S32(arg2) >> (31 & 31);
            arg3 = (arg2 ^ arg3) - arg3;
            arg2 = S32(value22) >> (31 & 31);
            arg2 = (value22 ^ arg2) - arg2;
            word0 = recordwriters1018(value6, value14, value23, U32(U32(U32(arg2 == arg3) ? word5 : U32(arg3 < arg2)) ? value22 : word4), value16, 0u);
            if (word0) goto done141;
            store<U32>(frame, 5556, value5);
            store<U32>(frame, 5560, value18);
            value30 = 0u;
            word0 = 1u;
            goto done120;
        }
        value12 = 0u;
        arg4 = load<U32>(arg4, 200);
        word0 = arg4;
        if (word0 != value13) goto repeat134;
        store<U32>(frame, 5556, value8);
        store<U32>(frame, 5560, value24);
        goto done133;
    done141:;
        value24 = value18;
        value8 = value5;
        value12 = value7;
    }
    arg4 = load<U32>(arg4, 200);
    word0 = arg4;
    if (word0 != value13) goto repeat134;
    store<U32>(frame, 5556, value8);
    store<U32>(frame, 5560, value24);
    if (!value12) goto done133;
    if (S32(load<U32>(frame, 5544)) >= S32(value9)) {
        store<U32>(frame, 5548, value9);
        goto done145;
    }
    browserhooks506((frame + 5536u), value10, 1u, 0u);
    value9 = load<U32>(frame, 5548);
    value17 = load<U32>(frame, 5540);
done145:;
    store<U32>(((value17 + (value9 << 2)) - 4u), 0u, value19);
    arg2 = 1u;
    value11 = value12;
    value30 = 1u;
    goto done118;
done133:;
    word0 = 0u;
done120:;
    arg2 = word0;
    value9 = value10;
    goto done118;
done119:;
    arg2 = 1u;
    value11 = 0u;
    value9 = value10;
    value30 = 1u;
done118:;
    if (arg2 != 1u) goto repeat113;
    if (!value30) goto done49;
done112:;
    if (value11) goto repeat50;
done111:;
    if (!value17) goto repeat38;
    freeblock(value17);
    goto repeat38;
done49:;
    arg2 = load<U32>(frame, 5540);
    if (arg2) {
        freeblock(arg2);
    }
    if (value21) {
        store<U8>(frame, 104, 0u);
        store<U8>(frame, 96, 0u);
        goto done37;
    done47:;
        value21 = arg2;
        word0 = value21;
        if (load<F64>(word0, 0) != 1.0) goto repeat46;
        arg2 = 0u;
    branch45:;
        arg3 = load<U32>(arg3, 156);
        if (arg3) goto repeat44;
        if (!(arg2 & 1u)) goto done42;
    branch43:;
        store<U8>(arg4, 252, 1u);
    done42:;
        arg4 = load<U32>(arg4, 220);
        if (arg4) goto repeat41;
        ++value7;
        word0 = value7;
        if (word0 != 10u) goto repeat39;
    }
    arg2 = frame + 112u;
    browserhooks1295(arg2);
    owners471((frame + 5536u), arg2, 0u);
    store<U8>(frame, 516, 0u);
    store<U32>(frame, 512, 4294967295u);
    store<U16>(frame, 500, 0u);
    store<U32>(frame, 492, 0u);
    store<U32>(frame, 416, 0u);
    store<U32>(frame, 372, 0u);
    store<U64>(frame, 504, 4ull);
    store<U8>(frame, 104, 1u);
    store<U32>(frame, 96, load<U32>(frame, 5536));
    store<U16>(frame, 100, U32(load<U16>(frame, 5540)));
done37:;
    if (!(U32(load<U8>(frame, 948)) & 1u)) goto done148;
    arg2 = load<U32>(frame, 940);
    word0 = arg2;
    if (!word0) goto done148;
    freeblock(arg2);
done148:;
    arg3 = load<U32>(frame, 932);
    if (arg3) {
        arg2 = load<U32>(frame, 928);
        arg4 = arg2 + (arg3 * 408u);
        do {
            if (!(U32(load<U8>(arg2, 384)) & 1u)) goto done151;
            arg3 = load<U32>(arg2, 376);
            word0 = arg3;
            if (!word0) goto done151;
            freeblock(arg3);
        done151:;
            if (!(U32(load<U8>(arg2, 308)) & 1u)) goto done152;
            arg3 = load<U32>(arg2, 300);
            word0 = arg3;
            if (!word0) goto done152;
            freeblock(arg3);
        done152:;
            if (!(U32(load<U8>(arg2, 264)) & 1u)) goto done153;
            arg3 = load<U32>(arg2, 256);
            word0 = arg3;
            if (!word0) goto done153;
            freeblock(arg3);
        done153:;
            arg2 = arg2 + 408u;
            word0 = arg2;
        } while (word0 < arg4);
    }
    if (!(U32(load<U8>(frame, 936)) & 1u)) goto done154;
    arg2 = load<U32>(frame, 928);
    word0 = arg2;
    if (!word0) goto done154;
    freeblock(arg2);
done154:;
    if (!(U32(load<U8>(frame, 904)) & 1u)) goto done155;
    arg2 = load<U32>(frame, 896);
    word0 = arg2;
    if (!word0) goto done155;
    freeblock(arg2);
done155:;
    if (!(U32(load<U8>(frame, 828)) & 1u)) goto done156;
    arg2 = load<U32>(frame, 820);
    word0 = arg2;
    if (!word0) goto done156;
    freeblock(arg2);
done156:;
    if (!(U32(load<U8>(frame, 784)) & 1u)) goto done157;
    arg2 = load<U32>(frame, 776);
    word0 = arg2;
    if (!word0) goto done157;
    freeblock(arg2);
done157:;
    if (!(U32(load<U8>(frame, 496)) & 1u)) goto done158;
    arg2 = load<U32>(frame, 488);
    word0 = arg2;
    if (!word0) goto done158;
    freeblock(arg2);
done158:;
    if (!(U32(load<U8>(frame, 420)) & 1u)) goto done159;
    arg2 = load<U32>(frame, 412);
    word0 = arg2;
    if (!word0) goto done159;
    freeblock(arg2);
done159:;
    if (!(U32(load<U8>(frame, 376)) & 1u)) goto done26;
    arg2 = load<U32>(frame, 368);
    word0 = arg2;
    if (!word0) goto done26;
    freeblock(arg2);
    goto done26;
done29:;
    store<U8>(frame, 104, 1u);
    store<U16>(frame, 100, value11);
    store<U32>(frame, 96, arg2);
done26:;
    arg2 = load<U32>(frame, 1012);
    if (arg2) {
        freeblock(arg2);
    }
    arg2 = load<U32>(frame, 996);
    if (arg2) {
        freeblock(arg2);
    }
    arg2 = load<U32>(frame, 980);
    if (arg2) {
        freeblock(arg2);
    }
    arg2 = load<U32>(frame, 5480);
    word0 = arg2;
    if (!word0) goto done2;
    do {
        arg4 = U32(load<U8>((arg2 - 1u), 0u));
        word1 = load<U32>((arg2 - 5u), 0u);
        arg3 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
        arg2 = arg3 - arg4;
    } while (arg3);
done2:;
    if (load<U8>(frame, 104)) {
        arg3 = load<U32>(frame, 96);
        if (arg3) {
            store<U32>(arg3, 0, (load<U32>(arg3, 0) + 1u));
            store<U32>(arg1, 0, arg3);
            arg2 = U32(load<U16>(frame, 100));
            store<U8>(arg1, 8, 1u);
            store<U16>(arg1, 4, arg2);
            arg1 = load<U32>(arg3, 0);
            store<U32>(arg3, 0, (arg1 - 1u));
            if (arg1 != 1u) goto done164;
            indirect371((arg3 + 4u));
            freeblock(arg3);
            goto done164;
        }
        store<U32>(arg1, 0, arg3);
        arg2 = U32(load<U16>(frame, 100));
        store<U8>(arg1, 8, 1u);
        store<U16>(arg1, 4, arg2);
        goto done164;
    }
    store<U8>(arg1, 8, 0u);
    store<U8>(arg1, 0, 0u);
done164:;
    clientmem::popframe(frame, 5584);
}

// 原函式 1126
U32 indirect1126(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word3;
    U64 wide0;
    if (!input) {
        if (load<U32>(4612504u, 0)) {
            word0 = load<U32>(4612504u, 0);
            value1 = indirect1126(word0);
        }
        if (load<U32>(4612352u, 0)) {
            word0 = load<U32>(4612352u, 0);
            value1 = indirect1126(word0) | value1;
        }
        input = load<U32>(6568832u, 0);
        if (!input) goto done2;
        do {
            word0 = load<U32>(input, 76);
            word0 = load<U32>(input, 20);
            if (word0 != load<U32>(input, 28)) {
                value1 = indirect1126(input) | value1;
            }
            input = load<U32>(input, 56);
        } while (input);
        goto done2;
    }
    value2 = U32(S32(load<U32>(input, 76)) >= 0);
    word0 = load<U32>(input, 20);
    if (word0 == load<U32>(input, 28)) goto done9;
    word3 = load<U32>(input, 36);
    word0 = reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(input, 0u, 0u);
    if (load<U32>(input, 20)) goto done9;
    value1 = 4294967295u;
    if (!value2) {
        goto done2;
    done9:;
        value1 = load<U32>(input, 4);
        word0 = value1;
        value3 = load<U32>(input, 8);
        if (word0 != value3) {
            word3 = load<U32>(input, 40);
            wide0 = reinterpret_cast<U64(*)(U32, U64, U32)>(word3)(input, (U64(S32((value1 - value3)))), 1u);
        }
        value1 = 0u;
        store<U32>(input, 28, 0u);
        store<U64>(input, 16, 0ull);
        store<U64>(input, 4, 0ull);
        if (!value2) goto done2;
    }
done2:;
    return value1;
}

// 原函式 1131
void indirect1131(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0;
    value2 = stackptr + 4294967232u;
    stackptr = value2;
    value1 = load<U32>(6567768u, 0);
    if (value1 == input) goto done2;
    if (!value1) goto done3;
    value3 = load<U32>(value1, 48);
    if (!(value3 & 1024u)) goto done3;
    store<U32>(value1, 48, (value3 & 4294966271u));
    value3 = load<U32>(6563512u, 0);
    if (value3) {
        if ((U32(load<U8>(value3, 0)) & 1u)) goto done3;
    }
    store<U64>(value2, 24, 0ull);
    store<U8>(value2, 20, 11u);
    store<U32>(value2, 8, 512u);
    store<U32>(value2, 16, load<U32>(value1, 4));
    word0 = pushevent((value2 + 8u));
done3:;
    store<U32>(6567768u, 0, input);
    store<U32>(6567804u, 0, 0u);
    if (input) {
        value1 = load<U32>(input, 48);
        if ((value1 & 1024u)) goto done7;
        store<U32>(input, 48, (value1 | 1024u));
        value1 = load<U32>(6568176u, 0);
        value3 = load<U32>(value1, 168);
        if (value3) {
            reinterpret_cast<void(*)(U32, U32)>(value3)(value1, input);
        }
        value1 = load<U32>(6563512u, 0);
        if (value1) {
            if ((U32(load<U8>(value1, 0)) & 1u)) goto done7;
        }
        store<U64>(value2, 24, 0ull);
        store<U8>(value2, 20, 10u);
        store<U32>(value2, 8, 512u);
        store<U32>(value2, 16, load<U32>(input, 4));
        word0 = pushevent((value2 + 8u));
    done7:;
        word0 = 6567888u;
        if (load<U32>(6567768u, 0)) goto done5;
    }
    word0 = 6567884u;
done5:;
    value1 = word0;
    input = load<U32>(6567732u, 0);
    value1 = load<U32>(value1, 0);
    if (!value1) goto done10;
    if (!load<U32>(6567892u, 0)) goto done10;
    if (load<U32>(6567808u, 0)) goto done10;
    if (!input) goto done2;
    word0 = reinterpret_cast<U32(*)(U32)>(input)(value1);
    goto done2;
done10:;
    if (!input) goto done2;
    word0 = reinterpret_cast<U32(*)(U32)>(input)(0u);
done2:;
    clientmem::popframe(value2, 64);
}

// 原函式 1137
void indirect1137() {
    U32 value0 = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0;
    U32 frame = 0, value7 = 0, value8 = 0, word0, word1;
    frame = clientmem::pushframe(16);
    if (!load<U32>(6568176u, 0)) goto branch2;
    indirect1807();
    strings1806();
    value0 = load<U8>(6563282u, 0);
    if (value0 == 1u) {
        strings1805();
        value0 = U32(load<U8>(6563282u, 0));
    }
    if (value0 & 255u) {
        store<U8>(6563282u, 0, (value0 - 1u));
    }
    value1 = load<U32>(6568176u, 0);
    word0 = value1;
    if (!load<U32>(word0, 360)) goto done5;
    store<U32>(value1, 360, 0u);
    value2 = load<U32>(value1, 284);
    if (!value2) goto done5;
    word0 = value1;
    reinterpret_cast<void(*)(U32)>(value2)(word0);
    value1 = load<U32>(6568176u, 0);
done5:;
    value0 = load<U32>(value1, 380);
    if (value0) {
        do {
            destroywindow(value0);
            value1 = load<U32>(6568176u, 0);
            value0 = load<U32>(value1, 380);
        } while (value0);
    }
    word0 = value1;
    word1 = load<U32>(value1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    value0 = load<U32>(6568176u, 0);
    value1 = load<U32>(value0, 372);
    word0 = value1;
    if (S32(word0) > 0) {
        do {
            value7 = load<U32>(value0, 376);
            if (S32(value1) <= S32(value4)) {
                store<U32>(frame, 0, (value1 - 1u));
                sdlerror(401236u, frame);
                goto done10;
            }
            value3 = value7 + (value4 * 72u);
            value0 = load<U32>(value3, 12);
            value2 = load<U32>(value3, 8);
            if (value2) {
                if (!(value2 & 1u)) {
                    value1 = value2;
                    goto done15;
                }
                value1 = value2 - 1u;
                value5 = value1 * 20u;
                value8 = load<U32>((value0 + value5), 16u);
                if (value8) {
                    word0 = value8;
                    word1 = clientstate::freehook::get();
                    reinterpret_cast<void(*)(U32)>(word1)(word0);
                    clientstate::allocations::set((clientstate::allocations::get() - 1u));
                    value0 = load<U32>(value3, 12);
                }
                store<U32>((value0 + value5), 16u, 0u);
            done15:;
                if (value2 == 1u) goto done13;
                do {
                    value2 = (value1 - 1u) * 20u;
                    value5 = load<U32>((value0 + value2), 16u);
                    if (value5) {
                        word0 = value5;
                        word1 = clientstate::freehook::get();
                        reinterpret_cast<void(*)(U32)>(word1)(word0);
                        clientstate::allocations::set((clientstate::allocations::get() - 1u));
                        value0 = load<U32>(value3, 12);
                    }
                    store<U32>((value0 + value2), 16u, 0u);
                    value1 = value1 - 2u;
                    value2 = value1 * 20u;
                    value5 = load<U32>((value0 + value2), 16u);
                    if (value5) {
                        word0 = value5;
                        word1 = clientstate::freehook::get();
                        reinterpret_cast<void(*)(U32)>(word1)(word0);
                        clientstate::allocations::set((clientstate::allocations::get() - 1u));
                        value0 = load<U32>(value3, 12);
                    }
                    store<U32>((value0 + value2), 16u, 0u);
                } while (value1);
                goto done13;
            }
            if (value0) {
            done13:;
                word0 = value0;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
            }
            store<U32>(value3, 12, 0u);
            store<U32>(value3, 8, 0u);
            store<U32>(value3, 4, 0u);
        done10:;
            value1 = value7 + (value4 * 72u);
            value2 = load<U32>((value1 + 32u), 0u);
            if (value2) {
                word0 = value2;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
            }
            store<U32>(value1, 32, 0u);
            value2 = load<U32>(value1, 68);
            if (value2) {
                word0 = value2;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
            }
            store<U32>(value1, 68, 0u);
            ++value4;
            word0 = value4;
            value0 = load<U32>(6568176u, 0);
            value1 = load<U32>(value0, 372);
            word1 = value1;
        } while (S32(word0) < S32(word1));
    }
    value2 = load<U32>(value0, 376);
    if (value2) {
        if (S32(value1) > 0) {
            value1 = 0u;
            do {
                word0 = load<U32>(value0, 376) + (value1 * 72u);
                value2 = load<U32>(word0, 0);
                if (value2) {
                    word0 = value2;
                    word1 = clientstate::freehook::get();
                    reinterpret_cast<void(*)(U32)>(word1)(word0);
                    clientstate::allocations::set((clientstate::allocations::get() - 1u));
                    value0 = load<U32>(6568176u, 0);
                }
                ++value1;
                word0 = value1;
            } while (S32(word0) < S32(load<U32>(value0, 372)));
            value2 = load<U32>(value0, 376);
            if (!value2) goto done24;
        }
        word0 = value2;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
        value0 = load<U32>(6568176u, 0);
    done24:;
        store<U64>(value0, 372, 0ull);
    }
    value1 = load<U32>(value0, 396);
    if (value1) {
        word0 = value1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
        value0 = load<U32>(6568176u, 0);
    }
    store<U32>(value0, 396, 0u);
    word0 = value0;
    word1 = load<U32>(value0, 1084);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    store<U32>(6568176u, 0, 0u);
branch2:;
    clientmem::popframe(frame, 16);
}

// 原函式 1140
U32 indirect1140(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 frame = 0, value10 = 0, value11 = 0, word0, word1, word3;
    U32 word4, word2;
    F64 value12 = 0, value13 = 0, value14 = 0, value15 = 0, decimal0, decimal1;
    F64 decimal2;
    frame = clientmem::pushframe(16);
    value12 = load<F64>(arg2, 120);
    decimal0 = value12;
    if (decimal0 != value12) goto done2;
    value13 = load<F64>(arg2, 128);
    decimal0 = value13;
    if (decimal0 != value13) goto done2;
    value3 = load<U32>(arg1, 0);
    word0 = value3;
    decimal1 = value12;
    decimal2 = value13;
    word3 = load<U32>(arg2, 0);
    word4 = load<U32>(value3, 0);
    word4 = load<U32>(word4, 84);
    reinterpret_cast<void(*)(U32, F64, F64, U32)>(word4)(word0, decimal1, decimal2, word3);
    value3 = load<U32>(arg2, 0);
    word0 = value3;
    value11 = arg2 + 88u;
    word1 = value11;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 80);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    value3 = 0u;
    store<U8>(arg2, 32, 0u);
    store<U64>(arg2, 24, 13830554455654793216ull);
    store<U64>(arg2, 16, 9221120237041090560ull);
    store<U8>((arg2 + 64u), 0u, 0u);
    store<U64>(arg2, 56, 13830554455654793216ull);
    store<U64>(arg2, 8, 9221120237041090560ull);
    store<U64>(arg2, 48, 9221120237041090560ull);
    store<U64>(arg2, 40, 9221120237041090560ull);
    decimal1 = load<F64>(arg2, 112);
    value12 = decimal1 - load<F64>(arg2, 96);
    decimal2 = load<F64>(arg2, 104);
    value13 = decimal2 - load<F64>(arg2, 88);
    store<F64>(arg2, 136, (U32(value12 > value13) ? value12 : value13));
    value5 = load<U32>(arg2, 0);
    word1 = load<U32>(value5, 0);
    word1 = load<U32>(word1, 16);
    value5 = reinterpret_cast<U32(*)(U32)>(word1)(value5);
    store<U8>(arg2, 148, 0u);
    store<U8>(arg2, 145, 0u);
    store<U8>(arg2, 144, value5);
    decimal0 = load<F64>(arg2, 88);
    if (!U32(decimal0 <= load<F64>(arg2, 104))) goto done2;
    decimal0 = load<F64>(arg2, 96);
    if (!U32(decimal0 <= load<F64>(arg2, 112))) goto done2;
    value10 = load<U32>(arg2, 72);
    if (!value10) goto done3;
repeat4:;
    value3 = value10;
    value10 = load<U32>(value3, 4);
    value4 = load<U32>(value3, 0);
    value3 = indirect1817(arg1, arg2, arg3, value4, (frame + 12u));
    if (S32(value3) > 0) {
        if (load<U32>(frame, 12) == 2u) {
            value12 = load<F64>(value4, 120);
            decimal0 = value12;
            if (decimal0 != value12) goto done8;
            value13 = load<F64>(value4, 128);
            decimal0 = value13;
            if (decimal0 != value13) goto done8;
            value5 = load<U32>(arg3, 0);
            word0 = value5;
            decimal1 = value12;
            decimal2 = value13;
            word3 = load<U32>(value4, 0);
            word4 = load<U32>(value5, 0);
            word4 = load<U32>(word4, 84);
            reinterpret_cast<void(*)(U32, F64, F64, U32)>(word4)(word0, decimal1, decimal2, word3);
            value5 = load<U32>(value4, 0);
            word0 = value5;
            word1 = value4 + 88u;
            word2 = load<U32>(value5, 0);
            word2 = load<U32>(word2, 80);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            store<U8>(value4, 32, 0u);
            store<U64>(value4, 24, 13830554455654793216ull);
            store<U64>(value4, 16, 9221120237041090560ull);
            store<U8>((value4 + 64u), 0u, 0u);
            store<U64>(value4, 56, 13830554455654793216ull);
            store<U64>(value4, 8, 9221120237041090560ull);
            store<U64>(value4, 48, 9221120237041090560ull);
            store<U64>(value4, 40, 9221120237041090560ull);
            decimal1 = load<F64>(value4, 112);
            value12 = decimal1 - load<F64>(value4, 96);
            decimal2 = load<F64>(value4, 104);
            value13 = decimal2 - load<F64>(value4, 88);
            store<F64>(value4, 136, (U32(value12 > value13) ? value12 : value13));
            value5 = load<U32>(value4, 0);
            word1 = load<U32>(value5, 0);
            word1 = load<U32>(word1, 16);
            value5 = reinterpret_cast<U32(*)(U32)>(word1)(value5);
            store<U8>(value4, 148, 0u);
            store<U8>(value4, 145, 0u);
            store<U8>(value4, 144, value5);
        done8:;
            recordwriters1815(arg2, value4, arg1);
        }
        if (value3 != 2u) goto done5;
        value12 = load<F64>(arg2, 120);
        decimal0 = value12;
        if (decimal0 != value12) goto done9;
        value13 = load<F64>(arg2, 128);
        decimal0 = value13;
        if (decimal0 != value13) goto done9;
        arg1 = load<U32>(arg1, 0);
        word0 = arg1;
        decimal1 = value12;
        decimal2 = value13;
        word3 = load<U32>(arg2, 0);
        word4 = load<U32>(arg1, 0);
        word4 = load<U32>(word4, 84);
        reinterpret_cast<void(*)(U32, F64, F64, U32)>(word4)(word0, decimal1, decimal2, word3);
        arg1 = load<U32>(arg2, 0);
        word0 = arg1;
        word1 = value11;
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 80);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        store<U8>(arg2, 32, 0u);
        store<U64>(arg2, 24, 13830554455654793216ull);
        store<U64>(arg2, 16, 9221120237041090560ull);
        store<U8>(arg2, 64, 0u);
        store<U64>(arg2, 56, 13830554455654793216ull);
        store<U64>(arg2, 8, 9221120237041090560ull);
        store<U64>(arg2, 48, 9221120237041090560ull);
        store<U64>(arg2, 40, 9221120237041090560ull);
        decimal1 = load<F64>(arg2, 112);
        value12 = decimal1 - load<F64>(arg2, 96);
        decimal2 = load<F64>(arg2, 104);
        value13 = decimal2 - load<F64>(arg2, 88);
        store<F64>(arg2, 136, (U32(value12 > value13) ? value12 : value13));
        arg1 = load<U32>(arg2, 0);
        word1 = load<U32>(arg1, 0);
        word1 = load<U32>(word1, 16);
        arg1 = reinterpret_cast<U32(*)(U32)>(word1)(arg1);
        store<U8>(arg2, 148, 0u);
        store<U8>(arg2, 145, 0u);
        store<U8>(arg2, 144, arg1);
    done9:;
        recordwriters1815(value4, arg2, arg3);
        goto done3;
    }
    value5 = load<U32>(arg2, 72);
    word0 = 0u;
    if (!load<U8>(arg2, 145)) goto done10;
    if (value5) {
        value12 = load<F64>(arg2, 56);
        value13 = load<F64>(arg2, 24);
        value6 = 0u;
        value3 = value5;
        value7 = 0u;
        do {
            value8 = load<U32>(value3, 0);
            if (value4 != value8) {
                value14 = load<F64>(value8, 120);
                value15 = load<F64>(value8, 128);
                value7 = U32(value7 | U32(((value14 - value12) * (value15 - value12)) <= 0.0));
                value6 = U32(value6 | U32(((value14 - value13) * (value15 - value13)) <= 0.0));
            }
            value3 = load<U32>(value3, 4);
        } while (value3);
        word0 = 0u;
        if (((value6 & value7) & 1u)) goto done10;
    }
    store<U8>(arg2, 32, 0u);
    store<U64>(arg2, 24, 13830554455654793216ull);
    store<U8>(arg2, 145, 0u);
    store<U64>(arg2, 16, 9221120237041090560ull);
    store<U8>(arg2, 64, 0u);
    store<U64>(arg2, 56, 13830554455654793216ull);
    store<U64>(arg2, 8, 9221120237041090560ull);
    store<U64>(arg2, 48, 9221120237041090560ull);
    store<U64>(arg2, 40, 9221120237041090560ull);
    word0 = 0u;
done10:;
    value3 = word0;
    do {
        value6 = value3;
        value3 = value5;
        if (!value3) goto done14;
        value5 = load<U32>(value3, 4);
    } while (load<U32>(value3, 0) != value4);
    if (value6) {
        store<U32>(value6, 4, value5);
        goto done14;
    }
    store<U32>(arg2, 72, value5);
    if (value5) goto done14;
    if (load<F64>(arg2, 120) == 0.0) {
        store<U8>(arg1, 1060, 1u);
    }
    if (load<F64>(arg2, 128) == 1.0) {
        store<U8>(arg1, 1061, 1u);
    }
    value3 = load<U32>(arg2, 80);
    value5 = load<U32>(arg2, 76);
    if (value5) {
        store<U32>(value5, 80, value3);
        if (!value3) goto done19;
        store<U32>(value3, 76, value5);
        decimal0 = load<F64>(value3, 120);
        if (!U32(decimal0 > load<F64>(value3, 128))) goto done19;
        goto done14;
    }
    store<U32>(arg1, 1044, value3);
    if (!value3) goto done19;
    store<U32>(value3, 76, 0u);
done19:;
    value3 = load<U32>(arg1, 1056);
    store<U32>(arg1, 1056, (value3 - 1u));
    if (S32(value3) <= 0) goto done14;
    store<U32>(arg2, 80, load<U32>(arg1, 1052));
    store<U32>(arg1, 1052, arg2);
    store<U8>(arg2, 148, 1u);
done14:;
    value5 = load<U32>(value4, 72);
    word0 = 0u;
    if (!load<U8>(value4, 145)) goto done21;
    if (value5) {
        value12 = load<F64>(value4, 56);
        value13 = load<F64>(value4, 24);
        value6 = 0u;
        value3 = value5;
        value7 = 0u;
        do {
            value8 = load<U32>(value3, 0);
            if (arg2 != value8) {
                value14 = load<F64>(value8, 120);
                value15 = load<F64>(value8, 128);
                value7 = U32(value7 | U32(((value14 - value12) * (value15 - value12)) <= 0.0));
                value6 = U32(value6 | U32(((value14 - value13) * (value15 - value13)) <= 0.0));
            }
            value3 = load<U32>(value3, 4);
        } while (value3);
        word0 = 0u;
        if (((value6 & value7) & 1u)) goto done21;
    }
    store<U8>(value4, 145, 0u);
    store<U64>(value4, 8, 9221120237041090560ull);
    store<U64>(value4, 40, 9221120237041090560ull);
    store<U8>(value4, 32, 0u);
    store<U64>(value4, 24, 13830554455654793216ull);
    store<U64>(value4, 16, 9221120237041090560ull);
    store<U8>((value4 + 64u), 0u, 0u);
    store<U64>(value4, 56, 13830554455654793216ull);
    store<U64>(value4, 48, 9221120237041090560ull);
    word0 = 0u;
done21:;
    value3 = word0;
    do {
        value6 = value3;
        value3 = value5;
        if (!value3) goto done5;
        value5 = load<U32>(value3, 4);
    } while (load<U32>(value3, 0) != arg2);
    if (value6) {
        store<U32>(value6, 4, value5);
        goto done5;
    }
    store<U32>(value4, 72, value5);
    if (value5) goto done5;
    if (load<F64>(value4, 120) == 0.0) {
        store<U8>(arg3, 1060, 1u);
    }
    if (load<F64>(value4, 128) == 1.0) {
        store<U8>(arg3, 1061, 1u);
    }
    value3 = load<U32>(value4, 80);
    value5 = load<U32>(value4, 76);
    if (value5) {
        store<U32>(value5, 80, value3);
        if (!value3) goto done29;
        store<U32>(value3, 76, value5);
        decimal0 = load<F64>(value3, 120);
        if (!U32(decimal0 > load<F64>(value3, 128))) goto done29;
        goto done5;
    }
    store<U32>(arg3, 1044, value3);
    if (!value3) goto done29;
    store<U32>(value3, 76, 0u);
done29:;
    value3 = load<U32>(arg3, 1056);
    store<U32>(arg3, 1056, (value3 - 1u));
    if (S32(value3) <= 0) goto done5;
    store<U32>(value4, 80, load<U32>(arg3, 1052));
    store<U32>(arg3, 1052, value4);
    store<U8>(value4, 148, 1u);
done5:;
    if (value10) goto repeat4;
done3:;
    value3 = 1u;
done2:;
    clientmem::popframe(frame, 16);
    return value3;
}

// 原函式 1142
F64 indirect1142(U32 arg1, U32 arg2) {
    F64 value2 = 0, value3 = 0, value4 = 0, decimal0, decimal1;
    U32 value5 = 0, value6 = 0, word1, word2;
    if (!arg1) {
        return -1.0;
    }
    value3 = 1.7976931348623157e+308;
    value4 = -1.0;
    do {
        value6 = load<U32>(arg1, 0);
        value5 = load<U32>(value6, 0);
        word2 = load<U32>(value5, 0);
        word2 = load<U32>(word2, 12);
        value5 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value5, 0u);
        decimal0 = load<F64>(value5, 0);
        value2 = decimal0 - load<F64>(arg2, 0);
        decimal0 = value2 * value2;
        decimal1 = load<F64>(value5, 8);
        value2 = decimal1 - load<F64>(arg2, 8);
        value2 = decimal0 + (value2 * value2);
        if (value2 < value3) {
            value4 = load<F64>(value6, 120);
            value3 = value2;
        }
        value5 = load<U32>(value6, 0);
        word2 = load<U32>(value5, 0);
        word2 = load<U32>(word2, 72);
        word1 = reinterpret_cast<U32(*)(U32)>(word2)(value5);
        word2 = load<U32>(value5, 0);
        word2 = load<U32>(word2, 12);
        value5 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value5, word1);
        decimal0 = load<F64>(value5, 0);
        value2 = decimal0 - load<F64>(arg2, 0);
        decimal0 = value2 * value2;
        decimal1 = load<F64>(value5, 8);
        value2 = decimal1 - load<F64>(arg2, 8);
        value2 = decimal0 + (value2 * value2);
        if (value2 < value3) {
            value4 = load<F64>(value6, 128);
            value3 = value2;
        }
        arg1 = load<U32>(arg1, 4);
    } while (arg1);
    return value4;
}

// 原函式 1144
U32 indirect1144(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, frame = 0, value9 = 0, value10 = 0, word0, word1;
    U32 word4;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 value17 = 0, real0, real1, real2, real3;
    F64 value18 = 0, value19 = 0, decimal3;
    F64 magnitude;
    F64 magnitude2;
    frame = clientmem::pushframe(16);
    value4 = 9999u;
    value3 = input;
    do {
        value1 = load<U32>(value3, 20);
        if (value1 == value3) goto done5;
        do {
            --value4;
            word0 = value4;
            if (!word0) {
                value1 = 0u;
                goto done2;
            }
            value2 = load<U32>(value1, 16);
            if (load<U32>(value2, 32) != input) goto done8;
            if (value2 == value3) goto done8;
            if (load<U8>(value1, 24)) goto done8;
            if (value1 != value2) goto done8;
            if (load<F64>(value1, 0) == 1.0) {
                if (input == value3) {
                    goto done3;
                }
                value2 = load<U32>(value3, 44);
                value5 = load<U32>(value3, 64);
                store<U32>(value2, 64, value5);
                store<U32>(value5, 44, value2);
                value2 = load<U32>(value3, 32);
                if (load<U8>(value3, 88)) {
                    store<U32>(value2, 192, (load<U32>(value2, 192) - 1u));
                }
                store<U32>(value2, 188, (load<U32>(value2, 188) - 1u));
                word0 = load<U32>(value2, 152);
                word0 = load<U32>(word0, 0);
                value2 = load<U32>(word0, 4);
                if (value2) {
                    recordwriters1021(value2, value3, value1);
                    value1 = load<U32>(value1, 16);
                }
                store<U8>(value3, 24, 1u);
                value2 = value3;
                do {
                    if (value3 == load<U32>(value2, 16)) {
                        store<U32>(value2, 16, value1);
                    }
                    value2 = load<U32>(value2, 20);
                    word0 = value2;
                } while (word0 != value3);
                goto done5;
            }
            value2 = load<U32>(value1, 44);
            if (!value2) goto done5;
            value5 = load<U32>(value1, 64);
            store<U32>(value2, 64, value5);
            store<U32>(value5, 44, value2);
            value2 = load<U32>(value1, 32);
            if (load<U8>(value1, 88)) {
                store<U32>(value2, 192, (load<U32>(value2, 192) - 1u));
            }
            store<U32>(value2, 188, (load<U32>(value2, 188) - 1u));
            word0 = load<U32>(value2, 152);
            word0 = load<U32>(word0, 0);
            value2 = load<U32>(word0, 4);
            if (value2) {
                recordwriters1021(value2, value1, value3);
            }
            store<U8>(value1, 24, 1u);
            value5 = load<U32>(value3, 16);
            value2 = value1;
            do {
                if (value1 == load<U32>(value2, 16)) {
                    store<U32>(value2, 16, value5);
                }
                value2 = load<U32>(value2, 20);
                word0 = value2;
            } while (word0 != value1);
            goto done5;
        done8:;
            value1 = load<U32>(value1, 20);
            word0 = value1;
        } while (word0 != value3);
    done5:;
        value3 = load<U32>(value3, 64);
        word0 = value3;
    } while (load<F64>(word0, 0) != 1.0);
    value2 = input;
repeat19:;
    value7 = 0u;
    value17 = 3.4028235e+38f;
    value5 = value2;
    value12 = load<F32>(value5, 12);
    value2 = load<U32>(value2, 64);
    value11 = load<F32>(value2, 12);
    value14 = value12 - value11;
    value15 = U32(value14 < 0.0f) ? (-value14) : value14;
    value14 = load<F32>(value5, 8);
    value13 = load<F32>(value2, 8);
    value16 = value14 - value13;
    value16 = U32(value16 < 0.0f) ? (-value16) : value16;
    value16 = U32(value15 > value16) ? value15 : value16;
    real0 = value16;
    if (real0 == 0.0f) {
        value6 = 0u;
        value4 = value5;
        goto done22;
    }
    value6 = 0u;
    value4 = value5;
    value11 = U32(value11 < 0.0f) ? (-value11) : value11;
    value13 = U32(value13 < 0.0f) ? (-value13) : value13;
    value11 = U32(value11 > value13) ? value11 : value13;
    value12 = U32(value12 < 0.0f) ? (-value12) : value12;
    value12 = U32(value11 > value12) ? value11 : value12;
    value11 = U32(value14 < 0.0f) ? (-value14) : value14;
    magnitude = __builtin_fabs(((F64((U32(value11 < value12) ? value12 : value11))) * 7.62939453125e-06));
    if (!U32(magnitude > F64(__builtin_fabsf(value16)))) goto done21;
done22:;
    do {
        if (load<U8>(value4, 24)) goto done26;
        do {
            if (value4 == value5) {
                value4 = value5;
                goto done28;
            }
            value12 = load<F32>(value4, 12);
            value11 = load<F32>(value4, 8);
            value1 = value5;
            do {
                if (load<F32>(value1, 8) == value11) {
                    if (value12 == load<F32>(value1, 12)) goto done31;
                }
                value1 = load<U32>(value1, 20);
                word1 = value1;
            } while (value4 != word1);
            goto done28;
        done31:;
            value4 = load<U32>(value4, 20);
            word0 = value4;
        } while (word0 != value5);
        goto done25;
    done28:;
        word0 = load<U32>(value4, 16);
        value9 = load<U32>(word0, 32);
        value10 = 100u;
        value3 = value2;
        do {
            if (!load<U8>(value3, 24)) {
                do {
                    if (value2 == value3) {
                        value3 = value2;
                        goto done36;
                    }
                    value12 = load<F32>(value3, 12);
                    value11 = load<F32>(value3, 8);
                    value1 = value2;
                    do {
                        if (load<F32>(value1, 8) == value11) {
                            if (value12 == load<F32>(value1, 12)) goto done39;
                        }
                        value1 = load<U32>(value1, 20);
                        word1 = value1;
                    } while (value3 != word1);
                    goto done36;
                done39:;
                    value3 = load<U32>(value3, 20);
                    word0 = value3;
                } while (word0 != value2);
                goto done26;
            done36:;
                real1 = load<F32>(value4, 8);
                value12 = real1 - load<F32>(value3, 8);
                real1 = value12 * value12;
                real2 = load<F32>(value4, 12);
                value12 = real2 - load<F32>(value3, 12);
                value12 = real1 + (value12 * value12);
                real1 = value12;
                if (!U32(value17 > real1)) goto done41;
                word1 = load<U32>(value3, 16);
                if (value9 != load<U32>(word1, 32)) goto done42;
                value1 = load<U32>(value9, 196);
                if (value1 == 1u) goto done42;
                word0 = frame + 8u;
                word1 = load<U32>(value9, 164);
                real2 = load<F32>(value9, 184);
                decimal3 = load<F64>(value3, 0);
                decimal3 = (decimal3 + load<F64>(value4, 0)) * 0.5;
                word4 = load<U32>(((value1 << 2) + 4560520u), 0u);
                reinterpret_cast<void(*)(U32, U32, F32, F64)>(word4)(word0, word1, real2, decimal3);
                value11 = load<F32>(frame, 8);
                value14 = load<F32>(value4, 8);
                value13 = value11 - value14;
                real0 = value13 * value13;
                value13 = load<F32>(frame, 12);
                value16 = load<F32>(value4, 12);
                value15 = value13 - value16;
                real0 = real0 + (value15 * value15);
                real1 = value14;
                value14 = load<F32>(value3, 8);
                value15 = real1 - value14;
                real1 = value15 * value15;
                real2 = value16;
                value16 = load<F32>(value3, 12);
                value15 = real2 - value16;
                value15 = real1 + (value15 * value15);
                value15 = __builtin_wasm_max_f32((value15 + value15), 2.384185791015625e-07f);
                real1 = value15;
                if (real0 > real1) goto done41;
                value11 = value11 - value14;
                real0 = value11 * value11;
                value11 = value13 - value16;
                real1 = value11;
                if ((real0 + (real1 * value11)) > value15) goto done41;
            done42:;
                value17 = value12;
                value7 = value4;
                value6 = value3;
            done41:;
                if (S32(value10) < 2) goto done20;
                --value10;
            }
            value3 = load<U32>(value3, 20);
            word0 = value3;
        } while (word0 != value2);
    done26:;
        value4 = load<U32>(value4, 20);
        word0 = value4;
    } while (word0 != value5);
done25:;
    if (!value6) goto done21;
    word0 = load<U32>(value7, 16);
    value1 = load<U32>(word0, 32);
    word0 = value1;
    word1 = load<U32>(value6, 16);
    if (word0 == load<U32>(word1, 32)) {
        value18 = load<F64>(value7, 0);
        value19 = load<F64>(value6, 0);
        magnitude2 = __builtin_fabs((value18 - value19));
        if (magnitude2 < 8.881784197001252e-16) goto done43;
        real0 = load<F32>(value6, 8);
        real1 = load<F32>(value6, 12);
        real2 = load<F32>(value7, 8);
        real3 = load<F32>(value7, 12);
        if (!values554(real0, real1, real2, real3)) goto done21;
        value3 = load<U32>(value1, 196);
        word0 = value3;
        if (word0 == 1u) goto done43;
        word0 = frame + 8u;
        word1 = load<U32>(value1, 164);
        real2 = load<F32>(value1, 184);
        decimal3 = (value18 + value19) * 0.5;
        word4 = load<U32>(((value3 << 2) + 4560520u), 0u);
        reinterpret_cast<void(*)(U32, U32, F32, F64)>(word4)(word0, word1, real2, decimal3);
        value17 = load<F32>(frame, 8);
        value12 = load<F32>(value7, 8);
        value11 = value17 - value12;
        real0 = value11 * value11;
        value11 = load<F32>(frame, 12);
        value14 = load<F32>(value7, 12);
        value13 = value11 - value14;
        real0 = real0 + (value13 * value13);
        real1 = value12;
        value12 = load<F32>(value6, 8);
        value13 = real1 - value12;
        real1 = value13 * value13;
        real2 = value14;
        value14 = load<F32>(value6, 12);
        value13 = real2 - value14;
        value13 = real1 + (value13 * value13);
        value13 = __builtin_wasm_max_f32((value13 + value13), 2.384185791015625e-07f);
        real1 = value13;
        if (real0 > real1) goto done21;
        value17 = value17 - value12;
        real0 = value17 * value17;
        value17 = value11 - value14;
        if (!U32((real0 + (value17 * value17)) > value13)) goto done43;
        goto done21;
    }
    real0 = load<F32>(value6, 8);
    real1 = load<F32>(value6, 12);
    real2 = load<F32>(value7, 8);
    real3 = load<F32>(value7, 12);
    if (!values554(real0, real1, real2, real3)) goto done21;
done43:;
    if (load<F64>(value2, 0) == 1.0) {
        if (load<U32>(value5, 44)) {
            recordwriters1832(value2, value5);
            goto done21;
        }
        goto done3;
    }
    recordwriters1832(value5, value2);
done21:;
    value1 = 1u;
    if (load<F64>(value2, 0) != 1.0) goto repeat19;
    goto done2;
done20:;
    value1 = 0u;
    goto done2;
done3:;
    value3 = load<U32>(input, 192);
    value1 = input;
    do {
        store<U64>(value1, 76, 0ull);
        if (!load<U8>(value1, 88)) {
            store<U8>(value1, 88, 1u);
            ++value3;
            store<U32>(input, 192, value3);
        }
        value1 = load<U32>(value1, 64);
        word0 = value1;
    } while (load<F64>(word0, 0) != 1.0);
    value3 = input;
    word0 = load<U32>(value3, 152);
    word0 = load<U32>(word0, 0);
    value5 = load<U32>(word0, 4);
    input = load<U32>(value5, 0);
    if (input) {
        value2 = value5;
        do {
            word0 = load<U32>(input, 4);
            word0 = load<U32>(word0, 16);
            if (load<U32>(word0, 32) == value3) goto done52;
            word0 = load<U32>(input, 8);
            word0 = load<U32>(word0, 16);
            if (load<U32>(word0, 32) == value3) goto done52;
            word0 = load<U32>(input, 12);
            word0 = load<U32>(word0, 16);
            if (load<U32>(word0, 32) == value3) goto done52;
            word0 = load<U32>(input, 16);
            word0 = load<U32>(word0, 16);
            if (load<U32>(word0, 32) == value3) goto done52;
            value1 = load<U32>(input, 0);
            value2 = input;
            goto done51;
        done52:;
            value1 = load<U32>(input, 0);
            store<U32>(value2, 0, value1);
        done51:;
            input = value1;
        } while (input);
    }
    input = load<U32>(value5, 4);
    if (input) {
        value2 = value5 + 4u;
        do {
            word0 = load<U32>(input, 4);
            word0 = load<U32>(word0, 16);
            if (load<U32>(word0, 32) == value3) goto done56;
            word0 = load<U32>(input, 8);
            word0 = load<U32>(word0, 16);
            if (load<U32>(word0, 32) == value3) goto done56;
            word0 = load<U32>(input, 12);
            word0 = load<U32>(word0, 16);
            if (load<U32>(word0, 32) == value3) goto done56;
            word0 = load<U32>(input, 16);
            word0 = load<U32>(word0, 16);
            if (load<U32>(word0, 32) == value3) goto done56;
            value1 = load<U32>(input, 0);
            value2 = input;
            goto done55;
        done56:;
            value1 = load<U32>(input, 0);
            store<U32>(value2, 0, value1);
        done55:;
            input = value1;
        } while (input);
    }
    value1 = 1u;
done2:;
    clientmem::popframe(frame, 16);
    return value1;
}

// 原函式 1149
U32 indirect1149(U32 arg1, F64 arg2) {
    U32 frame = 0, value3 = 0, word0, word1, word4;
    F32 real2;
    F64 decimal3;
    frame = clientmem::pushframe(16);
    value3 = frame + 8u;
    word0 = value3;
    word1 = load<U32>(arg1, 164);
    real2 = load<F32>(arg1, 184);
    decimal3 = arg2;
    word4 = (load<U32>(arg1, 196) << 2) + 4560520u;
    word4 = load<U32>(word4, 0);
    reinterpret_cast<void(*)(U32, U32, F32, F64)>(word4)(word0, word1, real2, decimal3);
    arg1 = indirect867(arg1, arg2, value3);
    clientmem::popframe(frame, 16);
    return arg1;
}

// 原函式 1167
U32 indirect1167(U32 arg1, F32 arg2, F32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 frame = 0, value7 = 0, word0, word1, word3, word4;
    U32 word2, word7, word8, word9;
    F32 value8 = 0, value9 = 0, real1, real5, real6;
    F64 value10 = 0, value11 = 0, value12 = 0;
    frame = clientmem::pushframe(16);
    value8 = load<F32>(arg1, 0);
    value9 = load<F32>(arg1, 8);
    value7 = arg1 + 60u;
    value10 = F64((value9 * (arg2 - load<F32>(value7, 0))));
    value11 = F64((value9 * (arg3 - (load<F32>((arg1 + 64u), 0u)))));
    value12 = 1.0 / (__builtin_sqrt(((value10 * value10) + (value11 * value11))));
    arg2 = F32((value12 * value10));
    arg3 = F32((value12 * value11));
    value9 = (arg2 - arg2) * arg3;
    if (value9 != value9) goto done5;
    if (U32(arg2 == 0.0f) & U32(arg3 == 0.0f)) goto done5;
    store<F32>(arg5, 0, arg3);
    arg2 = -arg2;
    store<F32>(arg5, 4, arg2);
    store<F32>(arg4, 4, (value8 * arg2));
    store<F32>(arg4, 0, (value8 * arg3));
    goto done4;
done5:;
    store<U64>(arg5, 0, 0ull);
    word0 = 0u;
    if (!(load<U32>(arg1, 88) == 430u)) {
        store<U32>(arg4, 4, 0u);
        store<F32>(arg4, 0, value8);
        store<U64>(arg5, 0, 1065353216ull);
    done4:;
        if (!load<U32>(arg1, 80)) {
            store<U64>(arg1, 20, load<U64>(arg4, 0));
            store<U64>(arg1, 36, load<U64>(arg5, 0));
            arg2 = load<F32>(arg4, 0);
            real1 = load<F32>((arg1 + 64u), 0u);
            arg3 = real1 + load<F32>(arg4, 4);
            store<F32>(arg1, 72, arg3);
            arg2 = arg2 + load<F32>(arg1, 60);
            store<F32>(arg1, 68, arg2);
            store<F32>(frame, 4, arg3);
            store<F32>(frame, 0, arg2);
            arg5 = arg1 + 804u;
            value7 = load<U32>(arg1, 808);
            if (!value7) goto done9;
            word0 = (value7 + load<U32>(arg5, 0)) - 1u;
            if (load<U8>(word0, 0)) goto done9;
            arg5 = load<U32>(arg1, 764);
            if (!arg5) goto done2;
            word0 = (load<U32>(arg1, 760) + (arg5 << 3)) - 8u;
            store<U64>(word0, 0, load<U64>(frame, 0));
            goto done8;
        done9:;
            store<U32>(arg1, 904, load<U32>(arg1, 764));
            browserhooks395((arg1 + 760u), frame);
            store<U8>(frame, 15, 0u);
            browserhooks380(arg5, (frame + 15u));
            if (((U32(load<U8>(arg1, 908)) - 1u) & 255u) <= 1u) {
                store<U8>(arg1, 908, 0u);
            }
            store<U32>(arg1, 896, 4u);
        done8:;
            arg2 = load<F32>(arg4, 0);
            arg3 = load<F32>(arg1, 60);
            real1 = load<F32>((arg1 + 64u), 0u);
            store<F32>(frame, 4, (real1 - load<F32>(arg4, 4)));
            store<F32>(frame, 0, (arg3 - arg2));
            arg4 = arg1 + 396u;
            arg5 = load<U32>(arg1, 400);
            if (!arg5) goto done11;
            word0 = (arg5 + load<U32>(arg4, 0)) - 1u;
            if (load<U8>(word0, 0)) goto done11;
            arg4 = load<U32>(arg1, 356);
            if (!arg4) goto done2;
            word0 = (load<U32>(arg1, 352) + (arg4 << 3)) - 8u;
            store<U64>(word0, 0, load<U64>(frame, 0));
            goto done6;
        done11:;
            store<U32>(arg1, 496, load<U32>(arg1, 356));
            browserhooks395((arg1 + 352u), frame);
            store<U8>(frame, 15, 0u);
            browserhooks380(arg4, (frame + 15u));
            if (((U32(load<U8>(arg1, 500)) - 1u) & 255u) <= 1u) {
                store<U8>(arg1, 500, 0u);
            }
            store<U32>(arg1, 488, 4u);
            goto done6;
        }
        word0 = arg1 + 504u;
        word1 = arg1 + 96u;
        word2 = arg1 + 44u;
        word3 = value7;
        word4 = arg5;
        real5 = value8;
        real6 = load<F32>(arg1, 4);
        word7 = load<U8>(arg1, 84);
        word8 = arg6;
        word9 = load<U32>(arg1, 92);
        reinterpret_cast<void(*)(U32, U32, U32, U32, U32, F32, F32, U32, U32)>(word9)(word0, word1, word2, word3, word4, real5, real6, word7, word8);
    done6:;
        store<U8>(arg1, 84, arg6);
        word0 = 1u;
    }
    arg1 = word0;
    clientmem::popframe(frame, 16);
    return arg1;
done2:;
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1178
void indirect1178(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0, word1;
    frame = clientmem::pushframe(384);
    store<U64>(frame, 0, load<U64>(arg1, 0));
    store<U64>(frame, 16, load<U64>(arg1, 16));
    store<U64>(frame, 24, load<U64>(arg1, 24));
    store<U32>(frame, 32, load<U32>(arg1, 32));
    store<U64>(frame, 8, load<U64>(arg1, 8));
    store<U8>(frame, 36, U32(load<U8>(arg1, 36)));
    value5 = frame + 40u;
    value6 = arg1 + 40u;
    value3 = load<U32>(value6, 0);
    store<U32>(value5, 0, value3);
    value7 = load<U32>(arg1, 48);
    store<U32>(frame, 48, value7);
    value4 = load<U32>(arg1, 44);
    store<U32>(frame, 44, value4);
    if (value7) {
        store<U32>(value7, 4, value5);
        value4 = load<U32>(frame, 44);
    }
    if (value4) {
        store<U32>(value4, 8, value5);
    }
    value4 = arg1 + 8u;
    if (!value3) goto done4;
    if (value6 == load<U32>(value3, 4)) {
        store<U32>(value3, 4, value5);
    }
    if (load<U32>(value3, 8) != value6) goto done4;
    store<U32>(value3, 8, value5);
done4:;
    store<U32>(arg1, 48, 0u);
    store<U64>(arg1, 40, 0ull);
    store<U8>(frame, 68, U32(load<U8>(arg1, 68)));
    store<U64>(frame, 60, load<U64>(arg1, 60));
    store<U64>(frame, 52, load<U64>(arg1, 52));
    store<U32>(frame, 80, load<U32>(arg1, 80));
    store<U64>(frame, 72, load<U64>(arg1, 72));
    store<U32>(arg1, 80, 0u);
    store<U64>(arg1, 72, 0ull);
    store<U64>(frame, 92, load<U64>(arg1, 92));
    store<U64>(frame, 84, load<U64>(arg1, 84));
    store<U64>(frame, 100, load<U64>(arg1, 100));
    store<U32>(frame, 108, load<U32>(arg1, 108));
    store<U64>(frame, 112, load<U64>(arg1, 112));
    store<U64>(frame, 120, load<U64>(arg1, 120));
    store<U8>(frame, 128, U32(load<U8>(arg1, 128)));
    store<U64>(frame, 132, load<U64>(arg1, 132));
    store<U32>(frame, 140, load<U32>(arg1, 140));
    store<U32>(arg1, 140, 0u);
    store<U64>(arg1, 132, 0ull);
    store<U64>(frame, 152, load<U64>(arg1, 152));
    store<U64>(frame, 144, load<U64>(arg1, 144));
    store<F32>(frame, 160, load<F32>(arg1, 160));
    store<U8>(frame, 180, U32(load<U8>(arg1, 180)));
    store<U64>(frame, 172, load<U64>(arg1, 172));
    store<U64>(frame, 164, load<U64>(arg1, 164));
    store<U32>(frame, 192, load<U32>(arg1, 192));
    store<U64>(frame, 184, load<U64>(arg1, 184));
    store<U64>(arg1, 184, 0ull);
    store<U32>(arg1, 192, 0u);
    store<U64>(frame, 196, load<U64>(arg1, 196));
    store<U64>(frame, 204, load<U64>(arg1, 204));
    store<F32>(frame, 212, load<F32>(arg1, 212));
    value3 = load<U32>(arg1, 216);
    store<U32>(arg1, 216, 0u);
    store<U32>(frame, 216, value3);
    store<U64>(frame, 220, load<U64>(arg1, 220));
    store<U64>(frame, 228, load<U64>(arg1, 228));
    store<U64>(frame, 236, load<U64>(arg1, 236));
    store<U64>(frame, 241, load<U64>(arg1, 241));
    store<U32>(frame, 252, load<U32>(arg1, 252));
    store<U32>(frame, 256, load<U32>(arg1, 256));
    store<U32>(frame, 260, load<U32>(arg1, 260));
    store<U32>(arg1, 260, 0u);
    store<U64>(arg1, 252, 0ull);
    store<U16>(frame, 280, U32(load<U16>(arg1, 280)));
    store<U64>(frame, 272, load<U64>(arg1, 272));
    store<U64>(frame, 264, load<U64>(arg1, 264));
    store<U32>(frame, 308, load<U32>(arg1, 308));
    store<U64>(frame, 300, load<U64>(arg1, 300));
    store<U64>(frame, 292, load<U64>(arg1, 292));
    store<U64>(frame, 284, load<U64>(arg1, 284));
    value3 = load<U32>(arg1, 312);
    store<U32>(arg1, 312, 0u);
    store<U32>(frame, 312, value3);
    store<U64>(frame, 376, load<U64>(arg1, 376));
    store<U64>(frame, 368, load<U64>(arg1, 368));
    store<U64>(frame, 360, load<U64>(arg1, 360));
    store<U64>(frame, 352, load<U64>(arg1, 352));
    store<U64>(frame, 344, load<U64>(arg1, 344));
    store<U64>(frame, 336, load<U64>(arg1, 336));
    store<U64>(frame, 328, load<U64>(arg1, 328));
    store<U64>(frame, 320, load<U64>(arg1, 320));
    store<U64>(arg1, 0, load<U64>(arg2, 0));
    value5 = arg2 + 8u;
    word0 = indirect518(value4, value5);
    store<U32>(arg1, 308, load<U32>(arg2, 308));
    store<U64>(arg1, 300, load<U64>(arg2, 300));
    store<U64>(arg1, 292, load<U64>(arg2, 292));
    store<U64>(arg1, 284, load<U64>(arg2, 284));
    value4 = load<U32>(arg2, 312);
    store<U32>(arg2, 312, 0u);
    value3 = load<U32>(arg1, 312);
    store<U32>(arg1, 312, value4);
    if (value3) {
        word0 = value3;
        word1 = load<U32>(value3, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U64>(arg1, 320, load<U64>(arg2, 320));
    store<U64>(arg1, 376, load<U64>(arg2, 376));
    store<U64>(arg1, 368, load<U64>(arg2, 368));
    store<U64>(arg1, 360, load<U64>(arg2, 360));
    store<U64>(arg1, 352, load<U64>(arg2, 352));
    store<U64>(arg1, 344, load<U64>(arg2, 344));
    store<U64>(arg1, 336, load<U64>(arg2, 336));
    store<U64>(arg1, 328, load<U64>(arg2, 328));
    store<U64>(arg2, 0, load<U64>(frame, 0));
    word0 = indirect518(value5, (frame + 8u));
    store<U32>(arg2, 308, load<U32>(frame, 308));
    store<U64>(arg2, 300, load<U64>(frame, 300));
    store<U64>(arg2, 292, load<U64>(frame, 292));
    store<U64>(arg2, 284, load<U64>(frame, 284));
    value3 = load<U32>(frame, 312);
    store<U32>(frame, 312, 0u);
    arg1 = load<U32>(arg2, 312);
    store<U32>(arg2, 312, value3);
    if (arg1) {
        word0 = arg1;
        word1 = load<U32>(arg1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U64>(arg2, 320, load<U64>(frame, 320));
    store<U64>(arg2, 376, load<U64>(frame, 376));
    store<U64>(arg2, 368, load<U64>(frame, 368));
    store<U64>(arg2, 360, load<U64>(frame, 360));
    store<U64>(arg2, 352, load<U64>(frame, 352));
    store<U64>(arg2, 344, load<U64>(frame, 344));
    store<U64>(arg2, 336, load<U64>(frame, 336));
    store<U64>(arg2, 328, load<U64>(frame, 328));
    word0 = indirect908(frame);
    clientmem::popframe(frame, 384);
}

// 原函式 1224
void indirect1224(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 word0, word1, word2;
    F64 time_ms;
    frame = clientmem::pushframe(48);
    if (load<U32>(input, 104) != 2u) goto done2;
    if (load<U32>(input, 140) > 4u) goto done2;
    word0 = !textview{input, 120}.size();
    if (word0) goto done2;
    if (load<U8>(input, 132)) goto done2;
    time_ms = clockms();
    if (time_ms < load<F64>(input, 176)) goto done2;
    store<F64>(input, 176, (time_ms + 6000.0));
    value4 = newblock(240u);
    store<U32>(value4, 104, 0u);
    store<U32>(value4, 0, 4423608u);
    store<U32>(value4, 96, 0u);
    store<U32>(value4, 72, 0u);
    store<U32>(value4, 48, 0u);
    store<U32>(value4, 24, 0u);
    value2 = value4 + 108u;
    if (S32(load<S8>(input, 131)) >= 0) {
        store<U64>(value2, 0, load<U64>(input, 120));
        store<U32>(value2, 8, load<U32>(input, 128));
        goto done3;
    }
    word1 = load<U32>(input, 120);
    initterminatedtext(value2, word1, load<U32>(input, 124));
done3:;
    store<U8>(value4, 128, 0u);
    store<U64>(value4, 120, 14566690138548567169ull);
    store<U8>(value4, 232, 0u);
    value2 = load<U32>(input, 144);
    word0 = value2;
    value7 = load<U32>(input, 140);
    value9 = value7 + 1u;
    if (word0 >= value9) {
        value5 = load<U32>(input, 148);
        goto done5;
    }
    value3 = value2 ? (value2 << 1) : 16u;
    do {
        value8 = value3;
        value3 = value8 << 1;
    } while (value8 < value9);
    value10 = load<U32>(input, 148);
    value5 = allocblock((value8 << 2));
    if (value7) {
        value3 = 0u;
        value2 = value7;
        do {
            value11 = value3 << 2;
            value6 = value10 + value11;
            value12 = load<U32>(value6, 0);
            store<U32>(value6, 0, 0u);
            store<U32>((value5 + value11), 0u, value12);
            value6 = load<U32>(value6, 0);
            if (value6) {
                freeblock(indirect681(value6));
                value2 = load<U32>(input, 140);
            }
            ++value3;
            word0 = value3;
        } while (word0 < value2);
    }
    freeblock(value10);
    store<U32>(input, 148, value5);
    store<U32>(input, 144, value8);
done5:;
    store<U32>((value5 + (value7 << 2)), 0u, value4);
    store<U32>(input, 140, value9);
    store<U32>(frame, 4, input);
    store<U32>(frame, 0, 4427936u);
    store<U32>(frame, 16, frame);
    store<U32>(frame, 28, input);
    store<U32>(frame, 24, 4427936u);
    value3 = frame + 24u;
    store<U32>(frame, 40, value3);
    indirect570(value3, (value4 + 8u));
    value2 = load<U32>(frame, 40);
    word1 = value2;
    if (value3 == word1) {
        value2 = frame + 24u;
        word0 = load<U32>(frame, 24) + 16u;
        goto done12;
    }
    if (value2) {
        word0 = load<U32>(value2, 0) + 20u;
    done12:;
        value3 = word0;
        word0 = value2;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value2 = load<U32>(frame, 16);
    word1 = value2;
    if (frame == word1) {
        value2 = frame;
        word0 = load<U32>(frame, 0) + 16u;
        goto done15;
    }
    if (value2) {
        word0 = load<U32>(value2, 0) + 20u;
    done15:;
        value3 = word0;
        word0 = value2;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(frame, 8, value4);
    store<U32>(frame, 4, input);
    store<U32>(frame, 0, 4427972u);
    store<U32>(frame, 16, frame);
    store<U32>(frame, 24, 4427972u);
    store<U64>(frame, 28, load<U64>(frame, 4));
    value3 = frame + 24u;
    store<U32>(frame, 40, value3);
    indirect570(value3, (value4 + 32u));
    value2 = load<U32>(frame, 40);
    word1 = value2;
    if (value3 == word1) {
        value2 = frame + 24u;
        word0 = load<U32>(frame, 24) + 16u;
        goto done18;
    }
    if (value2) {
        word0 = load<U32>(value2, 0) + 20u;
    done18:;
        value3 = word0;
        word0 = value2;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value2 = load<U32>(frame, 16);
    word1 = value2;
    if (frame == word1) {
        value2 = frame;
        word0 = load<U32>(frame, 0) + 16u;
        goto done21;
    }
    if (value2) {
        word0 = load<U32>(value2, 0) + 20u;
    done21:;
        value3 = word0;
        word0 = value2;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(frame, 0, 4428008u);
    store<U32>(frame, 16, frame);
    store<U32>(frame, 24, 4428008u);
    value3 = frame + 24u;
    store<U32>(frame, 40, value3);
    indirect570(value3, (value4 + 56u));
    value2 = load<U32>(frame, 40);
    word1 = value2;
    if (value3 == word1) {
        value2 = frame + 24u;
        word0 = load<U32>(frame, 24) + 16u;
        goto done24;
    }
    if (value2) {
        word0 = load<U32>(value2, 0) + 20u;
    done24:;
        value3 = word0;
        word0 = value2;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value2 = load<U32>(frame, 16);
    word1 = value2;
    if (frame == word1) {
        value2 = frame;
        word0 = load<U32>(frame, 0) + 16u;
        goto done27;
    }
    if (value2) {
        word0 = load<U32>(value2, 0) + 20u;
    done27:;
        value3 = word0;
        word0 = value2;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(frame, 8, value4);
    store<U32>(frame, 4, input);
    store<U32>(frame, 0, 4428044u);
    store<U32>(frame, 16, frame);
    store<U32>(frame, 24, 4428044u);
    store<U64>(frame, 28, load<U64>(frame, 4));
    value3 = frame + 24u;
    store<U32>(frame, 40, value3);
    indirect570(value3, (value4 + 80u));
    value2 = load<U32>(frame, 40);
    word1 = value2;
    if (value3 == word1) {
        value2 = frame + 24u;
        word0 = load<U32>(frame, 24) + 16u;
        goto done30;
    }
    if (value2) {
        word0 = load<U32>(value2, 0) + 20u;
    done30:;
        value3 = word0;
        word0 = value2;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value2 = load<U32>(frame, 16);
    word1 = value2;
    if (frame == word1) {
        value2 = frame;
        word0 = load<U32>(frame, 0) + 16u;
        goto done33;
    }
    if (value2) {
        word0 = load<U32>(value2, 0) + 20u;
    done33:;
        value3 = word0;
        word0 = value2;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value2 = load<U32>(input, 108);
    value3 = U32(load<S8>(input, 119));
    store<U32>(value4, 104, 1u);
    word0 = value4;
    word1 = U32(S32(value3) < 0) ? value2 : (input + 108u);
    word2 = load<U32>(value4, 0);
    word2 = load<U32>(word2, 16);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
done2:;
    clientmem::popframe(frame, 48);
}

// 原函式 1227
U32 indirect1227(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    U64 value4 = 0;
    store<U16>(arg1, 32, U32(load<U16>(arg2, 32)));
    store<U64>(arg1, 24, load<U64>(arg2, 24));
    store<U64>(arg1, 16, load<U64>(arg2, 16));
    value4 = load<U64>(arg2, 40);
    store<U32>(arg1, 56, 0u);
    store<U64>(arg1, 48, 0ull);
    store<U64>(arg1, 40, value4);
    store<U32>(arg1, 48, load<U32>(arg2, 48));
    store<U32>(arg1, 52, load<U32>(arg2, 52));
    store<U32>(arg1, 56, load<U32>(arg2, 56));
    store<U32>(arg2, 56, 0u);
    store<U64>(arg2, 48, 0ull);
    value2 = load<U32>(arg2, 80);
    if (!value2) {
        store<U32>(arg1, 80, 0u);
        goto done2;
    }
    if ((arg2 + 64u) == value2) {
        value2 = arg1 + 64u;
        store<U32>(arg1, 80, value2);
        value3 = load<U32>(arg2, 80);
        word0 = value3;
        word1 = value2;
        word2 = load<U32>(value3, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done2;
    }
    store<U32>(arg1, 80, value2);
    store<U32>(arg2, 80, 0u);
done2:;
    store<U8>(arg1, 88, U32(load<U8>(arg2, 88)));
    store<U32>(arg1, 104, load<U32>(arg2, 104));
    store<U32>((recordwriters367((arg1 + 112u), (arg2 + 112u))), 0u, 4428252u);
    store<U16>(arg1, 740, U32(load<U16>(arg2, 740)));
    store<U32>(arg1, 747, load<U32>(arg2, 747));
    store<U32>(arg1, 744, load<U32>(arg2, 744));
    store<U8>(arg1, 772, U32(load<U8>(arg2, 772)));
    store<U64>(arg1, 764, load<U64>(arg2, 764));
    store<U64>(arg1, 756, load<U64>(arg2, 756));
    store<U32>(arg1, 784, load<U32>(arg2, 784));
    store<U64>(arg1, 776, load<U64>(arg2, 776));
    store<U64>(arg2, 776, 0ull);
    store<U32>(arg2, 784, 0u);
    store<U64>(arg1, 788, load<U64>(arg2, 788));
    store<U64>(arg1, 796, load<U64>(arg2, 796));
    store<U32>(arg1, 812, load<U32>(arg2, 812));
    word0 = copymemory((arg1 + 816u), (arg2 + 816u), 148u);
    store<U8>(arg1, 992, U32(load<U8>(arg2, 992)));
    store<U64>(arg1, 984, load<U64>(arg2, 984));
    store<U64>(arg1, 976, load<U64>(arg2, 976));
    store<U32>(arg1, 1004, load<U32>(arg2, 1004));
    store<U64>(arg1, 996, load<U64>(arg2, 996));
    store<U32>(arg2, 1004, 0u);
    store<U64>(arg2, 996, 0ull);
    store<U64>(arg1, 1016, load<U64>(arg2, 1016));
    store<U64>(arg1, 1008, load<U64>(arg2, 1008));
    store<U8>((arg1 + 1040u), 0u, U32(load<U8>((arg2 + 1040u), 0u)));
    store<U64>((arg1 + 1032u), 0u, (load<U64>((arg2 + 1032u), 0u)));
    store<U64>(arg1, 1024, load<U64>(arg2, 1024));
    store<U64>(arg1, 1044, load<U64>(arg2, 1044));
    value2 = arg2 + 1052u;
    store<U32>((arg1 + 1052u), 0u, load<U32>(value2, 0));
    store<U64>(arg2, 1044, 0ull);
    store<U32>(value2, 0, 0u);
    store<U64>((arg1 + 1064u), 0u, (load<U64>((arg2 + 1064u), 0u)));
    store<U64>(arg1, 1056, load<U64>(arg2, 1056));
    store<U64>(arg1, 1072, load<U64>(arg2, 1072));
    store<U64>((arg1 + 1080u), 0u, (load<U64>((arg2 + 1080u), 0u)));
    store<U8>((arg1 + 1088u), 0u, U32(load<U8>((arg2 + 1088u), 0u)));
    store<U64>(arg1, 1092, load<U64>(arg2, 1092));
    value2 = arg2 + 1100u;
    store<U32>((arg1 + 1100u), 0u, load<U32>(value2, 0));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 1092, 0ull);
    store<U64>((arg1 + 1112u), 0u, (load<U64>((arg2 + 1112u), 0u)));
    store<U64>(arg1, 1104, load<U64>(arg2, 1104));
    store<U32>((recordwriters367((arg1 + 1120u), (arg2 + 1120u))), 0u, 4428252u);
    store<U16>(arg1, 1748, U32(load<U16>(arg2, 1748)));
    store<U64>(arg1, 1752, load<U64>(arg2, 1752));
    store<U64>((arg1 + 1760u), 0u, (load<U64>((arg2 + 1760u), 0u)));
    store<U64>((arg1 + 1768u), 0u, (load<U64>((arg2 + 1768u), 0u)));
    store<U32>((arg1 + 1776u), 0u, (load<U32>((arg2 + 1776u), 0u)));
    value4 = load<U64>(arg2, 1784);
    store<U32>(arg1, 1800, 0u);
    store<U64>(arg1, 1792, 0ull);
    store<U64>(arg1, 1784, value4);
    store<U32>(arg1, 1792, load<U32>(arg2, 1792));
    store<U32>(arg1, 1796, load<U32>(arg2, 1796));
    store<U32>(arg1, 1800, load<U32>(arg2, 1800));
    store<U32>(arg2, 1800, 0u);
    store<U64>(arg2, 1792, 0ull);
    value2 = load<U32>(arg2, 1824);
    if (!value2) {
        store<U32>(arg1, 1824, 0u);
        goto done5;
    }
    if ((arg2 + 1808u) == value2) {
        value2 = arg1 + 1808u;
        store<U32>(arg1, 1824, value2);
        value3 = load<U32>(arg2, 1824);
        word0 = value3;
        word1 = value2;
        word2 = load<U32>(value3, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done5;
    }
    store<U32>(arg1, 1824, value2);
    store<U32>(arg2, 1824, 0u);
done5:;
    store<U32>(arg1, 1836, load<U32>(arg2, 1836));
    word0 = copymemory((arg1 + 1840u), (arg2 + 1840u), 108u);
    return arg1;
}

// 原函式 1231
void indirect1231(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0, word1, word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(16);
    textview{input, 440}.release();
    textview{input, 104}.release();
    value4 = load<U32>(input, 76);
    value1 = load<U32>(input, 68);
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
        value4 = load<U32>(input, 76);
    }
    store<U32>(input, 68, 0u);
    freeblock(value4);
    textview{input, 28}.release();
    clientmem::popframe(frame, 16);
}

// 原函式 1244
void indirect1244(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, frame = 0, value9 = 0;
    U32 copydest2;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 copydest;
    U32 word0, word1, word2;
    F32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    F32 value22 = 0, value23 = 0, value24 = 0, value25 = 0, value26 = 0, value27 = 0;
    F32 real0, real2, real3;
    F64 decimal0;
    frame = clientmem::pushframe(224);
    value13 = (frame + 32u) | 4u;
repeat2:;
    value4 = load<U32>(arg1, 24);
    if (value4 == 4294967295u) goto done3;
    value9 = load<U32>(arg2, 32) + (value4 * 12u);
    value4 = load<U32>(value9, 0);
    if (!value4) goto done3;
    value11 = load<U32>(value9, 8);
    value14 = value11 + (value4 << 2);
    do {
        value17 = load<F32>(arg3, 0);
        real0 = value17;
        value10 = load<U32>(value11, 0);
        value16 = load<F32>(value10, 4);
        if (real0 > (value16 + load<F32>(value10, 12))) goto done5;
        if ((value17 + load<F32>(arg3, 8)) < value16) goto done5;
        value17 = load<F32>(arg3, 4);
        real0 = value17;
        value16 = load<F32>(value10, 8);
        if (real0 > (value16 + load<F32>(value10, 16))) goto done5;
        if ((value17 + load<F32>(arg3, 12)) < value16) goto done5;
        value7 = load<U32>(arg4, 0);
        store<U8>(load<U32>(value7, 16), 0u, 1u);
        word0 = load<U32>(value7, 20);
        value12 = load<U32>(word0, 0);
        savecanvas(load<U32>(value12, 228));
        copydest = copymemory(value13, value12, 184u);
        word0 = load<U32>(value7, 20);
        word0 = load<U32>(word0, 0);
        beginpath(load<U32>(word0, 228));
        value4 = load<U32>(value7, 24);
        value19 = load<F32>(value4, 12);
        value18 = load<F32>(value4, 8);
        value17 = load<F32>(value4, 4);
        value16 = load<F32>(value4, 0);
        word0 = load<U32>(value7, 20);
        value4 = load<U32>(word0, 0);
        applytransform(value4);
        rectpath(load<U32>(value4, 228), value16, value17, value18, value19);
        word0 = load<U32>(value7, 20);
        word0 = load<U32>(word0, 0);
        clippath(load<U32>(word0, 228));
        word0 = load<U32>(value7, 28);
        value4 = load<U32>(word0, 0);
        value6 = load<U32>(value4, 128);
        value9 = load<U32>(value4, 124);
        word1 = load<U32>(value7, 20);
        value5 = load<U32>(word1, 0);
        store<U64>(frame, 24, (load<U64>((value5 + 16u), 0u)));
        store<U64>(frame, 16, load<U64>(value5, 8));
        store<U64>(frame, 8, load<U64>(value5, 0));
        value4 = load<U32>(value7, 24);
        value26 = load<F32>(value4, 12);
        value24 = load<F32>(value4, 8);
        store<U8>(value5, 48, 1u);
        value18 = load<F32>(value5, 16);
        value16 = load<F32>(value5, 0);
        value27 = value16 * 0.0f;
        value20 = load<F32>(value5, 8);
        value21 = value20 * 0.0f;
        store<F32>(value5, 16, (value18 + (value27 + value21)));
        value17 = load<F32>(value5, 20);
        value25 = load<F32>(value5, 4);
        value22 = value25 * 0.0f;
        value23 = load<F32>(value5, 12);
        value19 = value23 * 0.0f;
        store<F32>(value5, 20, (value17 + (value22 + value19)));
        value18 = value18 * 0.0f;
        real2 = value16;
        real3 = value24;
        value24 = F32(value9);
        value16 = real3 / value24;
        store<F32>(value5, 0, (value18 + ((real2 * value16) + value21)));
        value17 = value17 * 0.0f;
        store<F32>(value5, 4, (value17 + ((value25 * value16) + value19)));
        value25 = F32(value6);
        value16 = value26 / value25;
        store<F32>(value5, 8, (value18 + (value27 + (value20 * value16))));
        store<F32>(value5, 12, (value17 + (value22 + (value16 * value23))));
        word0 = load<U32>(value7, 32);
        value9 = load<U32>(word0, 0);
        word0 = load<U32>(value7, 36);
        value4 = load<U32>(word0, 0);
        word0 = load<U32>(value7, 20);
        value6 = load<U32>(word0, 0);
        store<U8>(value6, 48, 1u);
        value19 = load<F32>(value6, 20);
        value17 = value19 * 0.0f;
        value20 = load<F32>(value6, 4);
        value21 = load<F32>(value6, 12);
        store<F32>(value6, 12, (value17 + ((value20 * 0.0f) + value21)));
        value18 = load<F32>(value6, 16);
        value16 = value18 * 0.0f;
        value22 = load<F32>(value6, 0);
        value23 = load<F32>(value6, 8);
        store<F32>(value6, 8, (value16 + ((value22 * 0.0f) + value23)));
        store<F32>(value6, 0, (value16 + (value22 + (value23 * 0.0f))));
        store<F32>(value6, 4, (value17 + (value20 + (value21 * 0.0f))));
        value17 = value24 * (F32(S32((0u - value9))));
        value16 = value25 * (F32(S32((0u - value4))));
        store<F32>(value6, 20, (value19 + ((value20 * value17) + (value21 * value16))));
        store<F32>(value6, 16, (value18 + ((value22 * value17) + (value23 * value16))));
        word0 = value10;
        word1 = load<U32>(value7, 20);
        word1 = load<U32>(word1, 0);
        word2 = load<U32>(value10, 0);
        word2 = load<U32>(word2, 8);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        store<U64>(value5, 16, load<U64>(frame, 24));
        store<U64>(value5, 8, load<U64>(frame, 16));
        store<U64>(value5, 0, load<U64>(frame, 8));
        store<U8>(value5, 48, 1u);
        copydest2 = copymemory(value12, copydest, 178u);
        beginpath(load<U32>(copydest2, 228));
        restorecanvas(load<U32>(copydest2, 228));
    done5:;
        value11 = value11 + 4u;
        word0 = value11;
    } while (word0 != value14);
done3:;
    value4 = load<U32>(arg1, 16);
    if (value4 == 4294967295u) goto done6;
    decimal0 = F64(load<F32>(arg1, 12)) * 0.5;
    value18 = F32((decimal0 + F64(load<F32>(arg1, 4))));
    decimal0 = F64(load<F32>(arg1, 8)) * 0.5;
    value16 = F32((decimal0 + F64(load<F32>(arg1, 0))));
    if (!U32(value16 > load<F32>(arg3, 0))) goto done7;
    value17 = load<F32>(arg3, 4);
    if (value18 > value17) {
        indirect1244((load<U32>(arg2, 8) + (value4 * 28u)), arg2, arg3, arg4);
        real0 = load<F32>(arg3, 4);
        goto done8;
    }
    real0 = value17;
done8:;
    if (!U32((real0 + load<F32>(arg3, 12)) >= value18)) goto done7;
    word0 = load<U32>(arg2, 8);
    indirect1244(((word0 + (load<U32>(arg1, 16) * 28u)) + 56u), arg2, arg3, arg4);
done7:;
    real0 = load<F32>(arg3, 0);
    if (!U32((real0 + load<F32>(arg3, 8)) >= value16)) goto done6;
    value16 = load<F32>(arg3, 4);
    if (value18 > value16) {
        word0 = load<U32>(arg2, 8);
        indirect1244(((word0 + (load<U32>(arg1, 16) * 28u)) + 28u), arg2, arg3, arg4);
        real0 = load<F32>(arg3, 4);
        goto done9;
    }
    real0 = value16;
done9:;
    if (!U32((real0 + load<F32>(arg3, 12)) >= value18)) goto done6;
    word0 = load<U32>(arg2, 8);
    arg1 = (word0 + (load<U32>(arg1, 16) * 28u)) + 84u;
    goto repeat2;
done6:;
    clientmem::popframe(frame, 224);
}

// 原函式 1255
U32 indirect1255(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0, word1, word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(16);
    if (load<U8>((input + 1628u), 0u)) {
        owners1573((input + 704u));
    }
    if (!load<U8>(input, 700)) goto done3;
    textview{input, 680}.release();
done3:;
    word0 = owners370((input + 48u));
    textview{input, 32}.release();
    value4 = load<U32>(input, 12);
    value1 = load<U32>(input, 4);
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
        value4 = load<U32>(input, 12);
    }
    store<U32>(input, 4, 0u);
    freeblock(value4);
    clientmem::popframe(frame, 16);
    return input;
}

// 原函式 1268
void indirect1268(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    store<U32>(arg1, 0, load<U32>(arg2, 0));
    value2 = load<U32>(arg2, 24);
    if (!value2) {
        store<U32>(arg1, 24, 0u);
        goto done3;
    }
    if (!(value2 != (arg2 + 8u))) {
        word0 = arg1;
        arg1 = arg1 + 8u;
        store<U32>(word0, 24, arg1);
        value2 = load<U32>(arg2, 24);
        word0 = value2;
        word1 = arg1;
        word2 = load<U32>(value2, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    done3:;
        arg1 = load<U32>(arg2, 24);
        word0 = arg1;
        arg2 = arg2 + 8u;
        if (word0 == arg2) {
            word0 = load<U32>(arg2, 0) + 16u;
            goto done6;
        }
        if (arg1) {
            arg2 = arg1;
            word0 = load<U32>(arg2, 0) + 20u;
        done6:;
            value2 = word0;
            word0 = arg2;
            word1 = load<U32>(value2, 0);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        return;
    }
    store<U32>(arg1, 24, value2);
    store<U32>(arg2, 24, 0u);
}

// 原函式 1284
void indirect1284() {
    U32 value0 = 0, value1 = 0, word0, word1;
    value0 = load<U32>(5662384u, 0);
    if (!value0) goto done2;
    value1 = load<U32>(value0, 4);
    store<U32>(value0, 4, (value1 - 1u));
    if (value1) goto done2;
    word0 = value0;
    word1 = load<U32>(value0, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(value0);
done2:;
    textview{5662368u}.release();
    textview{5650760u}.release();
    textview{5650748u}.release();
    textview{5650736u}.release();
    value0 = load<U32>(5650732u, 0);
    if (value0) {
        indirect419(value0);
    }
}

// 原函式 1288
U32 indirect1288(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, word0, word1, word2;
    frame = clientmem::pushframe(16);
    if (!load<U8>(input, 900)) goto done2;
    if (!load<U8>(input, 896)) goto done3;
    value1 = load<U32>(input, 892);
    if (value1 == 4294967295u) goto done3;
    releasepathid(value1);
    store<U32>(input, 892, 4294967295u);
done3:;
    if (!load<U8>(input, 888)) goto done4;
    value1 = load<U32>(input, 880);
    if (!value1) goto done4;
    value3 = load<U32>(value1, 0);
    store<U32>(value1, 0, (value3 - 1u));
    if (value3 != 1u) goto done4;
    indirect371((value1 + 4u));
    freeblock(value1);
done4:;
    if (!(U32(load<U8>(input, 856)) & 1u)) goto done5;
    value1 = load<U32>(input, 848);
    if (!value1) goto done5;
    freeblock(value1);
done5:;
    if (!(U32(load<U8>(input, 780)) & 1u)) goto done6;
    value1 = load<U32>(input, 772);
    if (!value1) goto done6;
    freeblock(value1);
done6:;
    if (!(U32(load<U8>(input, 736)) & 1u)) goto done2;
    value1 = load<U32>(input, 728);
    if (!value1) goto done2;
    freeblock(value1);
done2:;
    if (!load<U8>(input, 468)) goto done7;
    if (!load<U8>(input, 464)) goto done8;
    value1 = load<U32>(input, 460);
    if (value1 == 4294967295u) goto done8;
    releasepathid(value1);
    store<U32>(input, 460, 4294967295u);
done8:;
    if (!load<U8>(input, 456)) goto done9;
    value1 = load<U32>(input, 448);
    if (!value1) goto done9;
    value3 = load<U32>(value1, 0);
    store<U32>(value1, 0, (value3 - 1u));
    if (value3 != 1u) goto done9;
    indirect371((value1 + 4u));
    freeblock(value1);
done9:;
    if (!(U32(load<U8>(input, 424)) & 1u)) goto done10;
    value1 = load<U32>(input, 416);
    if (!value1) goto done10;
    freeblock(value1);
done10:;
    if (!(U32(load<U8>(input, 348)) & 1u)) goto done11;
    value1 = load<U32>(input, 340);
    if (!value1) goto done11;
    freeblock(value1);
done11:;
    if (!(U32(load<U8>(input, 304)) & 1u)) goto done7;
    value1 = load<U32>(input, 296);
    if (!value1) goto done7;
    freeblock(value1);
done7:;
    value1 = load<U8>(input, 32);
    if (value1 != 255u) {
        store<U64>(frame, 8, load<U64>(4519560u, 0));
        word0 = frame;
        word1 = input;
        word2 = load<U32>(((frame + 8u) + (value1 << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(input, 32, 255u);
    clientmem::popframe(frame, 16);
    return input;
}

// 原函式 1289
void indirect1289(U32 arg1, U32 arg2, U64 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    U32 word2;
    F64 value7 = 0;
    frame = clientmem::pushframe(48);
    store<U32>(frame, 28, arg2);
    value4 = U32((arg3 >> (32ull & 63)));
    word0 = value4;
    if (!word0) goto done4;
    arg2 = U32(arg3);
    value4 = arg2 + (value4 * 12u);
    arg3 = load<U64>(4557352u, 0);
    do {
        if (!load<U32>(frame, 28)) {
            store<U64>(arg1, 0, 0ull);
            store<U64>(arg1, 8, 0ull);
            goto done3;
        }
        store<U8>(frame, 27, 0u);
        value5 = frame + 27u;
        store<U32>(frame, 20, value5);
        value6 = frame + 28u;
        store<U32>(frame, 16, value6);
        store<U32>(frame, 12, value5);
        store<U32>(frame, 8, value6);
        value5 = load<U8>(arg2, 8);
        word0 = value5;
        if (word0 == 255u) goto done2;
        store<U32>(frame, 32, (frame + 8u));
        store<U64>(frame, 40, arg3);
        word0 = frame + 32u;
        word1 = arg2;
        word2 = load<U32>(((frame + 40u) + (value5 << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        if (load<U8>(frame, 27)) {
            store<U64>(arg1, 0, 0ull);
            store<U64>(arg1, 8, 0ull);
            goto done3;
        }
        arg2 = arg2 + 12u;
        word0 = arg2;
    } while (word0 != value4);
    arg2 = load<U32>(frame, 28);
    if (arg2) goto done4;
    store<U64>(arg1, 0, 0ull);
    store<U64>(arg1, 8, 0ull);
    goto done3;
done4:;
    value4 = load<U32>(arg2, 0);
    word0 = value4;
    if ((word0 & 4294967291u) == 2u) {
        if (value4 != 6u) {
            value7 = load<F64>(arg2, 8);
            goto done9;
        }
        store<U32>(arg2, 0, 2u);
        value7 = F64(S64(load<U64>(arg2, 8)));
        store<F64>(arg2, 8, value7);
    done9:;
        store<U8>(arg1, 8, 1u);
        store<F64>(arg1, 0, value7);
        goto done3;
    }
    if (value4 == 3u) {
        arg2 = load<U32>(arg2, 8);
        word0 = load<U32>(arg2, 0);
        word2 = S32(load<S8>(arg2, 11)) < 0;
        value7 = values460((word2 ? word0 : arg2));
        store<U8>(arg1, 8, 1u);
        store<F64>(arg1, 0, value7);
        goto done3;
    }
    store<U64>(arg1, 0, 0ull);
    store<U64>(arg1, 8, 0ull);
done3:;
    clientmem::popframe(frame, 48);
    return;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1292
U32 indirect1292(U32 arg1, F32 arg2, U32 arg3, U32 arg4, F32 arg5) {
    U32 frame = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 word0, word1, word2, word3;
    F64 value11 = 0, decimal0, decimal1, decimal2;
    F32 value12 = 0, real1, real2, real3;
    frame = clientmem::pushframe(32);
    value6 = load<U32>(arg4, 8);
    store<U32>(arg4, 8, 0u);
    value7 = load<U32>(arg4, 0);
    value8 = load<U32>(arg4, 4);
    store<U64>(arg4, 0, 0ull);
    store<U64>(arg1, 16, 0ull);
    store<U32>(arg1, 12, value6);
    store<U32>(arg1, 8, value8);
    store<U32>(arg1, 4, value7);
    store<U32>(arg1, 0, 4553628u);
    store<U64>(arg1, 24, 0ull);
    store<F32>(arg1, 56, arg5);
    store<U8>(arg1, 52, 1u);
    store<U32>(arg1, 48, 0u);
    store<U64>(arg1, 40, 0ull);
    store<U32>(arg1, 32, 1u);
    if (value7) {
        value8 = value6 + (value7 * 24u);
        arg4 = value6;
        do {
            real1 = load<F32>(arg4, 16);
            arg5 = load<F32>(arg4, 4);
            value12 = load<F32>(arg4, 12);
            real1 = real1 * (arg5 - value12);
            real2 = load<F32>(arg4, 0);
            real3 = value12;
            value12 = load<F32>(arg4, 20);
            real1 = (real1 + ((real2 * (real3 - value12)) + (load<F32>(arg4, 8) * (value12 - arg5)))) * 0.5f;
            value11 = value11 + F64(__builtin_fabsf(real1));
            arg4 = arg4 + 24u;
            word0 = arg4;
        } while (word0 != value8);
        store<F64>(arg1, 40, value11);
    }
    recordwriters2577((frame + 8u), value6, value7);
    store<U64>(arg1, 24, load<U64>(frame, 16));
    store<U64>(arg1, 16, load<U64>(frame, 8));
    store<U32>(arg1, 76, 0u);
    store<U64>(arg1, 68, 0ull);
    store<F32>(arg1, 60, arg2);
    store<U32>(arg1, 0, 4423544u);
    arg4 = load<U32>(arg3, 16);
    if (!arg4) {
        store<U16>(arg1, 104, 65535u);
        store<U32>(arg1, 96, 0u);
        store<F32>(frame, 28, arg2);
        goto done4;
    }
    if (arg3 == arg4) {
        arg4 = arg1 + 80u;
        store<U32>(arg1, 96, arg4);
        arg3 = load<U32>(arg3, 16);
        word0 = arg3;
        word1 = arg4;
        word2 = load<U32>(arg3, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        arg4 = load<U32>(arg1, 96);
        goto done6;
    }
    word2 = load<U32>(arg4, 0);
    word2 = load<U32>(word2, 8);
    arg4 = reinterpret_cast<U32(*)(U32)>(word2)(arg4);
    store<U32>(arg1, 96, arg4);
done6:;
    store<U16>(arg1, 104, 65535u);
    store<F32>(frame, 28, arg2);
    if (!arg4) goto done4;
    word0 = frame + 8u;
    word1 = arg4;
    word2 = frame + 28u;
    word3 = load<U32>(arg4, 0);
    word3 = load<U32>(word3, 24);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    if ((frame - 60u) == arg1) {
        word0 = load<U32>(frame, 16);
        goto done8;
    }
    store<U32>(arg1, 68, 0u);
    freeblock(load<U32>(arg1, 76));
    store<U32>(arg1, 68, load<U32>(frame, 8));
    store<U32>(arg1, 72, load<U32>(frame, 12));
    store<U32>(arg1, 76, load<U32>(frame, 16));
    store<U64>(frame, 12, 0ull);
    word0 = 0u;
done8:;
    arg4 = word0;
    store<U32>(frame, 8, 0u);
    freeblock(arg4);
    store<U32>(arg1, 64, 0u);
    value6 = load<U32>(arg1, 68);
    if (value6) {
        arg3 = load<U32>(arg1, 76);
        value9 = (value6 - 1u) & 268435455u;
        value7 = value6 & 3u;
        if (!value7) {
            arg5 = 0.0f;
            word0 = arg3;
            goto done11;
        }
        value10 = value7 << 4;
        value8 = 0u;
        arg5 = 0.0f;
        arg4 = arg3;
        do {
            arg5 = F32((load<F64>(arg4, 8) + F64(arg5)));
            arg4 = arg4 + 16u;
            ++value8;
            word0 = value8;
        } while (word0 != value7);
        word0 = arg3 + value10;
    done11:;
        arg4 = word0;
        if (value9 > 2u) {
            arg3 = arg3 + (value6 << 4);
            do {
                decimal0 = load<F64>(arg4, 56);
                decimal1 = load<F64>(arg4, 40);
                decimal2 = load<F64>(arg4, 24);
                arg5 = F32((decimal0 + (F64((F32((decimal1 + (F64((F32((decimal2 + (F64((F32((load<F64>(arg4, 8) + F64(arg5))))))))))))))))));
                arg4 = arg4 + 64u;
                word0 = arg4;
            } while (word0 != arg3);
        }
        store<F32>(arg1, 64, arg5);
    }
    clientmem::popframe(frame, 32);
    return arg1;
done4:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1297
void indirect1297(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    U32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0;
    U32 value26 = 0, value27 = 0, word0, word1, word2, word3;
    F32 value28 = 0, value29 = 0, real0, real1, real2;
    U64 value30 = 0, value31 = 0, value32 = 0, value33 = 0, value34 = 0, value35 = 0;
    U64 wide0;
    frame = clientmem::pushframe(5792);
    value14 = load<U32>(arg2, 24);
    if (S32(value14) <= 0) {
        store<U8>(frame, 422, 0u);
        store<U32>(frame, 392, (frame + 328u));
        store<U32>(frame, 316, (frame + 284u));
        store<U64>(frame, 396, 137438953472ull);
        store<U64>(frame, 320, 274877906944ull);
        store<U16>(frame, 420, 0u);
        store<U32>(frame, 416, 4294967295u);
        store<U16>(frame, 404, 0u);
        store<U64>(frame, 276, 274877906944ull);
        store<U64>(frame, 408, 4ull);
        store<U32>(frame, 272, (frame + 16u));
        goto done7;
    }
    value15 = frame + 1992u;
    value8 = frame + 1980u;
    value16 = frame + 1948u;
    value17 = frame + 1936u;
    value9 = frame + 1721u;
    value10 = frame + 1704u;
    value11 = 1u;
    value4 = 2u;
repeat9:;
    if (S32(load<U32>(arg2, 4)) <= S32(value7)) goto done5;
    if (S32(load<U32>(arg2, 24)) <= S32(value7)) goto done5;
    word0 = load<U32>(arg2, 16) + (value7 << 2);
    if (load<U32>(word0, 0) != 2u) goto done6;
    value3 = load<U32>(arg2, 0) + (value7 << 3);
    word0 = value3;
    if ((U32(load<U8>(word0, 4)) & 2u)) goto done6;
    value5 = recordwriters1408(value3);
    value6 = load<U32>(value3, 0);
    if (value5) {
        value5 = load<U8>(value6, 88);
        word0 = value5;
        if (word0 <= 2u) {
            word0 = U32(value5 == 1u) ? 1u : 2u;
            if (value5) goto done13;
            value5 = 0u;
            goto done12;
        }
        value5 = U32(load<U8>(value3, 4));
        value30 = load<U64>(value6, 36);
        value32 = load<U64>(value6, 52);
        value33 = load<U64>(value6, 44);
        value34 = load<U64>(value6, 68);
        store<U64>(frame, 440, value34);
        value35 = load<U64>(value6, 60);
        store<U64>(frame, 432, value35);
        value12 = U32(load<U8>(value6, 88));
        value13 = U32(load<U8>(value6, 89));
        store<U64>(frame, 1696, value33);
        store<U64>(frame, 1688, value32);
        store<U64>(frame, 1680, value30);
        store<U64>(value10, 8, value34);
        store<U64>(value10, 0, value35);
        store<U8>(frame, 1720, value5);
        store<U8>(value9, 2, U32(load<U8>(frame, 18)));
        store<U16>(value9, 0, U32(load<U16>(frame, 16)));
        store<U8>(frame, 1732, 1u);
        store<U8>(frame, 1728, value13);
        store<U32>(frame, 1724, value12);
        word0 = recordreaders1390((frame + 1680u));
    done13:;
        value5 = word0;
        if (word0 == 2u) goto done6;
    done12:;
        if (value4 == 2u) {
            value4 = value5;
            goto done10;
        }
        if (value4 == value5) goto done10;
        value5 = load<U32>(value6, 40);
        if (value5) {
            word0 = (load<U32>(value6, 36) + (value5 << 3)) - 8u;
            wide0 = load<U64>(word0, 0);
            goto done16;
        }
        wide0 = value31 & 18446744073709551360ull;
    done16:;
        value31 = wide0;
        store<U8>(frame, 2086, 0u);
        store<U32>(frame, 2056, value15);
        store<U32>(frame, 1980, value16);
        store<U64>(frame, 2072, 4ull);
        store<U16>(frame, 2068, 0u);
        store<U64>(frame, 2060, 137438953472ull);
        store<U64>(frame, 1984, 274877906944ull);
        store<U64>(frame, 1940, 274877906944ull);
        store<U16>(frame, 2084, 0u);
        store<U32>(frame, 2080, 4294967295u);
        store<U32>(frame, 2080, 0u);
        store<U32>(frame, 1936, (frame + 1680u));
        store<U64>(frame, 432, value31);
        browserhooks395(value17, (frame + 432u));
        store<U8>(frame, 16, 0u);
        browserhooks380(value8, (frame + 16u));
        if (((U32(load<U8>(frame, 2084)) - 1u) & 255u) <= 1u) {
            store<U8>(frame, 2084, 0u);
        }
        store<U32>(frame, 2072, 4u);
        word1 = load<U32>(value3, 0);
        value5 = recordwriters1000((frame + 1680u), word1);
        value6 = load<U32>(frame, 1984);
        if (!value6) goto done19;
        word0 = (value6 + load<U32>(frame, 1980)) - 1u;
        if (U32(load<U8>(word0, 0)) == 5u) goto done19;
        recordwriters387(value5);
        store<U8>(frame, 432, 5u);
        browserhooks380(value8, (frame + 432u));
    done19:;
        owners471((frame + 432u), value5, 0u);
        store<U8>(frame, 2084, 0u);
        store<U32>(frame, 2080, 4294967295u);
        store<U16>(frame, 2068, 0u);
        store<U32>(frame, 2060, 0u);
        store<U32>(frame, 1984, 0u);
        store<U32>(frame, 1940, 0u);
        store<U64>(frame, 2072, 4ull);
        value6 = load<U32>(frame, 432);
        store<U32>(frame, 432, 0u);
        value5 = load<U32>(value3, 0);
        store<U32>(value3, 0, value6);
        if (!value5) {
            store<U16>(value3, 4, U32(load<U16>(frame, 436)));
            goto done20;
        }
        value6 = load<U32>(value5, 0);
        store<U32>(value5, 0, (value6 - 1u));
        if (value6 == 1u) {
            indirect371((value5 + 4u));
            freeblock(value5);
        }
        value5 = load<U32>(frame, 432);
        store<U16>(value3, 4, U32(load<U16>(frame, 436)));
        if (!value5) goto done20;
        value3 = load<U32>(value5, 0);
        store<U32>(value5, 0, (value3 - 1u));
        if (value3 != 1u) goto done20;
        indirect371((value5 + 4u));
        freeblock(value5);
    done20:;
        if (!(U32(load<U8>(frame, 2064)) & 1u)) goto done23;
        value3 = load<U32>(frame, 2056);
        word0 = value3;
        if (!word0) goto done23;
        freeblock(value3);
    done23:;
        if (!(U32(load<U8>(frame, 1988)) & 1u)) goto done24;
        value3 = load<U32>(frame, 1980);
        word0 = value3;
        if (!word0) goto done24;
        freeblock(value3);
    done24:;
        if (!(U32(load<U8>(frame, 1944)) & 1u)) goto done10;
        value3 = load<U32>(frame, 1936);
        word0 = value3;
        if (!word0) goto done10;
        freeblock(value3);
        goto done10;
    }
    if (!value7) goto done10;
    value3 = 0u;
    value5 = load<U32>(arg2, 4);
    value12 = U32(U32(S32(value5) > 0) ? value5 : 0u);
    value13 = load<U32>(arg2, 0);
repeat25:;
    if (value3 == value12) goto done5;
    value28 = load<F32>(value6, 60);
    value5 = load<U32>((value13 + (value3 << 3)), 0u);
    value29 = load<F32>(value5, 60);
    real0 = U32(value28 > value29) ? value28 : value29;
    value28 = load<F32>(value6, 68);
    real1 = value28;
    value29 = load<F32>(value5, 68);
    real2 = value29;
    if (real0 < (U32(value28 < value29) ? real1 : real2)) {
        value28 = load<F32>(value6, 64);
        value29 = load<F32>((value5 + 64u), 0u);
        real0 = U32(value28 > value29) ? value28 : value29;
        value28 = load<F32>(value6, 72);
        real1 = value28;
        value29 = load<F32>(value5, 72);
        real2 = value29;
        if (real0 < (U32(value28 < value29) ? real1 : real2)) goto done26;
    }
    ++value3;
    word0 = value3;
    if (word0 == value7) goto done10;
    goto repeat25;
done26:;
    value11 = 0u;
    ++value7;
    word0 = value7;
    if (word0 != value14) goto repeat9;
    goto done6;
done10:;
    ++value7;
    word0 = value7;
    if (word0 != value14) goto repeat9;
    if (!value11) goto done6;
    store<U8>(frame, 422, 0u);
    store<U32>(frame, 392, (frame + 328u));
    store<U32>(frame, 316, (frame + 284u));
    store<U64>(frame, 396, 137438953472ull);
    store<U64>(frame, 320, 274877906944ull);
    store<U16>(frame, 420, 0u);
    store<U32>(frame, 416, 4294967295u);
    store<U16>(frame, 404, 0u);
    store<U64>(frame, 276, 274877906944ull);
    store<U64>(frame, 408, 4ull);
    store<U32>(frame, 272, (frame + 16u));
    value20 = frame + 1152u;
    value21 = frame + 1108u;
    value22 = frame + 840u;
    value23 = frame + 744u;
    value24 = frame + 700u;
    value17 = frame + 1592u;
    value12 = frame + 5776u;
    value25 = frame + 1992u;
    value13 = frame + 1980u;
    value26 = frame + 1948u;
    value27 = frame + 1936u;
    value18 = frame + 1721u;
    value19 = frame + 1704u;
    value11 = frame + 1632u;
    value10 = 0u;
repeat28:;
    if (S32(load<U32>(arg2, 4)) <= S32(value10)) goto done5;
    value15 = value10 << 3;
    indirect1105(frame, (value15 + load<U32>(arg2, 0)));
    value3 = load<U32>(arg2, 4);
    if (!load<U8>(frame, 8)) {
        if (value3) {
            value4 = load<U32>(arg2, 0);
            value5 = value4 + (value3 << 3);
            do {
                value3 = load<U32>(value4, 0);
                word0 = value3;
                if (!word0) goto done32;
                value7 = load<U32>(value3, 0);
                store<U32>(value3, 0, (value7 - 1u));
                if (value7 != 1u) goto done32;
                indirect371((value3 + 4u));
                freeblock(value3);
            done32:;
                value4 = value4 + 8u;
                word0 = value4;
            } while (word0 < value5);
        }
        store<U32>(arg2, 4, 0u);
        value3 = load<U32>(arg2, 12);
        value4 = load<U32>(arg2, 16);
        if (value4) {
            freeblock(value4);
        }
        store<U32>(arg2, 24, 0u);
        store<U64>(arg2, 16, 0ull);
        store<U32>(arg2, 12, value3);
        goto done4;
    }
    if (S32(value3) <= S32(value10)) goto done5;
    value4 = load<U32>(arg2, 0) + value15;
    if (value4 == frame) goto done34;
    value5 = load<U32>(frame, 0);
    if (value5) {
        store<U32>(value5, 0, (load<U32>(value5, 0) + 1u));
    }
    value3 = load<U32>(value4, 0);
    store<U32>(value4, 0, value5);
    if (!value3) goto done34;
    value5 = load<U32>(value3, 0);
    store<U32>(value3, 0, (value5 - 1u));
    if (value5 != 1u) goto done34;
    indirect371((value3 + 4u));
    freeblock(value3);
done34:;
    store<U16>(value4, 4, U32(load<U16>(frame, 4)));
    if (S32(load<U32>(arg2, 4)) <= S32(value10)) goto done5;
    value6 = load<U32>(arg2, 0) + value15;
    value4 = load<U32>(value6, 0);
    value5 = load<U32>(value4, 56);
    if (!value5) goto branch36;
    value7 = load<U8>(value6, 4);
    value16 = U32(U32(value7 == 3u) ? 2u : U32(U32(value7 == 1u) ? 0u : value7));
    value8 = load<U32>(value4, 52);
    if (value5 == 1u) goto done39;
    value3 = 1u;
    if (!load<U8>(value8, 1)) goto done38;
    do {
        ++value3;
        word0 = value3;
        if (word0 == value5) goto done39;
    } while (load<U8>((value3 + value8), 0u));
    if (value3 < value5) goto done38;
done39:;
    value3 = load<U8>(value4, 88);
    word0 = value3;
    if (word0 <= 2u) {
        if (!value3) goto done42;
        word0 = U32(value3 == 1u) ? 1u : 2u;
        goto done43;
    }
    value31 = load<U64>(value4, 36);
    value32 = load<U64>(value4, 44);
    value33 = load<U64>(value4, 68);
    store<U64>(frame, 440, value33);
    value34 = load<U64>(value4, 60);
    store<U64>(frame, 432, value34);
    value3 = U32(load<U8>(value4, 88));
    value9 = U32(load<U8>(value4, 89));
    store<U64>(frame, 1696, value32);
    store<U32>(frame, 1692, value5);
    store<U32>(frame, 1688, value8);
    store<U64>(frame, 1680, value31);
    store<U64>(value19, 8, value33);
    store<U64>(value19, 0, value34);
    store<U8>(frame, 1720, value7);
    store<U8>(value18, 2, U32(load<U8>((frame + 1418u), 0u)));
    store<U16>(value18, 0, U32(load<U16>(frame, 1416)));
    store<U8>(frame, 1732, 1u);
    store<U8>(frame, 1728, value9);
    store<U32>(frame, 1724, value3);
    word0 = recordreaders1390((frame + 1680u));
done43:;
    switch (word0) {
        case 0: goto done42;
        case 1: goto done41;
        case 2: goto done38;
        default: goto done41;
    }
done42:;
    value3 = load<U32>(value4, 40);
    if (value3) {
        word0 = (load<U32>(value4, 36) + (value3 << 3)) - 8u;
        wide0 = load<U64>(word0, 0);
        goto done45;
    }
    wide0 = value30 & 18446744073709551360ull;
done45:;
    value30 = wide0;
    store<U8>(frame, 2086, 0u);
    store<U32>(frame, 2056, value25);
    store<U32>(frame, 1980, value26);
    store<U64>(frame, 2072, 4ull);
    store<U16>(frame, 2068, 0u);
    store<U64>(frame, 2060, 137438953472ull);
    store<U64>(frame, 1984, 274877906944ull);
    store<U64>(frame, 1940, 274877906944ull);
    store<U16>(frame, 2084, 0u);
    store<U32>(frame, 2080, 4294967295u);
    store<U32>(frame, 2080, 0u);
    store<U32>(frame, 1936, (frame + 1680u));
    store<U64>(frame, 432, value30);
    browserhooks395(value27, (frame + 432u));
    store<U8>(frame, 1416, 0u);
    browserhooks380(value13, (frame + 1416u));
    if (((U32(load<U8>(frame, 2084)) - 1u) & 255u) <= 1u) {
        store<U8>(frame, 2084, 0u);
    }
    store<U32>(frame, 2072, 4u);
    word1 = load<U32>(value6, 0);
    value3 = recordwriters1000((frame + 1680u), word1);
    value4 = load<U32>(frame, 1984);
    if (!value4) goto done48;
    word0 = (value4 + load<U32>(frame, 1980)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done48;
    recordwriters387(value3);
    store<U8>(frame, 432, 5u);
    browserhooks380(value13, (frame + 432u));
done48:;
    owners471((frame + 432u), value3, 0u);
    store<U8>(frame, 2084, 0u);
    store<U32>(frame, 2080, 4294967295u);
    store<U16>(frame, 2068, 0u);
    store<U32>(frame, 2060, 0u);
    store<U32>(frame, 1984, 0u);
    store<U32>(frame, 1940, 0u);
    store<U64>(frame, 2072, 4ull);
    value4 = load<U32>(frame, 432);
    store<U32>(frame, 432, 0u);
    value3 = load<U32>(value6, 0);
    store<U32>(value6, 0, value4);
    if (!value3) {
        store<U16>(value6, 4, U32(load<U16>(frame, 436)));
        goto done49;
    }
    value4 = load<U32>(value3, 0);
    store<U32>(value3, 0, (value4 - 1u));
    if (value4 == 1u) {
        indirect371((value3 + 4u));
        freeblock(value3);
    }
    value3 = load<U32>(frame, 432);
    store<U16>(value6, 4, U32(load<U16>(frame, 436)));
    if (!value3) goto done49;
    value4 = load<U32>(value3, 0);
    store<U32>(value3, 0, (value4 - 1u));
    if (value4 != 1u) goto done49;
    indirect371((value3 + 4u));
    freeblock(value3);
done49:;
    if (!(U32(load<U8>(frame, 2064)) & 1u)) goto done52;
    value3 = load<U32>(frame, 2056);
    word0 = value3;
    if (!word0) goto done52;
    freeblock(value3);
done52:;
    if (!(U32(load<U8>(frame, 1988)) & 1u)) goto done53;
    value3 = load<U32>(frame, 1980);
    word0 = value3;
    if (!word0) goto done53;
    freeblock(value3);
done53:;
    if (!(U32(load<U8>(frame, 1944)) & 1u)) goto done41;
    value3 = load<U32>(frame, 1936);
    word0 = value3;
    if (!word0) goto done41;
    freeblock(value3);
done41:;
    store<U8>(value6, 4, value16);
    goto done37;
done38:;
    store<U32>(frame, 5788, 262144u);
    store<U32>(frame, 5784, value12);
    value7 = 0u;
    store<U8>(frame, 1684, 0u);
    store<U32>(frame, 1680, 437u);
    value3 = (frame + 1680u) | 5u;
    store<U32>(frame, 5780, value3);
    store<U32>(frame, 5776, value3);
    store<U64>(value17, 8, 0ull);
    store<U64>(value17, 0, 0ull);
    store<U8>(frame, 1668, 0u);
    store<U32>(frame, 1660, 0u);
    store<U64>(value11, 16, 0ull);
    store<U64>(value11, 8, 0ull);
    store<U64>(value11, 0, 0ull);
    store<U16>(frame, 1409, 256u);
    store<U32>(frame, 1404, 0u);
    store<U32>(frame, 1396, 0u);
    store<U32>(frame, 1392, value12);
    value3 = frame + 1416u;
    store<U32>(frame, 1400, value3);
    store<U8>(frame, 1364, 0u);
    store<U64>(frame, 1336, 0ull);
    store<U64>(frame, 1328, 1ull);
    store<U64>(frame, 1320, 0ull);
    store<U64>(frame, 1312, 4ull);
    store<U64>(frame, 1304, 0ull);
    store<U64>(frame, 1296, 8ull);
    store<U32>(frame, 1292, value6);
    store<U16>(frame, 1384, 0u);
    store<U32>(frame, 1368, value3);
    store<U32>(frame, 1344, value3);
    store<U32>(frame, 1288, (frame + 1392u));
    value3 = U32(load<U8>(value6, 4));
    store<U8>(frame, 1386, 0u);
    value3 = (value3 & 1u) ? 1u : 4294967295u;
    store<U32>(frame, 1372, value3);
    store<U32>(frame, 1376, value3);
    store<U32>(frame, 1380, (recordwriters1099((frame + 1288u))));
    if (load<U8>(frame, 1386)) goto done54;
    if (!(recordwriters1296((frame + 1288u)))) goto done54;
    value3 = load<U32>(frame, 1660);
    word0 = value3;
    if (!word0) goto done55;
    value9 = frame + 1416u;
    if (!load<U32>(frame, 1636)) goto done54;
repeat56:;
    if (value3) {
        value4 = value9 + 28u;
        value5 = value9 + 8u;
        value3 = value5;
        word0 = value3;
        do {
            value7 = load<U32>(value3, 116);
            word0 = value3;
            value3 = load<U32>(value3, 156);
            store<U32>(word0, 116, (value3 ? value3 : value5));
            store<U32>((value3 ? (value3 + 20u) : value4), 0u, value7);
        } while (value3);
    }
    value9 = load<U32>(value9, 220);
    if (value9) {
        value3 = load<U32>(value9, 244);
        goto repeat56;
    }
    value3 = frame + 1416u;
    do {
        if (load<U32>(value3, 244)) {
            store<U8>(value3, 254, 0u);
            store<U32>(value3, 240, 4294967295u);
        }
        value3 = load<U32>(value3, 220);
    } while (value3);
    store<U8>(frame, 1410, 3u);
    value9 = 0u;
repeat62:;
    value8 = 0u;
    do {
        value7 = frame + 1416u;
        do {
            if (load<U8>(value7, 252)) goto done67;
            if (load<U32>(value7, 244)) {
                value5 = value7 + 8u;
                value4 = 1u;
                do {
                    value3 = value5;
                    word0 = load<U32>(value3, 192);
                    if (word0 != load<U32>(value3, 188)) {
                        do {
                            value4 = load<U32>(value3, 64);
                            if (!(!load<U8>(value3, 88))) goto branch72;
                            if (load<U32>(value3, 68) != 2147483649u) goto done64;
                            if ((browserhooks688(value3, (frame + 1416u)))) goto done64;
                        branch72:;
                            value3 = value4;
                            word0 = value3;
                        } while (load<F64>(word0, 0) != 1.0);
                        value4 = 0u;
                    }
                    value5 = load<U32>(value5, 156);
                } while (value5);
                if (!(value4 & 1u)) goto done67;
            }
            store<U8>(value7, 252, 1u);
        done67:;
            value7 = load<U32>(value7, 220);
        } while (value7);
        ++value8;
        word0 = value8;
    } while (word0 != 10u);
    if (!((value9 & 1u))) {
        store<U8>(value6, 4, value16);
        goto done55;
    done64:;
        word0 = !(U32(load<U8>(frame, 1404)) & 1u);
        word1 = load<U32>(value3, 32);
        value3 = load<U32>(word1, 152);
        word1 = value3;
        if (!U32(word0 ^ U32(load<U32>(word1, 240) != 0u))) {
            store<U8>(value3, 254, 1u);
            value9 = 1u;
        }
        value4 = value3 + 8u;
        do {
            value3 = value4;
            do {
                if (!load<U8>(value3, 88)) {
                    store<U8>(value3, 88, 1u);
                    store<U32>(value4, 192, (load<U32>(value4, 192) + 1u));
                }
                value3 = load<U32>(value3, 64);
                word0 = value3;
            } while (load<F64>(word0, 0) != 1.0);
            value4 = load<U32>(value4, 156);
        } while (value4);
        store<U32>(frame, 1404, 0u);
        goto repeat62;
    }
    store<U8>(frame, 838, 0u);
    store<U32>(frame, 808, value23);
    store<U32>(frame, 732, value24);
    store<U16>(frame, 836, 0u);
    store<U32>(frame, 832, 4294967295u);
    store<U8>(frame, 821, 0u);
    store<U64>(frame, 812, 137438953472ull);
    store<U64>(frame, 736, 274877906944ull);
    store<U64>(frame, 692, 274877906944ull);
    store<U64>(frame, 824, 4ull);
    store<U64>(frame, 1264, 4294967296ull);
    store<U64>(frame, 1256, 1ull);
    store<U64>(frame, 1248, 0ull);
    store<U16>(frame, 1245, 0u);
    store<U32>(frame, 1224, 32u);
    store<U32>(frame, 1216, value20);
    store<U32>(frame, 1148, 64u);
    store<U32>(frame, 1140, value21);
    store<U32>(frame, 1104, 64u);
    store<U32>(frame, 1096, value22);
    store<U8>(frame, 820, value16);
    store<U32>(frame, 688, (frame + 432u));
    store<U8>(frame, 1244, 0u);
    store<U64>(frame, 1236, 18446744069414584320ull);
    store<U16>(frame, 1228, 0u);
    store<U32>(frame, 1220, 0u);
    store<U32>(frame, 1144, 0u);
    store<U32>(frame, 1100, 0u);
    store<U32>(frame, 1232, 4u);
    store<U64>(frame, 1276, 0ull);
    store<U32>(frame, 1272, 0u);
    value4 = frame + 1416u;
    do {
        if (!load<U32>(value4, 244)) goto done78;
        if (load<U8>(value4, 254)) {
            value3 = load<U32>(value4, 216);
            do {
                word0 = recordwriters741(value3, (value3 + 96u), value3, (frame + 432u));
                value3 = load<U32>(value3, 160);
            } while (value3);
            goto done79;
        }
        if (!load<U32>(value4, 244)) goto done78;
        value3 = value4 + 8u;
        do {
            word0 = recordwriters741(value3, value3, (value3 + 96u), (frame + 432u));
            value3 = load<U32>(value3, 156);
        } while (value3);
    done79:;
        value3 = frame + 432u;
        browserhooks859(value3);
        browserhooks1295(value3);
    done78:;
        value4 = load<U32>(value4, 220);
    } while (value4);
    owners471((frame + 424u), (frame + 432u), 0u);
    store<U8>(frame, 836, 0u);
    store<U32>(frame, 832, 4294967295u);
    store<U16>(frame, 820, 0u);
    store<U32>(frame, 812, 0u);
    store<U32>(frame, 736, 0u);
    store<U32>(frame, 692, 0u);
    store<U64>(frame, 824, 4ull);
    value4 = load<U32>(frame, 424);
    store<U32>(frame, 424, 0u);
    value3 = load<U32>(value6, 0);
    store<U32>(value6, 0, value4);
    if (!value3) {
        store<U16>(value6, 4, U32(load<U16>(frame, 428)));
        goto done83;
    }
    value4 = load<U32>(value3, 0);
    store<U32>(value3, 0, (value4 - 1u));
    if (value4 == 1u) {
        indirect371((value3 + 4u));
        freeblock(value3);
    }
    value3 = load<U32>(frame, 424);
    store<U16>(value6, 4, U32(load<U16>(frame, 428)));
    if (!value3) goto done83;
    value4 = load<U32>(value3, 0);
    store<U32>(value3, 0, (value4 - 1u));
    if (value4 != 1u) goto done83;
    indirect371((value3 + 4u));
    freeblock(value3);
done83:;
    if (!(U32(load<U8>(frame, 1268)) & 1u)) goto done86;
    value3 = load<U32>(frame, 1260);
    word0 = value3;
    if (!word0) goto done86;
    freeblock(value3);
done86:;
    value4 = load<U32>(frame, 1252);
    if (value4) {
        value3 = load<U32>(frame, 1248);
        value4 = value3 + (value4 * 408u);
        do {
            if (!(U32(load<U8>(value3, 384)) & 1u)) goto done89;
            value5 = load<U32>(value3, 376);
            word0 = value5;
            if (!word0) goto done89;
            freeblock(value5);
        done89:;
            if (!(U32(load<U8>(value3, 308)) & 1u)) goto done90;
            value5 = load<U32>(value3, 300);
            word0 = value5;
            if (!word0) goto done90;
            freeblock(value5);
        done90:;
            if (!(U32(load<U8>(value3, 264)) & 1u)) goto done91;
            value5 = load<U32>(value3, 256);
            word0 = value5;
            if (!word0) goto done91;
            freeblock(value5);
        done91:;
            value3 = value3 + 408u;
            word0 = value3;
        } while (word0 < value4);
    }
    if (!(U32(load<U8>(frame, 1256)) & 1u)) goto done92;
    value3 = load<U32>(frame, 1248);
    word0 = value3;
    if (!word0) goto done92;
    freeblock(value3);
done92:;
    if (!(U32(load<U8>(frame, 1224)) & 1u)) goto done93;
    value3 = load<U32>(frame, 1216);
    word0 = value3;
    if (!word0) goto done93;
    freeblock(value3);
done93:;
    if (!(U32(load<U8>(frame, 1148)) & 1u)) goto done94;
    value3 = load<U32>(frame, 1140);
    word0 = value3;
    if (!word0) goto done94;
    freeblock(value3);
done94:;
    if (!(U32(load<U8>(frame, 1104)) & 1u)) goto done95;
    value3 = load<U32>(frame, 1096);
    word0 = value3;
    if (!word0) goto done95;
    freeblock(value3);
done95:;
    if (!(U32(load<U8>(frame, 816)) & 1u)) goto done96;
    value3 = load<U32>(frame, 808);
    word0 = value3;
    if (!word0) goto done96;
    freeblock(value3);
done96:;
    if (!(U32(load<U8>(frame, 740)) & 1u)) goto done97;
    value3 = load<U32>(frame, 732);
    word0 = value3;
    if (!word0) goto done97;
    freeblock(value3);
done97:;
    if (!(U32(load<U8>(frame, 696)) & 1u)) goto done55;
    value3 = load<U32>(frame, 688);
    word0 = value3;
    if (!word0) goto done55;
    freeblock(value3);
done55:;
    value7 = 1u;
done54:;
    value3 = load<U32>(frame, 1332);
    if (value3) {
        freeblock(value3);
    }
    value3 = load<U32>(frame, 1316);
    if (value3) {
        freeblock(value3);
    }
    value3 = load<U32>(frame, 1300);
    if (value3) {
        freeblock(value3);
    }
    value3 = load<U32>(frame, 5776);
    if (value3) {
        do {
            value4 = U32(load<U8>((value3 - 1u), 0u));
            word1 = load<U32>((value3 - 5u), 0u);
            value5 = reinterpret_cast<U32(*)(U32)>(word1)(value3);
            value3 = value5 - value4;
        } while (value5);
    }
    if (!value7) goto done4;
done37:;
    if (S32(load<U32>(arg2, 4)) <= S32(value10)) goto done5;
    word1 = load<U32>(arg2, 0) + value15;
    word0 = browserhooks937((frame + 16u), word1, 0u);
branch36:;
    if (!load<U8>(frame, 8)) goto done103;
    value3 = load<U32>(frame, 0);
    word0 = value3;
    if (!word0) goto done103;
    value4 = load<U32>(value3, 0);
    store<U32>(value3, 0, (value4 - 1u));
    if (value4 != 1u) goto done103;
    indirect371((value3 + 4u));
    freeblock(value3);
done103:;
    ++value10;
    word0 = value10;
    if (word0 != value14) goto repeat28;
done7:;
    value4 = load<U32>(arg2, 4);
    if (value4) {
        value3 = load<U32>(arg2, 0);
        value5 = value3 + (value4 << 3);
        do {
            value4 = load<U32>(value3, 0);
            if (!value4) goto done106;
            value7 = load<U32>(value4, 0);
            store<U32>(value4, 0, (value7 - 1u));
            if (value7 != 1u) goto done106;
            indirect371((value4 + 4u));
            freeblock(value4);
        done106:;
            value3 = value3 + 8u;
            word0 = value3;
        } while (word0 < value5);
    }
    store<U32>(arg2, 4, 0u);
    value3 = load<U32>(arg2, 12);
    value4 = load<U32>(arg2, 16);
    if (value4) {
        freeblock(value4);
    }
    store<U32>(arg2, 24, 0u);
    store<U64>(arg2, 16, 0ull);
    store<U32>(arg2, 12, value3);
    arg2 = frame + 1680u;
    owners471(arg2, (frame + 16u), 0u);
    store<U32>(frame, 396, 0u);
    store<U32>(frame, 320, 0u);
    store<U8>(frame, 420, 0u);
    store<U32>(frame, 416, 4294967295u);
    store<U16>(frame, 404, 0u);
    store<U32>(frame, 276, 0u);
    store<U64>(frame, 408, 4ull);
    indirect1105((frame + 432u), arg2);
    arg2 = load<U32>(frame, 1680);
    if (!arg2) goto done3;
    value3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value3 - 1u));
    if (value3 != 1u) goto done3;
    indirect371((arg2 + 4u));
    freeblock(arg2);
    goto done3;
done6:;
    if (S32(load<U32>(arg2, 4)) <= 0) goto done5;
    value4 = load<U32>(arg2, 0);
    value3 = load<U32>(value4, 0);
    if (value3) {
        store<U32>(value3, 0, (load<U32>(value3, 0) + 1u));
    }
    store<U32>(frame, 16, value3);
    store<U16>(frame, 20, U32(load<U16>(value4, 4)));
    if (S32(value14) < 2) goto done109;
    value8 = 1u;
repeat110:;
    if (S32(load<U32>(arg2, 4)) <= S32(value8)) goto done5;
    if (S32(load<U32>(arg2, 24)) <= S32(value8)) goto done5;
    word2 = load<U32>(arg2, 0) + (value8 << 3);
    word3 = load<U32>(arg2, 16) + (value8 << 2);
    indirect1122((frame + 1680u), (frame + 16u), word2, load<U32>(word3, 0));
    value5 = load<U8>(frame, 1688);
    if (value5) {
        value4 = load<U32>(frame, 1680);
        if (value4) {
            store<U32>(value4, 0, (load<U32>(value4, 0) + 1u));
        }
        value3 = load<U32>(frame, 16);
        store<U32>(frame, 16, value4);
        if (!value3) goto done114;
        value4 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value4 - 1u));
        if (value4 != 1u) goto done114;
        indirect371((value3 + 4u));
        freeblock(value3);
    done114:;
        store<U16>(frame, 20, U32(load<U16>(frame, 1684)));
        goto done111;
    }
    value4 = load<U32>(arg2, 4);
    if (value4) {
        value3 = load<U32>(arg2, 0);
        value7 = value3 + (value4 << 3);
        do {
            value4 = load<U32>(value3, 0);
            if (!value4) goto done117;
            value6 = load<U32>(value4, 0);
            store<U32>(value4, 0, (value6 - 1u));
            if (value6 != 1u) goto done117;
            indirect371((value4 + 4u));
            freeblock(value4);
        done117:;
            value3 = value3 + 8u;
            word0 = value3;
        } while (word0 < value7);
    }
    store<U32>(arg2, 4, 0u);
    value3 = load<U32>(arg2, 12);
    value4 = load<U32>(arg2, 16);
    if (value4) {
        freeblock(value4);
    }
    store<U32>(arg2, 24, 0u);
    store<U64>(arg2, 16, 0ull);
    store<U32>(arg2, 12, value3);
    store<U8>(frame, 440, 0u);
    store<U8>(frame, 432, 0u);
done111:;
    if (!load<U8>(frame, 1688)) goto done119;
    value3 = load<U32>(frame, 1680);
    word0 = value3;
    if (!word0) goto done119;
    value4 = load<U32>(value3, 0);
    store<U32>(value3, 0, (value4 - 1u));
    if (value4 != 1u) goto done119;
    indirect371((value3 + 4u));
    freeblock(value3);
done119:;
    if (value5) {
        ++value8;
        word0 = value8;
        if (word0 == value14) goto done109;
        goto repeat110;
    }
    arg2 = load<U32>(frame, 16);
    if (!arg2) goto done2;
    value3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value3 - 1u));
    if (value3 != 1u) goto done2;
    indirect371((arg2 + 4u));
    freeblock(arg2);
    goto done2;
done109:;
    value4 = load<U32>(arg2, 4);
    if (value4) {
        value3 = load<U32>(arg2, 0);
        value5 = value3 + (value4 << 3);
        do {
            value4 = load<U32>(value3, 0);
            if (!value4) goto done123;
            value7 = load<U32>(value4, 0);
            store<U32>(value4, 0, (value7 - 1u));
            if (value7 != 1u) goto done123;
            indirect371((value4 + 4u));
            freeblock(value4);
        done123:;
            value3 = value3 + 8u;
            word0 = value3;
        } while (word0 < value5);
    }
    store<U32>(arg2, 4, 0u);
    value3 = load<U32>(arg2, 12);
    value4 = load<U32>(arg2, 16);
    if (value4) {
        freeblock(value4);
    }
    store<U32>(arg2, 24, 0u);
    store<U64>(arg2, 16, 0ull);
    store<U32>(arg2, 12, value3);
    store<U8>(frame, 440, 1u);
    store<U32>(frame, 432, load<U32>(frame, 16));
    store<U32>(frame, 16, 0u);
    store<U16>(frame, 436, U32(load<U16>(frame, 20)));
    goto done2;
done5:;
    __builtin_trap();
done4:;
    store<U8>(frame, 440, 0u);
    store<U8>(frame, 432, 0u);
    if (!load<U8>(frame, 8)) goto done3;
    arg2 = load<U32>(frame, 0);
    if (!arg2) goto done3;
    value3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value3 - 1u));
    if (value3 != 1u) goto done3;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done3:;
    if (!(U32(load<U8>(frame, 400)) & 1u)) goto done125;
    arg2 = load<U32>(frame, 392);
    if (!arg2) goto done125;
    freeblock(arg2);
done125:;
    if (!(U32(load<U8>(frame, 324)) & 1u)) goto done126;
    arg2 = load<U32>(frame, 316);
    if (!arg2) goto done126;
    freeblock(arg2);
done126:;
    if (!(U32(load<U8>(frame, 280)) & 1u)) goto done2;
    arg2 = load<U32>(frame, 272);
    if (!arg2) goto done2;
    freeblock(arg2);
done2:;
    if (load<U8>(frame, 440)) {
        store<U8>((frame + 2086u), 0u, 0u);
        value7 = frame + 2056u;
        store<U32>(value7, 0, (frame + 1992u));
        value6 = frame + 1980u;
        store<U32>(value6, 0, (frame + 1948u));
        store<U64>((frame + 2060u), 0u, 137438953472ull);
        store<U64>((frame + 1984u), 0u, 274877906944ull);
        store<U8>((frame + 2104u), 0u, 0u);
        value3 = frame + 2096u;
        store<U8>(value3, 0, 0u);
        store<U16>(frame, 2084, 0u);
        store<U32>(frame, 2080, 4294967295u);
        store<U16>(frame, 2068, 0u);
        store<U64>(frame, 1940, 274877906944ull);
        store<U8>(frame, 2100, 0u);
        store<U8>(frame, 2088, 0u);
        store<U64>(frame, 2072, 4ull);
        arg2 = frame + 1680u;
        store<U32>(frame, 1936, arg2);
        value4 = frame + 2068u;
        value8 = frame + 1936u;
        value5 = recordwriters731(arg2, (frame + 432u));
        arg2 = load<U32>(frame, 432);
        if (load<U8>(value3, 0)) {
            if (arg2) {
                store<U32>(arg2, 0, (load<U32>(arg2, 0) + 1u));
            }
            value3 = load<U32>(frame, 2088);
            store<U32>(frame, 2088, arg2);
            if (!value3) goto done132;
            arg2 = load<U32>(value3, 0);
            store<U32>(value3, 0, (arg2 - 1u));
            if (arg2 != 1u) goto done132;
            indirect371((value3 + 4u));
            freeblock(value3);
        done132:;
            store<U16>(value5, 412, U32(load<U16>(frame, 436)));
            goto done129;
        }
        if (arg2) {
            store<U32>(arg2, 0, (load<U32>(arg2, 0) + 1u));
        }
        store<U32>(frame, 2088, arg2);
        store<U16>(value5, 412, U32(load<U16>(frame, 436)));
        store<U8>(frame, 2096, 1u);
    done129:;
        store<U64>(arg1, 260, 274877906944ull);
        store<U32>(arg1, 256, arg1);
        word0 = browserhooks502((arg1 + 256u), value8);
        store<U64>(arg1, 304, 274877906944ull);
        arg2 = arg1 + 300u;
        store<U32>(arg2, 0, (arg1 + 268u));
        word0 = browserhooks501(arg2, value6);
        store<U64>(arg1, 380, 137438953472ull);
        arg2 = arg1 + 376u;
        store<U32>(arg2, 0, (arg1 + 312u));
        word0 = browserhooks500(arg2, value7);
        store<U32>(arg1, 403, load<U32>(value4, 15));
        store<U64>(arg1, 396, load<U64>(value4, 8));
        store<U64>(arg1, 388, load<U64>(value4, 0));
        store<U8>(arg1, 416, 0u);
        store<U8>(arg1, 408, 0u);
        arg2 = load<U8>(frame, 2096);
        if (arg2) {
            value3 = load<U32>(frame, 2088);
            store<U32>(frame, 2088, 0u);
            store<U32>(arg1, 408, value3);
            value3 = U32(load<U16>(value5, 412));
            store<U8>(arg1, 416, 1u);
            store<U16>(arg1, 412, value3);
        }
        store<U8>(arg1, 420, 0u);
        store<U8>(arg1, 424, 0u);
        if (load<U8>(frame, 2104)) {
            store<U32>(arg1, 420, load<U32>(frame, 2100));
            store<U32>(frame, 2100, 4294967295u);
            store<U8>(arg1, 424, 1u);
        }
        store<U8>(arg1, 428, 1u);
        if (!arg2) goto done136;
        arg1 = load<U32>(frame, 2088);
        if (!arg1) goto done136;
        arg2 = load<U32>(arg1, 0);
        store<U32>(arg1, 0, (arg2 - 1u));
        if (arg2 != 1u) goto done136;
        indirect371((arg1 + 4u));
        freeblock(arg1);
    done136:;
        if (!(U32(load<U8>(frame, 2064)) & 1u)) goto done137;
        arg1 = load<U32>(frame, 2056);
        if (!arg1) goto done137;
        freeblock(arg1);
    done137:;
        if (!(U32(load<U8>(frame, 1988)) & 1u)) goto done138;
        arg1 = load<U32>(frame, 1980);
        if (!arg1) goto done138;
        freeblock(arg1);
    done138:;
        if (!(U32(load<U8>(frame, 1944)) & 1u)) goto done139;
        arg1 = load<U32>(frame, 1936);
        if (!arg1) goto done139;
        freeblock(arg1);
    done139:;
        if (!load<U8>(frame, 440)) goto done127;
        arg1 = load<U32>(frame, 432);
        if (!arg1) goto done127;
        arg2 = load<U32>(arg1, 0);
        store<U32>(arg1, 0, (arg2 - 1u));
        if (arg2 != 1u) goto done127;
        indirect371((arg1 + 4u));
        freeblock(arg1);
        goto done127;
    }
    store<U8>(arg1, 428, 0u);
    store<U8>(arg1, 0, 0u);
done127:;
    clientmem::popframe(frame, 5792);
}

// 原函式 1307
void indirect1307(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7) {
    U32 value7 = 0, word0, word1, word2, word3, word4;
    U32 word5, word6;
    value7 = U32(S32(arg2) >> (8 & 31));
    word0 = arg1;
    word1 = arg3;
    word2 = arg4;
    if (arg2 & 1u) {
        word3 = value7 + load<U32>(arg5, 0);
        word3 = load<U32>(word3, 0);
        goto done2;
    }
    word3 = value7;
done2:;
    word3 = word3 + arg5;
    word4 = (arg2 & 2u) ? arg6 : 2u;
    word5 = arg7;
    word6 = load<U32>(arg1, 0);
    word6 = load<U32>(word6, 20);
    reinterpret_cast<void(*)(U32, U32, U32, U32, U32, U32)>(word6)(word0, word1, word2, word3, word4, word5);
}

// 原函式 1320
void indirect1320(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 frame = 0, word0, word1, word2, word4;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 8, arg2);
    store<U32>(arg2, 4, (load<U32>(arg2, 4) + 1u));
    word0 = load<U32>(frame, 8);
    arg2 = values631(word0);
    word4 = load<U32>(arg2, 0);
    word4 = load<U32>(word4, 48);
    word0 = reinterpret_cast<U32(*)(U32, U32, U32, U32)>(word4)(arg2, 4601936u, 4601968u, arg3);
    word1 = load<U32>(frame, 8);
    arg2 = values920(word1);
    word2 = load<U32>(arg2, 0);
    word2 = load<U32>(word2, 12);
    store<U32>(arg4, 0, reinterpret_cast<U32(*)(U32)>(word2)(arg2));
    word2 = load<U32>(arg2, 0);
    word2 = load<U32>(word2, 16);
    store<U32>(arg5, 0, reinterpret_cast<U32(*)(U32)>(word2)(arg2));
    word0 = arg1;
    word1 = arg2;
    word2 = load<U32>(arg2, 0);
    word2 = load<U32>(word2, 20);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    arg1 = load<U32>(frame, 8);
    arg2 = load<U32>(arg1, 4) - 1u;
    store<U32>(arg1, 4, arg2);
    if (arg2 == 4294967295u) {
        word0 = arg1;
        word1 = load<U32>(arg1, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    clientmem::popframe(frame, 16);
}

// 原函式 1323
void indirect1323(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 frame = 0, word0, word1, word2, word4;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 8, arg2);
    store<U32>(arg2, 4, (load<U32>(arg2, 4) + 1u));
    word0 = load<U32>(frame, 8);
    arg2 = values618(word0);
    word4 = load<U32>(arg2, 0);
    word4 = load<U32>(word4, 32);
    word0 = reinterpret_cast<U32(*)(U32, U32, U32, U32)>(word4)(arg2, 4601936u, 4601968u, arg3);
    word1 = load<U32>(frame, 8);
    arg2 = values922(word1);
    word2 = load<U32>(arg2, 0);
    word2 = load<U32>(word2, 12);
    store<U8>(arg4, 0, reinterpret_cast<U32(*)(U32)>(word2)(arg2));
    word2 = load<U32>(arg2, 0);
    word2 = load<U32>(word2, 16);
    store<U8>(arg5, 0, reinterpret_cast<U32(*)(U32)>(word2)(arg2));
    word0 = arg1;
    word1 = arg2;
    word2 = load<U32>(arg2, 0);
    word2 = load<U32>(word2, 20);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    arg1 = load<U32>(frame, 8);
    arg2 = load<U32>(arg1, 4) - 1u;
    store<U32>(arg1, 4, arg2);
    if (arg2 == 4294967295u) {
        word0 = arg1;
        word1 = load<U32>(arg1, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    clientmem::popframe(frame, 16);
}

// 原函式 1329
U32 indirect1329(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1, word2, word3;
    store<U32>(input, 0, 4598468u);
    value1 = load<U32>(input, 40);
repeat2:;
    if (value1) {
        word0 = 0u;
        word1 = input;
        --value1;
        value2 = value1 << 2;
        word2 = value2 + load<U32>(input, 36);
        word2 = load<U32>(word2, 0);
        word3 = load<U32>(input, 32) + value2;
        word3 = load<U32>(word3, 0);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        goto repeat2;
    }
    value1 = load<U32>(input, 28);
    value2 = load<U32>(value1, 4) - 1u;
    store<U32>(value1, 4, value2);
    if (value2 == 4294967295u) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    freeblock(load<U32>(input, 32));
    freeblock(load<U32>(input, 36));
    freeblock(load<U32>(input, 48));
    freeblock(load<U32>(input, 60));
    return input;
}

// 原函式 1334
U32 indirect1334(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1, word3;
    value1 = load<U32>(input, 72);
    store<U32>(input, 72, ((value1 - 1u) | value1));
    word0 = load<U32>(input, 20);
    if (word0 != load<U32>(input, 28)) {
        word3 = load<U32>(input, 36);
        word0 = reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(input, 0u, 0u);
    }
    store<U32>(input, 28, 0u);
    store<U64>(input, 16, 0ull);
    value1 = load<U32>(input, 0);
    if (value1 & 4u) {
        store<U32>(input, 0, (value1 | 32u));
        return 4294967295u;
    }
    word1 = load<U32>(input, 44);
    value2 = word1 + load<U32>(input, 48);
    store<U32>(input, 8, value2);
    store<U32>(input, 4, value2);
    return U32(S32((value1 << 27)) >> (31 & 31));
}

// 原函式 1336
U32 indirect1336(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, word0, word1, word4;
    U32 word5;
    value4 = stackptr + 4294967232u;
    stackptr = value4;
    value3 = load<U32>(arg1, 1076);
    if (!value3) {
        sdlerror(399542u, 0u);
        goto done3;
    }
    if (!load<U32>(value3, 92)) {
        word0 = 0u;
        if (!(arg2 | arg3)) goto done2;
        sdlerror(399542u, 0u);
        goto done3;
    }
    value5 = load<U32>(value3, 124);
    if (value5) {
        word0 = load<U32>(value3, 40);
        word0 = reinterpret_cast<U32(*)(U32)>(value5)(word0);
    }
    if (arg3) {
        if (arg2) goto done7;
        if (load<U32>(arg1, 792)) goto done7;
    }
    arg1 = load<U32>(arg1, 1076);
    word0 = load<U32>(arg1, 8);
    word4 = load<U32>(arg1, 92);
    word0 = reinterpret_cast<U32(*)(U32, U32, U32, U32)>(word4)(word0, 0u, 0u, 0u);
    word0 = 0u;
    goto done2;
done7:;
    word0 = 0u;
    value5 = load<U32>(arg1, 1076);
    word1 = load<U32>(value5, 8);
    word5 = load<U32>(value5, 92);
    if (reinterpret_cast<U32(*)(U32, U32, U32, U32)>(word5)(word1, arg2, arg2, arg3)) goto done2;
    value3 = 4601969u;
    word0 = load<U32>(arg1, 1076);
    word0 = load<U32>(word0, 128);
    arg1 = reinterpret_cast<U32(*)()>(word0)();
    arg2 = arg1 - 12288u;
    if (arg2 <= 14u) {
        value3 = load<U32>(((arg2 << 2) + 4575748u), 0u);
    }
    word0 = value4;
    if (load<U8>(value3, 0)) {
        word1 = value3;
        goto done10;
    }
    store<U32>(value4, 16, arg1);
    arg1 = value4 + 32u;
    recordwriters473(arg1, 32u, 365050u, (value4 + 16u));
    word1 = arg1;
done10:;
    store<U32>(word0, 8, word1);
    store<U32>(value4, 4, 370425u);
    store<U32>(value4, 0, 370343u);
    sdlerror(425899u, value4);
done3:;
    word0 = 4294967295u;
done2:;
    value3 = word0;
    clientmem::popframe(value4, 64);
    return value3;
}

// 原函式 1337
U32 indirect1337(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, word0, word1, word2;
    U64 value6 = 0, wide0;
    frame = clientmem::pushframe(32);
    if ((arg3 & 4026531840u) == 268435456u) {
        value3 = (arg3 >> 8) & 255u;
        if (value3 <= 7u) goto done4;
        value3 = arg3 & 255u;
        goto done5;
    }
    value3 = 2u;
    if (arg3 == 844715353u) goto done5;
    if (arg3 == 1498831189u) goto done5;
    value3 = U32(U32(arg3 == 1431918169u) ? 2u : 1u);
done5:;
    wide0 = U64(S32(arg1)) * U64(value3);
    goto done3;
done4:;
    wide0 = sdiv<S64>(((U64(S32(arg1)) * U64(value3)) + 7ull), 8ull);
done3:;
    value6 = (wide0 + 3ull) & 18446744073709551612ull;
    if (value6 >= 2147483648ull) {
        value3 = 0u;
        sdlerror(363739u, 0u);
        goto done2;
    }
    word2 = clientstate::callochook::get();
    value3 = reinterpret_cast<U32(*)(U32, U32)>(word2)(1u, 60u);
    if (!value3) {
        sdlerror(363739u, 0u);
        value3 = 0u;
        goto done2;
    }
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    arg3 = indirect1769(arg3);
    store<U32>(value3, 4, arg3);
    if (!arg3) goto done9;
    store<U64>(value3, 36, 0ull);
    store<U32>(value3, 16, value6);
    store<U32>(value3, 12, arg2);
    store<U32>(value3, 8, arg1);
    store<U32>(value3, 48, arg2);
    store<U32>(value3, 44, arg1);
    arg2 = load<U32>(arg3, 0);
    if (U32((arg2 & 4026531840u) != 268435456u) ? arg2 : 0u) goto done10;
    if ((((arg2 >> 24) & 15u) - 1u) > 2u) goto done10;
    arg2 = load<U8>(arg3, 8);
    arg3 = 1u << (arg2 & 31);
    if (S32(arg3) <= 0) {
        store<U32>(frame, 0, 373139u);
        sdlerror(399335u, frame);
        goto done9;
    }
    word1 = clientstate::allocatehook::get();
    arg1 = reinterpret_cast<U32(*)(U32)>(word1)(16u);
    if (!arg1) {
        sdlerror(363739u, 0u);
        goto done9;
    }
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    value5 = 4u << (arg2 & 31);
    word1 = clientstate::allocatehook::get();
    arg2 = reinterpret_cast<U32(*)(U32)>(word1)(U32(U32(arg2 > 29u) ? 1u : value5));
    if (!arg2) {
        store<U32>(arg1, 4, 0u);
        word0 = arg1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
        goto done9;
    }
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    store<U64>(arg1, 8, 4294967297ull);
    store<U32>(arg1, 0, arg3);
    store<U32>(arg1, 4, arg2);
    word0 = fillmemory(arg2, 255u, value5);
    value5 = load<U32>(arg1, 0);
    if (value5 == 2u) {
        arg2 = load<U32>(arg1, 4);
        store<U16>(arg2, 4, 0u);
        store<U8>(arg2, 2, 255u);
        store<U16>(arg2, 0, 65535u);
        store<U8>(arg2, 6, 0u);
    }
    arg3 = load<U32>(value3, 4);
    if (!arg3) {
        store<U32>(frame, 16, 371925u);
        sdlerror(399335u, (frame + 16u));
        goto done15;
    }
    if (S32((1u << (U32(load<U8>(arg3, 8)) & 31))) < S32(value5)) {
        sdlerror(371806u, 0u);
        goto done15;
    }
    arg2 = load<U32>(arg3, 4);
    if (arg1 != arg2) {
        if (!arg2) goto done19;
        value5 = load<U32>(arg2, 12);
        store<U32>(arg2, 12, (value5 - 1u));
        if (S32(value5) > 1) goto done19;
        value5 = load<U32>(arg2, 4);
        if (value5) {
            word0 = value5;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
        }
        word0 = arg2;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    done19:;
        store<U32>(arg3, 4, arg1);
        store<U32>(arg1, 12, (load<U32>(arg1, 12) + 1u));
    }
    indirect1767(load<U32>(value3, 52));
done15:;
    arg2 = load<U32>(arg1, 12);
    store<U32>(arg1, 12, (arg2 - 1u));
    if (S32(arg2) <= 1) {
        arg2 = load<U32>(arg1, 4);
        if (arg2) {
            word0 = arg2;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
        }
        word0 = arg1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
    arg1 = load<U32>(value3, 8);
done10:;
    if (!arg1) goto done23;
    arg1 = load<U32>(value3, 12);
    if (!arg1) goto done23;
    value6 = U64(load<S32>(value3, 16)) * U64(S32(arg1));
    if (value6 >= 2147483648ull) {
        indirect715(value3);
        value3 = 0u;
        sdlerror(363739u, 0u);
        goto done2;
    }
    arg1 = U32(value6);
    arg3 = load<U32>(4611664u, 0);
    if (arg3 != 4294967295u) goto done25;
    if (load<U32>(4611668u, 0) != 4294967295u) goto done25;
    if (!load<U8>(6567916u, 0)) {
        store<U8>(6567916u, 0, 1u);
    }
    arg3 = 4u;
    store<U32>(4611664u, 0, 4u);
    store<U32>(4611668u, 0, 0u);
    store<U32>(frame, 28, 0u);
    if (!load<U32>(frame, 28)) goto done25;
    arg3 = 16u;
    store<U32>(4611664u, 0, 16u);
    store<U32>(4611668u, 0, 2u);
done25:;
    word2 = arg3 - urem(arg1, arg3);
    arg2 = ((arg3 + urem(word2, arg3)) + arg1) + 4u;
    if (arg1 <= arg2) {
        word1 = clientstate::allocatehook::get();
        arg1 = reinterpret_cast<U32(*)(U32)>(word1)((arg2 ? arg2 : 1u));
        if (arg1) goto done27;
    }
    store<U32>(value3, 20, 0u);
    indirect715(value3);
    sdlerror(363739u, 0u);
    value3 = 0u;
    goto done2;
done27:;
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    arg2 = arg1 + 4u;
    arg2 = arg2 + (arg3 - urem(arg2, arg3));
    store<U32>((arg2 - 4u), 0u, arg1);
    store<U32>(value3, 20, arg2);
    store<U32>(value3, 0, (load<U32>(value3, 0) | 8u));
    word2 = load<U32>(value3, 16);
    word2 = word2 * load<U32>(value3, 12);
    word0 = fillmemory(arg2, 0u, word2);
done23:;
    word2 = clientstate::callochook::get();
    arg3 = reinterpret_cast<U32(*)(U32, U32)>(word2)(1u, 88u);
    if (!arg3) {
        sdlerror(363739u, 0u);
        store<U32>(value3, 52, 0u);
        goto done9;
    }
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    store<U32>(arg3, 76, 4294967295u);
    store<U32>(value3, 52, arg3);
    word0 = load<U32>(value3, 4);
    if (!load<U32>(word0, 24)) goto done30;
    arg1 = load<U32>(arg3, 68);
    arg2 = (arg1 & 4294967055u) | 16u;
    store<U32>(arg3, 68, arg2);
    if (arg1 == arg2) goto done30;
    arg2 = load<U32>(arg3, 0);
    if (!arg2) goto done31;
    arg1 = load<U32>(arg2, 32);
    if (!arg1) goto done31;
    if (arg3 == load<U32>(arg1, 0)) {
        word0 = arg2 + 32u;
        goto done32;
    }
    do {
        arg2 = arg1;
        arg1 = load<U32>(arg2, 4);
        if (!arg1) goto done31;
    } while (load<U32>(arg1, 0) != arg3);
    word0 = arg2 + 4u;
done32:;
    store<U32>(word0, 0, load<U32>(arg1, 4));
    word0 = arg1;
    word1 = clientstate::freehook::get();
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    clientstate::allocations::set((clientstate::allocations::get() - 1u));
done31:;
    store<U32>(arg3, 0, 0u);
    store<U64>(arg3, 80, 0ull);
    arg1 = load<U32>((arg3 + 64u), 0u);
    if (arg1) {
        word0 = arg1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
    store<U32>(arg3, 64, 0u);
done30:;
    store<U32>(value3, 56, 1u);
    goto done2;
done9:;
    indirect715(value3);
    value3 = 0u;
done2:;
    clientmem::popframe(frame, 32);
    return value3;
}

// 原函式 1339
U32 indirect1339(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, word0, word1;
    U32 word3;
    word0 = arg2;
    value3 = load<U32>(arg3, 16);
    if (value3) {
        word1 = value3;
        goto done3;
    }
    if (recordwriters1450(arg3)) goto done2;
    word1 = load<U32>(arg3, 16);
done3:;
    value5 = load<U32>(arg3, 20);
    if (word0 > (word1 - value5)) {
        word3 = load<U32>(arg3, 36);
        return reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(arg3, arg1, arg2);
    }
    if (S32(load<U32>(arg3, 80)) < 0) {
        value3 = 0u;
        goto done5;
    }
    value4 = arg2;
    do {
        value3 = value4;
        if (!value3) {
            value3 = 0u;
            goto done5;
        }
        value4 = value3 - 1u;
        word1 = value4;
    } while (U32(load<U8>((arg1 + word1), 0u)) != 10u);
    word3 = load<U32>(arg3, 36);
    value4 = reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(arg3, arg1, value3);
    if (value4 < value3) goto done2;
    arg1 = arg1 + value3;
    arg2 = arg2 - value3;
    value5 = load<U32>(arg3, 20);
done5:;
    word0 = copymemory(value5, arg1, arg2);
    store<U32>(arg3, 20, (load<U32>(arg3, 20) + arg2));
    value4 = arg2 + value3;
done2:;
    return value4;
}

// 原函式 1342
void indirect1342(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    value1 = load<U32>(input, 48);
    if (value1 & 512u) {
        value4 = (value1 >> 20) & 1u;
        word2 = load<U32>(6567808u, 0);
        value3 = word2 ? 1u : ((value1 >> 8) & 1u);
    }
    value1 = load<U32>(6568176u, 0);
    value2 = load<U32>(value1, 384);
    if (value3 ? 1u : value4) {
        if (!value2) goto done5;
        if (input == value2) goto done5;
        store<U32>(value2, 48, (load<U32>(value2, 48) & 4293918463u));
        value5 = load<U32>(value1, 144);
        if (value5) {
            word0 = value1;
            word1 = value2;
            word2 = 0u;
            reinterpret_cast<void(*)(U32, U32, U32)>(value5)(word0, word1, word2);
            value1 = load<U32>(6568176u, 0);
        }
        value2 = load<U32>(value1, 148);
        if (!value2) goto done5;
        word0 = value1;
        word1 = load<U32>(value1, 384);
        word2 = 0u;
        reinterpret_cast<void(*)(U32, U32, U32)>(value2)(word0, word1, word2);
        value1 = load<U32>(6568176u, 0);
    done5:;
        store<U32>(value1, 384, input);
        goto done3;
    }
    if (input != value2) goto done3;
    store<U32>(value1, 384, 0u);
done3:;
    value2 = load<U32>(value1, 144);
    if (value2) {
        reinterpret_cast<void(*)(U32, U32, U32)>(value2)(value1, input, value3);
        value1 = load<U32>(6568176u, 0);
    }
    value2 = load<U32>(value1, 148);
    if (value2) {
        reinterpret_cast<void(*)(U32, U32, U32)>(value2)(value1, input, value4);
    }
}

// 原函式 1343
void indirect1343(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    U32 word0, word1, word2;
    F32 real4, real5;
    value8 = stackptr + 4294967232u;
    stackptr = value8;
    value6 = load<U32>(6567868u, 0);
    value13 = load<U32>(6567864u, 0);
    if (S32(value13) > 0) {
        do {
            value5 = value6 + (value4 << 3);
            word0 = value5;
            if (load<U32>(word0, 0) == arg2) goto done3;
            ++value4;
            word0 = value4;
        } while (word0 != value13);
    }
    value4 = (value13 << 3) + 8u;
    word2 = clientstate::reallochook::get();
    value4 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value6, ((value4 | value6) ? value4 : 1u));
    if (value6) goto done7;
    if (!value4) goto done7;
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    goto done6;
done7:;
    if (!value4) goto done2;
done6:;
    store<U32>(6567868u, 0, value4);
    value5 = load<U32>(6567864u, 0);
    store<U32>(6567864u, 0, (value5 + 1u));
    value5 = value4 + (value5 << 3);
    store<U32>(value5, 4, 0u);
    store<U32>(value5, 0, arg2);
done3:;
    value4 = load<U32>(value5, 4);
    if (!load<U32>(6567844u, 0)) goto done9;
    if (arg2 == 4294967295u) goto done9;
    if (arg4 != 1u) goto done9;
    store<U8>(6567900u, 0, U32(arg3 == 1u));
    if (!arg1) goto done8;
    real4 = F32(S32(load<U32>(6567772u, 0)));
    real4 = real4 / F32(S32(load<U32>(arg1, 24)));
    real5 = F32(S32(load<U32>(6567776u, 0)));
    indirect1014(18446744073709551615ull, 0ull, arg1, U32(arg3 == 1u), real4, (real5 / F32(S32(load<U32>(arg1, 28)))));
    goto done8;
done9:;
    if (arg2 != 4294967295u) goto done8;
    if (!load<U32>(6567840u, 0)) goto done2;
done8:;
    switch (arg3) {
        case 0: goto done12;
        case 1: goto done11;
        default: goto done2;
    }
done12:;
    value6 = 0u;
    value4 = value4 & U32(__builtin_rotateleft32(4294967294u, (arg4 - 1u)));
    value14 = 1026u;
    word0 = arg1 != 0u;
    goto done10;
done11:;
    value6 = 1u;
    value4 = value4 | (1u << ((arg4 - 1u) & 31));
    value14 = 1025u;
    word0 = 0u;
    if (!arg1) goto done10;
    word1 = load<U32>(6567772u, 0);
    word2 = load<U32>(6567776u, 0);
    word0 = indirect929(arg1, word1, word2, 1u);
    word0 = 1u;
done10:;
    value13 = word0;
    if (value4 == load<U32>(value5, 4)) goto done2;
    store<U32>(value5, 4, value4);
    if (S32(arg4) >= S32(load<U32>(6567872u, 0))) {
        value5 = 1u;
        value7 = load<U32>(6567876u, 0);
        value10 = arg4 + 1u;
        word2 = clientstate::reallochook::get();
        value4 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value7, (value10 << 4));
        if (value7) goto done16;
        if (!value4) goto done16;
        clientstate::allocations::set((clientstate::allocations::get() + 1u));
        goto done15;
    done16:;
        if (!value4) goto done13;
    done15:;
        value5 = 0u;
        store<U32>(6567876u, 0, value4);
        value4 = load<U32>(6567872u, 0);
        word0 = value4;
        if (S32(word0) > S32(arg4)) goto done17;
        value7 = arg4 - value4;
        value11 = (value7 + 1u) & 3u;
        if (value11) {
            do {
                value9 = load<U32>(6567876u, 0) + (value4 << 4);
                store<U64>(value9, 0, 0ull);
                store<U64>(value9, 8, 0ull);
                ++value4;
                ++value5;
                word0 = value5;
            } while (word0 != value11);
        }
        if (value7 < 3u) goto done17;
        do {
            value5 = value4 << 4;
            value7 = value5 + load<U32>(6567876u, 0);
            store<U64>(value7, 0, 0ull);
            store<U64>(value7, 8, 0ull);
            value7 = value5 + load<U32>(6567876u, 0);
            store<U64>(value7, 24, 0ull);
            store<U64>(value7, 16, 0ull);
            value5 = value5 + load<U32>(6567876u, 0);
            store<U64>(value5, 40, 0ull);
            store<U64>(value5, 32, 0ull);
            value5 = value4 + 3u;
            value7 = load<U32>(6567876u, 0) + (value5 << 4);
            store<U64>(value7, 0, 0ull);
            store<U64>(value7, 8, 0ull);
            value4 = value4 + 4u;
        } while (arg4 != value5);
    done17:;
        store<U32>(6567872u, 0, value10);
    }
    value4 = load<U32>(6567876u, 0);
    word0 = value4;
    if (!word0) {
        value5 = 1u;
        goto done13;
    }
    if (!value6) {
        value5 = U32(load<U8>((value4 + (arg4 << 4)), 12u));
        goto done13;
    }
    value6 = value4 + (arg4 << 4);
    value5 = value6;
    word0 = value5;
    value7 = recordwriters772();
    value10 = 0u;
    value11 = load<U32>(6567772u, 0);
    word0 = load<U32>(6567832u, 0);
    if (S32((word0 + (load<U32>(value6, 8) - value7))) <= 0) goto done25;
    value9 = load<U32>(6567836u, 0);
    word0 = value9;
    value12 = value11 - load<U32>(value5, 0);
    word1 = value12;
    value12 = S32(value12) >> (31 & 31);
    if (S32(word0) < S32(((word1 ^ value12) - value12))) goto done25;
    word0 = value9;
    value12 = load<U32>(6567776u, 0);
    value9 = value4 + (arg4 << 4);
    value15 = value12 - load<U32>(value9, 4);
    word1 = value15;
    value15 = S32(value15) >> (31 & 31);
    if (!(S32(word0) >= S32(((word1 ^ value15) - value15)))) {
    done25:;
        store<U8>(value6, 12, 0u);
        value9 = load<U32>(6567776u, 0);
        store<U32>(value6, 8, value7);
        store<U32>(value5, 0, value11);
        store<U32>(value6, 4, value9);
        goto done23;
    }
    value10 = U32(load<U8>(value9, 12));
    store<U32>(value6, 8, value7);
    store<U32>(value5, 0, value11);
    store<U32>(value9, 4, value12);
    value5 = 255u;
    if (value10 == 255u) goto done13;
done23:;
    value5 = value10 + 1u;
    store<U8>((value4 + (arg4 << 4)), 12u, value5);
done13:;
    value4 = 0u;
    value6 = load<U32>(6563520u, 0);
    if (value6) {
        if (((load<U32>(value6, 0) >> ((value14 & 3u) & 31)) & 1u)) goto done26;
    }
    store<U32>(value8, 8, value14);
    value6 = load<U32>(6567768u, 0);
    if (value6) {
        value4 = load<U32>(value6, 4);
    }
    store<U8>(value8, 25, arg3);
    store<U32>(value8, 20, arg2);
    store<U32>(value8, 16, value4);
    store<U8>(value8, 26, value5);
    store<U8>(value8, 24, arg4);
    store<U64>(value8, 28, load<U64>(6567772u, 0));
    word0 = pushevent((value8 + 8u));
done26:;
    if (!U32(U32(!value13) | U32(arg3 != 0u))) {
        word1 = load<U32>(6567772u, 0);
        word2 = load<U32>(6567776u, 0);
        word0 = indirect929(arg1, word1, word2, 1u);
    }
    if (!load<U32>(6567852u, 0)) goto done2;
    indirect1015();
done2:;
    clientmem::popframe(value8, 64);
}

// 原函式 1344
void indirect1344(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(16);
    value2 = load<U8>(arg2, 24);
    if (value2 != 255u) {
        word0 = arg1 + 8u;
        word1 = arg2 + 4u;
        word2 = load<U32>(((value2 << 2) + 4554180u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(arg2, 24, 255u);
    clientmem::popframe(arg1, 16);
}

// 原函式 1347
void indirect1347(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(16);
    value2 = load<U8>(arg2, 40);
    if (value2 != 255u) {
        word0 = arg1 + 8u;
        word1 = arg2 + 20u;
        word2 = load<U32>(((value2 << 2) + 4554180u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(arg2, 40, 255u);
    clientmem::popframe(arg1, 16);
}

// 原函式 1348
void indirect1348(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1, word3;
    if (!input) {
        sdlerror(370888u, 0u);
        return;
    }
    value1 = load<U32>(input, 136);
    store<U32>(input, 136, (value1 - 1u));
    if (S32(value1) > 1) goto done3;
    if (load<U8>(6564624u, 0)) goto done3;
    if (!load<U32>(input, 92)) goto done4;
    if (!load<U16>(input, 88)) {
        if (!load<U16>(input, 90)) goto done5;
    }
    word3 = load<U32>(input, 128);
    word3 = load<U32>(word3, 40);
    if (reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(input, 0u, 0u)) goto done4;
done5:;
    store<U64>(input, 88, 0ull);
done4:;
    if (!load<U32>(input, 100)) goto done7;
    if (!load<U16>(input, 96)) {
        if (!load<U16>(input, 98)) goto done8;
    }
    word3 = load<U32>(input, 128);
    word3 = load<U32>(word3, 44);
    if (reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(input, 0u, 0u)) goto done7;
done8:;
    store<U64>(input, 96, 0ull);
done7:;
    word0 = input;
    word1 = load<U32>(input, 128);
    word1 = load<U32>(word1, 68);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    store<U32>(input, 132, 0u);
    value1 = load<U32>(6564620u, 0);
    word0 = value1;
    if (!word0) goto done10;
    if (input != value1) {
        do {
            value3 = load<U32>(value1, 140);
            if (!value3) goto done10;
            value2 = value1;
            value1 = value3;
            word0 = value1;
        } while (word0 != input);
    }
    store<U32>((value2 ? (value2 + 140u) : 6564620u), 0u, load<U32>(input, 140));
done10:;
    value1 = load<U32>(input, 4);
    if (value1) {
        word0 = value1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
    value1 = load<U32>(input, 8);
    if (value1) {
        word0 = value1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
    value1 = load<U32>(input, 12);
    if (value1) {
        word0 = value1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
    value1 = load<U32>(input, 40);
    if (value1) {
        word0 = value1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
    value1 = load<U32>(input, 48);
    if (value1) {
        word0 = value1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
    value1 = load<U32>(input, 56);
    if (value1) {
        word0 = value1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
    value1 = load<U32>(input, 64);
    if (value1) {
        word0 = value1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
    value2 = load<U32>(input, 68);
    if (S32(value2) > 0) {
        value1 = 0u;
        do {
            word0 = load<U32>(input, 72) + (value1 << 3);
            value3 = load<U32>(word0, 4);
            if (value3) {
                word0 = value3;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
                value2 = load<U32>(input, 68);
            }
            ++value1;
            word0 = value1;
        } while (S32(word0) < S32(value2));
    }
    value1 = load<U32>(input, 72);
    if (value1) {
        word0 = value1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
    value1 = load<U32>(input, 84);
    if (value1) {
        word0 = value1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
    word0 = input;
    word1 = clientstate::freehook::get();
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    clientstate::allocations::set((clientstate::allocations::get() - 1u));
done3:;
}

// 原函式 1351
void indirect1351(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, word1, word4, word5;
    F64 value6 = 0, decimal2, decimal0;
    if (!arg4) goto done2;
    value5 = load<U32>(arg2, 0);
repeat3:;
    if (load<U8>(arg3, 145)) goto done4;
    if (load<U8>(arg3, 144)) goto done4;
    if (value4) {
        store<U64>(arg3, 8, load<U64>(value4, 40));
        store<U8>(arg3, 32, U32(load<U8>((value4 + 64u), 0u)));
        store<U64>(arg3, 24, load<U64>(value4, 56));
        store<U64>(arg3, 16, load<U64>(value4, 48));
        goto done5;
    }
    word1 = load<U32>(arg1, 0);
    decimal2 = load<F64>(arg3, 120);
    value4 = load<U32>(arg3, 0);
    word5 = load<U32>(value4, 0);
    word5 = load<U32>(word5, 12);
    indirect604((arg3 + 8u), word1, decimal2, reinterpret_cast<U32(*)(U32, U32)>(word5)(value4, 0u), value5);
done5:;
    if (!load<U8>(arg3, 32)) goto done7;
    value6 = load<F64>(arg3, 24);
    value4 = load<U32>(arg2, 1048);
    if (!value4) goto done8;
    do {
        decimal0 = load<F64>(value4, 120) - value6;
        if (!(!U32((decimal0 * (load<F64>(value4, 128) - value6)) <= 0.0))) goto branch10;
        value4 = load<U32>(value4, 80);
    } while (value4);
    goto done8;
branch10:;
    store<U8>(arg3, 32, 0u);
    store<U64>(arg3, 24, 13830554455654793216ull);
    store<U64>(arg3, 8, 9221120237041090560ull);
    store<U64>(arg3, 16, 9221120237041090560ull);
    goto done7;
done8:;
    indirect1821(arg2, arg3, value6);
done7:;
    word1 = load<U32>(arg1, 0);
    decimal2 = load<F64>(arg3, 128);
    value4 = load<U32>(arg3, 0);
    word5 = load<U32>(value4, 0);
    word5 = load<U32>(word5, 72);
    word4 = reinterpret_cast<U32(*)(U32)>(word5)(value4);
    word5 = load<U32>(value4, 0);
    word5 = load<U32>(word5, 12);
    indirect604((arg3 + 40u), word1, decimal2, reinterpret_cast<U32(*)(U32, U32)>(word5)(value4, word4), value5);
    if (!U32(load<U8>((arg3 + 64u), 0u))) goto done11;
    value6 = load<F64>(arg3, 56);
    value4 = load<U32>(arg2, 1048);
    if (!value4) goto done12;
    do {
        decimal0 = load<F64>(value4, 120) - value6;
        if (!(!U32((decimal0 * (load<F64>(value4, 128) - value6)) <= 0.0))) goto branch14;
        value4 = load<U32>(value4, 80);
    } while (value4);
    goto done12;
branch14:;
    store<U8>(arg3, 64, 0u);
    store<U64>(arg3, 56, 13830554455654793216ull);
    store<U64>(arg3, 40, 9221120237041090560ull);
    store<U64>(arg3, 48, 9221120237041090560ull);
    goto done11;
done12:;
    indirect1821(arg2, arg3, value6);
done11:;
    store<U8>(arg3, 145, 1u);
done4:;
    if (arg3 == arg4) goto done2;
    value4 = arg3;
    arg3 = load<U32>(value4, 80);
    goto repeat3;
done2:;
}

// 原函式 1373
U32 indirect1373(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, frame = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    U32 value20 = 0, value21 = 0, value22 = 0, word0, word1, word2;
    U32 word3, word4;
    F64 value23 = 0, value24 = 0, value25 = 0, value26 = 0, value27 = 0, value28 = 0;
    F64 value29 = 0, value30 = 0, value31 = 0, value32 = 0, value33 = 0, value34 = 0;
    F64 value35 = 0, value36 = 0, value37 = 0, value38 = 0, value39 = 0, decimal0;
    F64 decimal1, decimal2, decimal3, decimal4;
    F32 value40 = 0, value41 = 0, real1, real2, real3;
    U64 value42 = 0, value43 = 0, value44 = 0, value45 = 0;
    frame = clientmem::pushframe(544);
    value2 = U32(load<U8>(arg2, 160));
    if (!load<U8>(arg1, 160)) {
        if (!value2) {
            value23 = load<F64>(arg1, 184);
            value24 = load<F64>(arg2, 176);
            value26 = value23 * (-value24);
            decimal0 = value26;
            value25 = load<F64>(arg2, 184);
            value28 = load<F64>(arg1, 176);
            value30 = value25 * (-value28);
            decimal1 = value30;
            if (decimal0 != decimal1) {
                value6 = U32(value26 < value30);
                goto done2;
            }
            value6 = 1u;
            if ((value23 * value25) < 0.0) goto done2;
            if (!U32((value28 * value24) < 0.0)) goto done3;
            goto done2;
        }
        value23 = load<F64>(arg1, 64);
        value24 = load<F64>(arg1, 72);
        decimal2 = load<F64>(arg1, 80) - value23;
        decimal3 = load<F64>(arg1, 88) - value24;
        value6 = recordwriters1156(value23, value24, decimal2, decimal3, arg2, 0u);
        if (value6 == 4294967294u) goto done3;
        if (S32(value6) >= 0) goto done2;
        if (load<U8>(arg1, 226)) goto done3;
        decimal0 = load<F64>(arg2, 168);
        if (!U32(__builtin_fabs(decimal0) < 1.1920928955078125e-07)) goto done4;
        goto done3;
    }
    if (!value2) {
        value23 = load<F64>(arg2, 64);
        value24 = load<F64>(arg2, 72);
        decimal2 = load<F64>(arg2, 80) - value23;
        decimal3 = load<F64>(arg2, 88) - value24;
        value2 = recordwriters1156(value23, value24, decimal2, decimal3, arg1, 0u);
        if (value2 == 4294967294u) goto done3;
        if (S32(value2) >= 0) {
            value6 = U32(!value2);
            goto done2;
        }
        if (load<U8>(arg2, 226)) goto done3;
        decimal0 = load<F64>(arg1, 168);
        if (__builtin_fabs(decimal0) < 1.1920928955078125e-07) goto done3;
        goto done4;
    }
    value26 = load<F64>(arg1, 128);
    value25 = load<F64>(arg1, 152);
    value23 = value26 * value25;
    value40 = F32(value23);
    word0 = __builtin_fabsf(value40) <= 9.5367431640625e-07f;
    value28 = load<F64>(arg1, 136);
    value30 = load<F64>(arg1, 144);
    value24 = value28 * value30;
    value41 = F32(value24);
    real1 = value41;
    if (word0 & U32(__builtin_fabsf(real1) <= 9.5367431640625e-07f)) goto done11;
    value2 = __builtin_bit_cast(U32, value40);
    value3 = U32(S32(value2) < 0) ? (0u - (value2 & 2147483647u)) : value2;
    word0 = value3;
    value2 = __builtin_bit_cast(U32, value41);
    value2 = U32(S32(value2) < 0) ? (0u - (value2 & 2147483647u)) : value2;
    if (U32(S32(word0) < S32((value2 + 16u))) & U32(S32(value2) < S32((value3 + 16u)))) goto done11;
    decimal0 = value23 - value24;
    goto done10;
done11:;
    decimal0 = 0.0;
done10:;
    value33 = decimal0;
    value34 = load<F64>(arg2, 136);
    value23 = value26 * value34;
    value40 = F32(value23);
    word0 = __builtin_fabsf(value40) <= 9.5367431640625e-07f;
    value27 = load<F64>(arg2, 128);
    value24 = value28 * value27;
    value41 = F32(value24);
    real1 = value41;
    if (word0 & U32(__builtin_fabsf(real1) <= 9.5367431640625e-07f)) goto done13;
    value2 = __builtin_bit_cast(U32, value40);
    value3 = U32(S32(value2) < 0) ? (0u - (value2 & 2147483647u)) : value2;
    word0 = value3;
    value2 = __builtin_bit_cast(U32, value41);
    value2 = U32(S32(value2) < 0) ? (0u - (value2 & 2147483647u)) : value2;
    if (U32(S32(word0) < S32((value2 + 16u))) & U32(S32(value2) < S32((value3 + 16u)))) goto done13;
    decimal0 = value23 - value24;
    goto done12;
done13:;
    decimal0 = 0.0;
done12:;
    value23 = decimal0;
    value24 = value30 * value34;
    value40 = F32(value24);
    word0 = __builtin_fabsf(value40) <= 9.5367431640625e-07f;
    value29 = value25 * value27;
    value41 = F32(value29);
    real1 = value41;
    if (word0 & U32(__builtin_fabsf(real1) <= 9.5367431640625e-07f)) goto done15;
    value2 = __builtin_bit_cast(U32, value40);
    value3 = U32(S32(value2) < 0) ? (0u - (value2 & 2147483647u)) : value2;
    word0 = value3;
    value2 = __builtin_bit_cast(U32, value41);
    value2 = U32(S32(value2) < 0) ? (0u - (value2 & 2147483647u)) : value2;
    if (U32(S32(word0) < S32((value2 + 16u))) & U32(S32(value2) < S32((value3 + 16u)))) goto done15;
    decimal0 = value24 - value29;
    goto done14;
done15:;
    decimal0 = 0.0;
done14:;
    value24 = decimal0;
    if (value33 > 0.0) {
        word0 = U32(value24 < 0.0) & U32(value23 > 0.0);
        goto done16;
    }
    word0 = U32(value23 < 0.0) & U32(value24 > 0.0);
done16:;
    value3 = word0;
    value29 = load<F64>(arg2, 152);
    value26 = value26 * value29;
    value40 = F32(value26);
    word0 = __builtin_fabsf(value40) <= 9.5367431640625e-07f;
    decimal1 = value28;
    value28 = load<F64>(arg2, 144);
    value35 = decimal1 * value28;
    value41 = F32(value35);
    real1 = value41;
    if (word0 & U32(__builtin_fabsf(real1) <= 9.5367431640625e-07f)) goto done18;
    value2 = __builtin_bit_cast(U32, value40);
    value4 = U32(S32(value2) < 0) ? (0u - (value2 & 2147483647u)) : value2;
    word0 = value4;
    value2 = __builtin_bit_cast(U32, value41);
    value2 = U32(S32(value2) < 0) ? (0u - (value2 & 2147483647u)) : value2;
    if (U32(S32(word0) < S32((value2 + 16u))) & U32(S32(value2) < S32((value4 + 16u)))) goto done18;
    decimal0 = value26 - value35;
    goto done17;
done18:;
    decimal0 = 0.0;
done17:;
    value26 = decimal0;
    value30 = value30 * value29;
    value40 = F32(value30);
    word0 = __builtin_fabsf(value40) <= 9.5367431640625e-07f;
    value25 = value25 * value28;
    value41 = F32(value25);
    real1 = value41;
    if (word0 & U32(__builtin_fabsf(real1) <= 9.5367431640625e-07f)) goto done20;
    value2 = __builtin_bit_cast(U32, value40);
    value4 = U32(S32(value2) < 0) ? (0u - (value2 & 2147483647u)) : value2;
    word0 = value4;
    value2 = __builtin_bit_cast(U32, value41);
    value2 = U32(S32(value2) < 0) ? (0u - (value2 & 2147483647u)) : value2;
    if (U32(S32(word0) < S32((value2 + 16u))) & U32(S32(value2) < S32((value4 + 16u)))) goto done20;
    decimal0 = value30 - value25;
    goto done19;
done20:;
    decimal0 = 0.0;
done19:;
    value25 = decimal0;
    if (value33 > 0.0) {
        word0 = U32(value25 < 0.0) & U32(value26 > 0.0);
        goto done21;
    }
    word0 = U32(value26 < 0.0) & U32(value25 > 0.0);
done21:;
    value3 = word0 | value3;
    value30 = value27 * value29;
    value40 = F32(value30);
    word0 = __builtin_fabsf(value40) <= 9.5367431640625e-07f;
    value28 = value34 * value28;
    value41 = F32(value28);
    real1 = value41;
    if (word0 & U32(__builtin_fabsf(real1) <= 9.5367431640625e-07f)) goto done23;
    value2 = __builtin_bit_cast(U32, value40);
    value4 = U32(S32(value2) < 0) ? (0u - (value2 & 2147483647u)) : value2;
    word0 = value4;
    value2 = __builtin_bit_cast(U32, value41);
    value2 = U32(S32(value2) < 0) ? (0u - (value2 & 2147483647u)) : value2;
    if (U32(S32(word0) < S32((value2 + 16u))) & U32(S32(value2) < S32((value4 + 16u)))) goto done23;
    decimal0 = value30 - value28;
    goto done22;
done23:;
    decimal0 = 0.0;
done22:;
    value28 = decimal0;
    if (value3) goto done4;
    if (U32(value23 == 0.0) & U32(value25 == 0.0)) goto done4;
    if (U32(value24 == 0.0) & U32(value26 == 0.0)) goto done4;
    if (value28 > 0.0) {
        value6 = U32(U32(value23 < 0.0) & U32(value26 > 0.0));
        word0 = U32(value24 < 0.0) & U32(value25 > 0.0);
        goto done24;
    }
    value6 = U32(U32(value26 < 0.0) & U32(value23 > 0.0));
    word0 = U32(value25 < 0.0) & U32(value24 > 0.0);
done24:;
    value2 = word0;
    if (value6) goto done4;
    if (value2) goto done4;
    value6 = 0u;
    if (!U32(value24 >= 0.0)) goto done26;
    if (!U32(value23 >= 0.0)) goto done26;
    if (!U32(value26 >= 0.0)) goto done26;
    if (value25 >= 0.0) goto done2;
done26:;
    if (!U32(value24 <= 0.0)) goto done27;
    if (!U32(value23 <= 0.0)) goto done27;
    if (!U32(value26 <= 0.0)) goto done27;
    if (!U32(value25 <= 0.0)) goto done27;
    value6 = 1u;
    goto done2;
done27:;
    word0 = frame;
    value3 = load<U32>(arg1, 208);
    value2 = load<U32>(value3, 32);
    word1 = load<U32>(value2, 164);
    real2 = load<F32>(value2, 184);
    decimal3 = load<F64>(value3, 0);
    word4 = load<U32>(arg1, 212);
    decimal3 = (decimal3 + load<F64>(word4, 0)) * 0.5;
    word4 = (load<U32>(value2, 196) << 2) + 4560284u;
    word4 = load<U32>(word4, 0);
    reinterpret_cast<void(*)(U32, U32, F32, F64)>(word4)(word0, word1, real2, decimal3);
    value24 = load<F64>(arg1, 72);
    value26 = load<F64>(arg1, 64);
    value25 = load<F64>(frame, 0);
    value28 = load<F64>(frame, 8);
    word0 = frame;
    value3 = load<U32>(arg2, 208);
    value2 = load<U32>(value3, 32);
    word1 = load<U32>(value2, 164);
    real2 = load<F32>(value2, 184);
    decimal3 = load<F64>(value3, 0);
    word4 = load<U32>(arg2, 212);
    decimal3 = (decimal3 + load<F64>(word4, 0)) * 0.5;
    word4 = (load<U32>(value2, 196) << 2) + 4560284u;
    word4 = load<U32>(word4, 0);
    reinterpret_cast<void(*)(U32, U32, F32, F64)>(word4)(word0, word1, real2, decimal3);
    word0 = value23 > 0.0;
    decimal1 = 0.0;
    decimal3 = load<F64>(frame, 8);
    value26 = (value25 - value26) * (decimal3 - load<F64>(arg2, 72));
    decimal4 = load<F64>(frame, 0);
    value24 = (value28 - value24) * (decimal4 - load<F64>(arg2, 64));
    decimal2 = value26 - value24;
    value40 = F32(value24);
    value41 = F32(value26);
    real3 = value41;
    if (__builtin_fabsf(real3) <= 9.5367431640625e-07f) {
        word3 = 1u;
        if (__builtin_fabsf(value40) <= 9.5367431640625e-07f) goto done29;
    }
    value2 = __builtin_bit_cast(U32, value41);
    value3 = U32(S32(value2) < 0) ? (0u - (value2 & 2147483647u)) : value2;
    value2 = __builtin_bit_cast(U32, value40);
    value2 = U32(S32(value2) < 0) ? (0u - (value2 & 2147483647u)) : value2;
    word3 = U32(S32(value3) < S32((value2 + 16u))) & U32(S32(value2) < S32((value3 + 16u)));
done29:;
    value24 = word3 ? decimal1 : decimal2;
    decimal1 = value24;
    if (word0 & U32(decimal1 > 0.0)) goto done2;
    if (value23 < 0.0) {
        value6 = 1u;
        if (value24 < 0.0) goto done2;
    }
    word2 = recordwriters1870(arg1, arg2, value23);
    value6 = U32(word2 ? U32(value23 < 0.0) : U32(value24 < 0.0));
    goto done2;
done4:;
    value7 = load<U32>(arg1, 208);
    word0 = load<U32>(value7, 32);
    value3 = load<U32>(word0, 196);
    word0 = load<U32>(arg2, 208);
    word0 = load<U32>(word0, 32);
    value8 = load<U32>(word0, 196);
    value11 = arg1 + 64u;
    value2 = value11;
    value42 = load<U64>(value2, 8);
    store<U64>(frame, 8, value42);
    value43 = load<U64>(value11, 0);
    store<U64>(frame, 0, value43);
    value15 = arg2 + 64u;
    value16 = value8 - U32(S32((value8 + 1u)) >> (2 & 31));
    value4 = value15 + (value16 << 4);
    value44 = load<U64>(value4, 0);
    store<U64>(frame, 16, value44);
    value45 = load<U64>(value4, 8);
    store<U64>(frame, 24, value45);
    store<U64>(frame, 40, load<U64>(value2, 8));
    store<U64>(frame, 32, load<U64>(value11, 0));
    value17 = value3 - U32(S32((value3 + 1u)) >> (2 & 31));
    value2 = value11 + (value17 << 4);
    store<U64>(frame, 56, load<U64>(value2, 8));
    store<U64>(frame, 48, load<U64>(value2, 0));
    store<U64>(frame, 496, value44);
    store<U64>(frame, 488, value42);
    store<U64>(frame, 504, value45);
    store<U64>(frame, 480, value43);
    store<U64>(frame, 520, load<U64>(frame, 40));
    store<U64>(frame, 528, load<U64>(frame, 48));
    store<U64>(frame, 536, load<U64>(frame, 56));
    store<U64>(frame, 512, load<U64>(frame, 32));
    value18 = arg2 + 208u;
    value19 = arg1 + 208u;
    value12 = frame + 512u;
    value2 = load<U32>(arg2, 212);
    value4 = load<U32>(arg1, 212);
    value6 = value4;
    word0 = value6;
    do {
        value6 = load<U32>(value6, 20);
        value10 = value6 == value4;
        word0 = value10;
    } while (U32(!word0) & U32(value2 != value6));
    if (!value10) goto done34;
    value2 = 0u;
    store<U64>(frame, 472, load<U64>(4560128u, 0));
    store<U64>(frame, 464, load<U64>(4560120u, 0));
    value10 = frame + 240u;
    value4 = 0u;
    if (value3 == 1u) goto done35;
    value9 = load<U32>(value7, 32);
    store<U16>(frame, 452, 0u);
    store<U8>(frame, 457, 0u);
    value7 = fillmemory(frame, 0u, 448u);
    store<U8>(value7, 454, 0u);
    store<U16>(value7, 455, 256u);
    store<U32>(value7, 448, 0u);
    word0 = load<U32>(value9, 164);
    real1 = load<F32>(value9, 184);
    word2 = value7 + 480u;
    word3 = value7;
    word4 = load<U32>(((value3 << 2) + 4560136u), 0u);
    reinterpret_cast<void(*)(U32, F32, U32, U32)>(word4)(word0, real1, word2, word3);
    value9 = load<U8>(value7, 454);
    if (!value9) goto done35;
    word2 = load<U32>(arg1, 208);
    value28 = load<F64>(word2, 0);
    word3 = load<U32>(arg1, 216);
    value26 = load<F64>(word3, 0);
    value6 = value28 < value26;
    value23 = value6 ? 0.0 : 1.0;
    value24 = -1.0;
    if (!U32(value26 >= value28)) {
        value3 = 0u;
        do {
            value25 = load<F64>((value10 + (value3 << 3)), 0u);
            decimal0 = value25;
            if (!U32((decimal0 - value28) < 1.9073486328125e-06)) goto done39;
            if (!U32((value26 - value25) < 1.9073486328125e-06)) goto done39;
            if ((__builtin_fabs((value28 - value25))) < 1.9073486328125e-06) goto done39;
            value23 = U32(value6 ? U32(value23 < value25) : U32(value23 > value25)) ? value25 : value23;
            value4 = U32((__builtin_fabs((value23 - value26))) < 1.9073486328125e-06);
            value24 = value23;
        done39:;
            ++value3;
            word0 = value3;
        } while (word0 != value9);
        goto done36;
    }
    value3 = 0u;
    do {
        value25 = load<F64>((value10 + (value3 << 3)), 0u);
        value30 = value28 - value25;
        if (!U32(value30 < 1.9073486328125e-06)) goto done41;
        if (!U32((value25 - value26) < 1.9073486328125e-06)) goto done41;
        if (__builtin_fabs(value30) < 1.9073486328125e-06) goto done41;
        value23 = U32(value6 ? U32(value23 < value25) : U32(value23 > value25)) ? value25 : value23;
        value4 = U32((__builtin_fabs((value23 - value26))) < 1.9073486328125e-06);
        value24 = value23;
    done41:;
        ++value3;
        word0 = value3;
    } while (word0 != value9);
done36:;
    store<F64>(value7, 464, value24);
done35:;
    if (value8 == 1u) goto done42;
    word0 = load<U32>(arg2, 208);
    value3 = load<U32>(word0, 32);
    store<U16>(frame, 452, 0u);
    store<U8>(frame, 457, 0u);
    value7 = fillmemory(frame, 0u, 448u);
    store<U8>(value7, 454, 0u);
    store<U16>(value7, 455, 256u);
    store<U32>(value7, 448, 0u);
    word0 = load<U32>(value3, 164);
    real1 = load<F32>(value3, 184);
    word2 = value12;
    word3 = value7;
    word4 = load<U32>(((value8 << 2) + 4560136u), 0u);
    reinterpret_cast<void(*)(U32, F32, U32, U32)>(word4)(word0, real1, word2, word3);
    value8 = load<U8>(value7, 454);
    if (!value8) goto done42;
    word2 = load<U32>(arg2, 208);
    value28 = load<F64>(word2, 0);
    word3 = load<U32>(arg2, 216);
    value26 = load<F64>(word3, 0);
    value9 = value28 < value26;
    value23 = value9 ? 0.0 : 1.0;
    value24 = -1.0;
    if (!U32(value26 >= value28)) {
        value3 = 0u;
        do {
            value25 = load<F64>((value10 + (value3 << 3)), 0u);
            decimal0 = value25;
            if (!U32((decimal0 - value28) < 1.9073486328125e-06)) goto done46;
            if (!U32((value26 - value25) < 1.9073486328125e-06)) goto done46;
            if ((__builtin_fabs((value28 - value25))) < 1.9073486328125e-06) goto done46;
            value23 = U32(value9 ? U32(value23 < value25) : U32(value23 > value25)) ? value25 : value23;
            value2 = U32((__builtin_fabs((value23 - value26))) < 1.9073486328125e-06);
            value24 = value23;
        done46:;
            ++value3;
            word0 = value3;
        } while (word0 != value8);
        goto done43;
    }
    value3 = 0u;
    do {
        value25 = load<F64>((value10 + (value3 << 3)), 0u);
        value30 = value28 - value25;
        if (!U32(value30 < 1.9073486328125e-06)) goto done48;
        if (!U32((value25 - value26) < 1.9073486328125e-06)) goto done48;
        if (__builtin_fabs(value30) < 1.9073486328125e-06) goto done48;
        value23 = U32(value9 ? U32(value23 < value25) : U32(value23 > value25)) ? value25 : value23;
        value2 = U32((__builtin_fabs((value23 - value26))) < 1.9073486328125e-06);
        value24 = value23;
    done48:;
        ++value3;
        word0 = value3;
    } while (word0 != value8);
done43:;
    store<F64>(value7, 472, value24);
done42:;
    value10 = frame + 472u;
    value3 = 4294967295u;
    value28 = -1.0;
    value20 = value4 & 255u;
    value9 = value2;
    value12 = 0u;
    value7 = 0u;
    value8 = 1u;
    value2 = 0u;
    value30 = 0.0;
    value33 = 0.0;
    do {
        value34 = load<F64>(((frame + 464u) + (value2 << 3)), 0u);
        if (value34 < 0.0) goto done51;
        if (!value8) {
            word0 = load<U32>(value18, 0);
            value6 = load<U32>(word0, 32);
            value4 = value10;
            word0 = value17;
            goto done52;
        }
        word0 = load<U32>(value19, 0);
        value6 = load<U32>(word0, 32);
        value4 = frame + 464u;
        word0 = value16;
    done52:;
        value13 = word0;
        word0 = frame;
        word1 = load<U32>(value6, 164);
        real2 = load<F32>(value6, 184);
        decimal3 = load<F64>(value4, 0);
        word4 = (load<U32>(value6, 196) << 2) + 4560284u;
        word4 = load<U32>(word4, 0);
        reinterpret_cast<void(*)(U32, U32, F32, F64)>(word4)(word0, word1, real2, decimal3);
        decimal0 = load<F64>(frame, 8);
        value4 = (frame + 480u) + (value2 << 5);
        value24 = load<F64>(value4, 8);
        value26 = decimal0 - value24;
        decimal0 = load<F64>(frame, 0);
        value23 = load<F64>(value4, 0);
        value25 = decimal0 - value23;
        value27 = load<F64>(value4, 16);
        if (value13 != 1u) {
            value23 = value27 - value23;
            value27 = load<F64>(value4, 24) - value24;
            goto done54;
        }
        value29 = (value25 * value25) + (value26 * value26);
        decimal0 = value29;
        value23 = value27 - value23;
        decimal1 = value23;
        value27 = load<F64>(value4, 24) - value24;
        decimal2 = value27;
        if ((decimal0 + value29) < ((decimal1 * value23) + (decimal2 * value27))) goto done51;
    done54:;
        if ((value25 * value23) < 0.0) goto done51;
        if ((value26 * value27) < 0.0) goto done51;
        value35 = __builtin_sqrt(((value23 * value23) + (value27 * value27)));
        value36 = __builtin_sqrt(((value25 * value25) + (value26 * value26)));
        if (!value20) goto done56;
        if (!U32(value35 < value36)) goto done56;
        if (!value9) goto done56;
        value12 = 1u;
        value28 = value34;
        value3 = value2;
        value30 = value25;
        value33 = value26;
        goto done49;
    done56:;
        value39 = __builtin_fabs((value36 - value35));
        value4 = value8 ? value17 : value16;
        word0 = value4;
        if (S32(word0) < 0) {
            value27 = (-__builtin_inf());
            decimal0 = (-__builtin_inf());
            goto done57;
        }
        value13 = value8 ? value11 : value15;
        if (!value4) {
            value4 = 0u;
            value27 = __builtin_inf();
            value24 = (-__builtin_inf());
            value29 = (-__builtin_inf());
            value23 = __builtin_inf();
            goto done60;
        }
        ++value4;
        value21 = value4 & 1u;
        value4 = value4 & 4294967294u;
        value29 = (-__builtin_inf());
        value23 = __builtin_inf();
        value6 = 0u;
        value27 = __builtin_inf();
        value24 = (-__builtin_inf());
        do {
            value14 = value6 << 4;
            value22 = value13 + (value14 | 16u);
            value31 = load<F64>(value22, 8);
            value14 = value13 + value14;
            value32 = load<F64>(value14, 8);
            value29 = U32(value29 < value32) ? value32 : value29;
            value29 = U32(value29 < value31) ? value31 : value29;
            value37 = load<F64>(value22, 0);
            value38 = load<F64>(value14, 0);
            value24 = U32(value24 < value38) ? value38 : value24;
            value24 = U32(value24 < value37) ? value37 : value24;
            value27 = U32(value27 > value32) ? value32 : value27;
            value27 = U32(value27 > value31) ? value31 : value27;
            value23 = U32(value23 > value38) ? value38 : value23;
            value23 = U32(value23 > value37) ? value37 : value23;
            value6 = value6 + 2u;
            word0 = value6;
        } while (word0 != value4);
        if (value21) {
        done60:;
            value4 = value13 + (value4 << 4);
            value31 = load<F64>(value4, 8);
            value29 = U32(value29 < value31) ? value31 : value29;
            value32 = load<F64>(value4, 0);
            value24 = U32(value24 < value32) ? value32 : value24;
            value27 = U32(value27 > value31) ? value31 : value27;
            value23 = U32(value23 > value32) ? value32 : value23;
        }
        value27 = value29 - value27;
        decimal0 = value24 - value23;
    done57:;
        value23 = decimal0;
        value23 = value39 / (U32(value23 < value27) ? value27 : value23);
        decimal0 = value23;
        if (!U32(decimal0 < 0.004)) goto done63;
        if (!U32(value23 > 0.001)) goto done63;
        if (value7) goto done63;
        if (!load<U8>(arg1, 160)) goto done63;
        if (!load<U8>(arg2, 160)) goto done63;
        decimal0 = load<F64>(arg1, 0);
        if (decimal0 == load<F64>(arg1, 64)) {
            decimal0 = load<F64>(arg1, 8);
            if (decimal0 == load<F64>(arg1, 72)) goto done63;
        }
        value24 = load<F64>(arg2, 0);
        value27 = load<F64>(arg2, 8);
        word3 = load<U32>(arg2, 208);
        word3 = load<U32>(word3, 32);
        value4 = load<U32>(word3, 196);
        value4 = arg2 + ((value4 - ((value4 + 1u) >> 2)) << 4);
        value29 = load<F64>(value4, 0) - value24;
        value31 = load<F64>(value4, 8) - value27;
        value4 = recordwriters1156(value24, value27, value29, value31, arg1, 1u);
        word0 = value4;
        if (S32(word0) < 0) goto done63;
        if (recordwriters1156(value24, value27, value29, value31, arg1, 0u) != value4) goto done51;
    done63:;
        if (!U32(value23 > 0.001)) goto done51;
        value4 = value7;
        value7 = 0u;
        if (value4) goto done51;
        value12 = U32(value35 < value36);
        value7 = 1u;
        value33 = value26;
        value30 = value25;
        value3 = value2;
        value28 = value34;
    done51:;
        value2 = 1u;
        value4 = value8;
        value8 = 0u;
    } while (value4);
    if (!value7) goto done34;
done49:;
    word0 = frame;
    value4 = load<U32>((value3 ? value18 : value19), 0u);
    value2 = load<U32>(value4, 32);
    word1 = load<U32>(value2, 164);
    real2 = load<F32>(value2, 184);
    value23 = load<F64>(value4, 0);
    decimal3 = value23 + ((value28 - value23) * 0.5);
    word4 = (load<U32>(value2, 196) << 2) + 4560284u;
    word4 = load<U32>(word4, 0);
    reinterpret_cast<void(*)(U32, U32, F32, F64)>(word4)(word0, word1, real2, decimal3);
    decimal1 = load<F64>(frame, 8);
    value2 = value3 ? value15 : value11;
    value23 = value30 * (decimal1 - load<F64>(value2, 8));
    value40 = F32(value23);
    decimal1 = load<F64>(frame, 0);
    value24 = value33 * (decimal1 - load<F64>(value2, 0));
    value41 = F32(value24);
    word0 = __builtin_fabsf(value41) <= 9.5367431640625e-07f;
    if (word0 & U32(__builtin_fabsf(value40) <= 9.5367431640625e-07f)) goto done34;
    value2 = __builtin_bit_cast(U32, value41);
    value4 = U32(S32(value2) < 0) ? (0u - (value2 & 2147483647u)) : value2;
    word0 = value4;
    value2 = __builtin_bit_cast(U32, value40);
    value2 = U32(S32(value2) < 0) ? (0u - (value2 & 2147483647u)) : value2;
    if (U32(S32(word0) < S32((value2 + 16u))) & U32(S32(value2) < S32((value4 + 16u)))) goto done34;
    value23 = value24 - value23;
    decimal0 = value23;
    if (decimal0 == 0.0) goto done34;
    word0 = (value12 ^ U32(!value3)) ^ U32(value23 < 0.0);
    goto done33;
done34:;
    value2 = stackptr + 4294967232u;
    stackptr = value2;
    if (load<U8>(arg1, 161)) {
        word0 = arg1 + 128u;
        goto done65;
    }
    value23 = load<F64>(arg1, 80);
    value24 = load<F64>(arg1, 64);
    decimal1 = load<F64>(arg1, 88);
    store<F64>(value2, 40, (decimal1 - load<F64>(arg1, 72)));
    store<F64>(value2, 32, (value23 - value24));
    word0 = value2 + 32u;
done65:;
    value3 = word0;
    if (load<U8>(arg2, 161)) {
        value4 = arg2 + 128u;
        value23 = load<F64>(value4, 0);
        goto done66;
    }
    value23 = load<F64>(arg2, 80);
    value24 = load<F64>(arg2, 64);
    decimal1 = load<F64>(arg2, 88);
    store<F64>(value2, 56, (decimal1 - load<F64>(arg2, 72)));
    value23 = value23 - value24;
    store<F64>(value2, 48, value23);
    value4 = value2 + 48u;
done66:;
    word0 = arg1;
    word1 = arg2;
    decimal2 = load<F64>(value3, 0);
    value24 = decimal2 * load<F64>(value4, 8);
    value40 = F32(value24);
    word2 = __builtin_fabsf(value40) <= 9.5367431640625e-07f;
    value23 = load<F64>(value3, 8) * value23;
    value41 = F32(value23);
    real3 = value41;
    if (word2 & U32(__builtin_fabsf(real3) <= 9.5367431640625e-07f)) goto done70;
    value3 = __builtin_bit_cast(U32, value40);
    value4 = U32(S32(value3) < 0) ? (0u - (value3 & 2147483647u)) : value3;
    word2 = value4;
    value3 = __builtin_bit_cast(U32, value41);
    value3 = U32(S32(value3) < 0) ? (0u - (value3 & 2147483647u)) : value3;
    word3 = value3;
    if (U32(S32(word2) < S32((word3 + 16u))) & U32(S32(value3) < S32((value4 + 16u)))) goto done70;
    decimal2 = value24 - value23;
    goto done69;
done70:;
    decimal2 = 0.0;
done69:;
    value23 = decimal2;
    if (!(!recordwriters1870(word0, word1, decimal2))) {
        word0 = value23 < 0.0;
        goto done68;
    }
    value7 = load<U32>(arg2, 212);
    value4 = load<U32>(arg1, 212);
    value3 = value4;
    word0 = value3;
    do {
        value3 = load<U32>(value3, 20);
        word1 = value3;
    } while (U32(value4 != word1) & U32(value3 != value7));
    if (value3 != value4) goto done73;
    if (indirect1869(arg1, arg2, (value2 + 31u))) {
        word0 = U32(load<U8>(value2, 31)) != 0u;
        goto done68;
    }
    if (!(indirect1869(arg2, arg1, (value2 + 31u)))) goto done73;
    word0 = !load<U8>(value2, 31);
    goto done68;
done73:;
    if (indirect1867(arg1, arg2, (value2 + 31u))) {
        word0 = U32(load<U8>(value2, 31)) != 0u;
        goto done68;
    }
    if (indirect1867(arg2, arg1, (value2 + 31u))) {
        word0 = !load<U8>(value2, 31);
        goto done68;
    }
    value4 = value2 + 8u;
    word0 = value4;
    value7 = load<U32>(arg1, 208);
    value3 = load<U32>(value7, 32);
    word1 = load<U32>(value3, 164);
    real2 = load<F32>(value3, 184);
    decimal3 = load<F64>(value7, 0);
    word4 = load<U32>(arg1, 212);
    decimal3 = (decimal3 + load<F64>(word4, 0)) * 0.5;
    word4 = (load<U32>(value3, 196) << 2) + 4560284u;
    word4 = load<U32>(word4, 0);
    reinterpret_cast<void(*)(U32, U32, F32, F64)>(word4)(word0, word1, real2, decimal3);
    value23 = load<F64>(arg1, 72);
    value24 = load<F64>(arg1, 64);
    value26 = load<F64>(value2, 16);
    value25 = load<F64>(value2, 8);
    word0 = value4;
    value4 = load<U32>(arg2, 208);
    value3 = load<U32>(value4, 32);
    word1 = load<U32>(value3, 164);
    real2 = load<F32>(value3, 184);
    decimal3 = load<F64>(value4, 0);
    word4 = load<U32>(arg2, 212);
    decimal3 = (decimal3 + load<F64>(word4, 0)) * 0.5;
    word4 = (load<U32>(value3, 196) << 2) + 4560284u;
    word4 = load<U32>(word4, 0);
    reinterpret_cast<void(*)(U32, U32, F32, F64)>(word4)(word0, word1, real2, decimal3);
    decimal1 = load<F64>(value2, 16);
    value24 = (value25 - value24) * (decimal1 - load<F64>(arg2, 72));
    value40 = F32(value24);
    word0 = __builtin_fabsf(value40) <= 9.5367431640625e-07f;
    decimal2 = load<F64>(value2, 8);
    value23 = (value26 - value23) * (decimal2 - load<F64>(arg2, 64));
    value41 = F32(value23);
    real1 = value41;
    if (word0 & U32(__builtin_fabsf(real1) <= 9.5367431640625e-07f)) goto done78;
    value3 = __builtin_bit_cast(U32, value40);
    value4 = U32(S32(value3) < 0) ? (0u - (value3 & 2147483647u)) : value3;
    word0 = value4;
    value3 = __builtin_bit_cast(U32, value41);
    value3 = U32(S32(value3) < 0) ? (0u - (value3 & 2147483647u)) : value3;
    word1 = value3;
    if (U32(S32(word0) < S32((word1 + 16u))) & U32(S32(value3) < S32((value4 + 16u)))) goto done78;
    value23 = value24 - value23;
    decimal0 = value23;
    if (!(decimal0 != 0.0)) {
    done78:;
        store<U8>(arg1, 226, 1u);
        store<U8>(arg2, 226, 1u);
        word0 = 1u;
        goto done68;
    }
    word0 = value23 < 0.0;
done68:;
    arg1 = word0;
    clientmem::popframe(value2, 64);
    word0 = arg1;
done33:;
    value6 = word0 & 1u;
    goto done2;
done3:;
    store<U8>(arg1, 226, 1u);
    store<U8>(arg2, 226, 1u);
    value6 = 4294967295u;
done2:;
    clientmem::popframe(frame, 544);
    return value6;
}

// 原函式 1406
void indirect1406(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    U32 word2, word3, word4, word5, word7, word8;
    U32 word9;
    F32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    F32 value13 = 0, value14 = 0, real5, real6, real0;
    U64 value15 = 0;
    frame = clientmem::pushframe(32);
    if (S32(load<U32>(arg1, 80)) <= 0) goto done3;
    if (arg2) {
        value4 = arg1 + 504u;
        word0 = value4;
        value6 = arg1 + 96u;
        word1 = value6;
        word2 = arg1 + 44u;
        word3 = arg1 + 60u;
        word4 = arg1 + 36u;
        real5 = load<F32>(arg1, 0);
        real6 = load<F32>(arg1, 4);
        word7 = load<U8>(arg1, 84);
        word8 = arg3;
        word9 = load<U32>(arg1, 92);
        reinterpret_cast<void(*)(U32, U32, U32, U32, U32, F32, F32, U32, U32)>(word9)(word0, word1, word2, word3, word4, real5, real6, word7, word8);
        arg2 = arg1 + 804u;
        arg3 = load<U32>(arg1, 808);
        if (!arg3) goto done8;
        word0 = (arg3 + load<U32>(arg2, 0)) - 1u;
        if (U32(load<U8>(word0, 0)) == 5u) goto done8;
        recordwriters387(value4);
        store<U8>(frame, 8, 5u);
        browserhooks380(arg2, (frame + 8u));
    done8:;
        if (load<U8>(arg1, 85)) {
            arg2 = load<U32>(arg1, 356);
            arg3 = load<U32>(arg1, 352);
            value5 = load<U32>(arg1, 400);
            if (value5 < 2u) goto done10;
            word0 = (value5 + load<U32>(arg1, 396)) - 1u;
            if (load<U8>(word0, 0)) goto done10;
            if (!arg2) goto done2;
            --arg2;
            value5 = arg3 + (arg2 << 3);
            value7 = load<F32>(value5, 0);
            value7 = (value7 - value7) * load<F32>(value5, 4);
            if (value7 == value7) goto done10;
            store<U8>(frame, 8, 0u);
            goto done6;
        done10:;
            recordwriters698((frame + 8u), arg3, arg2);
            if (!load<U8>(frame, 24)) goto done6;
            value9 = load<F32>(frame, 16);
            value10 = load<F32>(frame, 12);
            value11 = load<F32>(frame, 8);
            real0 = load<F32>(frame, 20);
            goto done5;
        }
        arg3 = load<U32>(arg1, 356);
        if (!arg3) goto done4;
        if (S32(arg3) <= 0) goto done2;
        word1 = (load<U32>(arg1, 352) + (arg3 << 3)) - 8u;
        value15 = load<U64>(word1, 0);
        store<U64>(frame, 8, value15);
        arg3 = load<U32>(arg1, 808);
        if (!arg3) goto done12;
        word0 = (arg3 + load<U32>(arg2, 0)) - 1u;
        if (load<U8>(word0, 0)) goto done12;
        arg3 = load<U32>(arg1, 764);
        if (!arg3) goto done2;
        store<U64>(((load<U32>(arg1, 760) + (arg3 << 3)) - 8u), 0u, value15);
        goto done11;
    done12:;
        store<U32>(arg1, 904, load<U32>(arg1, 764));
        browserhooks395((arg1 + 760u), (frame + 8u));
        store<U8>(frame, 0, 0u);
        browserhooks380(arg2, frame);
        if (((U32(load<U8>(arg1, 908)) - 1u) & 255u) <= 1u) {
            store<U8>(arg1, 908, 0u);
        }
        store<U32>(arg1, 896, 4u);
    done11:;
        owners471((frame + 8u), value6, 0u);
        store<U8>(arg1, 500, 0u);
        store<U32>(arg1, 496, 4294967295u);
        store<U16>(arg1, 484, 0u);
        store<U32>(arg1, 476, 0u);
        store<U32>(arg1, 400, 0u);
        store<U32>(arg1, 356, 0u);
        store<U64>(arg1, 488, 4ull);
        arg3 = load<U32>(frame, 8);
        value4 = recordwriters1000(value4, arg3);
        if (!arg3) goto done14;
        value6 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, (value6 - 1u));
        if (value6 != 1u) goto done14;
        indirect371((arg3 + 4u));
        freeblock(arg3);
    done14:;
        arg3 = load<U32>(arg1, 808);
        if (!arg3) goto done4;
        word0 = (arg3 + load<U32>(arg2, 0)) - 1u;
        if (U32(load<U8>(word0, 0)) == 5u) goto done4;
        recordwriters387(value4);
        store<U8>(frame, 8, 5u);
        browserhooks380(arg2, (frame + 8u));
        goto done4;
    }
    arg2 = load<U32>(arg1, 356);
    word0 = arg2;
    if (!word0) goto done4;
    if (S32(arg2) <= 0) goto done2;
    word0 = (load<U32>(arg1, 352) + (arg2 << 3)) - 8u;
    value15 = load<U64>(word0, 0);
    store<U8>(frame, 16, 1u);
    store<U64>(frame, 8, value15);
    arg2 = arg1 + 504u;
    word0 = arg2;
    word1 = arg1 + 60u;
    word2 = arg1 + 28u;
    word3 = frame + 8u;
    word4 = arg3;
    word5 = load<U32>(arg1, 88);
    reinterpret_cast<void(*)(U32, U32, U32, U32, U32)>(word5)(word0, word1, word2, word3, word4);
    owners471(frame, (arg1 + 96u), 0u);
    store<U8>(arg1, 500, 0u);
    store<U32>(arg1, 496, 4294967295u);
    store<U16>(arg1, 484, 0u);
    store<U32>(arg1, 476, 0u);
    store<U32>(arg1, 400, 0u);
    store<U32>(arg1, 356, 0u);
    store<U64>(arg1, 488, 4ull);
    word0 = arg2;
    arg2 = load<U32>(frame, 0);
    arg3 = recordwriters1000(word0, arg2);
    if (!arg2) goto done15;
    value4 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value4 - 1u));
    if (value4 != 1u) goto done15;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done15:;
    arg2 = load<U32>(arg1, 88);
    store<F32>(frame, 0, (-load<F32>(arg1, 20)));
    store<F32>(frame, 4, (-load<F32>(arg1, 24)));
    word0 = arg3;
    word1 = arg1 + 52u;
    word2 = frame;
    word3 = arg1 + 68u;
    word4 = load<U8>(arg1, 84);
    word5 = arg2;
    reinterpret_cast<void(*)(U32, U32, U32, U32, U32)>(word5)(word0, word1, word2, word3, word4);
    arg2 = load<U32>(arg1, 808);
    word0 = arg2;
    if (!word0) goto done4;
    value4 = arg1 + 804u;
    word0 = (arg2 + load<U32>(value4, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done4;
    recordwriters387(arg3);
    store<U8>(frame, 0, 5u);
    browserhooks380(value4, frame);
    goto done4;
done6:;
    real0 = 0.0f;
done5:;
    value7 = real0;
    arg2 = load<U32>(arg1, 764);
    arg3 = load<U32>(arg1, 760);
    value5 = load<U32>(arg1, 808);
    if (value5 < 2u) goto done16;
    word0 = (value5 + load<U32>(arg1, 804)) - 1u;
    if (load<U8>(word0, 0)) goto done16;
    if (!arg2) goto done2;
    --arg2;
    value5 = arg3 + (arg2 << 3);
    value8 = load<F32>(value5, 0);
    value8 = (value8 - value8) * load<F32>(value5, 4);
    if (value8 == value8) goto done16;
    store<U8>(frame, 8, 0u);
    goto done4;
done16:;
    recordwriters698((frame + 8u), arg3, arg2);
    if (!load<U8>(frame, 24)) goto done4;
    value8 = load<F32>(frame, 8);
    real0 = value8;
    value12 = load<F32>(frame, 16);
    if (!U32(real0 < value12)) goto done4;
    value13 = load<F32>(frame, 12);
    real0 = value13;
    value14 = load<F32>(frame, 20);
    if (!U32(real0 < value14)) goto done4;
    if (!U32(value9 > value11)) goto done4;
    if (!U32(value7 > value10)) goto done4;
    if (!U32(value8 >= value11)) goto done4;
    if (!U32(value10 <= value13)) goto done4;
    if (!U32(value9 >= value12)) goto done4;
    if (!U32(value7 >= value14)) goto done4;
    word0 = browserhooks546(value4, value6);
done4:;
    if (!(load<U32>((arg1 + 1216u), 0u))) goto done3;
    arg2 = frame + 8u;
    owners471(arg2, (arg1 + 912u), 0u);
    store<U8>((arg1 + 1316u), 0u, 0u);
    store<U32>((arg1 + 1312u), 0u, 4294967295u);
    store<U16>((arg1 + 1300u), 0u, 0u);
    store<U32>((arg1 + 1292u), 0u, 0u);
    store<U32>(arg1, 1216, 0u);
    store<U32>((arg1 + 1172u), 0u, 0u);
    store<U64>((arg1 + 1304u), 0u, 4ull);
    word0 = browserhooks937((arg1 + 504u), arg2, 0u);
    arg2 = load<U32>(frame, 8);
    word0 = arg2;
    if (!word0) goto done3;
    arg3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (arg3 - 1u));
    if (arg3 != 1u) goto done3;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done3:;
    store<U32>(arg1, 80, 4294967295u);
    store<U8>(arg1, 500, 0u);
    store<U32>(arg1, 496, 4294967295u);
    store<U16>(arg1, 484, 0u);
    store<U32>(arg1, 476, 0u);
    store<U32>(arg1, 400, 0u);
    store<U32>(arg1, 356, 0u);
    store<U64>(arg1, 488, 4ull);
    store<U32>(arg1, 76, load<U32>(arg1, 764));
    clientmem::popframe(frame, 32);
    return;
done2:;
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1412
void indirect1412(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2;
    frame = clientmem::pushframe(16);
    if (!arg2) {
        recordwriters381(400270u, 0u);
        store<U32>(frame, 0, 0u);
        arg2 = load<U32>(arg1, 16);
        if (!arg2) goto done2;
        word0 = arg2;
        word1 = frame;
        word2 = load<U32>(arg2, 0);
        word2 = load<U32>(word2, 24);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done3;
    }
    value4 = load<U32>(arg1, 32);
    arg2 = load<U32>(arg1, 24);
    value5 = arg2 << 2;
    value6 = value4 + value5;
    word0 = value4;
    word1 = value6;
    if (value5 >= 5u) {
        do {
            ++value2;
            value4 = U32(arg2 > 3u);
            arg2 = arg2 >> 1;
        } while (value4);
        word2 = value2 << 1;
        goto done5;
    }
    word2 = 0u;
done5:;
    owners1411(word0, word1, word2);
    store<U32>(frame, 8, 0u);
    store<U64>(frame, 0, 0ull);
    value2 = load<U32>(arg1, 24);
    if (value2) {
        arg2 = load<U32>(arg1, 32);
        value2 = arg2 + (value2 << 2);
        do {
            owners1413(frame, (load<U32>(arg2, 0) + 12u));
            arg2 = arg2 + 4u;
            word0 = arg2;
        } while (word0 != value2);
    }
    store<U32>(frame, 12, frame);
    arg2 = load<U32>(arg1, 16);
    if (!arg2) goto done2;
    word0 = arg2;
    word1 = frame + 12u;
    word2 = load<U32>(arg2, 0);
    word2 = load<U32>(word2, 24);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    arg2 = load<U32>(frame, 8);
    value2 = load<U32>(frame, 0);
    if (value2) {
        value2 = arg2 + (value2 * 48u);
        do {
            textview{arg2, 36}.release();
            textview{arg2, 24}.release();
            textview{arg2, 12}.release();
            textview{arg2}.release();
            arg2 = arg2 + 48u;
            word0 = arg2;
        } while (word0 != value2);
        arg2 = load<U32>(frame, 8);
    }
    store<U32>(frame, 0, 0u);
    freeblock(arg2);
done3:;
    arg2 = load<U32>(arg1, 32);
    value2 = load<U32>(arg1, 24);
    if (value2) {
        value2 = arg2 + (value2 << 2);
        do {
            owners700(arg2, 0u);
            arg2 = arg2 + 4u;
            word0 = arg2;
        } while (word0 != value2);
        arg2 = load<U32>(arg1, 32);
    }
    store<U32>(arg1, 24, 0u);
    freeblock(arg2);
    arg2 = load<U32>(arg1, 16);
    if (arg1 == arg2) {
        arg2 = arg1;
        word0 = load<U32>(arg2, 0) + 16u;
        goto done18;
    }
    if (arg2) {
        word0 = load<U32>(arg2, 0) + 20u;
    done18:;
        value2 = word0;
        word0 = arg2;
        word1 = load<U32>(value2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    freeblock(arg1);
    clientmem::popframe(frame, 16);
    return;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1423
void indirect1423(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7) {
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, word0, word1, word2;
    if (!arg5) goto done2;
repeat4:;
    if (S32(arg4) <= S32(arg7)) goto done7;
    if (S32(arg5) <= S32(arg7)) goto done7;
    if (!arg4) goto done2;
    value7 = load<U8>(arg2, 376);
    value9 = U32(U32(value7 == 255u) ? 4294967295u : value7);
    value11 = load<U32>(arg2, 4);
    do {
        word0 = load<U32>(arg1, 4) < value11;
        value7 = load<U8>(arg1, 376);
        value7 = U32(value7 == 255u) ? 4294967295u : value7;
        word1 = value9 < value7;
        if (U32(value7 == value9) ? word0 : word1) goto done6;
        arg1 = arg1 + 384u;
        --arg4;
    } while (arg4);
    goto done2;
done7:;
    if (S32(arg4) > S32(arg5)) goto done5;
    if (arg1 == arg2) goto done2;
    value10 = 0u;
    value7 = arg6;
    arg4 = arg1;
    do {
        arg5 = value7;
        store<U64>(arg5, 0, load<U64>(arg4, 0));
        recordwriters432((arg5 + 8u), (arg4 + 8u));
        store<U32>(arg5, 308, load<U32>(arg4, 308));
        store<U64>(arg5, 300, load<U64>(arg4, 300));
        store<U64>(arg5, 292, load<U64>(arg4, 292));
        store<U64>(arg5, 284, load<U64>(arg4, 284));
        arg7 = load<U32>(arg4, 312);
        store<U32>(arg4, 312, 0u);
        store<U32>(arg5, 312, arg7);
        store<U64>(arg5, 320, load<U64>(arg4, 320));
        store<U64>(arg5, 328, load<U64>(arg4, 328));
        store<U64>(arg5, 336, load<U64>(arg4, 336));
        store<U64>(arg5, 344, load<U64>(arg4, 344));
        store<U64>(arg5, 352, load<U64>(arg4, 352));
        store<U64>(arg5, 360, load<U64>(arg4, 360));
        store<U64>(arg5, 368, load<U64>(arg4, 368));
        store<U64>(arg5, 376, load<U64>(arg4, 376));
        value7 = arg5 + 384u;
        ++value10;
        arg4 = arg4 + 384u;
        word0 = arg4;
    } while (word0 != arg2);
    if (arg6 == value7) goto done3;
    arg4 = arg6;
    do {
        if (arg2 == arg3) {
            do {
                store<U64>(arg1, 0, load<U64>(arg4, 0));
                word0 = indirect518((arg1 + 8u), (arg4 + 8u));
                store<U32>(arg1, 308, load<U32>(arg4, 308));
                store<U64>(arg1, 300, load<U64>(arg4, 300));
                store<U64>(arg1, 292, load<U64>(arg4, 292));
                store<U64>(arg1, 284, load<U64>(arg4, 284));
                arg2 = load<U32>(arg4, 312);
                store<U32>(arg4, 312, 0u);
                arg3 = load<U32>(arg1, 312);
                store<U32>(arg1, 312, arg2);
                if (arg3) {
                    word0 = arg3;
                    word1 = load<U32>(arg3, 0);
                    word1 = load<U32>(word1, 4);
                    reinterpret_cast<void(*)(U32)>(word1)(word0);
                }
                store<U64>(arg1, 320, load<U64>(arg4, 320));
                store<U64>(arg1, 376, load<U64>(arg4, 376));
                store<U64>(arg1, 368, load<U64>(arg4, 368));
                store<U64>(arg1, 360, load<U64>(arg4, 360));
                store<U64>(arg1, 352, load<U64>(arg4, 352));
                store<U64>(arg1, 344, load<U64>(arg4, 344));
                store<U64>(arg1, 336, load<U64>(arg4, 336));
                store<U64>(arg1, 328, load<U64>(arg4, 328));
                arg1 = arg1 + 384u;
                arg2 = U32(arg4 == arg5);
                arg4 = arg4 + 384u;
            } while (!arg2);
            goto done3;
        }
        word0 = load<U32>(arg4, 4);
        word0 = word0 < load<U32>(arg2, 4);
        arg7 = load<U8>((arg2 + 376u), 0u);
        value11 = U32(arg7 == 255u) ? 4294967295u : arg7;
        arg7 = load<U8>((arg4 + 376u), 0u);
        arg7 = U32(arg7 == 255u) ? 4294967295u : arg7;
        word1 = value11 < arg7;
        if (U32(U32(arg7 == value11) ? word0 : word1) == 1u) {
            store<U64>(arg1, 0, load<U64>(arg2, 0));
            word0 = indirect518((arg1 + 8u), (arg2 + 8u));
            store<U32>(arg1, 308, load<U32>(arg2, 308));
            store<U64>(arg1, 300, load<U64>(arg2, 300));
            store<U64>(arg1, 292, load<U64>(arg2, 292));
            store<U64>(arg1, 284, load<U64>(arg2, 284));
            arg7 = load<U32>(arg2, 312);
            store<U32>(arg2, 312, 0u);
            value11 = load<U32>(arg1, 312);
            store<U32>(arg1, 312, arg7);
            if (value11) {
                word0 = value11;
                word1 = load<U32>(value11, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            store<U64>(arg1, 320, load<U64>(arg2, 320));
            store<U64>(arg1, 376, load<U64>(arg2, 376));
            store<U64>(arg1, 368, load<U64>(arg2, 368));
            store<U64>(arg1, 360, load<U64>(arg2, 360));
            store<U64>(arg1, 352, load<U64>(arg2, 352));
            store<U64>(arg1, 344, load<U64>(arg2, 344));
            store<U64>(arg1, 336, load<U64>(arg2, 336));
            store<U64>(arg1, 328, load<U64>(arg2, 328));
            arg2 = arg2 + 384u;
            goto done14;
        }
        store<U64>(arg1, 0, load<U64>(arg4, 0));
        word0 = indirect518((arg1 + 8u), (arg4 + 8u));
        store<U32>(arg1, 308, load<U32>(arg4, 308));
        store<U64>(arg1, 300, load<U64>(arg4, 300));
        store<U64>(arg1, 292, load<U64>(arg4, 292));
        store<U64>(arg1, 284, load<U64>(arg4, 284));
        arg7 = load<U32>(arg4, 312);
        store<U32>(arg4, 312, 0u);
        value11 = load<U32>(arg1, 312);
        store<U32>(arg1, 312, arg7);
        if (value11) {
            word0 = value11;
            word1 = load<U32>(value11, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        store<U64>(arg1, 320, load<U64>(arg4, 320));
        store<U64>(arg1, 376, load<U64>(arg4, 376));
        store<U64>(arg1, 368, load<U64>(arg4, 368));
        store<U64>(arg1, 360, load<U64>(arg4, 360));
        store<U64>(arg1, 352, load<U64>(arg4, 352));
        store<U64>(arg1, 344, load<U64>(arg4, 344));
        store<U64>(arg1, 336, load<U64>(arg4, 336));
        store<U64>(arg1, 328, load<U64>(arg4, 328));
        arg4 = arg4 + 384u;
    done14:;
        arg1 = arg1 + 384u;
    } while (arg4 != value7);
    goto done3;
done6:;
    if (S32(arg4) < S32(arg5)) {
        value13 = sdiv<S32>(arg5, 2u);
        value8 = arg2 + (value13 * 384u);
        if (arg1 == arg2) {
            value9 = arg2;
            word0 = value9;
            goto done20;
        }
        value11 = load<U32>(value8, 4);
        value7 = load<U8>(value8, 376);
        value12 = U32(U32(value7 == 255u) ? 4294967295u : value7);
        value10 = sdiv<S32>((arg2 - arg1), 384u);
        value9 = arg1;
        do {
            value14 = value10 >> 1;
            value7 = value9 + (value14 * 384u);
            word1 = value7;
            word2 = load<U32>(value7, 4) < value11;
            value7 = load<U8>(value7, 376);
            value7 = U32(value7 == 255u) ? 4294967295u : value7;
            value7 = U32(value7 == value12) ? word2 : U32(value12 < value7);
            value9 = value7 ? value9 : (word1 + 384u);
            value10 = value7 ? value14 : (value10 + (value14 ^ 4294967295u));
        } while (value10);
        word0 = arg1;
    done20:;
        value10 = word0;
        value14 = sdiv<S32>((value9 - value10), 384u);
        goto done18;
    }
    if (arg4 == 1u) {
        indirect1178(arg1, arg2);
        return;
    }
    value14 = sdiv<S32>(arg4, 2u);
    value9 = arg1 + (value14 * 384u);
    if (arg2 == arg3) {
        value8 = arg3;
        word0 = value8;
        goto done24;
    }
    value11 = load<U32>(value9, 4);
    value7 = load<U8>(value9, 376);
    value12 = U32(U32(value7 == 255u) ? 4294967295u : value7);
    value10 = sdiv<S32>((arg3 - arg2), 384u);
    value8 = arg2;
    do {
        value13 = value10 >> 1;
        value7 = value8 + (value13 * 384u);
        word0 = value7;
        word2 = load<U32>(value7, 4) > value11;
        value7 = load<U8>(value7, 376);
        value7 = U32(value7 == 255u) ? 4294967295u : value7;
        value7 = U32(value7 == value12) ? word2 : U32(value7 < value12);
        value8 = value7 ? (word0 + 384u) : value8;
        value10 = value7 ? (value10 + (value13 ^ 4294967295u)) : value13;
    } while (value10);
    word0 = arg2;
done24:;
    value10 = word0;
    value13 = sdiv<S32>((value8 - value10), 384u);
done18:;
    arg5 = arg5 - value13;
    arg4 = arg4 - value14;
    word0 = value8;
    if (arg2 == value9) goto done27;
    value7 = arg2;
    value10 = value9;
    word0 = value10;
    if (arg2 == value8) goto done27;
repeat28:;
    indirect1178(value10, value7);
    value10 = value10 + 384u;
    value7 = value7 + 384u;
    word0 = value7;
    if (!U32(word0 == value8)) {
        arg2 = U32(U32(arg2 == value10) ? value7 : arg2);
        goto repeat28;
    }
    value12 = value10;
    value7 = arg2;
    word0 = value7;
    if (arg2 == value10) goto done27;
repeat30:;
    indirect1178(value12, value7);
    value12 = value12 + 384u;
    value7 = value7 + 384u;
    word1 = value7;
    if (value8 == word1) {
        value7 = arg2;
        if (arg2 != value12) goto repeat30;
        word0 = value10;
        goto done31;
    }
    arg2 = U32(U32(arg2 == value12) ? value7 : arg2);
    goto repeat30;
done31:;
done27:;
    value11 = word0;
    if (S32((value13 + value14)) < S32((arg4 + arg5))) {
        indirect1423(arg1, value9, value11, value14, value13, arg6, arg7);
        arg1 = value11;
        word0 = value8;
        goto done32;
    }
    indirect1423(value11, value8, arg3, arg4, arg5, arg6, arg7);
    arg5 = value13;
    arg4 = value14;
    arg3 = value11;
    word0 = value9;
done32:;
    arg2 = word0;
    if (arg5) goto repeat4;
    goto done2;
done5:;
    if (arg2 == arg3) goto done2;
    value10 = 0u;
    arg4 = arg6;
    value8 = arg2;
    do {
        store<U64>(arg4, 0, load<U64>(value8, 0));
        recordwriters432((arg4 + 8u), (value8 + 8u));
        store<U32>(arg4, 308, load<U32>(value8, 308));
        store<U64>(arg4, 300, load<U64>(value8, 300));
        store<U64>(arg4, 292, load<U64>(value8, 292));
        store<U64>(arg4, 284, load<U64>(value8, 284));
        arg5 = load<U32>(value8, 312);
        store<U32>(value8, 312, 0u);
        store<U32>(arg4, 312, arg5);
        store<U64>(arg4, 320, load<U64>(value8, 320));
        store<U64>(arg4, 328, load<U64>(value8, 328));
        store<U64>(arg4, 336, load<U64>(value8, 336));
        store<U64>(arg4, 344, load<U64>(value8, 344));
        store<U64>(arg4, 352, load<U64>(value8, 352));
        store<U64>(arg4, 360, load<U64>(value8, 360));
        store<U64>(arg4, 368, load<U64>(value8, 368));
        store<U64>(arg4, 376, load<U64>(value8, 376));
        arg4 = arg4 + 384u;
        ++value10;
        value8 = value8 + 384u;
        word0 = value8;
    } while (word0 != arg3);
    if (arg4 == arg6) goto done3;
    do {
        value8 = arg3;
        if (arg1 == arg2) {
            do {
                arg1 = value8 - 384u;
                arg2 = arg4 - 384u;
                store<U64>(arg1, 0, load<U64>(arg2, 0));
                word0 = indirect518((value8 - 376u), (arg4 - 376u));
                store<U32>(arg1, 308, load<U32>(arg2, 308));
                store<U64>(arg1, 300, load<U64>(arg2, 300));
                store<U64>(arg1, 292, load<U64>(arg2, 292));
                store<U64>(arg1, 284, load<U64>(arg2, 284));
                arg3 = load<U32>(arg2, 312);
                store<U32>(arg2, 312, 0u);
                arg4 = load<U32>(arg1, 312);
                store<U32>(arg1, 312, arg3);
                if (arg4) {
                    word0 = arg4;
                    word1 = load<U32>(arg4, 0);
                    word1 = load<U32>(word1, 4);
                    reinterpret_cast<void(*)(U32)>(word1)(word0);
                }
                arg3 = value8 - 384u;
                store<U64>(arg3, 376, load<U64>(arg2, 376));
                store<U64>(arg3, 368, load<U64>(arg2, 368));
                store<U64>(arg3, 360, load<U64>(arg2, 360));
                store<U64>(arg3, 352, load<U64>(arg2, 352));
                store<U64>(arg3, 344, load<U64>(arg2, 344));
                store<U64>(arg3, 336, load<U64>(arg2, 336));
                store<U64>(arg3, 328, load<U64>(arg2, 328));
                store<U64>(arg3, 320, load<U64>(arg2, 320));
                value8 = arg1;
                arg4 = arg2;
                word0 = arg4;
            } while (word0 != arg6);
            goto done3;
        }
        arg3 = value8 - 384u;
        value7 = arg2 - 384u;
        word0 = load<U32>(value7, 4);
        value9 = arg4 - 384u;
        word0 = word0 < load<U32>(value9, 4);
        arg5 = load<U8>(value9, 376);
        arg7 = U32(arg5 == 255u) ? 4294967295u : arg5;
        arg5 = load<U8>(value7, 376);
        arg5 = U32(arg5 == 255u) ? 4294967295u : arg5;
        word1 = arg7 < arg5;
        if (U32(U32(arg5 == arg7) ? word0 : word1) == 1u) {
            store<U64>(arg3, 0, load<U64>(value7, 0));
            word0 = indirect518((value8 - 376u), (arg2 - 376u));
            store<U32>(arg3, 308, load<U32>(value7, 308));
            store<U64>(arg3, 300, load<U64>(value7, 300));
            store<U64>(arg3, 292, load<U64>(value7, 292));
            store<U64>(arg3, 284, load<U64>(value7, 284));
            arg5 = load<U32>((value7 + 312u), 0u);
            store<U32>(value7, 312, 0u);
            value12 = load<U32>((arg3 + 312u), 0u);
            store<U32>(arg3, 312, arg5);
            value11 = arg2;
            value9 = arg4;
            arg2 = value7;
            if (value12) goto done40;
            goto done39;
        }
        store<U64>(arg3, 0, load<U64>(value9, 0));
        word0 = indirect518((value8 - 376u), (arg4 - 376u));
        store<U32>(arg3, 308, load<U32>(value9, 308));
        store<U64>(arg3, 300, load<U64>(value9, 300));
        store<U64>(arg3, 292, load<U64>(value9, 292));
        store<U64>(arg3, 284, load<U64>(value9, 284));
        arg5 = load<U32>((value9 + 312u), 0u);
        store<U32>(value9, 312, 0u);
        value12 = load<U32>((arg3 + 312u), 0u);
        store<U32>(arg3, 312, arg5);
        value11 = arg4;
        value7 = arg2;
        arg4 = value9;
        if (!value12) goto done39;
    done40:;
        word0 = value12;
        word1 = load<U32>(value12, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        arg2 = value7;
        arg4 = value9;
    done39:;
        arg7 = value8 - 384u;
        arg5 = value11 - 384u;
        store<U64>(arg7, 376, load<U64>(arg5, 376));
        store<U64>(arg7, 368, load<U64>(arg5, 368));
        store<U64>(arg7, 360, load<U64>(arg5, 360));
        store<U64>(arg7, 352, load<U64>(arg5, 352));
        store<U64>(arg7, 344, load<U64>(arg5, 344));
        store<U64>(arg7, 336, load<U64>(arg5, 336));
        store<U64>(arg7, 328, load<U64>(arg5, 328));
        store<U64>(arg7, 320, load<U64>(arg5, 320));
    } while (arg4 != arg6);
done3:;
    if (!arg6) goto done2;
    arg1 = 0u;
    do {
        arg6 = indirect908(arg6) + 384u;
        ++arg1;
        word0 = arg1;
    } while (word0 != value10);
done2:;
}

// 原函式 1426
void indirect1426(U32 arg1, F32 arg2, F32 arg3, F32 arg4) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 word0, word1, word2, word3;
    F64 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, decimal0;
    F64 decimal1;
    F64 minimum;
    F64 minimum2;
    F32 value15 = 0, value16 = 0;
    U64 value17 = 0;
    frame = clientmem::pushframe(192);
    store<F32>(frame, 180, arg2);
    value7 = arg1 + 320u;
repeat3:;
    value5 = 0u;
    value6 = load<U32>(arg1, 4);
    if (value6 == 4294967295u) goto done4;
    if (!load<U8>(clientmem::worldactive, 0)) goto done4;
    if (!load<U32>(5440920u, 0)) goto done4;
    word0 = load<U32>(5440928u, 0);
    value8 = load<U32>(word0, 0);
    if (!value8) goto done4;
    value8 = load<U32>(value8, 12);
    if (!value8) goto done4;
    if (value6 > 19u) goto done4;
    word0 = load<U32>(value8, 68) + (value6 << 1);
    value5 = U32(load<U16>(word0, 52));
done4:;
    store<U16>(frame, 184, value5);
    store<U32>(frame, 88, arg1);
    store<U32>(frame, 72, arg1);
    store<U32>(frame, 64, arg1);
    store<U32>(frame, 52, arg1);
    store<U32>(frame, 40, arg1);
    store<U32>(frame, 32, arg1);
    store<U32>(frame, 20, arg1);
    value5 = frame + 180u;
    store<U32>(frame, 100, value5);
    store<U32>(frame, 96, value5);
    store<U32>(frame, 92, value5);
    value6 = frame + 184u;
    store<U32>(frame, 84, value6);
    store<U32>(frame, 80, value5);
    store<U32>(frame, 76, value6);
    store<U32>(frame, 68, value5);
    store<U32>(frame, 60, value6);
    store<U32>(frame, 56, value6);
    store<U32>(frame, 48, value5);
    store<U32>(frame, 44, value6);
    store<U32>(frame, 36, value5);
    store<U32>(frame, 28, value6);
    store<U32>(frame, 24, value5);
    store<U32>(frame, 16, value6);
    value5 = load<U8>(arg1, 376);
    if (value5 == 255u) goto done2;
    store<U32>(frame, 8, (frame + 16u));
    word0 = frame + 104u;
    word1 = frame + 8u;
    word2 = value7;
    word3 = load<U32>(((value5 << 2) + 4428708u), 0u);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    if (load<U8>(frame, 168)) {
        store<U64>(value7, 0, load<U64>(frame, 104));
        store<U64>(value7, 56, load<U64>(frame, 160));
        store<U64>(value7, 48, load<U64>(frame, 152));
        store<U64>(value7, 40, load<U64>(frame, 144));
        store<U64>(value7, 32, load<U64>(frame, 136));
        store<U64>(value7, 24, load<U64>(frame, 128));
        store<U64>(value7, 16, load<U64>(frame, 120));
        store<U64>(value7, 8, load<U64>(frame, 112));
        goto repeat3;
    }
    value5 = load<U8>(arg1, 376);
    if (value5 == 255u) goto done2;
    store<U32>(frame, 16, (frame + 104u));
    word2 = load<U32>(((value5 << 2) + 4428744u), 0u);
    value15 = reinterpret_cast<F32(*)(U32, U32)>(word2)((frame + 16u), value7);
    value16 = load<F32>(arg1, 296);
    store<U32>(frame, 104, arg1);
    value5 = load<U8>(arg1, 376);
    if (value5 == 255u) goto done2;
    store<U32>(frame, 16, (frame + 104u));
    arg2 = 90.0f;
    word2 = load<U32>(((value5 << 2) + 4428868u), 0u);
    value8 = reinterpret_cast<U32(*)(U32, U32)>(word2)((frame + 16u), value7);
    switch ((value8 + 2u)) {
        case 0: goto done8;
        case 1: goto done6;
        default: goto done7;
    }
done8:;
    arg2 = 40.0f;
    goto done6;
done7:;
    value5 = 0u;
    if (!load<U8>(clientmem::worldactive, 0)) goto done9;
    if (!load<U32>(5440920u, 0)) goto done9;
    word0 = load<U32>(5440928u, 0);
    value6 = load<U32>(word0, 0);
    if (!value6) goto done9;
    value6 = load<U32>(value6, 12);
    if (!value6) goto done9;
    value5 = 10u;
    value9 = load<U32>(value6, 68);
    value6 = load<U8>(value9, 34);
    if ((value6 & 8u)) goto done9;
    value5 = 9u;
    if ((value6 & 4u)) goto done9;
    value5 = 8u;
    if ((value6 & 2u)) goto done9;
    value5 = 7u;
    if ((value6 & 1u)) goto done9;
    word2 = S32(load<S8>(value9, 33)) >= 0;
    value5 = word2 ? 5u : 6u;
done9:;
    arg2 = U32(value5 > value8) ? 70.0f : 50.0f;
done6:;
    store<F32>(frame, 104, arg2);
    store<U32>(frame, 8, (frame + 104u));
    value5 = load<U8>(arg1, 376);
    if (value5 == 255u) goto done2;
    store<U32>(frame, 16, (frame + 8u));
    value10 = 1.0;
    word2 = load<U32>(((value5 << 2) + 4428780u), 0u);
    value13 = F64((reinterpret_cast<F32(*)(U32, U32)>(word2)((frame + 16u), value7)));
    value12 = F64(value16);
    decimal0 = value13 - value12;
    value11 = F64(value15);
    if (!U32(value11 > 0.99999)) {
        decimal1 = (recordwriters543((1.0 - value11))) * 0.06;
        decimal1 = decimal1 * F64(load<F32>(frame, 180));
        value10 = -expmone(decimal1);
    }
    minimum = __builtin_wasm_min_f64(value10, 1.0);
    value14 = U32(value10 < 0.0) ? 0.0 : minimum;
    value10 = (decimal0 * value14) + value12;
    if (!U32(value14 > 0.0)) goto done12;
    if (value10 != value12) goto done12;
    value10 = nextfloat(value12, value13);
done12:;
    store<F32>(arg1, 296, F32(value10));
    store<U32>(frame, 104, arg1);
    value5 = load<U8>(arg1, 376);
    if (value5 == 255u) goto done2;
    value6 = frame + 104u;
    store<U32>(frame, 16, value6);
    word3 = load<U32>(((value5 << 2) + 4428868u), 0u);
    value8 = reinterpret_cast<U32(*)(U32, U32)>(word3)((frame + 16u), value7);
    browserhooks1183(value6, value8, arg3, arg4);
    if (!load<U8>(arg1, 292)) goto done13;
    value5 = 0u;
    if (!load<U8>(clientmem::worldactive, 0)) goto done14;
    if (!load<U32>(5440920u, 0)) goto done14;
    word0 = load<U32>(5440928u, 0);
    value6 = load<U32>(word0, 0);
    if (!value6) goto done14;
    value6 = load<U32>(value6, 12);
    if (!value6) goto done14;
    value5 = 20u;
    value9 = load<U32>(value6, 68);
    value6 = load<U8>(value9, 34);
    if ((value6 & 8u)) goto done14;
    value5 = 18u;
    if ((value6 & 4u)) goto done14;
    value5 = 16u;
    if ((value6 & 2u)) goto done14;
    value5 = 14u;
    if ((value6 & 1u)) goto done14;
    word2 = S32(load<S8>(value9, 33)) >= 0;
    value5 = word2 ? 10u : 12u;
done14:;
    if (value8 == 4294967294u) goto done13;
    if (value5 > value8) goto done13;
    store<U64>(frame, 104, load<U64>(arg1, 284));
done13:;
    value5 = frame + 104u;
    store<U32>(frame, 24, value5);
    store<U32>(frame, 20, value5);
    store<U32>(frame, 16, value5);
    value5 = load<U8>(arg1, 376);
    if (value5 == 255u) goto done2;
    store<U32>(frame, 184, (frame + 16u));
    word0 = frame + 8u;
    word1 = frame + 184u;
    word2 = value7;
    word3 = load<U32>(((value5 << 2) + 4428816u), 0u);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    if (load<U8>(arg1, 292)) {
        arg2 = load<F32>(arg1, 288);
        arg3 = load<F32>(arg1, 284);
        arg4 = load<F32>(frame, 12);
        value15 = load<F32>(frame, 8);
        value10 = 1.0;
        if (!U32(value11 > 0.99999)) {
            decimal0 = (recordwriters543((1.0 - value11))) * 0.06;
            decimal0 = decimal0 * F64(load<F32>(frame, 180));
            value10 = -expmone(decimal0);
        }
        value13 = F64(value15);
        value11 = F64(arg3);
        minimum2 = __builtin_wasm_min_f64(value10, 1.0);
        value12 = U32(value10 < 0.0) ? 0.0 : minimum2;
        value10 = ((value13 - value11) * value12) + value11;
        value5 = value12 > 0.0;
        if (!value5) goto done18;
        if (value10 != value11) goto done18;
        value10 = nextfloat(value11, value13);
    done18:;
        value13 = F64(arg4);
        value11 = F64(arg2);
        value12 = ((value13 - value11) * value12) + value11;
        if (!value5) goto done19;
        if (value11 != value12) goto done19;
        value12 = nextfloat(value11, value13);
    done19:;
        store<F32>(arg1, 288, F32(value12));
        store<F32>(arg1, 284, F32(value10));
        goto done15;
    }
    value17 = load<U64>(frame, 8);
    store<U8>(arg1, 292, 1u);
    store<U64>(arg1, 284, value17);
done15:;
    clientmem::popframe(frame, 192);
    return;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

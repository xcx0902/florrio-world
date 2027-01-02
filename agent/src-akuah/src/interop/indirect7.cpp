#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"

// 原函式 3726
void indirect3726(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(6490292u, 0);
    input = load<U32>(6490284u, 0);
    if (input) {
        value5 = value3 + (input << 5);
        value6 = load<U64>(4429136u, 0);
        do {
            value1 = load<U32>(value3, 8);
            value4 = load<U32>(value3, 0);
            if (value4) {
                input = value1;
                if (value4 & 1u) {
                    input = load<U8>(value1, 52);
                    if (input != 255u) {
                        store<U64>(frame, 8, value6);
                        word0 = frame;
                        word1 = value1 + 4u;
                        word2 = load<U32>(((frame + 8u) + (input << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value1, 52, 255u);
                    input = value1 + 56u;
                }
                if ((value4 - 1u) & 536870911u) {
                    value1 = value1 + (value4 * 56u);
                    do {
                        value4 = load<U8>(input, 52);
                        if (value4 != 255u) {
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = input + 4u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(input, 52, 255u);
                        value4 = load<U8>(input, 108);
                        if (value4 != 255u) {
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = input + 60u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(input, 108, 255u);
                        input = input + 112u;
                        word0 = input;
                    } while (word0 != value1);
                }
                value1 = load<U32>(value3, 8);
            }
            store<U32>(value3, 0, 0u);
            freeblock(value1);
            value3 = value3 + 32u;
            word0 = value3;
        } while (word0 != value5);
        value3 = load<U32>(6490292u, 0);
    }
    store<U32>(6490284u, 0, 0u);
    freeblock(value3);
    clientmem::popframe(frame, 16);
}

// 原函式 3727
void indirect3727(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(6490272u, 0);
    input = load<U32>(6490264u, 0);
    if (input) {
        value5 = value3 + (input << 5);
        value6 = load<U64>(4429136u, 0);
        do {
            value1 = load<U32>(value3, 8);
            value4 = load<U32>(value3, 0);
            if (value4) {
                input = value1;
                if (value4 & 1u) {
                    input = load<U8>(value1, 52);
                    if (input != 255u) {
                        store<U64>(frame, 8, value6);
                        word0 = frame;
                        word1 = value1 + 4u;
                        word2 = load<U32>(((frame + 8u) + (input << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value1, 52, 255u);
                    input = value1 + 56u;
                }
                if ((value4 - 1u) & 536870911u) {
                    value1 = value1 + (value4 * 56u);
                    do {
                        value4 = load<U8>(input, 52);
                        if (value4 != 255u) {
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = input + 4u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(input, 52, 255u);
                        value4 = load<U8>(input, 108);
                        if (value4 != 255u) {
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = input + 60u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(input, 108, 255u);
                        input = input + 112u;
                        word0 = input;
                    } while (word0 != value1);
                }
                value1 = load<U32>(value3, 8);
            }
            store<U32>(value3, 0, 0u);
            freeblock(value1);
            value3 = value3 + 32u;
            word0 = value3;
        } while (word0 != value5);
        value3 = load<U32>(6490272u, 0);
    }
    store<U32>(6490264u, 0, 0u);
    freeblock(value3);
    clientmem::popframe(frame, 16);
}

// 原函式 3728
void indirect3728(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(6490252u, 0);
    input = load<U32>(6490244u, 0);
    if (input) {
        value5 = value3 + (input << 5);
        value6 = load<U64>(4429136u, 0);
        do {
            value1 = load<U32>(value3, 8);
            value4 = load<U32>(value3, 0);
            if (value4) {
                input = value1;
                if (value4 & 1u) {
                    input = load<U8>(value1, 52);
                    if (input != 255u) {
                        store<U64>(frame, 8, value6);
                        word0 = frame;
                        word1 = value1 + 4u;
                        word2 = load<U32>(((frame + 8u) + (input << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value1, 52, 255u);
                    input = value1 + 56u;
                }
                if ((value4 - 1u) & 536870911u) {
                    value1 = value1 + (value4 * 56u);
                    do {
                        value4 = load<U8>(input, 52);
                        if (value4 != 255u) {
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = input + 4u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(input, 52, 255u);
                        value4 = load<U8>(input, 108);
                        if (value4 != 255u) {
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = input + 60u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(input, 108, 255u);
                        input = input + 112u;
                        word0 = input;
                    } while (word0 != value1);
                }
                value1 = load<U32>(value3, 8);
            }
            store<U32>(value3, 0, 0u);
            freeblock(value1);
            value3 = value3 + 32u;
            word0 = value3;
        } while (word0 != value5);
        value3 = load<U32>(6490252u, 0);
    }
    store<U32>(6490244u, 0, 0u);
    freeblock(value3);
    clientmem::popframe(frame, 16);
}

// 原函式 3729
void indirect3729(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(6490572u, 0);
    input = load<U32>(6490564u, 0);
    if (input) {
        value5 = value3 + (input << 5);
        value6 = load<U64>(4429136u, 0);
        do {
            value1 = load<U32>(value3, 8);
            value4 = load<U32>(value3, 0);
            if (value4) {
                input = value1;
                if (value4 & 1u) {
                    input = load<U8>(value1, 52);
                    if (input != 255u) {
                        store<U64>(frame, 8, value6);
                        word0 = frame;
                        word1 = value1 + 4u;
                        word2 = load<U32>(((frame + 8u) + (input << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value1, 52, 255u);
                    input = value1 + 56u;
                }
                if ((value4 - 1u) & 536870911u) {
                    value1 = value1 + (value4 * 56u);
                    do {
                        value4 = load<U8>(input, 52);
                        if (value4 != 255u) {
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = input + 4u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(input, 52, 255u);
                        value4 = load<U8>(input, 108);
                        if (value4 != 255u) {
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = input + 60u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(input, 108, 255u);
                        input = input + 112u;
                        word0 = input;
                    } while (word0 != value1);
                }
                value1 = load<U32>(value3, 8);
            }
            store<U32>(value3, 0, 0u);
            freeblock(value1);
            value3 = value3 + 32u;
            word0 = value3;
        } while (word0 != value5);
        value3 = load<U32>(6490572u, 0);
    }
    store<U32>(6490564u, 0, 0u);
    freeblock(value3);
    clientmem::popframe(frame, 16);
}

// 原函式 3731
void indirect3731(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(6490552u, 0);
    input = load<U32>(6490544u, 0);
    if (input) {
        value5 = value3 + (input << 5);
        value6 = load<U64>(4429136u, 0);
        do {
            value1 = load<U32>(value3, 8);
            value4 = load<U32>(value3, 0);
            if (value4) {
                input = value1;
                if (value4 & 1u) {
                    input = load<U8>(value1, 52);
                    if (input != 255u) {
                        store<U64>(frame, 8, value6);
                        word0 = frame;
                        word1 = value1 + 4u;
                        word2 = load<U32>(((frame + 8u) + (input << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value1, 52, 255u);
                    input = value1 + 56u;
                }
                if ((value4 - 1u) & 536870911u) {
                    value1 = value1 + (value4 * 56u);
                    do {
                        value4 = load<U8>(input, 52);
                        if (value4 != 255u) {
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = input + 4u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(input, 52, 255u);
                        value4 = load<U8>(input, 108);
                        if (value4 != 255u) {
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = input + 60u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(input, 108, 255u);
                        input = input + 112u;
                        word0 = input;
                    } while (word0 != value1);
                }
                value1 = load<U32>(value3, 8);
            }
            store<U32>(value3, 0, 0u);
            freeblock(value1);
            value3 = value3 + 32u;
            word0 = value3;
        } while (word0 != value5);
        value3 = load<U32>(6490552u, 0);
    }
    store<U32>(6490544u, 0, 0u);
    freeblock(value3);
    clientmem::popframe(frame, 16);
}

// 原函式 3734
void indirect3734(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(6489588u, 0);
    input = load<U32>(6489580u, 0);
    if (input) {
        value5 = value3 + (input << 5);
        value6 = load<U64>(4429136u, 0);
        do {
            value1 = load<U32>(value3, 8);
            value4 = load<U32>(value3, 0);
            if (value4) {
                input = value1;
                if (value4 & 1u) {
                    input = load<U8>(value1, 52);
                    if (input != 255u) {
                        store<U64>(frame, 8, value6);
                        word0 = frame;
                        word1 = value1 + 4u;
                        word2 = load<U32>(((frame + 8u) + (input << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value1, 52, 255u);
                    input = value1 + 56u;
                }
                if ((value4 - 1u) & 536870911u) {
                    value1 = value1 + (value4 * 56u);
                    do {
                        value4 = load<U8>(input, 52);
                        if (value4 != 255u) {
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = input + 4u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(input, 52, 255u);
                        value4 = load<U8>(input, 108);
                        if (value4 != 255u) {
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = input + 60u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(input, 108, 255u);
                        input = input + 112u;
                        word0 = input;
                    } while (word0 != value1);
                }
                value1 = load<U32>(value3, 8);
            }
            store<U32>(value3, 0, 0u);
            freeblock(value1);
            value3 = value3 + 32u;
            word0 = value3;
        } while (word0 != value5);
        value3 = load<U32>(6489588u, 0);
    }
    store<U32>(6489580u, 0, 0u);
    freeblock(value3);
    clientmem::popframe(frame, 16);
}

// 原函式 3748
void indirect3748(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(6474372u, 0);
    if (!input) goto done2;
    value1 = load<U32>(input, 4);
    store<U32>(input, 4, (value1 - 1u));
    if (value1) goto done2;
    word0 = input;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(input);
done2:;
}

// 原函式 3761
void indirect3761(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    input = load<U32>(6278016u, 0);
    if (!input) goto done2;
    value1 = load<U32>(input, 4);
    store<U32>(input, 4, (value1 - 1u));
    if (value1 != 1u) goto done2;
    word0 = input;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done2:;
    input = load<U32>(6278012u, 0);
    store<U32>(6278012u, 0, 0u);
    if (input) {
        value1 = load<U32>(input, 48);
        if (value1) {
            freeblock(value1);
        }
        value1 = load<U32>(input, 32);
        if (value1) {
            freeblock(value1);
        }
        value1 = load<U32>(input, 0);
        if (!value1) goto done6;
        value2 = load<U32>(value1, 0);
        store<U32>(value1, 0, (value2 - 1u));
        if (value2 != 1u) goto done6;
        indirect371((value1 + 4u));
        freeblock(value1);
    done6:;
        freeblock(input);
    }
}

// 原函式 3763
void indirect3763(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(6277568u, 0);
    if (input == 6277552u) {
        word0 = load<U32>(6277552u, 0) + 16u;
        goto done3;
    }
    if (input) {
        word0 = load<U32>(input, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = input;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(6277536u, 0, 0u);
    freeblock(load<U32>(6277544u, 0));
}

// 原函式 3788
U32 indirect3788(U32 arg1, U32 arg2) {
    U32 word2;
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 36);
    return reinterpret_cast<U32(*)(U32, U32)>(word2)(arg1, arg2);
}

// 原函式 3789
void indirect3789(U32 input) {
    U32 word0, word1;
    if (load<U8>(input, 944)) {
        store<U8>(input, 944, 0u);
    }
    if (load<U8>(input, 764)) {
        store<U8>(input, 764, 0u);
    }
    input = load<U32>(input, 780);
    word0 = input;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 16);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
}

// 原函式 3792
void indirect3792(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4430016u);
    value1 = load<U32>(input, 676);
    if (!value1) goto done2;
    value2 = load<U32>(value1, 4);
    store<U32>(value1, 4, (value2 - 1u));
    if (value2) goto done2;
    word0 = value1;
    word1 = load<U32>(value1, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(value1);
done2:;
    word0 = owners370((input + 40u));
    freeblock(input);
}

// 原函式 3793
U32 indirect3793(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4430016u);
    value1 = load<U32>(input, 676);
    if (!value1) goto done2;
    value2 = load<U32>(value1, 4);
    store<U32>(value1, 4, (value2 - 1u));
    if (value2) goto done2;
    word0 = value1;
    word1 = load<U32>(value1, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(value1);
done2:;
    word0 = owners370((input + 40u));
    return input;
}

// 原函式 3794
void indirect3794(U32 input) {
    U32 word0, word1;
    input = load<U32>(input, 4);
    word0 = load<U32>(input, 24);
    word0 = word0 + (load<U32>(input, 32) << 5);
    input = load<U32>(word0, 24);
    word0 = input;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 16);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
}

// 原函式 3795
void indirect3795(U32 arg1, U32 arg2) {
    U32 word0, word1, word2;
    arg1 = load<U32>(arg1, 4);
    word0 = load<U32>(arg1, 24);
    word0 = word0 + (load<U32>(arg1, 32) << 5);
    arg1 = load<U32>(word0, 24);
    word0 = arg1;
    word1 = arg2;
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 12);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
}

// 原函式 3796
void indirect3796(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0, word1, word2, word3;
    word0 = arg1;
    arg1 = load<U32>(arg2, 4);
    word1 = load<U32>(arg1, 24);
    word1 = word1 + (load<U32>(arg1, 32) << 5);
    arg1 = load<U32>(word1, 24);
    word1 = arg1;
    word2 = arg3;
    word3 = load<U32>(arg1, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
}

// 原函式 3797
void indirect3797(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4430044u);
    value1 = load<U32>(input, 8);
    if (!value1) goto done2;
    value2 = load<U32>(value1, 4);
    store<U32>(value1, 4, (value2 - 1u));
    if (value2) goto done2;
    word0 = value1;
    word1 = load<U32>(value1, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(value1);
done2:;
    freeblock(input);
}

// 原函式 3798
U32 indirect3798(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4430044u);
    value1 = load<U32>(input, 8);
    if (!value1) goto done2;
    value2 = load<U32>(value1, 4);
    store<U32>(value1, 4, (value2 - 1u));
    if (value2) goto done2;
    word0 = value1;
    word1 = load<U32>(value1, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(value1);
done2:;
    return input;
}

// 原函式 3802
void indirect3802(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4430100u);
    value1 = load<U32>(input, 684);
    if (!value1) goto done2;
    value2 = load<U32>(value1, 4);
    store<U32>(value1, 4, (value2 - 1u));
    if (value2) goto done2;
    word0 = value1;
    word1 = load<U32>(value1, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(value1);
done2:;
    word0 = owners370((input + 32u));
    freeblock(input);
}

// 原函式 3803
U32 indirect3803(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4430100u);
    value1 = load<U32>(input, 684);
    if (!value1) goto done2;
    value2 = load<U32>(value1, 4);
    store<U32>(value1, 4, (value2 - 1u));
    if (value2) goto done2;
    word0 = value1;
    word1 = load<U32>(value1, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(value1);
done2:;
    word0 = owners370((input + 32u));
    return input;
}

// 原函式 3804
U32 indirect3804(U32 input) {
    U32 value1 = 0, word0, word1;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 64);
    value1 = reinterpret_cast<U32(*)(U32)>(word1)(input);
    word0 = value1;
    if (word0 < 2u) {
        word0 = value1;
        goto done2;
    }
    if (U32(load<U8>(input, 16)) & 32u) {
        word0 = 0u;
        ++value1;
        word1 = value1;
        if (word1 < 2u) goto done2;
    }
    word0 = value1 + ((U32(load<U8>(input, 17)) >> 2) & 1u);
done2:;
    value1 = word0;
    return (value1 + U32(load<U8>(input, 20)));
}

// 原函式 3815
void indirect3815(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0, word1;
    if (load<U8>((input + 3416u), 0u)) {
        store<U8>(input, 3416, 0u);
    }
    if (load<U8>((input + 3296u), 0u)) {
        store<U8>(input, 3296, 0u);
    }
    if (load<U8>(input, 160)) {
        store<U8>(input, 160, 0u);
    }
    value1 = load<U32>(input, 108);
    if (load<U8>(value1, 6720)) {
        store<U8>(value1, 6720, 0u);
    }
    value3 = load<U8>(value1, 0);
    if (!value3) goto done6;
    value1 = value1 + 4u;
    value2 = value1;
    word0 = value2;
    value6 = value3 & 3u;
    if (value6) {
        value2 = value1;
        do {
            value4 = load<U32>(value2, 0);
            word0 = value4;
            word1 = load<U32>(value4, 0);
            word1 = load<U32>(word1, 16);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            value2 = value2 + 4u;
            ++value5;
            word0 = value5;
        } while (word0 != value6);
    }
    if (((value3 - 1u) & 1073741823u) < 3u) goto done6;
    value4 = value1 + (value3 << 2);
    do {
        value1 = load<U32>(value2, 0);
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 16);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        value1 = load<U32>(value2, 4);
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 16);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        value1 = load<U32>(value2, 8);
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 16);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        value1 = load<U32>(value2, 12);
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 16);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        value2 = value2 + 16u;
        word0 = value2;
    } while (word0 != value4);
done6:;
    if (load<U8>((input + 3128u), 0u)) {
        store<U8>(input, 3128, 0u);
    }
}

// 原函式 3823
void indirect3823(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(5401420u, 0);
    if (!input) goto done2;
    value1 = load<U32>(input, 4);
    store<U32>(input, 4, (value1 - 1u));
    if (value1) goto done2;
    word0 = input;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(input);
done2:;
}

// 原函式 3840
void indirect3840(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(5773964u, 0);
    if (!input) goto done2;
    value1 = load<U32>(input, 4);
    store<U32>(input, 4, (value1 - 1u));
    if (value1) goto done2;
    word0 = input;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(input);
done2:;
}

// 原函式 3853
void indirect3853(U32 input) {
    U32 word0, word1;
    U32 worldactive2;
    if (load<U8>(input, 336)) {
        store<U8>(input, 336, 0u);
    }
    if (load<U8>(input, 216)) {
        store<U8>(input, 216, 0u);
    }
    if (!load<U8>(6474772u, 0)) {
        store<U8>(6474772u, 0, 1u);
        store<U32>(6474764u, 0, 4429932u);
    }
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    input = load<U32>((worldactive2 ? clientmem::worldbase : 0u), 1396u);
    if (load<U8>((input + 24824u), 0u)) {
        word0 = load<U32>((input + 24820u), 0u);
        goto done5;
    }
    word0 = 6474764u;
done5:;
    input = word0;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 16);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
}

// 原函式 3855
void indirect3855(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, word0, word1;
    U32 word2;
    U32 worldactive2;
    U32 worldactive3;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    F32 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0;
    F32 value24 = 0, value25 = 0, value26 = 0, real0, real1, real2;
    F32 real3;
    U64 value27 = 0;
    frame = clientmem::pushframe(256);
    buffers2197((frame + 104u), (arg1 + 4u), arg2);
    value21 = load<F32>(arg1, 232);
    value2 = load<U32>(arg2, 24);
    store<U64>(frame, 24, load<U64>(value2, 16));
    store<U64>(frame, 16, load<U64>(value2, 8));
    store<U64>(frame, 8, load<U64>(value2, 0));
    value4 = load<U32>(arg1, 228);
    switch ((value4 - 1u)) {
        case 0: goto done4;
        case 1: goto done3;
        default: goto done5;
    }
done5:;
    value7 = load<F32>(arg1, 272);
    real0 = 0.0f;
    goto done2;
done4:;
    value7 = load<F32>(arg1, 272);
    real0 = (value21 * 0.5f) - (value7 * 0.5f);
    goto done2;
done3:;
    value7 = load<F32>(arg1, 272);
    real0 = value21 - value7;
done2:;
    value15 = real0;
    store<U64>(frame, 120, load<U64>(arg2, 16));
    store<U64>(frame, 112, load<U64>(arg2, 8));
    store<U64>(frame, 104, load<U64>(arg2, 0));
    value14 = load<F32>(arg2, 32);
    value10 = load<F32>(arg2, 36);
    value22 = load<F32>(arg2, 40);
    value17 = load<F32>(arg2, 48);
    value16 = load<F32>(arg2, 28);
    value18 = load<F32>(arg2, 44);
    store<U64>(frame, 112, load<U64>(arg1, 264));
    store<U64>(frame, 104, load<U64>(arg1, 256));
    value9 = load<F32>(arg1, 260);
    value8 = load<F32>(arg1, 276);
    value6 = load<F32>(arg1, 256);
    store<U64>(frame, 48, load<U64>(frame, 120));
    store<U64>(frame, 40, load<U64>(frame, 112));
    store<U64>(frame, 32, load<U64>(frame, 104));
    value18 = value15 + value18;
    if (value16 > (value18 + (U32(value6 > value7) ? value7 : value6))) goto done6;
    value20 = value16 + value10;
    if (value20 < value18) goto done6;
    value17 = value17 + 0.0f;
    if (value14 > (value17 + (U32(value8 < value9) ? value8 : value9))) goto done6;
    value22 = value14 + value22;
    if (value22 < value17) goto done6;
    store<U8>(value2, 48, 1u);
    value8 = load<F32>(value2, 16);
    value7 = load<F32>(value2, 0);
    value6 = load<F32>(value2, 8);
    value10 = value6 * 0.0f;
    store<F32>(value2, 16, (value8 + ((value7 * value15) + value10)));
    value11 = load<F32>(value2, 20);
    value12 = value11 * 0.0f;
    value9 = load<F32>(value2, 4);
    value13 = load<F32>(value2, 12);
    store<F32>(value2, 12, (value12 + ((value9 * 0.0f) + value13)));
    value8 = value8 * 0.0f;
    store<F32>(value2, 8, (value8 + (value6 + (value7 * 0.0f))));
    store<F32>(value2, 0, (value8 + (value7 + value10)));
    value7 = value13 * 0.0f;
    store<F32>(value2, 20, (value11 + ((value9 * value15) + value7)));
    store<F32>(value2, 4, (value12 + (value9 + value7)));
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    value4 = load<U32>((worldactive2 ? clientmem::worldbase : 0u), 1396u);
    if (!U32(load<U8>((value4 + 24824u), 0u))) goto done7;
    if (!load<U8>(value4, 24808)) goto done7;
    value5 = arg1 + 8u;
    if (load<U8>(arg1, 216)) goto done8;
    store<U64>(frame, 120, 0ull);
    store<U64>(frame, 112, 0ull);
    store<U64>(frame, 104, 0ull);
    store<U64>((frame + 64u), 0u, load<U64>(frame, 40));
    store<U64>(frame, 56, load<U64>(frame, 32));
    store<U32>(frame, 100, 4294967295u);
    value4 = frame + 104u;
    store<U32>(frame, 92, value4);
    store<U32>(frame, 88, (frame + 56u));
    store<U32>(frame, 84, value4);
    store<U32>(frame, 80, (frame + 100u));
    store<U32>(frame, 248, (frame + 80u));
    recordwriters2196((frame + 248u), value5, (arg1 + 56u));
    word0 = copymemory((arg1 + 72u), value4, 144u);
    if (load<U8>(arg1, 216)) goto done8;
    store<U8>(arg1, 216, 1u);
done8:;
    value10 = load<F32>(arg1, 72);
    store<U64>(frame, 72, load<U64>(value2, 16));
    store<U64>((frame + 64u), 0u, load<U64>(value2, 8));
    store<U64>(frame, 56, load<U64>(value2, 0));
    value8 = load<F32>(arg1, 116);
    real0 = value16;
    value4 = load<U32>(arg1, 68);
    switch ((value4 - 1u)) {
        case 0: goto done12;
        case 1: goto done11;
        default: goto done13;
    }
done13:;
    value7 = load<F32>(arg1, 112);
    real1 = 0.0f;
    goto done10;
done12:;
    value7 = load<F32>(arg1, 112);
    real1 = (value10 * 0.5f) - (value7 * 0.5f);
    goto done10;
done11:;
    value7 = load<F32>(arg1, 112);
    real1 = value10 - value7;
done10:;
    value9 = real1;
    value6 = real1 + value18;
    real1 = value6;
    value11 = load<F32>(arg1, 96);
    real3 = value11;
    if (real0 > (real1 + (U32(value7 < value11) ? value7 : real3))) goto done9;
    if (value6 > value20) goto done9;
    value7 = load<F32>(arg1, 100);
    real2 = value7;
    if (value14 > ((U32(value7 > value8) ? value8 : real2) + value17)) goto done9;
    value6 = load<F32>(value2, 20);
    value7 = load<F32>(value2, 4);
    value11 = load<F32>(value2, 12);
    value13 = value11 * 0.0f;
    value8 = value6 + ((value7 * value9) + value13);
    store<F32>(value2, 20, value8);
    value19 = value6 * 0.0f;
    value6 = value19 + (value11 + (value7 * 0.0f));
    store<F32>(value2, 12, value6);
    value23 = load<F32>(value2, 16);
    value24 = value23 * 0.0f;
    value11 = load<F32>(value2, 0);
    value25 = load<F32>(value2, 8);
    value12 = value24 + ((value11 * 0.0f) + value25);
    store<F32>(value2, 8, value12);
    value7 = value19 + (value7 + value13);
    store<F32>(value2, 4, value7);
    value19 = value25 * 0.0f;
    value13 = value23 + ((value11 * value9) + value19);
    store<F32>(value2, 16, value13);
    value11 = value24 + (value11 + value19);
    store<F32>(value2, 0, value11);
    store<U64>(frame, 120, load<U64>(value2, 16));
    store<U64>(frame, 112, load<U64>(value2, 8));
    store<U64>(frame, 104, load<U64>(value2, 0));
    store<U8>(value2, 48, 1u);
    value19 = value7 * 0.0f;
    value23 = value6 * 0.0f;
    store<F32>(value2, 20, (value8 + (value19 + value23)));
    value24 = value11 * 0.0f;
    value25 = value12 * 0.0f;
    store<F32>(value2, 16, (value13 + (value24 + value25)));
    value8 = value8 * 0.0f;
    store<F32>(value2, 12, (value8 + (value19 + value6)));
    value6 = value13 * 0.0f;
    store<F32>(value2, 8, (value6 + (value24 + value12)));
    store<F32>(value2, 4, (value8 + (value7 + value23)));
    store<F32>(value2, 0, (value6 + (value11 + value25)));
    paths401(value5, value2);
    store<U64>(value2, 16, load<U64>(frame, 120));
    store<U64>(value2, 8, load<U64>(frame, 112));
    store<U64>(value2, 0, load<U64>(frame, 104));
    value12 = load<F32>(value2, 20);
    value7 = load<F32>(value2, 12);
    value8 = load<F32>(value2, 4);
    store<F32>(value2, 20, (value12 + ((value7 * -0.0f) - (value8 * value9))));
    value13 = load<F32>(value2, 16);
    value6 = load<F32>(value2, 8);
    value11 = load<F32>(value2, 0);
    store<F32>(value2, 16, (value13 + ((value6 * -0.0f) - (value11 * value9))));
    value9 = value12 * 0.0f;
    store<F32>(value2, 12, (value9 + (value7 + (value8 * 0.0f))));
    value12 = value13 * 0.0f;
    store<F32>(value2, 8, (value12 + (value6 + (value11 * 0.0f))));
    store<F32>(value2, 4, (value9 + (value8 + (value7 * 0.0f))));
    store<F32>(value2, 0, (value12 + (value11 + (value6 * 0.0f))));
    value4 = load<U32>(arg1, 68);
    value8 = load<F32>(arg1, 116);
done9:;
    value8 = value8 + 0.0f;
    value9 = load<F32>(arg1, 156);
    real0 = value16;
    switch ((value4 - 1u)) {
        case 0: goto done17;
        case 1: goto done16;
        default: goto done18;
    }
done18:;
    value6 = load<F32>(arg1, 152);
    real1 = 0.0f;
    goto done15;
done17:;
    value6 = load<F32>(arg1, 152);
    real1 = (value10 * 0.5f) - (value6 * 0.5f);
    goto done15;
done16:;
    value6 = load<F32>(arg1, 152);
    real1 = value10 - value6;
done15:;
    value7 = real1;
    value11 = real1 + value18;
    real1 = value11;
    value12 = load<F32>(arg1, 136);
    real3 = value12;
    if (real0 > (real1 + (U32(value6 < value12) ? value6 : real3))) goto done14;
    if (value11 > value20) goto done14;
    value6 = load<F32>(arg1, 140);
    real1 = U32(value6 > value9) ? value9 : value6;
    value6 = value17 + value8;
    real2 = value6;
    if (value14 > (real1 + real2)) goto done14;
    if (value6 > value22) goto done14;
    value12 = load<F32>(value2, 20);
    value9 = load<F32>(value2, 4);
    value6 = load<F32>(value2, 12);
    value11 = value12 + ((value9 * value7) + (value8 * value6));
    store<F32>(value2, 20, value11);
    value24 = value12 * 0.0f;
    value12 = value24 + (value6 + (value9 * 0.0f));
    store<F32>(value2, 12, value12);
    value25 = load<F32>(value2, 16);
    value26 = value25 * 0.0f;
    value13 = load<F32>(value2, 0);
    value19 = load<F32>(value2, 8);
    value23 = value26 + ((value13 * 0.0f) + value19);
    store<F32>(value2, 8, value23);
    value9 = value24 + (value9 + (value6 * 0.0f));
    store<F32>(value2, 4, value9);
    value6 = value25 + ((value13 * value7) + (value8 * value19));
    store<F32>(value2, 16, value6);
    value13 = value26 + (value13 + (value19 * 0.0f));
    store<F32>(value2, 0, value13);
    value4 = load<U32>(arg1, 56);
    store<U64>(frame, 120, load<U64>(value2, 16));
    store<U64>(frame, 112, load<U64>(value2, 8));
    store<U64>(frame, 104, load<U64>(value2, 0));
    store<U8>(value2, 48, 1u);
    value19 = value9 * 0.0f;
    value24 = value12 * 0.0f;
    store<F32>(value2, 20, (value11 + (value19 + value24)));
    value25 = value13 * 0.0f;
    value26 = value23 * 0.0f;
    store<F32>(value2, 16, (value6 + (value25 + value26)));
    value11 = value11 * 0.0f;
    store<F32>(value2, 12, (value11 + (value19 + value12)));
    value6 = value6 * 0.0f;
    store<F32>(value2, 8, (value6 + (value25 + value23)));
    store<F32>(value2, 4, (value11 + (value9 + value24)));
    store<F32>(value2, 0, (value6 + (value13 + value26)));
    paths401(value4, value2);
    store<U64>(value2, 16, load<U64>(frame, 120));
    store<U64>(value2, 8, load<U64>(frame, 112));
    store<U64>(value2, 0, load<U64>(frame, 104));
    store<U8>(value2, 48, 1u);
    value12 = load<F32>(value2, 20);
    value9 = load<F32>(value2, 4);
    value11 = -value7;
    value7 = load<F32>(value2, 12);
    store<F32>(value2, 20, (value12 + ((value9 * value11) - (value7 * value8))));
    value13 = load<F32>(value2, 16);
    value6 = load<F32>(value2, 0);
    real2 = value6 * value11;
    value11 = load<F32>(value2, 8);
    store<F32>(value2, 16, (value13 + (real2 - (value11 * value8))));
    value12 = value12 * 0.0f;
    store<F32>(value2, 12, (value12 + (value7 + (value9 * 0.0f))));
    value13 = value13 * 0.0f;
    store<F32>(value2, 8, (value13 + (value11 + (value6 * 0.0f))));
    store<F32>(value2, 4, (value12 + (value9 + (value7 * 0.0f))));
    store<F32>(value2, 0, (value13 + (value6 + (value11 * 0.0f))));
    value4 = load<U32>(arg1, 68);
    value9 = load<F32>(arg1, 156);
done14:;
    real0 = value16;
    switch ((value4 - 1u)) {
        case 0: goto done22;
        case 1: goto done21;
        default: goto done23;
    }
done23:;
    value6 = load<F32>(arg1, 192);
    real1 = 0.0f;
    goto done20;
done22:;
    value6 = load<F32>(arg1, 192);
    real1 = (value10 * 0.5f) - (value6 * 0.5f);
    goto done20;
done21:;
    value6 = load<F32>(arg1, 192);
    real1 = value10 - value6;
done20:;
    value7 = real1;
    value10 = real1 + value18;
    real1 = value10;
    value18 = load<F32>(arg1, 176);
    real3 = value18;
    if (real0 > (real1 + (U32(value6 < value18) ? value6 : real3))) goto done19;
    if (value10 > value20) goto done19;
    value6 = load<F32>(arg1, 196);
    value10 = load<F32>(arg1, 180);
    real1 = U32(value6 < value10) ? value6 : value10;
    value9 = value9 + value8;
    value8 = value17 + value9;
    real2 = value8;
    if (value14 > (real1 + real2)) goto done19;
    if (value8 > value22) goto done19;
    value10 = load<F32>(value2, 20);
    value8 = load<F32>(value2, 4);
    value6 = load<F32>(value2, 12);
    value16 = value10 + ((value8 * value7) + (value9 * value6));
    value14 = value10 * 0.0f;
    value10 = value14 + (value8 + (value6 * 0.0f));
    value18 = -value7;
    value8 = value14 + ((value8 * 0.0f) + value6);
    store<F32>(value2, 20, (value16 + ((value10 * value18) - (value8 * value9))));
    value14 = load<F32>(value2, 16);
    value6 = load<F32>(value2, 0);
    real2 = value6 * value7;
    value7 = load<F32>(value2, 8);
    value17 = value14 + (real2 + (value9 * value7));
    value20 = value14 * 0.0f;
    value14 = value20 + (value6 + (value7 * 0.0f));
    value7 = value20 + ((value6 * 0.0f) + value7);
    store<F32>(value2, 16, (value17 + ((value14 * value18) - (value7 * value9))));
    value9 = value16 * 0.0f;
    store<F32>(value2, 12, (value9 + ((value10 * 0.0f) + value8)));
    value6 = value17 * 0.0f;
    store<F32>(value2, 8, (value6 + ((value14 * 0.0f) + value7)));
    store<F32>(value2, 4, (value9 + (value10 + (value8 * 0.0f))));
    store<F32>(value2, 0, (value6 + (value14 + (value7 * 0.0f))));
done19:;
    store<U64>(value2, 0, load<U64>(frame, 56));
    store<U64>(value2, 16, load<U64>(frame, 72));
    store<U64>(value2, 8, (load<U64>((frame + 64u), 0u)));
    store<U8>(value2, 48, 1u);
done7:;
    value4 = load<U32>(arg2, 24);
    store<U8>(value4, 48, 1u);
    value10 = load<F32>(value4, 16);
    value7 = load<F32>(value4, 8);
    value9 = load<F32>(value4, 0);
    store<F32>(value4, 16, (value10 + ((value7 * -0.0f) - (value9 * value15))));
    value14 = load<F32>(value4, 20);
    value16 = value14 * 0.0f;
    value8 = load<F32>(value4, 4);
    value6 = load<F32>(value4, 12);
    store<F32>(value4, 12, (value16 + ((value8 * 0.0f) + value6)));
    value10 = value10 * 0.0f;
    store<F32>(value4, 8, (value10 + (value7 + (value9 * 0.0f))));
    store<F32>(value4, 0, (value10 + (value9 + (value7 * 0.0f))));
    store<F32>(value4, 20, (value14 + ((value6 * -0.0f) - (value8 * value15))));
    store<F32>(value4, 4, (value16 + (value8 + (value6 * 0.0f))));
    value8 = load<F32>(arg1, 276);
    value4 = load<U32>(arg1, 228);
done6:;
    value14 = load<F32>(arg2, 28);
    real0 = value14;
    switch ((value4 - 1u)) {
        case 0: goto done27;
        case 1: goto done26;
        default: goto done28;
    }
done28:;
    value9 = load<F32>(arg1, 312);
    real1 = 0.0f;
    goto done25;
done27:;
    value9 = load<F32>(arg1, 312);
    real1 = (value21 * 0.5f) - (value9 * 0.5f);
    goto done25;
done26:;
    value9 = load<F32>(arg1, 312);
    real1 = value21 - value9;
done25:;
    value7 = real1;
    value16 = real1 + load<F32>(arg2, 44);
    real1 = value16;
    value6 = load<F32>(arg1, 296);
    real3 = value6;
    if (real0 > (real1 + (U32(value6 > value9) ? value9 : real3))) goto done24;
    value12 = load<F32>(arg2, 36);
    if ((value14 + value12) < value16) goto done24;
    value21 = load<F32>(arg2, 32);
    real0 = value21;
    value9 = value8 + 0.0f;
    value18 = value9 + load<F32>(arg2, 48);
    real1 = value18;
    value8 = load<F32>(arg1, 316);
    real2 = value8;
    value6 = load<F32>(arg1, 300);
    real3 = value6;
    if (real0 > (real1 + (U32(value6 > value8) ? real2 : real3))) goto done24;
    value13 = load<F32>(arg2, 40);
    if ((value21 + value13) < value18) goto done24;
    value27 = load<U64>(arg2, 16);
    value4 = load<U32>(arg2, 60);
    arg1 = load<U32>(arg2, 24);
    value22 = load<F32>(arg1, 20);
    value19 = value22 * 0.0f;
    value15 = load<F32>(arg1, 4);
    value10 = load<F32>(arg1, 12);
    value8 = value19 + ((value15 * 0.0f) + value10);
    store<F32>((arg1 + 12u), 0u, value8);
    value11 = load<F32>(arg1, 16);
    value23 = value11 * 0.0f;
    value17 = load<F32>(arg1, 0);
    value20 = load<F32>(arg1, 8);
    value6 = value23 + ((value17 * 0.0f) + value20);
    store<F32>(arg1, 8, value6);
    value22 = value22 + ((value15 * value7) + (value9 * value10));
    store<F32>(arg1, 20, value22);
    value11 = value11 + ((value17 * value7) + (value9 * value20));
    store<F32>(arg1, 16, value11);
    value15 = value19 + (value15 + (value10 * 0.0f));
    store<F32>(arg1, 4, value15);
    value10 = value23 + (value17 + (value20 * 0.0f));
    store<F32>(arg1, 0, value10);
    store<U64>(frame, 72, load<U64>(arg1, 16));
    store<U64>((frame + 64u), 0u, load<U64>(arg1, 8));
    store<U64>(frame, 56, load<U64>(arg1, 0));
    store<U8>(arg1, 48, 1u);
    store<F32>(arg1, 20, (value22 + ((value15 * 30.0f) + (value8 * 30.0f))));
    store<F32>(arg1, 16, (value11 + ((value10 * 30.0f) + (value6 * 30.0f))));
    value17 = value22 * 0.0f;
    store<F32>(arg1, 12, (value17 + ((value15 * 0.0f) + value8)));
    value20 = value11 * 0.0f;
    store<F32>(arg1, 8, (value20 + ((value10 * 0.0f) + value6)));
    store<F32>(arg1, 4, (value17 + (value15 + (value8 * 0.0f))));
    store<F32>(arg1, 0, (value20 + (value10 + (value6 * 0.0f))));
    store<U32>(frame, 164, value4);
    store<F32>(frame, 152, (value18 + 30.0f));
    store<F32>(frame, 148, (value16 + 30.0f));
    store<F32>(frame, 144, value13);
    store<F32>(frame, 140, value12);
    store<F32>(frame, 136, value21);
    store<F32>(frame, 132, value14);
    store<U32>(frame, 128, arg1);
    store<U64>(frame, 120, value27);
    store<U64>(frame, 156, 4848124999993131008ull);
    store<U64>(frame, 112, 4848124999993131008ull);
    store<U64>(frame, 104, 4848124999993131008ull);
    if (!load<U8>(6474772u, 0)) {
        store<U8>(6474772u, 0, 1u);
        store<U32>(6474764u, 0, 4429932u);
    }
    worldactive3 = load<U8>(clientmem::worldactive, 0);
    value4 = load<U32>((worldactive3 ? clientmem::worldbase : 0u), 1396u);
    if (load<U8>((value4 + 24824u), 0u)) {
        word0 = load<U32>((value4 + 24820u), 0u);
        goto done30;
    }
    word0 = 6474764u;
done30:;
    value4 = word0;
    word1 = frame + 104u;
    word2 = load<U32>(value4, 0);
    word2 = load<U32>(word2, 12);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U64>(arg1, 16, load<U64>(frame, 72));
    store<U64>(arg1, 8, (load<U64>((frame + 64u), 0u)));
    store<U64>(arg1, 0, load<U64>(frame, 56));
    store<U8>(arg1, 48, 1u);
    arg1 = load<U32>(arg2, 24);
    store<U8>(arg1, 48, 1u);
    value10 = load<F32>(arg1, 16);
    value8 = load<F32>(arg1, 0);
    value14 = -value7;
    value7 = load<F32>(arg1, 8);
    store<F32>(arg1, 16, (value10 + ((value8 * value14) - (value7 * value9))));
    value16 = load<F32>(arg1, 20);
    value21 = value16 * 0.0f;
    value6 = load<F32>(arg1, 4);
    value15 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (value21 + ((value6 * 0.0f) + value15)));
    value10 = value10 * 0.0f;
    store<F32>(arg1, 8, (value10 + (value7 + (value8 * 0.0f))));
    store<F32>(arg1, 0, (value10 + (value8 + (value7 * 0.0f))));
    store<F32>(arg1, 20, (value16 + ((value6 * value14) - (value15 * value9))));
    store<F32>(arg1, 4, (value21 + (value6 + (value15 * 0.0f))));
done24:;
    store<U64>(value2, 0, load<U64>(frame, 8));
    store<U64>(value2, 16, load<U64>(frame, 24));
    store<U64>(value2, 8, load<U64>(frame, 16));
    store<U8>(value2, 48, 1u);
    clientmem::popframe(frame, 256);
}

// 原函式 3863
void indirect3863(U32 arg1, U32 arg2) {
    U64 value2 = 0;
    U32 value3 = 0, word0, word1;
    F32 value4 = 0, value5 = 0, real0;
    arg1 = load<U32>(5402680u, 0);
    value2 = load<U64>(arg2, 0);
    store<U32>(5402680u, 0, 0u);
    if (value2 == 18446744073709551615ull) {
        if (!load<U8>(5774001u, 0)) goto done5;
        value4 = F32(S32(load<U32>(5773976u, 0)));
        real0 = F32(S32(load<U32>(5773980u, 0)));
        goto done3;
    }
    value3 = load<U32>(5438160u, 0);
    if (!value3) goto done5;
    arg2 = load<U32>(5438168u, 0);
    arg2 = arg2 ? arg2 : 5438176u;
    value3 = arg2 + (value3 * 48u);
    do {
        if (load<U64>(arg2, 0) == value2) goto done4;
        arg2 = arg2 + 48u;
        word0 = arg2;
    } while (word0 != value3);
done5:;
    if (arg1) {
        word0 = arg1;
        word1 = load<U32>(arg1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        return;
    done4:;
        value4 = load<F32>(arg2, 8);
        real0 = load<F32>(arg2, 12);
    done3:;
        value5 = real0;
        if (load<U8>(5402696u, 0)) {
            store<U8>(5402688u, 0, 1u);
            store<U32>(5402680u, 0, arg1);
            store<U8>(5402672u, 0, 1u);
            store<U64>(5402664u, 0, value2);
            return;
        }
        arg2 = load<U32>(5402660u, 0);
        store<U32>(5402660u, 0, arg1);
        if (arg2) {
            word0 = arg2;
            word1 = load<U32>(arg2, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        store<F32>(5402712u, 0, value5);
        store<F32>(5402704u, 0, value4);
    }
}

// 原函式 3864
void indirect3864(U32 arg1, U32 arg2) {
    U32 word0, word1;
    arg1 = load<U32>(5402680u, 0);
    store<U32>(5402680u, 0, 0u);
    if (load<U8>(5402696u, 0)) {
        store<U8>(5402688u, 0, 1u);
        store<U32>(5402680u, 0, 0u);
        store<U8>(5402672u, 0, 0u);
        if (!arg1) goto done2;
        word0 = arg1;
        word1 = load<U32>(arg1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        return;
    }
    arg2 = load<U32>(5402660u, 0);
    store<U32>(5402660u, 0, arg1);
    if (arg2) {
        word0 = arg2;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<F32>(5402704u, 0, F32(S32(load<U32>(5773976u, 0))));
    store<F32>(5402712u, 0, F32(S32(load<U32>(5773980u, 0))));
done2:;
}

// 原函式 3869
void indirect3869(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1;
    value1 = load<U8>(5721268u, 0);
    if (!value1) goto done2;
    value3 = (value1 - 1u) & 1073741823u;
    input = 5721272u;
    if (!(value1 & 1u)) goto done3;
    value2 = load<U32>(5721272u, 0);
    store<U32>(5721272u, 0, 0u);
    input = 5721276u;
    if (!value2) goto done3;
    word0 = value2;
    word1 = load<U32>(value2, 0);
    word1 = load<U32>(word1, 4);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done3:;
    if (!value3) goto done2;
    value2 = (value1 << 2) + 5721272u;
    do {
        value1 = load<U32>(input, 0);
        store<U32>(input, 0, 0u);
        if (value1) {
            word0 = value1;
            word1 = load<U32>(value1, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        value1 = load<U32>(input, 4);
        store<U32>(input, 4, 0u);
        if (value1) {
            word0 = value1;
            word1 = load<U32>(value1, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        input = input + 8u;
        word0 = input;
    } while (word0 != value2);
done2:;
    store<U8>(5721268u, 0, 0u);
}

// 原函式 3885
void indirect3885(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, word0, word1, word2;
    U64 value9 = 0;
    frame = clientmem::pushframe(16);
    value9 = load<U64>(4429136u, 0);
    value5 = 5307952u;
    do {
        value7 = value5 - 760u;
        if (load<U8>(value7, 756)) {
            value6 = value5 - 760u;
            value3 = load<U32>(value6, 748);
            input = load<U32>(value6, 740);
            if (input) {
                value8 = value3 + (input << 5);
                do {
                    value1 = load<U32>(value3, 8);
                    value4 = load<U32>(value3, 0);
                    if (value4) {
                        input = value1;
                        if (value4 & 1u) {
                            input = load<U8>(value1, 52);
                            if (!(input != 255u)) goto branch8;
                            store<U64>(frame, 8, value9);
                            word0 = frame;
                            word1 = value1 + 4u;
                            word2 = load<U32>(((frame + 8u) + (input << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch8:;
                            store<U8>(value1, 52, 255u);
                            input = value1 + 56u;
                        }
                        if ((value4 - 1u) & 536870911u) {
                            value1 = value1 + (value4 * 56u);
                        repeat10:;
                            value4 = load<U8>(input, 52);
                            if (!(value4 != 255u)) goto branch11;
                            store<U64>(frame, 8, value9);
                            word0 = frame;
                            word1 = input + 4u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch11:;
                            store<U8>(input, 52, 255u);
                            value4 = load<U8>(input, 108);
                            if (!(value4 != 255u)) goto branch12;
                            store<U64>(frame, 8, value9);
                            word0 = frame;
                            word1 = input + 60u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch12:;
                            store<U8>(input, 108, 255u);
                            input = input + 112u;
                            if (input != value1) goto repeat10;
                        }
                        value1 = load<U32>(value3, 8);
                    }
                    store<U32>(value3, 0, 0u);
                    freeblock(value1);
                    value3 = value3 + 32u;
                    word0 = value3;
                } while (word0 != value8);
                value3 = load<U32>(value6, 748);
            }
            store<U32>(value6, 740, 0u);
            freeblock(value3);
        }
        if (S32(U32(load<S8>((value5 - 89u), 0u))) < 0) {
            freeblock((load<U32>((value5 - 100u), 0u)));
        }
        word0 = owners370((value5 - 752u));
        value5 = value7;
        word0 = value5;
    } while (word0 != 5222832u);
    clientmem::popframe(frame, 16);
}

// 原函式 3886
void indirect3886(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(5222800u, 0);
    if (input == 5222784u) {
        word0 = load<U32>(5222784u, 0) + 16u;
        goto done3;
    }
    if (input) {
        word0 = load<U32>(input, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = input;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(5222768u, 0, 0u);
    freeblock(load<U32>(5222776u, 0));
}

// 原函式 3910
void indirect3910(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(5703580u, 0);
    input = load<U32>(5703572u, 0);
    if (input) {
        value5 = value3 + (input << 5);
        value6 = load<U64>(4429136u, 0);
        do {
            value1 = load<U32>(value3, 8);
            value4 = load<U32>(value3, 0);
            if (value4) {
                input = value1;
                if (value4 & 1u) {
                    input = load<U8>(value1, 52);
                    if (input != 255u) {
                        store<U64>(frame, 8, value6);
                        word0 = frame;
                        word1 = value1 + 4u;
                        word2 = load<U32>(((frame + 8u) + (input << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value1, 52, 255u);
                    input = value1 + 56u;
                }
                if ((value4 - 1u) & 536870911u) {
                    value1 = value1 + (value4 * 56u);
                    do {
                        value4 = load<U8>(input, 52);
                        if (value4 != 255u) {
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = input + 4u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(input, 52, 255u);
                        value4 = load<U8>(input, 108);
                        if (value4 != 255u) {
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = input + 60u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(input, 108, 255u);
                        input = input + 112u;
                        word0 = input;
                    } while (word0 != value1);
                }
                value1 = load<U32>(value3, 8);
            }
            store<U32>(value3, 0, 0u);
            freeblock(value1);
            value3 = value3 + 32u;
            word0 = value3;
        } while (word0 != value5);
        value3 = load<U32>(5703580u, 0);
    }
    store<U32>(5703572u, 0, 0u);
    freeblock(value3);
    clientmem::popframe(frame, 16);
}

// 原函式 3913
void indirect3913(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(5457352u, 0);
    input = load<U32>(5457344u, 0);
    if (input) {
        value5 = value3 + (input << 5);
        value6 = load<U64>(4429136u, 0);
        do {
            value1 = load<U32>(value3, 8);
            value4 = load<U32>(value3, 0);
            if (value4) {
                input = value1;
                if (value4 & 1u) {
                    input = load<U8>(value1, 52);
                    if (input != 255u) {
                        store<U64>(frame, 8, value6);
                        word0 = frame;
                        word1 = value1 + 4u;
                        word2 = load<U32>(((frame + 8u) + (input << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value1, 52, 255u);
                    input = value1 + 56u;
                }
                if ((value4 - 1u) & 536870911u) {
                    value1 = value1 + (value4 * 56u);
                    do {
                        value4 = load<U8>(input, 52);
                        if (value4 != 255u) {
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = input + 4u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(input, 52, 255u);
                        value4 = load<U8>(input, 108);
                        if (value4 != 255u) {
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = input + 60u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(input, 108, 255u);
                        input = input + 112u;
                        word0 = input;
                    } while (word0 != value1);
                }
                value1 = load<U32>(value3, 8);
            }
            store<U32>(value3, 0, 0u);
            freeblock(value1);
            value3 = value3 + 32u;
            word0 = value3;
        } while (word0 != value5);
        value3 = load<U32>(5457352u, 0);
    }
    store<U32>(5457344u, 0, 0u);
    freeblock(value3);
    clientmem::popframe(frame, 16);
}

// 原函式 3915
void indirect3915(U32 input) {
    U32 word0, word1;
    input = load<U32>(5456396u, 0);
    store<U32>(5456396u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
}

// 原函式 3916
void indirect3916(U32 input) {
    U32 word0, word1;
    input = load<U32>(5456388u, 0);
    store<U32>(5456388u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
}

// 原函式 3922
void indirect3922(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1;
    value1 = load<U8>(5459068u, 0);
    if (!value1) goto done2;
    value3 = (value1 - 1u) & 536870911u;
    input = 5459072u;
    if (!(value1 & 1u)) goto done3;
    value2 = load<U32>(5459092u, 0);
    store<U32>(5459092u, 0, 0u);
    input = 5459096u;
    if (!value2) goto done3;
    word0 = value2;
    word1 = load<U32>(value2, 0);
    word1 = load<U32>(word1, 4);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done3:;
    if (!value3) goto done2;
    value2 = (value1 * 24u) + 5459072u;
    do {
        value1 = load<U32>(input, 20);
        store<U32>(input, 20, 0u);
        if (value1) {
            word0 = value1;
            word1 = load<U32>(value1, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        value1 = load<U32>((input + 44u), 0u);
        store<U32>(input, 44, 0u);
        if (value1) {
            word0 = value1;
            word1 = load<U32>(value1, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        input = input + 48u;
        word0 = input;
    } while (word0 != value2);
done2:;
    store<U8>(5459068u, 0, 0u);
}

// 原函式 3984
void indirect3984(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4430356u);
    value2 = load<U8>(input, 96);
    if (value2) {
        value1 = input + 104u;
        value2 = value1 + (value2 * 1872u);
        do {
            textview{value1, 1680}.release();
            word0 = owners370((value1 + 1016u));
            indirect538((value1 + 32u));
            value1 = value1 + 1872u;
            word0 = value1;
        } while (word0 != value2);
    }
    store<U8>(input, 96, 0u);
    value2 = load<U32>(input, 88);
    word0 = value2;
    value1 = input + 72u;
    if (word0 == value1) {
        word0 = load<U32>(value1, 0) + 16u;
        goto done6;
    }
    if (value2) {
        value1 = value2;
        word0 = load<U32>(value1, 0) + 20u;
    done6:;
        value2 = word0;
        word0 = value1;
        word1 = load<U32>(value2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(input, 56, 0u);
    freeblock((load<U32>((input + 64u), 0u)));
    freeblock(input);
}

// 原函式 3985
U32 indirect3985(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4430356u);
    value2 = load<U8>(input, 96);
    if (value2) {
        value1 = input + 104u;
        value2 = value1 + (value2 * 1872u);
        do {
            textview{value1, 1680}.release();
            word0 = owners370((value1 + 1016u));
            indirect538((value1 + 32u));
            value1 = value1 + 1872u;
            word0 = value1;
        } while (word0 != value2);
    }
    store<U8>(input, 96, 0u);
    value2 = load<U32>(input, 88);
    word0 = value2;
    value1 = input + 72u;
    if (word0 == value1) {
        word0 = load<U32>(value1, 0) + 16u;
        goto done6;
    }
    if (value2) {
        value1 = value2;
        word0 = load<U32>(value1, 0) + 20u;
    done6:;
        value2 = word0;
        word0 = value1;
        word1 = load<U32>(value2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(input, 56, 0u);
    freeblock((load<U32>((input + 64u), 0u)));
    return input;
}

// 原函式 3987
void indirect3987(U32 input) {
    U32 word0, word1;
    input = load<U32>(5402348u, 0);
    store<U32>(5402348u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    input = load<U32>(5402344u, 0);
    store<U32>(5402344u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    input = load<U32>(5402340u, 0);
    store<U32>(5402340u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    input = load<U32>(5402336u, 0);
    store<U32>(5402336u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    input = load<U32>(5402332u, 0);
    store<U32>(5402332u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    input = load<U32>(5402328u, 0);
    store<U32>(5402328u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    input = load<U32>(5402324u, 0);
    store<U32>(5402324u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    input = load<U32>(5402320u, 0);
    store<U32>(5402320u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
}

// 原函式 3991
void indirect3991(U32 input) {
    U32 value1 = 0, word0, word1;
    store<U32>(6287224u, 0, 4430356u);
    value1 = load<U8>(6287320u, 0);
    if (value1) {
        input = 6287328u;
        value1 = (value1 * 1872u) + 6287328u;
        do {
            textview{input, 1680}.release();
            word0 = owners370((input + 1016u));
            indirect538((input + 32u));
            input = input + 1872u;
            word0 = input;
        } while (word0 != value1);
    }
    store<U8>(6287320u, 0, 0u);
    input = load<U32>(6287312u, 0);
    if (input == 6287296u) {
        word0 = load<U32>(6287296u, 0) + 16u;
        goto done6;
    }
    if (input) {
        word0 = load<U32>(input, 0) + 20u;
    done6:;
        value1 = word0;
        word0 = input;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(6287280u, 0, 0u);
    freeblock(load<U32>(6287288u, 0));
}

// 原函式 3994
void indirect3994(U32 input) {
    U32 value1 = 0, word0, word1;
    if (load<U8>(input, 136)) {
        store<U8>(input, 136, 0u);
    }
    value1 = load<U32>(4643872u, 0);
    word1 = load<U32>(value1, 0);
    word1 = load<U32>(word1, 44);
    value1 = reinterpret_cast<U32(*)(U32)>(word1)(value1);
    word0 = value1;
    word1 = load<U32>(value1, 0);
    word1 = load<U32>(word1, 16);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    owners2265(load<U32>(input, 20));
}

// 原函式 3995
void indirect3995(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2, word3;
    F32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    F32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    F32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    F32 value25 = 0, value26 = 0, value27 = 0, real0, real1, real2;
    F32 real3;
    F64 value28 = 0, decimal0;
    frame = clientmem::pushframe(320);
    value4 = load<U32>(arg2, 24);
    store<U64>(frame, 112, load<U64>(value4, 16));
    store<U64>(frame, 104, load<U64>(value4, 8));
    store<U64>(frame, 96, load<U64>(value4, 0));
    value5 = arg1 + 8u;
    indirect1506((frame + 72u), value5, arg2);
    value10 = load<F32>(arg2, 0);
    value15 = load<F32>(frame, 72);
    value3 = load<U32>(arg2, 24);
    store<U8>(value3, 48, 1u);
    value16 = load<F32>(value3, 20);
    value13 = value16 * 0.0f;
    value7 = load<F32>(value3, 4);
    value14 = load<F32>(value3, 12);
    store<F32>(value3, 12, (value13 + ((value7 * 0.0f) + value14)));
    value11 = load<F32>(value3, 16);
    value12 = value11 * 0.0f;
    value9 = load<F32>(value3, 0);
    value17 = load<F32>(value3, 8);
    store<F32>(value3, 8, (value12 + ((value9 * 0.0f) + value17)));
    real1 = value12;
    value12 = value17 * 0.0f;
    store<F32>(value3, 0, (real1 + (value9 + value12)));
    real1 = value16;
    real3 = value10 * 0.5f;
    value10 = value15 * 0.5f;
    value15 = real3 - value10;
    value16 = value14 * 0.0f;
    store<F32>(value3, 20, (real1 + ((value7 * value15) + value16)));
    store<F32>(value3, 16, (value11 + ((value9 * value15) + value12)));
    store<F32>(value3, 4, (value13 + (value7 + value16)));
    store<U64>((frame + 64u), 0u, load<U64>(arg2, 56));
    store<U64>(frame, 56, load<U64>(arg2, 48));
    store<U64>(frame, 48, load<U64>(arg2, 40));
    store<U64>(frame, 40, load<U64>(arg2, 32));
    store<U64>(frame, 32, load<U64>(arg2, 24));
    store<U64>(frame, 24, load<U64>(arg2, 16));
    store<U64>(frame, 16, load<U64>(arg2, 8));
    store<U64>(frame, 8, load<U64>(arg2, 0));
    real1 = load<F32>(frame, 52);
    value15 = real1 + ((load<F32>(arg2, 0) * 0.5f) - value10);
    store<F32>(frame, 52, value15);
    value16 = load<F32>(frame, 56) + 0.0f;
    store<F32>(frame, 56, value16);
    indirect1506((frame + 232u), value5, (frame + 8u));
    arg2 = load<U32>(frame, 32);
    store<U64>(frame, 136, load<U64>(arg2, 16));
    store<U64>(frame, 128, load<U64>(arg2, 8));
    store<U64>(frame, 120, load<U64>(arg2, 0));
    real0 = load<F32>(arg1, 32);
    value13 = load<F32>(arg1, 72);
    value7 = real0 - value13;
    value9 = load<F32>(arg1, 36);
    value3 = load<U32>(arg1, 28);
    switch ((value3 - 1u)) {
        case 0: goto done4;
        case 1: goto done3;
        default: goto done5;
    }
done5:;
    value10 = load<F32>(arg1, 76);
    goto done2;
done4:;
    value10 = load<F32>(arg1, 76);
    value8 = (value9 * 0.5f) - (value10 * 0.5f);
    goto done2;
done3:;
    value10 = load<F32>(arg1, 76);
    value8 = value9 - value10;
done2:;
    value6 = load<U32>(arg1, 20);
    store<U32>(frame, 208, load<U32>(frame, 48));
    store<U64>(frame, 200, load<U64>(frame, 40));
    store<U64>(frame, 192, load<U64>(frame, 32));
    store<U64>(frame, 184, load<U64>(frame, 24));
    store<U64>(frame, 176, load<U64>(frame, 16));
    store<U64>(frame, 168, load<U64>(frame, 8));
    store<U64>(frame, 176, load<U64>(arg1, 64));
    store<U64>(frame, 168, load<U64>(arg1, 56));
    value14 = load<F32>(arg1, 60);
    value11 = load<F32>(arg1, 56);
    value5 = load<U32>(frame, 68);
    store<U32>(frame, 272, load<U32>(frame, 208));
    store<U64>(frame, 264, load<U64>(frame, 200));
    store<U64>(frame, 256, load<U64>(frame, 192));
    store<U64>(frame, 248, load<U64>(frame, 184));
    store<U64>(frame, 240, load<U64>(frame, 176));
    store<U32>(frame, 292, value5);
    value12 = value8 + value16;
    store<F32>(frame, 280, value12);
    value17 = value7 + value15;
    store<F32>(frame, 276, value17);
    store<U64>(frame, 232, load<U64>(frame, 168));
    value10 = U32(value10 < value14) ? value10 : value14;
    store<F32>(frame, 288, value10);
    value13 = U32(value11 > value13) ? value13 : value11;
    store<F32>(frame, 284, value13);
    value14 = load<F32>(frame, 260);
    real0 = value14;
    if (real0 > (value17 + value13)) goto done6;
    if ((value14 + load<F32>(frame, 268)) < value17) goto done6;
    value13 = load<F32>(frame, 264);
    real0 = value13;
    if (real0 > (value12 + value10)) goto done6;
    if ((value13 + load<F32>(frame, 272)) < value12) goto done6;
    store<U8>(arg2, 48, 1u);
    value12 = load<F32>(arg2, 16);
    value10 = load<F32>(arg2, 0);
    value13 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value12 + ((value10 * value7) + (value8 * value13))));
    value17 = load<F32>(arg2, 20);
    value19 = value17 * 0.0f;
    value14 = load<F32>(arg2, 4);
    value11 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value19 + ((value14 * 0.0f) + value11)));
    value12 = value12 * 0.0f;
    store<F32>(arg2, 8, (value12 + (value13 + (value10 * 0.0f))));
    store<F32>(arg2, 0, (value12 + (value10 + (value13 * 0.0f))));
    store<F32>(arg2, 20, (value17 + ((value14 * value7) + (value8 * value11))));
    store<F32>(arg2, 4, (value19 + (value14 + (value11 * 0.0f))));
    owners2266(value6, (frame + 232u));
    store<U8>(arg2, 48, 1u);
    value12 = load<F32>(arg2, 20);
    value10 = load<F32>(arg2, 4);
    value11 = -value7;
    value13 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value12 + ((value10 * value11) - (value13 * value8))));
    value17 = load<F32>(arg2, 16);
    value14 = load<F32>(arg2, 0);
    real2 = value14 * value11;
    value11 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value17 + (real2 - (value11 * value8))));
    value8 = value12 * 0.0f;
    store<F32>(arg2, 12, (value8 + (value13 + (value10 * 0.0f))));
    value12 = value17 * 0.0f;
    store<F32>(arg2, 8, (value12 + (value11 + (value14 * 0.0f))));
    store<F32>(arg2, 4, (value8 + (value10 + (value13 * 0.0f))));
    store<F32>(arg2, 0, (value12 + (value14 + (value11 * 0.0f))));
    value3 = load<U32>(arg1, 28);
done6:;
    value13 = load<F32>(arg1, 112);
    value10 = value7 - value13;
    switch ((value3 - 1u)) {
        case 0: goto done9;
        case 1: goto done8;
        default: goto done10;
    }
done10:;
    value7 = load<F32>(arg1, 116);
    real0 = 0.0f;
    goto done7;
done9:;
    value7 = load<F32>(arg1, 116);
    real0 = (value9 * 0.5f) - (value7 * 0.5f);
    goto done7;
done8:;
    value7 = load<F32>(arg1, 116);
    real0 = value9 - value7;
done7:;
    value8 = real0;
    value14 = load<F32>(frame, 36);
    real0 = value14;
    value15 = value10 + value15;
    real1 = value15;
    value11 = load<F32>(arg1, 96);
    real3 = value11;
    if (real0 > (real1 + (U32(value11 > value13) ? value13 : real3))) goto done11;
    value25 = load<F32>(frame, 44);
    if ((value14 + value25) < value15) goto done11;
    value13 = load<F32>(frame, 40);
    real0 = value13;
    value16 = value8 + value16;
    real1 = value16;
    value9 = load<F32>(arg1, 100);
    real3 = value9;
    if (real0 > (real1 + (U32(value7 < value9) ? value7 : real3))) goto done11;
    value26 = load<F32>(frame, 48);
    if ((value13 + value26) < value16) goto done11;
    value28 = load<F64>(frame, 24);
    value18 = load<F32>(arg1, 104);
    value20 = load<F32>(arg1, 108);
    store<U8>(arg2, 48, 1u);
    value21 = load<F32>(arg2, 20);
    value22 = value21 * 0.0f;
    value7 = load<F32>(arg2, 4);
    value12 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value22 + ((value7 * 0.0f) + value12)));
    value23 = load<F32>(arg2, 16);
    value24 = value23 * 0.0f;
    value17 = load<F32>(arg2, 0);
    value19 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (value24 + ((value17 * 0.0f) + value19)));
    store<F32>(arg2, 20, (value21 + ((value7 * value10) + (value8 * value12))));
    store<F32>(arg2, 16, (value23 + ((value17 * value10) + (value8 * value19))));
    store<F32>(arg2, 4, (value22 + (value7 + (value12 * 0.0f))));
    store<F32>(arg2, 0, (value24 + (value17 + (value19 * 0.0f))));
    store<U64>(frame, 160, load<U64>(arg2, 16));
    store<U64>(frame, 152, load<U64>(arg2, 8));
    store<U64>(frame, 144, load<U64>(arg2, 0));
    value17 = __builtin_wasm_max_f32(value20, 0.0f);
    store<F32>(frame, 180, value17);
    value19 = __builtin_wasm_max_f32((value18 + -40.0f), 0.0f);
    store<F32>(frame, 176, value19);
    value8 = __builtin_wasm_max_f32(value9, 0.0f);
    store<F32>(frame, 172, value8);
    value10 = __builtin_wasm_max_f32((value11 + -40.0f), 0.0f);
    store<F32>(frame, 168, value10);
    word0 = frame + 232u;
    arg1 = load<U32>(4643872u, 0);
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 44);
    arg1 = reinterpret_cast<U32(*)(U32)>(word2)(arg1);
    word1 = arg1;
    word2 = frame + 168u;
    word3 = load<U32>(arg1, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    value7 = load<F32>(frame, 232);
    real0 = value7;
    value11 = load<F32>(frame, 168);
    real1 = value11;
    if (!U32(real0 > real1)) {
        real0 = load<F32>(frame, 236);
        goto done12;
    }
    real0 = (value11 / value7) * load<F32>(frame, 236);
done12:;
    value7 = real0;
    value11 = load<F32>(frame, 172);
    real1 = value11;
    if (real0 > real1) {
        value7 = value7 * (value11 / value7);
    }
    store<U8>(arg2, 48, 1u);
    value11 = load<F32>(arg2, 20);
    value12 = load<F32>(arg2, 4);
    value18 = value12 * 0.0f;
    value7 = (value9 * 0.5f) - ((value7 + 0.0f) * 0.5f);
    value9 = load<F32>(arg2, 12);
    value20 = value11 + (value18 + (value7 * value9));
    value21 = value11 * 0.0f;
    value11 = value21 + (value12 + (value9 * 0.0f));
    value18 = value21 + (value18 + value9);
    value21 = value18 * 0.0f;
    store<F32>(arg2, 20, (value20 + ((value11 * 20.0f) + value21)));
    value12 = load<F32>(arg2, 16);
    value22 = load<F32>(arg2, 0);
    value23 = value22 * 0.0f;
    value9 = load<F32>(arg2, 8);
    value24 = value12 + (value23 + (value7 * value9));
    value27 = value12 * 0.0f;
    value12 = value27 + (value22 + (value9 * 0.0f));
    value9 = value27 + (value23 + value9);
    value22 = value9 * 0.0f;
    store<F32>(arg2, 16, (value24 + ((value12 * 20.0f) + value22)));
    value20 = value20 * 0.0f;
    store<F32>(arg2, 12, (value20 + ((value11 * 0.0f) + value18)));
    value18 = value24 * 0.0f;
    store<F32>(arg2, 8, (value18 + ((value12 * 0.0f) + value9)));
    store<F32>(arg2, 4, (value20 + (value11 + value21)));
    store<F32>(arg2, 0, (value18 + (value12 + value22)));
    store<U32>(frame, 228, value5);
    store<F32>(frame, 208, value26);
    store<F32>(frame, 204, value25);
    store<F32>(frame, 200, value13);
    store<F32>(frame, 196, value14);
    store<U32>(frame, 192, arg2);
    store<F64>(frame, 184, value28);
    store<F32>(frame, 224, value8);
    store<F32>(frame, 220, value10);
    store<F32>(frame, 180, value17);
    store<F32>(frame, 176, value19);
    store<F32>(frame, 172, value8);
    store<F32>(frame, 168, value10);
    store<F32>(frame, 216, ((value16 + value7) + 0.0f));
    store<F32>(frame, 212, ((value15 + 0.0f) + 20.0f));
    word0 = frame + 296u;
    arg1 = load<U32>(4643872u, 0);
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 44);
    arg1 = reinterpret_cast<U32(*)(U32)>(word2)(arg1);
    word1 = arg1;
    word2 = frame + 168u;
    word3 = load<U32>(arg1, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    value7 = load<F32>(frame, 296);
    real0 = value7;
    value8 = load<F32>(frame, 168);
    if (!U32(real0 > value8)) {
        value8 = load<F32>(frame, 300);
        decimal0 = 1.0;
        goto done15;
    }
    value9 = value8 / value7;
    value7 = value7 * value9;
    store<F32>(frame, 296, value7);
    value8 = value9 * load<F32>(frame, 300);
    store<F32>(frame, 300, value8);
    decimal0 = F64(value9);
done15:;
    value28 = decimal0;
    value9 = load<F32>(frame, 172);
    if (value9 < value8) {
        real1 = value8;
        value8 = value9 / value8;
        store<F32>(frame, 300, (real1 * value8));
        store<F32>(frame, 296, (value7 * value8));
        value28 = value28 * F64(value8);
    }
    store<U8>(arg2, 48, 1u);
    value8 = load<F32>(arg2, 20);
    value7 = load<F32>(arg2, 4);
    value9 = value7 * 0.0f;
    value10 = load<F32>(arg2, 12);
    value15 = value10 * 0.0f;
    store<F32>(arg2, 20, (value8 + (value9 + value15)));
    value16 = value8 * 0.0f;
    value8 = F32(value28);
    store<F32>(arg2, 12, (value16 + (value9 + (value10 * value8))));
    store<F32>(arg2, 4, (value16 + ((value7 * value8) + value15)));
    value7 = load<F32>(arg2, 16);
    value9 = load<F32>(arg2, 0);
    value10 = value9 * 0.0f;
    value15 = load<F32>(arg2, 8);
    value16 = value15 * 0.0f;
    store<F32>(arg2, 16, (value7 + (value10 + value16)));
    value7 = value7 * 0.0f;
    store<F32>(arg2, 8, (value7 + (value10 + (value15 * value8))));
    store<F32>(arg2, 0, (value7 + ((value9 * value8) + value16)));
    store<U64>(frame, 288, load<U64>(frame, 224));
    store<U64>(frame, 280, load<U64>(frame, 216));
    store<U64>(frame, 272, load<U64>(frame, 208));
    store<U64>(frame, 264, load<U64>(frame, 200));
    store<U64>(frame, 256, load<U64>(frame, 192));
    store<U64>(frame, 248, load<U64>(frame, 184));
    store<U64>(frame, 240, load<U64>(frame, 176));
    store<U64>(frame, 232, load<U64>(frame, 168));
    store<F32>(frame, 284, load<F32>(frame, 168));
    store<F32>(frame, 288, load<F32>(frame, 172));
    arg1 = load<U32>(4643872u, 0);
    word1 = load<U32>(arg1, 0);
    word1 = load<U32>(word1, 44);
    arg1 = reinterpret_cast<U32(*)(U32)>(word1)(arg1);
    word0 = arg1;
    word1 = frame + 232u;
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 12);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U64>(arg2, 16, load<U64>(frame, 160));
    store<U64>(arg2, 8, load<U64>(frame, 152));
    store<U64>(arg2, 0, load<U64>(frame, 144));
    store<U8>(arg2, 48, 1u);
    value8 = load<F32>(arg2, 16) * 0.0f;
    value7 = load<F32>(arg2, 0);
    value9 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (value8 + ((value7 * 0.0f) + value9)));
    real1 = load<F32>(arg2, 20) * 0.0f;
    real2 = load<F32>(arg2, 4);
    store<F32>(arg2, 4, (real1 + (real2 + (load<F32>(arg2, 12) * 0.0f))));
    store<F32>(arg2, 0, (value8 + (value7 + (value9 * 0.0f))));
done11:;
    store<U64>(arg2, 0, load<U64>(frame, 120));
    store<U64>(arg2, 16, load<U64>(frame, 136));
    store<U64>(arg2, 8, load<U64>(frame, 128));
    store<U8>(arg2, 48, 1u);
    store<U64>(value4, 16, load<U64>(frame, 112));
    store<U64>(value4, 8, load<U64>(frame, 104));
    store<U64>(value4, 0, load<U64>(frame, 96));
    store<U8>(value4, 48, 1u);
    clientmem::popframe(frame, 320);
}

// 原函式 3997
void indirect3997(U32 input) {
    U32 word0, word1;
    input = load<U32>(4643872u, 0);
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 44);
    input = reinterpret_cast<U32(*)(U32)>(word1)(input);
    word0 = input;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 16);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
}

// 原函式 3998
void indirect3998(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2, word3;
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 real1;
    arg1 = clientmem::pushframe(112);
    value3 = load<U32>(arg2, 24);
    store<U64>(arg1, 104, (load<U64>((value3 + 16u), 0u)));
    store<U64>(arg1, 96, load<U64>(value3, 8));
    store<U64>(arg1, 88, load<U64>(value3, 0));
    word0 = arg1 + 64u;
    value2 = load<U32>(4643872u, 0);
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 44);
    value2 = reinterpret_cast<U32(*)(U32)>(word2)(value2);
    word1 = value2;
    word2 = arg2;
    word3 = load<U32>(value2, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    value5 = load<F32>(arg2, 0);
    value6 = load<F32>(arg2, 4);
    value10 = load<F32>(arg1, 64);
    value11 = load<F32>(arg1, 68);
    value2 = load<U32>(arg2, 24);
    store<U8>(value2, 48, 1u);
    value12 = load<F32>(value2, 20);
    value13 = value12 * 0.0f;
    value4 = load<F32>(value2, 4);
    value7 = load<F32>(value2, 12);
    store<F32>(value2, 12, (value13 + ((value4 * 0.0f) + value7)));
    value14 = load<F32>(value2, 16);
    value15 = value14 * 0.0f;
    value8 = load<F32>(value2, 0);
    value9 = load<F32>(value2, 8);
    store<F32>(value2, 8, (value15 + ((value8 * 0.0f) + value9)));
    store<F32>(value2, 0, (value15 + (value8 + (value9 * 0.0f))));
    value5 = (value5 * 0.5f) - (value10 * 0.5f);
    value6 = (value6 * 0.5f) - (value11 * 0.5f);
    store<F32>(value2, 20, (value12 + ((value4 * value5) + (value7 * value6))));
    store<F32>(value2, 16, (value14 + ((value8 * value5) + (value9 * value6))));
    store<F32>(value2, 4, (value13 + (value4 + (value7 * 0.0f))));
    store<U64>(arg1, 56, load<U64>(arg2, 56));
    store<U64>(arg1, 48, load<U64>(arg2, 48));
    store<U64>(arg1, 40, load<U64>(arg2, 40));
    store<U64>(arg1, 32, load<U64>(arg2, 32));
    store<U64>(arg1, 24, load<U64>(arg2, 24));
    store<U64>(arg1, 16, load<U64>(arg2, 16));
    store<U64>(arg1, 8, load<U64>(arg2, 8));
    store<U64>(arg1, 0, load<U64>(arg2, 0));
    value4 = load<F32>(arg2, 4);
    real1 = load<F32>(arg2, 0) * 0.5f;
    real1 = real1 - (load<F32>(arg1, 64) * 0.5f);
    store<F32>(arg1, 44, (real1 + load<F32>(arg1, 44)));
    real1 = (value4 * 0.5f) - (load<F32>(arg1, 68) * 0.5f);
    store<F32>(arg1, 48, (real1 + load<F32>(arg1, 48)));
    arg2 = load<U32>(4643872u, 0);
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 44);
    arg2 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
    word0 = arg2;
    word1 = arg1;
    word2 = load<U32>(arg2, 0);
    word2 = load<U32>(word2, 12);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U64>(value3, 16, load<U64>(arg1, 104));
    store<U64>(value3, 8, load<U64>(arg1, 96));
    store<U64>(value3, 0, load<U64>(arg1, 88));
    store<U8>(value3, 48, 1u);
    clientmem::popframe(arg1, 112);
}

// 原函式 3999
void indirect3999(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0;
    U32 word0, word1, word2, word3;
    word0 = arg1;
    arg2 = load<U32>(4643872u, 0);
    word2 = load<U32>(arg2, 0);
    word2 = load<U32>(word2, 44);
    arg2 = reinterpret_cast<U32(*)(U32)>(word2)(arg2);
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

// 原函式 4003
void indirect4003(U32 input) {
    U32 value1 = 0, word0, word1;
    if (load<U8>(input, 124)) {
        store<U8>(input, 124, 0u);
    }
    value1 = load<U32>(4643872u, 0);
    word1 = load<U32>(value1, 0);
    word1 = load<U32>(word1, 44);
    value1 = reinterpret_cast<U32(*)(U32)>(word1)(value1);
    word0 = value1;
    word1 = load<U32>(value1, 0);
    word1 = load<U32>(word1, 16);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    owners2265(load<U32>(input, 8));
}

// 原函式 4004
void indirect4004(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0, word1, word2, word3;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    F32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0;
    F32 value26 = 0, value27 = 0, value28 = 0, value29 = 0, value30 = 0, real0;
    F32 real1;
    F64 value31 = 0;
    frame = clientmem::pushframe(208);
    indirect2267((frame + 144u), (arg1 + 4u), arg2);
    value14 = load<F32>(arg1, 20);
    value4 = load<U32>(arg2, 24);
    store<U64>(frame, 24, load<U64>(value4, 16));
    store<U64>(frame, 16, load<U64>(value4, 8));
    store<U64>(frame, 8, load<U64>(value4, 0));
    value3 = load<U32>(arg1, 16);
    switch ((value3 - 1u)) {
        case 0: goto done4;
        case 1: goto done3;
        default: goto done5;
    }
done5:;
    value8 = load<F32>(arg1, 60);
    real0 = 0.0f;
    goto done2;
done4:;
    value8 = load<F32>(arg1, 60);
    real0 = (value14 * 0.5f) - (value8 * 0.5f);
    goto done2;
done3:;
    value8 = load<F32>(arg1, 60);
    real0 = value14 - value8;
done2:;
    value15 = real0;
    store<U32>(frame, 184, load<U32>(arg2, 40));
    store<U64>(frame, 176, load<U64>(arg2, 32));
    store<U64>(frame, 168, load<U64>(arg2, 24));
    store<U64>(frame, 160, load<U64>(arg2, 16));
    store<U64>(frame, 152, load<U64>(arg2, 8));
    store<U64>(frame, 144, load<U64>(arg2, 0));
    value13 = load<F32>(arg2, 44);
    value12 = load<F32>(arg2, 48);
    value5 = load<U32>(arg2, 60);
    store<U64>(frame, 152, load<U64>(arg1, 52));
    store<U64>(frame, 144, load<U64>(arg1, 44));
    value9 = load<F32>(arg1, 48);
    value10 = load<F32>((arg1 + 64u), 0u);
    value11 = load<F32>(arg1, 44);
    store<U32>(frame, 72, load<U32>(frame, 184));
    store<U64>((frame + 64u), 0u, load<U64>(frame, 176));
    store<U64>(frame, 56, load<U64>(frame, 168));
    store<U64>(frame, 48, load<U64>(frame, 160));
    store<U64>(frame, 40, load<U64>(frame, 152));
    store<U32>(frame, 92, value5);
    value12 = value12 + 0.0f;
    store<F32>(frame, 80, value12);
    value13 = value15 + value13;
    store<F32>(frame, 76, value13);
    store<U64>(frame, 32, load<U64>(frame, 144));
    value9 = U32(value9 > value10) ? value10 : value9;
    store<F32>(frame, 88, value9);
    value8 = U32(value8 < value11) ? value8 : value11;
    store<F32>(frame, 84, value8);
    value11 = load<F32>(frame, 60);
    real0 = value11;
    if (real0 > (value13 + value8)) goto done6;
    if ((value11 + load<F32>(frame, 68)) < value13) goto done6;
    value8 = load<F32>((frame + 64u), 0u);
    real0 = value8;
    if (real0 > (value12 + value9)) goto done6;
    if ((value8 + load<F32>(frame, 72)) < value12) goto done6;
    store<U8>(value4, 48, 1u);
    value9 = load<F32>(value4, 16);
    value8 = load<F32>(value4, 0);
    value11 = load<F32>(value4, 8);
    value12 = value11 * 0.0f;
    store<F32>(value4, 16, (value9 + ((value8 * value15) + value12)));
    value13 = load<F32>(value4, 20);
    value16 = value13 * 0.0f;
    value10 = load<F32>(value4, 4);
    value19 = load<F32>(value4, 12);
    store<F32>(value4, 12, (value16 + ((value10 * 0.0f) + value19)));
    value9 = value9 * 0.0f;
    store<F32>(value4, 8, (value9 + (value11 + (value8 * 0.0f))));
    store<F32>(value4, 0, (value9 + (value8 + value12)));
    value8 = value19 * 0.0f;
    store<F32>(value4, 20, (value13 + ((value10 * value15) + value8)));
    store<F32>(value4, 4, (value16 + (value10 + value8)));
    value5 = load<U32>(frame, 56);
    store<U64>(frame, 128, (load<U64>((value5 + 8u), 0u)));
    store<U64>(frame, 136, load<U64>(value5, 16));
    store<U64>(frame, 120, load<U64>(value5, 0));
    word0 = frame + 96u;
    value3 = load<U32>(4643872u, 0);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 44);
    value3 = reinterpret_cast<U32(*)(U32)>(word2)(value3);
    word1 = value3;
    word2 = frame + 32u;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    value9 = load<F32>(frame, 32);
    value11 = load<F32>(frame, 96);
    value3 = load<U32>(frame, 56);
    store<U8>(value3, 48, 1u);
    value12 = load<F32>(value3, 20);
    value13 = value12 * 0.0f;
    value8 = load<F32>(value3, 4);
    value16 = load<F32>(value3, 12);
    store<F32>(value3, 12, (value13 + ((value8 * 0.0f) + value16)));
    value19 = load<F32>(value3, 16);
    value17 = value19 * 0.0f;
    value10 = load<F32>(value3, 0);
    value18 = load<F32>(value3, 8);
    store<F32>(value3, 8, (value17 + ((value10 * 0.0f) + value18)));
    real1 = value17;
    value17 = value18 * 0.0f;
    store<F32>(value3, 0, (real1 + (value10 + value17)));
    value9 = (value9 * 0.5f) - (value11 * 0.5f);
    value11 = value16 * 0.0f;
    store<F32>(value3, 20, (value12 + ((value8 * value9) + value11)));
    store<F32>(value3, 16, (value19 + ((value10 * value9) + value17)));
    store<F32>(value3, 4, (value13 + (value8 + value11)));
    store<U64>(frame, 184, load<U64>(frame, 72));
    store<U64>(frame, 200, load<U64>(frame, 88));
    store<U64>(frame, 192, load<U64>(frame, 80));
    store<U64>(frame, 176, (load<U64>((frame + 64u), 0u)));
    store<U64>(frame, 168, load<U64>(frame, 56));
    store<U64>(frame, 160, load<U64>(frame, 48));
    store<U64>(frame, 152, load<U64>(frame, 40));
    store<U64>(frame, 144, load<U64>(frame, 32));
    value8 = load<F32>(frame, 188);
    value10 = load<F32>(frame, 32);
    value9 = load<F32>(frame, 96);
    store<F32>(frame, 192, (load<F32>(frame, 192) + 0.0f));
    store<F32>(frame, 188, (value8 + ((value10 * 0.5f) - (value9 * 0.5f))));
    value3 = load<U32>(4643872u, 0);
    word1 = load<U32>(value3, 0);
    word1 = load<U32>(word1, 44);
    value3 = reinterpret_cast<U32(*)(U32)>(word1)(value3);
    word0 = value3;
    word1 = frame + 144u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 12);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U64>(value5, 16, load<U64>(frame, 136));
    store<U64>(value5, 8, load<U64>(frame, 128));
    store<U64>(value5, 0, load<U64>(frame, 120));
    store<U8>(value5, 48, 1u);
    value3 = load<U32>(arg2, 24);
    store<U8>(value3, 48, 1u);
    value12 = load<F32>(value3, 16);
    value8 = load<F32>(value3, 8);
    value10 = load<F32>(value3, 0);
    store<F32>(value3, 16, (value12 + ((value8 * -0.0f) - (value10 * value15))));
    value13 = load<F32>(value3, 20);
    value16 = value13 * 0.0f;
    value9 = load<F32>(value3, 4);
    value11 = load<F32>(value3, 12);
    store<F32>(value3, 12, (value16 + ((value9 * 0.0f) + value11)));
    value12 = value12 * 0.0f;
    store<F32>(value3, 8, (value12 + (value8 + (value10 * 0.0f))));
    store<F32>(value3, 0, (value12 + (value10 + (value8 * 0.0f))));
    store<F32>(value3, 20, (value13 + ((value11 * -0.0f) - (value9 * value15))));
    store<F32>(value3, 4, (value16 + (value9 + (value11 * 0.0f))));
    value3 = load<U32>(arg1, 16);
    value10 = load<F32>(arg1, 64);
done6:;
    value9 = load<F32>(arg2, 28);
    real0 = value9;
    switch ((value3 - 1u)) {
        case 0: goto done10;
        case 1: goto done9;
        default: goto done11;
    }
done11:;
    value8 = load<F32>(arg1, 100);
    real1 = 0.0f;
    goto done8;
done10:;
    value8 = load<F32>(arg1, 100);
    real1 = (value14 * 0.5f) - (value8 * 0.5f);
    goto done8;
done9:;
    value8 = load<F32>(arg1, 100);
    real1 = value14 - value8;
done8:;
    value15 = real1;
    value11 = real1 + load<F32>(arg2, 44);
    real1 = value11;
    value14 = load<F32>(arg1, 84);
    value26 = U32(value8 < value14) ? value8 : value14;
    if (real0 > (real1 + value26)) goto done7;
    value27 = load<F32>(arg2, 36);
    if ((value9 + value27) < value11) goto done7;
    value12 = load<F32>(arg2, 32);
    real0 = value12;
    value8 = value10 + 0.0f;
    value13 = value8 + load<F32>(arg2, 48);
    real1 = value13;
    value16 = load<F32>(arg1, 104);
    value10 = load<F32>(arg1, 88);
    value28 = U32(value10 > value16) ? value16 : value10;
    if (real0 > (real1 + value28)) goto done7;
    value29 = load<F32>(arg2, 40);
    if ((value12 + value29) < value13) goto done7;
    value16 = load<F32>(arg1, 92);
    value19 = load<F32>(arg1, 96);
    value31 = load<F64>(arg2, 16);
    value5 = load<U32>(arg2, 60);
    value3 = load<U32>(arg2, 24);
    store<U8>(value3, 48, 1u);
    value21 = load<F32>(value3, 20);
    value23 = value21 * 0.0f;
    value17 = load<F32>(value3, 4);
    value18 = load<F32>(value3, 12);
    store<F32>(value3, 12, (value23 + ((value17 * 0.0f) + value18)));
    value24 = load<F32>(value3, 16);
    value25 = value24 * 0.0f;
    value22 = load<F32>(value3, 0);
    value20 = load<F32>(value3, 8);
    store<F32>(value3, 8, (value25 + ((value22 * 0.0f) + value20)));
    store<F32>(value3, 20, (value21 + ((value17 * value15) + (value8 * value18))));
    store<F32>(value3, 16, (value24 + ((value22 * value15) + (value8 * value20))));
    store<F32>(value3, 4, (value23 + (value17 + (value18 * 0.0f))));
    store<F32>(value3, 0, (value25 + (value22 + (value20 * 0.0f))));
    store<U64>(frame, 48, load<U64>(value3, 16));
    store<U64>(frame, 40, load<U64>(value3, 8));
    store<U64>(frame, 32, load<U64>(value3, 0));
    value6 = load<U32>(arg1, 8);
    store<F32>(frame, 132, (__builtin_wasm_max_f32((value19 + -20.0f), 0.0f)));
    store<F32>(frame, 128, (__builtin_wasm_max_f32((value16 + -20.0f), 0.0f)));
    store<F32>(frame, 124, (__builtin_wasm_max_f32((value10 + -20.0f), 0.0f)));
    store<F32>(frame, 120, (__builtin_wasm_max_f32((value14 + -20.0f), 0.0f)));
    value7 = frame + 144u;
    recordwriters1222(value7, (value6 + 8u), (frame + 120u));
    value18 = load<F32>(frame, 144);
    store<U8>(value3, 48, 1u);
    value20 = load<F32>(value3, 20);
    value17 = load<F32>(value3, 4);
    value18 = (value14 * 0.5f) - ((value18 + 20.0f) * 0.5f);
    value21 = load<F32>(value3, 12);
    value23 = value21 * 0.0f;
    store<F32>(value3, 20, (value20 + ((value17 * value18) + value23)));
    value24 = load<F32>(value3, 16);
    value22 = load<F32>(value3, 0);
    value25 = load<F32>(value3, 8);
    value30 = value25 * 0.0f;
    store<F32>(value3, 16, (value24 + ((value22 * value18) + value30)));
    value20 = value20 * 0.0f;
    store<F32>(value3, 12, (value20 + (value21 + (value17 * 0.0f))));
    value21 = value24 * 0.0f;
    store<F32>(value3, 8, (value21 + (value25 + (value22 * 0.0f))));
    store<F32>(value3, 4, (value20 + (value17 + value23)));
    store<F32>(value3, 0, (value21 + (value22 + value30)));
    arg1 = load<U32>(arg1, 8);
    store<U32>(frame, 204, value5);
    store<F32>(frame, 200, value28);
    store<F32>(frame, 196, value26);
    store<F32>(frame, 184, value29);
    store<F32>(frame, 180, value27);
    store<F32>(frame, 176, value12);
    store<F32>(frame, 172, value9);
    store<U32>(frame, 168, value3);
    store<F64>(frame, 160, value31);
    store<F32>(frame, 156, value19);
    store<F32>(frame, 152, value16);
    store<F32>(frame, 148, value10);
    store<F32>(frame, 144, value14);
    store<F32>(frame, 192, (value13 + 0.0f));
    store<F32>(frame, 188, (value11 + value18));
    owners2266(arg1, value7);
    store<U64>(value3, 16, load<U64>(frame, 48));
    store<U64>(value3, 8, load<U64>(frame, 40));
    store<U64>(value3, 0, load<U64>(frame, 32));
    store<U8>(value3, 48, 1u);
    arg1 = load<U32>(arg2, 24);
    store<U8>(arg1, 48, 1u);
    value11 = load<F32>(arg1, 16);
    value14 = load<F32>(arg1, 0);
    value12 = -value15;
    value15 = load<F32>(arg1, 8);
    store<F32>(arg1, 16, (value11 + ((value14 * value12) - (value15 * value8))));
    value13 = load<F32>(arg1, 20);
    value16 = value13 * 0.0f;
    value10 = load<F32>(arg1, 4);
    value9 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (value16 + ((value10 * 0.0f) + value9)));
    value11 = value11 * 0.0f;
    store<F32>(arg1, 8, (value11 + (value15 + (value14 * 0.0f))));
    store<F32>(arg1, 0, (value11 + (value14 + (value15 * 0.0f))));
    store<F32>(arg1, 20, (value13 + ((value10 * value12) - (value9 * value8))));
    store<F32>(arg1, 4, (value16 + (value10 + (value9 * 0.0f))));
done7:;
    store<U64>(value4, 0, load<U64>(frame, 8));
    store<U64>(value4, 16, load<U64>(frame, 24));
    store<U64>(value4, 8, load<U64>(frame, 16));
    store<U8>(value4, 48, 1u);
    clientmem::popframe(frame, 208);
}

// 原函式 4033
void indirect4033(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, word0, word1, word2, word3;
    frame = clientmem::pushframe(32);
    arg1 = load<U32>(arg1, 4);
    arg3 = load<U32>(arg3, 0);
    arg2 = load<U32>(arg2, 0);
    store<U32>(frame, 20, arg2);
    store<U32>(frame, 16, arg3);
    store<U8>(frame, 12, 1u);
    store<U32>(frame, 8, (arg1 + 120u));
    store<U32>(frame, 4, arg3);
    store<U32>(frame, 0, arg2);
    store<U32>(frame, 24, 4518000u);
    arg2 = frame + 24u;
    word0 = arg2;
    word1 = 1121u;
    word2 = frame;
    word3 = load<U32>(arg2, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(frame, 0, arg1);
    store<U32>(frame, 8, (frame + 16u));
    store<U32>(frame, 4, (frame + 20u));
    store<U32>(frame, 24, 4556948u);
    word0 = arg2;
    word1 = frame;
    word2 = load<U32>(arg2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(frame, 32);
}

// 原函式 4035
void indirect4035(U32 input) {
    U32 value1 = 0, word0, word1, word2;
    input = load<U32>(input, 4);
    if (!load<U32>(input, 104)) goto done2;
    word0 = input;
    word1 = 1u;
    word2 = load<U32>(input, 0);
    word2 = load<U32>(word2, 24);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (!load<U32>(input, 104)) goto done2;
    store<U32>(input, 104, 0u);
    value1 = load<U32>(input, 72);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 24);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    input = load<U32>(input, 96);
    if (!input) goto done2;
    word0 = input;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 24);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done2:;
}

// 原函式 4040
void indirect4040(U32 input) {
    U32 word0, word1, word2;
    input = load<U32>(input, 4);
    if (!load<U32>(input, 104)) goto done2;
    word0 = input;
    word1 = 0u;
    word2 = load<U32>(input, 0);
    word2 = load<U32>(word2, 24);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (!load<U32>(input, 104)) goto done2;
    store<U32>(input, 104, 0u);
    input = load<U32>(input, 96);
    if (!input) goto done2;
    word0 = input;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 24);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done2:;
}

// 原函式 4080
void indirect4080(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4484660u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4484800u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4484940u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4485460u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 4127
void indirect4127(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4486220u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4486360u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4486500u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4487020u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 4148
void indirect4148(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(4655584u, 0);
    if (input == 4655568u) {
        word0 = load<U32>(4655568u, 0) + 16u;
        goto done3;
    }
    if (input) {
        word0 = load<U32>(input, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = input;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
}

// 原函式 4167
void indirect4167(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4487580u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4487720u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4487860u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4488380u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 4206
void indirect4206(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4488920u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4489060u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4489200u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4489720u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 4240
void indirect4240(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4490080u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4490220u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4490360u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4490880u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 4259
void indirect4259(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(4649560u, 0);
    if (input == 4649544u) {
        word0 = load<U32>(4649544u, 0) + 16u;
        goto done3;
    }
    if (input) {
        word0 = load<U32>(input, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = input;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
}

// 原函式 4269
void indirect4269(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4491080u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4491220u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4491360u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4491880u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 4297
void indirect4297(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4492040u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4492180u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4492320u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4492840u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 4370
void indirect4370(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(4649536u, 0);
    if (input == 4649520u) {
        word0 = load<U32>(4649520u, 0) + 16u;
        goto done3;
    }
    if (input) {
        word0 = load<U32>(input, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = input;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
}

// 原函式 4403
U32 indirect4403(U32 arg1, U32 arg2) {
    U32 value2 = 0, word2;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4496840u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 16);
    return arg2;
}

// 原函式 4404
U32 indirect4404(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4496820u);
    value2 = arg1 + 24u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    store<U32>(arg1, 16, 4496860u);
    value2 = arg1 + 16u;
    word0 = value2;
    word1 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
    return arg2;
}

// 原函式 4405
U32 indirect4405(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(48);
    store<U32>(arg1, 40, 4496760u);
    value2 = arg1 + 40u;
    word0 = value2;
    word1 = arg1 + 32u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4496780u);
    value2 = arg1 + 24u;
    word0 = value2;
    word1 = arg1 + 16u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 8, 4496800u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 48);
    return arg2;
}

// 原函式 4406
U32 indirect4406(U32 arg1, U32 arg2) {
    U32 value2 = 0, word2;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4496740u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 16);
    return arg2;
}

// 原函式 4407
U32 indirect4407(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4496680u);
    value2 = arg1 + 24u;
    word0 = value2;
    word1 = arg1 + 16u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 8, 4496720u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 32);
    return arg2;
}

// 原函式 4410
U32 indirect4410(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(48);
    store<U32>(arg1, 40, 4496580u);
    value2 = arg1 + 40u;
    word0 = value2;
    word1 = arg1 + 32u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4496660u);
    value2 = arg1 + 24u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    store<U32>(arg1, 16, 4496880u);
    value2 = arg1 + 16u;
    word0 = value2;
    word1 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 48);
    return arg2;
}

// 原函式 4411
U32 indirect4411(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4496480u);
    value2 = arg1 + 24u;
    word0 = value2;
    word1 = arg1 + 16u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 8, 4496560u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 32);
    return arg2;
}

// 原函式 4412
U32 indirect4412(U32 arg1, U32 arg2) {
    U32 value2 = 0, word2;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4496460u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 16);
    return arg2;
}

// 原函式 4417
U32 indirect4417(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4496160u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4496300u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4496440u);
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    store<U32>(arg1, 16, 4496960u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
    return arg2;
}

// 原函式 4418
U32 indirect4418(U32 arg1, U32 arg2) {
    U32 value2 = 0, word2;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4496140u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 16);
    return arg2;
}

// 原函式 4423
U32 indirect4423(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(48);
    store<U32>(arg1, 40, 4495960u);
    value2 = arg1 + 40u;
    word0 = value2;
    word1 = arg1 + 32u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4496120u);
    value2 = arg1 + 24u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    store<U32>(arg1, 16, 4497100u);
    value2 = arg1 + 16u;
    word0 = value2;
    word1 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 48);
    return arg2;
}

// 原函式 4425
U32 indirect4425(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4495720u);
    value2 = arg1 + 24u;
    word0 = value2;
    word1 = arg1 + 16u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 8, 4495940u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 32);
    return arg2;
}

// 原函式 4426
U32 indirect4426(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4495480u);
    value2 = arg1 + 24u;
    word0 = value2;
    word1 = arg1 + 16u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 8, 4495700u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 32);
    return arg2;
}

// 原函式 4427
U32 indirect4427(U32 arg1, U32 arg2) {
    U32 value2 = 0, word2;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4495460u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 16);
    return arg2;
}

// 原函式 4428
U32 indirect4428(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(48);
    store<U32>(arg1, 40, 4494640u);
    value2 = arg1 + 40u;
    word0 = value2;
    word1 = arg1 + 32u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4495040u);
    value2 = arg1 + 24u;
    word0 = value2;
    word1 = arg1 + 16u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 8, 4495440u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 48);
    return arg2;
}

// 原函式 4460
U32 indirect4460(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(48);
    store<U32>(arg1, 40, 4494620u);
    value2 = arg1 + 40u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    store<U32>(arg1, 32, 4497260u);
    value2 = arg1 + 32u;
    word0 = value2;
    word1 = arg1 + 24u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4497760u);
    value2 = arg1 + 16u;
    word0 = value2;
    word1 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 48);
    return arg2;
}

// 原函式 4461
U32 indirect4461(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4494100u);
    value2 = arg1 + 24u;
    word0 = value2;
    word1 = arg1 + 16u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 8, 4494600u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 32);
    return arg2;
}

// 原函式 4462
U32 indirect4462(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4493560u);
    value2 = arg1 + 24u;
    word0 = value2;
    word1 = arg1 + 16u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 8, 4494080u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 32);
    return arg2;
}

// 原函式 4463
U32 indirect4463(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4493020u);
    value2 = arg1 + 24u;
    word0 = value2;
    word1 = arg1 + 16u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 8, 4493540u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 32);
    return arg2;
}

// 原函式 4464
U32 indirect4464(U32 arg1, U32 arg2) {
    U32 value2 = 0, word2;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4493000u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 16);
    return arg2;
}

// 原函式 4493
void indirect4493(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4498280u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4498420u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4498560u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4499080u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 4494
U32 indirect4494(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4491060u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4492020u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4492980u);
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    store<U32>(arg1, 16, 4498260u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
    return arg2;
}

// 原函式 4495
U32 indirect4495(U32 arg1, U32 arg2) {
    U32 value2 = 0, word2;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4491040u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 16);
    return arg2;
}

// 原函式 4522
void indirect4522(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4499260u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4499400u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4499540u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4500060u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 4525
U32 indirect4525(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(48);
    store<U32>(arg1, 40, 4490040u);
    value2 = arg1 + 40u;
    word0 = value2;
    word1 = arg1 + 32u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4491020u);
    value2 = arg1 + 24u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    store<U32>(arg1, 16, 4499220u);
    value2 = arg1 + 16u;
    word0 = value2;
    word1 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 48);
    return arg2;
}

// 原函式 4526
U32 indirect4526(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4488700u);
    value2 = arg1 + 24u;
    word0 = value2;
    word1 = arg1 + 16u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 8, 4490020u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 32);
    return arg2;
}

// 原函式 4527
U32 indirect4527(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4487360u);
    value2 = arg1 + 24u;
    word0 = value2;
    word1 = arg1 + 16u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 8, 4488680u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 32);
    return arg2;
}

// 原函式 4565
void indirect4565(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4500660u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4500800u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4500940u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4501460u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 4574
U32 indirect4574(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4487340u);
    value2 = arg1 + 24u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    store<U32>(arg1, 16, 4500200u);
    value2 = arg1 + 16u;
    word0 = value2;
    word1 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
    return arg2;
}

// 原函式 4575
U32 indirect4575(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(48);
    store<U32>(arg1, 40, 4484200u);
    value2 = arg1 + 40u;
    word0 = value2;
    word1 = arg1 + 32u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4485760u);
    value2 = arg1 + 24u;
    word0 = value2;
    word1 = arg1 + 16u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 8, 4487320u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 48);
    return arg2;
}

// 原函式 4576
U32 indirect4576(U32 arg1, U32 arg2) {
    U32 value2 = 0, word2;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4484180u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 16);
    return arg2;
}

// 原函式 4608
void indirect4608(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4502020u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4502160u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4502300u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4502820u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 4647
void indirect4647(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4503360u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4503500u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4503640u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4504160u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 4681
void indirect4681(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4504520u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4504660u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4504800u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4505320u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 4710
void indirect4710(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4505520u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4505660u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4505800u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4506320u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 4737
void indirect4737(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4506480u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4506620u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4506760u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4507280u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 4855
void indirect4855(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4510600u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4510740u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4510880u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4511400u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 4929
void indirect4929(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4512720u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4512860u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4513000u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4513520u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 4931
void indirect4931(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4505500u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4506460u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4507420u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4512700u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 4958
void indirect4958(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4513700u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4513840u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4513980u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4514500u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 4999
void indirect4999(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4515100u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4515240u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4515380u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4515900u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 5052
void indirect5052(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4516900u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4517040u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4517180u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4517700u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 5099
void indirect5099(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4430844u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4430984u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4431124u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4431644u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 5109
void indirect5109(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, word0, word1;
    U32 word2;
    frame = clientmem::pushframe(32);
    if (!load<U32>(input, 4)) goto done2;
    store<U32>(frame, 24, input);
    store<U32>(frame, 8, 4484160u);
    value2 = frame + 8u;
    word0 = value2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    if (!(reinterpret_cast<U32(*)(U32, U32)>(word2)(word0, (frame + 24u)))) goto done2;
    if (!load<U32>(input, 8)) goto done2;
    store<U32>(frame, 12, input);
    value3 = frame + 20u;
    store<U32>(frame, 8, value3);
    store<U32>(frame, 24, 4501760u);
    value2 = frame + 24u;
    word0 = value2;
    value4 = frame + 8u;
    word1 = value4;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(frame, 8, input);
    store<U32>(frame, 12, value3);
    store<U32>(frame, 24, 4516200u);
    word0 = value2;
    word1 = value4;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 5127
U32 indirect5127(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4427896u);
    value1 = load<U32>(input, 96);
    word0 = value1;
    value2 = input + 80u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done3;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value1, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value1 = load<U32>(input, 72);
    word0 = value1;
    value2 = input + 56u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done6;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value1, 0) + 20u;
    done6:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value1 = load<U32>(input, 48);
    word0 = value1;
    value2 = input + 32u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done9;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value1, 0) + 20u;
    done9:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value1 = load<U32>(input, 24);
    word0 = value1;
    value2 = input + 8u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done12;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value1, 0) + 20u;
    done12:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    return input;
}

// 原函式 5129
void indirect5129(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0, word1, word2;
    store<U8>(arg1, 132, 1u);
    value3 = load<U32>(arg1, 140);
    if (!value3) goto done2;
    value2 = load<U32>(arg1, 148);
    value3 = value2 + (value3 << 2);
    if (arg2) {
        do {
            arg2 = load<U32>(value2, 0);
            if (!load<U32>(arg2, 104)) goto done6;
            word0 = arg2;
            word1 = 1u;
            word2 = load<U32>(arg2, 0);
            word2 = load<U32>(word2, 24);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            if (!load<U32>(arg2, 104)) goto done6;
            store<U32>(arg2, 104, 0u);
            value4 = load<U32>(arg2, 72);
            if (value4) {
                word0 = value4;
                word1 = load<U32>(value4, 0);
                word1 = load<U32>(word1, 24);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            arg2 = load<U32>(arg2, 96);
            if (!arg2) goto done6;
            word0 = arg2;
            word1 = load<U32>(arg2, 0);
            word1 = load<U32>(word1, 24);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        done6:;
            value2 = value2 + 4u;
            word0 = value2;
        } while (word0 != value3);
        goto done3;
    }
    do {
        arg2 = load<U32>(value2, 0);
        if (!load<U32>(arg2, 104)) goto done9;
        word0 = arg2;
        word1 = 0u;
        word2 = load<U32>(arg2, 0);
        word2 = load<U32>(word2, 24);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        if (!load<U32>(arg2, 104)) goto done9;
        store<U32>(arg2, 104, 0u);
        arg2 = load<U32>(arg2, 96);
        if (!arg2) goto done9;
        word0 = arg2;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 24);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    done9:;
        value2 = value2 + 4u;
        word0 = value2;
    } while (word0 != value3);
done3:;
    arg2 = load<U32>(arg1, 140);
    if (!arg2) goto done2;
    value2 = load<U32>(arg1, 148);
    value3 = value2 + (arg2 << 2);
    do {
        arg2 = load<U32>(value2, 0);
        store<U32>(value2, 0, 0u);
        if (arg2) {
            freeblock(indirect681(arg2));
        }
        value2 = value2 + 4u;
        word0 = value2;
    } while (word0 != value3);
done2:;
    store<U32>(arg1, 140, 0u);
}

// 原函式 5131
void indirect5131(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 word0, word1, word2;
    frame = clientmem::pushframe(48);
    value11 = arg1 + 108u;
    assignterminatedtext(value11, arg2);
    value4 = newblock(240u);
    store<U32>(value4, 104, 0u);
    store<U8>(value4, 128, 0u);
    store<U64>(value4, 108, 0ull);
    store<U32>(value4, 0, 4423608u);
    store<U32>(value4, 96, 0u);
    store<U32>(value4, 72, 0u);
    store<U32>(value4, 48, 0u);
    store<U32>(value4, 24, 0u);
    store<U8>(value4, 232, 0u);
    store<U32>(value4, 124, 3391571840u);
    store<U64>(value4, 116, 15951605298662211584ull);
    arg2 = load<U32>(arg1, 144);
    word0 = arg2;
    value7 = load<U32>(arg1, 140);
    value9 = value7 + 1u;
    if (word0 >= value9) {
        value5 = load<U32>(arg1, 148);
        goto done2;
    }
    value3 = arg2 ? (arg2 << 1) : 16u;
    do {
        value8 = value3;
        value3 = value8 << 1;
    } while (value8 < value9);
    value10 = load<U32>(arg1, 148);
    value5 = allocblock((value8 << 2));
    if (value7) {
        value3 = 0u;
        arg2 = value7;
        do {
            value12 = value3 << 2;
            value6 = value10 + value12;
            value13 = load<U32>(value6, 0);
            store<U32>(value6, 0, 0u);
            store<U32>((value5 + value12), 0u, value13);
            value6 = load<U32>(value6, 0);
            if (value6) {
                freeblock(indirect681(value6));
                arg2 = load<U32>(arg1, 140);
            }
            ++value3;
            word0 = value3;
        } while (word0 < arg2);
    }
    freeblock(value10);
    store<U32>(arg1, 148, value5);
    store<U32>(arg1, 144, value8);
done2:;
    store<U32>((value5 + (value7 << 2)), 0u, value4);
    store<U32>(arg1, 140, value9);
    store<U32>(frame, 0, 4428080u);
    store<U32>(frame, 16, frame);
    store<U32>(frame, 24, 4428080u);
    value3 = frame + 24u;
    store<U32>(frame, 40, value3);
    indirect570(value3, (value4 + 8u));
    arg2 = load<U32>(frame, 40);
    word1 = arg2;
    if (value3 == word1) {
        arg2 = frame + 24u;
        word0 = load<U32>(frame, 24) + 16u;
        goto done9;
    }
    if (arg2) {
        word0 = load<U32>(arg2, 0) + 20u;
    done9:;
        value3 = word0;
        word0 = arg2;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = load<U32>(frame, 16);
    word1 = arg2;
    if (frame == word1) {
        arg2 = frame;
        word0 = load<U32>(frame, 0) + 16u;
        goto done12;
    }
    if (arg2) {
        word0 = load<U32>(arg2, 0) + 20u;
    done12:;
        value3 = word0;
        word0 = arg2;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(frame, 4, arg1);
    store<U32>(frame, 0, 4428116u);
    store<U32>(frame, 16, frame);
    store<U32>(frame, 28, arg1);
    store<U32>(frame, 24, 4428116u);
    value3 = frame + 24u;
    store<U32>(frame, 40, value3);
    indirect570(value3, (value4 + 32u));
    arg2 = load<U32>(frame, 40);
    word1 = arg2;
    if (value3 == word1) {
        arg2 = frame + 24u;
        word0 = load<U32>(frame, 24) + 16u;
        goto done15;
    }
    if (arg2) {
        word0 = load<U32>(arg2, 0) + 20u;
    done15:;
        value3 = word0;
        word0 = arg2;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = load<U32>(frame, 16);
    word1 = arg2;
    if (frame == word1) {
        arg2 = frame;
        word0 = load<U32>(frame, 0) + 16u;
        goto done18;
    }
    if (arg2) {
        word0 = load<U32>(arg2, 0) + 20u;
    done18:;
        value3 = word0;
        word0 = arg2;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(frame, 0, 4428152u);
    store<U32>(frame, 16, frame);
    store<U32>(frame, 24, 4428152u);
    value3 = frame + 24u;
    store<U32>(frame, 40, value3);
    indirect570(value3, (value4 + 56u));
    arg2 = load<U32>(frame, 40);
    word1 = arg2;
    if (value3 == word1) {
        arg2 = frame + 24u;
        word0 = load<U32>(frame, 24) + 16u;
        goto done21;
    }
    if (arg2) {
        word0 = load<U32>(arg2, 0) + 20u;
    done21:;
        value3 = word0;
        word0 = arg2;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = load<U32>(frame, 16);
    word1 = arg2;
    if (frame == word1) {
        arg2 = frame;
        word0 = load<U32>(frame, 0) + 16u;
        goto done24;
    }
    if (arg2) {
        word0 = load<U32>(arg2, 0) + 20u;
    done24:;
        value3 = word0;
        word0 = arg2;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(frame, 8, value4);
    store<U32>(frame, 4, arg1);
    store<U32>(frame, 0, 4428188u);
    store<U32>(frame, 16, frame);
    store<U32>(frame, 24, 4428188u);
    store<U64>(frame, 28, load<U64>(frame, 4));
    value3 = frame + 24u;
    store<U32>(frame, 40, value3);
    indirect570(value3, (value4 + 80u));
    arg2 = load<U32>(frame, 40);
    word1 = arg2;
    if (value3 == word1) {
        arg2 = frame + 24u;
        word0 = load<U32>(frame, 24) + 16u;
        goto done27;
    }
    if (arg2) {
        word0 = load<U32>(arg2, 0) + 20u;
    done27:;
        value3 = word0;
        word0 = arg2;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = load<U32>(frame, 16);
    word1 = arg2;
    if (frame == word1) {
        arg2 = frame;
        word0 = load<U32>(frame, 0) + 16u;
        goto done30;
    }
    if (arg2) {
        word0 = load<U32>(arg2, 0) + 20u;
    done30:;
        value3 = word0;
        word0 = arg2;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = load<U32>(arg1, 108);
    arg1 = U32(load<S8>(arg1, 119));
    store<U32>(value4, 104, 1u);
    word0 = value4;
    word1 = U32(S32(arg1) < 0) ? arg2 : value11;
    word2 = load<U32>(value4, 0);
    word2 = load<U32>(word2, 16);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(frame, 48);
}

// 原函式 5132
void indirect5132(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0, word1, word2;
    if (!load<U8>(input, 132)) goto done2;
    if (!load<U32>(input, 104)) goto done2;
    word0 = input;
    value2 = load<U8>(input, 133);
    word1 = value2;
    word2 = load<U32>(input, 0);
    word2 = load<U32>(word2, 24);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    value1 = load<U32>(input, 104);
    if (value2) {
        if (!value1) goto done2;
        store<U32>(input, 104, 0u);
        value2 = load<U32>(input, 72);
        if (value2) {
            word0 = value2;
            word1 = load<U32>(value2, 0);
            word1 = load<U32>(word1, 24);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        value1 = load<U32>(input, 96);
        if (value1) goto done3;
        goto done2;
    }
    if (!value1) goto done2;
    store<U32>(input, 104, 0u);
    value1 = load<U32>(input, 96);
    if (!value1) goto done2;
done3:;
    word0 = value1;
    word1 = load<U32>(value1, 0);
    word1 = load<U32>(word1, 24);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done2:;
    indirect1513(input);
    indirect1224(input);
    value4 = load<U32>(input, 140);
    if (!value4) goto done6;
    value2 = load<U32>(input, 148);
    value1 = value2;
    word0 = value1;
    value5 = value4 & 3u;
    if (value5) {
        value1 = value2;
        do {
            value6 = load<U32>(value1, 0);
            word0 = value6;
            word1 = load<U32>(value6, 0);
            word1 = load<U32>(word1, 12);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            value1 = value1 + 4u;
            ++value3;
            word0 = value3;
        } while (word0 != value5);
    }
    if (((value4 - 1u) & 1073741823u) <= 2u) goto done6;
    value3 = value2 + (value4 << 2);
    do {
        value2 = load<U32>(value1, 0);
        word0 = value2;
        word1 = load<U32>(value2, 0);
        word1 = load<U32>(word1, 12);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        value2 = load<U32>(value1, 4);
        word0 = value2;
        word1 = load<U32>(value2, 0);
        word1 = load<U32>(word1, 12);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        value2 = load<U32>(value1, 8);
        word0 = value2;
        word1 = load<U32>(value2, 0);
        word1 = load<U32>(word1, 12);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        value2 = load<U32>(value1, 12);
        word0 = value2;
        word1 = load<U32>(value2, 0);
        word1 = load<U32>(word1, 12);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        value1 = value1 + 16u;
        word0 = value1;
    } while (word0 != value3);
done6:;
    value2 = load<U32>(input, 152);
    if (value2) {
        value1 = load<U32>(input, 160);
        value2 = value1 + (value2 << 2);
        do {
            value3 = load<U32>(value1, 0);
            store<U32>(value1, 0, 0u);
            if (value3) {
                freeblock(indirect681(value3));
            }
            value1 = value1 + 4u;
            word0 = value1;
        } while (word0 != value2);
    }
    store<U32>(input, 152, 0u);
}

// 原函式 5149
void indirect5149(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(6257256u, 0);
    if (input == 6257240u) {
        word0 = load<U32>(6257240u, 0) + 16u;
        goto done3;
    }
    if (input) {
        word0 = load<U32>(input, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = input;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(6257224u, 0, 0u);
    freeblock(load<U32>(6257232u, 0));
}

// 原函式 5154
void indirect5154(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0, word1, word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(16);
    store<U32>(input, 0, 4429176u);
    value4 = load<U32>((input + 2152u), 0u);
    value1 = load<U32>((input + 2144u), 0u);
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
        value4 = load<U32>(input, 2152);
    }
    store<U32>(input, 2144, 0u);
    freeblock(value4);
    indirect894((input + 16u));
    freeblock(input);
    clientmem::popframe(frame, 16);
}

// 原函式 5155
U32 indirect5155(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0, word1, word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(16);
    store<U32>(input, 0, 4429176u);
    value4 = load<U32>((input + 2152u), 0u);
    value1 = load<U32>((input + 2144u), 0u);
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
        value4 = load<U32>(input, 2152);
    }
    store<U32>(input, 2144, 0u);
    freeblock(value4);
    indirect894((input + 16u));
    clientmem::popframe(frame, 16);
    return input;
}

// 原函式 5159
void indirect5159(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    store<U32>(5215256u, 0, 4429176u);
    value3 = load<U32>(5217408u, 0);
    input = load<U32>(5217400u, 0);
    if (input) {
        value5 = value3 + (input << 5);
        value6 = load<U64>(4429136u, 0);
        do {
            value1 = load<U32>(value3, 8);
            value4 = load<U32>(value3, 0);
            if (value4) {
                input = value1;
                if (value4 & 1u) {
                    input = load<U8>(value1, 52);
                    if (input != 255u) {
                        store<U64>(frame, 8, value6);
                        word0 = frame;
                        word1 = value1 + 4u;
                        word2 = load<U32>(((frame + 8u) + (input << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value1, 52, 255u);
                    input = value1 + 56u;
                }
                if ((value4 - 1u) & 536870911u) {
                    value1 = value1 + (value4 * 56u);
                    do {
                        value4 = load<U8>(input, 52);
                        if (value4 != 255u) {
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = input + 4u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(input, 52, 255u);
                        value4 = load<U8>(input, 108);
                        if (value4 != 255u) {
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = input + 60u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(input, 108, 255u);
                        input = input + 112u;
                        word0 = input;
                    } while (word0 != value1);
                }
                value1 = load<U32>(value3, 8);
            }
            store<U32>(value3, 0, 0u);
            freeblock(value1);
            value3 = value3 + 32u;
            word0 = value3;
        } while (word0 != value5);
        value3 = load<U32>(5217408u, 0);
    }
    store<U32>(5217400u, 0, 0u);
    freeblock(value3);
    indirect894(5215272u);
    clientmem::popframe(frame, 16);
}

// 原函式 5160
void indirect5160(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0, word1;
    input = load<U32>(5215244u, 0);
    value1 = load<U32>(5215236u, 0);
    if (value1) {
        value4 = input + (value1 * 288u);
        do {
            word0 = browserhooks398((input + 244u));
            value1 = load<U32>(input, 208);
            store<U32>(input, 208, 0u);
            if (value1) {
                word0 = value1;
                word1 = load<U32>(value1, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            textview{input, 176}.release();
            textview{input, 124}.release();
            if (S32(load<S8>(input, 75)) < 0) {
                freeblock((load<U32>((input + 64u), 0u)));
            }
            value2 = load<U32>(input, 32);
            if (value2) {
                store<U32>(value2, 0, (load<U32>(value2, 0) - 1u));
                value1 = load<U32>(input, 40);
                value3 = load<U32>(input, 36);
                if (value3) {
                    store<U32>(value3, 8, value1);
                    value1 = load<U32>(input, 40);
                    goto done9;
                }
                store<U32>(value2, 4, value1);
            done9:;
                store<U32>((value1 ? (value1 + 4u) : (value2 + 8u)), 0u, value3);
                store<U32>(input, 40, 0u);
                store<U64>(input, 32, 0ull);
            }
            input = input + 288u;
            word0 = input;
        } while (word0 != value4);
        input = load<U32>(5215244u, 0);
    }
    store<U32>(5215236u, 0, 0u);
    freeblock(input);
}

// 原函式 5164
U32 indirect5164(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    frame = clientmem::pushframe(16);
    if (U32(load<U8>(arg2, 0)) == 1u) {
        if (!load<U8>(arg2, 1)) goto done2;
    }
    arg2 = load<U16>(arg2, 0);
    value4 = arg2 & 255u;
    value5 = value4 - 94u;
    if (((1u << (value5 & 31)) & 16794625u) ? U32(value5 <= 24u) : 0u) goto done2;
    switch ((value4 - 1u)) {
        case 0: goto done2;
        case 1: goto done4;
        case 2: goto done4;
        case 3: goto done2;
        default: goto done4;
    }
done4:;
    if (arg2 > 2047u) goto done2;
    if ((arg2 & 65024u) == 2048u) goto done2;
    if (!recordwriters1057(arg1, arg2)) goto done2;
    store<U16>(frame, 8, arg2);
    word0 = load<U32>(arg1, 0);
    value3 = load<U32>(word0, 20);
    store<U16>(frame, 6, arg2);
    word0 = reinterpret_cast<U32(*)(U32, U32)>(value3)(arg1, (frame + 6u));
    value3 = 0u;
    if (!load<U8>(5662554u, 0)) goto done2;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done2;
    value3 = U32(!load<U8>(arg1, 48));
done2:;
    clientmem::popframe(frame, 16);
    return value3;
}

// 原函式 5166
void indirect5166(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, word0, word1, word2;
    frame = clientmem::pushframe(48);
    if (!load<U8>(5662554u, 0)) goto done2;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done2;
    if (load<U8>(arg1, 48)) goto done2;
    if (load<U8>(arg2, 0)) {
        value4 = load<U16>(arg2, 0);
        store<U16>(frame, 24, value4);
        word0 = load<U32>(arg1, 0);
        value5 = load<U32>(word0, 36);
        store<U16>(frame, 6, value4);
        word2 = reinterpret_cast<U32(*)(U32, U32)>(value5)(arg1, (frame + 6u));
        if ((word2 ? 0u : arg3)) goto done2;
        if ((value4 & 255u)) goto done6;
    }
    if (!load<U32>(arg1, 32)) goto done5;
    arg2 = load<U32>(arg1, 36);
    word0 = arg2;
    if (!word0) goto done5;
    store<U32>(arg1, 32, 0u);
    word0 = load<U32>(arg1, 24);
    word0 = fillmemory(word0, 128u, (arg2 + 8u));
    store<U8>((load<U32>(arg1, 24) + arg2), 0u, 255u);
    arg2 = load<U32>(arg1, 36);
    store<U32>(arg1, 44, U32(U32(U32(arg2 == 7u) ? 6u : (arg2 - (arg2 >> 3))) - load<U32>(arg1, 32)));
    goto done5;
done6:;
    value6 = value4 >> 8;
    store<U16>(frame, 16, value4);
    word0 = load<U32>(arg1, 0);
    value5 = load<U32>(word0, 20);
    store<U16>(frame, 4, value4);
    value5 = reinterpret_cast<U32(*)(U32, U32)>(value5)(arg1, (frame + 4u));
    switch ((arg3 + 1u)) {
        case 0: goto done10;
        case 1: goto done9;
        default: goto done8;
    }
done10:;
    value7 = frame + 32u;
    arg3 = arg1 + 24u;
    ensurebytekeypair(value7, arg3, arg2);
    store<U32>(load<U32>(frame, 36), 4u, 0u);
    store<U16>(frame, 8, value4);
    word0 = load<U32>(arg1, 0);
    value8 = load<U32>(word0, 20);
    store<U16>(frame, 2, value4);
    value8 = reinterpret_cast<U32(*)(U32, U32)>(value8)(arg1, (frame + 2u));
    value9 = recordwriters1057(arg1, value4);
    ensurebytekeypair(value7, arg3, arg2);
    word0 = load<U32>(frame, 36);
    value5 = U32(value5 > value8) ? value8 : value5;
    store<U32>(word0, 4, U32(U32(value5 > value9) ? value9 : value5));
    ensurebytekeypair(value7, arg3, arg2);
    word0 = load<U32>(frame, 36);
    if (load<U32>(word0, 4)) goto done5;
    recordwriters2296(arg3, value4, value6);
    goto done5;
done9:;
    recordwriters2296((arg1 + 24u), value4, value6);
    goto done5;
done8:;
    value5 = arg1 + 24u;
    recordwriters1064((frame + 32u), value5, value4, value6);
    word0 = load<U32>(frame, 32);
    word1 = load<U32>(arg1, 24);
    if (word0 != (word1 + load<U32>(arg1, 36))) {
        value6 = frame + 32u;
        ensurebytekeypair(value6, value5, arg2);
        word0 = load<U32>(frame, 36);
        value7 = load<U32>(word0, 4);
        ensurebytekeypair(value6, value5, arg2);
        store<U32>(load<U32>(frame, 36), 4u, 0u);
        value4 = recordwriters1057(arg1, value4);
        ensurebytekeypair(value6, value5, arg2);
        word0 = load<U32>(frame, 36);
        arg2 = arg3 + value7;
        store<U32>(word0, 4, U32(U32(arg2 > value4) ? value4 : arg2));
        goto done5;
    }
    value4 = recordwriters1057(arg1, value4);
    arg3 = U32(arg3 > value4) ? value4 : arg3;
    word0 = arg3;
    if (!word0) goto done5;
    ensurebytekeypair((frame + 32u), value5, arg2);
    store<U32>(load<U32>(frame, 36), 4u, arg3);
done5:;
    indirect2297(arg1);
done2:;
    clientmem::popframe(frame, 48);
}

// 原函式 5175
void indirect5175(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(112);
    value4 = load<U32>(arg2, 0);
    if ((value4 & 4294967294u) != 200u) {
        value6 = load<U64>(arg2, 4);
        store<U32>(frame, 16, value4);
        store<U64>(frame, 20, U64(__builtin_rotateleft64(value6, 32ull)));
        recordwriters381(377521u, (frame + 16u));
        store<U8>(frame, 96, 0u);
        store<U8>(frame, 72, 0u);
        arg1 = load<U32>(arg1, 24);
        if (!arg1) goto done2;
        word0 = arg1;
        word1 = frame + 72u;
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 24);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        if (!load<U8>(frame, 96)) goto done3;
        textview{frame, 84}.release();
        if (S32(load<S8>(frame, 83)) >= 0) goto done3;
        freeblock(load<U32>(frame, 72));
        goto done3;
    }
    store<U8>(frame, 56, 0u);
    store<U32>(frame, 52, 5u);
    store<U32>(frame, 48, 384014u);
    store<U32>(frame, 108, arg3);
    store<U8>(frame, 107, 0u);
    value4 = frame + 107u;
    store<U32>(frame, 84, value4);
    value5 = frame + 108u;
    store<U32>(frame, 80, value5);
    store<U32>(frame, 76, value4);
    store<U32>(frame, 72, value5);
    store<U32>(frame, 32, (frame + 72u));
    word0 = frame + 32u;
    word1 = frame + 48u;
    word2 = load<U32>(4432240u, 0);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    word0 = 0u;
    if (load<U8>(frame, 107)) goto done6;
    word0 = 0u;
    value4 = load<U32>(frame, 108);
    if (!value4) goto done6;
    word0 = 0u;
    if (load<U32>(value4, 0) != 3u) goto done6;
    word0 = load<U32>(value4, 8);
done6:;
    value4 = word0;
    store<U8>(frame, 56, 0u);
    store<U32>(frame, 52, 8u);
    store<U32>(frame, 48, 399533u);
    store<U32>(frame, 108, arg3);
    store<U8>(frame, 107, 0u);
    arg3 = frame + 107u;
    store<U32>(frame, 84, arg3);
    value5 = frame + 108u;
    store<U32>(frame, 80, value5);
    store<U32>(frame, 76, arg3);
    store<U32>(frame, 72, value5);
    store<U32>(frame, 32, (frame + 72u));
    word0 = frame + 32u;
    word1 = frame + 48u;
    word2 = load<U32>(4432248u, 0);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(frame, 107)) goto done9;
    if (!value4) goto done9;
    arg3 = load<U32>(frame, 108);
    if (!arg3) goto done9;
    store<U64>((frame + 64u), 0u, 0ull);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    if ((frame + 48u) == value4) goto done7;
    if (!(S32(load<S8>(value4, 11)) < 0)) {
        store<U32>(frame, 56, load<U32>(value4, 8));
        store<U64>(frame, 48, load<U64>(value4, 0));
        goto done7;
    done9:;
        arg3 = load<U32>(arg2, 8);
        value4 = load<U32>(arg2, 0);
        store<U32>(frame, 8, load<U32>(arg2, 4));
        store<U32>(frame, 4, arg3);
        store<U32>(frame, 0, value4);
        recordwriters381(377492u, frame);
        store<U8>(frame, 96, 0u);
        store<U8>(frame, 72, 0u);
        arg1 = load<U32>(arg1, 24);
        if (!arg1) goto done2;
        word0 = arg1;
        word1 = frame + 72u;
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 24);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        if (!load<U8>(frame, 96)) goto done3;
        textview{frame, 84}.release();
        if (S32(load<S8>(frame, 83)) >= 0) goto done3;
        freeblock(load<U32>(frame, 72));
        goto done3;
    }
    word1 = load<U32>(value4, 0);
    word2 = load<U32>(value4, 4);
    word0 = assigninlinetext((frame + 48u), word1, word2);
done7:;
    strings2438((frame + 32u), arg3);
    textview{frame, 60}.release();
    store<U64>(frame, 60, load<U64>(frame, 32));
    store<U32>(frame, 68, load<U32>(frame, 40));
    arg2 = load<U32>(frame, 56);
    store<U32>(frame, 56, 0u);
    store<U32>(frame, 80, arg2);
    value6 = load<U64>(frame, 48);
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 72, value6);
    store<U32>(frame, 92, load<U32>(frame, 68));
    store<U64>(frame, 84, load<U64>(frame, 60));
    store<U64>(frame, 60, 0ull);
    store<U32>(frame, 68, 0u);
    store<U8>(frame, 96, 1u);
    arg1 = load<U32>(arg1, 24);
    if (!arg1) goto done2;
    word0 = arg1;
    word1 = frame + 72u;
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 24);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (!load<U8>(frame, 96)) goto done12;
    textview{frame, 84}.release();
    textview{frame, 72}.release();
done12:;
    textview{frame, 60}.release();
    textview{frame, 48}.release();
done3:;
    clientmem::popframe(frame, 112);
    return;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 5176
void indirect5176(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    store<U32>(arg2, 0, 4432208u);
    value2 = load<U32>(arg1, 24);
    if (!value2) {
        store<U32>(arg2, 24, 0u);
        return;
    }
    if ((arg1 + 8u) == value2) {
        word0 = arg2;
        arg2 = arg2 + 8u;
        store<U32>(word0, 24, arg2);
        arg1 = load<U32>(arg1, 24);
        word0 = arg1;
        word1 = arg2;
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        return;
    }
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(arg2, 24, reinterpret_cast<U32(*)(U32)>(word2)(value2));
}

// 原函式 5177
U32 indirect5177(U32 input) {
    U32 value2 = 0, word0, word1, word2;
    const U32 allocatedblock = newblock(32u);
    store<U32>(allocatedblock, 0, 4432208u);
    value2 = load<U32>(input, 24);
    if (!value2) {
        store<U32>(allocatedblock, 24, 0u);
        return allocatedblock;
    }
    if ((input + 8u) == value2) {
        input = allocatedblock + 8u;
        store<U32>(allocatedblock, 24, input);
        word0 = value2;
        word1 = input;
        word2 = load<U32>(value2, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        return allocatedblock;
    }
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(allocatedblock, 24, reinterpret_cast<U32(*)(U32)>(word2)(value2));
    return allocatedblock;
}

// 原函式 5178
void indirect5178(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4432208u);
    value1 = load<U32>(input, 24);
    word0 = value1;
    value2 = input + 8u;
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
    freeblock(input);
}

// 原函式 5179
U32 indirect5179(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4432208u);
    value1 = load<U32>(input, 24);
    word0 = value1;
    value2 = input + 8u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done3;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value1, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    return input;
}

// 原函式 5180
void indirect5180(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word1, word2;
    frame = clientmem::pushframe(48);
    value3 = load<U32>(arg2, 8);
    value4 = load<U32>(arg2, 0);
    store<U32>(frame, 8, load<U32>(arg2, 4));
    store<U32>(frame, 4, value3);
    store<U32>(frame, 0, value4);
    recordwriters381(377552u, frame);
    store<U8>(frame, 40, 0u);
    store<U8>(frame, 16, 0u);
    arg1 = load<U32>(arg1, 24);
    if (arg1) {
        word0 = arg1;
        word1 = frame + 16u;
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 24);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        if (!load<U8>(frame, 40)) goto done3;
        textview{frame, 28}.release();
        textview{frame, 16}.release();
    done3:;
        clientmem::popframe(frame, 48);
        return;
    }
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 5181
void indirect5181(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    store<U32>(arg2, 0, 4432264u);
    value2 = load<U32>(arg1, 24);
    if (!value2) {
        store<U32>(arg2, 24, 0u);
        return;
    }
    if ((arg1 + 8u) == value2) {
        word0 = arg2;
        arg2 = arg2 + 8u;
        store<U32>(word0, 24, arg2);
        arg1 = load<U32>(arg1, 24);
        word0 = arg1;
        word1 = arg2;
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        return;
    }
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(arg2, 24, reinterpret_cast<U32(*)(U32)>(word2)(value2));
}

// 原函式 5182
U32 indirect5182(U32 input) {
    U32 value2 = 0, word0, word1, word2;
    const U32 allocatedblock = newblock(32u);
    store<U32>(allocatedblock, 0, 4432264u);
    value2 = load<U32>(input, 24);
    if (!value2) {
        store<U32>(allocatedblock, 24, 0u);
        return allocatedblock;
    }
    if ((input + 8u) == value2) {
        input = allocatedblock + 8u;
        store<U32>(allocatedblock, 24, input);
        word0 = value2;
        word1 = input;
        word2 = load<U32>(value2, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        return allocatedblock;
    }
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(allocatedblock, 24, reinterpret_cast<U32(*)(U32)>(word2)(value2));
    return allocatedblock;
}

// 原函式 5183
void indirect5183(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4432264u);
    value1 = load<U32>(input, 24);
    word0 = value1;
    value2 = input + 8u;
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
    freeblock(input);
}

// 原函式 5184
U32 indirect5184(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4432264u);
    value1 = load<U32>(input, 24);
    word0 = value1;
    value2 = input + 8u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done3;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value1, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    return input;
}

// 原函式 5185
void indirect5185(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0, word1, word2;
    U32 word3;
    U64 value5 = 0;
    value2 = stackptr + 4294967232u;
    stackptr = value2;
    store<U32>(value2, 48, 0u);
    store<U32>(value2, 40, 0u);
    store<U64>(value2, 32, 0ull);
    value4 = load<U32>(arg2, 8);
    value3 = load<U32>(arg2, 4);
    store<U32>(value2, 8, (value2 + 48u));
    recordwriters1625((value2 + 8u), value3, (value3 + value4), (value2 + 32u));
    word0 = load<U32>(value2, 36);
    value3 = load<S8>(value2, 43);
    if (U32(S32(value3) < 0) ? word0 : (value3 & 255u)) {
        concatcstringtext((value2 + 8u), 427563u, (value2 + 32u));
        textview{value2, 32}.release();
        store<U32>(value2, 40, load<U32>(value2, 16));
        value5 = load<U64>(value2, 8);
        store<U64>(value2, 32, value5);
        store<U32>(value2, 28, 0u);
        word1 = load<U32>(value2, 36);
        arg2 = load<S8>(value2, 43);
        word2 = arg2;
        arg2 = S32(arg2) < 0;
        store<U32>(value2, 16, (arg2 ? word1 : (word2 & 255u)));
        store<U64>(value2, 20, 0ull);
        store<U32>(value2, 8, 0u);
        store<U32>(value2, 12, (arg2 ? U32(value5) : (value2 + 32u)));
        arg1 = load<U32>(arg1, 48);
        if (!arg1) goto done2;
        word0 = arg1;
        word1 = value2 + 8u;
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 24);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        store<U32>(value2, 20, 0u);
        freeblock(load<U32>(value2, 28));
        goto done3;
    }
    arg1 = load<U32>(arg1, 24);
    if (!arg1) goto done2;
    word0 = arg1;
    word1 = arg2;
    word2 = value2 + 48u;
    word3 = load<U32>(arg1, 0);
    word3 = load<U32>(word3, 24);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
done3:;
    textview{value2, 32}.release();
    word0 = owners420((value2 + 48u));
    clientmem::popframe(value2, 64);
    return;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 5186
void indirect5186(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1;
    value2 = input + 8u;
    value1 = load<U32>(input, 48);
    word0 = value1;
    value3 = input + 32u;
    if (word0 == value3) {
        word0 = load<U32>(value3, 0) + 16u;
        goto done3;
    }
    if (value1) {
        value3 = value1;
        word0 = load<U32>(value3, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = value3;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value1 = load<U32>(input, 24);
    if (value2 == value1) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done6;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value2, 0) + 20u;
    done6:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    freeblock(input);
}

// 原函式 5187
void indirect5187(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1;
    value2 = input + 8u;
    value3 = load<U32>(input, 48);
    word0 = value3;
    value1 = input + 32u;
    if (word0 == value1) {
        word0 = load<U32>(value1, 0) + 16u;
        goto done3;
    }
    if (value3) {
        value1 = value3;
        word0 = load<U32>(value1, 0) + 20u;
    done3:;
        value3 = word0;
        word0 = value1;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    input = load<U32>(input, 24);
    if (value2 == input) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done6;
    }
    if (input) {
        value2 = input;
        word0 = load<U32>(input, 0) + 20u;
    done6:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
}

// 原函式 5188
void indirect5188(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    store<U32>(arg2, 0, 4553800u);
    value2 = load<U32>(arg1, 24);
    if (!value2) {
        store<U32>(arg2, 24, 0u);
        goto done2;
    }
    if ((arg1 + 8u) == value2) {
        value2 = arg2 + 8u;
        store<U32>(arg2, 24, value2);
        value3 = load<U32>(arg1, 24);
        word0 = value3;
        word1 = value2;
        word2 = load<U32>(value3, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done2;
    }
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(arg2, 24, reinterpret_cast<U32(*)(U32)>(word2)(value2));
done2:;
    value2 = load<U32>(arg1, 48);
    if (!value2) {
        store<U32>(arg2, 48, 0u);
        return;
    }
    if ((arg1 + 32u) == value2) {
        word0 = arg2;
        arg2 = arg2 + 32u;
        store<U32>(word0, 48, arg2);
        arg1 = load<U32>(arg1, 48);
        word0 = arg1;
        word1 = arg2;
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        return;
    }
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(arg2, 48, reinterpret_cast<U32(*)(U32)>(word2)(value2));
}

// 原函式 5189
U32 indirect5189(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1, word2;
    value1 = newblock(56u);
    store<U32>(value1, 0, 4553800u);
    value2 = load<U32>(input, 24);
    if (!value2) {
        store<U32>(value1, 24, 0u);
        goto done2;
    }
    if ((input + 8u) == value2) {
        value3 = value1 + 8u;
        store<U32>(value1, 24, value3);
        word0 = value2;
        word1 = value3;
        word2 = load<U32>(value2, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done2;
    }
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(value1, 24, reinterpret_cast<U32(*)(U32)>(word2)(value2));
done2:;
    value2 = load<U32>(input, 48);
    if (!value2) {
        store<U32>(value1, 48, 0u);
        return value1;
    }
    if ((input + 32u) == value2) {
        input = value1 + 32u;
        store<U32>(value1, 48, input);
        word0 = value2;
        word1 = input;
        word2 = load<U32>(value2, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        return value1;
    }
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(value1, 48, reinterpret_cast<U32(*)(U32)>(word2)(value2));
    return value1;
}

// 原函式 5190
void indirect5190(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1;
    store<U32>(input, 0, 4553800u);
    value2 = input + 8u;
    value1 = load<U32>(input, 48);
    word0 = value1;
    value3 = input + 32u;
    if (word0 == value3) {
        word0 = load<U32>(value3, 0) + 16u;
        goto done3;
    }
    if (value1) {
        value3 = value1;
        word0 = load<U32>(value3, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = value3;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value1 = load<U32>(input, 24);
    if (value2 == value1) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done6;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value2, 0) + 20u;
    done6:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    freeblock(input);
}

// 原函式 5191
U32 indirect5191(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1;
    store<U32>(input, 0, 4553800u);
    value3 = input + 8u;
    value2 = load<U32>(input, 48);
    word0 = value2;
    value1 = input + 32u;
    if (word0 == value1) {
        word0 = load<U32>(value1, 0) + 16u;
        goto done3;
    }
    if (value2) {
        value1 = value2;
        word0 = load<U32>(value1, 0) + 20u;
    done3:;
        value2 = word0;
        word0 = value1;
        word1 = load<U32>(value2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value1 = load<U32>(input, 24);
    if (value3 == value1) {
        word0 = load<U32>(value3, 0) + 16u;
        goto done6;
    }
    if (value1) {
        value3 = value1;
        word0 = load<U32>(value1, 0) + 20u;
    done6:;
        value2 = word0;
        word0 = value3;
        word1 = load<U32>(value2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    return input;
}

// 原函式 5192
void indirect5192(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, frame = 0, word0, word1;
    U32 word2;
    frame = clientmem::pushframe(32);
    value2 = load<U32>(input, 4);
    store<U32>(frame, 28, 0u);
    store<U64>(frame, 20, 0ull);
    store<U32>(frame, 8, U32(load<U16>(input, 42)));
    value1 = load<U32>(input, 12);
    store<U32>(frame, 16, load<U64>(input, 16));
    store<U32>(frame, 12, value1);
    value1 = load<U32>(value2, 16);
    if (value1) {
        word0 = value1;
        word1 = frame + 8u;
        word2 = load<U32>(value1, 0);
        word2 = load<U32>(word2, 24);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        value1 = load<U32>(value2, 80);
        value3 = load<U32>(value2, 72);
        if (value3) {
            value3 = value1 + (value3 * 12u);
            do {
                textview{value1}.release();
                value1 = value1 + 12u;
                word0 = value1;
            } while (word0 != value3);
            value1 = load<U32>(value2, 80);
        }
        store<U32>(value2, 72, 0u);
        freeblock(value1);
        store<U32>(value2, 60, 0u);
        freeblock(load<U32>(value2, 68));
        textview{value2, 48}.release();
        value3 = load<U32>(value2, 40);
        word0 = value3;
        value1 = value2 + 24u;
        if (word0 == value1) {
            word0 = load<U32>(value1, 0) + 16u;
            goto done8;
        }
        if (value3) {
            value1 = value3;
            word0 = load<U32>(value1, 0) + 20u;
        done8:;
            value3 = word0;
            word0 = value1;
            word1 = load<U32>(value3, 0);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        value1 = load<U32>(value2, 16);
        if (value2 == value1) {
            value1 = value2;
            word0 = load<U32>(value2, 0) + 16u;
            goto done11;
        }
        if (value1) {
            word0 = load<U32>(value1, 0) + 20u;
        done11:;
            value3 = word0;
            word0 = value1;
            word1 = load<U32>(value3, 0);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        freeblock(value2);
        browserhooks2300(input);
        store<U32>(frame, 20, 0u);
        freeblock(load<U32>(frame, 28));
        clientmem::popframe(frame, 32);
        return;
    }
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 5193
void indirect5193(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, frame = 0, word0, word1;
    U32 word2;
    frame = clientmem::pushframe(32);
    value2 = load<U32>(input, 4);
    store<U32>(frame, 28, 0u);
    store<U64>(frame, 20, 0ull);
    value1 = U32(load<U16>(input, 42));
    store<U32>(frame, 16, 0u);
    store<U32>(frame, 12, 4601969u);
    store<U32>(frame, 8, value1);
    value1 = load<U32>(value2, 40);
    if (value1) {
        word0 = value1;
        word1 = frame + 8u;
        word2 = load<U32>(value1, 0);
        word2 = load<U32>(word2, 24);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        value1 = load<U32>(value2, 80);
        value3 = load<U32>(value2, 72);
        if (value3) {
            value3 = value1 + (value3 * 12u);
            do {
                textview{value1}.release();
                value1 = value1 + 12u;
                word0 = value1;
            } while (word0 != value3);
            value1 = load<U32>(value2, 80);
        }
        value3 = value2 + 24u;
        store<U32>(value2, 72, 0u);
        freeblock(value1);
        store<U32>(value2, 60, 0u);
        freeblock(load<U32>(value2, 68));
        textview{value2, 48}.release();
        value1 = load<U32>(value2, 40);
        if (value3 == value1) {
            word0 = load<U32>(value3, 0) + 16u;
            goto done8;
        }
        if (value1) {
            value3 = value1;
            word0 = load<U32>(value3, 0) + 20u;
        done8:;
            value1 = word0;
            word0 = value3;
            word1 = load<U32>(value1, 0);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        value1 = load<U32>(value2, 16);
        if (value2 == value1) {
            value1 = value2;
            word0 = load<U32>(value2, 0) + 16u;
            goto done11;
        }
        if (value1) {
            word0 = load<U32>(value1, 0) + 20u;
        done11:;
            value3 = word0;
            word0 = value1;
            word1 = load<U32>(value3, 0);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        freeblock(value2);
        browserhooks2300(input);
        store<U32>(frame, 20, 0u);
        freeblock(load<U32>(frame, 28));
        clientmem::popframe(frame, 32);
        return;
    }
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 5198
void indirect5198(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(6237368u, 0);
    if (input == 6237352u) {
        word0 = load<U32>(6237352u, 0) + 16u;
        goto done3;
    }
    if (input) {
        word0 = load<U32>(input, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = input;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(6237336u, 0, 0u);
    freeblock(load<U32>(6237344u, 0));
}

// 原函式 5199
void indirect5199(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0, word1;
    input = load<U32>(6237316u, 0);
    value1 = load<U32>(6237308u, 0);
    if (value1) {
        value4 = input + (value1 * 304u);
        do {
            word0 = browserhooks398((input + 264u));
            value1 = load<U32>(input, 228);
            store<U32>(input, 228, 0u);
            if (value1) {
                word0 = value1;
                word1 = load<U32>(value1, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            textview{input, 196}.release();
            textview{input, 144}.release();
            textview{input, 84}.release();
            value2 = load<U32>(input, 52);
            if (value2) {
                store<U32>(value2, 0, (load<U32>(value2, 0) - 1u));
                value1 = load<U32>(input, 60);
                value3 = load<U32>(input, 56);
                if (value3) {
                    store<U32>(value3, 8, value1);
                    value1 = load<U32>(input, 60);
                    goto done9;
                }
                store<U32>(value2, 4, value1);
            done9:;
                store<U32>((value1 ? (value1 + 4u) : (value2 + 8u)), 0u, value3);
                store<U32>(input, 60, 0u);
                store<U64>(input, 52, 0ull);
            }
            input = input + 304u;
            word0 = input;
        } while (word0 != value4);
        input = load<U32>(6237316u, 0);
    }
    store<U32>(6237308u, 0, 0u);
    freeblock(input);
}

// 原函式 5201
void indirect5201(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    word0 = browserhooks398(6236628u);
    input = load<U32>(6236592u, 0);
    store<U32>(6236592u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    textview{6236560u}.release();
    textview{6236508u}.release();
    textview{6236448u}.release();
    value1 = load<U32>(6236416u, 0);
    if (value1) {
        store<U32>(value1, 0, (load<U32>(value1, 0) - 1u));
        input = load<U32>(6236424u, 0);
        value2 = load<U32>(6236420u, 0);
        if (value2) {
            store<U32>(value2, 8, input);
            input = load<U32>(6236424u, 0);
            goto done7;
        }
        store<U32>(value1, 4, input);
    done7:;
        store<U32>((input ? (input + 4u) : (value1 + 8u)), 0u, value2);
        store<U64>(6236416u, 0, 0ull);
        store<U32>(6236424u, 0, 0u);
    }
}

// 原函式 5202
void indirect5202(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    word0 = browserhooks398(6236340u);
    input = load<U32>(6236304u, 0);
    store<U32>(6236304u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    textview{6236272u}.release();
    textview{6236220u}.release();
    textview{6236160u}.release();
    value1 = load<U32>(6236128u, 0);
    if (value1) {
        store<U32>(value1, 0, (load<U32>(value1, 0) - 1u));
        input = load<U32>(6236136u, 0);
        value2 = load<U32>(6236132u, 0);
        if (value2) {
            store<U32>(value2, 8, input);
            input = load<U32>(6236136u, 0);
            goto done7;
        }
        store<U32>(value1, 4, input);
    done7:;
        store<U32>((input ? (input + 4u) : (value1 + 8u)), 0u, value2);
        store<U64>(6236128u, 0, 0ull);
        store<U32>(6236136u, 0, 0u);
    }
}

// 原函式 5211
U32 indirect5211(U32 arg1, U32 arg2) {
    F64 value2 = 0, decimal0, decimal1;
    F64 roundedup;
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, word0;
    U32 worldactive2;
    U32 worldbase2;
    frame = clientmem::pushframe(16);
    if (U32(load<U8>(arg2, 1)) > 7u) goto done2;
    value5 = 1u;
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    worldbase2 = worldactive2 ? clientmem::worldbase : 0u;
    value6 = load<U8>(worldbase2, 12);
    if (!value6) goto done2;
    if (!load<U8>(5662554u, 0)) goto done2;
    value3 = load<U32>(worldbase2, 1396);
    arg2 = U32(load<U16>(arg2, 0));
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done2;
    if (!(arg2 & 255u)) goto done2;
    value2 = load<F64>((value6 ? (value3 + 504u) : 0u), 32u);
    if (U32((arg2 & 255u) == 1u) & U32(arg2 <= 255u)) goto done2;
    if (load<U8>(5661208u, 0)) {
        value2 = (load<F64>(5661200u, 0) + 1680.0) - value2;
        if (!U32((U32(value2 > 0.0) ? value2 : 0.0) <= 0.0)) goto done2;
    }
    value3 = arg2 >> 8;
    if (value3 > 7u) goto done2;
    if (value3 ? 0u : U32((arg2 & 255u) == 1u)) goto done2;
    store<U16>(frame, 8, arg2);
    word0 = load<U32>(arg1, 0);
    value5 = load<U32>(word0, 20);
    store<U16>(frame, 6, arg2);
    arg1 = reinterpret_cast<U32(*)(U32, U32)>(value5)(arg1, (frame + 6u));
    decimal0 = 2.5;
    if ((arg2 & 255u) != 4u) {
        decimal1 = load<F64>(((value3 << 3) + 444544u), 0u);
        goto done7;
    }
    decimal1 = 1.0;
done7:;
    roundedup = __builtin_ceil(((decimal0 / decimal1) + 2.5));
    value2 = U32(roundedup > 2.0) ? roundedup : 2.0;
    if (U32(value2 < 4294967296.0) & U32(value2 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value2);
        goto done6;
    }
    word0 = 0u;
done6:;
    value5 = U32(word0 > arg1);
done2:;
    clientmem::popframe(frame, 16);
    return value5;
}

// 原函式 5214
void indirect5214(U32 arg1, U32 arg2, U32 arg3) {
    F64 value3 = 0, decimal2, decimal3;
    F64 roundedup;
    U32 value4 = 0, word0, word1, word2;
    arg3 = clientmem::pushframe(16);
    if (!load<U8>(5662554u, 0)) goto done2;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done2;
    if (load<U8>(arg1, 80)) goto done2;
    arg2 = load<U16>(arg2, 0);
    store<U16>(arg1, 24, arg2);
    if (load<U8>(arg1, 33)) {
        store<U8>(arg1, 33, 0u);
    }
    if (load<U8>(arg1, 48)) {
        store<U8>(arg1, 48, 0u);
    }
    store<U32>(arg1, 56, 0u);
    word0 = arg1;
    if (arg2 & 255u) {
        store<U16>(arg3, 8, arg2);
        word1 = load<U32>(arg1, 0);
        value4 = load<U32>(word1, 20);
        store<U16>(arg3, 6, arg2);
        value4 = reinterpret_cast<U32(*)(U32, U32)>(value4)(arg1, (arg3 + 6u));
        word1 = value4;
        decimal2 = 2.5;
        decimal3 = 0.0;
        arg1 = arg2 >> 8;
        if (arg1 > 7u) goto done9;
        arg2 = arg2 & 255u;
        if (arg2 == 1u) {
            decimal3 = 0.0;
            if (!arg1) goto done9;
        }
        decimal3 = 1.0;
        if (arg2 == 4u) goto done9;
        decimal3 = load<F64>(((arg1 << 3) + 444544u), 0u);
    done9:;
        roundedup = __builtin_ceil(((decimal2 / decimal3) + 2.5));
        value3 = U32(roundedup > 2.0) ? roundedup : 2.0;
        if (U32(value3 < 4294967296.0) & U32(value3 >= 0.0)) {
            word2 = __builtin_wasm_trunc_u_i32_f64(value3);
            goto done8;
        }
        word2 = 0u;
    done8:;
        arg1 = word2;
        word1 = U32(arg1 > value4) ? word1 : word2;
        goto done7;
    }
    word1 = 0u;
done7:;
    store<U32>(word0, 28, word1);
done2:;
    clientmem::popframe(arg3, 16);
}

// 原函式 5216
void indirect5216(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, word0;
    F64 value5 = 0, decimal0, decimal1;
    F64 roundedup;
    frame = clientmem::pushframe(16);
    if (!load<U8>(input, 24)) goto done2;
    if (load<U8>(input, 80)) goto done2;
    if (load<U8>(input, 33)) goto done2;
    value1 = load<U16>(input, 24);
    store<U16>(frame, 8, value1);
    word0 = load<U32>(input, 0);
    value3 = load<U32>(word0, 20);
    store<U16>(frame, 6, value1);
    value4 = reinterpret_cast<U32(*)(U32, U32)>(value3)(input, (frame + 6u));
    decimal0 = 2.5;
    decimal1 = 0.0;
    value1 = load<U16>(input, 24);
    if (!(value1 & 255u)) goto done4;
    decimal1 = 0.0;
    value3 = value1 >> 8;
    if (value3 > 7u) goto done4;
    value1 = value1 & 255u;
    if (value1 == 1u) {
        decimal1 = 0.0;
        if (!value3) goto done4;
    }
    decimal1 = 1.0;
    if (value1 == 4u) goto done4;
    decimal1 = load<F64>(((value3 << 3) + 444544u), 0u);
done4:;
    roundedup = __builtin_ceil(((decimal0 / decimal1) + 2.5));
    value5 = U32(roundedup > 2.0) ? roundedup : 2.0;
    if (U32(value5 < 4294967296.0) & U32(value5 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value5);
        goto done3;
    }
    word0 = 0u;
done3:;
    if (word0 <= value4) goto done2;
    store<U16>(input, 24, 0u);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 5220
void indirect5220(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(6261448u, 0);
    if (input == 6261432u) {
        word0 = load<U32>(6261432u, 0) + 16u;
        goto done3;
    }
    if (input) {
        word0 = load<U32>(input, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = input;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(6261416u, 0, 0u);
    freeblock(load<U32>(6261424u, 0));
}

// 原函式 5221
void indirect5221(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0, word1;
    input = load<U32>(6261396u, 0);
    value1 = load<U32>(6261388u, 0);
    if (value1) {
        value4 = input + (value1 * 304u);
        do {
            word0 = browserhooks398((input + 264u));
            value1 = load<U32>(input, 228);
            store<U32>(input, 228, 0u);
            if (value1) {
                word0 = value1;
                word1 = load<U32>(value1, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            textview{input, 196}.release();
            textview{input, 144}.release();
            textview{input, 84}.release();
            value2 = load<U32>(input, 52);
            if (value2) {
                store<U32>(value2, 0, (load<U32>(value2, 0) - 1u));
                value1 = load<U32>(input, 60);
                value3 = load<U32>(input, 56);
                if (value3) {
                    store<U32>(value3, 8, value1);
                    value1 = load<U32>(input, 60);
                    goto done9;
                }
                store<U32>(value2, 4, value1);
            done9:;
                store<U32>((value1 ? (value1 + 4u) : (value2 + 8u)), 0u, value3);
                store<U32>(input, 60, 0u);
                store<U64>(input, 52, 0ull);
            }
            input = input + 304u;
            word0 = input;
        } while (word0 != value4);
        input = load<U32>(6261396u, 0);
    }
    store<U32>(6261388u, 0, 0u);
    freeblock(input);
}

// 原函式 5223
void indirect5223(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    word0 = browserhooks398(6260708u);
    input = load<U32>(6260672u, 0);
    store<U32>(6260672u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    textview{6260640u}.release();
    textview{6260588u}.release();
    textview{6260528u}.release();
    value1 = load<U32>(6260496u, 0);
    if (value1) {
        store<U32>(value1, 0, (load<U32>(value1, 0) - 1u));
        input = load<U32>(6260504u, 0);
        value2 = load<U32>(6260500u, 0);
        if (value2) {
            store<U32>(value2, 8, input);
            input = load<U32>(6260504u, 0);
            goto done7;
        }
        store<U32>(value1, 4, input);
    done7:;
        store<U32>((input ? (input + 4u) : (value1 + 8u)), 0u, value2);
        store<U64>(6260496u, 0, 0ull);
        store<U32>(6260504u, 0, 0u);
    }
}

// 原函式 5224
void indirect5224(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    word0 = browserhooks398(6260420u);
    input = load<U32>(6260384u, 0);
    store<U32>(6260384u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    textview{6260352u}.release();
    textview{6260300u}.release();
    textview{6260240u}.release();
    value1 = load<U32>(6260208u, 0);
    if (value1) {
        store<U32>(value1, 0, (load<U32>(value1, 0) - 1u));
        input = load<U32>(6260216u, 0);
        value2 = load<U32>(6260212u, 0);
        if (value2) {
            store<U32>(value2, 8, input);
            input = load<U32>(6260216u, 0);
            goto done7;
        }
        store<U32>(value1, 4, input);
    done7:;
        store<U32>((input ? (input + 4u) : (value1 + 8u)), 0u, value2);
        store<U64>(6260208u, 0, 0ull);
        store<U32>(6260216u, 0, 0u);
    }
}

// 原函式 5233
U32 indirect5233(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, word0;
    U32 worldactive2;
    U32 worldbase2;
    F64 value6 = 0;
    frame = clientmem::pushframe(16);
    value5 = 1u;
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    worldbase2 = worldactive2 ? clientmem::worldbase : 0u;
    value4 = load<U8>(worldbase2, 12);
    if (!value4) goto done2;
    if (!load<U8>(5662554u, 0)) goto done2;
    value2 = load<U32>(worldbase2, 1396);
    arg2 = U32(load<U16>(arg2, 0));
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done2;
    value6 = load<F64>((value4 ? (value2 + 504u) : 0u), 32u);
    value2 = arg2 & 255u;
    if (((1u << (value2 & 31)) & 19u) ? U32(value2 <= 4u) : 0u) goto done2;
    value4 = value2 - 94u;
    if (((1u << (value4 & 31)) & 2113537u) ? U32(value4 <= 21u) : 0u) goto done2;
    if (value2 == 74u) goto done2;
    if (arg2 > 2047u) goto done2;
    if (load<U8>(5661184u, 0)) {
        value6 = (load<F64>(5661176u, 0) + 86400.0) - value6;
        if (!U32((U32(value6 > 0.0) ? value6 : 0.0) <= 0.0)) goto done2;
    }
    store<U16>(frame, 8, arg2);
    word0 = load<U32>(arg1, 0);
    value2 = load<U32>(word0, 20);
    store<U16>(frame, 6, arg2);
    value5 = U32(!(reinterpret_cast<U32(*)(U32, U32)>(value2)(arg1, (frame + 6u))));
done2:;
    clientmem::popframe(frame, 16);
    return value5;
}

// 原函式 5234
U32 indirect5234(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, word0;
    U32 worldactive2;
    F64 value6 = 0;
    frame = clientmem::pushframe(16);
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    value2 = worldactive2 ? clientmem::worldbase : 0u;
    value4 = load<U8>(value2, 12);
    if (!value4) {
        arg2 = 0u;
        goto done2;
    }
    value5 = load<U32>(value2, 1396);
    value2 = load<U16>(arg2, 0);
    store<U16>(frame, 8, value2);
    word0 = load<U32>(arg1, 0);
    arg2 = load<U32>(word0, 20);
    store<U16>(frame, 6, value2);
    if (!(reinterpret_cast<U32(*)(U32, U32)>(arg2)(arg1, (frame + 6u)))) {
        arg2 = 0u;
        goto done2;
    }
    arg2 = 0u;
    if (!load<U8>(5662554u, 0)) goto done2;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done2;
    if (load<U8>(arg1, 72)) goto done2;
    if (!load<U8>(5662554u, 0)) goto done2;
    if (clientstate::discoveryinit::get()) goto done7;
    clientstate::discoveryinit::set(1u);
    if (clientstate::discoveryloaded::get()) goto done7;
    strings394();
    clientstate::discoveryloaded::set(1u);
done7:;
    if (!clientstate::discoveryactive::get()) goto done2;
    value6 = load<F64>((value4 ? (value5 + 504u) : 0u), 32u);
    arg1 = value2 & 255u;
    if (((1u << (arg1 & 31)) & 19u) ? U32(arg1 <= 4u) : 0u) goto done2;
    value4 = arg1 - 94u;
    if (((1u << (value4 & 31)) & 2113537u) ? U32(value4 <= 21u) : 0u) goto done2;
    if (arg1 == 74u) goto done2;
    if (value2 > 2047u) goto done2;
    if (!load<U8>(5661184u, 0)) {
        arg2 = 1u;
        goto done2;
    }
    value6 = (load<F64>(5661176u, 0) + 86400.0) - value6;
    arg2 = U32((U32(value6 > 0.0) ? value6 : 0.0) <= 0.0);
done2:;
    clientmem::popframe(frame, 16);
    return arg2;
}

// 原函式 5236
void indirect5236(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, word0;
    arg3 = clientmem::pushframe(32);
    if (load<U8>(arg2, 0)) {
        value3 = load<U16>(arg2, 0);
        store<U16>(arg3, 16, value3);
        word0 = load<U32>(arg1, 0);
        value4 = load<U32>(word0, 36);
        store<U16>(arg3, 14, value3);
        if (!(reinterpret_cast<U32(*)(U32, U32)>(value4)(arg1, (arg3 + 14u)))) goto done2;
    }
    if (!load<U8>(5662554u, 0)) goto done2;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done2;
    if (load<U8>(arg1, 72)) goto done2;
    if (load<U8>(arg1, 27)) {
        store<U8>(arg1, 27, 0u);
    }
    if (load<U8>(arg1, 40)) {
        store<U8>(arg1, 40, 0u);
    }
    store<U32>(arg1, 48, 0u);
    arg2 = load<U16>(arg2, 0);
    store<U16>(arg1, 24, arg2);
    if (!(arg2 & 255u)) goto done2;
    store<U16>(arg3, 24, arg2);
    word0 = load<U32>(arg1, 0);
    value3 = load<U32>(word0, 20);
    store<U16>(arg3, 12, arg2);
    if ((reinterpret_cast<U32(*)(U32, U32)>(value3)(arg1, (arg3 + 12u)))) goto done2;
    store<U16>(arg1, 24, 0u);
done2:;
    clientmem::popframe(arg3, 32);
}

// 原函式 5238
void indirect5238(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, word0;
    frame = clientmem::pushframe(16);
    if (!load<U8>(input, 24)) goto done2;
    if (load<U8>(input, 72)) goto done2;
    if (load<U8>(input, 27)) goto done2;
    value2 = load<U16>(input, 24);
    store<U16>(frame, 8, value2);
    word0 = load<U32>(input, 0);
    value3 = load<U32>(word0, 20);
    store<U16>(frame, 6, value2);
    if ((reinterpret_cast<U32(*)(U32, U32)>(value3)(input, (frame + 6u)))) goto done2;
    store<U16>(input, 24, 0u);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 5253
void indirect5253(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1;
    input = 6270580u;
    do {
        word0 = browserhooks398((input - 32u));
        value3 = input - 276u;
        value1 = load<U32>(value3, 208);
        store<U32>(value3, 208, 0u);
        if (value1) {
            word0 = value1;
            word1 = load<U32>(value1, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        if (S32(U32(load<S8>((input - 89u), 0u))) < 0) {
            freeblock((load<U32>((input - 100u), 0u)));
        }
        if (S32(U32(load<S8>((input - 141u), 0u))) < 0) {
            freeblock((load<U32>((input - 152u), 0u)));
        }
        if (S32(U32(load<S8>((input - 201u), 0u))) < 0) {
            freeblock((load<U32>((input - 212u), 0u)));
        }
        value5 = input - 244u;
        value1 = load<U32>(value5, 0);
        if (value1) {
            store<U32>(value1, 0, (load<U32>(value1, 0) - 1u));
            value2 = input - 276u;
            input = load<U32>(value2, 40);
            value4 = load<U32>(value2, 36);
            if (value4) {
                store<U32>(value4, 8, input);
                input = load<U32>(value2, 40);
                goto done8;
            }
            store<U32>(value1, 4, input);
        done8:;
            store<U32>((input ? (input + 4u) : (value1 + 8u)), 0u, value4);
            store<U32>(value5, 0, 0u);
            store<U32>(value2, 36, 0u);
            store<U32>(value2, 40, 0u);
        }
        input = value3;
        word0 = input;
    } while (word0 != 6269200u);
}

// 原函式 5254
void indirect5254(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(6269144u, 0);
    if (input == 6269128u) {
        word0 = load<U32>(6269128u, 0) + 16u;
        goto done3;
    }
    if (input) {
        word0 = load<U32>(input, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = input;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(6269112u, 0, 0u);
    freeblock(load<U32>(6269120u, 0));
}

// 原函式 5255
void indirect5255(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0, word1;
    input = load<U32>(6269092u, 0);
    value1 = load<U32>(6269084u, 0);
    if (value1) {
        value4 = input + (value1 * 304u);
        do {
            word0 = browserhooks398((input + 264u));
            value1 = load<U32>(input, 228);
            store<U32>(input, 228, 0u);
            if (value1) {
                word0 = value1;
                word1 = load<U32>(value1, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            textview{input, 196}.release();
            textview{input, 144}.release();
            textview{input, 84}.release();
            value2 = load<U32>(input, 52);
            if (value2) {
                store<U32>(value2, 0, (load<U32>(value2, 0) - 1u));
                value1 = load<U32>(input, 60);
                value3 = load<U32>(input, 56);
                if (value3) {
                    store<U32>(value3, 8, value1);
                    value1 = load<U32>(input, 60);
                    goto done9;
                }
                store<U32>(value2, 4, value1);
            done9:;
                store<U32>((value1 ? (value1 + 4u) : (value2 + 8u)), 0u, value3);
                store<U32>(input, 60, 0u);
                store<U64>(input, 52, 0ull);
            }
            input = input + 304u;
            word0 = input;
        } while (word0 != value4);
        input = load<U32>(6269092u, 0);
    }
    store<U32>(6269084u, 0, 0u);
    freeblock(input);
}

// 原函式 5258
void indirect5258(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1;
    input = 6265044u;
    do {
        word0 = browserhooks398((input - 32u));
        value3 = input - 276u;
        value1 = load<U32>(value3, 208);
        store<U32>(value3, 208, 0u);
        if (value1) {
            word0 = value1;
            word1 = load<U32>(value1, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        if (S32(U32(load<S8>((input - 89u), 0u))) < 0) {
            freeblock((load<U32>((input - 100u), 0u)));
        }
        if (S32(U32(load<S8>((input - 141u), 0u))) < 0) {
            freeblock((load<U32>((input - 152u), 0u)));
        }
        if (S32(U32(load<S8>((input - 201u), 0u))) < 0) {
            freeblock((load<U32>((input - 212u), 0u)));
        }
        value5 = input - 244u;
        value1 = load<U32>(value5, 0);
        if (value1) {
            store<U32>(value1, 0, (load<U32>(value1, 0) - 1u));
            value2 = input - 276u;
            input = load<U32>(value2, 40);
            value4 = load<U32>(value2, 36);
            if (value4) {
                store<U32>(value4, 8, input);
                input = load<U32>(value2, 40);
                goto done8;
            }
            store<U32>(value1, 4, input);
        done8:;
            store<U32>((input ? (input + 4u) : (value1 + 8u)), 0u, value4);
            store<U32>(value5, 0, 0u);
            store<U32>(value2, 36, 0u);
            store<U32>(value2, 40, 0u);
        }
        input = value3;
        word0 = input;
    } while (word0 != 6263664u);
}

// 原函式 5283
void indirect5283(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(6376176u, 0);
    if (input == 6376160u) {
        word0 = load<U32>(6376160u, 0) + 16u;
        goto done3;
    }
    if (input) {
        word0 = load<U32>(input, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = input;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(6376144u, 0, 0u);
    freeblock(load<U32>(6376152u, 0));
}

// 原函式 5284
void indirect5284(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0, word1;
    input = load<U32>(6376128u, 0);
    value1 = load<U32>(6376120u, 0);
    if (value1) {
        value4 = input + (value1 * 304u);
        do {
            word0 = browserhooks398((input + 264u));
            value1 = load<U32>(input, 228);
            store<U32>(input, 228, 0u);
            if (value1) {
                word0 = value1;
                word1 = load<U32>(value1, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            textview{input, 196}.release();
            textview{input, 144}.release();
            textview{input, 84}.release();
            value2 = load<U32>(input, 52);
            if (value2) {
                store<U32>(value2, 0, (load<U32>(value2, 0) - 1u));
                value1 = load<U32>(input, 60);
                value3 = load<U32>(input, 56);
                if (value3) {
                    store<U32>(value3, 8, value1);
                    value1 = load<U32>(input, 60);
                    goto done9;
                }
                store<U32>(value2, 4, value1);
            done9:;
                store<U32>((value1 ? (value1 + 4u) : (value2 + 8u)), 0u, value3);
                store<U32>(input, 60, 0u);
                store<U64>(input, 52, 0ull);
            }
            input = input + 304u;
            word0 = input;
        } while (word0 != value4);
        input = load<U32>(6376128u, 0);
    }
    store<U32>(6376120u, 0, 0u);
    freeblock(input);
}

// 原函式 5286
void indirect5286(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1;
    input = 6372852u;
    do {
        word0 = browserhooks398((input - 32u));
        value3 = input - 276u;
        value1 = load<U32>(value3, 208);
        store<U32>(value3, 208, 0u);
        if (value1) {
            word0 = value1;
            word1 = load<U32>(value1, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        if (S32(U32(load<S8>((input - 89u), 0u))) < 0) {
            freeblock((load<U32>((input - 100u), 0u)));
        }
        if (S32(U32(load<S8>((input - 141u), 0u))) < 0) {
            freeblock((load<U32>((input - 152u), 0u)));
        }
        if (S32(U32(load<S8>((input - 201u), 0u))) < 0) {
            freeblock((load<U32>((input - 212u), 0u)));
        }
        value5 = input - 244u;
        value1 = load<U32>(value5, 0);
        if (value1) {
            store<U32>(value1, 0, (load<U32>(value1, 0) - 1u));
            value2 = input - 276u;
            input = load<U32>(value2, 40);
            value4 = load<U32>(value2, 36);
            if (value4) {
                store<U32>(value4, 8, input);
                input = load<U32>(value2, 40);
                goto done8;
            }
            store<U32>(value1, 4, input);
        done8:;
            store<U32>((input ? (input + 4u) : (value1 + 8u)), 0u, value4);
            store<U32>(value5, 0, 0u);
            store<U32>(value2, 36, 0u);
            store<U32>(value2, 40, 0u);
        }
        input = value3;
        word0 = input;
    } while (word0 != 6371472u);
}

// 原函式 5287
void indirect5287(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    word0 = browserhooks398(6371432u);
    input = load<U32>(6371396u, 0);
    store<U32>(6371396u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    textview{6371364u}.release();
    textview{6371312u}.release();
    textview{6371252u}.release();
    value1 = load<U32>(6371220u, 0);
    if (value1) {
        store<U32>(value1, 0, (load<U32>(value1, 0) - 1u));
        input = load<U32>(6371228u, 0);
        value2 = load<U32>(6371224u, 0);
        if (value2) {
            store<U32>(value2, 8, input);
            input = load<U32>(6371228u, 0);
            goto done7;
        }
        store<U32>(value1, 4, input);
    done7:;
        store<U32>((input ? (input + 4u) : (value1 + 8u)), 0u, value2);
        store<U64>(6371220u, 0, 0ull);
        store<U32>(6371228u, 0, 0u);
    }
}

// 原函式 5291
void indirect5291(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0;
    U32 value5 = 0, value6 = 0, value7 = 0, word0;
    arg3 = clientmem::pushframe(32);
    value4 = load<F32>(arg2, 980);
    if (F64(value4) < 0.0001) goto done2;
    value5 = load<U16>(arg2, 976);
    store<U16>(arg3, 24, value5);
    value6 = load<U32>(4643872u, 0);
    word0 = load<U32>(value6, 0);
    value7 = load<U32>(word0, 20);
    store<U16>(arg3, 14, value5);
    value3 = value4 * 70.0f;
    if (S32((reinterpret_cast<U32(*)(U32, U32)>(value7)(value6, (arg3 + 14u)))) <= 0) goto done2;
    arg2 = load<U16>(arg2, 976);
    store<U16>(arg3, 16, arg2);
    value5 = load<U32>(4643872u, 0);
    word0 = load<U32>(value5, 0);
    value6 = load<U32>(word0, 16);
    store<U16>(arg3, 12, arg2);
    word0 = reinterpret_cast<U32(*)(U32, U32)>(value6)(value5, (arg3 + 12u));
done2:;
    store<U64>(arg1, 16, 4795207704359206912ull);
    value3 = U32(value3 > 70.0f) ? value3 : 70.0f;
    store<F32>(arg1, 0, value3);
    store<F32>(arg1, 8, value3);
    store<F32>(arg1, 4, value3);
    store<F32>(arg1, 12, value3);
    clientmem::popframe(arg3, 32);
}

// 原函式 5296
void indirect5296(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, frame = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, word0, word1, word2;
    frame = clientmem::pushframe(32);
    if (load<U8>(input, 588)) {
        store<U8>(input, 588, 0u);
    }
    if (load<U8>(input, 412)) {
        store<U8>(input, 412, 0u);
    }
    value1 = load<U32>(input, 472);
    if (load<U8>(input, 220)) {
        store<U8>(input, 220, 0u);
    }
    if (load<U8>(value1, 68)) {
        store<U8>(value1, 68, 0u);
    }
    value9 = load<U32>(value1, 16);
    word0 = value9;
    if (load<U8>(word0, 60)) {
        store<U32>(value9, 48, 0u);
        freeblock(load<U32>(value9, 56));
        store<U8>(value9, 60, 0u);
    }
    clientstate::ensurediscovery();
    input = 0u;
    if (!clientstate::discoveryactive::get()) goto done9;
    value15 = U32(load<U8>(value9, 0));
    do {
        if (input == 118u) goto done9;
        value1 = input + 5721066u;
        sortpetals();
        value8 = input + 1u;
        input = value8;
        word0 = input;
        word0 = (((U32(load<U8>(value1, 0)) * 10u) + value15) << 2) + 5650824u;
    } while (!load<U32>(word0, 0));
    value14 = value9 + 4u;
    word0 = load<U32>(value9, 4);
    value3 = load<U32>(word0, 0);
repeat11:;
    input = load<U32>(value9, 8);
    word0 = input;
    if (word0 == value3) {
        if (value5 == U32(load<U8>(input, 6))) goto done14;
    }
    input = value3 + (value5 << 4);
    sortpetals();
    value4 = value8 + 5721065u;
    value10 = U32(load<U8>(value4, 0));
    if (!load<U8>(5708536u, 0)) {
        value1 = fillmemory(5708060u, 0u, 476u);
        sortpetals();
        value7 = load<U8>(5721065u, 0);
        word0 = value7;
        if (!word0) goto done17;
        value6 = 0u;
        value2 = 0u;
        if ((value7 - 1u) >= 3u) {
            value12 = value7 & 252u;
            do {
                store<U32>(((U32(load<U8>((value2 + 5721066u), 0u)) << 2) + value1), 0u, value2);
                value13 = value2 | 1u;
                store<U32>(((U32(load<U8>((value13 + 5721066u), 0u)) << 2) + value1), 0u, value13);
                value13 = value2 | 2u;
                store<U32>(((U32(load<U8>((value13 + 5721066u), 0u)) << 2) + value1), 0u, value13);
                value13 = value2 | 3u;
                store<U32>(((U32(load<U8>((value13 + 5721066u), 0u)) << 2) + value1), 0u, value13);
                value2 = value2 + 4u;
                word0 = value2;
            } while (word0 != value12);
        }
        value7 = value7 & 3u;
        word0 = value7;
        if (!word0) goto done17;
        do {
            store<U32>(((U32(load<U8>((value2 + 5721066u), 0u)) << 2) + value1), 0u, value2);
            ++value2;
            ++value6;
            word0 = value6;
        } while (word0 != value7);
    done17:;
        store<U8>(5708536u, 0, 1u);
    }
    value1 = load<U8>(input, 8);
    word0 = value10 < value1;
    value2 = load<U32>(((value10 << 2) + 5708060u), 0u);
    value1 = load<U32>(((value1 << 2) + 5708060u), 0u);
    word1 = value2 < value1;
    if (U32(U32(value1 == value2) ? word0 : word1) != 1u) goto done13;
    sortpetals();
    input = U32(load<U8>(value4, 0));
    sortpetals();
    value1 = load<U8>(value4, 0);
    store<U32>(frame, 16, (owners2336((value1 | 1792u))));
    store<U8>(frame, 8, value1);
    indirect2335((frame + 24u), value14, value3, value5, input, (frame + 8u));
    value1 = load<U32>(frame, 28);
    value3 = load<U32>(frame, 24);
    input = load<U32>(frame, 16);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value5 = value1 + 1u;
    if (load<U8>(value3, 7)) {
        input = value3;
        word1 = input;
        if (value5 != U32(load<U8>(word1, 6))) goto done22;
        do {
            value1 = load<U32>(input, 0);
            word0 = value1;
            if (load<U8>(word0, 7)) goto done22;
            value2 = load<U8>(input, 4);
            word0 = value2;
            input = value1;
            word1 = input;
        } while (word0 == U32(load<U8>(word1, 6)));
        value3 = input;
        value5 = value2;
        goto done22;
    }
    input = (value3 + (value5 << 2)) + 248u;
    do {
        value3 = load<U32>(input, 0);
        input = value3 + 248u;
    } while (!load<U8>(value3, 7));
    value5 = 0u;
done22:;
    input = value8 + 1u;
    value6 = U32(U32(input > 119u) ? input : 119u);
    do {
        value7 = value8 + 1u;
        word0 = value7;
        if (word0 > 118u) {
            value8 = value6;
            goto done12;
        }
        if (!load<U8>(5721064u, 0)) {
            store<U8>(5721048u, 0, 1u);
            store<U32>(5721052u, 0, 5989544u);
            input = load<U32>(5989552u, 0);
            store<U32>(5721056u, 0, input);
            store<U32>(5989544u, 0, (load<U32>(5989544u, 0) + 1u));
            store<U32>(5721060u, 0, 0u);
            if (!load<U32>(5989548u, 0)) {
                store<U32>(5989548u, 0, 5721052u);
            }
            if (input) {
                store<U32>(input, 8, 5721052u);
            }
            store<U32>(5989552u, 0, 5721052u);
            store<U8>(5721064u, 0, 1u);
        }
        if (!load<U8>(5721185u, 0)) {
            store<U8>(5721065u, 0, 0u);
            store<U8>(5721185u, 0, 1u);
        }
        if (load<U8>(5721048u, 0)) {
            input = 0u;
            store<U8>(5721048u, 0, 0u);
            value1 = 1u;
        repeat33:;
            store<U8>((input + 5721066u), 0u, value1);
            store<U8>(((input | 1u) + 5721066u), 0u, (value1 + 1u));
            value2 = input | 2u;
            word0 = value2;
            if (word0 != 118u) {
                store<U8>((value2 + 5721066u), 0u, (value1 + 2u));
                store<U8>(((input | 3u) + 5721066u), 0u, (value1 + 3u));
                value1 = value1 + 4u;
                input = input + 4u;
                goto repeat33;
            }
            store<U8>(5721065u, 0, 118u);
            value4 = 5721067u;
            do {
                value10 = U32(load<U8>(value4, 0));
                value1 = value4;
                do {
                    input = value1 - 1u;
                    word1 = load<U8>(input, 0);
                    if (!beforepetal(value10, word1)) {
                        value2 = value1;
                        goto done37;
                    }
                    store<U8>(value1, 0, U32(load<U8>(input, 0)));
                    value2 = 5721066u;
                    value1 = input;
                    word0 = value1;
                } while (word0 != 5721066u);
            done37:;
                store<U8>(value2, 0, value10);
                ++value4;
                word0 = value4;
            } while (word0 != 5721184u);
        }
        input = value8 + 5721066u;
        value8 = value7;
        word0 = (((U32(load<U8>(input, 0)) * 10u) + value15) << 2) + 5650824u;
    } while (!load<U32>(word0, 0));
    goto done12;
done14:;
    if (value8 == 119u) goto done9;
    do {
        input = load<U32>(value9, 8);
        value1 = U32(load<U8>(input, 6));
        sortpetals();
        value3 = value8 + 5721065u;
        value2 = U32(load<U8>(value3, 0));
        sortpetals();
        value3 = load<U8>(value3, 0);
        store<U32>(frame, 16, (owners2336((value3 | 1792u))));
        store<U8>(frame, 8, value3);
        indirect2335((frame + 24u), value14, input, value1, value2, (frame + 8u));
        input = load<U32>(frame, 16);
        if (input) {
            word0 = input;
            word1 = load<U32>(input, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        input = value8 + 1u;
        value5 = U32(U32(input > 119u) ? input : 119u);
        value3 = value8;
        do {
            value8 = value3 + 1u;
            word0 = value8;
            if (word0 > 118u) {
                value8 = value5;
                goto done42;
            }
            if (!load<U8>(5721064u, 0)) {
                store<U8>(5721048u, 0, 1u);
                store<U32>(5721052u, 0, 5989544u);
                input = load<U32>(5989552u, 0);
                store<U32>(5721056u, 0, input);
                store<U32>(5989544u, 0, (load<U32>(5989544u, 0) + 1u));
                store<U32>(5721060u, 0, 0u);
                if (!load<U32>(5989548u, 0)) {
                    store<U32>(5989548u, 0, 5721052u);
                }
                if (input) {
                    store<U32>(input, 8, 5721052u);
                }
                store<U32>(5989552u, 0, 5721052u);
                store<U8>(5721064u, 0, 1u);
            }
            if (!load<U8>(5721185u, 0)) {
                store<U8>(5721065u, 0, 0u);
                store<U8>(5721185u, 0, 1u);
            }
            if (load<U8>(5721048u, 0)) {
                input = 0u;
                store<U8>(5721048u, 0, 0u);
                value1 = 1u;
            repeat49:;
                store<U8>((input + 5721066u), 0u, value1);
                store<U8>(((input | 1u) + 5721066u), 0u, (value1 + 1u));
                value2 = input | 2u;
                word0 = value2;
                if (word0 != 118u) {
                    store<U8>((value2 + 5721066u), 0u, (value1 + 2u));
                    store<U8>(((input | 3u) + 5721066u), 0u, (value1 + 3u));
                    value1 = value1 + 4u;
                    input = input + 4u;
                    goto repeat49;
                }
                store<U8>(5721065u, 0, 118u);
                value4 = 5721067u;
                do {
                    value6 = U32(load<U8>(value4, 0));
                    value1 = value4;
                    do {
                        input = value1 - 1u;
                        word1 = load<U8>(input, 0);
                        if (!beforepetal(value6, word1)) {
                            value2 = value1;
                            goto done53;
                        }
                        store<U8>(value1, 0, U32(load<U8>(input, 0)));
                        value2 = 5721066u;
                        value1 = input;
                        word0 = value1;
                    } while (word0 != 5721066u);
                done53:;
                    store<U8>(value2, 0, value6);
                    ++value4;
                    word0 = value4;
                } while (word0 != 5721184u);
            }
            input = value3 + 5721066u;
            value3 = value8;
            word0 = (((U32(load<U8>(input, 0)) * 10u) + value15) << 2) + 5650824u;
        } while (!load<U32>(word0, 0));
    done42:;
    } while (value8 != 119u);
    goto done9;
done13:;
    sortpetals();
    value7 = U32(load<U8>(value4, 0));
    if (!load<U8>(5708536u, 0)) {
        value1 = fillmemory(5708060u, 0u, 476u);
        sortpetals();
        value6 = load<U8>(5721065u, 0);
        word0 = value6;
        if (!word0) goto done56;
        value4 = 0u;
        value2 = 0u;
        if ((value6 - 1u) >= 3u) {
            value10 = value6 & 252u;
            do {
                store<U32>(((U32(load<U8>((value2 + 5721066u), 0u)) << 2) + value1), 0u, value2);
                value12 = value2 | 1u;
                store<U32>(((U32(load<U8>((value12 + 5721066u), 0u)) << 2) + value1), 0u, value12);
                value12 = value2 | 2u;
                store<U32>(((U32(load<U8>((value12 + 5721066u), 0u)) << 2) + value1), 0u, value12);
                value12 = value2 | 3u;
                store<U32>(((U32(load<U8>((value12 + 5721066u), 0u)) << 2) + value1), 0u, value12);
                value2 = value2 + 4u;
                word0 = value2;
            } while (word0 != value10);
        }
        value6 = value6 & 3u;
        word0 = value6;
        if (!word0) goto done56;
        do {
            store<U32>(((U32(load<U8>((value2 + 5721066u), 0u)) << 2) + value1), 0u, value2);
            ++value2;
            ++value4;
            word0 = value4;
        } while (word0 != value6);
    done56:;
        store<U8>(5708536u, 0, 1u);
    }
    value12 = U32(load<U8>(value3, 7));
    value1 = load<U8>(input, 8);
    word0 = value1;
    value1 = load<U32>(((value1 << 2) + 5708060u), 0u);
    value2 = load<U32>(((value7 << 2) + 5708060u), 0u);
    word1 = value1 < value2;
    if (U32(U32(value1 == value2) ? U32(word0 < value7) : word1) == 1u) {
        if (value12) {
            value6 = value3 + 6u;
            value4 = U32(load<U8>(value6, 0));
            value2 = value5 + 1u;
            goto done64;
        }
        value3 = load<U32>((value3 + (value5 << 2)), 248u);
        word0 = value3;
        if (!load<U8>(word0, 7)) {
            do {
                word0 = value3 + (U32(load<U8>(value3, 6)) << 2);
                value3 = load<U32>(word0, 248);
                word0 = value3;
            } while (!load<U8>(word0, 7));
        }
        value4 = load<U32>(input, 20);
        value6 = value3 + 6u;
        value2 = U32(load<U8>(value6, 0));
        store<U32>(input, 20, 0u);
        value5 = value2 - 1u;
        value1 = value3 + (value5 << 4);
        if (value4) {
            word0 = value4;
            word1 = load<U32>(value4, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        store<U8>(input, 8, U32(load<U8>(value1, 8)));
        store<U8>(input, 12, U32(load<U8>(value1, 12)));
        value4 = load<U32>(value1, 20);
        store<U32>(value1, 20, 0u);
        store<U32>(input, 20, value4);
        value4 = U32(load<U8>(value3, 6));
        if (load<U8>(value3, 7)) {
            value2 = value5 + 1u;
            goto done64;
        }
        if (value2 >= (value4 & 255u)) goto done64;
        value7 = value3 + 248u;
        input = value2;
        do {
            value1 = input + 1u;
            value4 = load<U32>((value7 + (value1 << 2)), 0u);
            store<U32>((value7 + (input << 2)), 0u, value4);
            store<U8>(value4, 4, input);
            value4 = load<U8>(value3, 6);
            word0 = value4;
            input = value1;
            word1 = input;
        } while (word0 > word1);
    done64:;
        input = value3 + 8u;
        word0 = input;
        value1 = value4 & 255u;
        word1 = value1;
        if (word1 != value2) {
            value4 = input + (value1 << 4);
            value1 = input + (value2 << 4);
            input = input + (value5 << 4);
            do {
                value2 = load<U32>(input, 12);
                store<U32>(input, 12, 0u);
                if (value2) {
                    word1 = value2;
                    word2 = load<U32>(value2, 0);
                    word2 = load<U32>(word2, 4);
                    reinterpret_cast<void(*)(U32)>(word2)(word1);
                }
                store<U8>(input, 0, U32(load<U8>(value1, 0)));
                store<U8>(input, 4, U32(load<U8>(value1, 4)));
                value2 = load<U32>(value1, 12);
                store<U32>(value1, 12, 0u);
                store<U32>(input, 12, value2);
                input = input + 16u;
                value1 = value1 + 16u;
                word1 = value1;
            } while (word1 != value4);
            word1 = load<U8>(value6, 0);
            goto done71;
        }
        word1 = value2;
    done71:;
        value1 = (word0 + (word1 << 4)) - 4u;
        input = load<U32>(value1, 0);
        store<U32>(value1, 0, 0u);
        if (input) {
            word0 = input;
            word1 = load<U32>(input, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        store<U8>(value6, 0, (U32(load<U8>(value6, 0)) - 1u));
        store<U32>(value9, 12, (load<U32>(value9, 12) - 1u));
        value6 = 1u;
        value4 = value5;
        input = value3;
        word0 = input;
        if (word0 == load<U32>(value9, 4)) goto done62;
        do {
            value2 = load<U8>(input, 6);
            word0 = value2;
            if (word0 > 6u) goto done61;
            value10 = load<U32>(input, 0);
            value7 = load<U8>(input, 4);
            word0 = value7;
            if (!word0) goto done77;
            value1 = load<U32>(((value7 << 2) + value10), 244u);
            value13 = U32(load<U8>(value1, 6)) + 1u;
            word0 = value13;
            if ((word0 + value2) > 15u) goto done77;
            indirect2334(value14, value1, input);
            value4 = value4 + value13;
            goto done76;
        done77:;
            if (value7 >= U32(load<U8>(value10, 6))) goto done79;
            value13 = load<U32>(((value7 << 2) + value10), 252u);
            value1 = load<U8>(value13, 6);
            word1 = value1;
            if (((value2 + word1) + 1u) <= 15u) {
                indirect2334(value14, input, value13);
                value1 = input;
                goto done76;
            }
            if (value1 < 8u) goto done79;
            if (U32(S32(value4) <= 0) ? value2 : 0u) goto done79;
            value7 = value1 - 1u;
            value1 = S32(((sdiv<S32>((value1 - value2), 2u)) << 16)) >> (16 & 31);
            indirect2333(input, U32(U32(S32(value1) > S32(value7)) ? value7 : value1), value13);
            goto done78;
        done79:;
            if (!value7) goto done78;
            value7 = load<U32>(((value7 << 2) + value10), 244u);
            value1 = load<U8>(value7, 6);
            word0 = value1;
            if (word0 < 8u) goto done78;
            if (U32(S32(value2) <= S32(value4)) ? value2 : 0u) goto done78;
            word0 = value7;
            value7 = value1 - 1u;
            value1 = ((value1 - value2) & 254u) >> 1;
            value1 = U32(S32(value1) > S32(value7)) ? value7 : value1;
            indirect2332(word0, value1, input);
            value4 = value1 + value4;
        done78:;
            value3 = value6 ? input : value3;
            value5 = value6 ? value4 : value5;
            goto done61;
        done76:;
            value3 = value6 ? value1 : value3;
            value5 = value6 ? value4 : value5;
            value4 = U32(load<U8>(value1, 4));
            value6 = 0u;
            input = load<U32>(value1, 0);
            word0 = input;
        } while (word0 != load<U32>(value14, 0));
        goto done62;
    }
    value1 = value5 + 1u;
    if (value12) {
        input = value3;
        word1 = input;
        if (value1 != U32(load<U8>(word1, 6))) goto done82;
        do {
            value6 = load<U32>(input, 0);
            word0 = value6;
            if (load<U8>(word0, 7)) goto done82;
            value5 = load<U8>(input, 4);
            word0 = value5;
            input = value6;
            word1 = input;
        } while (word0 == U32(load<U8>(word1, 6)));
        goto done81;
    }
    input = (value3 + (value1 << 2)) + 248u;
    do {
        value6 = load<U32>(input, 0);
        input = value6 + 248u;
    } while (!load<U8>(value6, 7));
    value5 = 0u;
    goto done81;
done82:;
    value6 = value3;
    value5 = value1;
done81:;
    input = value8 + 1u;
    value3 = U32(U32(input > 119u) ? input : 119u);
    do {
        value7 = value8 + 1u;
        word0 = value7;
        if (word0 > 118u) {
            value8 = value3;
            goto done87;
        }
        if (!load<U8>(5721064u, 0)) {
            store<U8>(5721048u, 0, 1u);
            store<U32>(5721052u, 0, 5989544u);
            input = load<U32>(5989552u, 0);
            store<U32>(5721056u, 0, input);
            store<U32>(5989544u, 0, (load<U32>(5989544u, 0) + 1u));
            store<U32>(5721060u, 0, 0u);
            if (!load<U32>(5989548u, 0)) {
                store<U32>(5989548u, 0, 5721052u);
            }
            if (input) {
                store<U32>(input, 8, 5721052u);
            }
            store<U32>(5989552u, 0, 5721052u);
            store<U8>(5721064u, 0, 1u);
        }
        if (!load<U8>(5721185u, 0)) {
            store<U8>(5721065u, 0, 0u);
            store<U8>(5721185u, 0, 1u);
        }
        if (load<U8>(5721048u, 0)) {
            input = 0u;
            store<U8>(5721048u, 0, 0u);
            value1 = 1u;
        repeat94:;
            store<U8>((input + 5721066u), 0u, value1);
            store<U8>(((input | 1u) + 5721066u), 0u, (value1 + 1u));
            value2 = input | 2u;
            word0 = value2;
            if (word0 != 118u) {
                store<U8>((value2 + 5721066u), 0u, (value1 + 2u));
                store<U8>(((input | 3u) + 5721066u), 0u, (value1 + 3u));
                value1 = value1 + 4u;
                input = input + 4u;
                goto repeat94;
            }
            store<U8>(5721065u, 0, 118u);
            value4 = 5721067u;
            do {
                value10 = U32(load<U8>(value4, 0));
                value1 = value4;
                do {
                    input = value1 - 1u;
                    word1 = load<U8>(input, 0);
                    if (!beforepetal(value10, word1)) {
                        value2 = value1;
                        goto done98;
                    }
                    store<U8>(value1, 0, U32(load<U8>(input, 0)));
                    value2 = 5721066u;
                    value1 = input;
                    word0 = value1;
                } while (word0 != 5721066u);
            done98:;
                store<U8>(value2, 0, value10);
                ++value4;
                word0 = value4;
            } while (word0 != 5721184u);
        }
        input = value8 + 5721066u;
        value8 = value7;
        word0 = (((U32(load<U8>(input, 0)) * 10u) + value15) << 2) + 5650824u;
    } while (!load<U32>(word0, 0));
done87:;
    value3 = value6;
    goto done12;
done62:;
    if (load<U8>(input, 6)) goto done100;
    if (load<U8>(input, 7)) {
        freeblock(input);
        store<U32>(value9, 8, 4521472u);
        store<U32>(value9, 4, 4521472u);
        goto done100;
    }
    value6 = load<U32>(input, 248);
    word1 = load<U32>(value6, 0);
    store<U32>(value6, 0, load<U32>(word1, 0));
    input = load<U32>(value14, 0);
    value2 = load<U8>(input, 6);
    if (value2) {
        value7 = input + 8u;
        value1 = 0u;
        do {
            value10 = value7 + (value1 << 4);
            value4 = load<U32>(value10, 12);
            store<U32>(value10, 12, 0u);
            if (value4) {
                word0 = value4;
                word1 = load<U32>(value4, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                value2 = U32(load<U8>(input, 6));
            }
            ++value1;
            word0 = value1;
        } while (word0 < (value2 & 255u));
    }
    freeblock(input);
    store<U32>(value14, 0, value6);
done100:;
    if (load<U32>(value9, 12)) goto done61;
    input = load<U32>(value9, 8);
    value2 = U32(load<U8>(input, 6));
    goto done60;
done61:;
    if (value5 != U32(load<U8>(value3, 6))) goto done105;
    value1 = value3;
    word0 = value1;
    if (load<U8>(word0, 7)) {
        do {
            input = load<U32>(value1, 0);
            word0 = input;
            if (load<U8>(word0, 7)) goto done105;
            value2 = value1;
            value1 = input;
            value2 = load<U8>(value2, 4);
            word0 = value2;
        } while (word0 == U32(load<U8>(input, 6)));
        goto done60;
    }
    value1 = (value3 + (value5 << 2)) + 248u;
    do {
        input = load<U32>(value1, 0);
        value1 = input + 248u;
    } while (!load<U8>(input, 7));
    value2 = 0u;
    goto done60;
done105:;
    value2 = value5;
    input = value3;
done60:;
    if (value12) {
        value3 = input;
        value5 = value2;
        goto done12;
    }
    ++value2;
    if (load<U8>(input, 7)) {
        value1 = input;
        if (value2 != U32(load<U8>(input, 6))) goto done110;
        do {
            value3 = load<U32>(value1, 0);
            word0 = value3;
            if (load<U8>(word0, 7)) goto done110;
            value5 = load<U8>(value1, 4);
            word0 = value5;
            value1 = value3;
            word1 = value1;
        } while (word0 == U32(load<U8>(word1, 6)));
        goto done12;
    }
    input = (input + (value2 << 2)) + 248u;
    do {
        value3 = load<U32>(input, 0);
        input = value3 + 248u;
    } while (!load<U8>(value3, 7));
    value5 = 0u;
    goto done12;
done110:;
    value3 = input;
    value5 = value2;
done12:;
    if (value8 != 119u) goto repeat11;
done9:;
    value5 = load<U32>(value9, 8);
    value4 = U32(load<U8>(value5, 6));
    value2 = 0u;
    word2 = load<U32>(value9, 4);
    input = load<U32>(word2, 0);
    word1 = value5 == input;
    if (!(value4 ? 0u : word1)) {
    repeat115:;
        value1 = load<U32>((input + (value2 << 4)), 20u);
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 16);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        value3 = value2 + 1u;
        if (load<U8>(input, 7)) {
            if (U32(load<U8>(input, 6)) != value3) {
                value2 = value3;
                goto done116;
            }
            value1 = input;
            do {
                value8 = load<U32>(value1, 0);
                word0 = value8;
                if (load<U8>(word0, 7)) {
                    value2 = value3;
                    goto done116;
                }
                value2 = load<U8>(value1, 4);
                word0 = value2;
                value1 = value8;
                word1 = value1;
            } while (word0 == U32(load<U8>(word1, 6)));
            input = value1;
            goto done116;
        }
        value1 = (input + (value3 << 2)) + 248u;
        do {
            input = load<U32>(value1, 0);
            value1 = input + 248u;
        } while (!load<U8>(input, 7));
        value2 = 0u;
    done116:;
        if (input != value5) goto repeat115;
        if (value2 != value4) goto repeat115;
    }
    clientmem::popframe(frame, 32);
}

// 原函式 5307
U32 indirect5307(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    frame = clientmem::pushframe(32);
    value3 = 1u;
    arg2 = load<U16>(arg2, 0);
    if ((arg2 & 65280u) != 1792u) goto done2;
    value4 = arg2 & 255u;
    value5 = value4 - 104u;
    if (((1u << (value5 & 31)) & 16401u) ? U32(value5 <= 14u) : 0u) goto done2;
    if (!value4) goto done2;
    if (!load<U8>(arg1, 88)) goto done4;
    if (U32(load<U8>(arg1, 64)) != (arg2 & 255u)) goto done4;
    if (!(U32(load<U8>(arg1, 65)) == (arg2 >> 8))) {
    done4:;
        store<U8>(frame, 25, 9u);
        store<U8>(frame, 24, arg2);
        word0 = load<U32>(arg1, 0);
        value4 = load<U32>(word0, 20);
        store<U16>(frame, 14, U32(load<U16>(frame, 24)));
        if ((reinterpret_cast<U32(*)(U32, U32)>(value4)(arg1, (frame + 14u)))) goto done2;
    }
    store<U16>(frame, 16, arg2);
    word0 = load<U32>(arg1, 0);
    value3 = load<U32>(word0, 20);
    store<U16>(frame, 12, arg2);
    value3 = U32(U32((arg2 & 255u) != 104u) & U32((reinterpret_cast<U32(*)(U32, U32)>(value3)(arg1, (frame + 12u))) < 5u));
done2:;
    clientmem::popframe(frame, 32);
    return value3;
}

// 原函式 5308
U32 indirect5308(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    frame = clientmem::pushframe(32);
    value3 = U32(load<U8>(arg2, 0));
    store<U8>(frame, 25, 9u);
    store<U8>(frame, 24, value3);
    word0 = load<U32>(arg1, 0);
    value4 = load<U32>(word0, 20);
    store<U16>(frame, 14, U32(load<U16>(frame, 24)));
    value3 = 0u;
    if ((reinterpret_cast<U32(*)(U32, U32)>(value4)(arg1, (frame + 14u)))) goto done2;
    if (!load<U8>(5662554u, 0)) goto done2;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done2;
    if (load<U8>(arg1, 88)) goto done2;
    arg2 = load<U16>(arg2, 0);
    if ((arg2 & 65280u) != 1792u) goto done2;
    value4 = arg2 & 255u;
    value5 = value4 - 104u;
    if (((1u << (value5 & 31)) & 16401u) ? U32(value5 <= 14u) : 0u) goto done2;
    if (!value4) goto done2;
    store<U16>(frame, 16, arg2);
    word0 = load<U32>(arg1, 0);
    value3 = load<U32>(word0, 20);
    store<U16>(frame, 12, arg2);
    value3 = U32(U32((arg2 & 255u) == 104u) | U32((reinterpret_cast<U32(*)(U32, U32)>(value3)(arg1, (frame + 12u))) > 4u));
done2:;
    clientmem::popframe(frame, 32);
    return value3;
}

// 原函式 5310
void indirect5310(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, word0, word1;
    arg3 = clientmem::pushframe(16);
    if (!load<U8>(arg1, 88)) {
        if (load<U8>(arg1, 33)) {
            store<U8>(arg1, 33, 0u);
        }
        arg2 = load<U16>(arg2, 0);
        store<U16>(arg1, 24, arg2);
        word0 = arg1;
        value3 = arg2 & 255u;
        if (value3) {
            store<U16>(arg3, 8, arg2);
            word1 = load<U32>(arg1, 0);
            value4 = load<U32>(word1, 20);
            store<U16>(arg3, 6, arg2);
            arg2 = U32(value3 == 104u) ? 0u : U32(U32(value3 == 118u) ? 0u : 5u);
            value3 = reinterpret_cast<U32(*)(U32, U32)>(value4)(arg1, (arg3 + 6u));
            word1 = U32(arg2 < value3) ? arg2 : value3;
            goto done4;
        }
        word1 = 0u;
    done4:;
        store<U32>(word0, 28, word1);
    }
    clientmem::popframe(arg3, 16);
}

// 原函式 5312
void indirect5312(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, word0;
    F64 time_ms;
    frame = clientmem::pushframe(16);
    if (!load<U8>(input, 88)) goto done2;
    if (!load<U8>(input, 81)) goto done2;
    time_ms = clockms();
    if (time_ms < (load<F64>(input, 72) + 5000.0)) goto done2;
    value2 = U32(load<U8>(input, 80));
    if (load<U8>(input, 88)) {
        store<U8>(input, 88, 0u);
    }
    store<U32>(input, 28, 0u);
    if (!value2) {
        if (!load<U8>(input, 33)) goto done2;
        store<U8>(input, 33, 0u);
        goto done2;
    }
    store<U8>(input, 32, value2);
    if (!load<U8>(input, 33)) {
        store<U8>(input, 33, 1u);
    }
    store<U32>(input, 56, 1065353216u);
    store<F64>(input, 40, clockms());
    if (load<U8>(input, 48)) goto done2;
    store<U8>(input, 48, 1u);
done2:;
    if (!load<U8>(input, 24)) goto done6;
    if (load<U8>(input, 88)) goto done6;
    if (load<U8>(input, 33)) goto done6;
    value2 = load<U16>(input, 24);
    store<U16>(frame, 8, value2);
    word0 = load<U32>(input, 0);
    value3 = load<U32>(word0, 20);
    store<U16>(frame, 6, value2);
    if ((reinterpret_cast<U32(*)(U32, U32)>(value3)(input, (frame + 6u))) > 4u) goto done6;
    switch ((U32(load<U8>(input, 24)) - 104u)) {
        case 0: goto done6;
        case 1: goto done7;
        case 2: goto done7;
        case 3: goto done7;
        case 4: goto done7;
        case 5: goto done7;
        case 6: goto done7;
        case 7: goto done7;
        case 8: goto done7;
        case 9: goto done7;
        case 10: goto done7;
        case 11: goto done7;
        case 12: goto done7;
        case 13: goto done7;
        case 14: goto done6;
        default: goto done7;
    }
done7:;
    store<U16>(input, 24, 0u);
done6:;
    clientmem::popframe(frame, 16);
}

// 原函式 5313
void indirect5313(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, word0, word1, word2;
    frame = clientmem::pushframe(16);
    arg1 = load<U32>(arg1, 0);
    value4 = load<U8>(arg1, 16);
    if (value4 != 255u) {
        if (value4 == 1u) {
            store<U32>(arg2, 0, load<U32>(arg3, 0));
            if (arg2 == arg3) goto done2;
            store<U32>(arg2, 4, 0u);
            freeblock(load<U32>(arg2, 12));
            store<U32>(arg2, 12, 0u);
            store<U64>(arg2, 4, 0ull);
            store<U32>(arg2, 4, load<U32>(arg3, 4));
            store<U32>(arg2, 8, load<U32>(arg3, 8));
            store<U32>(arg2, 12, load<U32>(arg3, 12));
            store<U32>(arg3, 12, 0u);
            store<U64>(arg3, 4, 0ull);
            goto done2;
        }
        store<U64>(frame, 8, load<U64>(4521520u, 0));
        word0 = frame;
        word1 = arg1;
        word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    arg2 = load<U32>(arg3, 0);
    store<U32>(arg1, 12, 0u);
    store<U64>(arg1, 4, 0ull);
    store<U32>(arg1, 0, arg2);
    store<U32>(arg1, 4, load<U32>(arg3, 4));
    store<U32>(arg1, 8, load<U32>(arg3, 8));
    store<U32>(arg1, 12, load<U32>(arg3, 12));
    store<U32>(arg3, 12, 0u);
    store<U64>(arg3, 4, 0ull);
    store<U8>(arg1, 16, 1u);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 5314
void indirect5314(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, word0, word1, word2;
    frame = clientmem::pushframe(16);
    arg1 = load<U32>(arg1, 0);
    value4 = load<U8>(arg1, 16);
    if (value4 != 255u) {
        if (!value4) {
            textview{arg2}.release();
            store<U64>(arg2, 0, load<U64>(arg3, 0));
            store<U32>(arg2, 8, load<U32>(arg3, 8));
            store<U8>(arg3, 11, 0u);
            goto done2;
        }
        store<U64>(frame, 8, load<U64>(4521520u, 0));
        word0 = frame;
        word1 = arg1;
        word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(arg1, 16, 255u);
    store<U32>(arg1, 8, load<U32>(arg3, 8));
    store<U64>(arg1, 0, load<U64>(arg3, 0));
    store<U64>(arg3, 0, 0ull);
    store<U32>(arg3, 8, 0u);
    arg3 = arg1 + 16u;
done2:;
    store<U8>(arg3, 0, 0u);
    clientmem::popframe(frame, 16);
}

// 原函式 5315
void indirect5315(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, word0, word1, word2;
    frame = clientmem::pushframe(16);
    arg1 = load<U32>(arg1, 0);
    value4 = load<U8>(arg1, 12);
    if (value4 != 255u) {
        if (value4 == 1u) {
            store<U16>(arg2, 0, U32(load<U16>(arg3, 0)));
            goto done2;
        }
        store<U64>(frame, 8, load<U64>(4521512u, 0));
        word0 = frame;
        word1 = arg1;
        word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(arg1, 12, 255u);
    arg2 = U32(load<U16>(arg3, 0));
    store<U8>(arg1, 12, 1u);
    store<U16>(arg1, 0, arg2);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 5316
void indirect5316(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, word0, word1, word2;
    frame = clientmem::pushframe(16);
    arg1 = load<U32>(arg1, 0);
    value4 = load<U8>(arg1, 12);
    if (value4 != 255u) {
        if (!value4) {
            textview{arg2}.release();
            store<U64>(arg2, 0, load<U64>(arg3, 0));
            store<U32>(arg2, 8, load<U32>(arg3, 8));
            store<U8>(arg3, 11, 0u);
            goto done2;
        }
        store<U64>(frame, 8, load<U64>(4521512u, 0));
        word0 = frame;
        word1 = arg1;
        word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(arg1, 12, 255u);
    store<U32>(arg1, 8, load<U32>(arg3, 8));
    store<U64>(arg1, 0, load<U64>(arg3, 0));
    store<U64>(arg3, 0, 0ull);
    store<U32>(arg3, 8, 0u);
    arg3 = arg1 + 12u;
done2:;
    store<U8>(arg3, 0, 0u);
    clientmem::popframe(frame, 16);
}

// 原函式 5368
void indirect5368(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    input = load<U32>(6555580u, 0);
    if (!input) goto done2;
    value1 = load<U32>(input, 4);
    store<U32>(input, 4, (value1 - 1u));
    if (value1 != 1u) goto done2;
    word0 = input;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done2:;
    input = load<U32>(6555576u, 0);
    store<U32>(6555576u, 0, 0u);
    if (input) {
        value1 = load<U32>(input, 48);
        if (value1) {
            freeblock(value1);
        }
        value1 = load<U32>(input, 32);
        if (value1) {
            freeblock(value1);
        }
        value1 = load<U32>(input, 0);
        if (!value1) goto done6;
        value2 = load<U32>(value1, 0);
        store<U32>(value1, 0, (value2 - 1u));
        if (value2 != 1u) goto done6;
        indirect371((value1 + 4u));
        freeblock(value1);
    done6:;
        freeblock(input);
    }
}

// 原函式 5373
void indirect5373(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4557672u);
    value1 = load<U32>((input + 64u), 0u);
    word0 = value1;
    value2 = input + 48u;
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
    store<U32>(input, 32, 0u);
    freeblock(load<U32>(input, 40));
    freeblock(input);
}

// 原函式 5374
U32 indirect5374(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4557672u);
    value1 = load<U32>((input + 64u), 0u);
    word0 = value1;
    value2 = input + 48u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done3;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value1, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(input, 32, 0u);
    freeblock(load<U32>(input, 40));
    return input;
}

// 原函式 5388
void indirect5388(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, word0, word1, word2;
    U64 value5 = 0;
    frame = clientmem::pushframe(16);
    arg1 = load<U32>(arg1, 0);
    value3 = load<U8>(arg1, 20);
    if (value3 != 255u) {
        if (value3 == 1u) {
            store<U64>(arg2, 0, load<U64>(arg3, 0));
            value5 = load<U64>(arg3, 8);
            store<U64>(arg3, 8, 0ull);
            arg1 = load<U32>(arg2, 12);
            store<U64>(arg2, 8, value5);
            if (!arg1) goto done5;
            value3 = load<U32>(arg1, 4);
            store<U32>(arg1, 4, (value3 - 1u));
            if (value3) goto done5;
            word0 = arg1;
            word1 = load<U32>(arg1, 0);
            word1 = load<U32>(word1, 8);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            indirect419(arg1);
        done5:;
            store<U32>(arg2, 16, load<U32>(arg3, 16));
            goto done2;
        }
        word0 = frame + 8u;
        word1 = arg1;
        word2 = load<U32>(((value3 << 2) + 4429408u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(arg1, 20, 255u);
    store<U64>(arg1, 0, load<U64>(arg3, 0));
    store<U32>(arg1, 8, load<U32>(arg3, 8));
    store<U32>(arg1, 12, load<U32>(arg3, 12));
    store<U64>(arg3, 8, 0ull);
    arg2 = load<U32>(arg3, 16);
    store<U8>(arg1, 20, 1u);
    store<U32>(arg1, 16, arg2);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 5397
U32 indirect5397(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 frame = 0, value6 = 0, word0, word1, word2;
    F32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    F32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    F32 value19 = 0, value20 = 0, real3;
    U64 value21 = 0;
    frame = clientmem::pushframe(96);
    value14 = load<F32>(arg5, 12);
    value15 = load<F32>(arg5, 8);
    value10 = load<F32>(arg5, 4);
    value11 = load<F32>(arg5, 0);
    value6 = load<U32>(arg3, 0);
    arg5 = load<U32>(arg2, 0);
    arg4 = load<U32>(arg4, 0);
    store<U8>(frame, 6, 255u);
    store<U16>(frame, 4, 65535u);
    store<U16>(frame, 40, 65535u);
    store<U8>(frame, 42, 255u);
    setfillcolor(arg4, (frame + 4u));
    arg2 = load<U32>(arg1, 4);
    if (arg5 < load<U32>(arg2, 116)) {
        if (load<U32>(arg2, 120) > value6) goto done4;
    }
    applytransform(arg4);
    fillrect(load<U32>(arg4, 228), value11, value10, value15, value14);
    goto done3;
done4:;
    store<U64>(frame, 32, load<U64>(arg4, 16));
    store<U64>(frame, 24, load<U64>(arg4, 8));
    store<U64>(frame, 16, load<U64>(arg4, 0));
    store<U8>(arg4, 48, 1u);
    value9 = load<F32>(arg4, 16);
    value7 = value9 * 0.0f;
    value12 = load<F32>(arg4, 0);
    value8 = load<F32>(arg4, 8);
    store<F32>(arg4, 0, (value7 + (value12 + (value8 * 0.0f))));
    store<F32>(arg4, 8, (value7 + (value8 + (value12 * 0.0f))));
    store<F32>(arg4, 16, (value9 + ((value12 * value11) + (value10 * value8))));
    value9 = load<F32>(arg4, 20);
    value7 = value9 * 0.0f;
    value12 = load<F32>(arg4, 4);
    value8 = load<F32>(arg4, 12);
    store<F32>(arg4, 4, (value7 + (value12 + (value8 * 0.0f))));
    store<F32>(arg4, 12, (value7 + (value8 + (value12 * 0.0f))));
    store<F32>(arg4, 20, (value9 + ((value12 * value11) + (value10 * value8))));
    applytransform(arg4);
    fillrect(load<U32>(arg4, 228), 0.0f, 0.0f, value15, value14);
    arg2 = load<U32>(arg1, 4);
    arg3 = load<U32>(arg2, 124);
    arg2 = load<U32>(arg2, 128);
    value8 = load<F32>(arg4, 20);
    value18 = load<F32>(arg4, 4);
    value13 = value18 * 0.0f;
    value7 = load<F32>(arg4, 12);
    value19 = value7 * 0.0f;
    value16 = value8 + (value13 + value19);
    store<F32>(arg4, 20, value16);
    value9 = load<F32>(arg4, 16);
    value20 = load<F32>(arg4, 0);
    value10 = value20 * 0.0f;
    value11 = load<F32>(arg4, 8);
    value12 = value11 * 0.0f;
    value17 = value9 + (value10 + value12);
    store<F32>(arg4, 16, value17);
    value8 = value8 * 0.0f;
    real3 = value7;
    value7 = value14 / F32(arg2);
    value13 = value8 + (value13 + (real3 * value7));
    store<F32>(arg4, 12, value13);
    value9 = value9 * 0.0f;
    value10 = value9 + (value10 + (value11 * value7));
    store<F32>(arg4, 8, value10);
    value7 = value15 / F32(arg3);
    value11 = value8 + ((value18 * value7) + value19);
    store<F32>(arg4, 4, value11);
    value8 = value9 + ((value20 * value7) + value12);
    store<F32>(arg4, 0, value8);
    arg2 = load<U32>(arg1, 4);
    arg3 = load<U32>(arg2, 124);
    arg2 = load<U32>(arg2, 128);
    store<U8>(arg4, 48, 1u);
    value9 = value16 * 0.0f;
    store<F32>(arg4, 12, (value9 + ((value11 * 0.0f) + value13)));
    value7 = value17 * 0.0f;
    store<F32>(arg4, 8, (value7 + ((value8 * 0.0f) + value10)));
    store<F32>(arg4, 4, (value9 + (value11 + (value13 * 0.0f))));
    store<F32>(arg4, 0, (value7 + (value8 + (value10 * 0.0f))));
    value9 = -(F32((arg3 * arg5)));
    value7 = F32((arg2 * value6));
    store<F32>(arg4, 20, (value16 + ((value11 * value9) - (value13 * value7))));
    store<F32>(arg4, 16, (value17 + ((value8 * value9) - (value10 * value7))));
    store<U8>(frame, 2, 0u);
    store<U8>(frame, 10, 0u);
    store<U16>(frame, 8, 0u);
    store<U16>(frame, 0, 0u);
    setfillcolor(arg4, frame);
    arg2 = load<U32>(arg1, 4);
    store<U32>(frame, 76, arg4);
    store<U8>(frame, 75, 0u);
    store<U8>(frame, 74, 1u);
    arg1 = load<U32>(arg2, 236);
    if (arg1) {
        arg5 = load<U32>(arg2, 244);
        arg2 = arg5 + (arg1 * 904u);
        value21 = load<U64>(4519576u, 0);
        do {
            store<U32>(frame, 56, ((arg5 + (U32(load<U8>(frame, 75)) * 432u)) + 40u));
            store<U32>(frame, 64, (frame + 74u));
            arg1 = frame + 76u;
            store<U32>(frame, 60, arg1);
            store<U32>(frame, 52, arg1);
            store<U32>(frame, 48, (frame + 75u));
            arg1 = load<U8>(arg5, 32);
            if (arg1 == 255u) goto done2;
            store<U32>(frame, 80, (frame + 48u));
            store<U64>(frame, 88, value21);
            word0 = frame + 80u;
            word1 = arg5;
            word2 = load<U32>(((frame + 88u) + (arg1 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            arg5 = arg5 + 904u;
            word0 = arg5;
        } while (word0 != arg2);
    }
    store<U64>(arg4, 16, load<U64>(frame, 32));
    store<U64>(arg4, 8, load<U64>(frame, 24));
    store<U64>(arg4, 0, load<U64>(frame, 16));
    store<U8>(arg4, 48, 1u);
done3:;
    clientmem::popframe(frame, 96);
    return 1u;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 5402
U32 indirect5402(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, word0, word1;
    U32 word2;
    U64 value13 = 0;
    value3 = stackptr + 4294967232u;
    stackptr = value3;
    value7 = load<U32>(arg3, 0);
    value5 = load<U32>(arg1, 4);
    value9 = load<U32>(value5, 116);
    word0 = value9;
    value8 = load<U32>(arg2, 0);
    word1 = value8;
    if (word0 > word1) {
        value12 = load<U32>(value5, 120);
        if (value12 > value7) goto done5;
    }
    if (!(!load<U8>(value5, 132))) {
        arg2 = value9 - 1u;
        arg3 = 0u;
        do {
            value4 = arg2;
            arg2 = arg3;
            word0 = arg2;
            arg3 = value4;
            word1 = arg3;
        } while (S32(word0) > S32(word1));
        value12 = load<U32>(value5, 120);
        arg3 = value12 - 1u;
        do {
            value10 = arg3;
            arg3 = value6;
            word0 = arg3;
            value6 = value10;
            word1 = value6;
        } while (S32(word0) > S32(word1));
        value7 = U32(U32(S32(arg3) > S32(value7)) ? arg3 : U32(U32(S32(value6) > S32(value7)) ? value7 : value6));
        value8 = U32(U32(S32(arg2) > S32(value8)) ? arg2 : U32(U32(S32(value4) > S32(value8)) ? value8 : value4));
    done5:;
        store<U8>(value3, 7, 0u);
        value4 = load<U32>(arg1, 8);
        store<U32>(value3, 0, (value3 + 7u));
        store<U32>(value3, 40, value7);
        store<U32>(value3, 44, value8);
        if (value8 >= value9) goto done9;
        if (value7 >= value12) goto done9;
        arg2 = load<U32>(value5, 100);
        word0 = arg2;
        if (word0 == 4294967295u) {
            if (!value4) {
                value4 = 0u;
                goto done9;
            }
            arg3 = load<U32>(value5, 96);
            value6 = arg3 + (load<U32>(value5, 88) * 24u);
            goto done10;
        }
        if (!value4) {
            arg3 = load<U32>(value5, 96);
            value6 = arg3 + (load<U32>(value5, 88) * 24u);
            arg3 = arg3 + (arg2 * 24u);
            goto done10;
        }
        arg3 = load<U32>(value5, 96);
        value6 = arg3 + (arg2 * 24u);
    done10:;
        if (arg3 == value6) goto done9;
        arg2 = arg3;
        value10 = arg2;
        word0 = value10;
        do {
            if (!arg2) goto done16;
            if (load<U8>(arg2, 20)) goto done16;
            word0 = load<U32>(arg2, 12);
            value9 = word0 + (((load<U32>(arg2, 0) * value7) + value8) * 12u);
            if (!load<U8>(value9, 8)) goto done15;
            value9 = load<U32>(value9, 0);
            if (!load<U8>(value9, 904)) goto done15;
            word2 = load<U8>(value9, 564);
            arg3 = word2 ? arg2 : arg3;
        done16:;
            value10 = arg2 + 24u;
        done15:;
            arg2 = arg2 + 24u;
            word0 = arg2;
        } while (word0 != value6);
        if (arg3 == value10) goto done9;
        value13 = load<U64>(4556472u, 0);
        do {
            store<U32>(value3, 24, value5);
            store<U32>(value3, 32, value3);
            arg2 = value3 + 40u;
            store<U32>(value3, 28, arg2);
            value4 = value3 + 44u;
            store<U32>(value3, 20, value4);
            store<U32>(value3, 16, value3);
            store<U32>(value3, 12, arg2);
            store<U32>(value3, 8, value4);
            arg2 = load<U8>(arg3, 20);
            word0 = arg2;
            if (word0 == 255u) goto done3;
            store<U32>(value3, 48, (value3 + 8u));
            store<U64>(value3, 56, value13);
            word0 = value3 + 48u;
            word1 = arg3;
            word2 = load<U32>(((value3 + 56u) + (arg2 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            arg3 = arg3 + 24u;
            word0 = arg3;
        } while (word0 != value10);
        value11 = U32(U32(load<U8>(value3, 7)) != 0u);
        value4 = load<U32>(arg1, 8);
    done9:;
        arg2 = U32(value11 | U32(value4 == 1u));
        goto done2;
    }
    arg2 = U32(load<U32>(arg1, 8) == 1u);
    goto done2;
done3:;
    browserhooks413();
    __builtin_trap();
done2:;
    clientmem::popframe(value3, 64);
    return arg2;
}

// 原函式 5406
U32 indirect5406(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 frame = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 value11 = 0, word0, word1, word2;
    F32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    F32 value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    U64 value22 = 0;
    frame = clientmem::pushframe(176);
    value6 = load<U32>(arg4, 0);
    value8 = load<U32>(arg3, 0);
    arg2 = load<U32>(arg2, 0);
    store<U64>(frame, 24, load<U64>(arg5, 8));
    store<U64>(frame, 16, load<U64>(arg5, 0));
    store<U32>(frame, 116, arg2);
    store<U32>(frame, 112, value8);
    store<U32>(frame, 108, value6);
    word0 = load<U32>(arg1, 8);
    if (!load<U32>(word0, 0)) {
        value12 = load<F32>(frame, 28);
        value13 = load<F32>(frame, 24);
        value14 = load<F32>(frame, 20);
        value15 = load<F32>(frame, 16);
        applytransform(value6);
        clearrect(load<U32>(value6, 228), value15, value14, value13, value12);
    }
    value9 = arg1 + 4u;
    value7 = load<U32>(arg1, 4);
    arg3 = load<U32>(value7, 116);
    word1 = arg3;
    if (arg2 < word1) {
        if (load<U32>(value7, 120) > value8) goto done10;
    }
    if (!(!load<U8>(value7, 132))) {
        arg5 = arg3 - 1u;
        arg3 = 0u;
        do {
            arg4 = arg5;
            arg5 = arg3;
            word0 = arg5;
            arg3 = arg4;
            word1 = arg3;
        } while (S32(word0) > S32(word1));
        arg2 = U32(S32(arg2) < S32(arg5)) ? arg5 : U32(U32(S32(arg2) < S32(arg3)) ? arg2 : arg3);
        store<U32>(frame, 116, arg2);
        arg5 = load<U32>(value7, 120) - 1u;
        arg3 = 0u;
        do {
            arg4 = arg5;
            arg5 = arg3;
            word0 = arg5;
            arg3 = arg4;
            word1 = arg3;
        } while (S32(word0) > S32(word1));
        value8 = U32(S32(arg5) > S32(value8)) ? arg5 : U32(U32(S32(arg3) > S32(value8)) ? value8 : arg3);
        store<U32>(frame, 112, value8);
    done10:;
        store<U64>(frame, 96, load<U64>(value6, 16));
        store<U64>(frame, 88, load<U64>(value6, 8));
        store<U64>(frame, 80, load<U64>(value6, 0));
        value12 = load<F32>(frame, 16);
        value13 = load<F32>(frame, 20);
        store<U8>(value6, 48, 1u);
        value18 = load<F32>(value6, 16);
        value19 = value18 * 0.0f;
        value14 = load<F32>(value6, 0);
        value15 = load<F32>(value6, 8);
        store<F32>(value6, 0, (value19 + (value14 + (value15 * 0.0f))));
        value20 = load<F32>(value6, 20);
        value21 = value20 * 0.0f;
        value16 = load<F32>(value6, 4);
        value17 = load<F32>(value6, 12);
        store<F32>(value6, 4, (value21 + (value16 + (value17 * 0.0f))));
        store<F32>(value6, 8, (value19 + (value15 + (value14 * 0.0f))));
        store<F32>(value6, 12, (value21 + (value17 + (value16 * 0.0f))));
        store<F32>(value6, 16, (value18 + ((value14 * value12) + (value13 * value15))));
        store<F32>(value6, 20, (value20 + ((value16 * value12) + (value13 * value17))));
        store<U64>(frame, 16, 0ull);
        store<U8>(frame, 79, 0u);
        value11 = load<U32>(arg1, 8);
        arg3 = load<U32>(value11, 0);
        value7 = load<U32>(arg1, 4);
        arg4 = load<U32>(arg1, 12);
        store<U32>(frame, 60, value9);
        store<U32>(frame, 44, arg4);
        store<U32>(frame, 68, (frame + 112u));
        store<U32>(frame, 64, (frame + 116u));
        arg4 = frame + 16u;
        store<U32>(frame, 56, arg4);
        arg5 = frame + 108u;
        store<U32>(frame, 52, arg5);
        value9 = frame + 79u;
        store<U32>(frame, 48, value9);
        store<U32>(frame, 40, arg4);
        store<U32>(frame, 36, arg5);
        store<U32>(frame, 32, value9);
        store<U32>(frame, 152, value8);
        store<U32>(frame, 156, arg2);
        if (load<U32>(value7, 116) <= arg2) goto done6;
        if (load<U32>(value7, 120) <= value8) goto done6;
        arg5 = load<U32>(value7, 100);
        word0 = arg5;
        if (word0 != 4294967295u) goto done8;
        if (!arg3) goto done6;
        arg4 = load<U32>(value7, 96);
        value9 = arg4 + (load<U32>(value7, 88) * 24u);
        goto done7;
    }
    arg5 = 0u;
    word0 = load<U32>(arg1, 8);
    if (load<U32>(word0, 0) != 1u) goto done4;
    store<U8>(frame, 14, 0u);
    store<U8>(frame, 34, 0u);
    store<U16>(frame, 32, 0u);
    store<U16>(frame, 12, 0u);
    setfillcolor(value6, (frame + 12u));
    value12 = load<F32>(frame, 28);
    value13 = load<F32>(frame, 24);
    value14 = load<F32>(frame, 20);
    value15 = load<F32>(frame, 16);
    applytransform(value6);
    fillrect(load<U32>(value6, 228), value15, value14, value13, value12);
    arg5 = 1u;
    goto done4;
done8:;
    if (!arg3) {
        arg3 = load<U32>(value7, 96);
        value9 = arg3 + (load<U32>(value7, 88) * 24u);
        arg4 = arg3 + (arg5 * 24u);
        goto done7;
    }
    arg4 = load<U32>(value7, 96);
    value9 = arg4 + (arg5 * 24u);
done7:;
    if (arg4 == value9) goto done6;
    arg5 = arg4;
    arg3 = arg5;
    word0 = arg3;
    do {
        if (!arg5) goto done17;
        if (load<U8>(arg5, 20)) goto done17;
        word0 = load<U32>(arg5, 12);
        value10 = word0 + (((load<U32>(arg5, 0) * value8) + arg2) * 12u);
        if (!load<U8>(value10, 8)) goto done16;
        value10 = load<U32>(value10, 0);
        if (!load<U8>(value10, 904)) goto done16;
        word2 = load<U8>(value10, 564);
        arg4 = word2 ? arg5 : arg4;
    done17:;
        arg3 = arg5 + 24u;
    done16:;
        arg5 = arg5 + 24u;
        word0 = arg5;
    } while (word0 != value9);
    if (arg3 == arg4) goto done6;
    value22 = load<U64>(4556520u, 0);
    do {
        store<U32>(frame, 136, value7);
        arg2 = frame + 32u;
        store<U32>(frame, 144, arg2);
        arg5 = frame + 152u;
        store<U32>(frame, 140, arg5);
        value8 = frame + 156u;
        store<U32>(frame, 132, value8);
        store<U32>(frame, 128, arg2);
        store<U32>(frame, 124, arg5);
        store<U32>(frame, 120, value8);
        arg2 = load<U8>(arg4, 20);
        word0 = arg2;
        if (word0 == 255u) goto done3;
        store<U32>(frame, 160, (frame + 120u));
        store<U64>(frame, 168, value22);
        word0 = frame + 160u;
        word1 = arg4;
        word2 = load<U32>(((frame + 168u) + (arg2 << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        arg4 = arg4 + 24u;
        word0 = arg4;
    } while (word0 != arg3);
    word0 = 1u;
    if (load<U8>(frame, 79)) goto done5;
    value11 = load<U32>(arg1, 8);
done6:;
    word0 = 0u;
    if (load<U32>(value11, 0) != 1u) goto done5;
    store<U8>(frame, 10, 0u);
    store<U16>(frame, 32, 0u);
    store<U8>(frame, 34, 0u);
    store<U16>(frame, 8, 0u);
    setfillcolor(load<U32>(frame, 108), (frame + 8u));
    value12 = load<F32>(frame, 28);
    value13 = load<F32>(frame, 24);
    value14 = load<F32>(frame, 20);
    value15 = load<F32>(frame, 16);
    arg1 = load<U32>(frame, 108);
    applytransform(arg1);
    fillrect(load<U32>(arg1, 228), value15, value14, value13, value12);
    word0 = 1u;
done5:;
    arg5 = word0;
    store<U64>(value6, 0, load<U64>(frame, 80));
    store<U64>(value6, 16, load<U64>(frame, 96));
    store<U64>(value6, 8, load<U64>(frame, 88));
    store<U8>(value6, 48, 1u);
done4:;
    clientmem::popframe(frame, 176);
    return arg5;
done3:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 5412
void indirect5412(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, word0, word1, word2;
    frame = clientmem::pushframe(16);
    arg1 = load<U32>(arg1, 0);
    value3 = load<U8>(arg1, 20);
    if (value3 != 255u) {
        if (value3 == 1u) {
            store<U64>(arg2, 0, load<U64>(arg3, 0));
            arg1 = load<U32>(arg3, 8);
            value3 = load<U32>(arg3, 12);
            if (value3) {
                store<U32>(value3, 4, (load<U32>(value3, 4) + 1u));
            }
            store<U32>(arg2, 8, arg1);
            arg1 = load<U32>(arg2, 12);
            store<U32>(arg2, 12, value3);
            if (!arg1) goto done6;
            value3 = load<U32>(arg1, 4);
            store<U32>(arg1, 4, (value3 - 1u));
            if (value3) goto done6;
            word0 = arg1;
            word1 = load<U32>(arg1, 0);
            word1 = load<U32>(word1, 8);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            indirect419(arg1);
        done6:;
            store<U32>(arg2, 16, load<U32>(arg3, 16));
            goto done2;
        }
        word0 = frame + 8u;
        word1 = arg1;
        word2 = load<U32>(((value3 << 2) + 4429408u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(arg1, 20, 255u);
    store<U64>(arg1, 0, load<U64>(arg3, 0));
    store<U32>(arg1, 8, load<U32>(arg3, 8));
    arg2 = load<U32>(arg3, 12);
    store<U32>(arg1, 12, arg2);
    if (arg2) {
        store<U32>(arg2, 4, (load<U32>(arg2, 4) + 1u));
    }
    arg2 = load<U32>(arg3, 16);
    store<U8>(arg1, 20, 1u);
    store<U32>(arg1, 16, arg2);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 5413
void indirect5413(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1;
    input = load<U32>(6474492u, 0);
    value1 = load<U32>(6474484u, 0);
    if (value1) {
        value2 = input + (value1 << 3);
        do {
            value1 = load<U32>(input, 4);
            if (!value1) goto done4;
            value3 = load<U32>(value1, 4);
            store<U32>(value1, 4, (value3 - 1u));
            if (value3) goto done4;
            word0 = value1;
            word1 = load<U32>(value1, 0);
            word1 = load<U32>(word1, 8);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            indirect419(value1);
        done4:;
            input = input + 8u;
            word0 = input;
        } while (word0 != value2);
        input = load<U32>(6474492u, 0);
    }
    store<U32>(6474484u, 0, 0u);
    freeblock(input);
    input = load<U32>(6474468u, 0);
    value1 = load<U32>(6474460u, 0);
    if (value1) {
        value2 = input + (value1 << 3);
        do {
            value1 = load<U32>(input, 4);
            if (!value1) goto done7;
            value3 = load<U32>(value1, 4);
            store<U32>(value1, 4, (value3 - 1u));
            if (value3) goto done7;
            word0 = value1;
            word1 = load<U32>(value1, 0);
            word1 = load<U32>(word1, 8);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            indirect419(value1);
        done7:;
            input = input + 8u;
            word0 = input;
        } while (word0 != value2);
        input = load<U32>(6474468u, 0);
    }
    store<U32>(6474460u, 0, 0u);
    freeblock(input);
    input = load<U32>(6474444u, 0);
    value1 = load<U32>(6474436u, 0);
    if (value1) {
        value2 = input + (value1 << 3);
        do {
            value1 = load<U32>(input, 4);
            if (!value1) goto done10;
            value3 = load<U32>(value1, 4);
            store<U32>(value1, 4, (value3 - 1u));
            if (value3) goto done10;
            word0 = value1;
            word1 = load<U32>(value1, 0);
            word1 = load<U32>(word1, 8);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            indirect419(value1);
        done10:;
            input = input + 8u;
            word0 = input;
        } while (word0 != value2);
        input = load<U32>(6474444u, 0);
    }
    store<U32>(6474436u, 0, 0u);
    freeblock(input);
    input = load<U32>(6474420u, 0);
    value1 = load<U32>(6474412u, 0);
    if (value1) {
        value2 = input + (value1 << 3);
        do {
            value1 = load<U32>(input, 4);
            if (!value1) goto done13;
            value3 = load<U32>(value1, 4);
            store<U32>(value1, 4, (value3 - 1u));
            if (value3) goto done13;
            word0 = value1;
            word1 = load<U32>(value1, 0);
            word1 = load<U32>(word1, 8);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            indirect419(value1);
        done13:;
            input = input + 8u;
            word0 = input;
        } while (word0 != value2);
        input = load<U32>(6474420u, 0);
    }
    store<U32>(6474412u, 0, 0u);
    freeblock(input);
    input = load<U32>(6474396u, 0);
    value1 = load<U32>(6474388u, 0);
    if (value1) {
        value2 = input + (value1 << 3);
        do {
            value1 = load<U32>(input, 4);
            if (!value1) goto done16;
            value3 = load<U32>(value1, 4);
            store<U32>(value1, 4, (value3 - 1u));
            if (value3) goto done16;
            word0 = value1;
            word1 = load<U32>(value1, 0);
            word1 = load<U32>(word1, 8);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            indirect419(value1);
        done16:;
            input = input + 8u;
            word0 = input;
        } while (word0 != value2);
        input = load<U32>(6474396u, 0);
    }
    store<U32>(6474388u, 0, 0u);
    freeblock(input);
}

// 原函式 5414
void indirect5414(U32 arg1, U32 arg2) {
    U32 word0, word1;
    arg1 = load<U32>(arg2, 12);
    if (!arg1) goto done2;
    arg2 = load<U32>(arg1, 4);
    store<U32>(arg1, 4, (arg2 - 1u));
    if (arg2) goto done2;
    word0 = arg1;
    word1 = load<U32>(arg1, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg1);
done2:;
}

// 原函式 5416
void indirect5416(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(5324552u, 0);
    if (!input) goto done2;
    value1 = load<U32>(input, 4);
    store<U32>(input, 4, (value1 - 1u));
    if (value1) goto done2;
    word0 = input;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(input);
done2:;
}

// 原函式 5418
void indirect5418(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(5324540u, 0);
    if (!input) goto done2;
    value1 = load<U32>(input, 4);
    store<U32>(input, 4, (value1 - 1u));
    if (value1) goto done2;
    word0 = input;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(input);
done2:;
}

// 原函式 5423
void indirect5423(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(5213128u, 0);
    if (input == 5213112u) {
        word0 = load<U32>(5213112u, 0) + 16u;
        goto done3;
    }
    if (input) {
        word0 = load<U32>(input, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = input;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(5213096u, 0, 0u);
    freeblock(load<U32>(5213104u, 0));
}

// 原函式 5453
void indirect5453(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, word0, word1, word2;
    U64 value8 = 0;
    frame = clientmem::pushframe(16);
    value8 = load<U64>(4429136u, 0);
    input = 5634048u;
    do {
        value6 = input - 56u;
        if (load<U8>(value6, 48)) {
            value5 = input - 56u;
            value3 = load<U32>((value5 + 12u), 0u);
            input = load<U32>(value5, 4);
            if (input) {
                value7 = value3 + (input << 5);
                do {
                    value1 = load<U32>(value3, 8);
                    value4 = load<U32>(value3, 0);
                    if (value4) {
                        input = value1;
                        if (value4 & 1u) {
                            input = load<U8>(value1, 52);
                            if (!(input != 255u)) goto branch8;
                            store<U64>(frame, 8, value8);
                            word0 = frame;
                            word1 = value1 + 4u;
                            word2 = load<U32>(((frame + 8u) + (input << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch8:;
                            store<U8>(value1, 52, 255u);
                            input = value1 + 56u;
                        }
                        if ((value4 - 1u) & 536870911u) {
                            value1 = value1 + (value4 * 56u);
                        repeat10:;
                            value4 = load<U8>(input, 52);
                            if (!(value4 != 255u)) goto branch11;
                            store<U64>(frame, 8, value8);
                            word0 = frame;
                            word1 = input + 4u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch11:;
                            store<U8>(input, 52, 255u);
                            value4 = load<U8>(input, 108);
                            if (!(value4 != 255u)) goto branch12;
                            store<U64>(frame, 8, value8);
                            word0 = frame;
                            word1 = input + 60u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch12:;
                            store<U8>(input, 108, 255u);
                            input = input + 112u;
                            if (input != value1) goto repeat10;
                        }
                        value1 = load<U32>(value3, 8);
                    }
                    store<U32>(value3, 0, 0u);
                    freeblock(value1);
                    value3 = value3 + 32u;
                    word0 = value3;
                } while (word0 != value7);
                value3 = load<U32>(value5, 12);
            }
            store<U32>(value5, 4, 0u);
            freeblock(value3);
        }
        input = value6;
        word0 = input;
    } while (word0 != 5586448u);
    clientmem::popframe(frame, 16);
}

// 原函式 5522
void indirect5522(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(6236036u, 0);
    if (!input) goto done2;
    value1 = load<U32>(input, 4);
    store<U32>(input, 4, (value1 - 1u));
    if (value1) goto done2;
    word0 = input;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(input);
done2:;
    if (load<U32>(6236024u, 0)) {
        freeblock(load<U32>(6236012u, 0));
        store<U32>(6236012u, 0, 4424144u);
        store<U32>(6236016u, 0, 0u);
        store<U32>(6236020u, 0, 0u);
        store<U32>(6236024u, 0, 0u);
        store<U32>(6236028u, 0, 0u);
    }
}

// 原函式 5537
void indirect5537(U32 arg1, U32 arg2) {
    U32 word0, word1;
    arg1 = load<U32>(arg2, 4);
    if (!arg1) goto done2;
    arg2 = load<U32>(arg1, 4);
    store<U32>(arg1, 4, (arg2 - 1u));
    if (arg2) goto done2;
    word0 = arg1;
    word1 = load<U32>(arg1, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg1);
done2:;
}

// 原函式 5538
void indirect5538(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4425756u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4425896u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4426036u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4426556u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 5581
void indirect5581(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4518060u);
    value3 = arg1 + 8u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 16);
}

// 原函式 5582
void indirect5582(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4518200u);
    value3 = arg1 + 8u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 16);
}

// 原函式 5583
void indirect5583(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4518180u);
    value3 = arg1 + 24u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 16, 4518220u);
    arg2 = arg1 + 16u;
    word0 = arg2;
    word1 = arg1 + 8u;
    word2 = arg3;
    word3 = load<U32>(arg2, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 32);
}

// 原函式 5584
void indirect5584(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(48);
    store<U32>(arg1, 40, 4518120u);
    value3 = arg1 + 40u;
    word0 = value3;
    word1 = arg1 + 32u;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 24, 4518140u);
    value3 = arg1 + 24u;
    word0 = value3;
    word1 = arg1 + 16u;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 8, 4518160u);
    value3 = arg1 + 8u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 48);
}

// 原函式 5585
void indirect5585(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4518100u);
    value3 = arg1 + 8u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 16);
}

// 原函式 5586
void indirect5586(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4518040u);
    value3 = arg1 + 24u;
    word0 = value3;
    word1 = arg1 + 16u;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 8, 4518080u);
    value3 = arg1 + 8u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 32);
}

// 原函式 5587
void indirect5587(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4518380u);
    value3 = arg1 + 8u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 16);
}

// 原函式 5588
void indirect5588(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4518360u);
    value3 = arg1 + 24u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 16, 4518400u);
    arg2 = arg1 + 16u;
    word0 = arg2;
    word1 = arg1 + 8u;
    word2 = arg3;
    word3 = load<U32>(arg2, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 32);
}

// 原函式 5589
void indirect5589(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(48);
    store<U32>(arg1, 40, 4518300u);
    value3 = arg1 + 40u;
    word0 = value3;
    word1 = arg1 + 32u;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 24, 4518320u);
    value3 = arg1 + 24u;
    word0 = value3;
    word1 = arg1 + 16u;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 8, 4518340u);
    value3 = arg1 + 8u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 48);
}

// 原函式 5591
void indirect5591(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4518280u);
    value3 = arg1 + 8u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 16);
}

// 原函式 5592
void indirect5592(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4518560u);
    value3 = arg1 + 8u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 16);
}

// 原函式 5593
void indirect5593(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4518540u);
    value3 = arg1 + 24u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 16, 4518580u);
    arg2 = arg1 + 16u;
    word0 = arg2;
    word1 = arg1 + 8u;
    word2 = arg3;
    word3 = load<U32>(arg2, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 32);
}

// 原函式 5594
void indirect5594(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(48);
    store<U32>(arg1, 40, 4518480u);
    value3 = arg1 + 40u;
    word0 = value3;
    word1 = arg1 + 32u;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 24, 4518500u);
    value3 = arg1 + 24u;
    word0 = value3;
    word1 = arg1 + 16u;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 8, 4518520u);
    value3 = arg1 + 8u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 48);
}

// 原函式 5595
void indirect5595(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4518700u);
    value3 = arg1 + 8u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 16);
}

// 原函式 5596
void indirect5596(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4518680u);
    value3 = arg1 + 24u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 16, 4518720u);
    arg2 = arg1 + 16u;
    word0 = arg2;
    word1 = arg1 + 8u;
    word2 = arg3;
    word3 = load<U32>(arg2, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 32);
}

// 原函式 5597
void indirect5597(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(48);
    store<U32>(arg1, 40, 4518620u);
    value3 = arg1 + 40u;
    word0 = value3;
    word1 = arg1 + 32u;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 24, 4518640u);
    value3 = arg1 + 24u;
    word0 = value3;
    word1 = arg1 + 16u;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 8, 4518660u);
    value3 = arg1 + 8u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 48);
}

// 原函式 5598
void indirect5598(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4518820u);
    value3 = arg1 + 8u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 16);
}

// 原函式 5599
void indirect5599(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4518800u);
    value3 = arg1 + 24u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 16, 4518840u);
    arg2 = arg1 + 16u;
    word0 = arg2;
    word1 = arg1 + 8u;
    word2 = arg3;
    word3 = load<U32>(arg2, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 32);
}

// 原函式 5600
void indirect5600(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4518920u);
    value3 = arg1 + 8u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 16);
}

// 原函式 5601
void indirect5601(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4518900u);
    value3 = arg1 + 24u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 16, 4518940u);
    arg2 = arg1 + 16u;
    word0 = arg2;
    word1 = arg1 + 8u;
    word2 = arg3;
    word3 = load<U32>(arg2, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 32);
}

// 原函式 5602
void indirect5602(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4519000u);
    value3 = arg1 + 8u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 16);
}

// 原函式 5603
void indirect5603(U32 arg1, U32 arg2, U32 arg3) {
    reinterpret_cast<void(*)(U32)>(arg2)(arg3);
}

// 原函式 5604
void indirect5604(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4519140u);
    value3 = arg1 + 8u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 16);
}

// 原函式 5605
void indirect5605(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4519120u);
    value3 = arg1 + 24u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 16, 4519160u);
    arg2 = arg1 + 16u;
    word0 = arg2;
    word1 = arg1 + 8u;
    word2 = arg3;
    word3 = load<U32>(arg2, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 32);
}

// 原函式 5606
void indirect5606(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(48);
    store<U32>(arg1, 40, 4519060u);
    value3 = arg1 + 40u;
    word0 = value3;
    word1 = arg1 + 32u;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 24, 4519080u);
    value3 = arg1 + 24u;
    word0 = value3;
    word1 = arg1 + 16u;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 8, 4519100u);
    value3 = arg1 + 8u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 48);
}

// 原函式 5607
void indirect5607(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4519040u);
    value3 = arg1 + 8u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 16);
}

// 原函式 5608
void indirect5608(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4518980u);
    value3 = arg1 + 24u;
    word0 = value3;
    word1 = arg1 + 16u;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 8, 4519020u);
    value3 = arg1 + 8u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 32);
}

// 原函式 5609
void indirect5609(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4519220u);
    value3 = arg1 + 8u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 16);
}

// 原函式 5610
void indirect5610(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4519200u);
    value3 = arg1 + 24u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 16, 4519240u);
    arg2 = arg1 + 16u;
    word0 = arg2;
    word1 = arg1 + 8u;
    word2 = arg3;
    word3 = load<U32>(arg2, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 32);
}

// 原函式 5611
void indirect5611(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(48);
    store<U32>(arg1, 40, 4518880u);
    value3 = arg1 + 40u;
    word0 = value3;
    word1 = arg1 + 32u;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 24, 4518960u);
    value3 = arg1 + 24u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 16, 4519180u);
    arg2 = arg1 + 16u;
    word0 = arg2;
    word1 = arg1 + 8u;
    word2 = arg3;
    word3 = load<U32>(arg2, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 48);
}

// 原函式 5612
void indirect5612(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4518780u);
    value3 = arg1 + 24u;
    word0 = value3;
    word1 = arg1 + 16u;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 8, 4518860u);
    value3 = arg1 + 8u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 32);
}

// 原函式 5613
void indirect5613(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4518760u);
    value3 = arg1 + 8u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 16);
}

// 原函式 5614
void indirect5614(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4519360u);
    value3 = arg1 + 8u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 16);
}

// 原函式 5615
void indirect5615(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4519340u);
    value3 = arg1 + 24u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 16, 4519380u);
    arg2 = arg1 + 16u;
    word0 = arg2;
    word1 = arg1 + 8u;
    word2 = arg3;
    word3 = load<U32>(arg2, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 32);
}

// 原函式 5616
void indirect5616(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(48);
    store<U32>(arg1, 40, 4519280u);
    value3 = arg1 + 40u;
    word0 = value3;
    word1 = arg1 + 32u;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 24, 4519300u);
    value3 = arg1 + 24u;
    word0 = value3;
    word1 = arg1 + 16u;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 8, 4519320u);
    value3 = arg1 + 8u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 48);
}

// 原函式 5617
void indirect5617(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4518460u);
    value3 = arg1 + 24u;
    word0 = value3;
    value4 = arg1 + 16u;
    word1 = value4;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 24, 4518600u);
    word0 = value3;
    word1 = value4;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 24, 4518740u);
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 16, 4519260u);
    word0 = value4;
    word1 = arg1 + 8u;
    word2 = arg3;
    word3 = load<U32>(value4, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 32);
}

// 原函式 5618
void indirect5618(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4518440u);
    value3 = arg1 + 8u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 16);
}

// 原函式 5619
void indirect5619(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4519520u);
    value3 = arg1 + 8u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 16);
}

// 原函式 5620
void indirect5620(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4519500u);
    value3 = arg1 + 24u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 16, 4519540u);
    arg2 = arg1 + 16u;
    word0 = arg2;
    word1 = arg1 + 8u;
    word2 = arg3;
    word3 = load<U32>(arg2, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 32);
}

// 原函式 5621
void indirect5621(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(48);
    store<U32>(arg1, 40, 4519440u);
    value3 = arg1 + 40u;
    word0 = value3;
    word1 = arg1 + 32u;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 24, 4519460u);
    value3 = arg1 + 24u;
    word0 = value3;
    word1 = arg1 + 16u;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 8, 4519480u);
    value3 = arg1 + 8u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 48);
}

// 原函式 5622
void indirect5622(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4519420u);
    value3 = arg1 + 8u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 16);
}

// 原函式 5623
void indirect5623(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(48);
    store<U32>(arg1, 40, 4518260u);
    value3 = arg1 + 40u;
    word0 = value3;
    word1 = arg1 + 32u;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 24, 4518420u);
    value3 = arg1 + 24u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 16, 4519400u);
    arg2 = arg1 + 16u;
    word0 = arg2;
    word1 = arg1 + 8u;
    word2 = arg3;
    word3 = load<U32>(arg2, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 48);
}

// 原函式 5624
void indirect5624(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4518020u);
    value3 = arg1 + 24u;
    word0 = value3;
    word1 = arg1 + 16u;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg1, 8, 4518240u);
    value3 = arg1 + 8u;
    word0 = value3;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg1, 32);
}

// 原函式 5659
void indirect5659(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4436600u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4436740u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4436880u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4437400u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 5702
void indirect5702(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4438160u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4438300u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4438440u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4438960u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 5738
void indirect5738(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4439520u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4439660u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4439800u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4440320u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 5773
void indirect5773(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4440860u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4441000u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4441140u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4441660u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 5803
void indirect5803(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(6371088u, 0);
    input = load<U32>(6371080u, 0);
    if (input) {
        value5 = value3 + (input << 5);
        value6 = load<U64>(4429136u, 0);
        do {
            value1 = load<U32>(value3, 8);
            value4 = load<U32>(value3, 0);
            if (value4) {
                input = value1;
                if (value4 & 1u) {
                    input = load<U8>(value1, 52);
                    if (input != 255u) {
                        store<U64>(frame, 8, value6);
                        word0 = frame;
                        word1 = value1 + 4u;
                        word2 = load<U32>(((frame + 8u) + (input << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value1, 52, 255u);
                    input = value1 + 56u;
                }
                if ((value4 - 1u) & 536870911u) {
                    value1 = value1 + (value4 * 56u);
                    do {
                        value4 = load<U8>(input, 52);
                        if (value4 != 255u) {
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = input + 4u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(input, 52, 255u);
                        value4 = load<U8>(input, 108);
                        if (value4 != 255u) {
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = input + 60u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(input, 108, 255u);
                        input = input + 112u;
                        word0 = input;
                    } while (word0 != value1);
                }
                value1 = load<U32>(value3, 8);
            }
            store<U32>(value3, 0, 0u);
            freeblock(value1);
            value3 = value3 + 32u;
            word0 = value3;
        } while (word0 != value5);
        value3 = load<U32>(6371088u, 0);
    }
    store<U32>(6371080u, 0, 0u);
    freeblock(value3);
    clientmem::popframe(frame, 16);
}

// 原函式 5806
void indirect5806(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4442020u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4442160u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4442300u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4442820u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 5824
void indirect5824(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(6371060u, 0);
    input = load<U32>(6371052u, 0);
    if (input) {
        value5 = value3 + (input << 5);
        value6 = load<U64>(4429136u, 0);
        do {
            value1 = load<U32>(value3, 8);
            value4 = load<U32>(value3, 0);
            if (value4) {
                input = value1;
                if (value4 & 1u) {
                    input = load<U8>(value1, 52);
                    if (input != 255u) {
                        store<U64>(frame, 8, value6);
                        word0 = frame;
                        word1 = value1 + 4u;
                        word2 = load<U32>(((frame + 8u) + (input << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value1, 52, 255u);
                    input = value1 + 56u;
                }
                if ((value4 - 1u) & 536870911u) {
                    value1 = value1 + (value4 * 56u);
                    do {
                        value4 = load<U8>(input, 52);
                        if (value4 != 255u) {
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = input + 4u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(input, 52, 255u);
                        value4 = load<U8>(input, 108);
                        if (value4 != 255u) {
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = input + 60u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(input, 108, 255u);
                        input = input + 112u;
                        word0 = input;
                    } while (word0 != value1);
                }
                value1 = load<U32>(value3, 8);
            }
            store<U32>(value3, 0, 0u);
            freeblock(value1);
            value3 = value3 + 32u;
            word0 = value3;
        } while (word0 != value5);
        value3 = load<U32>(6371060u, 0);
    }
    store<U32>(6371052u, 0, 0u);
    freeblock(value3);
    clientmem::popframe(frame, 16);
}

// 原函式 5833
void indirect5833(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4443020u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4443160u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4443300u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4443820u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 5859
void indirect5859(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4443980u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4444120u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4444260u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4444780u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 5887
void indirect5887(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(6371032u, 0);
    input = load<U32>(6371024u, 0);
    if (input) {
        value5 = value3 + (input << 5);
        value6 = load<U64>(4429136u, 0);
        do {
            value1 = load<U32>(value3, 8);
            value4 = load<U32>(value3, 0);
            if (value4) {
                input = value1;
                if (value4 & 1u) {
                    input = load<U8>(value1, 52);
                    if (input != 255u) {
                        store<U64>(frame, 8, value6);
                        word0 = frame;
                        word1 = value1 + 4u;
                        word2 = load<U32>(((frame + 8u) + (input << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value1, 52, 255u);
                    input = value1 + 56u;
                }
                if ((value4 - 1u) & 536870911u) {
                    value1 = value1 + (value4 * 56u);
                    do {
                        value4 = load<U8>(input, 52);
                        if (value4 != 255u) {
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = input + 4u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(input, 52, 255u);
                        value4 = load<U8>(input, 108);
                        if (value4 != 255u) {
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = input + 60u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(input, 108, 255u);
                        input = input + 112u;
                        word0 = input;
                    } while (word0 != value1);
                }
                value1 = load<U32>(value3, 8);
            }
            store<U32>(value3, 0, 0u);
            freeblock(value1);
            value3 = value3 + 32u;
            word0 = value3;
        } while (word0 != value5);
        value3 = load<U32>(6371032u, 0);
    }
    store<U32>(6371024u, 0, 0u);
    freeblock(value3);
    clientmem::popframe(frame, 16);
}

// 原函式 5908
void indirect5908(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(6371004u, 0);
    input = load<U32>(6370996u, 0);
    if (input) {
        value5 = value3 + (input << 5);
        value6 = load<U64>(4429136u, 0);
        do {
            value1 = load<U32>(value3, 8);
            value4 = load<U32>(value3, 0);
            if (value4) {
                input = value1;
                if (value4 & 1u) {
                    input = load<U8>(value1, 52);
                    if (input != 255u) {
                        store<U64>(frame, 8, value6);
                        word0 = frame;
                        word1 = value1 + 4u;
                        word2 = load<U32>(((frame + 8u) + (input << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value1, 52, 255u);
                    input = value1 + 56u;
                }
                if ((value4 - 1u) & 536870911u) {
                    value1 = value1 + (value4 * 56u);
                    do {
                        value4 = load<U8>(input, 52);
                        if (value4 != 255u) {
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = input + 4u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(input, 52, 255u);
                        value4 = load<U8>(input, 108);
                        if (value4 != 255u) {
                            store<U64>(frame, 8, value6);
                            word0 = frame;
                            word1 = input + 60u;
                            word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(input, 108, 255u);
                        input = input + 112u;
                        word0 = input;
                    } while (word0 != value1);
                }
                value1 = load<U32>(value3, 8);
            }
            store<U32>(value3, 0, 0u);
            freeblock(value1);
            value3 = value3 + 32u;
            word0 = value3;
        } while (word0 != value5);
        value3 = load<U32>(6371004u, 0);
    }
    store<U32>(6370996u, 0, 0u);
    freeblock(value3);
    clientmem::popframe(frame, 16);
}

// 原函式 5957
U32 indirect5957(U32 arg1, U32 arg2) {
    U32 value2 = 0, word2;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4448780u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 16);
    return arg2;
}

// 原函式 5958
U32 indirect5958(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4448760u);
    value2 = arg1 + 24u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    store<U32>(arg1, 16, 4448800u);
    value2 = arg1 + 16u;
    word0 = value2;
    word1 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
    return arg2;
}

// 原函式 5959
U32 indirect5959(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(48);
    store<U32>(arg1, 40, 4448700u);
    value2 = arg1 + 40u;
    word0 = value2;
    word1 = arg1 + 32u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4448720u);
    value2 = arg1 + 24u;
    word0 = value2;
    word1 = arg1 + 16u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 8, 4448740u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 48);
    return arg2;
}

// 原函式 5960
U32 indirect5960(U32 arg1, U32 arg2) {
    U32 value2 = 0, word2;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4448680u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 16);
    return arg2;
}

// 原函式 5961
U32 indirect5961(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4448620u);
    value2 = arg1 + 24u;
    word0 = value2;
    word1 = arg1 + 16u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 8, 4448660u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 32);
    return arg2;
}

// 原函式 5964
U32 indirect5964(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(48);
    store<U32>(arg1, 40, 4448520u);
    value2 = arg1 + 40u;
    word0 = value2;
    word1 = arg1 + 32u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4448600u);
    value2 = arg1 + 24u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    store<U32>(arg1, 16, 4448820u);
    value2 = arg1 + 16u;
    word0 = value2;
    word1 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 48);
    return arg2;
}

// 原函式 5965
U32 indirect5965(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4448420u);
    value2 = arg1 + 24u;
    word0 = value2;
    word1 = arg1 + 16u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 8, 4448500u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 32);
    return arg2;
}

// 原函式 5966
U32 indirect5966(U32 arg1, U32 arg2) {
    U32 value2 = 0, word2;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4448400u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 16);
    return arg2;
}

// 原函式 5970
U32 indirect5970(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4448100u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4448240u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4448380u);
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    store<U32>(arg1, 16, 4448900u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
    return arg2;
}

// 原函式 5971
U32 indirect5971(U32 arg1, U32 arg2) {
    U32 value2 = 0, word2;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4448080u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 16);
    return arg2;
}

// 原函式 5976
U32 indirect5976(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(48);
    store<U32>(arg1, 40, 4447900u);
    value2 = arg1 + 40u;
    word0 = value2;
    word1 = arg1 + 32u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4448060u);
    value2 = arg1 + 24u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    store<U32>(arg1, 16, 4449040u);
    value2 = arg1 + 16u;
    word0 = value2;
    word1 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 48);
    return arg2;
}

// 原函式 5977
U32 indirect5977(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4447660u);
    value2 = arg1 + 24u;
    word0 = value2;
    word1 = arg1 + 16u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 8, 4447880u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 32);
    return arg2;
}

// 原函式 5978
U32 indirect5978(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4447420u);
    value2 = arg1 + 24u;
    word0 = value2;
    word1 = arg1 + 16u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 8, 4447640u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 32);
    return arg2;
}

// 原函式 5979
U32 indirect5979(U32 arg1, U32 arg2) {
    U32 value2 = 0, word2;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4447400u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 16);
    return arg2;
}

// 原函式 5980
U32 indirect5980(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(48);
    store<U32>(arg1, 40, 4446580u);
    value2 = arg1 + 40u;
    word0 = value2;
    word1 = arg1 + 32u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4446980u);
    value2 = arg1 + 24u;
    word0 = value2;
    word1 = arg1 + 16u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 8, 4447380u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 48);
    return arg2;
}

// 原函式 6009
U32 indirect6009(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(48);
    store<U32>(arg1, 40, 4446560u);
    value2 = arg1 + 40u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    store<U32>(arg1, 32, 4449200u);
    value2 = arg1 + 32u;
    word0 = value2;
    word1 = arg1 + 24u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4449700u);
    value2 = arg1 + 16u;
    word0 = value2;
    word1 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 48);
    return arg2;
}

// 原函式 6010
U32 indirect6010(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4446040u);
    value2 = arg1 + 24u;
    word0 = value2;
    word1 = arg1 + 16u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 8, 4446540u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 32);
    return arg2;
}

// 原函式 6011
U32 indirect6011(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4445500u);
    value2 = arg1 + 24u;
    word0 = value2;
    word1 = arg1 + 16u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 8, 4446020u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 32);
    return arg2;
}

// 原函式 6012
U32 indirect6012(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4444960u);
    value2 = arg1 + 24u;
    word0 = value2;
    word1 = arg1 + 16u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 8, 4445480u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 32);
    return arg2;
}

// 原函式 6013
U32 indirect6013(U32 arg1, U32 arg2) {
    U32 value2 = 0, word2;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4444940u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 16);
    return arg2;
}

// 原函式 6039
void indirect6039(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4450220u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4450360u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4450500u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4451020u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 6041
U32 indirect6041(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4443000u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4443960u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4444920u);
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    store<U32>(arg1, 16, 4450200u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
    return arg2;
}

// 原函式 6042
U32 indirect6042(U32 arg1, U32 arg2) {
    U32 value2 = 0, word2;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 4442980u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 16);
    return arg2;
}

// 原函式 6067
void indirect6067(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4451200u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4451340u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4451480u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4452000u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 6069
U32 indirect6069(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(48);
    store<U32>(arg1, 40, 4441980u);
    value2 = arg1 + 40u;
    word0 = value2;
    word1 = arg1 + 32u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4442960u);
    value2 = arg1 + 24u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    store<U32>(arg1, 16, 4451160u);
    value2 = arg1 + 16u;
    word0 = value2;
    word1 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 48);
    return arg2;
}

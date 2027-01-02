#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"

// 原函式 6070
U32 indirect6070(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4440640u);
    value2 = arg1 + 24u;
    word0 = value2;
    word1 = arg1 + 16u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 8, 4441960u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 32);
    return arg2;
}

// 原函式 6072
U32 indirect6072(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4439300u);
    value2 = arg1 + 24u;
    word0 = value2;
    word1 = arg1 + 16u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 8, 4440620u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 32);
    return arg2;
}

// 原函式 6107
void indirect6107(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4452600u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4452740u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4452880u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4453400u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 6115
U32 indirect6115(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4439280u);
    value2 = arg1 + 24u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    store<U32>(arg1, 16, 4452140u);
    value2 = arg1 + 16u;
    word0 = value2;
    word1 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
    return arg2;
}

// 原函式 6116
U32 indirect6116(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(48);
    store<U32>(arg1, 40, 4436140u);
    value2 = arg1 + 40u;
    word0 = value2;
    word1 = arg1 + 32u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4437700u);
    value2 = arg1 + 24u;
    word0 = value2;
    word1 = arg1 + 16u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 8, 4439260u);
    value2 = arg1 + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
    clientmem::popframe(arg1, 48);
    return arg2;
}

// 原函式 6151
void indirect6151(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4454200u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4454340u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4454480u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4455000u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 6193
void indirect6193(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4455760u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4455900u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4456040u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4456560u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 6229
void indirect6229(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4457120u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4457260u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4457400u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4457920u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 6243
void indirect6243(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(6370976u, 0);
    input = load<U32>(6370968u, 0);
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
        value3 = load<U32>(6370976u, 0);
    }
    store<U32>(6370968u, 0, 0u);
    freeblock(value3);
    clientmem::popframe(frame, 16);
}

// 原函式 6265
void indirect6265(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(6370948u, 0);
    input = load<U32>(6370940u, 0);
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
        value3 = load<U32>(6370948u, 0);
    }
    store<U32>(6370940u, 0, 0u);
    freeblock(value3);
    clientmem::popframe(frame, 16);
}

// 原函式 6268
void indirect6268(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4458460u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4458600u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4458740u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4459260u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 6287
void indirect6287(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(6370920u, 0);
    input = load<U32>(6370912u, 0);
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
        value3 = load<U32>(6370920u, 0);
    }
    store<U32>(6370912u, 0, 0u);
    freeblock(value3);
    clientmem::popframe(frame, 16);
}

// 原函式 6301
void indirect6301(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4459620u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4459760u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4459900u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4460420u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 6328
void indirect6328(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4460620u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4460760u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4460900u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4461420u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 6354
void indirect6354(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4461580u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4461720u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4461860u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4462380u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 6381
void indirect6381(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(6370820u, 0);
    input = load<U32>(6370812u, 0);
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
        value3 = load<U32>(6370820u, 0);
    }
    store<U32>(6370812u, 0, 0u);
    freeblock(value3);
    clientmem::popframe(frame, 16);
}

// 原函式 6465
void indirect6465(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4465700u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4465840u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4465980u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4466500u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 6483
void indirect6483(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(6370784u, 0);
    input = load<U32>(6370776u, 0);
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
        value3 = load<U32>(6370784u, 0);
    }
    store<U32>(6370776u, 0, 0u);
    freeblock(value3);
    clientmem::popframe(frame, 16);
}

// 原函式 6504
void indirect6504(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(6370756u, 0);
    input = load<U32>(6370748u, 0);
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
        value3 = load<U32>(6370756u, 0);
    }
    store<U32>(6370748u, 0, 0u);
    freeblock(value3);
    clientmem::popframe(frame, 16);
}

// 原函式 6536
void indirect6536(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4467820u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4467960u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4468100u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4468620u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 6537
void indirect6537(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4460600u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4461560u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4462520u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4467800u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 6556
void indirect6556(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(6370728u, 0);
    input = load<U32>(6370720u, 0);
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
        value3 = load<U32>(6370728u, 0);
    }
    store<U32>(6370720u, 0, 0u);
    freeblock(value3);
    clientmem::popframe(frame, 16);
}

// 原函式 6564
void indirect6564(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4468800u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4468940u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4469080u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4469600u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 6603
void indirect6603(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4470200u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4470340u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4470480u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4471000u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 6642
void indirect6642(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4471540u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4471680u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4471820u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4472340u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 6678
void indirect6678(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4472880u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4473020u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4473160u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4473680u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 6710
void indirect6710(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4474040u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4474180u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4474320u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4474840u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 6736
void indirect6736(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4475040u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4475180u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4475320u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4475840u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 6762
void indirect6762(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4476000u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4476140u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4476280u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4476800u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 6871
void indirect6871(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4480120u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4480260u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4480400u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4480920u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 6940
void indirect6940(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4482240u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4482380u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4482520u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4483040u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 6941
void indirect6941(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4475020u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4475980u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4476940u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4482220u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 6967
void indirect6967(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 24, 4483220u);
    value2 = arg1 + 24u;
    word0 = value2;
    value3 = arg1 + 16u;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4483360u);
    word0 = value2;
    word1 = value3;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 24, 4483500u);
    word0 = value2;
    word1 = arg2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg1, 16, 4484020u);
    word0 = value3;
    word1 = arg1 + 8u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg1, 32);
}

// 原函式 6972
void indirect6972(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, word0, word1;
    U32 word2;
    frame = clientmem::pushframe(32);
    if (!load<U32>(input, 4)) goto done2;
    store<U32>(frame, 24, input);
    store<U32>(frame, 8, 4436120u);
    value2 = frame + 8u;
    word0 = value2;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    if (!(reinterpret_cast<U32(*)(U32, U32)>(word2)(word0, (frame + 24u)))) goto done2;
    if (!load<U32>(input, 8)) goto done2;
    store<U32>(frame, 12, input);
    value3 = frame + 20u;
    store<U32>(frame, 8, value3);
    store<U32>(frame, 24, 4453700u);
    value2 = frame + 24u;
    word0 = value2;
    value4 = frame + 8u;
    word1 = value4;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(frame, 8, input);
    store<U32>(frame, 12, value3);
    store<U32>(frame, 24, 4471300u);
    word0 = value2;
    word1 = value4;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 6993
void indirect6993(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1;
    input = load<U32>(6302888u, 0);
    if (input) {
        do {
            value3 = load<U32>(input, 0);
            value1 = load<U32>(input, 32);
            word0 = value1;
            value2 = input + 16u;
            if (word0 == value2) {
                word0 = load<U32>(value2, 0) + 16u;
                goto done5;
            }
            if (value1) {
                value2 = value1;
                word0 = load<U32>(value2, 0) + 20u;
            done5:;
                value1 = word0;
                word0 = value2;
                word1 = load<U32>(value1, 0);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            freeblock(input);
            input = value3;
        } while (input);
    }
    input = load<U32>(6302880u, 0);
    store<U32>(6302880u, 0, 0u);
    if (input) {
        freeblock(input);
    }
}

// 原函式 6995
void indirect6995(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1;
    input = load<U32>(6302860u, 0);
    if (input) {
        do {
            value3 = load<U32>(input, 0);
            value1 = load<U32>(input, 32);
            word0 = value1;
            value2 = input + 16u;
            if (word0 == value2) {
                word0 = load<U32>(value2, 0) + 16u;
                goto done5;
            }
            if (value1) {
                value2 = value1;
                word0 = load<U32>(value2, 0) + 20u;
            done5:;
                value1 = word0;
                word0 = value2;
                word1 = load<U32>(value1, 0);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            freeblock(input);
            input = value3;
        } while (input);
    }
    input = load<U32>(6302852u, 0);
    store<U32>(6302852u, 0, 0u);
    if (input) {
        freeblock(input);
    }
}

// 原函式 7018
void indirect7018(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 frame = 0, word0, word1, word2, word3;
    F32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    F32 value13 = 0, real3;
    frame = clientmem::pushframe(144);
    value8 = load<F32>(arg6, 0);
    value7 = load<F32>(arg5, 0);
    value9 = load<F32>(arg4, 0);
    value11 = load<F32>(arg3, 0);
    arg2 = load<U32>(arg2, 0);
    buffers845((frame + 72u), (arg1 + 4u));
    word0 = load<U32>(frame, 72);
    word1 = load<U32>(5189020u, 0);
    if (word0 != (word1 + load<U32>(5189032u, 0))) {
        arg3 = load<U32>(frame, 76);
        arg4 = frame + 64u;
        store<F32>(arg4, 0, value7);
        store<F32>(frame, 68, value8);
        store<F32>(frame, 60, value8);
        store<F32>(frame, 56, value7);
        word0 = load<U32>(arg3, 40);
        arg1 = load<U32>(word0, 120);
        word0 = arg1;
        word1 = load<U32>(arg1, 0);
        word1 = load<U32>(word1, 16);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        word0 = frame + 32u;
        word1 = arg1;
        word2 = frame + 56u;
        word3 = load<U32>(arg1, 0);
        word3 = load<U32>(word3, 8);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        store<U64>(frame, 24, load<U64>(arg2, 16));
        store<U64>(frame, 16, load<U64>(arg2, 8));
        store<U64>(frame, 8, load<U64>(arg2, 0));
        value10 = load<F32>(frame, 32);
        store<U8>(arg2, 48, 1u);
        value12 = load<F32>(arg2, 20);
        value8 = load<F32>(arg2, 4);
        value10 = (value11 + value7) - value10;
        value7 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value12 + ((value8 * value10) + (value9 * value7))));
        value13 = load<F32>(arg2, 16);
        value11 = load<F32>(arg2, 0);
        real3 = value9;
        value9 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value13 + ((value11 * value10) + (real3 * value9))));
        value10 = value12 * 0.0f;
        store<F32>(arg2, 12, (value10 + (value7 + (value8 * 0.0f))));
        value12 = value13 * 0.0f;
        store<F32>(arg2, 8, (value12 + (value9 + (value11 * 0.0f))));
        store<F32>(arg2, 4, (value10 + (value8 + (value7 * 0.0f))));
        store<F32>(arg2, 0, (value12 + (value11 + (value9 * 0.0f))));
        word0 = load<U32>(arg3, 40);
        arg1 = load<U32>(word0, 120);
        word0 = arg1;
        word1 = load<U32>(arg1, 0);
        word1 = load<U32>(word1, 16);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        store<U64>(frame, 88, load<U64>(arg4, 0));
        value7 = load<F32>(frame, 60);
        store<F32>(frame, 136, value7);
        value8 = load<F32>(frame, 56);
        store<F32>(frame, 132, value8);
        store<F32>(frame, 120, value7);
        store<F32>(frame, 116, value8);
        store<U64>(frame, 80, load<U64>(frame, 56));
        store<U32>(frame, 104, arg2);
        store<U64>(frame, 96, 0ull);
        store<U64>(frame, 124, 0ull);
        store<U64>(frame, 108, 0ull);
        word0 = arg1;
        word1 = frame + 80u;
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        store<U64>(arg2, 16, load<U64>(frame, 24));
        store<U64>(arg2, 8, load<U64>(frame, 16));
        store<U64>(arg2, 0, load<U64>(frame, 8));
        store<U8>(arg2, 48, 1u);
    }
    clientmem::popframe(frame, 144);
}

// 原函式 7027
void indirect7027(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(6368952u, 0);
    if (input == 6368936u) {
        word0 = load<U32>(6368936u, 0) + 16u;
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
    store<U32>(6368920u, 0, 0u);
    freeblock(load<U32>(6368928u, 0));
}

// 原函式 7028
void indirect7028(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0, word1;
    input = load<U32>(6368900u, 0);
    value1 = load<U32>(6368892u, 0);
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
        input = load<U32>(6368900u, 0);
    }
    store<U32>(6368892u, 0, 0u);
    freeblock(input);
}

// 原函式 7030
void indirect7030(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1;
    input = 6365700u;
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
    } while (word0 != 6364320u);
}

// 原函式 7031
void indirect7031(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    word0 = browserhooks398(6364280u);
    input = load<U32>(6364244u, 0);
    store<U32>(6364244u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    textview{6364212u}.release();
    textview{6364160u}.release();
    textview{6364100u}.release();
    value1 = load<U32>(6364068u, 0);
    if (value1) {
        store<U32>(value1, 0, (load<U32>(value1, 0) - 1u));
        input = load<U32>(6364076u, 0);
        value2 = load<U32>(6364072u, 0);
        if (value2) {
            store<U32>(value2, 8, input);
            input = load<U32>(6364076u, 0);
            goto done7;
        }
        store<U32>(value1, 4, input);
    done7:;
        store<U32>((input ? (input + 4u) : (value1 + 8u)), 0u, value2);
        store<U64>(6364068u, 0, 0ull);
        store<U32>(6364076u, 0, 0u);
    }
}

// 原函式 7041
U32 indirect7041(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0;
    frame = clientmem::pushframe(16);
    if (U32(load<U8>(arg2, 1)) > 7u) goto done2;
    arg2 = U32(load<U16>(arg2, 0));
    clientstate::ensurediscovery();
    value3 = 1u;
    if (!(arg2 & 255u)) goto done2;
    value4 = arg2 >> 8;
    if (value4 > 7u) goto done2;
    if (value4 ? 0u : U32((arg2 & 255u) == 1u)) goto done2;
    store<U16>(frame, 8, arg2);
    word0 = load<U32>(arg1, 0);
    value3 = load<U32>(word0, 20);
    store<U16>(frame, 6, arg2);
    value3 = U32((reinterpret_cast<U32(*)(U32, U32)>(value3)(arg1, (frame + 6u))) < 5u);
done2:;
    clientmem::popframe(frame, 16);
    return value3;
}

// 原函式 7042
U32 indirect7042(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, word0;
    frame = clientmem::pushframe(16);
    value2 = load<U16>(arg2, 0);
    store<U16>(frame, 8, value2);
    word0 = load<U32>(arg1, 0);
    value4 = load<U32>(word0, 20);
    store<U16>(frame, 6, value2);
    arg2 = 0u;
    if ((reinterpret_cast<U32(*)(U32, U32)>(value4)(arg1, (frame + 6u))) < 5u) goto done2;
    if (!load<U8>(5662554u, 0)) goto done2;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done2;
    if (load<U8>(arg1, 128)) goto done2;
    arg1 = value2 >> 8;
    if (arg1 > 7u) goto done2;
    if (clientstate::discoveryinit::get()) goto done5;
    clientstate::discoveryinit::set(1u);
    if (clientstate::discoveryloaded::get()) goto done5;
    strings394();
    clientstate::discoveryloaded::set(1u);
done5:;
    value2 = value2 & 255u;
    if (!value2) goto done2;
    arg2 = U32(U32(value2 != 1u) | U32(arg1 != 0u));
done2:;
    clientmem::popframe(frame, 16);
    return arg2;
}

// 原函式 7044
void indirect7044(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0;
    frame = clientmem::pushframe(32);
    if (load<U8>(arg2, 0)) {
        value4 = load<U16>(arg2, 0);
        store<U16>(frame, 16, value4);
        word0 = load<U32>(arg1, 0);
        value5 = load<U32>(word0, 36);
        store<U16>(frame, 6, value4);
        if (!(reinterpret_cast<U32(*)(U32, U32)>(value5)(arg1, (frame + 6u)))) goto done2;
    }
    if (!load<U8>(5662554u, 0)) goto done2;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done2;
    if (load<U8>(arg1, 128)) goto done2;
    if (!arg3) {
        store<U16>(arg2, 0, 0u);
        value4 = 0u;
    }
    if (load<U8>(arg1, 44)) {
        store<U8>(arg1, 44, 0u);
    }
    if (load<U8>(arg1, 56)) {
        store<U8>(arg1, 56, 0u);
    }
    value5 = 0u;
    store<U32>(arg1, 64, 0u);
    if (!(value4 & 255u)) {
        arg2 = U32(load<U16>(arg2, 0));
        store<U32>(arg1, 28, 0u);
        store<U16>(arg1, 24, arg2);
        word0 = 0u;
        goto done9;
    }
    arg2 = load<U16>(arg2, 0);
    store<U16>(frame, 8, arg2);
    word0 = load<U32>(arg1, 0);
    value4 = load<U32>(word0, 20);
    store<U16>(frame, 4, arg2);
    word0 = reinterpret_cast<U32(*)(U32, U32)>(value4)(arg1, (frame + 4u));
    if (arg3 == 4294967295u) goto done11;
    value4 = load<U32>(arg1, 28);
    if (!value4) goto done12;
    if (U32(load<U8>(arg1, 24)) != (arg2 & 255u)) goto done12;
    if (U32(load<U8>(arg1, 25)) != (arg2 >> 8)) goto done12;
    arg3 = value4 + (arg3 * 5u);
    word0 = arg3 - urem(arg3, 5u);
    goto done11;
done12:;
    word0 = arg3 * 5u;
done11:;
    arg3 = word0;
    store<U16>(arg1, 24, arg2);
    store<U32>(arg1, 28, arg3);
    value5 = U32(U32(load<U8>(arg1, 44)) != 0u);
    word0 = U32(load<U8>(arg1, 128)) != 0u;
done9:;
    arg3 = word0;
    if (!(arg2 & 255u)) goto done2;
    if (arg3) goto done2;
    if (value5) goto done2;
    store<U16>(frame, 24, arg2);
    word0 = load<U32>(arg1, 0);
    arg3 = load<U32>(word0, 20);
    store<U16>(frame, 2, arg2);
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(arg3)(arg1, (frame + 2u));
    arg3 = load<U32>(arg1, 28);
    if (arg2 < arg3) {
        store<U32>(arg1, 28, arg2);
        word0 = arg2;
        goto done13;
    }
    word0 = arg3;
done13:;
    if (word0 > 4u) goto done2;
    store<U32>(arg1, 28, 0u);
    store<U16>(arg1, 24, 0u);
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 7047
void indirect7047(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, word0;
    frame = clientmem::pushframe(16);
    recordwriters2474(input);
    if (!load<U8>(input, 24)) goto done2;
    if (load<U8>(input, 128)) goto done2;
    if (load<U8>(input, 44)) goto done2;
    value1 = load<U16>(input, 24);
    store<U16>(frame, 8, value1);
    word0 = load<U32>(input, 0);
    value3 = load<U32>(word0, 20);
    store<U16>(frame, 6, value1);
    value1 = reinterpret_cast<U32(*)(U32, U32)>(value3)(input, (frame + 6u));
    value3 = load<U32>(input, 28);
    if (value1 < value3) {
        store<U32>(input, 28, value1);
        word0 = value1;
        goto done3;
    }
    word0 = value3;
done3:;
    if (word0 > 4u) goto done2;
    store<U32>(input, 28, 0u);
    store<U16>(input, 24, 0u);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 7054
void indirect7054(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0, word1;
    value4 = load<U32>(6303272u, 0);
    if (value4) {
        value2 = load<U32>(6303260u, 0);
        do {
            if (S32(U32(load<S8>((value2 + value3), 0u))) < 0) goto done4;
            value1 = load<U32>(6303264u, 0) + (value3 << 5);
            input = load<U32>(value1, 24);
            word0 = input;
            value1 = value1 + 8u;
            if (word0 == value1) {
                word0 = load<U32>(value1, 0) + 16u;
                goto done5;
            }
            if (!input) goto done4;
            value1 = input;
            word0 = load<U32>(value1, 0) + 20u;
        done5:;
            input = word0;
            word0 = value1;
            word1 = load<U32>(input, 0);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            value2 = load<U32>(6303260u, 0);
            value4 = load<U32>(6303272u, 0);
        done4:;
            ++value3;
            word0 = value3;
        } while (word0 != value4);
        freeblock(value2);
        store<U32>(6303260u, 0, 4432144u);
        store<U32>(6303264u, 0, 0u);
        store<U32>(6303268u, 0, 0u);
        store<U32>(6303272u, 0, 0u);
        store<U32>(6303276u, 0, 0u);
    }
}

// 原函式 7072
void indirect7072(U32 input) {
    U32 word0, word1;
    input = load<U32>(6561852u, 0);
    store<U32>(6561852u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
}

// 原函式 7082
void indirect7082(U32 input) {
    U32 word0, word1;
    input = load<U32>(6560116u, 0);
    store<U32>(6560116u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
}

// 原函式 7140
void indirect7140(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(6562148u, 0);
    input = load<U32>(6562140u, 0);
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
        value3 = load<U32>(6562148u, 0);
    }
    store<U32>(6562140u, 0, 0u);
    freeblock(value3);
    clientmem::popframe(frame, 16);
}

// 原函式 7157
void indirect7157(U32 arg1, U32 arg2) {
    U32 value2 = 0, word2;
    F32 value3 = 0, value4 = 0, real1;
    arg1 = load<U32>(arg1, 0);
    value2 = load<U32>(arg2, 0);
    real1 = load<F32>(arg2, 8);
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 12);
    value3 = reinterpret_cast<F32(*)(U32, F32)>(word2)(value2, real1);
    value2 = load<U32>(arg1, 0);
    store<F32>(value2, 0, (value3 + load<F32>(value2, 0)));
    arg1 = load<U32>(arg1, 4);
    value3 = load<F32>(arg2, 8);
    value4 = load<F32>(arg1, 0);
    store<F32>(arg1, 0, (U32(value3 > value4) ? value3 : value4));
}

// 原函式 7160
void indirect7160(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, word0, word1, word2;
    F32 value4 = 0, real0, real1;
    frame = clientmem::pushframe(32);
    arg1 = load<U32>(arg1, 0);
    word0 = load<U32>(arg1, 0);
    value4 = load<F32>(word0, 0);
    value2 = load<U32>(arg1, 4);
    if (load<U32>(value2, 0) < 2u) goto done2;
    switch ((U32(load<U8>(value2, 28)) - 1u)) {
        case 0: goto done5;
        case 1: goto done3;
        case 2: goto done4;
        default: goto done2;
    }
done5:;
    real1 = load<F32>(value2, 16);
    value4 = value4 + ((real1 - load<F32>(arg2, 8)) * 0.5f);
    goto done2;
done4:;
    real1 = load<F32>(value2, 16);
    value4 = value4 + (real1 - load<F32>(arg2, 8));
    goto done2;
done3:;
    word2 = load<U32>(arg1, 8);
    real0 = value4 - (0.0f - load<F32>(word2, 0));
    real0 = real0 - (load<F32>(arg2, 8) * 0.5f);
    value4 = real0 + (load<F32>(value2, 16) * 0.5f);
done2:;
    word1 = load<U32>(arg1, 12);
    store<U32>(frame, 8, load<U32>(word1, 0));
    word0 = load<U32>(arg1, 16);
    value2 = load<U32>(word0, 0);
    store<F32>(frame, 16, value4);
    store<U32>(frame, 12, value2);
    store<F32>(frame, 20, load<F32>(arg2, 8));
    store<U8>(frame, 26, U32(load<U8>(arg2, 14)));
    store<U16>(frame, 24, U32(load<U16>(arg2, 12)));
    value2 = load<U32>(arg2, 0);
    word0 = value2;
    word1 = frame + 8u;
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    value2 = load<U32>(arg2, 0);
    real1 = load<F32>(arg2, 8);
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 12);
    value4 = reinterpret_cast<F32(*)(U32, F32)>(word2)(value2, real1);
    arg1 = load<U32>(arg1, 16);
    store<F32>(arg1, 0, (value4 + load<F32>(arg1, 0)));
    clientmem::popframe(frame, 32);
}

// 原函式 7165
void indirect7165(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(6562120u, 0);
    input = load<U32>(6562112u, 0);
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
        value3 = load<U32>(6562120u, 0);
    }
    store<U32>(6562112u, 0, 0u);
    freeblock(value3);
    clientmem::popframe(frame, 16);
}

// 原函式 7172
U32 indirect7172(U32 arg1, F32 arg2) {
    U32 value2 = 0, word0, word1;
    if (load<U8>(5716229u, 0)) {
        clientstate::ensurediscovery();
        if (clientstate::discoveryactive::get()) {
            word0 = load<U32>(arg1, 1276) + 5662400u;
            if (U32(load<U8>(word0, 0)) > 99u) goto done3;
        }
        store<U8>(5716229u, 0, 0u);
    }
    if (!(!load<U8>(arg1, 1300))) {
    done3:;
        word1 = load<U32>(arg1, 0);
        word1 = load<U32>(word1, 72);
        value2 = reinterpret_cast<U32(*)(U32)>(word1)(arg1);
    }
    return value2;
}

// 原函式 7173
void indirect7173(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(6561956u, 0);
    input = load<U32>(6561948u, 0);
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
        value3 = load<U32>(6561956u, 0);
    }
    store<U32>(6561948u, 0, 0u);
    freeblock(value3);
    clientmem::popframe(frame, 16);
}

// 原函式 7174
void indirect7174(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(6561936u, 0);
    input = load<U32>(6561928u, 0);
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
        value3 = load<U32>(6561936u, 0);
    }
    store<U32>(6561928u, 0, 0u);
    freeblock(value3);
    clientmem::popframe(frame, 16);
}

// 原函式 7175
void indirect7175(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(6561916u, 0);
    input = load<U32>(6561908u, 0);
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
        value3 = load<U32>(6561916u, 0);
    }
    store<U32>(6561908u, 0, 0u);
    freeblock(value3);
    clientmem::popframe(frame, 16);
}

// 原函式 7178
U32 indirect7178(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0, word1, word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(16);
    store<U32>(input, 0, 4558244u);
    value4 = load<U32>((input + 1296u), 0u);
    value1 = load<U32>((input + 1288u), 0u);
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
        value4 = load<U32>(input, 1296);
    }
    store<U32>(input, 1288, 0u);
    freeblock(value4);
    store<U32>(input, 0, 4558328u);
    word0 = owners370((input + 640u));
    word0 = owners370((input + 8u));
    clientmem::popframe(frame, 16);
    return input;
}

// 原函式 7346
void indirect7346(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1;
    value1 = load<U32>(5704476u, 0);
    input = load<U32>(5704468u, 0);
    if (input) {
        value3 = value1 + (input << 7);
        do {
            if (load<U8>(value1, 120)) {
                input = load<U32>(value1, 112);
                word0 = input;
                value2 = value1 + 96u;
                if (word0 == value2) {
                    word0 = load<U32>(value2, 0) + 16u;
                    goto done6;
                }
                if (input) {
                    value2 = input;
                    word0 = load<U32>(input, 0) + 20u;
                done6:;
                    input = word0;
                    word0 = value2;
                    word1 = load<U32>(input, 0);
                    reinterpret_cast<void(*)(U32)>(word1)(word0);
                }
                store<U32>(value1, 80, 0u);
                freeblock(load<U32>(value1, 88));
            }
            input = load<U32>(value1, 24);
            store<U32>(value1, 24, 0u);
            if (input) {
                word0 = input;
                word1 = load<U32>(input, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            value1 = value1 + 128u;
            word0 = value1;
        } while (word0 != value3);
        value1 = load<U32>(5704476u, 0);
    }
    store<U32>(5704468u, 0, 0u);
    freeblock(value1);
}

// 原函式 7454
void indirect7454(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(32);
    value3 = load<U32>(arg2, 20);
    if (value3) {
        arg2 = load<U32>(arg2, 28);
        value3 = arg2 + (value3 << 2);
        arg1 = load<U32>(arg1, 0);
        value5 = load<U32>(arg1, 4);
        arg1 = load<U32>(arg1, 0);
        value7 = load<U64>(4428616u, 0);
        do {
            value4 = load<U32>(arg2, 0);
            store<U32>(frame, 12, value5);
            store<U32>(frame, 8, arg1);
            value4 = load<U32>(arg1, 8) + (value4 * 924u);
            value6 = load<U8>(value4, 920);
            if (value6 == 255u) goto done2;
            store<U32>(frame, 16, (frame + 8u));
            store<U64>(frame, 24, value7);
            word0 = frame + 16u;
            word1 = value4;
            word2 = load<U32>(((frame + 24u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            arg2 = arg2 + 4u;
            word0 = arg2;
        } while (word0 != value3);
    }
    clientmem::popframe(frame, 32);
    return;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 7456
void indirect7456(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(32);
    value3 = load<U32>(arg2, 20);
    if (value3) {
        arg2 = load<U32>(arg2, 28);
        value3 = arg2 + (value3 << 2);
        word0 = load<U32>(arg1, 0);
        arg1 = load<U32>(word0, 0);
        value5 = arg1 + 100u;
        value7 = load<U64>(4428616u, 0);
        do {
            value4 = load<U32>(arg2, 0);
            store<U32>(frame, 12, value5);
            store<U32>(frame, 8, arg1);
            value4 = load<U32>(arg1, 8) + (value4 * 924u);
            value6 = load<U8>(value4, 920);
            if (value6 == 255u) goto done2;
            store<U32>(frame, 16, (frame + 8u));
            store<U64>(frame, 24, value7);
            word0 = frame + 16u;
            word1 = value4;
            word2 = load<U32>(((frame + 24u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            arg2 = arg2 + 4u;
            word0 = arg2;
        } while (word0 != value3);
    }
    clientmem::popframe(frame, 32);
    return;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 7458
void indirect7458(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(6340736u, 0);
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

// 原函式 7477
F32 indirect7477(U32 input) {
    U32 word1;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 8);
    return reinterpret_cast<F32(*)(U32)>(word1)(input);
}

// 原函式 7494
void indirect7494(U32 input) {
    U32 word0, word1;
    input = load<U32>(6344240u, 0);
    store<U32>(6344240u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    input = load<U32>(6344236u, 0);
    store<U32>(6344236u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    input = load<U32>(6344232u, 0);
    store<U32>(6344232u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    input = load<U32>(6344228u, 0);
    store<U32>(6344228u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    input = load<U32>(6344224u, 0);
    store<U32>(6344224u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
}

// 原函式 7510
void indirect7510(U32 input) {
    U32 word0, word1;
    input = load<U32>(6344264u, 0);
    store<U32>(6344264u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
}

// 原函式 7633
void indirect7633(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(6313728u, 0);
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

// 原函式 7642
void indirect7642(U32 input) {
    U32 word0, word1;
    input = load<U32>(6310692u, 0);
    store<U32>(6310692u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
}

// 原函式 7655
void indirect7655(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(6363736u, 0);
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

// 原函式 7656
void indirect7656(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(6363724u, 0);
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

// 原函式 7659
void indirect7659(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(6363748u, 0);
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

// 原函式 7664
void indirect7664(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(6363760u, 0);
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

// 原函式 7668
void indirect7668(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(6307636u, 0);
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

// 原函式 7675
void indirect7675(U32 input) {
    U32 word0, word1;
    input = load<U32>(6363792u, 0);
    store<U32>(6363792u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    input = load<U32>(6363788u, 0);
    store<U32>(6363788u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    input = load<U32>(6363784u, 0);
    store<U32>(6363784u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    input = load<U32>(6363780u, 0);
    store<U32>(6363780u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    input = load<U32>(6363776u, 0);
    store<U32>(6363776u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
}

// 原函式 7690
U32 indirect7690() {
    U32 value0 = 0, value1 = 0, value2 = 0, value3 = 0, word0, word1;
    if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
        paths451();
        store<U8>(6243840u, 0, 1u);
    }
    if (load<U8>(6241332u, 0)) {
        value0 = load<U32>(6241340u, 0);
        word0 = value0;
        word1 = load<U32>(value0, 0);
        word1 = load<U32>(word1, 36);
        if (reinterpret_cast<U32(*)(U32)>(word1)(word0)) goto done3;
    }
    clientstate::ensurediscovery();
    value0 = 0u;
    if (!clientstate::discoveryactive::get()) {
        return 0u;
    }
    value1 = 1u;
    do {
        word0 = load<U32>((((((value1 & 255u) * 10u) + (value0 & 255u)) << 2) + 5650824u), 0u);
        value2 = S32((word0 - equippedcount(value1, value0))) > 0;
        if (value2) goto done3;
        ++value0;
        value3 = (value0 & 255u) == 10u;
        value0 = value3 ? 0u : value0;
        value1 = value1 + value3;
        word0 = value1;
    } while ((word0 & 255u) < 119u);
done3:;
    return value2;
}

// 原函式 7706
void indirect7706(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0, word1, word2, word3;
    arg2 = clientmem::pushframe(16);
    store<U32>(arg2, 8, 4520888u);
    word0 = arg1;
    arg1 = arg2 + 8u;
    word1 = arg1;
    word2 = arg3;
    word3 = load<U32>(arg1, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg2, 16);
}

// 原函式 7707
void indirect7707(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0, word1, word2, word3;
    arg2 = clientmem::pushframe(32);
    store<U32>(arg2, 24, 4520868u);
    word0 = arg1;
    arg1 = arg2 + 24u;
    word1 = arg1;
    word2 = arg3;
    word3 = load<U32>(arg1, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg2, 16, 4520908u);
    arg1 = arg2 + 16u;
    word0 = arg1;
    word1 = arg2 + 8u;
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg2, 32);
}

// 原函式 7708
void indirect7708(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg2 = clientmem::pushframe(48);
    store<U32>(arg2, 40, 4520808u);
    value3 = arg2 + 40u;
    word0 = value3;
    word1 = arg2 + 32u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg2, 24, 4520828u);
    value3 = arg2 + 24u;
    word0 = value3;
    word1 = arg2 + 16u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg2, 8, 4520848u);
    word0 = arg1;
    arg1 = arg2 + 8u;
    word1 = arg1;
    word2 = arg3;
    word3 = load<U32>(arg1, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg2, 48);
}

// 原函式 7709
void indirect7709(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0, word1, word2, word3;
    arg2 = clientmem::pushframe(16);
    store<U32>(arg2, 8, 4520788u);
    word0 = arg1;
    arg1 = arg2 + 8u;
    word1 = arg1;
    word2 = arg3;
    word3 = load<U32>(arg1, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg2, 16);
}

// 原函式 7710
void indirect7710(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg2 = clientmem::pushframe(32);
    store<U32>(arg2, 24, 4520728u);
    value3 = arg2 + 24u;
    word0 = value3;
    word1 = arg2 + 16u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg2, 8, 4520768u);
    word0 = arg1;
    arg1 = arg2 + 8u;
    word1 = arg1;
    word2 = arg3;
    word3 = load<U32>(arg1, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg2, 32);
}

// 原函式 7714
void indirect7714(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg2 = clientmem::pushframe(48);
    store<U32>(arg2, 40, 4520628u);
    value3 = arg2 + 40u;
    word0 = value3;
    word1 = arg2 + 32u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg2, 24, 4520708u);
    word0 = arg1;
    arg1 = arg2 + 24u;
    word1 = arg1;
    word2 = arg3;
    word3 = load<U32>(arg1, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg2, 16, 4520928u);
    arg1 = arg2 + 16u;
    word0 = arg1;
    word1 = arg2 + 8u;
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg2, 48);
}

// 原函式 7715
void indirect7715(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg2 = clientmem::pushframe(32);
    store<U32>(arg2, 24, 4520528u);
    value3 = arg2 + 24u;
    word0 = value3;
    word1 = arg2 + 16u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg2, 8, 4520608u);
    word0 = arg1;
    arg1 = arg2 + 8u;
    word1 = arg1;
    word2 = arg3;
    word3 = load<U32>(arg1, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg2, 32);
}

// 原函式 7716
void indirect7716(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0, word1, word2, word3;
    arg2 = clientmem::pushframe(16);
    store<U32>(arg2, 8, 4520508u);
    word0 = arg1;
    arg1 = arg2 + 8u;
    word1 = arg1;
    word2 = arg3;
    word3 = load<U32>(arg1, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg2, 16);
}

// 原函式 7720
void indirect7720(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, word0, word1, word2, word3;
    arg2 = clientmem::pushframe(32);
    store<U32>(arg2, 24, 4520208u);
    value3 = arg2 + 24u;
    word0 = value3;
    value4 = arg2 + 16u;
    word1 = value4;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg2, 24, 4520348u);
    word0 = value3;
    word1 = value4;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg2, 24, 4520488u);
    word0 = arg1;
    word1 = value3;
    word2 = arg3;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg2, 16, 4521008u);
    word0 = value4;
    word1 = arg2 + 8u;
    word2 = load<U32>(value4, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg2, 32);
}

// 原函式 7721
void indirect7721(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0, word1, word2, word3;
    arg2 = clientmem::pushframe(16);
    store<U32>(arg2, 8, 4520188u);
    word0 = arg1;
    arg1 = arg2 + 8u;
    word1 = arg1;
    word2 = arg3;
    word3 = load<U32>(arg1, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg2, 16);
}

// 原函式 7727
void indirect7727(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg2 = clientmem::pushframe(48);
    store<U32>(arg2, 40, 4520008u);
    value3 = arg2 + 40u;
    word0 = value3;
    word1 = arg2 + 32u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg2, 24, 4520168u);
    word0 = arg1;
    arg1 = arg2 + 24u;
    word1 = arg1;
    word2 = arg3;
    word3 = load<U32>(arg1, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(arg2, 16, 4521148u);
    arg1 = arg2 + 16u;
    word0 = arg1;
    word1 = arg2 + 8u;
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    clientmem::popframe(arg2, 48);
}

// 原函式 7728
void indirect7728(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg2 = clientmem::pushframe(32);
    store<U32>(arg2, 24, 4519768u);
    value3 = arg2 + 24u;
    word0 = value3;
    word1 = arg2 + 16u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(arg2, 8, 4519988u);
    word0 = arg1;
    arg1 = arg2 + 8u;
    word1 = arg1;
    word2 = arg3;
    word3 = load<U32>(arg1, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    clientmem::popframe(arg2, 32);
}

// 原函式 7729
U32 indirect7729() {
    U32 value0 = 0, word1;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done4;
    if (load<U32>(5662388u, 0) < 2u) goto done4;
    value0 = 1u;
    if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
        paths451();
        store<U8>(6243840u, 0, 1u);
    }
    if (!load<U8>(6241332u, 0)) goto done4;
    value0 = load<U32>(6241340u, 0);
    word1 = load<U32>(value0, 0);
    word1 = load<U32>(word1, 28);
    value0 = reinterpret_cast<U32(*)(U32)>(word1)(value0) ^ 1u;
done4:;
    return value0;
}

// 原函式 7730
void indirect7730(U32 arg1, U32 arg2) {
    U32 word0, word1;
    word0 = load<U32>(arg2, 0);
    word1 = load<U32>(arg1, 4);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
}

// 原函式 7733
U32 indirect7733() {
    U32 value0 = 0, word0, word1;
    if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
        paths451();
        store<U8>(6243840u, 0, 1u);
    }
    if (load<U8>(6241332u, 0)) {
        value0 = load<U32>(6241340u, 0);
        word1 = load<U32>(value0, 0);
        word1 = load<U32>(word1, 64);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(value0);
        goto done3;
    }
    word0 = 0u;
done3:;
    return word0;
}

// 原函式 7737
void indirect7737(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    input = load<U32>(6258180u, 0);
    if (!input) goto done2;
    value1 = load<U32>(input, 4);
    store<U32>(input, 4, (value1 - 1u));
    if (value1 != 1u) goto done2;
    word0 = input;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done2:;
    input = load<U32>(6258176u, 0);
    store<U32>(6258176u, 0, 0u);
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

// 原函式 7742
void indirect7742(U32 arg1, U32 arg2) {
    U32 word0, word1, word2, word4;
    F32 real3;
    word0 = arg1;
    word1 = 0u;
    word2 = arg2;
    real3 = 0.0f;
    word4 = load<U32>(arg1, 0);
    word4 = load<U32>(word4, 36);
    reinterpret_cast<void(*)(U32, U32, U32, F32)>(word4)(word0, word1, word2, real3);
}

// 原函式 7745
void indirect7745(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(6363856u, 0);
    if (input == 6363840u) {
        word0 = load<U32>(6363840u, 0) + 16u;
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
    store<U32>(6363824u, 0, 0u);
    freeblock(load<U32>(6363832u, 0));
}

// 原函式 7746
void indirect7746(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(6363804u, 0);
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

// 原函式 7750
F32 indirect7750(U32 input) {
    U32 value1 = 0, word1;
    F32 value2 = 0;
    F64 decimal0;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 8);
    value2 = reinterpret_cast<F32(*)(U32)>(word1)(input);
    value1 = U32(load<U8>(input, 5));
    if (load<U8>(input, 6)) {
        decimal0 = load<F64>(((value1 << 3) + 4422848u), 0u);
        decimal0 = powerof(decimal0, 3.0);
        goto done2;
    }
    decimal0 = load<F64>(((value1 << 3) + 444352u), 0u);
done2:;
    return (F32((decimal0 * F64(value2))));
}

// 原函式 7751
void indirect7751(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, word0, word1, word2;
    U64 value10 = 0;
    frame = clientmem::pushframe(16);
    value10 = load<U64>(4429136u, 0);
    value4 = 5582744u;
    do {
        value7 = value4 - 640u;
        input = value4;
        do {
            value8 = input + 4294967232u;
            if (load<U8>(value8, 56)) {
                value2 = input - 12u;
                value1 = load<U32>(value2, 0);
                store<U32>(value2, 0, 0u);
                if (value1) {
                    word0 = value1;
                    word1 = load<U32>(value1, 0);
                    word1 = load<U32>(word1, 4);
                    reinterpret_cast<void(*)(U32)>(word1)(word0);
                }
                value6 = input + 4294967232u;
                value2 = load<U32>((value6 + 48u), 0u);
                input = load<U32>(value6, 40);
                if (input) {
                    value9 = value2 + (input << 5);
                    do {
                        value1 = load<U32>(value2, 8);
                        value5 = load<U32>(value2, 0);
                        if (value5) {
                            input = value1;
                            if (!(value5 & 1u)) goto branch9;
                            input = load<U8>(value1, 52);
                            if (!(input != 255u)) goto branch10;
                            store<U64>(frame, 8, value10);
                            word0 = frame;
                            word1 = value1 + 4u;
                            word2 = load<U32>(((frame + 8u) + (input << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch10:;
                            store<U8>(value1, 52, 255u);
                            input = value1 + 56u;
                        branch9:;
                            if (!((value5 - 1u) & 536870911u)) goto branch11;
                            value1 = value1 + (value5 * 56u);
                        repeat12:;
                            value5 = load<U8>(input, 52);
                            if (!(value5 != 255u)) goto branch13;
                            store<U64>(frame, 8, value10);
                            word0 = frame;
                            word1 = input + 4u;
                            word2 = load<U32>(((frame + 8u) + (value5 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch13:;
                            store<U8>(input, 52, 255u);
                            value5 = load<U8>(input, 108);
                            if (!(value5 != 255u)) goto branch14;
                            store<U64>(frame, 8, value10);
                            word0 = frame;
                            word1 = input + 60u;
                            word2 = load<U32>(((frame + 8u) + (value5 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch14:;
                            store<U8>(input, 108, 255u);
                            input = input + 112u;
                            if (input != value1) goto repeat12;
                        branch11:;
                            value1 = load<U32>(value2, 8);
                        }
                        store<U32>(value2, 0, 0u);
                        freeblock(value1);
                        value2 = value2 + 32u;
                        word0 = value2;
                    } while (word0 != value9);
                    value2 = load<U32>(value6, 48);
                }
                store<U32>(value6, 40, 0u);
                freeblock(value2);
            }
            input = value8;
            word0 = input;
        } while (word0 != value7);
        value4 = value4 - 1144u;
        store<U32>(value4, 172, 0u);
        freeblock(load<U32>(value4, 180));
        store<U8>(value4, 8, 0u);
        store<U8>(value4, 170, 0u);
    } while (value4 != 5485504u);
    clientmem::popframe(frame, 16);
}

// 原函式 7782
U32 indirect7782() {
    U32 value0 = 0, value1 = 0, value2 = 0, value3 = 0, word0, word1;
    if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
        paths451();
        store<U8>(6243840u, 0, 1u);
    }
    if (load<U8>(6241332u, 0)) {
        value0 = load<U32>(6241340u, 0);
        word0 = value0;
        word1 = load<U32>(value0, 0);
        word1 = load<U32>(word1, 32);
        if (reinterpret_cast<U32(*)(U32)>(word1)(word0)) goto done3;
    }
    clientstate::ensurediscovery();
    value0 = 0u;
    if (!clientstate::discoveryactive::get()) {
        return 0u;
    }
    value1 = 1u;
    do {
        word0 = load<U32>((((((value1 & 255u) * 10u) + (value0 & 255u)) << 2) + 5650824u), 0u);
        value2 = S32((word0 - equippedcount(value1, value0))) > 0;
        if (value2) goto done3;
        ++value0;
        value3 = (value0 & 255u) == 10u;
        value0 = value3 ? 0u : value0;
        value1 = value1 + value3;
        word0 = value1;
    } while ((word0 & 255u) < 119u);
done3:;
    return value2;
}

// 原函式 7787
U32 indirect7787() {
    U32 value0 = 0, word0, word1;
    if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
        paths451();
        store<U8>(6243840u, 0, 1u);
    }
    if (load<U8>(6241332u, 0)) {
        value0 = load<U32>(6241340u, 0);
        word1 = load<U32>(value0, 0);
        word1 = load<U32>(word1, 56);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(value0);
        goto done3;
    }
    word0 = 0u;
done3:;
    return word0;
}

// 原函式 7798
void indirect7798(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, frame = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 value15 = 0, word0, word1, word2;
    U64 value16 = 0, value17 = 0, value18 = 0, value19 = 0, wide0;
    F64 value20 = 0, decimal0, decimal1, decimal2;
    F32 value21 = 0, value22 = 0, real1;
    frame = clientmem::pushframe(80);
    value22 = load<F32>(arg3, 0);
    store<U64>(arg1, 4, 0ull);
    value10 = load<U32>(arg2, 4);
    if (value10) {
        value3 = 4u;
        do {
            arg3 = value3;
            value3 = arg3 << 1;
        } while (arg3 < value10);
        value11 = allocblock((arg3 << 4));
        store<U32>(arg1, 8, value11);
        store<U32>(arg1, 4, arg3);
        store<U32>(arg1, 0, value10);
        value4 = load<U32>(arg2, 12);
        value3 = 0u;
        if ((value10 - 1u) >= 3u) {
            value8 = value10 & 4294967292u;
            do {
                value6 = value3 << 4;
                value7 = value11 + value6;
                value9 = value4 + value6;
                store<U64>(value7, 0, load<U64>(value9, 0));
                store<U64>(value7, 8, load<U64>(value9, 8));
                value7 = value6 | 16u;
                value9 = value11 + value7;
                value7 = value4 + value7;
                store<U64>(value9, 8, load<U64>(value7, 8));
                store<U64>(value9, 0, load<U64>(value7, 0));
                value7 = value6 | 32u;
                value9 = value11 + value7;
                value7 = value4 + value7;
                store<U64>(value9, 8, load<U64>(value7, 8));
                store<U64>(value9, 0, load<U64>(value7, 0));
                value6 = value6 | 48u;
                value7 = value11 + value6;
                value6 = value4 + value6;
                store<U64>(value7, 8, load<U64>(value6, 8));
                store<U64>(value7, 0, load<U64>(value6, 0));
                value3 = value3 + 4u;
                word0 = value3;
            } while (word0 != value8);
        }
        value6 = value10 & 3u;
        word0 = value6;
        if (!word0) goto done2;
        do {
            value8 = value3 << 4;
            value7 = value11 + value8;
            value8 = value4 + value8;
            store<U64>(value7, 0, load<U64>(value8, 0));
            store<U64>(value7, 8, load<U64>(value8, 8));
            ++value3;
            ++value13;
            word0 = value13;
        } while (word0 != value6);
        goto done2;
    }
    store<U32>(arg1, 0, 0u);
    arg3 = 0u;
done2:;
    value3 = load<U32>(arg2, 16);
    if (!value3) goto branch8;
    value9 = load<U32>(arg2, 24);
    value14 = value9 + (value3 << 4);
    value15 = frame + 76u;
repeat9:;
    if (!load<U8>(6553272u, 0)) {
        store<U32>(6553252u, 0, 4557408u);
        store<U32>(frame, 72, 623u);
        store<U32>(frame, 68, 6u);
        store<U32>(frame, 64, 373199u);
        store<U32>(frame, 60, 624u);
        store<U32>(frame, 56, 6u);
        store<U32>(frame, 52, 396547u);
        store<U32>(frame, 48, 625u);
        store<U32>(frame, 44, 5u);
        store<U32>(frame, 40, 384368u);
        store<U32>(frame, 36, 626u);
        store<U32>(frame, 32, 6u);
        store<U32>(frame, 28, 370138u);
        store<U32>(frame, 24, 627u);
        store<U32>(frame, 20, 6u);
        store<U32>(frame, 16, 384271u);
        store<U32>(6553256u, 0, 0u);
        store<U32>(6553260u, 0, 0u);
        store<U32>(6553268u, 0, 0u);
        store<U32>(6553264u, 0, 0u);
        owners2561((frame + 16u), value15);
        store<U8>(6553272u, 0, 1u);
    }
    word0 = load<U32>(value9, 4);
    arg2 = load<U8>(value9, 11);
    word1 = arg2;
    arg2 = S32(S8(arg2)) < 0;
    value6 = arg2 ? word0 : word1;
    value4 = value6;
    word0 = value4;
    word0 = load<U32>(value9, 0);
    value7 = arg2 ? word0 : value9;
    value3 = value7;
    word0 = value3;
    value8 = value6;
    word0 = value8;
    if (word0 < 4u) goto done11;
    value3 = value7;
    arg2 = value6;
    value4 = arg2;
    value8 = value4 - 4u;
    word0 = value8;
    if (!(word0 & 4u)) {
        arg2 = load<U32>(value7, 0) * 1540483477u;
        value4 = (((arg2 >> 24) ^ arg2) * 1540483477u) ^ (value6 * 1540483477u);
        value3 = value7 + 4u;
        arg2 = value8;
    }
    if (value8 < 4u) goto done11;
    do {
        value8 = load<U32>(value3, 4) * 1540483477u;
        word0 = ((value8 >> 24) ^ value8) * 1540483477u;
        value8 = load<U32>(value3, 0) * 1540483477u;
        value4 = word0 ^ (((((value8 >> 24) ^ value8) * 1540483477u) ^ (value4 * 1540483477u)) * 1540483477u);
        value3 = value3 + 8u;
        arg2 = arg2 - 8u;
        value8 = arg2;
        word0 = value8;
    } while (arg2 > 3u);
done11:;
    switch ((value8 - 1u)) {
        case 0: goto done15;
        case 1: goto done16;
        case 2: goto done17;
        default: goto done14;
    }
done17:;
    value4 = (U32(load<U8>(value3, 2)) << 16) ^ value4;
done16:;
    value4 = (U32(load<U8>(value3, 1)) << 8) ^ value4;
done15:;
    value4 = (value4 ^ U32(load<U8>(value3, 0))) * 1540483477u;
done14:;
    arg2 = ((value4 >> 13) ^ value4) * 1540483477u;
    value16 = (U64(((arg2 >> 15) ^ arg2))) * 3432918353ull;
    value16 = (value16 >> (32ull & 63)) ^ value16;
    value18 = (value16 & 127ull) * 72340172838076673ull;
    value4 = U32(value16) >> 7;
    value3 = 0u;
    value8 = load<U32>(6553256u, 0);
    value13 = load<U32>(6553252u, 0);
    arg2 = load<U32>(6553264u, 0);
    if (!value6) {
    repeat23:;
        value12 = arg2 & value4;
        value17 = load<U64>((value13 + value12), 0u);
        value16 = value17 ^ value18;
        value16 = ((value16 ^ 18446744073709551615ull) & (value16 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value16)) {
            do {
                value4 = ((U32(U64(__builtin_ctzg(value16, 64))) >> 3) + value12) & arg2;
                word1 = value4;
                if ((load<U64>((value8 + (word1 * 12u)), 0u)) < 4294967296ull) goto done21;
                value16 = (value16 - 1ull) & value16;
                wide0 = value16;
            } while (!U32(!wide0));
        }
        word0 = ((value17 & ((value17 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
        if (word0) goto done20;
        value3 = value3 + 8u;
        value4 = value3 + value12;
        goto repeat23;
    }
repeat26:;
    value12 = arg2 & value4;
    value17 = load<U64>((value13 + value12), 0u);
    value16 = value17 ^ value18;
    value16 = ((value16 ^ 18446744073709551615ull) & (value16 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value16)) {
        do {
            value4 = ((U32(U64(__builtin_ctzg(value16, 64))) >> 3) + value12) & arg2;
            value19 = load<U64>((value8 + (value4 * 12u)), 0u);
            if ((U32((value19 >> (32ull & 63)))) == value6) {
                if (!comparebytes(U32(value19), value7, value6)) goto done21;
            }
            value16 = (value16 - 1ull) & value16;
            wide0 = value16;
        } while (wide0 != 0ull);
    }
    word0 = ((value17 & ((value17 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done20;
    value3 = value3 + 8u;
    value4 = value3 + value12;
    goto repeat26;
done21:;
    if (arg2 == value4) goto done20;
    word0 = frame + 16u;
    real1 = value22;
    word2 = load<U32>((value8 + (value4 * 12u)), 8u);
    reinterpret_cast<void(*)(U32, F32)>(word2)(word0, real1);
    arg2 = load<U32>(frame, 24);
    word0 = arg2;
    value3 = load<U32>(frame, 16);
    word1 = value3;
    if (!(!word1)) {
        value7 = value3 << 4;
        value8 = (value3 - 1u) & 268435455u;
        value13 = value8 + 1u;
        value6 = value13 & 3u;
        word0 = value6;
        if (!word0) {
            value21 = 0.0f;
            word0 = arg2;
            goto done30;
        }
        value12 = value6 << 4;
        value4 = 0u;
        value21 = 0.0f;
        value3 = arg2;
        do {
            value21 = F32((load<F64>(value3, 8) + F64(value21)));
            value3 = value3 + 16u;
            ++value4;
            word0 = value4;
        } while (word0 != value6);
        word0 = arg2 + value12;
    done30:;
        value3 = word0;
        value6 = arg2 + value7;
        if (value8 <= 2u) goto done19;
        do {
            decimal0 = load<F64>(value3, 56);
            decimal1 = load<F64>(value3, 40);
            decimal2 = load<F64>(value3, 24);
            value21 = F32((decimal0 + (F64((F32((decimal1 + (F64((F32((decimal2 + (F64((F32((load<F64>(value3, 8) + F64(value21))))))))))))))))));
            value3 = value3 + 64u;
            word0 = value3;
        } while (word0 != value6);
        goto done19;
    done20:;
        store<U32>(frame, 4, value7);
        store<U32>(frame, 0, value6);
        browserhooks436(394988u, frame);
        __builtin_trap();
    done19:;
        value20 = F64((load<F32>(value9, 12) / value21));
        value4 = 0u;
        value3 = arg2;
        value7 = value13 & 7u;
        if (value7) {
            do {
                store<F64>(value3, 8, (load<F64>(value3, 8) * value20));
                value3 = value3 + 16u;
                ++value4;
                word0 = value4;
            } while (word0 != value7);
        }
        if (value8 >= 7u) {
            do {
                store<F64>(value3, 8, (load<F64>(value3, 8) * value20));
                store<F64>(value3, 24, (load<F64>(value3, 24) * value20));
                store<F64>(value3, 40, (load<F64>(value3, 40) * value20));
                store<F64>(value3, 56, (load<F64>(value3, 56) * value20));
                store<F64>(value3, 72, (load<F64>(value3, 72) * value20));
                store<F64>(value3, 88, (load<F64>(value3, 88) * value20));
                store<F64>(value3, 104, (load<F64>(value3, 104) * value20));
                store<F64>(value3, 120, (load<F64>(value3, 120) * value20));
                value3 = value3 + 128u;
                word0 = value3;
            } while (word0 != value6);
        }
        value4 = value10;
        do {
            value10 = value4 + 1u;
            word0 = value10;
            if (word0 > arg3) {
                value3 = arg3 ? (arg3 << 1) : 4u;
                do {
                    arg3 = value3;
                    value3 = arg3 << 1;
                } while (arg3 < value10);
                word0 = allocblock((arg3 << 4));
                value3 = copymemory(word0, value11, (value4 << 4));
                freeblock(value11);
                store<U32>(arg1, 8, value3);
                store<U32>(arg1, 4, arg3);
                value11 = value3;
            }
            value3 = value11 + (value4 << 4);
            store<U64>(value3, 0, load<U64>(arg2, 0));
            store<U64>(value3, 8, load<U64>(arg2, 8));
            value4 = value10;
            arg2 = arg2 + 16u;
            word0 = arg2;
        } while (word0 != value6);
        store<U32>(arg1, 0, value10);
        word0 = load<U32>(frame, 24);
    }
    arg2 = word0;
    store<U32>(frame, 16, 0u);
    freeblock(arg2);
    value9 = value9 + 16u;
    word0 = value9;
    if (word0 != value14) goto repeat9;
branch8:;
    clientmem::popframe(frame, 80);
}

// 原函式 7808
void indirect7808(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    value1 = load<U32>(input, 96);
    word0 = value1;
    value2 = input + 80u;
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
    store<U32>(input, 68, 0u);
    freeblock(load<U32>(input, 76));
    store<U32>(input, 4, 0u);
    store<U32>(input, 0, 4553628u);
    freeblock(load<U32>(input, 12));
    freeblock(input);
}

// 原函式 7809
U32 indirect7809(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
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
    store<U32>(input, 68, 0u);
    freeblock(load<U32>(input, 76));
    store<U32>(input, 4, 0u);
    store<U32>(input, 0, 4553628u);
    freeblock(load<U32>(input, 12));
    return input;
}

// 原函式 7814
void indirect7814(U32 input) {
    U32 word0, word1, word2;
    word0 = input;
    input = load<U32>(4643872u, 0);
    word1 = input;
    word2 = load<U32>(input, 0);
    word2 = load<U32>(word2, 52);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
}

// 原函式 7819
void indirect7819(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1;
    arg1 = load<U32>(arg2, 12);
    store<U32>(arg2, 12, 0u);
    if (arg1) {
        freeblock(owners2575(arg1));
    }
    arg1 = load<U32>(arg2, 8);
    value3 = load<U32>(arg2, 0);
    if (value3) {
        value2 = arg1;
        if (value3 & 1u) {
            value2 = load<U32>(arg1, 0);
            store<U32>(arg1, 0, 0u);
            if (value2) {
                word0 = value2;
                word1 = load<U32>(value2, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            value2 = arg1 + 4u;
        }
        if ((value3 - 1u) & 1073741823u) {
            value3 = arg1 + (value3 << 2);
            do {
                arg1 = load<U32>(value2, 0);
                store<U32>(value2, 0, 0u);
                if (arg1) {
                    word0 = arg1;
                    word1 = load<U32>(arg1, 0);
                    word1 = load<U32>(word1, 4);
                    reinterpret_cast<void(*)(U32)>(word1)(word0);
                }
                arg1 = load<U32>(value2, 4);
                store<U32>(value2, 4, 0u);
                if (arg1) {
                    word0 = arg1;
                    word1 = load<U32>(arg1, 0);
                    word1 = load<U32>(word1, 4);
                    reinterpret_cast<void(*)(U32)>(word1)(word0);
                }
                value2 = value2 + 8u;
                word0 = value2;
            } while (word0 != value3);
        }
        arg1 = load<U32>(arg2, 8);
    }
    store<U32>(arg2, 0, 0u);
    freeblock(arg1);
}

// 原函式 7875
void indirect7875(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0, word1;
    word1 = load<U32>(arg1, 0);
    word1 = load<U32>(word1, 64);
    word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg1);
}

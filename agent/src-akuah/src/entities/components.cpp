#include "functions.hpp"

// 原函式 1225
U32 components1225(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, word0, word1;
    store<U8>(5662554u, 0, 0u);
    value5 = input + 1760u;
    value9 = input + 1504u;
    do {
        value5 = value5 - 4u;
        value7 = load<U32>(value5, 0);
        store<U32>(value5, 0, 0u);
        if (value7) {
            value2 = value7 + 208896u;
            do {
                value3 = value2;
                value2 = value3 - 408u;
                recyclecomponents(value2);
                value4 = value3 - 404u;
                value1 = value4;
                word0 = value1;
                do {
                    store<U32>(value1, 0, 0u);
                    value1 = load<U32>(value1, 8);
                    word0 = value1;
                } while (word0 != value4);
                value10 = value3 - 364u;
                value1 = load<U32>(value10, 0);
                if (value1) {
                    store<U32>(value1, 0, (load<U32>(value1, 0) - 1u));
                    value6 = value3 - 408u;
                    value4 = load<U32>(value6, 52);
                    value8 = load<U32>(value6, 48);
                    if (value8) {
                        store<U32>(value8, 8, value4);
                        value4 = load<U32>(value6, 52);
                        goto done7;
                    }
                    store<U32>(value1, 4, value4);
                done7:;
                    store<U32>((value4 ? (value4 + 4u) : (value1 + 8u)), 0u, value8);
                    store<U32>(value10, 0, 0u);
                    store<U32>(value6, 48, 0u);
                    store<U32>(value6, 52, 0u);
                }
                value8 = value3 - 376u;
                value1 = load<U32>(value8, 0);
                if (value1) {
                    store<U32>(value1, 0, (load<U32>(value1, 0) - 1u));
                    value3 = value3 - 408u;
                    value4 = load<U32>(value3, 40);
                    value6 = load<U32>(value3, 36);
                    if (value6) {
                        store<U32>(value6, 8, value4);
                        value4 = load<U32>(value3, 40);
                        goto done10;
                    }
                    store<U32>(value1, 4, value4);
                done10:;
                    store<U32>((value4 ? (value4 + 4u) : (value1 + 8u)), 0u, value6);
                    store<U32>(value8, 0, 0u);
                    store<U32>(value3, 36, 0u);
                    store<U32>(value3, 40, 0u);
                }
                value1 = load<U32>(value2, 20);
                store<U32>(value1, 8, load<U32>(value2, 24));
                store<U32>(load<U32>(value2, 24), 4u, value1);
                value1 = load<U32>(value2, 8);
                store<U32>(value1, 8, load<U32>(value2, 12));
                store<U32>(load<U32>(value2, 12), 4u, value1);
            } while (value2 != value7);
            freeblock(value7);
        }
    } while (value5 != value9);
    value3 = load<U32>((input + 1488u), 0u);
    if (value3) {
        value4 = load<U32>((input + 1480u), 0u);
        value2 = load<U32>(input, 1476);
        value1 = 0u;
        if (value3 != 1u) {
            value5 = value3 & 1u;
            value7 = value3 & 4294967294u;
            do {
                if (S32(U32(load<S8>((value1 + value2), 0u))) >= 0) {
                    value3 = value4 + (value1 << 4);
                    value6 = load<U32>(value3, 8);
                    store<U32>(value6, 8, load<U32>(value3, 12));
                    store<U32>(load<U32>(value3, 12), 4u, value6);
                }
                value3 = value1 | 1u;
                if (S32(U32(load<S8>((value2 + value3), 0u))) >= 0) {
                    value3 = value4 + (value3 << 4);
                    value6 = load<U32>(value3, 8);
                    store<U32>(value6, 8, load<U32>(value3, 12));
                    store<U32>(load<U32>(value3, 12), 4u, value6);
                }
                value1 = value1 + 2u;
                word0 = value1;
            } while (word0 != value7);
            if (!value5) goto done13;
        }
        if (S32(U32(load<S8>((value1 + value2), 0u))) < 0) goto done13;
        value1 = value4 + (value1 << 4);
        value3 = load<U32>(value1, 8);
        store<U32>(value3, 8, load<U32>(value1, 12));
        store<U32>(load<U32>(value1, 12), 4u, value3);
    done13:;
        freeblock(value2);
        store<U32>((input + 1496u), 0u, 0u);
        store<U32>(input, 1488, 0u);
        store<U64>(input, 1480, 0ull);
        store<U32>(input, 1476, 4432080u);
    }
    value1 = load<U32>((input + 1468u), 0u);
    if (value1) {
        do {
            store<U64>(value1, 0, 0ull);
            value2 = load<U32>(value1, 8);
            store<U32>(value1, 8, 0u);
            value1 = value2;
        } while (value1);
    }
    store<U64>(input, 1464, 0ull);
    store<U32>((input + 1472u), 0u, 0u);
    value1 = load<U32>((input + 1456u), 0u);
    if (value1) {
        do {
            store<U64>(value1, 0, 0ull);
            value2 = load<U32>(value1, 8);
            store<U32>(value1, 8, 0u);
            value1 = value2;
        } while (value1);
    }
    store<U64>(input, 1452, 0ull);
    store<U32>((input + 1460u), 0u, 0u);
    value1 = load<U32>((input + 1416u), 0u);
    value2 = load<U32>(input, 1408);
    if (value2) {
        value3 = value1 + (value2 << 4);
        do {
            value2 = load<U32>(value1, 8);
            if (!value2) goto done24;
            value4 = load<U32>(value2, 4);
            store<U32>(value2, 4, (value4 - 1u));
            if (value4) goto done24;
            word0 = value2;
            word1 = load<U32>(value2, 0);
            word1 = load<U32>(word1, 8);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            indirect419(value2);
        done24:;
            value1 = value1 + 16u;
            word0 = value1;
        } while (word0 != value3);
        value1 = load<U32>(input, 1416);
    }
    store<U32>(input, 1408, 0u);
    freeblock(value1);
    value1 = load<U32>(input, 1388);
    store<U32>(input, 1388, 0u);
    if (value1) {
        freeblock(indirect2282(value1));
    }
    value1 = load<U32>((input + 1380u), 0u);
    if (value1) {
        do {
            store<U64>(value1, 0, 0ull);
            value2 = load<U32>(value1, 8);
            store<U32>(value1, 8, 0u);
            value1 = value2;
        } while (value1);
    }
    store<U64>(input, 1376, 0ull);
    store<U32>((input + 1384u), 0u, 0u);
    value1 = load<U32>((input + 1368u), 0u);
    if (value1) {
        do {
            store<U64>(value1, 0, 0ull);
            value2 = load<U32>(value1, 8);
            store<U32>(value1, 8, 0u);
            value1 = value2;
        } while (value1);
    }
    store<U64>(input, 1364, 0ull);
    store<U32>((input + 1372u), 0u, 0u);
    value1 = load<U32>((input + 1356u), 0u);
    if (value1) {
        do {
            store<U64>(value1, 0, 0ull);
            value2 = load<U32>(value1, 8);
            store<U32>(value1, 8, 0u);
            value1 = value2;
        } while (value1);
    }
    store<U64>(input, 1352, 0ull);
    value4 = 0u;
    store<U32>(input, 1332, 0u);
    store<U32>((input + 1360u), 0u, 0u);
    freeblock((load<U32>((input + 1340u), 0u)));
    value3 = load<U32>((input + 1304u), 0u);
    if (!value3) goto done32;
    value2 = load<U32>((input + 1312u), 0u);
    value1 = value2;
    word0 = value1;
    value5 = value3 & 7u;
    if (value5) {
        value1 = value2;
        do {
            freeblock(load<U32>(value1, 0));
            value1 = value1 + 4u;
            ++value4;
            word0 = value4;
        } while (word0 != value5);
    }
    if (((value3 - 1u) & 1073741823u) < 7u) goto done32;
    value2 = value2 + (value3 << 2);
    do {
        freeblock(load<U32>(value1, 0));
        freeblock(load<U32>(value1, 4));
        freeblock(load<U32>(value1, 8));
        freeblock(load<U32>(value1, 12));
        freeblock(load<U32>(value1, 16));
        freeblock(load<U32>(value1, 20));
        freeblock(load<U32>(value1, 24));
        freeblock(load<U32>(value1, 28));
        value1 = value1 + 32u;
        word0 = value1;
    } while (word0 != value2);
done32:;
    value4 = 0u;
    store<U32>((input + 1316u), 0u, 0u);
    freeblock((load<U32>((input + 1324u), 0u)));
    store<U32>(input, 1304, 0u);
    freeblock(load<U32>(input, 1312));
    store<U32>(input, 1288, 0u);
    freeblock((load<U32>((input + 1296u), 0u)));
    value3 = load<U32>((input + 1260u), 0u);
    if (!value3) goto done36;
    value2 = load<U32>((input + 1268u), 0u);
    value1 = value2;
    word0 = value1;
    value5 = value3 & 7u;
    if (value5) {
        value1 = value2;
        do {
            freeblock(load<U32>(value1, 0));
            value1 = value1 + 4u;
            ++value4;
            word0 = value4;
        } while (word0 != value5);
    }
    if (((value3 - 1u) & 1073741823u) < 7u) goto done36;
    value2 = value2 + (value3 << 2);
    do {
        freeblock(load<U32>(value1, 0));
        freeblock(load<U32>(value1, 4));
        freeblock(load<U32>(value1, 8));
        freeblock(load<U32>(value1, 12));
        freeblock(load<U32>(value1, 16));
        freeblock(load<U32>(value1, 20));
        freeblock(load<U32>(value1, 24));
        freeblock(load<U32>(value1, 28));
        value1 = value1 + 32u;
        word0 = value1;
    } while (word0 != value2);
done36:;
    value4 = 0u;
    store<U32>((input + 1272u), 0u, 0u);
    freeblock((load<U32>((input + 1280u), 0u)));
    store<U32>(input, 1260, 0u);
    freeblock(load<U32>(input, 1268));
    store<U32>(input, 1244, 0u);
    freeblock((load<U32>((input + 1252u), 0u)));
    store<U32>(input, 1232, 0u);
    freeblock((load<U32>((input + 1240u), 0u)));
    store<U32>(input, 1220, 0u);
    freeblock((load<U32>((input + 1228u), 0u)));
    value3 = load<U32>((input + 1192u), 0u);
    if (!value3) goto done40;
    value2 = load<U32>((input + 1200u), 0u);
    value1 = value2;
    word0 = value1;
    value5 = value3 & 7u;
    if (value5) {
        value1 = value2;
        do {
            freeblock(load<U32>(value1, 0));
            value1 = value1 + 4u;
            ++value4;
            word0 = value4;
        } while (word0 != value5);
    }
    if (((value3 - 1u) & 1073741823u) < 7u) goto done40;
    value2 = value2 + (value3 << 2);
    do {
        freeblock(load<U32>(value1, 0));
        freeblock(load<U32>(value1, 4));
        freeblock(load<U32>(value1, 8));
        freeblock(load<U32>(value1, 12));
        freeblock(load<U32>(value1, 16));
        freeblock(load<U32>(value1, 20));
        freeblock(load<U32>(value1, 24));
        freeblock(load<U32>(value1, 28));
        value1 = value1 + 32u;
        word0 = value1;
    } while (word0 != value2);
done40:;
    value4 = 0u;
    store<U32>((input + 1204u), 0u, 0u);
    freeblock((load<U32>((input + 1212u), 0u)));
    store<U32>(input, 1192, 0u);
    freeblock(load<U32>(input, 1200));
    store<U32>(input, 1176, 0u);
    freeblock((load<U32>((input + 1184u), 0u)));
    store<U32>(input, 1164, 0u);
    freeblock((load<U32>((input + 1172u), 0u)));
    store<U32>(input, 1152, 0u);
    freeblock((load<U32>((input + 1160u), 0u)));
    store<U32>(input, 1140, 0u);
    freeblock((load<U32>((input + 1148u), 0u)));
    value3 = load<U32>((input + 1112u), 0u);
    if (!value3) goto done44;
    value2 = load<U32>((input + 1120u), 0u);
    value1 = value2;
    word0 = value1;
    value5 = value3 & 7u;
    if (value5) {
        value1 = value2;
        do {
            freeblock(load<U32>(value1, 0));
            value1 = value1 + 4u;
            ++value4;
            word0 = value4;
        } while (word0 != value5);
    }
    if (((value3 - 1u) & 1073741823u) < 7u) goto done44;
    value2 = value2 + (value3 << 2);
    do {
        freeblock(load<U32>(value1, 0));
        freeblock(load<U32>(value1, 4));
        freeblock(load<U32>(value1, 8));
        freeblock(load<U32>(value1, 12));
        freeblock(load<U32>(value1, 16));
        freeblock(load<U32>(value1, 20));
        freeblock(load<U32>(value1, 24));
        freeblock(load<U32>(value1, 28));
        value1 = value1 + 32u;
        word0 = value1;
    } while (word0 != value2);
done44:;
    store<U32>((input + 1124u), 0u, 0u);
    freeblock((load<U32>((input + 1132u), 0u)));
    store<U32>(input, 1112, 0u);
    freeblock(load<U32>(input, 1120));
    store<U32>(input, 1096, 0u);
    freeblock((load<U32>((input + 1104u), 0u)));
    if (load<U32>((input + 1084u), 0u)) {
        freeblock(load<U32>(input, 1072));
        store<U32>((input + 1092u), 0u, 0u);
        store<U32>(input, 1084, 0u);
        store<U64>((input + 1076u), 0u, 0ull);
        store<U32>(input, 1072, 4432096u);
    }
    value3 = load<U32>((input + 1044u), 0u);
    if (!value3) goto done49;
    value2 = load<U32>((input + 1052u), 0u);
    value1 = value2;
    word0 = value1;
    value5 = value3 & 7u;
    if (value5) {
        value4 = 0u;
        value1 = value2;
        do {
            freeblock(load<U32>(value1, 0));
            value1 = value1 + 4u;
            ++value4;
            word0 = value4;
        } while (word0 != value5);
    }
    if (((value3 - 1u) & 1073741823u) < 7u) goto done49;
    value2 = value2 + (value3 << 2);
    do {
        freeblock(load<U32>(value1, 0));
        freeblock(load<U32>(value1, 4));
        freeblock(load<U32>(value1, 8));
        freeblock(load<U32>(value1, 12));
        freeblock(load<U32>(value1, 16));
        freeblock(load<U32>(value1, 20));
        freeblock(load<U32>(value1, 24));
        freeblock(load<U32>(value1, 28));
        value1 = value1 + 32u;
        word0 = value1;
    } while (word0 != value2);
done49:;
    store<U32>((input + 1056u), 0u, 0u);
    freeblock((load<U32>((input + 1064u), 0u)));
    store<U32>(input, 1044, 0u);
    freeblock(load<U32>(input, 1052));
    store<U32>(input, 1028, 0u);
    freeblock((load<U32>((input + 1036u), 0u)));
    if (load<U32>(input, 1016)) {
        freeblock(load<U32>(input, 1004));
        store<U32>((input + 1024u), 0u, 0u);
        store<U32>(input, 1016, 0u);
        store<U64>(input, 1008, 0ull);
        store<U32>(input, 1004, 4432096u);
    }
    value3 = load<U32>(input, 976);
    if (!value3) goto done54;
    value2 = load<U32>(input, 984);
    value1 = value2;
    word0 = value1;
    value5 = value3 & 7u;
    if (value5) {
        value4 = 0u;
        value1 = value2;
        do {
            freeblock(load<U32>(value1, 0));
            value1 = value1 + 4u;
            ++value4;
            word0 = value4;
        } while (word0 != value5);
    }
    if (((value3 - 1u) & 1073741823u) < 7u) goto done54;
    value2 = value2 + (value3 << 2);
    do {
        freeblock(load<U32>(value1, 0));
        freeblock(load<U32>(value1, 4));
        freeblock(load<U32>(value1, 8));
        freeblock(load<U32>(value1, 12));
        freeblock(load<U32>(value1, 16));
        freeblock(load<U32>(value1, 20));
        freeblock(load<U32>(value1, 24));
        freeblock(load<U32>(value1, 28));
        value1 = value1 + 32u;
        word0 = value1;
    } while (word0 != value2);
done54:;
    store<U32>(input, 988, 0u);
    freeblock(load<U32>(input, 996));
    store<U32>(input, 976, 0u);
    freeblock(load<U32>(input, 984));
    store<U32>(input, 960, 0u);
    freeblock(load<U32>(input, 968));
    store<U32>(input, 948, 0u);
    freeblock(load<U32>(input, 956));
    if (load<U32>(input, 936)) {
        freeblock(load<U32>(input, 924));
        store<U32>(input, 944, 0u);
        store<U32>(input, 936, 0u);
        store<U64>(input, 928, 0ull);
        store<U32>(input, 924, 4432096u);
    }
    value3 = load<U32>(input, 896);
    if (!value3) goto done59;
    value2 = load<U32>(input, 904);
    value1 = value2;
    word0 = value1;
    value5 = value3 & 7u;
    if (value5) {
        value4 = 0u;
        value1 = value2;
        do {
            freeblock(load<U32>(value1, 0));
            value1 = value1 + 4u;
            ++value4;
            word0 = value4;
        } while (word0 != value5);
    }
    if (((value3 - 1u) & 1073741823u) < 7u) goto done59;
    value2 = value2 + (value3 << 2);
    do {
        freeblock(load<U32>(value1, 0));
        freeblock(load<U32>(value1, 4));
        freeblock(load<U32>(value1, 8));
        freeblock(load<U32>(value1, 12));
        freeblock(load<U32>(value1, 16));
        freeblock(load<U32>(value1, 20));
        freeblock(load<U32>(value1, 24));
        freeblock(load<U32>(value1, 28));
        value1 = value1 + 32u;
        word0 = value1;
    } while (word0 != value2);
done59:;
    store<U32>(input, 908, 0u);
    freeblock(load<U32>(input, 916));
    store<U32>(input, 896, 0u);
    freeblock(load<U32>(input, 904));
    store<U32>(input, 880, 0u);
    freeblock(load<U32>(input, 888));
    if (load<U32>(input, 868)) {
        freeblock(load<U32>(input, 856));
        store<U32>(input, 876, 0u);
        store<U32>(input, 868, 0u);
        store<U64>(input, 860, 0ull);
        store<U32>(input, 856, 4432096u);
    }
    value3 = load<U32>(input, 828);
    if (!value3) goto done64;
    value2 = load<U32>(input, 836);
    value1 = value2;
    word0 = value1;
    value5 = value3 & 7u;
    if (value5) {
        value4 = 0u;
        value1 = value2;
        do {
            freeblock(load<U32>(value1, 0));
            value1 = value1 + 4u;
            ++value4;
            word0 = value4;
        } while (word0 != value5);
    }
    if (((value3 - 1u) & 1073741823u) < 7u) goto done64;
    value2 = value2 + (value3 << 2);
    do {
        freeblock(load<U32>(value1, 0));
        freeblock(load<U32>(value1, 4));
        freeblock(load<U32>(value1, 8));
        freeblock(load<U32>(value1, 12));
        freeblock(load<U32>(value1, 16));
        freeblock(load<U32>(value1, 20));
        freeblock(load<U32>(value1, 24));
        freeblock(load<U32>(value1, 28));
        value1 = value1 + 32u;
        word0 = value1;
    } while (word0 != value2);
done64:;
    value4 = 0u;
    store<U32>(input, 840, 0u);
    freeblock(load<U32>(input, 848));
    store<U32>(input, 828, 0u);
    freeblock(load<U32>(input, 836));
    store<U32>(input, 812, 0u);
    freeblock(load<U32>(input, 820));
    store<U32>(input, 800, 0u);
    freeblock(load<U32>(input, 808));
    value3 = load<U32>(input, 772);
    if (!value3) goto done68;
    value2 = load<U32>(input, 780);
    value1 = value2;
    word0 = value1;
    value5 = value3 & 7u;
    if (value5) {
        value1 = value2;
        do {
            freeblock(load<U32>(value1, 0));
            value1 = value1 + 4u;
            ++value4;
            word0 = value4;
        } while (word0 != value5);
    }
    if (((value3 - 1u) & 1073741823u) < 7u) goto done68;
    value2 = value2 + (value3 << 2);
    do {
        freeblock(load<U32>(value1, 0));
        freeblock(load<U32>(value1, 4));
        freeblock(load<U32>(value1, 8));
        freeblock(load<U32>(value1, 12));
        freeblock(load<U32>(value1, 16));
        freeblock(load<U32>(value1, 20));
        freeblock(load<U32>(value1, 24));
        freeblock(load<U32>(value1, 28));
        value1 = value1 + 32u;
        word0 = value1;
    } while (word0 != value2);
done68:;
    store<U32>(input, 784, 0u);
    freeblock(load<U32>(input, 792));
    store<U32>(input, 772, 0u);
    freeblock(load<U32>(input, 780));
    store<U32>(input, 756, 0u);
    freeblock(load<U32>(input, 764));
    if (load<U32>(input, 744)) {
        freeblock(load<U32>(input, 732));
        store<U32>(input, 752, 0u);
        store<U32>(input, 744, 0u);
        store<U64>(input, 736, 0ull);
        store<U32>(input, 732, 4432096u);
    }
    value3 = load<U32>(input, 704);
    if (!value3) goto done73;
    value2 = load<U32>(input, 712);
    value1 = value2;
    word0 = value1;
    value5 = value3 & 7u;
    if (value5) {
        value4 = 0u;
        value1 = value2;
        do {
            freeblock(load<U32>(value1, 0));
            value1 = value1 + 4u;
            ++value4;
            word0 = value4;
        } while (word0 != value5);
    }
    if (((value3 - 1u) & 1073741823u) < 7u) goto done73;
    value2 = value2 + (value3 << 2);
    do {
        freeblock(load<U32>(value1, 0));
        freeblock(load<U32>(value1, 4));
        freeblock(load<U32>(value1, 8));
        freeblock(load<U32>(value1, 12));
        freeblock(load<U32>(value1, 16));
        freeblock(load<U32>(value1, 20));
        freeblock(load<U32>(value1, 24));
        freeblock(load<U32>(value1, 28));
        value1 = value1 + 32u;
        word0 = value1;
    } while (word0 != value2);
done73:;
    store<U32>(input, 716, 0u);
    freeblock(load<U32>(input, 724));
    store<U32>(input, 704, 0u);
    freeblock(load<U32>(input, 712));
    store<U32>(input, 688, 0u);
    freeblock(load<U32>(input, 696));
    if (load<U32>(input, 676)) {
        freeblock(load<U32>(input, 664));
        store<U32>(input, 684, 0u);
        store<U32>(input, 676, 0u);
        store<U64>(input, 668, 0ull);
        store<U32>(input, 664, 4432096u);
    }
    value3 = load<U32>(input, 636);
    if (!value3) goto done78;
    value2 = load<U32>(input, 644);
    value1 = value2;
    word0 = value1;
    value5 = value3 & 7u;
    if (value5) {
        value4 = 0u;
        value1 = value2;
        do {
            freeblock(load<U32>(value1, 0));
            value1 = value1 + 4u;
            ++value4;
            word0 = value4;
        } while (word0 != value5);
    }
    if (((value3 - 1u) & 1073741823u) < 7u) goto done78;
    value2 = value2 + (value3 << 2);
    do {
        freeblock(load<U32>(value1, 0));
        freeblock(load<U32>(value1, 4));
        freeblock(load<U32>(value1, 8));
        freeblock(load<U32>(value1, 12));
        freeblock(load<U32>(value1, 16));
        freeblock(load<U32>(value1, 20));
        freeblock(load<U32>(value1, 24));
        freeblock(load<U32>(value1, 28));
        value1 = value1 + 32u;
        word0 = value1;
    } while (word0 != value2);
done78:;
    value4 = 0u;
    store<U32>(input, 648, 0u);
    freeblock(load<U32>(input, 656));
    store<U32>(input, 636, 0u);
    freeblock(load<U32>(input, 644));
    store<U32>(input, 620, 0u);
    freeblock(load<U32>(input, 628));
    value3 = load<U32>(input, 592);
    if (!value3) goto done82;
    value2 = load<U32>(input, 600);
    value1 = value2;
    word0 = value1;
    value5 = value3 & 7u;
    if (value5) {
        value1 = value2;
        do {
            freeblock(load<U32>(value1, 0));
            value1 = value1 + 4u;
            ++value4;
            word0 = value4;
        } while (word0 != value5);
    }
    if (((value3 - 1u) & 1073741823u) < 7u) goto done82;
    value2 = value2 + (value3 << 2);
    do {
        freeblock(load<U32>(value1, 0));
        freeblock(load<U32>(value1, 4));
        freeblock(load<U32>(value1, 8));
        freeblock(load<U32>(value1, 12));
        freeblock(load<U32>(value1, 16));
        freeblock(load<U32>(value1, 20));
        freeblock(load<U32>(value1, 24));
        freeblock(load<U32>(value1, 28));
        value1 = value1 + 32u;
        word0 = value1;
    } while (word0 != value2);
done82:;
    value4 = 0u;
    store<U32>(input, 604, 0u);
    freeblock(load<U32>(input, 612));
    store<U32>(input, 592, 0u);
    freeblock(load<U32>(input, 600));
    store<U32>(input, 576, 0u);
    freeblock(load<U32>(input, 584));
    value3 = load<U32>(input, 548);
    if (!value3) goto done86;
    value2 = load<U32>(input, 556);
    value1 = value2;
    word0 = value1;
    value5 = value3 & 7u;
    if (value5) {
        value1 = value2;
        do {
            freeblock(load<U32>(value1, 0));
            value1 = value1 + 4u;
            ++value4;
            word0 = value4;
        } while (word0 != value5);
    }
    if (((value3 - 1u) & 1073741823u) < 7u) goto done86;
    value2 = value2 + (value3 << 2);
    do {
        freeblock(load<U32>(value1, 0));
        freeblock(load<U32>(value1, 4));
        freeblock(load<U32>(value1, 8));
        freeblock(load<U32>(value1, 12));
        freeblock(load<U32>(value1, 16));
        freeblock(load<U32>(value1, 20));
        freeblock(load<U32>(value1, 24));
        freeblock(load<U32>(value1, 28));
        value1 = value1 + 32u;
        word0 = value1;
    } while (word0 != value2);
done86:;
    store<U32>(input, 560, 0u);
    freeblock(load<U32>(input, 568));
    store<U32>(input, 548, 0u);
    freeblock(load<U32>(input, 556));
    store<U32>(input, 532, 0u);
    freeblock(load<U32>(input, 540));
    store<U32>(input, 520, 0u);
    freeblock(load<U32>(input, 528));
    if (load<U32>(input, 508)) {
        freeblock(load<U32>(input, 496));
        store<U32>(input, 516, 0u);
        store<U32>(input, 508, 0u);
        store<U64>(input, 500, 0ull);
        store<U32>(input, 496, 4432096u);
    }
    value3 = load<U32>(input, 468);
    if (!value3) goto done91;
    value2 = load<U32>(input, 476);
    value1 = value2;
    word0 = value1;
    value5 = value3 & 7u;
    if (value5) {
        value4 = 0u;
        value1 = value2;
        do {
            freeblock(load<U32>(value1, 0));
            value1 = value1 + 4u;
            ++value4;
            word0 = value4;
        } while (word0 != value5);
    }
    if (((value3 - 1u) & 1073741823u) < 7u) goto done91;
    value2 = value2 + (value3 << 2);
    do {
        freeblock(load<U32>(value1, 0));
        freeblock(load<U32>(value1, 4));
        freeblock(load<U32>(value1, 8));
        freeblock(load<U32>(value1, 12));
        freeblock(load<U32>(value1, 16));
        freeblock(load<U32>(value1, 20));
        freeblock(load<U32>(value1, 24));
        freeblock(load<U32>(value1, 28));
        value1 = value1 + 32u;
        word0 = value1;
    } while (word0 != value2);
done91:;
    store<U32>(input, 480, 0u);
    freeblock(load<U32>(input, 488));
    store<U32>(input, 468, 0u);
    freeblock(load<U32>(input, 476));
    store<U32>(input, 452, 0u);
    freeblock(load<U32>(input, 460));
    if (load<U32>(input, 440)) {
        freeblock(load<U32>(input, 428));
        store<U32>(input, 448, 0u);
        store<U32>(input, 440, 0u);
        store<U64>(input, 432, 0ull);
        store<U32>(input, 428, 4432096u);
    }
    value3 = load<U32>(input, 400);
    if (!value3) goto done96;
    value2 = load<U32>(input, 408);
    value1 = value2;
    word0 = value1;
    value5 = value3 & 7u;
    if (value5) {
        value4 = 0u;
        value1 = value2;
        do {
            freeblock(load<U32>(value1, 0));
            value1 = value1 + 4u;
            ++value4;
            word0 = value4;
        } while (word0 != value5);
    }
    if (((value3 - 1u) & 1073741823u) < 7u) goto done96;
    value2 = value2 + (value3 << 2);
    do {
        freeblock(load<U32>(value1, 0));
        freeblock(load<U32>(value1, 4));
        freeblock(load<U32>(value1, 8));
        freeblock(load<U32>(value1, 12));
        freeblock(load<U32>(value1, 16));
        freeblock(load<U32>(value1, 20));
        freeblock(load<U32>(value1, 24));
        freeblock(load<U32>(value1, 28));
        value1 = value1 + 32u;
        word0 = value1;
    } while (word0 != value2);
done96:;
    value4 = 0u;
    store<U32>(input, 412, 0u);
    freeblock(load<U32>(input, 420));
    store<U32>(input, 400, 0u);
    freeblock(load<U32>(input, 408));
    store<U32>(input, 384, 0u);
    freeblock(load<U32>(input, 392));
    store<U32>(input, 372, 0u);
    freeblock(load<U32>(input, 380));
    value3 = load<U32>(input, 344);
    if (!value3) goto done100;
    value2 = load<U32>(input, 352);
    value1 = value2;
    word0 = value1;
    value5 = value3 & 7u;
    if (value5) {
        value1 = value2;
        do {
            freeblock(load<U32>(value1, 0));
            value1 = value1 + 4u;
            ++value4;
            word0 = value4;
        } while (word0 != value5);
    }
    if (((value3 - 1u) & 1073741823u) < 7u) goto done100;
    value2 = value2 + (value3 << 2);
    do {
        freeblock(load<U32>(value1, 0));
        freeblock(load<U32>(value1, 4));
        freeblock(load<U32>(value1, 8));
        freeblock(load<U32>(value1, 12));
        freeblock(load<U32>(value1, 16));
        freeblock(load<U32>(value1, 20));
        freeblock(load<U32>(value1, 24));
        freeblock(load<U32>(value1, 28));
        value1 = value1 + 32u;
        word0 = value1;
    } while (word0 != value2);
done100:;
    value4 = 0u;
    store<U32>(input, 356, 0u);
    freeblock(load<U32>(input, 364));
    store<U32>(input, 344, 0u);
    freeblock(load<U32>(input, 352));
    store<U32>(input, 328, 0u);
    freeblock(load<U32>(input, 336));
    value3 = load<U32>(input, 300);
    if (!value3) goto done104;
    value2 = load<U32>(input, 308);
    value1 = value2;
    word0 = value1;
    value5 = value3 & 7u;
    if (value5) {
        value1 = value2;
        do {
            freeblock(load<U32>(value1, 0));
            value1 = value1 + 4u;
            ++value4;
            word0 = value4;
        } while (word0 != value5);
    }
    if (((value3 - 1u) & 1073741823u) < 7u) goto done104;
    value2 = value2 + (value3 << 2);
    do {
        freeblock(load<U32>(value1, 0));
        freeblock(load<U32>(value1, 4));
        freeblock(load<U32>(value1, 8));
        freeblock(load<U32>(value1, 12));
        freeblock(load<U32>(value1, 16));
        freeblock(load<U32>(value1, 20));
        freeblock(load<U32>(value1, 24));
        freeblock(load<U32>(value1, 28));
        value1 = value1 + 32u;
        word0 = value1;
    } while (word0 != value2);
done104:;
    value4 = 0u;
    store<U32>(input, 312, 0u);
    freeblock(load<U32>(input, 320));
    store<U32>(input, 300, 0u);
    freeblock(load<U32>(input, 308));
    store<U32>(input, 284, 0u);
    freeblock(load<U32>(input, 292));
    value3 = load<U32>(input, 256);
    if (!value3) goto done108;
    value2 = load<U32>(input, 264);
    value1 = value2;
    word0 = value1;
    value5 = value3 & 7u;
    if (value5) {
        value1 = value2;
        do {
            freeblock(load<U32>(value1, 0));
            value1 = value1 + 4u;
            ++value4;
            word0 = value4;
        } while (word0 != value5);
    }
    if (((value3 - 1u) & 1073741823u) < 7u) goto done108;
    value2 = value2 + (value3 << 2);
    do {
        freeblock(load<U32>(value1, 0));
        freeblock(load<U32>(value1, 4));
        freeblock(load<U32>(value1, 8));
        freeblock(load<U32>(value1, 12));
        freeblock(load<U32>(value1, 16));
        freeblock(load<U32>(value1, 20));
        freeblock(load<U32>(value1, 24));
        freeblock(load<U32>(value1, 28));
        value1 = value1 + 32u;
        word0 = value1;
    } while (word0 != value2);
done108:;
    store<U32>(input, 268, 0u);
    freeblock(load<U32>(input, 276));
    store<U32>(input, 256, 0u);
    freeblock(load<U32>(input, 264));
    store<U32>(input, 240, 0u);
    freeblock(load<U32>(input, 248));
    if (load<U32>(input, 228)) {
        freeblock(load<U32>(input, 216));
        store<U32>(input, 236, 0u);
        store<U32>(input, 228, 0u);
        store<U64>(input, 220, 0ull);
        store<U32>(input, 216, 4432096u);
    }
    value3 = load<U32>(input, 188);
    if (!value3) goto done113;
    value2 = load<U32>(input, 196);
    value1 = value2;
    word0 = value1;
    value5 = value3 & 7u;
    if (value5) {
        value4 = 0u;
        value1 = value2;
        do {
            freeblock(load<U32>(value1, 0));
            value1 = value1 + 4u;
            ++value4;
            word0 = value4;
        } while (word0 != value5);
    }
    if (((value3 - 1u) & 1073741823u) < 7u) goto done113;
    value2 = value2 + (value3 << 2);
    do {
        freeblock(load<U32>(value1, 0));
        freeblock(load<U32>(value1, 4));
        freeblock(load<U32>(value1, 8));
        freeblock(load<U32>(value1, 12));
        freeblock(load<U32>(value1, 16));
        freeblock(load<U32>(value1, 20));
        freeblock(load<U32>(value1, 24));
        freeblock(load<U32>(value1, 28));
        value1 = value1 + 32u;
        word0 = value1;
    } while (word0 != value2);
done113:;
    value4 = 0u;
    store<U32>(input, 200, 0u);
    freeblock(load<U32>(input, 208));
    store<U32>(input, 188, 0u);
    freeblock(load<U32>(input, 196));
    store<U32>(input, 172, 0u);
    freeblock(load<U32>(input, 180));
    value3 = load<U32>(input, 144);
    if (!value3) goto done117;
    value2 = load<U32>(input, 152);
    value1 = value2;
    word0 = value1;
    value5 = value3 & 7u;
    if (value5) {
        value1 = value2;
        do {
            freeblock(load<U32>(value1, 0));
            value1 = value1 + 4u;
            ++value4;
            word0 = value4;
        } while (word0 != value5);
    }
    if (((value3 - 1u) & 1073741823u) < 7u) goto done117;
    value2 = value2 + (value3 << 2);
    do {
        freeblock(load<U32>(value1, 0));
        freeblock(load<U32>(value1, 4));
        freeblock(load<U32>(value1, 8));
        freeblock(load<U32>(value1, 12));
        freeblock(load<U32>(value1, 16));
        freeblock(load<U32>(value1, 20));
        freeblock(load<U32>(value1, 24));
        freeblock(load<U32>(value1, 28));
        value1 = value1 + 32u;
        word0 = value1;
    } while (word0 != value2);
done117:;
    value4 = 0u;
    store<U32>(input, 156, 0u);
    freeblock(load<U32>(input, 164));
    store<U32>(input, 144, 0u);
    freeblock(load<U32>(input, 152));
    store<U32>(input, 128, 0u);
    freeblock(load<U32>(input, 136));
    value3 = load<U32>(input, 100);
    if (!value3) goto done121;
    value2 = load<U32>(input, 108);
    value1 = value2;
    word0 = value1;
    value5 = value3 & 7u;
    if (value5) {
        value1 = value2;
        do {
            freeblock(load<U32>(value1, 0));
            value1 = value1 + 4u;
            ++value4;
            word0 = value4;
        } while (word0 != value5);
    }
    if (((value3 - 1u) & 1073741823u) < 7u) goto done121;
    value2 = value2 + (value3 << 2);
    do {
        freeblock(load<U32>(value1, 0));
        freeblock(load<U32>(value1, 4));
        freeblock(load<U32>(value1, 8));
        freeblock(load<U32>(value1, 12));
        freeblock(load<U32>(value1, 16));
        freeblock(load<U32>(value1, 20));
        freeblock(load<U32>(value1, 24));
        freeblock(load<U32>(value1, 28));
        value1 = value1 + 32u;
        word0 = value1;
    } while (word0 != value2);
done121:;
    value4 = 0u;
    store<U32>(input, 112, 0u);
    freeblock(load<U32>(input, 120));
    store<U32>(input, 100, 0u);
    freeblock(load<U32>(input, 108));
    store<U32>(input, 84, 0u);
    freeblock(load<U32>(input, 92));
    value3 = load<U32>(input, 56);
    if (!value3) goto done125;
    value2 = load<U32>((input + 64u), 0u);
    value1 = value2;
    word0 = value1;
    value5 = value3 & 7u;
    if (value5) {
        value1 = value2;
        do {
            freeblock(load<U32>(value1, 0));
            value1 = value1 + 4u;
            ++value4;
            word0 = value4;
        } while (word0 != value5);
    }
    if (((value3 - 1u) & 1073741823u) < 7u) goto done125;
    value2 = value2 + (value3 << 2);
    do {
        freeblock(load<U32>(value1, 0));
        freeblock(load<U32>(value1, 4));
        freeblock(load<U32>(value1, 8));
        freeblock(load<U32>(value1, 12));
        freeblock(load<U32>(value1, 16));
        freeblock(load<U32>(value1, 20));
        freeblock(load<U32>(value1, 24));
        freeblock(load<U32>(value1, 28));
        value1 = value1 + 32u;
        word0 = value1;
    } while (word0 != value2);
done125:;
    value4 = 0u;
    store<U32>(input, 68, 0u);
    freeblock(load<U32>(input, 76));
    store<U32>(input, 56, 0u);
    freeblock(load<U32>(input, 64));
    store<U32>(input, 40, 0u);
    freeblock(load<U32>(input, 48));
    value3 = load<U32>(input, 12);
    if (!value3) goto done129;
    value2 = load<U32>(input, 20);
    value1 = value2;
    word0 = value1;
    value5 = value3 & 7u;
    if (value5) {
        value1 = value2;
        do {
            freeblock(load<U32>(value1, 0));
            value1 = value1 + 4u;
            ++value4;
            word0 = value4;
        } while (word0 != value5);
    }
    if (((value3 - 1u) & 1073741823u) < 7u) goto done129;
    value2 = value2 + (value3 << 2);
    do {
        freeblock(load<U32>(value1, 0));
        freeblock(load<U32>(value1, 4));
        freeblock(load<U32>(value1, 8));
        freeblock(load<U32>(value1, 12));
        freeblock(load<U32>(value1, 16));
        freeblock(load<U32>(value1, 20));
        freeblock(load<U32>(value1, 24));
        freeblock(load<U32>(value1, 28));
        value1 = value1 + 32u;
        word0 = value1;
    } while (word0 != value2);
done129:;
    store<U32>(input, 24, 0u);
    freeblock(load<U32>(input, 32));
    store<U32>(input, 12, 0u);
    freeblock(load<U32>(input, 20));
    return input;
}

// 原函式 2416
void components2416(U32 arg1, F32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 copydest;
    U32 copydest2;
    U32 copydest3;
    U32 allocatedblock;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    U32 value21 = 0, value22 = 0, value23 = 0, value24 = 0, word0, word1;
    U32 word2, word3, word4;
    F32 value25 = 0, value26 = 0, value27 = 0, value28 = 0, value29 = 0, value30 = 0;
    F32 value31 = 0, value32 = 0, value33 = 0, value34 = 0, value35 = 0, real0;
    F32 real1, real2;
    F32 minimum;
    F32 maximum;
    F32 minimum2;
    F64 value36 = 0, value37 = 0, value38 = 0, value39 = 0, value40 = 0, value41 = 0;
    F64 value42 = 0, value43 = 0, value44 = 0, value45 = 0, value46 = 0, value47 = 0;
    F64 value48 = 0, value49 = 0, value50 = 0, value51 = 0, value52 = 0, value53 = 0;
    F64 decimal0, decimal1, decimal2;
    F64 maximum2;
    F64 minimum3;
    F64 time_ms;
    U64 value54 = 0, value55 = 0;
    frame = clientmem::pushframe(496);
    value19 = arg1 - 26840u;
    value5 = load<U32>(value19, 0);
    word0 = value5;
    if (!load<U32>(word0, 576)) goto done3;
    word0 = load<U32>(value5, 584);
    value3 = load<U32>(word0, 0);
    word0 = value3;
    if (!word0) goto done3;
    value6 = load<U32>(value3, 12);
    word0 = 1u;
    value3 = load<U32>(5438096u, 0);
    word1 = value3;
    if (word1 == 5981240u) goto done4;
    word0 = 1u;
    value5 = load<U32>(value5, 1388);
    word2 = value5;
    if (value3 == (word2 + 25376u)) goto done4;
    word0 = 1u;
    if (value3 == (value5 + 26208u)) goto done4;
    word0 = 1u;
    if (value3 == 5982024u) goto done4;
    word0 = 1u;
    if (value3 == 5982680u) goto done4;
    word0 = 1u;
    if ((U32(load<U8>(5984005u, 0)) & 1u)) goto done4;
    if (value3) {
        word0 = 1u;
        word2 = load<U32>(value3, 0);
        word2 = load<U32>(word2, 12);
        if (reinterpret_cast<U32(*)(U32)>(word2)(value3)) goto done4;
    }
    word0 = 0u;
done4:;
    value10 = word0;
    word0 = load<U32>(value19, 0);
    word0 = load<U32>(word0, 1388) + 24952u;
    value35 = load<F32>(word0, 0);
    if (!(U32(load<U8>(6245124u, 0)) & 1u)) {
        browserhooks588();
        store<U8>(6245124u, 0, 1u);
    }
    value27 = load<F32>(6245092u, 0);
    minimum = __builtin_wasm_min_f32(value27, 1.0f);
    value27 = (__builtin_wasm_max_f32((U32(value27 < 0.0f) ? 0.0f : minimum), 0.0f)) * 255.0f;
    real0 = value27;
    if (U32(real0 < 4294967296.0f) & U32(value27 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value27);
        goto done7;
    }
    word0 = 0u;
done7:;
    value22 = word0;
    if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
        paths451();
        store<U8>(6243840u, 0, 1u);
    }
    value5 = U32(load<U8>(6241332u, 0));
    if (load<U8>(5775561u, 0)) {
        value3 = U32(load<U8>(5775560u, 0));
        goto done10;
    }
    store<U32>(frame, 16, 0u);
    value3 = browserint(4626125u, 303300u, (frame + 16u));
    store<U8>(5775561u, 0, 1u);
    value3 = value3 != 0u;
    store<U8>(5775560u, 0, value3);
done10:;
    value12 = value5 << 2;
    if (!(value3 & 255u)) {
        word0 = U32(load<U8>(5775536u, 0)) != 0u;
        if (!U32(word0 | U32(S32(load<U32>(6568132u, 0)) > 0))) goto done13;
        if (load<U8>(5775537u, 0)) goto done13;
    }
    value3 = load<U8>(6243840u, 0);
    word0 = value3;
    if (!(word0 & 1u)) {
        paths451();
        store<U8>(6243840u, 0, 1u);
        value3 = 1u;
    }
    value5 = load<U8>(6243808u, 0);
    value7 = value12 | U32(load<U8>((value5 ? 6243708u : 2340u), 0u));
    word0 = value7 | 2u;
    word1 = value7;
    word2 = 6243709u;
    word3 = 2341u;
    if (value3 & 1u) {
        word4 = value5;
        goto done16;
    }
    paths451();
    store<U8>(6243840u, 0, 1u);
    word4 = load<U8>(6243808u, 0);
done16:;
    word2 = load<U8>(((word4 & 255u) ? word2 : word3), 0u);
    value12 = word2 ? word0 : word1;
    goto done12;
done13:;
    if (load<U32>(4643876u, 0)) goto done12;
    value3 = value12 | U32(load<U8>(5774001u, 0));
    word2 = load<U8>(5774002u, 0);
    value12 = word2 ? (value3 | 2u) : value3;
done12:;
    if (!U32(value10 | U32(load<U32>(4643876u, 0) != 0u))) {
        value3 = value12 | U32(load<U8>(5774044u, 0));
        word2 = load<U8>(5774225u, 0);
        word2 = word2 | U32(load<U8>(5774229u, 0));
        value12 = word2 ? (value3 | 2u) : value3;
    }
    value3 = load<U8>(6243840u, 0);
    word0 = value3;
    if (!(word0 & 1u)) {
        paths451();
        store<U8>(6243840u, 0, 1u);
        value3 = 1u;
    }
    value5 = load<U8>(6243808u, 0);
    value7 = load<U32>((value5 ? 6243728u : 2360u), 0u);
    word0 = value7;
    if (!load<U32>(word0, 576)) goto done19;
    word0 = load<U32>(value7, 584);
    if (!load<U32>(word0, 0)) goto done19;
    if (!(value3 & 1u)) {
        paths451();
        store<U8>(6243840u, 0, 1u);
        value5 = U32(load<U8>(6243808u, 0));
    }
    if (load<U8>(5455692u, 0)) goto done19;
    value3 = load<U32>(6241368u, 0);
    word0 = value3;
    if (!load<U32>(word0, 576)) goto done22;
    word0 = load<U32>(value3, 584);
    value3 = load<U32>(word0, 0);
    word0 = value3;
    if (!word0) goto done22;
    value3 = load<U32>(value3, 12);
    word0 = value3;
    if (!word0) goto done21;
    word0 = load<U32>(value3, 64);
    if (!load<U8>(word0, 12)) goto done21;
    goto done19;
done22:;
    if (!U32(load<U8>(((value5 & 255u) ? 6243801u : 2433u), 0u))) goto done19;
done21:;
    word2 = load<U32>(5471220u, 0) == 3u;
    word0 = word2 ? (value12 | 8u) : value12;
    word2 = load<U8>(5471396u, 0);
    value12 = word2 ? word0 : value12;
done19:;
    if (load<U8>(6245084u, 0)) {
        value3 = value12 ^ U32(U32(!(value12 & 2u)) & U32(U32(load<U8>(6245062u, 0)) != 0u));
        word2 = load<U8>(6245064u, 0);
        value12 = word2 ? (value3 ^ 2u) : value3;
    }
    value5 = load<U32>(value19, 0);
    word0 = value5;
    if (load<U8>(word0, 6)) {
        if (!load<U8>(5774525u, 0)) goto done26;
        value3 = load<U32>(5438096u, 0);
        word0 = value3;
        if (word0 == 5981240u) goto done26;
        value5 = load<U32>(value5, 1388);
        word1 = value5;
        if (value3 == (word1 + 25376u)) goto done26;
        if (value3 == (value5 + 26208u)) goto done26;
        if (value3 == 5982024u) goto done26;
        if (value3 == 5982680u) goto done26;
        if ((U32(load<U8>(5984005u, 0)) & 1u)) goto done26;
        if (value3) {
            word1 = load<U32>(value3, 0);
            word1 = load<U32>(word1, 12);
            if (reinterpret_cast<U32(*)(U32)>(word1)(value3)) goto done26;
        }
        value3 = U32(load<U8>(4648777u, 0)) ^ 1u;
        store<U8>(4648777u, 0, value3);
        goto done25;
    done26:;
        value3 = U32(load<U8>(4648777u, 0));
    done25:;
        value12 = (value3 & 255u) ? (value12 | 536870912u) : value12;
    }
    if (value10) goto done28;
    value7 = load<U32>(value19, 0);
    word0 = value7;
    if (!load<U8>(word0, 6)) goto done28;
    word2 = load<U8>(5774017u, 0);
    value16 = word2 ? (value12 | 1073741824u) : value12;
    value17 = value16 | 268435456u;
    value18 = load<U8>(5774540u, 0);
    value20 = U32(value18 != 0u);
    if (load<U8>(5774524u, 0)) {
        value12 = newblock(28u);
        store<U32>(value12, 12, 0u);
        store<U32>(value12, 0, 4429636u);
        store<U64>(value12, 4, 0ull);
        value3 = allocblock(64u);
        store<U32>(value12, 24, value3);
        store<U32>(value12, 20, 64u);
        store<U8>(value3, 0, 30u);
        store<U32>(value12, 16, 1u);
        value15 = load<U32>(value7, 1420);
        store<U32>(value7, 1420, (value15 + 1u));
        value3 = load<U32>((value7 + 1412u), 0u);
        word0 = value3;
        value21 = load<U32>(value7, 1408);
        value8 = value21 + 1u;
        word1 = value8;
        if (word0 < word1) {
            value3 = value3 ? (value3 << 1) : 4u;
            do {
                value5 = value3;
                value3 = value5 << 1;
            } while (value5 < value8);
            value13 = load<U32>((value7 + 1416u), 0u);
            value14 = allocblock((value5 << 4));
            if (load<U32>(value7, 1408)) {
                value3 = 0u;
                do {
                    value9 = value3 << 4;
                    value11 = value14 + value9;
                    value9 = value9 + value13;
                    store<U32>(value11, 0, load<U32>(value9, 0));
                    store<U32>(value11, 4, load<U32>(value9, 4));
                    store<U32>(value11, 8, load<U32>(value9, 8));
                    store<U64>(value9, 4, 0ull);
                    store<U8>(value11, 12, U32(load<U8>(value9, 12)));
                    indirect534(value9);
                    ++value3;
                    word0 = value3;
                } while (word0 < load<U32>(value7, 1408));
            }
            freeblock(value13);
            store<U32>(value7, 1416, value14);
            store<U32>(value7, 1412, value5);
        }
        value3 = (load<U32>((value7 + 1416u), 0u)) + (value21 << 4);
        store<U32>(value3, 4, (value12 + 12u));
        store<U32>(value3, 0, value15);
        store<U8>(value3, 12, 1u);
        store<U32>(value3, 8, value12);
        store<U32>(value7, 1408, value8);
    }
    value12 = value18 ? value17 : value16;
    arg3 = arg3 | value20;
    if (!load<U8>(5774523u, 0)) goto done28;
    value7 = load<U32>(value19, 0);
    value9 = newblock(28u);
    store<U32>(value9, 12, 0u);
    store<U32>(value9, 0, 4429636u);
    store<U64>(value9, 4, 0ull);
    value3 = allocblock(64u);
    store<U32>(value9, 24, value3);
    store<U32>(value9, 20, 64u);
    store<U8>(value3, 0, 32u);
    store<U32>(value9, 16, 1u);
    value17 = load<U32>(value7, 1420);
    store<U32>(value7, 1420, (value17 + 1u));
    value3 = load<U32>((value7 + 1412u), 0u);
    word0 = value3;
    value18 = load<U32>(value7, 1408);
    value13 = value18 + 1u;
    word1 = value13;
    if (word0 < word1) {
        value3 = value3 ? (value3 << 1) : 4u;
        do {
            value5 = value3;
            value3 = value5 << 1;
        } while (value5 < value13);
        value14 = load<U32>((value7 + 1416u), 0u);
        value16 = allocblock((value5 << 4));
        if (load<U32>(value7, 1408)) {
            value3 = 0u;
            do {
                value11 = value3 << 4;
                value8 = value16 + value11;
                value11 = value11 + value14;
                store<U32>(value8, 0, load<U32>(value11, 0));
                store<U32>(value8, 4, load<U32>(value11, 4));
                store<U32>(value8, 8, load<U32>(value11, 8));
                store<U64>(value11, 4, 0ull);
                store<U8>(value8, 12, U32(load<U8>(value11, 12)));
                indirect534(value11);
                ++value3;
                word0 = value3;
            } while (word0 < load<U32>(value7, 1408));
        }
        freeblock(value14);
        store<U32>(value7, 1416, value16);
        store<U32>(value7, 1412, value5);
    }
    value3 = (load<U32>((value7 + 1416u), 0u)) + (value18 << 4);
    store<U32>(value3, 4, (value9 + 12u));
    store<U32>(value3, 0, value17);
    store<U8>(value3, 12, 1u);
    store<U32>(value3, 8, value9);
    store<U32>(value7, 1408, value13);
done28:;
    if (!value6) {
        value27 = 0.0f;
        goto done38;
    }
    value3 = load<U32>(value6, 84);
    word0 = value3;
    if (load<U8>(word0, 352)) {
        value36 = load<F64>(value3, 360);
        goto done40;
    }
    mathusers452(value3);
    value36 = load<F64>(value3, 360);
    if (load<U8>(value3, 352)) goto done40;
    mathusers452(value3);
done40:;
    value37 = load<F64>(value3, 368);
    if (!load<U8>(6245084u, 0)) goto done43;
    if (!browserhooks1560()) goto done43;
    if (!value10) {
        word2 = load<U8>(5774026u, 0);
        word2 = word2 | U32(load<U8>(5774082u, 0));
        value27 = word2 ? -1.0f : 0.0f;
        word2 = load<U8>(5774022u, 0);
        word2 = word2 | U32(load<U8>(5774081u, 0));
        value28 = word2 ? (value27 + 1.0f) : value27;
        word2 = load<U8>(5774004u, 0);
        word2 = word2 | U32(load<U8>(5774080u, 0));
        value27 = word2 ? -1.0f : 0.0f;
        word2 = load<U8>(5774007u, 0);
        word2 = word2 | U32(load<U8>(5774079u, 0));
        value26 = word2 ? (value27 + 1.0f) : value27;
    }
    value36 = F64(value26);
    decimal0 = value36 * value36;
    value36 = F64(value28);
    decimal1 = value36;
    if ((F32((__builtin_sqrt((decimal0 + (decimal1 * value36)))))) == 0.0f) {
        value27 = load<F32>(arg1, 8);
        real0 = 0.0f;
        goto done42;
    }
    value27 = recordreaders651(value28, value26);
    real0 = 1e+03f;
    goto done42;
done43:;
    if (load<U8>(5775561u, 0)) {
        value3 = U32(load<U8>(5775560u, 0));
        goto done46;
    }
    store<U32>(frame, 0, 0u);
    value3 = browserint(4626125u, 303300u, frame);
    store<U8>(5775561u, 0, 1u);
    value3 = value3 != 0u;
    store<U8>(5775560u, 0, value3);
done46:;
    if (!(value3 & 255u)) {
        word0 = U32(load<U8>(5775536u, 0)) != 0u;
        if (!U32(word0 | U32(S32(load<U32>(6568132u, 0)) > 0))) goto done48;
        if (load<U8>(5775537u, 0)) goto done48;
    }
    value5 = U32(load<U8>(6243840u, 0)) & 1u;
    word0 = value5;
    if (!word0) {
        paths451();
        store<U8>(6243840u, 0, 1u);
        value3 = load<U8>(6243808u, 0);
        value27 = load<F32>((value3 ? 6243704u : 2336u), 0u);
        goto done50;
    }
    value3 = load<U8>(6243808u, 0);
    value27 = load<F32>((value3 ? 6243704u : 2336u), 0u);
    if (value5) goto done50;
    paths451();
    store<U8>(6243840u, 0, 1u);
    value3 = U32(load<U8>(6243808u, 0));
done50:;
    real0 = (load<F32>(((value3 & 255u) ? 6243700u : 2332u), 0u)) * 200.0f;
    goto done42;
done48:;
    word0 = load<U32>(value19, 0);
    value3 = load<U32>(word0, 1388);
    real0 = load<F32>((value3 + 24944u), 0u);
    decimal1 = F64(F32(S32(load<U32>(5773980u, 0))));
    value5 = load<U32>((value3 + 24960u), 0u);
    word2 = value5;
    real2 = load<F32>((value3 + 24948u), 0u);
    value27 = F32(S32(value5)) / 1080.0f;
    value5 = load<U32>((value3 + 24956u), 0u);
    value28 = F32(S32(value5)) / 1920.0f;
    value27 = real2 * (U32(value27 > value28) ? value27 : value28);
    value28 = real0 + ((F32((decimal1 - (F64(S32(word2)) * 0.5)))) / value27);
    value26 = F32(value37);
    real1 = load<F32>((value3 + 24940u), 0u);
    value34 = real1 + ((F32((F64(F32(S32(load<U32>(5773976u, 0)))) - (F64(S32(value5)) * 0.5)))) / value27);
    value25 = F32(value36);
    value27 = recordreaders651((value28 - value26), (value34 - value25));
    value36 = F64(value25) - F64(value34);
    decimal1 = value36 * value36;
    value36 = F64(value26) - F64(value28);
    real1 = (F32((__builtin_sqrt((decimal1 + (value36 * value36)))))) + -5.0f;
    maximum = __builtin_wasm_max_f32(real1, 0.0f);
    word2 = load<U32>(4643876u, 0);
    real0 = word2 ? 0.0f : maximum;
done42:;
    value34 = real0;
    value26 = 0.0f;
    value28 = sinef(value27);
    value25 = cosinef(value27);
    word0 = load<U32>(value6, 64);
    if (!load<U8>(word0, 12)) {
        value28 = 0.0f;
        goto done52;
    }
    value26 = value34 / 100.0f;
    minimum2 = __builtin_wasm_min_f32(value26, 1.0f);
    value26 = U32(value26 < 0.0f) ? 0.0f : minimum2;
    value28 = value26 * value28;
    value26 = value26 * value25;
    word0 = load<U32>(value6, 84);
    value5 = resolveparent(word0);
    word0 = value5;
    if (!word0) goto done52;
    value54 = load<U64>(arg1, 40);
    store<U64>(arg1, 40, 0ull);
    value3 = load<U32>(value6, 84);
    word0 = value3;
    if (load<U8>(word0, 352)) {
        value45 = load<F64>(value3, 360);
        goto done54;
    }
    mathusers452(value3);
    value45 = load<F64>(value3, 360);
    if (load<U8>(value3, 352)) goto done54;
    mathusers452(value3);
done54:;
    value48 = load<F64>(value3, 368);
    store<U64>(arg1, 40, value54);
    value28 = value28 * 5.0f;
    value26 = value26 * 5.0f;
    value3 = load<U32>(value6, 76);
    word0 = value3;
    if (!load<U8>(word0, 32)) {
        real0 = load<F32>(value3, 16);
        goto done56;
    }
    value36 = clockms();
    real0 = load<F32>(value3, 16);
    value25 = load<F32>(value3, 20);
    decimal1 = (value36 - load<F64>(value3, 24)) / 120.0;
    maximum2 = __builtin_wasm_max_f64(decimal1, 0.0);
    real0 = F32((((F64((real0 - value25))) * __builtin_wasm_min_f64(maximum2, 1.0)) + F64(value25)));
done56:;
    value25 = real0;
    value32 = load<F32>(value3, 92);
    value8 = mapproperties((value5 + 24u));
    store<F32>(frame, 52, value28);
    store<F32>(frame, 48, value26);
    value49 = F64(F32(value48));
    store<F64>(frame, 32, value49);
    value50 = F64(F32(value45));
    store<F64>(frame, 24, value50);
    value28 = value25 * value32;
    value39 = F64(value28);
    store<F64>(frame, 40, value39);
    value54 = load<U64>(4519568u, 0);
    value55 = load<U64>(4557360u, 0);
    value38 = 1.0;
    value14 = 0u;
repeat58:;
    ++value14;
    word0 = value14;
    if (!(word0 == 5u)) goto branch60;
    store<F64>(frame, 32, value49);
    store<F64>(frame, 24, value50);
    store<F64>(frame, 40, value39);
    store<F64>(frame, 424, value49);
    store<F64>(frame, 416, value50);
    value37 = 1.0 / value39;
    value32 = value28 + value28;
    value54 = load<U64>(4557368u, 0);
    value10 = 0u;
repeat61:;
    if (!load<U32>(value8, 264)) goto done62;
    value25 = F32(load<F64>(frame, 424));
    value13 = 0u;
    word0 = 0u;
    value31 = F32(load<F64>(frame, 416)) - value28;
    value30 = load<F32>(value8, 296);
    value33 = load<F32>(value8, 308);
    value26 = (value31 - value30) * value33;
    if (!U32(value26 > 0.0f)) goto done63;
    value3 = load<U32>(value8, 288);
    word0 = value3;
    if (F32(S32(word0)) <= value26) {
        word0 = value3 - 1u;
        goto done63;
    }
    if (__builtin_fabsf(value26) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value26);
        goto done63;
    }
    word0 = 2147483648u;
done63:;
    value9 = word0;
    value26 = value25 - value28;
    real0 = value33;
    value33 = value32 + value31;
    value25 = real0 * (value33 - value30);
    if (!U32(value25 > 0.0f)) goto done66;
    value3 = load<U32>(value8, 288);
    word0 = value3;
    if (F32(S32(word0)) <= value25) {
        value13 = value3 - 1u;
        goto done66;
    }
    if (__builtin_fabsf(value25) < 2147483648.0f) {
        value13 = U32(__builtin_wasm_trunc_s_i32_f32(value25));
        goto done66;
    }
    value13 = 2147483648u;
done66:;
    value14 = 0u;
    word0 = 0u;
    value30 = load<F32>(value8, 300);
    value29 = load<F32>(value8, 312);
    value25 = (value26 - value30) * value29;
    if (!U32(value25 > 0.0f)) goto done69;
    value3 = load<U32>(value8, 292);
    word0 = value3;
    if (F32(S32(word0)) <= value25) {
        word0 = value3 - 1u;
        goto done69;
    }
    if (__builtin_fabsf(value25) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value25);
        goto done69;
    }
    word0 = 2147483648u;
done69:;
    value6 = word0;
    real0 = value29;
    value29 = value32 + value26;
    value25 = real0 * (value29 - value30);
    if (!U32(value25 > 0.0f)) goto done72;
    value3 = load<U32>(value8, 292);
    word0 = value3;
    if (F32(S32(word0)) <= value25) {
        value14 = value3 - 1u;
        goto done72;
    }
    if (__builtin_fabsf(value25) < 2147483648.0f) {
        value14 = U32(__builtin_wasm_trunc_s_i32_f32(value25));
        goto done72;
    }
    value14 = 2147483648u;
done72:;
    if (S32(value6) > S32(value14)) goto done62;
    if (S32(value9) > S32(value13)) goto done62;
    value17 = load<U32>(value8, 284);
    value18 = load<U32>(value8, 272);
    value16 = 0u;
    value3 = value6;
    do {
        value7 = value9;
        do {
            value11 = value18 + (((load<U32>(value8, 288) * value3) + value7) << 2);
            value5 = load<U32>(value11, 0);
            word0 = value5;
            value20 = load<U32>(value11, 4);
            word1 = value20;
            if (word0 < word1) {
                do {
                    word1 = load<U32>(value8, 260);
                    value11 = word1 + ((load<U32>((value17 + (value5 << 2)), 0u)) * 296u);
                    value25 = load<F32>(value11, 272);
                    if (value31 > (value25 + load<F32>(value11, 280))) goto done79;
                    if (value25 > value33) goto done79;
                    value30 = load<F32>(value11, 276);
                    if (value26 > (value30 + load<F32>(value11, 284))) goto done79;
                    if (value29 < value30) goto done79;
                    word0 = 0u;
                    real1 = value25 - load<F32>(value8, 296);
                    value25 = real1 * load<F32>(value8, 308);
                    if (!U32(value25 > 0.0f)) goto done80;
                    value15 = load<U32>(value8, 288);
                    word0 = value15;
                    if (F32(S32(word0)) <= value25) {
                        word0 = value15 - 1u;
                        goto done80;
                    }
                    if (__builtin_fabsf(value25) < 2147483648.0f) {
                        word0 = __builtin_wasm_trunc_s_i32_f32(value25);
                        goto done80;
                    }
                    word0 = 2147483648u;
                done80:;
                    value15 = word0;
                    if (U32(U32(S32(value9) < S32(value15)) ? word0 : value9) != value7) goto done79;
                    word0 = 0u;
                    real1 = value30 - load<F32>(value8, 300);
                    value25 = real1 * load<F32>(value8, 312);
                    if (!U32(value25 > 0.0f)) goto done83;
                    value15 = load<U32>(value8, 292);
                    word0 = value15;
                    if (F32(S32(word0)) <= value25) {
                        word0 = value15 - 1u;
                        goto done83;
                    }
                    if (__builtin_fabsf(value25) < 2147483648.0f) {
                        word0 = __builtin_wasm_trunc_s_i32_f32(value25);
                        goto done83;
                    }
                    word0 = 2147483648u;
                done83:;
                    value15 = word0;
                    if (U32(U32(S32(value6) < S32(value15)) ? word0 : value6) != value3) goto done79;
                    if (load<U8>(value11, 288)) goto done79;
                    store<F64>(frame, 480, value37);
                    store<U64>(frame, 448, 0ull);
                    store<U64>(frame, 440, 0ull);
                    store<U64>(frame, 456, 4607186922399644778ull);
                    store<U32>(frame, 144, 0u);
                    value15 = frame + 144u;
                    store<U32>(frame, 84, value15);
                    value21 = frame + 440u;
                    store<U32>(frame, 80, value21);
                    value23 = frame + 480u;
                    store<U32>(frame, 76, value23);
                    value24 = frame + 416u;
                    store<U32>(frame, 72, value24);
                    store<U32>(frame, 68, value15);
                    store<U32>(frame, 64, value21);
                    store<U32>(frame, 60, value23);
                    store<U32>(frame, 56, value24);
                    value15 = load<U8>(value11, 264);
                    word0 = value15;
                    if (word0 == 255u) goto done2;
                    store<U32>(frame, 136, (frame + 56u));
                    store<U64>(frame, 488, value54);
                    word0 = frame + 136u;
                    word1 = value11;
                    word2 = load<U32>(((frame + 488u) + (value15 << 2)), 0u);
                    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    if (!load<U32>(frame, 144)) goto done79;
                    decimal1 = load<F64>(frame, 416);
                    value36 = load<F64>(frame, 152);
                    store<F64>(frame, 416, (decimal1 - ((value36 * load<F64>(frame, 200)) * value39)));
                    decimal1 = load<F64>(frame, 424);
                    store<F64>(frame, 424, (decimal1 - ((value36 * load<F64>(frame, 208)) * value39)));
                    value16 = 1u;
                done79:;
                    ++value5;
                    word0 = value5;
                } while (word0 != value20);
            }
            value5 = U32(value7 != value13);
            ++value7;
        } while (value5);
        value5 = U32(value3 != value14);
        ++value3;
    } while (value5);
    if (!(value16 & 255u)) goto done62;
    ++value10;
    word0 = value10;
    if (word0 != 5u) goto repeat61;
done62:;
    store<U64>(frame, 32, load<U64>(frame, 424));
    store<U64>(frame, 24, load<U64>(frame, 416));
    goto done59;
branch60:;
    value51 = load<F64>(frame, 24);
    value40 = load<F64>(frame, 32);
    value26 = load<F32>(frame, 48);
    value25 = load<F32>(frame, 52);
    value36 = load<F64>(frame, 40);
    value41 = 1.0 / value36;
    store<F64>(frame, 480, value41);
    store<U64>(frame, 424, 0ull);
    store<U64>(frame, 416, 0ull);
    store<U64>(frame, 432, 4607182418800017408ull);
    store<U64>(frame, 168, 0ull);
    store<U64>(frame, 160, 0ull);
    store<U64>(frame, 152, 0ull);
    store<U64>(frame, 144, 0ull);
    store<U8>(frame, 408, 0u);
    value43 = F64(value25);
    store<F32>(frame, 140, (F32((value38 * (F64((F32((value41 * value43)))))))));
    value42 = F64(value26);
    store<F32>(frame, 136, (F32((value38 * (F64((F32((value41 * value42)))))))));
    value41 = value40 + (F64((F32((value38 * value43)))));
    value43 = value51 + (F64((F32((value38 * value42)))));
    if (!load<U32>(value8, 264)) goto done87;
    value42 = value36 + value36;
    value44 = value41 - value36;
    value46 = value42 + value44;
    value40 = value40 - value36;
    value47 = value42 + value40;
    value44 = U32(value40 > value44) ? value44 : value40;
    value46 = (U32(value46 > value47) ? value46 : value47) - value44;
    value40 = value43 - value36;
    value47 = value42 + value40;
    value36 = value51 - value36;
    value42 = value36 + value42;
    value36 = U32(value36 > value40) ? value40 : value36;
    value25 = (F32(((U32(value42 < value47) ? value47 : value42) - value36))) + 2.0f;
    value31 = F32(value44);
    value13 = 0u;
    word0 = 0u;
    value32 = F32(value36) + -1.0f;
    value30 = load<F32>(value8, 296);
    value33 = load<F32>(value8, 308);
    value26 = (value32 - value30) * value33;
    if (!U32(value26 > 0.0f)) goto done88;
    value3 = load<U32>(value8, 288);
    word0 = value3;
    if (F32(S32(word0)) <= value26) {
        word0 = value3 - 1u;
        goto done88;
    }
    if (__builtin_fabsf(value26) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value26);
        goto done88;
    }
    word0 = 2147483648u;
done88:;
    value9 = word0;
    value29 = F32(value46);
    value26 = value31 + -1.0f;
    real0 = value33;
    value33 = value32 + value25;
    value25 = real0 * (value33 - value30);
    if (!U32(value25 > 0.0f)) goto done91;
    value3 = load<U32>(value8, 288);
    word0 = value3;
    if (F32(S32(word0)) <= value25) {
        value13 = value3 - 1u;
        goto done91;
    }
    if (__builtin_fabsf(value25) < 2147483648.0f) {
        value13 = U32(__builtin_wasm_trunc_s_i32_f32(value25));
        goto done91;
    }
    value13 = 2147483648u;
done91:;
    value31 = value29 + 2.0f;
    value16 = 0u;
    word0 = 0u;
    value30 = load<F32>(value8, 300);
    value29 = load<F32>(value8, 312);
    value25 = (value26 - value30) * value29;
    if (!U32(value25 > 0.0f)) goto done94;
    value3 = load<U32>(value8, 292);
    word0 = value3;
    if (F32(S32(word0)) <= value25) {
        word0 = value3 - 1u;
        goto done94;
    }
    if (__builtin_fabsf(value25) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value25);
        goto done94;
    }
    word0 = 2147483648u;
done94:;
    value6 = word0;
    real0 = value29;
    value29 = value26 + value31;
    value25 = real0 * (value29 - value30);
    if (!U32(value25 > 0.0f)) goto done97;
    value3 = load<U32>(value8, 292);
    word0 = value3;
    if (F32(S32(word0)) <= value25) {
        value16 = value3 - 1u;
        goto done97;
    }
    if (__builtin_fabsf(value25) < 2147483648.0f) {
        value16 = U32(__builtin_wasm_trunc_s_i32_f32(value25));
        goto done97;
    }
    value16 = 2147483648u;
done97:;
    if (S32(value6) > S32(value16)) goto done87;
    if (S32(value9) > S32(value13)) goto done87;
    value18 = load<U32>(value8, 284);
    value20 = load<U32>(value8, 272);
    value11 = 0u;
    value3 = value6;
    do {
        value7 = value9;
        do {
            value10 = value20 + (((load<U32>(value8, 288) * value3) + value7) << 2);
            value5 = load<U32>(value10, 0);
            word0 = value5;
            value15 = load<U32>(value10, 4);
            word1 = value15;
            if (word0 < word1) {
                do {
                    word1 = load<U32>(value8, 260);
                    value17 = word1 + ((load<U32>((value18 + (value5 << 2)), 0u)) * 296u);
                    value25 = load<F32>(value17, 272);
                    if (value32 > (value25 + load<F32>(value17, 280))) goto done104;
                    if (value25 > value33) goto done104;
                    value31 = load<F32>(value17, 276);
                    if (value26 > (value31 + load<F32>(value17, 284))) goto done104;
                    if (value29 < value31) goto done104;
                    word0 = 0u;
                    real1 = value25 - load<F32>(value8, 296);
                    value25 = real1 * load<F32>(value8, 308);
                    if (!U32(value25 > 0.0f)) goto done105;
                    value10 = load<U32>(value8, 288);
                    word0 = value10;
                    if (F32(S32(word0)) <= value25) {
                        word0 = value10 - 1u;
                        goto done105;
                    }
                    if (__builtin_fabsf(value25) < 2147483648.0f) {
                        word0 = __builtin_wasm_trunc_s_i32_f32(value25);
                        goto done105;
                    }
                    word0 = 2147483648u;
                done105:;
                    value10 = word0;
                    if (U32(U32(S32(value9) < S32(value10)) ? word0 : value9) != value7) goto done104;
                    word0 = 0u;
                    real1 = value31 - load<F32>(value8, 300);
                    value25 = real1 * load<F32>(value8, 312);
                    if (!U32(value25 > 0.0f)) goto done108;
                    value10 = load<U32>(value8, 292);
                    word0 = value10;
                    if (F32(S32(word0)) <= value25) {
                        word0 = value10 - 1u;
                        goto done108;
                    }
                    if (__builtin_fabsf(value25) < 2147483648.0f) {
                        word0 = __builtin_wasm_trunc_s_i32_f32(value25);
                        goto done108;
                    }
                    word0 = 2147483648u;
                done108:;
                    value10 = word0;
                    if (U32(U32(S32(value6) < S32(value10)) ? word0 : value6) != value3) goto done104;
                    if (load<U8>(value17, 288)) goto done104;
                    value10 = frame + 136u;
                    store<U32>(frame, 468, value10);
                    value21 = frame + 416u;
                    store<U32>(frame, 464, value21);
                    value23 = frame + 480u;
                    store<U32>(frame, 460, value23);
                    value24 = frame + 24u;
                    store<U32>(frame, 456, value24);
                    store<U32>(frame, 452, value10);
                    store<U32>(frame, 448, value21);
                    store<U32>(frame, 444, value23);
                    store<U32>(frame, 440, value24);
                    value10 = load<U8>(value17, 264);
                    word0 = value10;
                    if (word0 == 255u) goto done2;
                    store<U32>(frame, 128, (frame + 440u));
                    store<U64>(frame, 488, value55);
                    word0 = frame + 56u;
                    word1 = frame + 128u;
                    word2 = value17;
                    word3 = load<U32>(((frame + 488u) + (value10 << 2)), 0u);
                    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
                    value10 = load<U32>(frame, 56);
                    word0 = value10;
                    if (!word0) goto done104;
                    value36 = load<F64>(frame, 64);
                    decimal2 = value36;
                    if (U32(decimal2 < value37) ? 0u : value11) goto done104;
                    value52 = load<F64>(frame, 80);
                    value53 = load<F64>(frame, 72);
                    word0 = copymemory((frame + 144u), value17, 272u);
                    value37 = value36;
                    value11 = value10;
                done104:;
                    ++value5;
                    word0 = value5;
                } while (word0 != value15);
            }
            value5 = U32(value7 != value13);
            ++value7;
        } while (value5);
        value5 = U32(value3 != value16);
        ++value3;
    } while (value5);
    value26 = load<F32>(frame, 48);
    if (!value11) {
        decimal0 = load<F64>(frame, 32);
        value41 = decimal0 + (F64((F32((value38 * F64(load<F32>(frame, 52)))))));
        value43 = load<F64>(frame, 24) + (F64((F32((value38 * F64(value26))))));
    done87:;
        store<F64>(frame, 32, value41);
        store<F64>(frame, 24, value43);
        goto done59;
    }
    store<U64>(frame, 424, 0ull);
    value25 = F32(value53);
    value32 = value26 * 0.0f;
    value31 = load<F32>(frame, 52);
    value30 = value31 * 0.0f;
    value33 = F32(value52);
    value29 = (value25 * value32) + (value30 * value33);
    value29 = value29 + value29;
    store<F32>(frame, 52, (-((value29 * value33) - value30)));
    store<F32>(frame, 48, (-((value29 * value25) - value32)));
    store<F64>(frame, 24, (load<F64>(frame, 24) + (F64((F32(((F64((F32((value37 * F64(value26)))))) * 0.999)))))));
    store<F64>(frame, 32, (load<F64>(frame, 32) + (F64((F32(((F64((F32((value37 * F64(value31)))))) * 0.999)))))));
    store<U64>(frame, 432, 4607186922399644778ull);
    store<U64>(frame, 416, 0ull);
    store<F64>(frame, 128, (1.0 / load<F64>(frame, 40)));
    store<U32>(frame, 56, 0u);
    value3 = frame + 56u;
    store<U32>(frame, 468, value3);
    value5 = frame + 416u;
    store<U32>(frame, 464, value5);
    value7 = frame + 128u;
    store<U32>(frame, 460, value7);
    value9 = frame + 24u;
    store<U32>(frame, 456, value9);
    store<U32>(frame, 452, value3);
    store<U32>(frame, 448, value5);
    store<U32>(frame, 444, value7);
    store<U32>(frame, 440, value9);
    value3 = load<U8>(frame, 408);
    word0 = value3;
    if (word0 == 255u) goto done2;
    value38 = value38 - value37;
    store<U32>(frame, 472, (frame + 440u));
    store<U64>(frame, 488, value54);
    word0 = frame + 472u;
    word1 = frame + 144u;
    word2 = load<U32>(((frame + 488u) + (value3 << 2)), 0u);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (S32(load<U32>(frame, 56)) > 0) {
        decimal1 = load<F64>(frame, 24);
        value36 = load<F64>(frame, 64);
        decimal2 = value36 * load<F64>(frame, 112);
        value41 = load<F64>(frame, 40);
        store<F64>(frame, 24, (decimal1 - (decimal2 * value41)));
        decimal1 = load<F64>(frame, 32);
        store<F64>(frame, 32, (decimal1 - (value41 * (value36 * load<F64>(frame, 120)))));
    }
    if (value38 > 0.0001) goto repeat58;
done59:;
    value28 = F32(((load<F64>(frame, 32) - value48) / 5.0));
    value26 = F32(((load<F64>(frame, 24) - value45) / 5.0));
done52:;
    value39 = F64((value26 * 5.0f));
    value36 = F64(load<F32>(arg1, 40));
    value37 = expmone((F64(arg2) * -0.0030775976632530346));
    minimum3 = __builtin_wasm_min_f64((-value37), 1.0);
    value38 = U32(value37 > 0.0) ? 0.0 : minimum3;
    value37 = ((value39 - value36) * value38) + value36;
    value3 = value38 > 0.0;
    word0 = value3;
    if (!word0) goto done112;
    if (value36 != value37) goto done112;
    value37 = nextfloat(value36, value39);
done112:;
    store<F32>(arg1, 40, F32(value37));
    value39 = F64((value28 * 5.0f));
    value36 = F64(load<F32>(arg1, 44));
    value37 = ((value39 - value36) * value38) + value36;
    if (!value3) goto done113;
    if (value36 != value37) goto done113;
    value37 = nextfloat(value36, value39);
done113:;
    store<F32>(arg1, 44, F32(value37));
done38:;
    if (arg3) goto done114;
    if (value12 != load<U32>(arg1, 4)) goto done116;
    if (value27 != load<F32>(arg1, 8)) goto done116;
    if (value34 != load<F32>(arg1, 12)) goto done116;
    if (U32(load<U8>(arg1, 16)) != value22) goto done116;
    if (!(value35 == load<F32>(arg1, 20))) {
    done116:;
        if (!load<U8>(arg1, 32)) goto done114;
        time_ms = clockms();
        if ((time_ms - load<F64>(arg1, 24)) > 30.0) goto done114;
        if (load<U8>(arg1, 0)) goto done114;
        goto done3;
    }
    if (!load<U8>(arg1, 0)) goto done3;
done114:;
    value5 = 0u;
    store<U8>(arg1, 0, 0u);
    value11 = load<U32>(value19, 0);
    value6 = newblock(28u);
    store<U32>(value6, 12, 0u);
    store<U32>(value6, 0, 4429636u);
    store<U64>(value6, 4, 0ull);
    value9 = allocblock(64u);
    store<U32>(value6, 24, value9);
    store<U32>(value6, 20, 64u);
    store<U8>(value9, 0, 73u);
    store<U32>(value6, 16, 1u);
    value3 = value12;
    do {
        value7 = value5;
        arg3 = value3 > 127u;
        store<U8>((value7 + (frame + 144u)), 0u, ((value3 & 127u) | (arg3 << 7)));
        value5 = value7 + 1u;
        value3 = value3 >> 7;
    } while (arg3);
    value10 = value7 + 2u;
    if (value7 < 63u) {
        arg3 = value9;
        goto done118;
    }
    arg3 = 128u;
    do {
        value3 = arg3;
        arg3 = value3 << 1;
    } while (value3 < value10);
    arg3 = allocblock(value3);
    store<U8>(arg3, 0, U32(load<U8>(value9, 0)));
    freeblock(value9);
    store<U32>(value6, 24, arg3);
    store<U32>(value6, 20, value3);
done118:;
    word0 = copymemory((arg3 + 1u), (frame + 144u), value5);
    store<U32>(value6, 16, value10);
    if (load<U32>(value6, 12)) {
        store<U32>(value6, 12, 0u);
    }
    arg3 = load<U32>(value6, 20);
    word0 = arg3;
    value3 = value7 + 6u;
    word1 = value3;
    if (word0 >= word1) {
        value5 = load<U32>(value6, 24);
        goto done122;
    }
    value5 = arg3 ? (arg3 << 1) : 64u;
    do {
        arg3 = value5;
        value5 = arg3 << 1;
    } while (arg3 < value3);
    value9 = load<U32>(value6, 24);
    value5 = allocblock(arg3);
    copydest = copymemory(value5, value9, value10);
    freeblock(value9);
    store<U32>(value6, 24, copydest);
    store<U32>(value6, 20, arg3);
done122:;
    store<F32>((value5 + value10), 0u, value27);
    store<U32>(value6, 16, value3);
    if (load<U32>(value6, 12)) {
        store<U32>(value6, 12, 0u);
    }
    arg3 = load<U32>(value6, 20);
    word0 = arg3;
    value9 = value7 + 10u;
    word1 = value9;
    if (word0 >= word1) {
        value5 = load<U32>(value6, 24);
        goto done126;
    }
    value5 = arg3 ? (arg3 << 1) : 64u;
    do {
        arg3 = value5;
        value5 = arg3 << 1;
    } while (arg3 < value9);
    value10 = load<U32>(value6, 24);
    value5 = allocblock(arg3);
    copydest2 = copymemory(value5, value10, value3);
    freeblock(value10);
    store<U32>(value6, 24, copydest2);
    store<U32>(value6, 20, arg3);
done126:;
    store<F32>((value3 + value5), 0u, value34);
    store<U32>(value6, 16, value9);
    if (load<U32>(value6, 12)) {
        store<U32>(value6, 12, 0u);
    }
    arg3 = load<U32>(value6, 20);
    word0 = arg3;
    value10 = value7 + 11u;
    word1 = value10;
    if (word0 >= word1) {
        value5 = load<U32>(value6, 24);
        goto done130;
    }
    value5 = arg3 ? (arg3 << 1) : 64u;
    do {
        arg3 = value5;
        value5 = arg3 << 1;
    } while (arg3 < value10);
    value3 = load<U32>(value6, 24);
    value5 = allocblock(arg3);
    copydest3 = copymemory(value5, value3, value9);
    freeblock(value3);
    store<U32>(value6, 24, copydest3);
    store<U32>(value6, 20, arg3);
done130:;
    store<U8>((value5 + value9), 0u, value22);
    store<U32>(value6, 16, value10);
    if (load<U32>(value6, 12)) {
        store<U32>(value6, 12, 0u);
    }
    arg3 = load<U32>(value6, 20);
    word0 = arg3;
    value5 = value7 + 15u;
    word1 = value5;
    if (word0 >= word1) {
        value3 = load<U32>(value6, 24);
        goto done134;
    }
    value3 = arg3 ? (arg3 << 1) : 64u;
    do {
        arg3 = value3;
        value3 = arg3 << 1;
    } while (arg3 < value5);
    value7 = load<U32>(value6, 24);
    value3 = allocblock(arg3);
    value9 = copymemory(value3, value7, value10);
    freeblock(value7);
    store<U32>(value6, 24, value9);
    store<U32>(value6, 20, arg3);
done134:;
    store<F32>((value3 + value10), 0u, value35);
    store<U32>(value6, 16, value5);
    value13 = load<U32>(value11, 1420);
    store<U32>(value11, 1420, (value13 + 1u));
    arg3 = load<U32>((value11 + 1412u), 0u);
    word0 = arg3;
    value14 = load<U32>(value11, 1408);
    value9 = value14 + 1u;
    word1 = value9;
    if (word0 < word1) {
        value3 = arg3 ? (arg3 << 1) : 4u;
        do {
            value5 = value3;
            value3 = value5 << 1;
        } while (value5 < value9);
        value10 = load<U32>((value11 + 1416u), 0u);
        allocatedblock = allocblock((value5 << 4));
        if (load<U32>(value11, 1408)) {
            arg3 = 0u;
            do {
                value3 = arg3 << 4;
                value7 = allocatedblock + value3;
                value3 = value3 + value10;
                store<U32>(value7, 0, load<U32>(value3, 0));
                store<U32>(value7, 4, load<U32>(value3, 4));
                store<U32>(value7, 8, load<U32>(value3, 8));
                store<U64>(value3, 4, 0ull);
                store<U8>(value7, 12, U32(load<U8>(value3, 12)));
                indirect534(value3);
                ++arg3;
                word0 = arg3;
            } while (word0 < load<U32>(value11, 1408));
        }
        freeblock(value10);
        store<U32>(value11, 1416, allocatedblock);
        store<U32>(value11, 1412, value5);
    }
    arg3 = (load<U32>((value11 + 1416u), 0u)) + (value14 << 4);
    store<U32>(arg3, 4, (value6 + 12u));
    store<U32>(arg3, 0, value13);
    store<U8>(arg3, 12, 1u);
    store<U32>(arg3, 8, value6);
    store<U32>(value11, 1408, value9);
    store<U8>(arg1, 16, value22);
    store<F32>(arg1, 12, value34);
    store<F32>(arg1, 8, value27);
    store<U32>(arg1, 4, value12);
    store<U16>(arg1, 17, U32(load<U16>(frame, 144)));
    store<U8>(arg1, 19, U32(load<U8>(frame, 146)));
    store<F32>(arg1, 20, value35);
    store<F64>(arg1, 24, clockms());
    if (load<U8>(arg1, 32)) goto done3;
    store<U8>(arg1, 32, 1u);
done3:;
    clientmem::popframe(frame, 496);
    return;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 5145
void components5145(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, word0, word1, word2, word3;
    frame = clientmem::pushframe(144);
    value5 = load<U32>(arg3, 0);
    word0 = value5;
    if (!word0) goto done2;
    value8 = load<U32>(arg1, 4);
    value6 = load<U32>(arg2, 0);
    store<U64>(frame, 120, 1ull);
    store<U32>(frame, 116, value5);
    store<U32>(frame, 112, value6);
    value7 = U32(load<U8>(value6, 0));
    readworldsnapshot(value8);
    switch (value7) {
        case 0: goto done4;
        case 1: goto done3;
        case 2: goto done2;
        case 3: goto done2;
        case 4: goto done2;
        case 5: goto done3;
        default: goto done2;
    }
done4:;
    arg3 = 2u;
    value7 = 381808u;
    if (value5 < 2u) {
        arg2 = 0u;
        arg3 = 1u;
        goto done11;
    }
    arg1 = load<S8>(value6, 1);
    arg2 = arg1 & 127u;
    if (S32(arg1) >= 0) goto done13;
    if (value5 == 2u) goto done13;
    arg1 = load<S8>(value6, 2);
    arg2 = ((arg1 & 127u) << 7) | arg2;
    arg3 = 3u;
    if (S32(arg1) >= 0) goto done13;
    value3 = 3u;
    if (value5 == 3u) goto done13;
    arg3 = 0u;
    if (value5 >= 4u) {
        value3 = 4u;
        arg3 = U32(load<U8>(value6, 3));
    }
    arg2 = ((arg3 & 127u) << 14) | arg2;
    if (S32(S8(arg3)) >= 0) {
        arg3 = value3;
        goto done13;
    }
    if (value3 == value5) {
        arg3 = value3;
        goto done13;
    }
    arg3 = 0u;
    arg1 = value3 + 1u;
    if (value5 < arg1) {
        arg1 = value3;
        goto done17;
    }
    arg3 = U32(load<U8>((value3 + value6), 0u));
done17:;
    arg2 = ((arg3 & 127u) << 21) | arg2;
    if (S32(S8(arg3)) >= 0) {
        arg3 = arg1;
        goto done13;
    }
    if (arg1 == value5) {
        arg3 = arg1;
        goto done13;
    }
    value3 = 0u;
    arg3 = arg1 + 1u;
    word1 = arg3;
    if (value5 < word1) {
        arg3 = arg1;
        goto done21;
    }
    store<U32>(frame, 120, arg3);
    value3 = U32(load<U8>((arg1 + value6), 0u)) << 28;
done21:;
    arg2 = arg2 | value3;
done13:;
    value3 = 385036u;
    switch (arg2) {
        case 0: goto done11;
        case 1: goto done23;
        case 2: goto done24;
        case 3: goto done25;
        case 4: goto done30;
        case 5: goto done10;
        case 6: goto done29;
        case 7: goto done28;
        case 8: goto done27;
        case 9: goto done26;
        case 10: goto done7;
        default: goto done9;
    }
done30:;
    value3 = 378297u;
    goto done24;
done29:;
    value3 = 374266u;
    goto done24;
done28:;
    value3 = 396563u;
    goto done24;
done27:;
    value3 = 400104u;
    goto done24;
done26:;
    value3 = 400410u;
    goto done24;
done25:;
    value3 = 384043u;
done24:;
    store<U32>(frame, 68, value3);
    store<U32>(frame, 64, arg2);
    recordwriters861(427731u, (frame + 64u));
    goto done6;
done23:;
    value7 = 399867u;
done11:;
    store<U32>(frame, 52, value7);
    store<U32>(frame, 48, arg2);
    recordwriters861(427731u, (frame + 48u));
    goto done8;
done10:;
    store<U32>(frame, 84, 381902u);
    store<U32>(frame, 80, arg2);
    recordwriters861(427731u, (frame + 80u));
    goto done5;
done9:;
    store<U32>(frame, 36, 416154u);
    store<U32>(frame, 32, arg2);
    recordwriters861(427731u, (frame + 32u));
done8:;
    if (arg3 == value5) goto done31;
    arg2 = U32(U32(arg3 > value5) ? arg3 : value5);
    value7 = arg3 + value6;
    do {
        if (arg2 == arg3) goto done31;
        arg1 = arg3 + 1u;
        store<U32>(frame, 120, arg1);
        value3 = arg3 + value6;
        arg3 = arg1;
    } while (load<U8>(value3, 0));
    store<U32>(frame, 16, value7);
    word0 = browserint(4613824u, 4609864u, (frame + 16u));
    goto done5;
done31:;
    store<U32>(frame, 0, 0u);
    word0 = browserint(4614049u, 303300u, frame);
    goto done5;
done7:;
    store<U32>(frame, 100, 378249u);
    arg2 = 10u;
    store<U32>(frame, 96, 10u);
    recordwriters861(427731u, (frame + 96u));
done6:;
    store<U64>(value8, 1804, (U64(arg2) | 4294967296ull));
    if (load<U8>((value8 + 1812u), 0u)) goto done5;
    store<U8>(value8, 1812, 1u);
done5:;
    store<U8>(value8, 1801, 1u);
    goto done2;
done3:;
    arg1 = 2u;
    if (value5 < 2u) {
        arg1 = 1u;
        goto done33;
    }
    store<U32>(frame, 120, 2u);
    arg2 = load<S8>(value6, 1);
    value3 = arg2 & 127u;
    if (S32(arg2) >= 0) goto done33;
    if (value5 == 2u) goto done33;
    arg1 = 3u;
    store<U32>(frame, 120, 3u);
    arg2 = load<S8>(value6, 2);
    value3 = ((arg2 & 127u) << 7) | value3;
    if (S32(arg2) >= 0) goto done33;
    arg3 = 3u;
    if (value5 == 3u) goto done33;
    arg2 = 0u;
    if (value5 >= 4u) {
        store<U32>(frame, 120, 4u);
        arg3 = 4u;
        arg2 = U32(load<U8>(value6, 3));
    }
    value3 = ((arg2 & 127u) << 14) | value3;
    if (S32(S8(arg2)) >= 0) {
        arg1 = arg3;
        goto done33;
    }
    if (arg3 == value5) {
        arg1 = arg3;
        goto done33;
    }
    arg1 = 0u;
    arg2 = arg3 + 1u;
    word1 = arg2;
    if (value5 < word1) {
        arg2 = arg3;
        goto done38;
    }
    store<U32>(frame, 120, arg2);
    arg1 = U32(load<U8>((arg3 + value6), 0u));
done38:;
    value3 = ((arg1 & 127u) << 21) | value3;
    if (S32(S8(arg1)) >= 0) {
        arg1 = arg2;
        goto done33;
    }
    if (arg2 == value5) {
        arg1 = arg2;
        goto done33;
    }
    arg3 = 0u;
    arg1 = arg2 + 1u;
    if (value5 < arg1) {
        arg1 = arg2;
        goto done42;
    }
    store<U32>(frame, 120, arg1);
    arg3 = U32(load<U8>((arg2 + value6), 0u)) << 28;
done42:;
    value3 = arg3 | value3;
done33:;
    arg2 = load<U32>(value8, 1796);
    word1 = arg2;
    if (value3 < word1) goto done2;
    if (arg2 < value3) {
        arg2 = load<U32>(value8, 1840);
        if (arg2) {
            arg3 = load<U32>((value8 + 1848u), 0u);
            arg2 = arg3 + (arg2 * 12u);
            do {
                textview{arg3}.release();
                arg3 = arg3 + 12u;
                word0 = arg3;
            } while (word0 != arg2);
        }
        store<U32>(value8, 1796, value3);
        store<U32>(value8, 1840, 0u);
        initregistry((components1225((value8 + 8u))));
    }
    switch ((value7 - 1u)) {
        case 0: goto done50;
        case 1: goto done2;
        case 2: goto done2;
        case 3: goto done2;
        case 4: goto done49;
        default: goto done2;
    }
done50:;
    value3 = value5 - arg1;
    if (value3 >= 4294967280u) goto done48;
    if (value3 >= 11u) {
        arg2 = (value3 + 16u) & 4294967280u;
        arg3 = newblock(arg2);
        store<U32>(frame, 136, (arg2 | 2147483648u));
        store<U32>(frame, 128, arg3);
        store<U32>(frame, 132, value3);
        goto done52;
    }
    store<U8>(frame, 139, value3);
    arg3 = frame + 128u;
    if (arg1 == value5) goto done51;
done52:;
    arg2 = arg1 + value6;
    arg1 = value3 & 7u;
    if (arg1) {
        value7 = 0u;
        do {
            store<U8>(arg3, 0, U32(load<U8>(arg2, 0)));
            ++arg3;
            ++arg2;
            ++value7;
            word0 = value7;
        } while (word0 != arg1);
    }
    if ((value3 - 1u) < 7u) goto done51;
    arg1 = value5 + value6;
    do {
        store<U8>(arg3, 0, U32(load<U8>(arg2, 0)));
        store<U8>(arg3, 1, U32(load<U8>(arg2, 1)));
        store<U8>(arg3, 2, U32(load<U8>(arg2, 2)));
        store<U8>(arg3, 3, U32(load<U8>(arg2, 3)));
        store<U8>(arg3, 4, U32(load<U8>(arg2, 4)));
        store<U8>(arg3, 5, U32(load<U8>(arg2, 5)));
        store<U8>(arg3, 6, U32(load<U8>(arg2, 6)));
        store<U8>(arg3, 7, U32(load<U8>(arg2, 7)));
        arg3 = arg3 + 8u;
        arg2 = arg2 + 8u;
        word0 = arg2;
    } while (word0 != arg1);
done51:;
    store<U8>(arg3, 0, 0u);
    arg1 = load<U32>((value8 + 1844u), 0u);
    word0 = arg1;
    value7 = load<U32>(value8, 1840);
    value5 = value7 + 1u;
    word1 = value5;
    if (word0 >= word1) {
        value3 = load<U32>((value8 + 1848u), 0u);
        goto done57;
    }
    arg2 = arg1 ? (arg1 << 1) : 5u;
    do {
        arg1 = arg2;
        arg2 = arg1 << 1;
    } while (arg1 < value5);
    value6 = load<U32>((value8 + 1848u), 0u);
    value3 = allocblock((arg1 * 12u));
    if (value7) {
        arg2 = 0u;
        do {
            arg3 = arg2 * 12u;
            value9 = value3 + arg3;
            arg3 = arg3 + value6;
            store<U64>(value9, 0, load<U64>(arg3, 0));
            store<U32>(value9, 8, load<U32>(arg3, 8));
            store<U64>(arg3, 0, 0ull);
            store<U32>(arg3, 8, 0u);
            ++arg2;
            word0 = arg2;
        } while (word0 < load<U32>(value8, 1840));
    }
    freeblock(value6);
    store<U32>(value8, 1848, value3);
    store<U32>(value8, 1844, arg1);
done57:;
    arg1 = value3 + (value7 * 12u);
    store<U64>(arg1, 0, load<U64>(frame, 128));
    store<U32>(arg1, 8, load<U32>(frame, 136));
    store<U32>(value8, 1840, value5);
    readworldsnapshot(value8);
    goto done2;
done49:;
    value9 = value8 + 8u;
    if (arg1 == value5) goto done62;
    arg2 = arg1 + value6;
    arg3 = 0u;
    arg1 = value5 - arg1;
    if (arg1 != 1u) {
        value7 = arg1 & 1u;
        arg1 = arg1 & 4294967294u;
        do {
            value3 = arg2 + arg3;
            word1 = load<U8>(value3, 0);
            store<U8>(value3, 0, (word1 ^ U32(load<U8>(((arg3 & 254u) + 443584u), 0u))));
            value3 = arg3 | 1u;
            value5 = arg2 + value3;
            word1 = load<U8>(value5, 0);
            store<U8>(value5, 0, (word1 ^ U32(load<U8>(((value3 & 255u) + 443584u), 0u))));
            arg3 = arg3 + 2u;
            word0 = arg3;
        } while (word0 != arg1);
        if (!value7) goto done62;
    }
    arg1 = arg2 + arg3;
    word1 = load<U8>(arg1, 0);
    store<U8>(arg1, 0, (word1 ^ U32(load<U8>(((arg3 & 255u) + 443584u), 0u))));
done62:;
repeat65:;
    arg2 = load<U32>(frame, 120);
    value3 = load<U32>(frame, 116);
    word0 = value9;
    word1 = frame + 112u;
    if (!load<U32>(frame, 124)) {
        if (arg2 == value3) goto done2;
        word2 = 0u;
        arg3 = arg2 + 1u;
        word3 = arg3;
        if (word3 > value3) goto done66;
        value6 = load<U32>(frame, 112);
        store<U32>(frame, 120, arg3);
        arg1 = load<S8>((arg2 + value6), 0u);
        value5 = arg1 & 127u;
        if (S32(arg1) >= 0) goto done67;
        if (arg3 == value3) goto done67;
        arg1 = 0u;
        arg2 = arg2 + 2u;
        word2 = arg2;
        if (word2 <= value3) goto done71;
        arg2 = arg3;
        goto done70;
    }
    if ((value3 + (arg2 ^ 4294967295u)) < 2u) goto done2;
    store<U32>(frame, 124, 0u);
    arg1 = arg2 + 1u;
    store<U32>(frame, 120, arg1);
    word2 = 0u;
    arg3 = arg2 + 2u;
    word3 = arg3;
    if (word3 > value3) goto done66;
    value6 = load<U32>(frame, 112);
    store<U32>(frame, 120, arg3);
    arg1 = load<S8>((arg1 + value6), 0u);
    value5 = arg1 & 127u;
    if (S32(arg1) >= 0) goto done67;
    if (arg3 == value3) goto done67;
    arg1 = 0u;
    arg2 = arg2 + 3u;
    word2 = arg2;
    if (!(word2 <= value3)) {
        arg2 = arg3;
        goto done68;
    done71:;
        store<U32>(frame, 120, arg2);
        arg1 = U32(load<U8>((arg3 + value6), 0u));
    done70:;
        value5 = ((arg1 & 127u) << 7) | value5;
        if (S32(S8(arg1)) >= 0) goto done67;
        if (arg2 == value3) goto done67;
        arg1 = 0u;
        value7 = arg2 + 1u;
        word3 = value7;
        if (value3 < word3) {
            value7 = arg2;
            goto done73;
        }
        store<U32>(frame, 120, value7);
        arg1 = U32(load<U8>((arg2 + value6), 0u));
    done73:;
        value5 = ((arg1 & 127u) << 14) | value5;
        if (S32(S8(arg1)) >= 0) goto done67;
        if (value3 == value7) goto done67;
        arg2 = 0u;
        arg1 = value7 + 1u;
        if (value3 < arg1) {
            arg1 = value7;
            goto done75;
        }
        store<U32>(frame, 120, arg1);
        arg2 = U32(load<U8>((value6 + value7), 0u));
    done75:;
        value5 = ((arg2 & 127u) << 21) | value5;
        if (S32(S8(arg2)) >= 0) goto done67;
        if (arg1 == value3) goto done67;
        arg2 = arg1 + 1u;
        word3 = arg2;
        if (value3 >= word3) {
            store<U32>(frame, 120, arg2);
            word2 = load<U8>((arg1 + value6), 0u);
            goto done77;
        }
        word2 = 0u;
    done77:;
        value5 = (word2 << 28) | value5;
        goto done67;
    }
    store<U32>(frame, 120, arg2);
    arg1 = U32(load<U8>((arg3 + value6), 0u));
done68:;
    value5 = ((arg1 & 127u) << 7) | value5;
    if (S32(S8(arg1)) >= 0) goto done67;
    if (arg2 == value3) goto done67;
    arg1 = 0u;
    value7 = arg2 + 1u;
    word3 = value7;
    if (value3 < word3) {
        value7 = arg2;
        goto done78;
    }
    store<U32>(frame, 120, value7);
    arg1 = U32(load<U8>((arg2 + value6), 0u));
done78:;
    value5 = ((arg1 & 127u) << 14) | value5;
    if (S32(S8(arg1)) >= 0) goto done67;
    if (value3 == value7) goto done67;
    arg2 = 0u;
    arg1 = value7 + 1u;
    if (value3 < arg1) {
        arg1 = value7;
        goto done80;
    }
    store<U32>(frame, 120, arg1);
    arg2 = U32(load<U8>((value6 + value7), 0u));
done80:;
    value5 = ((arg2 & 127u) << 21) | value5;
    if (S32(S8(arg2)) >= 0) goto done67;
    if (arg1 == value3) goto done67;
    arg2 = arg1 + 1u;
    word3 = arg2;
    if (value3 >= word3) {
        store<U32>(frame, 120, arg2);
        word2 = load<U8>((arg1 + value6), 0u);
        goto done82;
    }
    word2 = 0u;
done82:;
    value5 = (word2 << 28) | value5;
done67:;
    word2 = 0u;
    if (!value5) goto done66;
    word2 = 1u;
    if (value5 <= load<U32>(value8, 1440)) goto done66;
    store<U32>(value8, 1440, value5);
    word2 = 0u;
done66:;
    receivecommands(word0, word1, word2);
    goto repeat65;
done48:;
    abortapp();
    __builtin_trap();
done2:;
    clientmem::popframe(frame, 144);
}

// 原函式 5441
void components5441(U32 arg1, U32 arg2, F64 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 word0, word1, word2;
    F64 value11 = 0;
    U64 value12 = 0, value13 = 0;
    value6 = stackptr + 4294967232u;
    stackptr = value6;
    value11 = clockms();
    if (load<U8>(arg1, 1801)) goto done2;
    value5 = load<U32>(arg1, 1816);
    if (value5) {
        if ((load<U32>(value5, 104) - 1u) < 2u) goto done3;
        store<U32>(arg1, 1816, 0u);
        word0 = value5;
        word1 = load<U32>(value5, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        if (load<U8>(arg1, 1800)) {
            store<U64>(arg1, 1804, 0ull);
            store<U8>(arg1, 1801, 1u);
            store<U8>((arg1 + 1812u), 0u, 1u);
            goto done2;
        }
        store<U32>(arg1, 1792, (load<U32>(arg1, 1792) + 1u));
        value5 = load<U32>(arg1, 1816);
        if (value5) goto done3;
    }
    word0 = load<U32>((arg1 + 1772u), 0u);
    value5 = load<U8>(arg1, 1779);
    word0 = !U32(U32(S32(S8(value5)) < 0) ? word0 : value5);
    if (word0) goto done2;
    value8 = allocblock(64u);
    store<U32>(value8, 4, 1016u);
    store<U32>(value8, 0, 418267u);
    if (load<U32>(arg1, 1792)) {
        word0 = writerecords(427625u, 36u, 1u, 4612208u);
        store<U8>(arg1, 1801, 1u);
        goto done6;
    }
    value5 = load<U32>(arg1, 1768);
    value7 = U32(load<S8>(arg1, 1779));
    store<U32>(value6, 4, 418267u);
    value9 = arg1 + 1768u;
    store<U32>(value6, 0, U32(U32(S32(value7) < 0) ? value5 : value9));
    recordwriters861(427888u, value6);
    store<U32>(arg1, 1796, 0u);
    word0 = value8 + (load<U32>(arg1, 1792) << 3);
    word0 = load<U32>(word0, 4);
    value5 = reinterpret_cast<U32(*)()>(word0)();
    value7 = load<U32>(arg1, 1816);
    store<U32>(arg1, 1816, value5);
    if (value7) {
        word0 = value7;
        word1 = load<U32>(value7, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        value5 = load<U32>(arg1, 1816);
    }
    store<U32>(value6, 20, arg1);
    store<U32>(value6, 16, 4553656u);
    store<U32>(value6, 32, (value6 + 16u));
    store<U32>(value6, 44, arg1);
    store<U32>(value6, 40, 4553656u);
    value7 = value6 + 40u;
    store<U32>(value6, 56, value7);
    indirect570(value7, (value5 + 8u));
    value5 = load<U32>(value6, 56);
    word1 = value5;
    if (value7 == word1) {
        value5 = value6 + 40u;
        word0 = load<U32>(value6, 40) + 16u;
        goto done10;
    }
    if (value5) {
        word0 = load<U32>(value5, 0) + 20u;
    done10:;
        value7 = word0;
        word0 = value5;
        word1 = load<U32>(value7, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value5 = load<U32>(value6, 32);
    word0 = value5;
    if (word0 == (value6 + 16u)) {
        value5 = value6 + 16u;
        word0 = load<U32>(value6, 16) + 16u;
        goto done13;
    }
    if (value5) {
        word0 = load<U32>(value5, 0) + 20u;
    done13:;
        value7 = word0;
        word0 = value5;
        word1 = load<U32>(value7, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value5 = load<U32>(arg1, 1816);
    store<U32>(value6, 16, 4553692u);
    store<U32>(value6, 32, (value6 + 16u));
    store<U32>(value6, 40, 4553692u);
    value7 = value6 + 40u;
    store<U32>(value6, 56, value7);
    indirect570(value7, (value5 + 56u));
    value5 = load<U32>(value6, 56);
    word1 = value5;
    if (value7 == word1) {
        value5 = value6 + 40u;
        word0 = load<U32>(value6, 40) + 16u;
        goto done16;
    }
    if (value5) {
        word0 = load<U32>(value5, 0) + 20u;
    done16:;
        value7 = word0;
        word0 = value5;
        word1 = load<U32>(value7, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value5 = load<U32>(value6, 32);
    word0 = value5;
    if (word0 == (value6 + 16u)) {
        value5 = value6 + 16u;
        word0 = load<U32>(value6, 16) + 16u;
        goto done19;
    }
    if (value5) {
        word0 = load<U32>(value5, 0) + 20u;
    done19:;
        value7 = word0;
        word0 = value5;
        word1 = load<U32>(value7, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value5 = load<U32>(arg1, 1816);
    store<U32>(value6, 16, 4553728u);
    store<U32>(value6, 32, (value6 + 16u));
    store<U32>(value6, 40, 4553728u);
    value7 = value6 + 40u;
    store<U32>(value6, 56, value7);
    indirect570(value7, (value5 + 80u));
    value5 = load<U32>(value6, 56);
    word1 = value5;
    if (value7 == word1) {
        value5 = value6 + 40u;
        word0 = load<U32>(value6, 40) + 16u;
        goto done22;
    }
    if (value5) {
        word0 = load<U32>(value5, 0) + 20u;
    done22:;
        value7 = word0;
        word0 = value5;
        word1 = load<U32>(value7, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value5 = load<U32>(value6, 32);
    word0 = value5;
    if (word0 == (value6 + 16u)) {
        value5 = value6 + 16u;
        word0 = load<U32>(value6, 16) + 16u;
        goto done25;
    }
    if (value5) {
        word0 = load<U32>(value5, 0) + 20u;
    done25:;
        value7 = word0;
        word0 = value5;
        word1 = load<U32>(value7, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value5 = load<U32>(arg1, 1816);
    store<U32>(value6, 20, arg1);
    store<U32>(value6, 16, 4553764u);
    store<U32>(value6, 32, (value6 + 16u));
    store<U32>(value6, 44, arg1);
    store<U32>(value6, 40, 4553764u);
    value7 = value6 + 40u;
    store<U32>(value6, 56, value7);
    indirect570(value7, (value5 + 32u));
    value5 = load<U32>(value6, 56);
    word1 = value5;
    if (value7 == word1) {
        value5 = value6 + 40u;
        word0 = load<U32>(value6, 40) + 16u;
        goto done28;
    }
    if (value5) {
        word0 = load<U32>(value5, 0) + 20u;
    done28:;
        value7 = word0;
        word0 = value5;
        word1 = load<U32>(value7, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value5 = load<U32>(value6, 32);
    word0 = value5;
    if (word0 == (value6 + 16u)) {
        value5 = value6 + 16u;
        word0 = load<U32>(value6, 16) + 16u;
        goto done31;
    }
    if (value5) {
        word0 = load<U32>(value5, 0) + 20u;
    done31:;
        value7 = word0;
        word0 = value5;
        word1 = load<U32>(value7, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value7 = load<U32>(arg1, 1768);
    value10 = U32(load<S8>(arg1, 1779));
    value5 = load<U32>(arg1, 1816);
    store<U32>(value5, 104, 1u);
    word0 = value5;
    word1 = U32(S32(value10) < 0) ? value7 : value9;
    word2 = load<U32>(value5, 0);
    word2 = load<U32>(word2, 16);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
done6:;
    freeblock(value8);
    value5 = load<U32>(arg1, 1816);
    word0 = value5;
    if (!word0) goto done2;
done3:;
    word0 = value5;
    word1 = load<U32>(value5, 0);
    word1 = load<U32>(word1, 12);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done2:;
    value12 = load<U64>(6236048u, 0);
    store<F64>(6236048u, 0, value11);
    value13 = load<U64>(6236056u, 0);
    store<U8>(6236056u, 0, 1u);
    store<U64>(value6, 48, value13);
    store<U64>(value6, 40, value12);
    readworldsnapshot(arg1);
    indirect2422(arg1);
    processworld2421(arg1, arg2, arg3, arg4, arg5);
    indirect2422(arg1);
    store<U8>(6236056u, 0, U32(load<U8>(value6, 48)));
    store<U64>(6236048u, 0, load<U64>(value6, 40));
    store<F64>(arg1, 1872, value11);
    if (!U32(load<U8>((arg1 + 1880u), 0u))) {
        store<U8>(arg1, 1880, 1u);
    }
    clientmem::popframe(value6, 64);
}

// 原函式 7835
void components7835(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 word0, word1;
    F64 value9 = 0, value10 = 0, decimal1;
    F64 minimum;
    F64 minimum2;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 value17 = 0, value18 = 0;
    frame = clientmem::pushframe(96);
    if (load<U8>(arg3, 12)) {
        store<U64>(frame, 80, load<U64>(arg2, 16));
        store<U64>(frame, 72, load<U64>(arg2, 8));
        store<U64>(frame, 64, load<U64>(arg2, 0));
        goto done2;
    }
    value4 = load<U32>(arg3, 4);
    if (!value4) goto done5;
    word0 = load<U32>(value4, 84);
    value4 = resolveparent(word0);
    if (!value4) goto done5;
    word0 = mapproperties((value4 + 24u));
    if (!(load<U8>(word0, 139))) {
    done5:;
        value9 = load<F64>(arg2, 168);
        value10 = value9 * 0.1;
        minimum = __builtin_wasm_min_f64(value10, 1.0);
        value10 = U32(value10 < 0.0) ? 0.0 : minimum;
        store<F64>(arg2, 168, value10);
        setopacity(load<U32>(arg2, 228), F32(value10));
        beginpath(load<U32>(arg2, 228));
        value12 = load<F32>(arg1, 56);
        applytransform(arg2);
        value12 = sinef((value12 * 10.0f));
        arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, ((value12 * 50.0f) + 75.0f), 0.0f, 6.2831854820251465f, 0u);
        store<U8>(frame, 22, 28u);
        store<U8>(frame, 90, 28u);
        store<U16>(frame, 88, 58879u);
        store<U16>(frame, 20, 58879u);
        setfillcolor(arg2, (frame + 20u));
        fillpath(load<U32>(arg2, 228));
        minimum2 = __builtin_wasm_min_f64(value9, 1.0);
        value9 = U32(value9 < 0.0) ? 0.0 : minimum2;
        store<F64>(arg2, 168, value9);
        setopacity(load<U32>(arg2, 228), F32(value9));
    }
    value4 = U32(load<U8>(arg3, 12));
    store<U64>(frame, 80, load<U64>(arg2, 16));
    store<U64>(frame, 72, load<U64>(arg2, 8));
    store<U64>(frame, 64, load<U64>(arg2, 0));
    if (value4) goto done2;
    value12 = load<F32>(arg1, 56);
    store<U8>(arg2, 48, 1u);
    value16 = load<F32>(arg2, 16);
    value13 = load<F32>(arg2, 0);
    value14 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value16 + ((value13 * 0.0f) + (value14 * 0.0f))));
    value11 = load<F32>(arg2, 20);
    value15 = load<F32>(arg2, 4);
    value17 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value11 + ((value15 * 0.0f) + (value17 * 0.0f))));
    value9 = F64(value12);
    value10 = trigsine(value9);
    value18 = value11 * 0.0f;
    value12 = F32(trigcosine(value9));
    value11 = F32(value10);
    store<F32>(arg2, 12, (value18 + ((value17 * value12) - (value15 * value11))));
    value16 = value16 * 0.0f;
    store<F32>(arg2, 8, (value16 + ((value14 * value12) - (value13 * value11))));
    store<F32>(arg2, 4, (value18 + ((value15 * value12) + (value17 * value11))));
    store<F32>(arg2, 0, (value16 + ((value13 * value12) + (value14 * value11))));
    decimal1 = (F64(load<F32>(arg3, 0)) * 0.3) / 1000.0;
    store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
done2:;
    if (!(U32(load<U8>(6407184u, 0)) & 1u)) {
        indirect410(6406756u, 326036u);
        store<U8>(6407184u, 0, 1u);
    }
    if (!(U32(load<U8>(6407616u, 0)) & 1u)) {
        indirect410(6407188u, 320827u);
        store<U8>(6407616u, 0, 1u);
    }
    if (!(U32(load<U8>(6408048u, 0)) & 1u)) {
        indirect410(6407620u, 357039u);
        store<U8>(6408048u, 0, 1u);
    }
    if (!(U32(load<U8>(6408480u, 0)) & 1u)) {
        browserhooks403(6408052u, 6406756u, 35.0f, 1u, 1u, 1.0f);
        store<U8>(6408480u, 0, 1u);
    }
    if (!(U32(load<U8>(6408912u, 0)) & 1u)) {
        browserhooks403(6408484u, 6407620u, 35.0f, 1u, 1u, 1.0f);
        store<U8>(6408912u, 0, 1u);
    }
    store<U8>(arg2, 48, 1u);
    value12 = load<F32>(arg2, 16);
    value11 = load<F32>(arg2, 0);
    value13 = value11 * 0.0f;
    value14 = load<F32>(arg2, 8);
    value15 = value14 * 0.0f;
    value17 = value12 + (value13 + value15);
    value16 = value12 * 0.0f;
    value12 = value16 + ((value11 * 0.06640625f) + value15);
    value11 = value16 + (value13 + (value14 * 0.06640625f));
    store<F32>(arg2, 16, (value17 + ((value12 * -256.0f) + (value11 * -256.0f))));
    value13 = value17 * 0.0f;
    store<F32>(arg2, 8, (value13 + ((value12 * 0.0f) + value11)));
    store<F32>(arg2, 0, (value13 + (value12 + (value11 * 0.0f))));
    value12 = load<F32>(arg2, 20);
    value11 = load<F32>(arg2, 4);
    value13 = value11 * 0.0f;
    value14 = load<F32>(arg2, 12);
    value15 = value14 * 0.0f;
    value17 = value12 + (value13 + value15);
    value16 = value12 * 0.0f;
    value12 = value16 + ((value11 * 0.06640625f) + value15);
    value11 = value16 + (value13 + (value14 * 0.06640625f));
    store<F32>(arg2, 20, (value17 + ((value12 * -256.0f) + (value11 * -256.0f))));
    value13 = value17 * 0.0f;
    store<F32>(arg2, 12, (value13 + ((value12 * 0.0f) + value11)));
    store<F32>(arg2, 4, (value13 + (value12 + (value11 * 0.0f))));
    arg1 = U32(load<U8>(arg3, 9));
    value4 = U32(load<U8>(arg3, 8));
    word0 = frame;
    value12 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value13 = F32((F64(U32(load<U8>(arg3, 10))) / 255.0));
    value11 = ((value12 * 0.10980392247438431f) + value13) * 255.0f;
    if (U32(value11 < 4294967296.0f) & U32(value11 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value11);
        goto done11;
    }
    word1 = 0u;
done11:;
    arg3 = word1;
    store<U8>(word0, 18, word1);
    word0 = frame;
    value14 = F32((F64(value4) / 255.0));
    value11 = (value12 + value14) * 255.0f;
    if (U32(value11 < 4294967296.0f) & U32(value11 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value11);
        goto done13;
    }
    word1 = 0u;
done13:;
    value6 = word1;
    store<U8>(word0, 56, word1);
    word0 = frame;
    value15 = F32((F64(arg1) / 255.0));
    value11 = ((value12 * 0.8980392217636108f) + value15) * 255.0f;
    if (U32(value11 < 4294967296.0f) & U32(value11 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value11);
        goto done15;
    }
    word1 = 0u;
done15:;
    value7 = word1;
    store<U8>(word0, 57, word1);
    store<U8>(frame, 58, arg3);
    store<U16>(frame, 16, U32(load<U16>(frame, 56)));
    setfillcolor(arg2, (frame + 16u));
    value12 = value12 * 0.4000000059604645f;
    value11 = (value12 + value13) * 255.0f;
    if (U32(value11 < 4294967296.0f) & U32(value11 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value11);
        goto done17;
    }
    word0 = 0u;
done17:;
    arg1 = word0;
    value11 = (value12 + value15) * 255.0f;
    if (U32(value11 < 4294967296.0f) & U32(value11 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value11);
        goto done19;
    }
    word0 = 0u;
done19:;
    value4 = word0;
    value12 = (value12 + value14) * 255.0f;
    if (U32(value12 < 4294967296.0f) & U32(value12 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value12);
        goto done21;
    }
    word0 = 0u;
done21:;
    value5 = word0;
    value8 = owners382(6406756u);
    if (load<U32>(value8, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value8, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6407144u, 0)));
    }
    word0 = frame;
    value9 = (__builtin_sqrt((F64(arg3) / 255.0))) * 0.8999999985098839;
    value9 = values379(((value9 * value9) * 255.0));
    if (U32(value9 < 4294967296.0) & U32(value9 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value9);
        goto done24;
    }
    word1 = 0u;
done24:;
    arg3 = word1;
    store<U8>(word0, 14, word1);
    word0 = frame;
    value9 = (__builtin_sqrt((F64(value7) / 255.0))) * 0.8999999985098839;
    value9 = values379(((value9 * value9) * 255.0));
    if (U32(value9 < 4294967296.0) & U32(value9 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value9);
        goto done26;
    }
    word1 = 0u;
done26:;
    store<U8>(word0, 49, word1);
    word0 = frame;
    value9 = (__builtin_sqrt((F64(value6) / 255.0))) * 0.8999999985098839;
    value9 = values379(((value9 * value9) * 255.0));
    if (U32(value9 < 4294967296.0) & U32(value9 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value9);
        goto done28;
    }
    word1 = 0u;
done28:;
    store<U8>(word0, 48, word1);
    store<U8>(frame, 50, arg3);
    store<U16>(frame, 12, U32(load<U16>(frame, 48)));
    setfillcolor(arg2, (frame + 12u));
    arg3 = owners382(6408052u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6408440u, 0)));
    }
    store<U8>(frame, 10, 141u);
    store<U8>(frame, 42, 141u);
    store<U16>(frame, 40, 62207u);
    store<U16>(frame, 8, 62207u);
    setfillcolor(arg2, (frame + 8u));
    arg3 = owners382(6407188u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6407576u, 0)));
    }
    store<U8>(frame, 6, arg1);
    store<U8>(frame, 33, value4);
    store<U8>(frame, 32, value5);
    store<U8>(frame, 34, arg1);
    store<U16>(frame, 4, U32(load<U16>(frame, 32)));
    setfillcolor(arg2, (frame + 4u));
    arg3 = owners382(6407620u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6408008u, 0)));
    }
    word0 = frame;
    value9 = (__builtin_sqrt((F64(arg1) / 255.0))) * 0.8999999985098839;
    value9 = values379(((value9 * value9) * 255.0));
    if (U32(value9 < 4294967296.0) & U32(value9 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value9);
        goto done33;
    }
    word1 = 0u;
done33:;
    arg1 = word1;
    store<U8>(word0, 2, word1);
    word0 = frame;
    value9 = (__builtin_sqrt((F64(value4) / 255.0))) * 0.8999999985098839;
    value9 = values379(((value9 * value9) * 255.0));
    if (U32(value9 < 4294967296.0) & U32(value9 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value9);
        goto done35;
    }
    word1 = 0u;
done35:;
    store<U8>(word0, 25, word1);
    word0 = frame;
    value9 = (__builtin_sqrt((F64(value5) / 255.0))) * 0.8999999985098839;
    value9 = values379(((value9 * value9) * 255.0));
    if (U32(value9 < 4294967296.0) & U32(value9 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value9);
        goto done37;
    }
    word1 = 0u;
done37:;
    store<U8>(word0, 24, word1);
    store<U8>(frame, 26, arg1);
    store<U16>(frame, 0, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, frame);
    arg1 = owners382(6408484u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6408872u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(frame, 64));
    store<U64>(arg2, 16, load<U64>(frame, 80));
    store<U64>(arg2, 8, load<U64>(frame, 72));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 96);
}

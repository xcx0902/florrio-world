#include "functions.hpp"
#include "entities/snapshot.hpp"

// 原函式 1568
void readworldsnapshot(U32 world) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 scratch13 = 0, scratch14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    U32 value25 = 0, value26 = 0, value27 = 0, value29 = 0, value30 = 0, word0;
    U32 word1, word2, word3, word4;
    F32 value31 = 0, value32 = 0, value33 = 0, real1, real0;
    U64 value34 = 0, value35 = 0, value36 = 0, value38 = 0, wide0, wide1;
    F64 value39 = 0, value40 = 0, value41 = 0, decimal1, decimal2;
    frame = clientmem::pushframe(48);
    const entities::snapshotreader reader{frame};
    value41 = clockms();
    value1 = load<U32>(world, 1840);
    word0 = value1;
    if (!word0) goto done2;
    value27 = world + 1484u;
    value29 = world + 1360u;
    value25 = world + 8u;
repeat3:;
    value2 = U32(load<U8>(world, 1864));
    if (value1 > 2u) goto done4;
    if (!value2) goto done4;
    if ((value41 - load<F64>(world, 1856)) < 49.95) goto done2;
done4:;
    if (value2) {
        value40 = load<F64>(world, 1856);
        decimal1 = value40;
        if (((F64(value1) * 50.0) + decimal1) < value41) goto done6;
        value40 = value40 + 50.0;
        store<F64>(world, 1856, value40);
        if (!U32(value40 > value41)) goto done5;
        goto done6;
    }
    store<U8>(world, 1864, 1u);
done6:;
    store<F64>(world, 1856, value41);
    value40 = value41;
done5:;
    value2 = 0u;
    value30 = U32(load<U8>(6236048u, 0));
    value38 = load<U64>(6236049u, 0);
    value7 = load<U32>(world, 1848);
    value4 = load<U32>(value7, 0);
    value1 = load<U32>(value7, 4);
    value5 = U32(load<U8>(value7, 11));
    store<F64>(6236048u, 0, value40);
    store<U8>(6236056u, 0, 1u);
    reader.resetcursor();
    word1 = value1;
    value1 = S32(S8(value5)) < 0;
    value8 = value1 ? word1 : value5;
    reader.setlength(value8);
    value6 = value1 ? value4 : value7;
    reader.setdata(value6);
    value26 = load<U32>(world, 1352);
    value1 = 0u;
    value9 = 0u;
    if (!value8) goto done8;
    value1 = 1u;
    reader.seek(1u);
    value4 = load<S8>(value6, 0);
    value9 = value4 & 127u;
    if (S32(value4) >= 0) goto done8;
    if (value8 == 1u) goto done8;
    value1 = 2u;
    reader.seek(2u);
    value4 = load<S8>(value6, 1);
    value9 = ((value4 & 127u) << 7) | value9;
    if (S32(value4) >= 0) goto done8;
    if (value8 == 2u) goto done8;
    if (value8 < 3u) {
        value7 = 0u;
        word0 = 2u;
        goto done9;
    }
    reader.seek(3u);
    value7 = U32(load<U8>(value6, 2));
    word0 = 3u;
done9:;
    value1 = word0;
    value9 = ((value7 & 127u) << 14) | value9;
    if (S32(S8(value7)) >= 0) goto done8;
    if (value1 == value8) goto done8;
    value5 = 0u;
    value7 = value1 + 1u;
    if (value8 < value7) {
        value7 = value1;
    } else {
        value5 = reader.varpayload(value6, value1, value7);
    }
    value9 = reader.appendvarbyte(value9, value5, 21);
    if (!reader.morevarbytes(value5)) {
        value1 = value7;
        goto done8;
    }
    if (value7 == value8) {
        value1 = value7;
        goto done8;
    }
    value5 = 0u;
    value1 = value7 + 1u;
    word1 = value1;
    if (value8 < word1) {
        value1 = value7;
        goto done15;
    }
    reader.seek(value1);
    value5 = U32(load<U8>((value6 + value7), 0u));
done15:;
    value9 = (value5 << 28) | value9;
done8:;
    store<U32>(world, 1356, value9);
    store<U32>(world, 1352, U32(U32(value9 < value26) ? value26 : value9));
    value24 = value1 + value6;
    value4 = value1 + 1u;
    word0 = value4;
    if (word0 > value8) goto done17;
    reader.seek(value4);
    value5 = load<S8>(value24, 0);
    value2 = value5 & 127u;
    if (S32(value5) >= 0) goto done17;
    if (value4 == value8) goto done17;
    value5 = 0u;
    value1 = value1 + 2u;
    if (value8 < value1) {
        value1 = value4;
    } else {
        value5 = reader.varpayload(value6, value4, value1);
    }
    value2 = reader.appendvarbyte(value2, value5, 7);
    if (!reader.morevarbytes(value5)) goto done17;
    if (value1 == value8) goto done17;
    value5 = 0u;
    value7 = value1 + 1u;
    if (value8 < value7) {
        value7 = value1;
    } else {
        value5 = reader.varpayload(value6, value1, value7);
    }
    value2 = reader.appendvarbyte(value2, value5, 14);
    if (!reader.morevarbytes(value5)) goto done17;
    if (value7 == value8) goto done17;
    value1 = 0u;
    value5 = value7 + 1u;
    if (value8 < value5) {
        value5 = value7;
    } else {
        value1 = reader.varpayload(value6, value7, value5);
    }
    value2 = reader.appendvarbyte(value2, value1, 21);
    if (!reader.morevarbytes(value1)) goto done17;
    if (value5 == value8) goto done17;
    value1 = value5 + 1u;
    word1 = value1;
    if (value8 >= word1) {
        reader.seek(value1);
        word0 = load<U8>((value5 + value6), 0u);
        goto done24;
    }
    word0 = 0u;
done24:;
    value2 = (word0 << 28) | value2;
done17:;
    store<U32>(world, 1436, value2);
    value8 = load<U32>(world, 1416);
    value10 = value8 << 4;
    value5 = load<U32>(world, 1424);
    value6 = value5;
    word0 = value6;
    value1 = value8;
    if (value1) {
        do {
            value7 = value1 >> 1;
            value4 = value6 + (value7 << 4);
            word1 = value4;
            value4 = load<U32>(value4, 0) > value2;
            value6 = value4 ? value6 : (word1 + 16u);
            value1 = value4 ? value7 : (value1 + (value7 ^ 4294967295u));
        } while (value1);
        value4 = value5 + value10;
        word0 = value4;
        if (word0 != value6) goto done26;
        value7 = 0u;
        if (!value8) goto done25;
        do {
            value2 = load<U32>(value5, 8);
            word0 = value2;
            if (!word0) goto done30;
            value1 = load<U32>(value2, 4);
            store<U32>(value2, 4, (value1 - 1u));
            if (value1) goto done30;
            word0 = value2;
            word1 = load<U32>(value2, 0);
            word1 = load<U32>(word1, 8);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            indirect419(value2);
        done30:;
            value5 = value5 + 16u;
            word0 = value5;
        } while (word0 != value6);
        goto done25;
    }
    value4 = value5;
    value6 = value10 + value4;
    word0 = value6;
    if (word0 != value4) goto done26;
    value7 = 0u;
    goto done25;
done26:;
    value8 = value5 == value6;
    word0 = value8;
    if (!word0) {
        value7 = U32(S32((value4 - value6)) >> (4 & 31));
        value2 = 0u;
        do {
            value1 = value2 << 4;
            value11 = value5 + value1;
            value10 = value1 + value6;
            store<U32>(value11, 0, load<U32>(value10, 0));
            value34 = load<U64>(value10, 4);
            store<U64>(value10, 4, 0ull);
            value12 = load<U32>(value11, 8);
            store<U64>(value11, 4, value34);
            if (!value12) goto done33;
            value1 = load<U32>(value12, 4);
            store<U32>(value12, 4, (value1 - 1u));
            if (value1) goto done33;
            word0 = value12;
            word1 = load<U32>(value12, 0);
            word1 = load<U32>(word1, 8);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            indirect419(value12);
        done33:;
            store<U8>(value11, 12, U32(load<U8>(value10, 12)));
            ++value2;
            word0 = value2;
        } while (word0 != value7);
    }
    value2 = U32(S32((value6 - value5)) >> (4 & 31));
    if (!value8) {
        value6 = value4 - (value2 << 4);
        do {
            value5 = load<U32>(value6, 8);
            word0 = value5;
            if (!word0) goto done36;
            value1 = load<U32>(value5, 4);
            store<U32>(value5, 4, (value1 - 1u));
            if (value1) goto done36;
            word0 = value5;
            word1 = load<U32>(value5, 0);
            word1 = load<U32>(word1, 8);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            indirect419(value5);
        done36:;
            value6 = value6 + 16u;
            word0 = value6;
        } while (word0 != value4);
    }
    value7 = load<U32>(world, 1416) - value2;
done25:;
    store<U32>(world, 1416, value7);
    value8 = reader.data();
    value6 = reader.length();
    if (reader.bitoffset()) {
        value4 = 0u;
        reader.setbitoffset(0u);
        value7 = reader.position();
        value1 = value7 + 1u;
        value2 = value7 + 2u;
        word0 = value2;
        if (word0 > value6) goto done37;
        reader.seek(value2);
        value1 = load<S8>((value1 + value8), 0u);
        value4 = value1 & 127u;
        if (S32(value1) >= 0) {
            value1 = value2;
            goto done37;
        }
        if (value2 != value6) goto done38;
        value1 = value2;
        goto done37;
    }
    value4 = 0u;
    value1 = reader.position();
    value2 = value1 + 1u;
    word0 = value2;
    if (word0 > value6) goto done37;
    reader.seek(value2);
    value5 = load<S8>((value1 + value8), 0u);
    value4 = value5 & 127u;
    if (S32(value5) >= 0) {
        value1 = value2;
        goto done37;
    }
    if (value2 == value6) {
        value1 = value2;
        goto done37;
    }
    value5 = 0u;
    value1 = value1 + 2u;
    if (value6 < value1) {
        value1 = value2;
    } else {
        value5 = reader.varpayload(value8, value2, value1);
    }
    value4 = reader.appendvarbyte(value4, value5, 7);
    if (!reader.morevarbytes(value5)) goto done37;
    if (value1 == value6) goto done37;
    value5 = 0u;
    value2 = value1 + 1u;
    if (value6 < value2) {
        value2 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value2);
    }
    value4 = reader.appendvarbyte(value4, value5, 14);
    if (!reader.morevarbytes(value5)) {
        value1 = value2;
        goto done37;
    }
    if (value2 == value6) {
        value1 = value2;
        goto done37;
    }
    value1 = 0u;
    value5 = value2 + 1u;
    if (value6 < value5) {
        value5 = value2;
    } else {
        value1 = reader.varpayload(value8, value2, value5);
    }
    value4 = reader.appendvarbyte(value4, value1, 21);
    if (!reader.morevarbytes(value1)) {
        value1 = value5;
        goto done37;
    }
    if (value5 == value6) {
        value1 = value5;
        goto done37;
    }
    value2 = 0u;
    value1 = value5 + 1u;
    word1 = value1;
    if (value6 < word1) {
        value1 = value5;
        goto done53;
    }
    reader.seek(value1);
    value2 = U32(load<U8>((value5 + value8), 0u));
done53:;
    value4 = (value2 << 28) | value4;
    goto done37;
done38:;
    value5 = 0u;
    value1 = value7 + 3u;
    if (value6 < value1) {
        value1 = value2;
    } else {
        value5 = reader.varpayload(value8, value2, value1);
    }
    value4 = reader.appendvarbyte(value4, value5, 7);
    if (!reader.morevarbytes(value5)) goto done37;
    if (value1 == value6) goto done37;
    value5 = 0u;
    value2 = value1 + 1u;
    if (value6 < value2) {
        value2 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value2);
    }
    value4 = reader.appendvarbyte(value4, value5, 14);
    if (!reader.morevarbytes(value5)) {
        value1 = value2;
        goto done37;
    }
    if (value2 == value6) {
        value1 = value2;
        goto done37;
    }
    value1 = 0u;
    value5 = value2 + 1u;
    if (value6 < value5) {
        value5 = value2;
    } else {
        value1 = reader.varpayload(value8, value2, value5);
    }
    value4 = reader.appendvarbyte(value4, value1, 21);
    if (!reader.morevarbytes(value1)) {
        value1 = value5;
        goto done37;
    }
    if (value5 == value6) {
        value1 = value5;
        goto done37;
    }
    value2 = 0u;
    value1 = value5 + 1u;
    word1 = value1;
    if (value6 < word1) {
        value1 = value5;
        goto done65;
    }
    reader.seek(value1);
    value2 = U32(load<U8>((value5 + value8), 0u));
done65:;
    value4 = (value2 << 28) | value4;
done37:;
    if (!(value9 > value26)) goto branch70;
    store<U32>(world, 1452, 0u);
    store<U64>(world, 1444, 0ull);
    value4 = value1 + 1u;
    word0 = value4;
    if (word0 > value6) goto done68;
    reader.seek(value4);
    value5 = load<S8>((value1 + value8), 0u);
    value2 = value5 & 127u;
    if (S32(value5) >= 0) goto done71;
    if (value4 == value6) goto done71;
    value5 = 0u;
    value1 = value1 + 2u;
    if (value6 < value1) {
        value1 = value4;
    } else {
        value5 = reader.varpayload(value8, value4, value1);
    }
    value2 = reader.appendvarbyte(value2, value5, 7);
    if (!reader.morevarbytes(value5)) {
        value4 = value1;
        goto done71;
    }
    if (value1 == value6) {
        value4 = value1;
        goto done71;
    }
    value5 = 0u;
    value4 = value1 + 1u;
    if (value6 < value4) {
        value4 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value4);
    }
    value2 = reader.appendvarbyte(value2, value5, 14);
    if (!reader.morevarbytes(value5)) goto done71;
    if (value4 == value6) goto done71;
    value5 = 0u;
    value1 = value4 + 1u;
    if (value6 < value1) {
        value1 = value4;
    } else {
        value5 = reader.varpayload(value8, value4, value1);
    }
    value2 = reader.appendvarbyte(value2, value5, 21);
    if (!reader.morevarbytes(value5)) {
        value4 = value1;
        goto done71;
    }
    if (value1 == value6) {
        value4 = value1;
        goto done71;
    }
    value5 = 0u;
    value4 = value1 + 1u;
    word1 = value4;
    if (value6 < word1) {
        value4 = value1;
        goto done82;
    }
    reader.seek(value4);
    value5 = U32(load<U8>((value1 + value8), 0u));
done82:;
    value2 = (value5 << 28) | value2;
done71:;
    ++value4;
    reader.seek(value4);
    value5 = 0u;
    value7 = 0u;
    if (!value2) goto done68;
repeat84:;
    // 刪除前先對齊，再確認剩下四個位元組。
    if (reader.bitoffset()) {
        reader.setbitoffset(0);
        value6 = reader.position() + 1;
        reader.seek(value6);
    } else {
        value6 = reader.position();
    }
    if (value6 + 4 > reader.length()) goto done87;
    reader.seek(value6 + 1);
    value4 = entities::readhandlebytes(frame, reader.data(), value6);
    if (value4 <= entities::slotmask) goto done87;
    value1 = load<U32>(entities::pagepointer(world, value4), 0);
    if (!value1) goto done87;
    value16 = value1 + (value4 & 511u) * entities::slotbytes;
    if ((load<U32>(value16, 28) ^ value4) > entities::slotmask) goto done87;
    word0 = world;
    if (value29 != load<U32>(value16, 32)) {
        value12 = load<U32>(value16, 76);
        word1 = value12;
        if (!word1) goto done90;
        word1 = load<U32>(value16, 84);
        value15 = resolveparent(word1);
        word1 = value15;
        if (!word1) goto done90;
        value1 = load<U32>(value12, 68);
        word1 = value1;
        if (word1 != 4294967295u) {
            owners1567((load<U32>(value15, 68) + (value1 * 28u)), (value15 + 60u), value12);
        }
        value1 = load<U32>(value12, 72);
        word1 = value1;
        if (word1 == 4294967295u) goto done92;
        value11 = load<U32>(value15, 116) + (value1 * 28u);
        value1 = load<U32>(value11, 24);
        word1 = value1;
        if (word1 == 4294967295u) goto done92;
        value8 = load<U32>(value15, 140) + (value1 * 12u);
        value4 = load<U32>(value8, 8);
        value6 = load<U32>(value8, 0);
        value1 = value4 + (value6 << 2);
        if (!value6) goto done93;
        do {
            if (load<U32>(value4, 0) == value12) goto done93;
            value4 = value4 + 4u;
            word1 = value4;
        } while (word1 != value1);
        goto done92;
    done93:;
        if (value1 == value4) goto done92;
        value5 = load<U32>(value4, 0);
        value1 = value1 - 4u;
        store<U32>(value4, 0, load<U32>(value1, 0));
        store<U32>(value1, 0, value5);
        value1 = value6 - 1u;
        store<U32>(value8, 0, value1);
        store<U32>(value12, 72, 4294967295u);
        if (value1) goto done92;
        value6 = load<U32>(value11, 24);
        value1 = load<U32>(value15, 148);
        word1 = value1;
        value10 = load<U32>(value15, 144);
        value9 = value10 + 1u;
        word2 = value9;
        if (word1 >= word2) {
            value5 = load<U32>(value15, 152);
            goto done95;
        }
        value5 = value1 ? (value1 << 1) : 16u;
        do {
            value1 = value5;
            value5 = value1 << 1;
        } while (value1 < value9);
        value8 = load<U32>(value15, 152);
        value5 = allocblock((value1 << 2));
        value4 = copymemory(value5, value8, (value10 << 2));
        freeblock(value8);
        store<U32>(value15, 152, value4);
        store<U32>(value15, 148, value1);
    done95:;
        store<U32>((value5 + (value10 << 2)), 0u, value6);
        store<U32>(value15, 144, value9);
        store<U32>(value11, 24, 4294967295u);
    done92:;
        value1 = load<U32>(value12, 76);
        word1 = value1;
        if (word1 != 4294967295u) {
            owners1566((load<U32>(value15, 164) + (value1 * 28u)), (value15 + 156u), value12);
        }
        value1 = load<U32>(value12, 80);
        word1 = value1;
        if (word1 != 4294967295u) {
            owners1565((load<U32>(value15, 212) + (value1 * 28u)), (value15 + 204u), value12);
        }
        value1 = load<U32>(value12, 84);
        word1 = value1;
        if (word1 == 4294967295u) goto done90;
        owners1564((load<U32>(value15, 260) + (value1 * 28u)), (value15 + 252u), value12);
    done90:;
        entities::releasesnapshotslot(world, value16, frame);
        word1 = load<U32>(world, 1452);
        goto done89;
    }
    word1 = value5;
done89:;
    value5 = word1 + 1u;
    store<U32>(word0, 1452, value5);
done87:;
    ++value7;
    word1 = value7;
    if (value2 != word1) goto repeat84;
    goto done69;
branch70:;
    value1 = value1 + value4;
    goto done67;
done69:;
    value4 = reader.position();
done68:;
    reader.seek((value4 + 1u));
repeat112:;
    // 遇到零控制代碼就結束，不再讀取標頭。
    if (reader.bitoffset()) {
        reader.setbitoffset(0);
        value1 = reader.position() + 1;
    } else {
        value1 = reader.position();
    }
    value6 = reader.length();
    if (value1 + 4 > value6) goto done67;
    reader.seek(value1 + 1);
    value9 = reader.data();
    value11 = entities::readhandlebytes(frame, value9, value1);
    if (!value11) {
        value1 += 4;
        goto done67;
    }
    value4 = 0;
    if (value6 >= value1 + 5) {
        reader.seek(value1 + 5);
        value4 = load<U8>(value9 + value1 + 4, 0);
    }
    value1 = entities::acquiresnapshotslot(world, value11, frame);
    value11 = entities::applysnapshotheader(value1, value4);
    if (!(value11 & 1u)) goto branch133;
    value12 = value1;
    value7 = 0u;
    value8 = 0u;
    value10 = 0u;
    value40 = 0.0;
    scratch13 = clientmem::pushframe(48);
    entities::installsnapshotcomponents(value12, frame, value11);
    value2 = load<U32>(value12, 64);
    if (value2) {
        store<U8>(value2, 12, reader.readbyte());
        store<U8>(value2, 13, reader.readbyte());
        store<U8>(value2, 14, reader.readbyte());
    }
    value15 = load<U32>(value12, 68);
    word0 = value15;
    if (!word0) goto done145;
    value6 = reader.data();
    value9 = reader.length();
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value4 = reader.position();
        value2 = value4 + 1u;
        reader.seek(value2);
        value1 = value4 + 2u;
        word0 = value1;
        if (word0 > value9) goto done146;
        reader.seek(value1);
        value2 = load<S8>((value2 + value6), 0u);
        value8 = value2 & 127u;
        if (S32(value2) >= 0) {
            value2 = value1;
            goto done146;
        }
        if (value1 != value9) goto done148;
        value2 = value1;
        goto done146;
    }
    value2 = reader.position();
    value1 = value2 + 1u;
    word0 = value1;
    if (word0 > value9) goto done146;
    reader.seek(value1);
    value4 = load<S8>((value2 + value6), 0u);
    value8 = value4 & 127u;
    if (S32(value4) >= 0) {
        value2 = value1;
        goto done146;
    }
    if (value1 == value9) {
        value2 = value1;
        goto done146;
    }
    value2 = value2 + 2u;
    word1 = value2;
    if (value9 < word1) {
        value2 = value1;
        goto done153;
    }
    reader.seek(value2);
    value7 = U32(load<U8>((value1 + value6), 0u));
done153:;
    value8 = ((value7 & 127u) << 7) | value8;
    if (S32(S8(value7)) >= 0) goto done146;
    if (value2 == value9) goto done146;
    value7 = 0u;
    value5 = value2 + 1u;
    if (value9 < value5) {
        value5 = value2;
    } else {
        value7 = reader.varpayload(value6, value2, value5);
    }
    value8 = reader.appendvarbyte(value8, value7, 14);
    if (!reader.morevarbytes(value7)) {
        value2 = value5;
        goto done146;
    }
    if (value5 == value9) {
        value2 = value5;
        goto done146;
    }
    value1 = value5 + 1u;
    word1 = value1;
    if (value9 < word1) {
        value2 = value5;
        goto done146;
    }
    reader.seek(value1);
    if (S32(U32(load<S8>((value5 + value6), 0u))) >= 0) {
        value2 = value1;
        goto done146;
    }
    if (value1 == value9) {
        value2 = value1;
        goto done146;
    }
    value2 = value1 + 1u;
    word0 = value2;
    if (word0 <= value9) goto done147;
    value2 = value1;
    goto done146;
done148:;
    value2 = value4 + 3u;
    word1 = value2;
    if (value9 < word1) {
        value2 = value1;
        goto done162;
    }
    reader.seek(value2);
    value10 = U32(load<U8>((value1 + value6), 0u));
done162:;
    value8 = ((value10 & 127u) << 7) | value8;
    if (S32(S8(value10)) >= 0) goto done146;
    if (value2 == value9) goto done146;
    value5 = value2 + 1u;
    word1 = value5;
    if (value9 < word1) {
        value5 = value2;
        goto done164;
    }
    reader.seek(value5);
    value7 = U32(load<U8>((value2 + value6), 0u));
done164:;
    value8 = ((value7 & 127u) << 14) | value8;
    if (S32(S8(value7)) >= 0) {
        value2 = value5;
        goto done146;
    }
    if (value5 == value9) {
        value2 = value5;
        goto done146;
    }
    value1 = value5 + 1u;
    word1 = value1;
    if (value9 < word1) {
        value2 = value5;
        goto done146;
    }
    reader.seek(value1);
    if (S32(U32(load<S8>((value5 + value6), 0u))) >= 0) {
        value2 = value1;
        goto done146;
    }
    if (value1 == value9) {
        value2 = value1;
        goto done146;
    }
    value2 = value1 + 1u;
    word0 = value2;
    if (word0 <= value9) goto done147;
    value2 = value1;
    goto done146;
done147:;
    reader.seek(value2);
done146:;
    store<U16>(value15, 12, value8);
    value5 = reader.data();
    value8 = 0u;
    value1 = value2 + 1u;
    word1 = value1;
    if (value9 < word1) {
        value6 = 0u;
        goto done171;
    }
    reader.seek(value1);
    value4 = load<S8>((value2 + value5), 0u);
    value6 = value4 & 127u;
    if (S32(value4) >= 0) {
        value2 = value1;
        goto done171;
    }
    if (value1 == value9) {
        value2 = value1;
        goto done171;
    }
    value10 = 0u;
    value2 = value2 + 2u;
    if (value9 < value2) {
        value2 = value1;
    } else {
        value10 = reader.varpayload(value5, value1, value2);
    }
    value6 = reader.appendvarbyte(value6, value10, 7);
    if (!reader.morevarbytes(value10)) goto done171;
    if (value2 == value9) goto done171;
    value4 = value2 + 1u;
    word0 = value4;
    if (word0 > value9) goto done171;
    reader.seek(value4);
    if (S32(U32(load<S8>((value2 + value5), 0u))) >= 0) {
        value2 = value4;
        goto done171;
    }
    if (value4 == value9) {
        value2 = value4;
        goto done171;
    }
    value1 = value4 + 1u;
    word1 = value1;
    if (value9 < word1) {
        value2 = value4;
        goto done171;
    }
    reader.seek(value1);
    if (S32(U32(load<S8>((value4 + value5), 0u))) >= 0) {
        value2 = value1;
        goto done171;
    }
    if (value1 == value9) {
        value2 = value1;
        goto done171;
    }
    value2 = value1 + 1u;
    word1 = value2;
    if (value9 < word1) {
        value2 = value1;
        goto done171;
    }
    reader.seek(value2);
done171:;
    store<U8>(value15, 14, value6);
    word0 = value15;
    value1 = value2 + 1u;
    word2 = value1;
    if (value9 >= word2) {
        reader.seek(value1);
        word1 = load<U8>((value2 + value5), 0u);
        goto done183;
    }
    word1 = 0u;
done183:;
    store<U8>(word0, 15, word1);
    store<U8>(value15, 16, reader.readbyte());
    value6 = reader.data();
    value9 = reader.length();
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value4 = reader.position();
        value2 = value4 + 1u;
        reader.seek(value2);
        value1 = value4 + 2u;
        word0 = value1;
        if (word0 > value9) goto done187;
        reader.seek(value1);
        value2 = load<S8>((value2 + value6), 0u);
        value8 = value2 & 127u;
        if (S32(value2) >= 0) {
            value2 = value1;
            goto done187;
        }
        if (value1 != value9) goto done188;
        value2 = value1;
        goto done187;
    }
    value2 = reader.position();
    value1 = value2 + 1u;
    word0 = value1;
    if (word0 > value9) goto done187;
    reader.seek(value1);
    value4 = load<S8>((value2 + value6), 0u);
    value8 = value4 & 127u;
    if (S32(value4) >= 0) {
        value2 = value1;
        goto done187;
    }
    if (value1 == value9) {
        value2 = value1;
        goto done187;
    }
    value7 = 0u;
    value2 = value2 + 2u;
    if (value9 < value2) {
        value2 = value1;
    } else {
        value7 = reader.varpayload(value6, value1, value2);
    }
    value8 = reader.appendvarbyte(value8, value7, 7);
    if (!reader.morevarbytes(value7)) goto done187;
    if (value2 == value9) goto done187;
    value7 = 0u;
    value5 = value2 + 1u;
    if (value9 < value5) {
        value5 = value2;
    } else {
        value7 = reader.varpayload(value6, value2, value5);
    }
    value8 = reader.appendvarbyte(value8, value7, 14);
    if (!reader.morevarbytes(value7)) {
        value2 = value5;
        goto done187;
    }
    if (value5 == value9) {
        value2 = value5;
        goto done187;
    }
    value2 = 0u;
    value7 = value5 + 1u;
    if (value9 < value7) {
        value7 = value5;
    } else {
        value2 = reader.varpayload(value6, value5, value7);
    }
    value8 = reader.appendvarbyte(value8, value2, 21);
    if (!reader.morevarbytes(value2)) {
        value2 = value7;
        goto done187;
    }
    if (value7 == value9) {
        value2 = value7;
        goto done187;
    }
    value5 = 0u;
    value2 = value7 + 1u;
    word1 = value2;
    if (value9 < word1) {
        value2 = value7;
        goto done203;
    }
    reader.seek(value2);
    value5 = U32(load<U8>((value6 + value7), 0u));
done203:;
    value8 = (value5 << 28) | value8;
    goto done187;
done188:;
    value10 = 0u;
    value2 = value4 + 3u;
    if (value9 < value2) {
        value2 = value1;
    } else {
        value10 = reader.varpayload(value6, value1, value2);
    }
    value8 = reader.appendvarbyte(value8, value10, 7);
    if (!reader.morevarbytes(value10)) goto done187;
    if (value2 == value9) goto done187;
    value7 = 0u;
    value5 = value2 + 1u;
    if (value9 < value5) {
        value5 = value2;
    } else {
        value7 = reader.varpayload(value6, value2, value5);
    }
    value8 = reader.appendvarbyte(value8, value7, 14);
    if (!reader.morevarbytes(value7)) {
        value2 = value5;
        goto done187;
    }
    if (value5 == value9) {
        value2 = value5;
        goto done187;
    }
    value2 = 0u;
    value7 = value5 + 1u;
    if (value9 < value7) {
        value7 = value5;
    } else {
        value2 = reader.varpayload(value6, value5, value7);
    }
    value8 = reader.appendvarbyte(value8, value2, 21);
    if (!reader.morevarbytes(value2)) {
        value2 = value7;
        goto done187;
    }
    if (value7 == value9) {
        value2 = value7;
        goto done187;
    }
    value5 = 0u;
    value2 = value7 + 1u;
    word1 = value2;
    if (value9 < word1) {
        value2 = value7;
        goto done215;
    }
    reader.seek(value2);
    value5 = U32(load<U8>((value6 + value7), 0u));
done215:;
    value8 = (value5 << 28) | value8;
done187:;
    store<U32>(value15, 20, value8);
    if (!(value11 & 2u)) goto done145;
    value8 = 0u;
    word0 = value15;
    value1 = value2 + 1u;
    word2 = value1;
    if (value9 >= word2) {
        reader.seek(value1);
        word1 = load<U8>((value2 + value6), 0u);
        goto done217;
    }
    word1 = 0u;
done217:;
    store<U8>(word0, 24, word1);
    value6 = reader.data();
    value9 = reader.length();
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value4 = reader.position();
        value2 = value4 + 1u;
        reader.seek(value2);
        value1 = value4 + 2u;
        word0 = value1;
        if (word0 > value9) goto done218;
        reader.seek(value1);
        value2 = load<S8>((value2 + value6), 0u);
        value8 = value2 & 127u;
        if (S32(value2) >= 0) {
            value2 = value1;
            goto done218;
        }
        if (value1 != value9) goto done219;
        value2 = value1;
        goto done218;
    }
    value2 = reader.position();
    value1 = value2 + 1u;
    word0 = value1;
    if (word0 > value9) goto done218;
    reader.seek(value1);
    value4 = load<S8>((value2 + value6), 0u);
    value8 = value4 & 127u;
    if (S32(value4) >= 0) {
        value2 = value1;
        goto done218;
    }
    if (value1 == value9) {
        value2 = value1;
        goto done218;
    }
    value7 = 0u;
    value2 = value2 + 2u;
    if (value9 < value2) {
        value2 = value1;
    } else {
        value7 = reader.varpayload(value6, value1, value2);
    }
    value8 = reader.appendvarbyte(value8, value7, 7);
    if (!reader.morevarbytes(value7)) goto done218;
    if (value2 == value9) goto done218;
    value7 = 0u;
    value5 = value2 + 1u;
    if (value9 < value5) {
        value5 = value2;
    } else {
        value7 = reader.varpayload(value6, value2, value5);
    }
    value8 = reader.appendvarbyte(value8, value7, 14);
    if (!reader.morevarbytes(value7)) {
        value2 = value5;
        goto done218;
    }
    if (value5 == value9) {
        value2 = value5;
        goto done218;
    }
    value2 = 0u;
    value7 = value5 + 1u;
    if (value9 < value7) {
        value7 = value5;
    } else {
        value2 = reader.varpayload(value6, value5, value7);
    }
    value8 = reader.appendvarbyte(value8, value2, 21);
    if (!reader.morevarbytes(value2)) {
        value2 = value7;
        goto done218;
    }
    if (value7 == value9) {
        value2 = value7;
        goto done218;
    }
    value2 = value7 + 1u;
    word1 = value2;
    if (value9 < word1) {
        value2 = value7;
        goto done218;
    }
    reader.seek(value2);
    value8 = (U32(load<U8>((value6 + value7), 0u)) << 28) | value8;
    goto done218;
done219:;
    value10 = 0u;
    value2 = value4 + 3u;
    if (value9 < value2) {
        value2 = value1;
    } else {
        value10 = reader.varpayload(value6, value1, value2);
    }
    value8 = reader.appendvarbyte(value8, value10, 7);
    if (!reader.morevarbytes(value10)) goto done218;
    if (value2 == value9) goto done218;
    value7 = 0u;
    value5 = value2 + 1u;
    if (value9 < value5) {
        value5 = value2;
    } else {
        value7 = reader.varpayload(value6, value2, value5);
    }
    value8 = reader.appendvarbyte(value8, value7, 14);
    if (!reader.morevarbytes(value7)) {
        value2 = value5;
        goto done218;
    }
    if (value5 == value9) {
        value2 = value5;
        goto done218;
    }
    value2 = 0u;
    value7 = value5 + 1u;
    if (value9 < value7) {
        value7 = value5;
    } else {
        value2 = reader.varpayload(value6, value5, value7);
    }
    value8 = reader.appendvarbyte(value8, value2, 21);
    if (!reader.morevarbytes(value2)) {
        value2 = value7;
        goto done218;
    }
    if (value7 == value9) {
        value2 = value7;
        goto done218;
    }
    value5 = 0u;
    value2 = value7 + 1u;
    word1 = value2;
    if (value9 < word1) {
        value2 = value7;
        goto done245;
    }
    reader.seek(value2);
    value5 = U32(load<U8>((value6 + value7), 0u)) << 28;
done245:;
    value8 = value5 | value8;
done218:;
    store<U32>(value15, 28, value8);
    word0 = value15;
    value1 = value2 + 1u;
    word2 = value1;
    if (value9 >= word2) {
        reader.seek(value1);
        word1 = load<U8>((value2 + value6), 0u);
        goto done247;
    }
    word1 = 0u;
done247:;
    store<U8>(word0, 32, word1);
    store<U64>(scratch13, 14, 0ull);
    store<U64>(scratch13, 8, 0ull);
    value2 = reader.alignbyte();
    value9 = reader.length() - value2;
    word0 = value9;
    if (word0 <= 13u) {
        value1 = scratch13 + 8u;
        word0 = fillmemory((value1 + value9), 0u, (14u - value9));
        word1 = reader.data() + value2;
        word0 = copymemory(value1, word1, value9);
        goto done250;
    }
    value1 = reader.data() + value2;
    store<U64>(scratch13, 8, load<U64>(value1, 0));
    store<U64>(scratch13, 14, load<U64>(value1, 6));
    value9 = 14u;
done250:;
    reader.seek((value2 + value9));
    store<U64>(value15, 39, load<U64>(scratch13, 14));
    store<U64>(value15, 33, load<U64>(scratch13, 8));
    store<F32>(value15, 48, reader.readfloat());
    value1 = scratch13 + 8u;
    recordwriters479(value1, frame);
    store<U16>(value15, 52, U32(load<U16>(scratch13, 8)));
    recordwriters479(value1, frame);
    store<U16>(value15, 54, U32(load<U16>(scratch13, 8)));
    recordwriters479(value1, frame);
    store<U16>(value15, 56, U32(load<U16>(scratch13, 8)));
    recordwriters479(value1, frame);
    store<U16>(value15, 58, U32(load<U16>(scratch13, 8)));
    recordwriters479(value1, frame);
    store<U16>(value15, 60, U32(load<U16>(scratch13, 8)));
    recordwriters479(value1, frame);
    store<U16>(value15, 62, U32(load<U16>(scratch13, 8)));
    recordwriters479(value1, frame);
    store<U16>((value15 + 64u), 0u, U32(load<U16>(scratch13, 8)));
    recordwriters479(value1, frame);
    store<U16>(value15, 66, U32(load<U16>(scratch13, 8)));
    recordwriters479(value1, frame);
    store<U16>(value15, 68, U32(load<U16>(scratch13, 8)));
    recordwriters479(value1, frame);
    store<U16>(value15, 70, U32(load<U16>(scratch13, 8)));
    recordwriters479(value1, frame);
    store<U16>(value15, 72, U32(load<U16>(scratch13, 8)));
    recordwriters479(value1, frame);
    store<U16>(value15, 74, U32(load<U16>(scratch13, 8)));
    recordwriters479(value1, frame);
    store<U16>(value15, 76, U32(load<U16>(scratch13, 8)));
    recordwriters479(value1, frame);
    store<U16>(value15, 78, U32(load<U16>(scratch13, 8)));
    recordwriters479(value1, frame);
    store<U16>(value15, 80, U32(load<U16>(scratch13, 8)));
    recordwriters479(value1, frame);
    store<U16>(value15, 82, U32(load<U16>(scratch13, 8)));
    recordwriters479(value1, frame);
    store<U16>(value15, 84, U32(load<U16>(scratch13, 8)));
    recordwriters479(value1, frame);
    store<U16>(value15, 86, U32(load<U16>(scratch13, 8)));
    recordwriters479(value1, frame);
    store<U16>(value15, 88, U32(load<U16>(scratch13, 8)));
    recordwriters479(value1, frame);
    store<U16>(value15, 90, U32(load<U16>(scratch13, 8)));
    store<U8>(value15, 172, reader.readbyte());
    value4 = load<U8>(value15, 192);
    word0 = value4;
    if (!word0) goto done258;
    value39 = clockms();
    real1 = load<F32>(value15, 176);
    value32 = load<F32>(value15, 180);
    decimal2 = (value39 - load<F64>(value15, 184)) / 120.0;
    decimal2 = __builtin_wasm_max_f64(decimal2, 0.0);
    store<F32>(value15, 180, (F32((((F64((real1 - value32))) * __builtin_wasm_min_f64(decimal2, 1.0)) + F64(value32)))));
    store<F64>(value15, 184, clockms());
    if (load<U8>(value15, 192)) goto done258;
    store<U8>(value15, 192, 1u);
done258:;
    {
        const U32 pos = reader.alignbyte();
        const F32 decoded = pos + 4u <= reader.length() ? reader.readfloatpayload(pos) : 0.0f;
        store<F32>(value15, 176, decoded);
    }
    if (value4) goto done145;
    store<F64>(value15, 184, clockms());
    if (!load<U8>(value15, 192)) {
        store<U8>(value15, 192, 1u);
    }
    store<F32>(value15, 180, load<F32>(value15, 176));
done145:;
    value2 = load<U32>(value12, 72);
    if (value2) {
        store<U8>(value2, 12, reader.readbyte());
        recordwriters479((scratch13 + 8u), frame);
        store<U16>(value2, 13, U32(load<U16>(scratch13, 8)));
    }
    value5 = load<U32>(value12, 76);
    word0 = value5;
    if (!word0) goto done267;
    store<U8>(value5, 12, reader.readbyte());
    value4 = load<U8>(value5, 32);
    word0 = value4;
    if (!word0) goto done271;
    value39 = clockms();
    real1 = load<F32>(value5, 16);
    value32 = load<F32>(value5, 20);
    decimal2 = (value39 - load<F64>(value5, 24)) / 120.0;
    decimal2 = __builtin_wasm_max_f64(decimal2, 0.0);
    store<F32>(value5, 20, (F32((((F64((real1 - value32))) * __builtin_wasm_min_f64(decimal2, 1.0)) + F64(value32)))));
    store<F64>(value5, 24, clockms());
    if (load<U8>(value5, 32)) goto done271;
    store<U8>(value5, 32, 1u);
done271:;
    {
        const U32 pos = reader.alignbyte();
        const F32 decoded = pos + 4u <= reader.length() ? reader.readfloatpayload(pos) : 0.0f;
        store<F32>(value5, 16, decoded);
    }
    if (value4) goto done267;
    store<F64>(value5, 24, clockms());
    if (!load<U8>(value5, 32)) {
        store<U8>(value5, 32, 1u);
    }
    store<F32>(value5, 20, load<F32>(value5, 16));
done267:;
    if (!(U32(load<U8>(value12, 57)) & 16u)) goto done276;
    value8 = load<U32>(value12, 28);
    value34 = (U64(((value8 & 32767u) ^ (value8 >> 15)))) * 3432918353ull;
    value34 = (value34 >> (32ull & 63)) ^ value34;
    value36 = (value34 & 127ull) * 72340172838076673ull;
    value1 = U32(value34) >> 7;
    value2 = load<U32>(value12, 0);
    value4 = load<U32>(value2, 220);
    value7 = load<U32>(value2, 228);
    value2 = load<U32>(value2, 216);
    value6 = 0u;
repeat277:;
    value5 = value1 & value7;
    value34 = (load<U64>((value2 + value5), 0u)) ^ value36;
    value35 = ((value34 ^ 18446744073709551615ull) & (value34 - 72340172838076673ull)) & 9259542123273814144ull;
    wide0 = value35;
    if (!U32(!wide0)) {
        do {
            value1 = value4 + ((((U32(U64(__builtin_ctzg(value35, 64))) >> 3) + value5) & value7) << 3);
            word0 = value1;
            if (load<U32>(word0, 0) == value8) goto done278;
            value35 = (value35 - 1ull) & value35;
            wide0 = value35;
        } while (wide0 != 0ull);
    }
    value6 = value6 + 8u;
    value1 = value6 + value5;
    goto repeat277;
done278:;
    value15 = load<U32>(value1, 4);
    word0 = value15;
    if (!word0) goto done276;
    value9 = reader.data();
    value10 = reader.length();
    if (reader.bitoffset()) {
        value4 = 0u;
        reader.setbitoffset(0u);
        value5 = reader.position();
        value1 = value5 + 1u;
        reader.seek(value1);
        value2 = value5 + 2u;
        word0 = value2;
        if (word0 > value10) goto done281;
        reader.seek(value2);
        value1 = load<S8>((value1 + value9), 0u);
        value4 = value1 & 127u;
        if (S32(value1) >= 0) {
            value1 = value2;
            goto done281;
        }
        if (value2 != value10) goto done282;
        value1 = value2;
        goto done281;
    }
    value4 = 0u;
    value1 = reader.position();
    value2 = value1 + 1u;
    word0 = value2;
    if (word0 > value10) goto done281;
    reader.seek(value2);
    value5 = load<S8>((value1 + value9), 0u);
    value4 = value5 & 127u;
    if (S32(value5) >= 0) {
        value1 = value2;
        goto done281;
    }
    if (value2 == value10) {
        value1 = value2;
        goto done281;
    }
    value6 = 0u;
    value1 = value1 + 2u;
    if (value10 < value1) {
        value1 = value2;
    } else {
        value6 = reader.varpayload(value9, value2, value1);
    }
    value4 = reader.appendvarbyte(value4, value6, 7);
    if (!reader.morevarbytes(value6)) goto done281;
    if (value1 == value10) goto done281;
    value6 = 0u;
    value8 = value1 + 1u;
    if (value10 < value8) {
        value8 = value1;
    } else {
        value6 = reader.varpayload(value9, value1, value8);
    }
    value4 = reader.appendvarbyte(value4, value6, 14);
    if (!reader.morevarbytes(value6)) {
        value1 = value8;
        goto done281;
    }
    if (value8 == value10) {
        value1 = value8;
        goto done281;
    }
    value1 = 0u;
    value6 = value8 + 1u;
    if (value10 < value6) {
        value6 = value8;
    } else {
        value1 = reader.varpayload(value9, value8, value6);
    }
    value4 = reader.appendvarbyte(value4, value1, 21);
    if (!reader.morevarbytes(value1)) {
        value1 = value6;
        goto done281;
    }
    if (value6 == value10) {
        value1 = value6;
        goto done281;
    }
    value1 = value6 + 1u;
    word1 = value1;
    if (value10 < word1) {
        value1 = value6;
        goto done281;
    }
    reader.seek(value1);
    value4 = (U32(load<U8>((value6 + value9), 0u)) << 28) | value4;
    goto done281;
done282:;
    value7 = 0u;
    value1 = value5 + 3u;
    if (value10 < value1) {
        value1 = value2;
    } else {
        value7 = reader.varpayload(value9, value2, value1);
    }
    value4 = reader.appendvarbyte(value4, value7, 7);
    if (!reader.morevarbytes(value7)) goto done281;
    if (value1 == value10) goto done281;
    value6 = 0u;
    value8 = value1 + 1u;
    if (value10 < value8) {
        value8 = value1;
    } else {
        value6 = reader.varpayload(value9, value1, value8);
    }
    value4 = reader.appendvarbyte(value4, value6, 14);
    if (!reader.morevarbytes(value6)) {
        value1 = value8;
        goto done281;
    }
    if (value8 == value10) {
        value1 = value8;
        goto done281;
    }
    value1 = 0u;
    value6 = value8 + 1u;
    if (value10 < value6) {
        value6 = value8;
    } else {
        value1 = reader.varpayload(value9, value8, value6);
    }
    value4 = reader.appendvarbyte(value4, value1, 21);
    if (!reader.morevarbytes(value1)) {
        value1 = value6;
        goto done281;
    }
    if (value6 == value10) {
        value1 = value6;
        goto done281;
    }
    value8 = 0u;
    value1 = value6 + 1u;
    word1 = value1;
    if (value10 < word1) {
        value1 = value6;
        goto done308;
    }
    reader.seek(value1);
    value8 = U32(load<U8>((value6 + value9), 0u)) << 28;
done308:;
    value4 = value4 | value8;
done281:;
    store<U32>(value15, 12, value4);
    value6 = reader.data();
    value2 = value1 + 1u;
    word1 = value2;
    if (value10 < word1) {
        value4 = 0u;
        goto done310;
    }
    reader.seek(value2);
    value5 = load<S8>((value1 + value6), 0u);
    value4 = value5 & 127u;
    if (S32(value5) >= 0) {
        value1 = value2;
        goto done310;
    }
    if (value2 == value10) {
        value1 = value2;
        goto done310;
    }
    value7 = 0u;
    value1 = value1 + 2u;
    if (value10 < value1) {
        value1 = value2;
    } else {
        value7 = reader.varpayload(value6, value2, value1);
    }
    value4 = reader.appendvarbyte(value4, value7, 7);
    if (!reader.morevarbytes(value7)) goto done310;
    if (value1 == value10) goto done310;
    value7 = 0u;
    value8 = value1 + 1u;
    if (value10 < value8) {
        value8 = value1;
    } else {
        value7 = reader.varpayload(value6, value1, value8);
    }
    value4 = reader.appendvarbyte(value4, value7, 14);
    if (!reader.morevarbytes(value7)) {
        value1 = value8;
        goto done310;
    }
    if (value8 == value10) {
        value1 = value8;
        goto done310;
    }
    value2 = value8 + 1u;
    word1 = value2;
    if (value10 < word1) {
        value1 = value8;
        goto done310;
    }
    reader.seek(value2);
    if (S32(U32(load<S8>((value6 + value8), 0u))) >= 0) {
        value1 = value2;
        goto done310;
    }
    if (value2 == value10) {
        value1 = value2;
        goto done310;
    }
    value1 = value2 + 1u;
    word1 = value1;
    if (value10 < word1) {
        value1 = value2;
        goto done310;
    }
    reader.seek(value1);
done310:;
    store<U16>(value15, 16, value4);
    word0 = value15;
    value2 = value1 + 1u;
    word2 = value2;
    if (value10 >= word2) {
        reader.seek(value2);
        word1 = load<U8>((value1 + value6), 0u);
        goto done324;
    }
    word1 = 0u;
done324:;
    store<U8>(word0, 18, word1);
    store<U8>(value15, 19, reader.readbyte());
    value1 = reader.alignbyte();
    value2 = 0u;
    value4 = 0u;
    if (value1 != reader.length()) {
        value4 = 1u;
        word0 = reader.data() + value1;
        value2 = U32(load<U8>(word0, 0)) & 3u;
    }
    reader.seek((value1 + value4));
    store<U8>(value15, 20, value2);
    value10 = value15 + 24u;
    value4 = 0u;
    do {
        word0 = load<U32>(value15, 0);
        value8 = load<U32>(word0, 0);
        value2 = reader.alignbyte();
        word0 = scratch13;
        value6 = value2 + 4u;
        word1 = value6;
        if (word1 <= reader.length()) {
            value5 = value2 + 1u;
            reader.seek(value5);
            value9 = reader.data();
            value7 = U32(load<U8>((value9 + value2), 0u));
            value1 = value2 + 2u;
            reader.seek(value1);
            value5 = U32(load<U8>((value5 + value9), 0u));
            value2 = value2 + 3u;
            reader.seek(value2);
            value1 = U32(load<U8>((value1 + value9), 0u));
            reader.seek(value6);
            word1 = ((value7 | (value5 << 8)) | (value1 << 16)) | (U32(load<U8>((value2 + value9), 0u)) << 24);
            goto done334;
        }
        word1 = 0u;
    done334:;
        store<U32>(word0, 32, U32(__builtin_rotateleft32(word1, 15u)));
        value1 = scratch13 + 8u;
        bindreference(value1, value8, (scratch13 + 32u));
        value2 = (value4 * 12u) + value10;
        word1 = value2;
        if (value1 == word1) {
            value1 = load<U32>(scratch13, 12);
            word0 = load<U32>(scratch13, 16);
            goto done335;
        }
        value1 = load<U32>(value2, 4);
        store<U32>(value1, 8, load<U32>(value2, 8));
        store<U32>(load<U32>(value2, 8), 4u, value1);
        store<U32>(value2, 8, value2);
        value1 = load<U32>(scratch13, 12);
        store<U32>(value2, 0, load<U32>(scratch13, 8));
        value9 = value2 + 8u;
        if ((scratch13 + 8u) == value1) {
            store<U32>(value2, 4, value2);
            goto done337;
        }
        store<U32>(value2, 4, value1);
        store<U32>(value2, 8, load<U32>(scratch13, 16));
        store<U32>(value1, 8, value2);
        value9 = load<U32>(scratch13, 16) + 4u;
    done337:;
        store<U32>(value9, 0, value2);
        store<U32>(scratch13, 8, 0u);
        value1 = scratch13 + 8u;
        store<U32>(scratch13, 16, value1);
        store<U32>(scratch13, 12, value1);
        word0 = value1;
    done335:;
        value2 = word0;
        store<U32>(value1, 8, value2);
        store<U32>(load<U32>(scratch13, 16), 4u, value1);
        ++value4;
        word0 = value4;
    } while (word0 != 8u);
done276:;
    value2 = load<U32>(value12, 80);
    if (value2) {
        store<U8>(value2, 12, reader.readbyte());
        store<U8>(value2, 13, reader.readbyte());
    }
    value9 = load<U32>(value12, 84);
    word0 = value9;
    if (!word0) goto done346;
    value31 = load<F32>(value9, 12);
    value2 = reader.alignbyte();
    value32 = 0.0f;
    value4 = value2 + 4u;
    word0 = value4;
    value1 = reader.length();
    word1 = value1;
    if (word0 > word1) {
        value4 = value2;
        goto done349;
    }
    word0 = reader.data() + value2;
    value33 = load<F32>(word0, 0);
    reader.seek(value4);
    value32 = __builtin_fabsf(value33);
    word3 = value32 >= __builtin_inff();
    word2 = value32 < 1.1754944e-38f;
    value32 = word2 ? 0.0f : (U32(value33 == value33) ? (word3 ? 0.0f : value33) : 0.0f);
done349:;
    store<F32>(value9, 12, value32);
    if (value31 != value32) {
        store<U8>(value9, 168, 1u);
        store<F64>(value9, 160, F64(load<F32>(value9, 12)));
    }
    value31 = load<F32>(value9, 16);
    value32 = 0.0f;
    value2 = value4 + 4u;
    word1 = value2;
    if (value1 < word1) {
        value2 = value4;
        goto done352;
    }
    word0 = reader.data() + value4;
    value33 = load<F32>(word0, 0);
    reader.seek(value2);
    value32 = __builtin_fabsf(value33);
    word3 = value32 >= __builtin_inff();
    word2 = value32 < 1.1754944e-38f;
    value32 = word2 ? 0.0f : (U32(value33 == value33) ? (word3 ? 0.0f : value33) : 0.0f);
done352:;
    store<F32>(value9, 16, value32);
    if (value31 != value32) {
        store<U8>(value9, 184, 1u);
        store<F64>(value9, 176, F64(load<F32>(value9, 16)));
    }
    word0 = load<U32>(value9, 0);
    value6 = load<U32>(word0, 0);
    value4 = 0u;
    value7 = value2 + 4u;
    word1 = value7;
    if (value1 >= word1) {
        value4 = value2 + 1u;
        reader.seek(value4);
        value8 = reader.data();
        value5 = U32(load<U8>((value8 + value2), 0u));
        value1 = value2 + 2u;
        reader.seek(value1);
        value4 = U32(load<U8>((value4 + value8), 0u));
        value2 = value2 + 3u;
        reader.seek(value2);
        value1 = U32(load<U8>((value1 + value8), 0u));
        reader.seek(value7);
        value4 = ((value5 | (value4 << 8)) | (value1 << 16)) | (U32(load<U8>((value2 + value8), 0u)) << 24);
    }
    value7 = value9 + 20u;
    store<U32>(scratch13, 24, U32(__builtin_rotateleft32(value4, 15u)));
    value1 = scratch13 + 32u;
    bindreference(value1, value6, (scratch13 + 24u));
    value5 = load<U32>(scratch13, 32);
    store<U32>(scratch13, 8, value5);
    store<U32>(scratch13, 16, (scratch13 + 8u));
    value2 = load<U32>(scratch13, 36);
    word1 = value2;
    if (value1 == word1) {
        store<U32>(scratch13, 12, (scratch13 + 8u));
        word0 = scratch13 + 16u;
        goto done356;
    }
    store<U32>(scratch13, 12, value2);
    store<U32>(scratch13, 16, load<U32>(scratch13, 40));
    store<U32>(value2, 8, (scratch13 + 8u));
    word0 = load<U32>(scratch13, 40) + 4u;
done356:;
    value2 = scratch13 + 8u;
    store<U32>(word0, 0, value2);
    store<U32>(scratch13, 32, 0u);
    value1 = scratch13 + 32u;
    store<U32>(scratch13, 40, value1);
    store<U32>(scratch13, 36, value1);
    if (value2 == value7) {
        value2 = load<U32>(scratch13, 12);
        word0 = load<U32>(scratch13, 16);
        goto done358;
    }
    value1 = load<U32>(value9, 24);
    value4 = value9 + 28u;
    store<U32>(value1, 8, load<U32>(value4, 0));
    store<U32>(load<U32>(value9, 28), 4u, value1);
    store<U32>(value9, 28, value7);
    value1 = load<U32>(scratch13, 12);
    store<U32>(value9, 20, value5);
    if ((scratch13 + 8u) == value1) {
        store<U32>(value9, 24, value7);
        goto done360;
    }
    store<U32>(value9, 24, value1);
    store<U32>(value9, 28, load<U32>(scratch13, 16));
    store<U32>(value1, 8, value7);
    value4 = load<U32>(scratch13, 16) + 4u;
done360:;
    store<U32>(value4, 0, value7);
    store<U32>(scratch13, 8, 0u);
    value2 = scratch13 + 8u;
    store<U32>(scratch13, 16, value2);
    store<U32>(scratch13, 12, value2);
    word0 = value2;
done358:;
    value1 = word0;
    store<U32>(value2, 8, value1);
    store<U32>(load<U32>(scratch13, 16), 4u, value2);
    value1 = load<U32>(scratch13, 36);
    store<U32>(value1, 8, load<U32>(scratch13, 40));
    store<U32>(load<U32>(scratch13, 40), 4u, value1);
    value39 = load<F64>(value9, 32);
    value2 = reader.alignbyte();
    value7 = value2 + 2u;
    word0 = value7;
    if (word0 <= reader.length()) {
        value5 = value2 + 1u;
        reader.seek(value5);
        value4 = reader.data();
        value1 = U32(load<U8>((value2 + value4), 0u));
        reader.seek(value7);
        value40 = (F64(((U32(load<U8>((value4 + value5), 0u)) << 8) | value1))) * 9.587526218325454e-05;
    }
    store<F64>(value9, 32, value40);
    if (value39 == value40) goto done346;
    store<U8>(value9, 200, 1u);
    store<F64>(value9, 192, load<F64>(value9, 32));
done346:;
    value9 = load<U32>(value12, 88);
    if (!value9) goto branch365;
    store<U8>(value9, 12, reader.readbyte());
    value8 = reader.data();
    value1 = reader.length();
    if (reader.bitoffset()) {
        value4 = 0u;
        reader.setbitoffset(0u);
        value6 = reader.position();
        value5 = value6 + 1u;
        reader.seek(value5);
        value2 = value6 + 2u;
        word0 = value2;
        if (word0 > value1) goto done373;
        reader.seek(value2);
        value5 = load<S8>((value5 + value8), 0u);
        value4 = value5 & 127u;
        if (S32(value5) >= 0) goto done374;
        if (value1 == value2) goto done374;
        value7 = 0u;
        value6 = value6 + 3u;
        word0 = value6;
        if (word0 <= value1) goto done376;
        value6 = value2;
        goto done375;
    }
    value4 = 0u;
    value6 = reader.position();
    value2 = value6 + 1u;
    word0 = value2;
    if (word0 > value1) goto done373;
    reader.seek(value2);
    value5 = load<S8>((value6 + value8), 0u);
    value4 = value5 & 127u;
    if (S32(value5) >= 0) goto done374;
    if (value1 == value2) goto done374;
    value7 = 0u;
    value5 = value6 + 2u;
    if (value1 < value5) {
        value5 = value2;
    } else {
        value7 = reader.varpayload(value8, value2, value5);
    }
    value4 = reader.appendvarbyte(value4, value7, 7);
    if (!reader.morevarbytes(value7)) goto done374;
    if (value1 == value5) goto done374;
    value7 = 0u;
    value6 = value5 + 1u;
    if (value1 < value6) {
        value6 = value5;
    } else {
        value7 = reader.varpayload(value8, value5, value6);
    }
    value4 = reader.appendvarbyte(value4, value7, 14);
    if (!reader.morevarbytes(value7)) goto done374;
    if (value1 == value6) goto done374;
    value5 = 0u;
    value7 = value6 + 1u;
    if (value1 < value7) {
        value7 = value6;
    } else {
        value5 = reader.varpayload(value8, value6, value7);
    }
    value4 = reader.appendvarbyte(value4, value5, 21);
    if (!reader.morevarbytes(value5)) goto done374;
    if (value1 == value7) goto done374;
    value2 = value7 + 1u;
    word1 = value2;
    if (value1 >= word1) {
        reader.seek(value2);
        word0 = U32(load<U8>((value7 + value8), 0u)) << 28;
        goto done384;
    }
    word0 = 0u;
done384:;
    value4 = word0 | value4;
    goto done374;
done376:;
    reader.seek(value6);
    value7 = U32(load<U8>((value2 + value8), 0u));
done375:;
    value4 = ((value7 & 127u) << 7) | value4;
    if (S32(S8(value7)) >= 0) goto done374;
    if (value1 == value6) goto done374;
    value7 = 0u;
    value5 = value6 + 1u;
    if (value1 < value5) {
        value5 = value6;
    } else {
        value7 = reader.varpayload(value8, value6, value5);
    }
    value4 = reader.appendvarbyte(value4, value7, 14);
    if (!reader.morevarbytes(value7)) goto done374;
    if (value1 == value5) goto done374;
    value6 = 0u;
    value7 = value5 + 1u;
    if (value1 < value7) {
        value7 = value5;
    } else {
        value6 = reader.varpayload(value8, value5, value7);
    }
    value4 = reader.appendvarbyte(value4, value6, 21);
    if (!reader.morevarbytes(value6)) goto done374;
    if (value1 == value7) goto done374;
    value2 = value7 + 1u;
    word1 = value2;
    if (value1 >= word1) {
        reader.seek(value2);
        word0 = U32(load<U8>((value7 + value8), 0u)) << 28;
        goto done389;
    }
    word0 = 0u;
done389:;
    value4 = word0 | value4;
done374:;
    if (value4 > 1u) goto done372;
done373:;
    recordwriters2371(frame, (value9 + 13u), value4);
    value8 = reader.data();
    value1 = reader.length();
    if (!reader.bitoffset()) goto done372;
    value4 = 0u;
    reader.setbitoffset(0u);
    value6 = reader.position();
    value5 = value6 + 1u;
    reader.seek(value5);
    value2 = value6 + 2u;
    word0 = value2;
    if (word0 > value1) goto done369;
    reader.seek(value2);
    value5 = load<S8>((value5 + value8), 0u);
    value4 = value5 & 127u;
    if (S32(value5) >= 0) goto done369;
    if (value1 == value2) goto done369;
    value7 = 0u;
    value6 = value6 + 3u;
    word0 = value6;
    if (!(word0 <= value1)) {
        value6 = value2;
        goto done370;
    done372:;
        value4 = 0u;
        value6 = reader.position();
        value2 = value6 + 1u;
        word0 = value2;
        if (word0 > value1) goto done369;
        reader.seek(value2);
        value5 = load<S8>((value6 + value8), 0u);
        value4 = value5 & 127u;
        if (S32(value5) >= 0) goto done369;
        if (value1 == value2) goto done369;
        value7 = 0u;
        value5 = value6 + 2u;
        if (value1 < value5) {
            value5 = value2;
        } else {
            value7 = reader.varpayload(value8, value2, value5);
        }
        value4 = reader.appendvarbyte(value4, value7, 7);
        if (!reader.morevarbytes(value7)) goto done369;
        if (value1 == value5) goto done369;
        value7 = 0u;
        value6 = value5 + 1u;
        if (value1 < value6) {
            value6 = value5;
        } else {
            value7 = reader.varpayload(value8, value5, value6);
        }
        value4 = reader.appendvarbyte(value4, value7, 14);
        if (!reader.morevarbytes(value7)) goto done369;
        if (value1 == value6) goto done369;
        value5 = 0u;
        value7 = value6 + 1u;
        if (value1 < value7) {
            value7 = value6;
        } else {
            value5 = reader.varpayload(value8, value6, value7);
        }
        value4 = reader.appendvarbyte(value4, value5, 21);
        if (!reader.morevarbytes(value5)) goto done369;
        if (value1 == value7) goto done369;
        value2 = value7 + 1u;
        word1 = value2;
        if (value1 >= word1) {
            reader.seek(value2);
            word0 = U32(load<U8>((value7 + value8), 0u)) << 28;
            goto done396;
        }
        word0 = 0u;
    done396:;
        value4 = word0 | value4;
        goto done369;
    }
    reader.seek(value6);
    value7 = U32(load<U8>((value2 + value8), 0u));
done370:;
    value4 = ((value7 & 127u) << 7) | value4;
    if (S32(S8(value7)) >= 0) goto done369;
    if (value1 == value6) goto done369;
    value7 = 0u;
    value5 = value6 + 1u;
    if (value1 < value5) {
        value5 = value6;
    } else {
        value7 = reader.varpayload(value8, value6, value5);
    }
    value4 = reader.appendvarbyte(value4, value7, 14);
    if (!reader.morevarbytes(value7)) goto done369;
    if (value1 == value5) goto done369;
    value6 = 0u;
    value7 = value5 + 1u;
    if (value1 < value7) {
        value7 = value5;
    } else {
        value6 = reader.varpayload(value8, value5, value7);
    }
    value4 = reader.appendvarbyte(value4, value6, 21);
    if (!reader.morevarbytes(value6)) goto done369;
    if (value1 == value7) goto done369;
    value2 = value7 + 1u;
    word1 = value2;
    if (value1 >= word1) {
        reader.seek(value2);
        word0 = U32(load<U8>((value7 + value8), 0u)) << 28;
        goto done401;
    }
    word0 = 0u;
done401:;
    value4 = word0 | value4;
done369:;
    store<U32>(value9, 16, value4);
branch365:;
    value6 = load<U8>(value12, 58);
    word0 = value6;
    if (word0 & 1u) {
        word1 = load<U32>(value12, 0);
        value2 = load<U32>(word1, 1388);
        recordwriters1608(frame, (value2 + 20u));
        store<F64>(value2, 56, reader.readdouble());
        value6 = U32(load<U8>(value12, 58));
    }
    if (!(value6 & 2u)) goto done406;
    value9 = load<U32>(value12, 28);
    value34 = (U64(((value9 & 32767u) ^ (value9 >> 15)))) * 3432918353ull;
    value34 = (value34 >> (32ull & 63)) ^ value34;
    value36 = (value34 & 127ull) * 72340172838076673ull;
    value1 = U32(value34) >> 7;
    value2 = load<U32>(value12, 0);
    value4 = load<U32>(value2, 432);
    value8 = load<U32>(value2, 440);
    value2 = load<U32>(value2, 428);
    value5 = 0u;
repeat407:;
    value7 = value1 & value8;
    value34 = (load<U64>((value2 + value7), 0u)) ^ value36;
    value35 = ((value34 ^ 18446744073709551615ull) & (value34 - 72340172838076673ull)) & 9259542123273814144ull;
    wide0 = value35;
    if (!U32(!wide0)) {
        do {
            value1 = value4 + ((((U32(U64(__builtin_ctzg(value35, 64))) >> 3) + value7) & value8) << 3);
            word0 = value1;
            if (load<U32>(word0, 0) == value9) goto done408;
            value35 = (value35 - 1ull) & value35;
            wide0 = value35;
        } while (wide0 != 0ull);
    }
    value5 = value5 + 8u;
    value1 = value5 + value7;
    goto repeat407;
done408:;
    value1 = load<U32>(value1, 4);
    word0 = value1;
    if (!word0) goto done406;
    store<U8>(value1, 12, reader.readbyte());
    value6 = U32(load<U8>(value12, 58));
done406:;
    if (!(value6 & 4u)) goto done414;
    value9 = load<U32>(value12, 28);
    value34 = (U64(((value9 & 32767u) ^ (value9 >> 15)))) * 3432918353ull;
    value34 = (value34 >> (32ull & 63)) ^ value34;
    value36 = (value34 & 127ull) * 72340172838076673ull;
    value1 = U32(value34) >> 7;
    value2 = load<U32>(value12, 0);
    value4 = load<U32>(value2, 500);
    value8 = load<U32>(value2, 508);
    value2 = load<U32>(value2, 496);
    value5 = 0u;
repeat415:;
    value7 = value1 & value8;
    value34 = (load<U64>((value2 + value7), 0u)) ^ value36;
    value35 = ((value34 ^ 18446744073709551615ull) & (value34 - 72340172838076673ull)) & 9259542123273814144ull;
    wide0 = value35;
    if (!U32(!wide0)) {
        do {
            value1 = value4 + ((((U32(U64(__builtin_ctzg(value35, 64))) >> 3) + value7) & value8) << 3);
            word0 = value1;
            if (load<U32>(word0, 0) == value9) goto done416;
            value35 = (value35 - 1ull) & value35;
            wide0 = value35;
        } while (wide0 != 0ull);
    }
    value5 = value5 + 8u;
    value1 = value5 + value7;
    goto repeat415;
done416:;
    value10 = load<U32>(value1, 4);
    word0 = value10;
    if (!word0) goto done414;
    word0 = load<U32>(value10, 0);
    value6 = load<U32>(word0, 0);
    value2 = reader.alignbyte();
    value7 = value2 + 4u;
    store<U32>(scratch13, 32, reader.readhandleat(value2));
    value1 = scratch13 + 8u;
    bindreference(value1, value6, (scratch13 + 32u));
    value2 = load<U32>(value10, 16);
    value9 = value10 + 20u;
    value8 = load<U32>(value9, 0);
    value4 = value10 + 12u;
    word1 = value4;
    if (value1 != word1) {
        store<U32>(value2, 8, value8);
        store<U32>(load<U32>(value10, 20), 4u, value2);
        store<U32>(value10, 20, value4);
        value1 = load<U32>(scratch13, 12);
        store<U32>(value10, 12, load<U32>(scratch13, 8));
        if ((scratch13 + 8u) == value1) {
            store<U32>(value10, 16, value4);
            goto done423;
        }
        store<U32>(value10, 16, value1);
        store<U32>(value10, 20, load<U32>(scratch13, 16));
        store<U32>(value1, 8, value4);
        value9 = load<U32>(scratch13, 16) + 4u;
    done423:;
        store<U32>(value9, 0, value4);
        store<U32>(scratch13, 8, 0u);
        value2 = scratch13 + 8u;
        store<U32>(scratch13, 16, value2);
        store<U32>(scratch13, 12, value2);
        value8 = value2;
    }
    store<U32>(value2, 8, value8);
    store<U32>(load<U32>(scratch13, 16), 4u, value2);
    recordwriters2370((scratch13 + 8u), frame);
    store<U64>(value10, 24, load<U64>(scratch13, 8));
    value34 = load<U64>(scratch13, 16);
    store<U64>(scratch13, 16, 0ull);
    value2 = load<U32>(value10, 36);
    store<U64>(value10, 32, value34);
    if (!value2) goto done425;
    value1 = load<U32>(value2, 4);
    store<U32>(value2, 4, (value1 - 1u));
    if (value1) goto done425;
    word0 = value2;
    word1 = load<U32>(value2, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(value2);
done425:;
    value2 = load<U32>(scratch13, 20);
    word0 = value2;
    if (!word0) goto done426;
    value1 = load<U32>(value2, 4);
    store<U32>(value2, 4, (value1 - 1u));
    if (value1) goto done426;
    word0 = value2;
    word1 = load<U32>(value2, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(value2);
done426:;
    value2 = reader.alignbyte();
    value4 = 0u;
    value9 = 0u;
    if (value2 != reader.length()) {
        value9 = 1u;
        word0 = reader.data() + value2;
        value4 = U32(load<U8>(word0, 0)) & 1u;
    }
    reader.seek((value2 + value9));
    store<U8>(value10, 40, value4);
    value6 = U32(load<U8>(value12, 58));
done414:;
    if (value6 & 8u) {
        word1 = load<U32>(value12, 0);
        value2 = load<U32>(word1, 1388);
        recordwriters2369(frame, (value2 + 84u));
        store<F64>(value2, 88, reader.readdouble());
    }
    value18 = load<U32>(value12, 92);
    if (!value18) goto branch434;
    word0 = load<U32>(value18, 0);
    value8 = load<U32>(word0, 0);
    value1 = reader.alignbyte();
    word0 = scratch13;
    value6 = value1 + 4u;
    word1 = value6;
    if (word1 <= reader.length()) {
        value2 = value1 + 1u;
        reader.seek(value2);
        value9 = reader.data();
        value7 = U32(load<U8>((value9 + value1), 0u));
        value5 = value1 + 2u;
        reader.seek(value5);
        value4 = U32(load<U8>((value2 + value9), 0u));
        value2 = value1 + 3u;
        reader.seek(value2);
        value1 = U32(load<U8>((value5 + value9), 0u));
        reader.seek(value6);
        word1 = ((value7 | (value4 << 8)) | (value1 << 16)) | (U32(load<U8>((value2 + value9), 0u)) << 24);
        goto done437;
    }
    word1 = 0u;
done437:;
    store<U32>(word0, 32, U32(__builtin_rotateleft32(word1, 15u)));
    value2 = scratch13 + 8u;
    bindreference(value2, value8, (scratch13 + 32u));
    value1 = load<U32>(value18, 16);
    value9 = value18 + 20u;
    value8 = load<U32>(value9, 0);
    value4 = value18 + 12u;
    word1 = value4;
    if (value2 != word1) {
        store<U32>(value1, 8, value8);
        store<U32>(load<U32>(value18, 20), 4u, value1);
        store<U32>(value18, 20, value4);
        value1 = load<U32>(scratch13, 12);
        store<U32>(value18, 12, load<U32>(scratch13, 8));
        if ((scratch13 + 8u) == value1) {
            store<U32>(value18, 16, value4);
            goto done439;
        }
        store<U32>(value18, 16, value1);
        store<U32>(value18, 20, load<U32>(scratch13, 16));
        store<U32>(value1, 8, value4);
        value9 = load<U32>(scratch13, 16) + 4u;
    done439:;
        store<U32>(value9, 0, value4);
        store<U32>(scratch13, 8, 0u);
        value1 = scratch13 + 8u;
        store<U32>(scratch13, 16, value1);
        store<U32>(scratch13, 12, value1);
        value8 = value1;
    }
    store<U32>(value1, 8, value8);
    store<U32>(load<U32>(scratch13, 16), 4u, value1);
    indirect2368(frame, (value18 + 24u));
    browserhooks971(frame, (value18 + 40u));
    value5 = load<U8>(value18, 72);
    word0 = value5;
    if (!word0) goto done441;
    value40 = clockms();
    real1 = load<F32>(value18, 56);
    value32 = load<F32>(value18, 60);
    decimal2 = (value40 - load<F64>(value18, 64)) / 120.0;
    decimal2 = __builtin_wasm_max_f64(decimal2, 0.0);
    store<F32>(value18, 60, (F32((((F64((real1 - value32))) * __builtin_wasm_min_f64(decimal2, 1.0)) + F64(value32)))));
    store<F64>(value18, 64, clockms());
    if (load<U8>(value18, 72)) goto done441;
    store<U8>(value18, 72, 1u);
done441:;
    value2 = reader.alignbyte();
    word0 = value18;
    value4 = value2 + 4u;
    word1 = value4;
    value1 = reader.length();
    word2 = value1;
    if (word1 <= word2) {
        word1 = reader.data() + value2;
        value31 = load<F32>(word1, 0);
        reader.seek(value4);
        value32 = __builtin_fabsf(value31);
        word4 = value32 >= __builtin_inff();
        word3 = value32 < 1.1754944e-38f;
        real1 = word3 ? 0.0f : (U32(value31 == value31) ? (word4 ? 0.0f : value31) : 0.0f);
        goto done444;
    }
    real1 = 0.0f;
done444:;
    store<F32>(word0, 56, real1);
    if (value5) {
        value21 = frame + 8u;
        value8 = value18 + 80u;
        value2 = reader.data();
        goto done450;
    }
    store<F64>(value18, 64, clockms());
    if (!load<U8>(value18, 72)) {
        store<U8>(value18, 72, 1u);
    }
    store<F32>(value18, 60, load<F32>(value18, 56));
    value21 = frame + 8u;
    value8 = value18 + 80u;
    value2 = reader.data();
    value1 = reader.length();
    if (!reader.bitoffset()) goto done450;
    reader.setbitoffset(0u);
    value9 = reader.position();
    value5 = value9 + 1u;
    reader.seek(value5);
    value4 = value9 + 2u;
    word0 = value4;
    if (word0 > value1) goto done448;
    reader.seek(value4);
    value5 = load<S8>((value2 + value5), 0u);
    value6 = value5 & 127u;
    if (S32(value5) >= 0) goto done449;
    if (value1 == value4) goto done449;
    value7 = 0u;
    value9 = value9 + 3u;
    if (value1 < value9) {
        value9 = value4;
    } else {
        value7 = reader.varpayload(value2, value4, value9);
    }
    value6 = reader.appendvarbyte(value6, value7, 7);
    if (!reader.morevarbytes(value7)) goto done449;
    if (value1 == value9) goto done449;
    value7 = 0u;
    value5 = value9 + 1u;
    if (value1 < value5) {
        value5 = value9;
    } else {
        value7 = reader.varpayload(value2, value9, value5);
    }
    value6 = reader.appendvarbyte(value6, value7, 14);
    if (!reader.morevarbytes(value7)) goto done449;
    if (value1 == value5) goto done449;
    value9 = 0u;
    value7 = value5 + 1u;
    if (value1 < value7) {
        value7 = value5;
    } else {
        value9 = reader.varpayload(value2, value5, value7);
    }
    value6 = reader.appendvarbyte(value6, value9, 21);
    if (!reader.morevarbytes(value9)) goto done449;
    if (value1 == value7) goto done449;
    value4 = value7 + 1u;
    word1 = value4;
    if (value1 >= word1) {
        reader.seek(value4);
        word0 = U32(load<U8>((value2 + value7), 0u)) << 28;
        goto done459;
    }
    word0 = 0u;
done459:;
    value6 = word0 | value6;
    goto done449;
done450:;
    value9 = load<U32>(value21, 0);
    value4 = value9 + 1u;
    word0 = value4;
    if (word0 > value1) goto done448;
    store<U32>(value21, 0, value4);
    value5 = load<S8>((value2 + value9), 0u);
    value6 = value5 & 127u;
    if (S32(value5) >= 0) goto done449;
    if (value1 == value4) goto done449;
    value7 = 0u;
    value5 = value9 + 2u;
    word1 = value5;
    if (value1 < word1) {
        value5 = value4;
        goto done460;
    }
    store<U32>(value21, 0, value5);
    value7 = U32(load<U8>((value2 + value4), 0u));
done460:;
    value6 = ((value7 & 127u) << 7) | value6;
    if (S32(S8(value7)) >= 0) goto done449;
    if (value1 == value5) goto done449;
    value7 = 0u;
    value9 = value5 + 1u;
    word1 = value9;
    if (value1 < word1) {
        value9 = value5;
        goto done462;
    }
    store<U32>(value21, 0, value9);
    value7 = U32(load<U8>((value2 + value5), 0u));
done462:;
    value6 = ((value7 & 127u) << 14) | value6;
    if (S32(S8(value7)) >= 0) goto done449;
    if (value1 == value9) goto done449;
    value5 = 0u;
    value7 = value9 + 1u;
    word1 = value7;
    if (value1 < word1) {
        value7 = value9;
        goto done464;
    }
    store<U32>(value21, 0, value7);
    value5 = U32(load<U8>((value2 + value9), 0u));
done464:;
    value6 = ((value5 & 127u) << 21) | value6;
    if (S32(S8(value5)) >= 0) goto done449;
    if (value1 == value7) goto done449;
    value4 = value7 + 1u;
    word1 = value4;
    if (value1 >= word1) {
        store<U32>(value21, 0, value4);
        word0 = U32(load<U8>((value2 + value7), 0u)) << 28;
        goto done466;
    }
    word0 = 0u;
done466:;
    value6 = word0 | value6;
done449:;
    if (!value6) goto done448;
    value2 = load<U32>(value8, 0);
    word0 = value2;
    if (!(word0 < value6)) {
        goto done446;
    done448:;
        value2 = load<U32>(value18, 80);
        word0 = value2;
        if (!word0) goto done467;
        value4 = load<U32>(value18, 88);
        value1 = value4;
        word0 = value1;
        value9 = value2 * 12u;
        value6 = value9 - 12u;
        value7 = (udiv(value6, 12u) + 1u) & 3u;
        if (value7) {
            value2 = 0u;
            value1 = value4;
            do {
                value5 = load<U32>(value1, 4);
                store<U32>(value5, 8, load<U32>(value1, 8));
                store<U32>(load<U32>(value1, 8), 4u, value5);
                value1 = value1 + 12u;
                ++value2;
                word0 = value2;
            } while (word0 != value7);
        }
        if (value6 < 36u) goto done467;
        value4 = value4 + value9;
        do {
            value2 = load<U32>(value1, 4);
            store<U32>(value2, 8, load<U32>(value1, 8));
            store<U32>(load<U32>(value1, 8), 4u, value2);
            value2 = load<U32>(value1, 16);
            store<U32>(value2, 8, load<U32>(value1, 20));
            store<U32>(load<U32>(value1, 20), 4u, value2);
            value2 = load<U32>(value1, 28);
            store<U32>(value2, 8, load<U32>(value1, 32));
            store<U32>(load<U32>(value1, 32), 4u, value2);
            value2 = load<U32>(value1, 40);
            store<U32>(value2, 8, load<U32>(value1, 44));
            store<U32>(load<U32>(value1, 44), 4u, value2);
            value1 = value1 + 48u;
            word0 = value1;
        } while (word0 != value4);
    done467:;
        store<U32>(value8, 0, 0u);
        goto done445;
    }
    do {
        owners2367(value8);
        value2 = load<U32>(value8, 0);
        word0 = value2;
    } while (word0 < value6);
done446:;
    if (value2 > value6) {
        value7 = load<U32>(value18, 88);
        value1 = value2;
        word0 = value1;
        if ((word0 - value6) & 1u) {
            value1 = value2 - 1u;
            value5 = value7 + (value1 * 12u);
            value4 = load<U32>(value5, 4);
            store<U32>(value4, 8, load<U32>(value5, 8));
            store<U32>(load<U32>(value5, 8), 4u, value4);
        }
        if ((value6 + 1u) != value2) {
            do {
                value4 = (value1 * 12u) + value7;
                value5 = value4 - 12u;
                value2 = load<U32>(value5, 4);
                store<U32>(value2, 8, load<U32>(value5, 8));
                store<U32>(load<U32>(value5, 8), 4u, value2);
                value4 = value4 - 24u;
                value2 = load<U32>(value4, 4);
                store<U32>(value2, 8, load<U32>(value4, 8));
                store<U32>(load<U32>(value4, 8), 4u, value2);
                value1 = value1 - 2u;
                word0 = value1;
            } while (word0 > value6);
        }
        store<U32>(value8, 0, value6);
    }
    value15 = value8 - 80u;
    value9 = 0u;
    do {
        value10 = load<U32>(value18, 88);
        word0 = load<U32>(value15, 0);
        value8 = load<U32>(word0, 0);
        if (!reader.bitoffset()) {
            value2 = load<U32>(value21, 0);
            goto done477;
        }
        reader.setbitoffset(0u);
        value2 = reader.position() + 1u;
        reader.seek(value2);
    done477:;
        value7 = value2 + 4u;
        store<U32>(scratch13, 32, reader.readhandleat(value2));
        value1 = scratch13 + 8u;
        bindreference(value1, value8, (scratch13 + 32u));
        value4 = value10 + (value9 * 12u);
        word1 = value4;
        if (value1 == word1) {
            value1 = load<U32>(scratch13, 12);
            word0 = load<U32>(scratch13, 16);
            goto done480;
        }
        value1 = load<U32>(value4, 4);
        store<U32>(value1, 8, load<U32>(value4, 8));
        store<U32>(load<U32>(value4, 8), 4u, value1);
        store<U32>(value4, 0, 0u);
        store<U32>(value4, 8, value4);
        store<U32>(value4, 4, value4);
        value1 = load<U32>(scratch13, 12);
        store<U32>(value4, 0, load<U32>(scratch13, 8));
        value2 = value4 + 8u;
        if ((scratch13 + 8u) == value1) {
            store<U32>(value4, 4, value4);
            goto done482;
        }
        store<U32>(value4, 4, value1);
        store<U32>(value4, 8, load<U32>(scratch13, 16));
        store<U32>(load<U32>(scratch13, 12), 8u, value4);
        value2 = load<U32>(scratch13, 16) + 4u;
    done482:;
        store<U32>(value2, 0, value4);
        store<U32>(scratch13, 8, 0u);
        value1 = scratch13 + 8u;
        store<U32>(scratch13, 16, value1);
        store<U32>(scratch13, 12, value1);
        word0 = value1;
    done480:;
        value2 = word0;
        store<U32>(value1, 8, value2);
        store<U32>(load<U32>(scratch13, 16), 4u, value1);
        ++value9;
        word0 = value9;
    } while (word0 != value6);
done445:;
    browserhooks2366(frame, (value18 + 104u));
    value4 = load<U8>(value18, 152);
    word0 = value4;
    if (!word0) goto done484;
    value40 = clockms();
    real1 = load<F32>(value18, 136);
    value32 = load<F32>(value18, 140);
    decimal2 = (value40 - load<F64>(value18, 144)) / 120.0;
    decimal2 = __builtin_wasm_max_f64(decimal2, 0.0);
    store<F32>(value18, 140, (F32((((F64((real1 - value32))) * __builtin_wasm_min_f64(decimal2, 1.0)) + F64(value32)))));
    store<F64>(value18, 144, clockms());
    if (load<U8>(value18, 152)) goto done484;
    store<U8>(value18, 152, 1u);
done484:;
    if (!reader.bitoffset()) {
        value1 = load<U32>(value21, 0);
        goto done485;
    }
    reader.setbitoffset(0u);
    value1 = reader.position() + 1u;
    reader.seek(value1);
done485:;
    word0 = value18;
    value2 = value1 + 4u;
    word1 = value2;
    if (word1 <= reader.length()) {
        word1 = reader.data() + value1;
        value31 = load<F32>(word1, 0);
        reader.seek(value2);
        value32 = __builtin_fabsf(value31);
        word4 = value32 >= __builtin_inff();
        word3 = value32 < 1.1754944e-38f;
        real1 = word3 ? 0.0f : (U32(value31 == value31) ? (word4 ? 0.0f : value31) : 0.0f);
        goto done487;
    }
    real1 = 0.0f;
done487:;
    store<F32>(word0, 136, real1);
    if (value4) {
        value9 = value18 + 160u;
        value2 = load<U32>(value21, 0);
        goto done488;
    }
    store<F64>(value18, 144, clockms());
    if (!load<U8>(value18, 152)) {
        store<U8>(value18, 152, 1u);
    }
    store<F32>(value18, 140, load<F32>(value18, 136));
    value9 = value18 + 160u;
    if (!reader.bitoffset()) {
        value2 = load<U32>(value21, 0);
        goto done488;
    }
    reader.setbitoffset(0u);
    value2 = reader.position() + 1u;
    reader.seek(value2);
done488:;
    value32 = 0.0f;
    value1 = value2 + 4u;
    word0 = value1;
    value4 = reader.length();
    word1 = value4;
    if (word0 > word1) {
        value1 = value2;
        goto done492;
    }
    word0 = reader.data() + value2;
    value31 = load<F32>(word0, 0);
    reader.seek(value1);
    value32 = __builtin_fabsf(value31);
    word3 = value32 >= __builtin_inff();
    word2 = value32 < 1.1754944e-38f;
    value32 = word2 ? 0.0f : (U32(value31 == value31) ? (word3 ? 0.0f : value31) : 0.0f);
done492:;
    store<F32>(value9, 0, value32);
    word0 = value18;
    value2 = value1 + 1u;
    word2 = value2;
    if (value4 >= word2) {
        reader.seek(value2);
        word1 = reader.data() + value1;
        word1 = load<U8>(word1, 0);
        goto done494;
    }
    word1 = 0u;
done494:;
    store<U8>(word0, 164, word1);
branch434:;
    value9 = load<U32>(value12, 96);
    word0 = value9;
    if (!word0) goto done495;
    store<U16>(scratch13, 8, 0u);
    value1 = reader.alignbyte();
    value2 = reader.length() - value1;
    word0 = value2;
    if (word0 <= 1u) {
        value4 = scratch13 + 8u;
        word0 = fillmemory((value4 + value2), 0u, (2u - value2));
        word1 = reader.data() + value1;
        word0 = copymemory(value4, word1, value2);
        value4 = U32(load<U8>(scratch13, 9));
        goto done498;
    }
    word1 = reader.data() + value1;
    value2 = load<U16>(word1, 0);
    store<U16>(scratch13, 8, value2);
    value4 = value2 >> 8;
    value2 = 2u;
done498:;
    reader.seek((value1 + value2));
    store<U8>(scratch13, 9, (value4 & 3u));
    store<U16>(value9, 12, U32(load<U16>(scratch13, 8)));
    if (!(value11 & 2u)) goto done495;
    if (!reader.readbit()) goto done501;
    store<U16>(value9, 14, 0u);
    store<U8>(value9, 16, 1u);
    recordwriters1545(frame, (value9 + 14u));
    goto done500;
done501:;
    if (!load<U8>(value9, 16)) goto done500;
    store<U8>(value9, 16, 0u);
done500:;
    store<F32>(value9, 20, reader.readfloat());
    value6 = value9 + 24u;
    value2 = 0u;
    do {
        value8 = value6 + (value2 * 20u);
        value1 = reader.position();
        value7 = value1 + 1u;
        word0 = value7;
        if (word0 > reader.length()) goto done509;
        word0 = reader.data() + value1;
        value5 = U32(load<U8>(word0, 0));
        value4 = reader.bitoffset();
        value1 = value4 + 1u;
        reader.setbitoffset(value1);
        value4 = value5 & (1u << (value4 & 31));
        if (value1 == 8u) {
            reader.seek(value7);
            reader.setbitoffset(0u);
            if ((value4 & 255u)) goto done510;
            goto done509;
        }
        if (!(value4 & 255u)) goto done509;
    done510:;
        store<U64>(value8, 0, 0ull);
        store<U8>(value8, 16, 1u);
        store<U64>(value8, 8, 0ull);
        recordwriters2365((scratch13 + 8u), frame);
        store<U64>(value8, 8, load<U64>(scratch13, 16));
        store<U64>(value8, 0, load<U64>(scratch13, 8));
        goto done508;
    done509:;
        if (!load<U8>(value8, 16)) goto done508;
        store<U8>(value8, 16, 0u);
    done508:;
        ++value2;
        word0 = value2;
    } while (word0 != 16u);
    store<F32>(value9, 408, reader.readfloat());
done495:;
    value5 = load<U8>(value12, 58);
    word0 = value5;
    if (!(word0 & 64u)) goto done518;
    value9 = load<U32>(value12, 28);
    value34 = (U64(((value9 & 32767u) ^ (value9 >> 15)))) * 3432918353ull;
    value34 = (value34 >> (32ull & 63)) ^ value34;
    value36 = (value34 & 127ull) * 72340172838076673ull;
    value1 = U32(value34) >> 7;
    value2 = load<U32>(value12, 0);
    value4 = load<U32>(value2, 668);
    value8 = load<U32>(value2, 676);
    value2 = load<U32>(value2, 664);
    value6 = 0u;
repeat519:;
    value7 = value1 & value8;
    value34 = (load<U64>((value2 + value7), 0u)) ^ value36;
    value35 = ((value34 ^ 18446744073709551615ull) & (value34 - 72340172838076673ull)) & 9259542123273814144ull;
    wide0 = value35;
    if (!U32(!wide0)) {
        do {
            value1 = value4 + ((((U32(U64(__builtin_ctzg(value35, 64))) >> 3) + value7) & value8) << 3);
            word0 = value1;
            if (load<U32>(word0, 0) == value9) goto done520;
            value35 = (value35 - 1ull) & value35;
            wide0 = value35;
        } while (wide0 != 0ull);
    }
    value6 = value6 + 8u;
    value1 = value6 + value7;
    goto repeat519;
done520:;
    value11 = load<U32>(value1, 4);
    word0 = value11;
    if (!word0) goto done518;
    value5 = reader.alignbyte();
    value10 = reader.data();
    value1 = value10 + value5;
    value4 = value1;
    value8 = reader.length();
    if (value5 >= value8) goto done525;
    value6 = value8 + value10;
    value2 = value5;
    do {
        value7 = value2 + 1u;
        if (!reader.readtextbyte(value10, value2)) goto done525;
        ++value4;
        value2 = value7;
    } while (value2 != value8);
    value4 = value6;
done525:;
    value6 = value4 - value1;
    word0 = value6;
    if (word0 >= 4294967280u) goto done517;
    if (value6 <= 10u) {
        store<U8>(scratch13, 19, value6);
        value2 = scratch13 + 8u;
        goto done527;
    }
    value7 = (value6 + 16u) & 4294967280u;
    value2 = newblock(value7);
    store<U32>(scratch13, 16, (value7 | 2147483648u));
    store<U32>(scratch13, 8, value2);
    store<U32>(scratch13, 12, value6);
done527:;
    if (value1 == value4) goto done529;
    value7 = (value4 - (value5 + value10)) & 7u;
    if (value7) {
        value9 = 0u;
        do {
            store<U8>(value2, 0, U32(load<U8>(value1, 0)));
            ++value2;
            ++value1;
            ++value9;
            word0 = value9;
        } while (word0 != value7);
    }
    if ((((value5 ^ 4294967295u) + value4) - value10) < 7u) goto done529;
    do {
        store<U8>(value2, 0, U32(load<U8>(value1, 0)));
        store<U8>(value2, 1, U32(load<U8>(value1, 1)));
        store<U8>(value2, 2, U32(load<U8>(value1, 2)));
        store<U8>(value2, 3, U32(load<U8>(value1, 3)));
        store<U8>(value2, 4, U32(load<U8>(value1, 4)));
        store<U8>(value2, 5, U32(load<U8>(value1, 5)));
        store<U8>(value2, 6, U32(load<U8>(value1, 6)));
        store<U8>(value2, 7, U32(load<U8>(value1, 7)));
        value2 = value2 + 8u;
        value1 = value1 + 8u;
        word0 = value1;
    } while (word0 != value4);
done529:;
    store<U8>(value2, 0, 0u);
    textview{value11, 12}.release();
    store<U64>(value11, 12, load<U64>(scratch13, 8));
    store<U32>(value11, 20, load<U32>(scratch13, 16));
    value5 = reader.alignbyte();
    value10 = reader.data();
    value1 = value10 + value5;
    value4 = value1;
    value8 = reader.length();
    if (value5 >= value8) goto done536;
    value6 = value8 + value10;
    value2 = value5;
    do {
        value7 = value2 + 1u;
        if (!reader.readtextbyte(value10, value2)) goto done536;
        ++value4;
        value2 = value7;
    } while (value2 != value8);
    value4 = value6;
done536:;
    value6 = value4 - value1;
    word0 = value6;
    if (word0 >= 4294967280u) goto done517;
    if (value6 <= 10u) {
        store<U8>(scratch13, 19, value6);
        value2 = scratch13 + 8u;
        goto done538;
    }
    value7 = (value6 + 16u) & 4294967280u;
    value2 = newblock(value7);
    store<U32>(scratch13, 16, (value7 | 2147483648u));
    store<U32>(scratch13, 8, value2);
    store<U32>(scratch13, 12, value6);
done538:;
    if (value1 == value4) goto done540;
    value7 = (value4 - (value5 + value10)) & 7u;
    if (value7) {
        value9 = 0u;
        do {
            store<U8>(value2, 0, U32(load<U8>(value1, 0)));
            ++value2;
            ++value1;
            ++value9;
            word0 = value9;
        } while (word0 != value7);
    }
    if ((((value5 ^ 4294967295u) + value4) - value10) < 7u) goto done540;
    do {
        store<U8>(value2, 0, U32(load<U8>(value1, 0)));
        store<U8>(value2, 1, U32(load<U8>(value1, 1)));
        store<U8>(value2, 2, U32(load<U8>(value1, 2)));
        store<U8>(value2, 3, U32(load<U8>(value1, 3)));
        store<U8>(value2, 4, U32(load<U8>(value1, 4)));
        store<U8>(value2, 5, U32(load<U8>(value1, 5)));
        store<U8>(value2, 6, U32(load<U8>(value1, 6)));
        store<U8>(value2, 7, U32(load<U8>(value1, 7)));
        value2 = value2 + 8u;
        value1 = value1 + 8u;
        word0 = value1;
    } while (word0 != value4);
done540:;
    store<U8>(value2, 0, 0u);
    textview{value11, 24}.release();
    store<U64>(value11, 24, load<U64>(scratch13, 8));
    store<U32>(value11, 32, load<U32>(scratch13, 16));
    value5 = U32(load<U8>(value12, 58));
done518:;
    if (S32(S8(value5)) >= 0) goto done545;
    value8 = load<U32>(value12, 28);
    value34 = (U64(((value8 & 32767u) ^ (value8 >> 15)))) * 3432918353ull;
    value34 = (value34 >> (32ull & 63)) ^ value34;
    value36 = (value34 & 127ull) * 72340172838076673ull;
    value1 = U32(value34) >> 7;
    value2 = load<U32>(value12, 0);
    value4 = load<U32>(value2, 736);
    value7 = load<U32>(value2, 744);
    value2 = load<U32>(value2, 732);
    value6 = 0u;
repeat546:;
    value5 = value1 & value7;
    value34 = (load<U64>((value2 + value5), 0u)) ^ value36;
    value35 = ((value34 ^ 18446744073709551615ull) & (value34 - 72340172838076673ull)) & 9259542123273814144ull;
    wide0 = value35;
    if (!U32(!wide0)) {
        do {
            value1 = value4 + ((((U32(U64(__builtin_ctzg(value35, 64))) >> 3) + value5) & value7) << 3);
            word0 = value1;
            if (load<U32>(word0, 0) == value8) goto done547;
            value35 = (value35 - 1ull) & value35;
            wide0 = value35;
        } while (wide0 != 0ull);
    }
    value6 = value6 + 8u;
    value1 = value6 + value5;
    goto repeat546;
done547:;
    value1 = load<U32>(value1, 4);
    word0 = value1;
    if (!word0) goto done545;
    store<U8>(value1, 12, reader.readbyte());
done545:;
    value1 = load<U32>(value12, 100);
    if (value1) {
        recordwriters856((scratch13 + 8u), frame);
        store<U16>(value1, 12, U32(load<U16>(scratch13, 8)));
        value2 = reader.alignbyte();
        value4 = 0u;
        value9 = 0u;
        if (value2 != reader.length()) {
            value9 = 1u;
            word0 = reader.data() + value2;
            value4 = U32(load<U8>(word0, 0)) & 3u;
        }
        reader.seek((value2 + value9));
        store<U8>(value1, 14, value4);
    }
    value6 = load<U8>(value12, 59);
    word0 = value6;
    if (!(word0 & 2u)) goto branch557;
    word0 = load<U32>(value12, 0);
    value11 = load<U32>(word0, 1388);
    reader.readrosterhandles(value11);
    value6 = reader.data();
    value15 = reader.length();
    if (reader.bitoffset()) {
        value9 = 0u;
        reader.setbitoffset(0u);
        value4 = reader.position();
        value1 = value4 + 1u;
        reader.seek(value1);
        value2 = value4 + 2u;
        word0 = value2;
        if (word0 > value15) goto done588;
        reader.seek(value2);
        value1 = load<S8>((value1 + value6), 0u);
        value9 = value1 & 127u;
        if (S32(value1) >= 0) {
            value1 = value2;
            goto done588;
        }
        if (value2 != value15) goto done589;
        value1 = value2;
        goto done588;
    }
    value9 = 0u;
    value1 = reader.position();
    value2 = value1 + 1u;
    word0 = value2;
    if (word0 > value15) goto done588;
    reader.seek(value2);
    value4 = load<S8>((value1 + value6), 0u);
    value9 = value4 & 127u;
    if (S32(value4) >= 0) {
        value1 = value2;
        goto done588;
    }
    if (value2 == value15) {
        value1 = value2;
        goto done588;
    }
    value7 = 0u;
    value1 = value1 + 2u;
    if (value15 < value1) {
        value1 = value2;
    } else {
        value7 = reader.varpayload(value6, value2, value1);
    }
    value9 = reader.appendvarbyte(value9, value7, 7);
    if (!reader.morevarbytes(value7)) goto done588;
    if (value1 == value15) goto done588;
    value7 = 0u;
    value5 = value1 + 1u;
    if (value15 < value5) {
        value5 = value1;
    } else {
        value7 = reader.varpayload(value6, value1, value5);
    }
    value9 = reader.appendvarbyte(value9, value7, 14);
    if (!reader.morevarbytes(value7)) {
        value1 = value5;
        goto done588;
    }
    if (value5 == value15) {
        value1 = value5;
        goto done588;
    }
    value1 = 0u;
    value7 = value5 + 1u;
    if (value15 < value7) {
        value7 = value5;
    } else {
        value1 = reader.varpayload(value6, value5, value7);
    }
    value9 = reader.appendvarbyte(value9, value1, 21);
    if (!reader.morevarbytes(value1)) {
        value1 = value7;
        goto done588;
    }
    if (value7 == value15) {
        value1 = value7;
        goto done588;
    }
    value5 = 0u;
    value1 = value7 + 1u;
    word1 = value1;
    if (value15 < word1) {
        value1 = value7;
        goto done604;
    }
    reader.seek(value1);
    value5 = U32(load<U8>((value6 + value7), 0u));
done604:;
    value9 = (value5 << 28) | value9;
    goto done588;
done589:;
    value10 = 0u;
    value1 = value4 + 3u;
    if (value15 < value1) {
        value1 = value2;
    } else {
        value10 = reader.varpayload(value6, value2, value1);
    }
    value9 = reader.appendvarbyte(value9, value10, 7);
    if (!reader.morevarbytes(value10)) goto done588;
    if (value1 == value15) goto done588;
    value7 = 0u;
    value5 = value1 + 1u;
    if (value15 < value5) {
        value5 = value1;
    } else {
        value7 = reader.varpayload(value6, value1, value5);
    }
    value9 = reader.appendvarbyte(value9, value7, 14);
    if (!reader.morevarbytes(value7)) {
        value1 = value5;
        goto done588;
    }
    if (value5 == value15) {
        value1 = value5;
        goto done588;
    }
    value1 = 0u;
    value7 = value5 + 1u;
    if (value15 < value7) {
        value7 = value5;
    } else {
        value1 = reader.varpayload(value6, value5, value7);
    }
    value9 = reader.appendvarbyte(value9, value1, 21);
    if (!reader.morevarbytes(value1)) {
        value1 = value7;
        goto done588;
    }
    if (value7 == value15) {
        value1 = value7;
        goto done588;
    }
    value5 = 0u;
    value1 = value7 + 1u;
    word1 = value1;
    if (value15 < word1) {
        value1 = value7;
        goto done616;
    }
    reader.seek(value1);
    value5 = U32(load<U8>((value6 + value7), 0u));
done616:;
    value9 = (value5 << 28) | value9;
done588:;
    store<U32>(value11, 196, value9);
    value9 = 0u;
    value2 = value1 + 1u;
    word1 = value2;
    if (value15 < word1) {
        value8 = 0u;
        goto done618;
    }
    value7 = reader.data();
    reader.seek(value2);
    value4 = load<S8>((value1 + value7), 0u);
    value8 = value4 & 127u;
    if (S32(value4) >= 0) {
        value1 = value2;
        goto done618;
    }
    if (value2 == value15) {
        value1 = value2;
        goto done618;
    }
    value10 = 0u;
    value1 = value1 + 2u;
    if (value15 < value1) {
        value1 = value2;
    } else {
        value10 = reader.varpayload(value7, value2, value1);
    }
    value8 = reader.appendvarbyte(value8, value10, 7);
    if (!reader.morevarbytes(value10)) goto done618;
    if (value1 == value15) goto done618;
    value10 = 0u;
    value5 = value1 + 1u;
    if (value15 < value5) {
        value5 = value1;
    } else {
        value10 = reader.varpayload(value7, value1, value5);
    }
    value8 = reader.appendvarbyte(value8, value10, 14);
    if (!reader.morevarbytes(value10)) {
        value1 = value5;
        goto done618;
    }
    if (value5 == value15) {
        value1 = value5;
        goto done618;
    }
    value1 = 0u;
    value10 = value5 + 1u;
    if (value15 < value10) {
        value10 = value5;
    } else {
        value1 = reader.varpayload(value7, value5, value10);
    }
    value8 = reader.appendvarbyte(value8, value1, 21);
    if (!reader.morevarbytes(value1)) {
        value1 = value10;
        goto done618;
    }
    if (value10 == value15) {
        value1 = value10;
        goto done618;
    }
    value5 = 0u;
    value1 = value10 + 1u;
    word1 = value1;
    if (value15 < word1) {
        value1 = value10;
        goto done632;
    }
    reader.seek(value1);
    value5 = U32(load<U8>((value7 + value10), 0u));
done632:;
    value8 = (value5 << 28) | value8;
done618:;
    entities::rosterownerview{value11}.setvalue(0, value8);
    value2 = value1 + 1u;
    word0 = value2;
    if (word0 > value15) goto done634;
    value5 = reader.data();
    reader.seek(value2);
    value4 = load<S8>((value1 + value5), 0u);
    value9 = value4 & 127u;
    if (S32(value4) >= 0) {
        value1 = value2;
        goto done634;
    }
    if (value2 == value15) {
        value1 = value2;
        goto done634;
    }
    value7 = 0u;
    value1 = value1 + 2u;
    if (value15 < value1) {
        value1 = value2;
    } else {
        value7 = reader.varpayload(value5, value2, value1);
    }
    value9 = reader.appendvarbyte(value9, value7, 7);
    if (!reader.morevarbytes(value7)) goto done634;
    if (value1 == value15) goto done634;
    value7 = 0u;
    value8 = value1 + 1u;
    if (value15 < value8) {
        value8 = value1;
    } else {
        value7 = reader.varpayload(value5, value1, value8);
    }
    value9 = reader.appendvarbyte(value9, value7, 14);
    if (!reader.morevarbytes(value7)) {
        value1 = value8;
        goto done634;
    }
    if (value8 == value15) {
        value1 = value8;
        goto done634;
    }
    value1 = 0u;
    value7 = value8 + 1u;
    if (value15 < value7) {
        value7 = value8;
    } else {
        value1 = reader.varpayload(value5, value8, value7);
    }
    value9 = reader.appendvarbyte(value9, value1, 21);
    if (!reader.morevarbytes(value1)) {
        value1 = value7;
        goto done634;
    }
    if (value7 == value15) {
        value1 = value7;
        goto done634;
    }
    value8 = 0u;
    value1 = value7 + 1u;
    word1 = value1;
    if (value15 < word1) {
        value1 = value7;
        goto done647;
    }
    reader.seek(value1);
    value8 = U32(load<U8>((value5 + value7), 0u));
done647:;
    value9 = (value8 << 28) | value9;
done634:;
    entities::rosterownerview{value11}.setvalue(1, value9);
    value9 = 0u;
    value2 = value1 + 1u;
    word1 = value2;
    if (value15 < word1) {
        value8 = 0u;
        goto done649;
    }
    value7 = reader.data();
    reader.seek(value2);
    value4 = load<S8>((value1 + value7), 0u);
    value8 = value4 & 127u;
    if (S32(value4) >= 0) {
        value1 = value2;
        goto done649;
    }
    if (value2 == value15) {
        value1 = value2;
        goto done649;
    }
    value10 = 0u;
    value1 = value1 + 2u;
    if (value15 < value1) {
        value1 = value2;
    } else {
        value10 = reader.varpayload(value7, value2, value1);
    }
    value8 = reader.appendvarbyte(value8, value10, 7);
    if (!reader.morevarbytes(value10)) goto done649;
    if (value1 == value15) goto done649;
    value10 = 0u;
    value5 = value1 + 1u;
    if (value15 < value5) {
        value5 = value1;
    } else {
        value10 = reader.varpayload(value7, value1, value5);
    }
    value8 = reader.appendvarbyte(value8, value10, 14);
    if (!reader.morevarbytes(value10)) {
        value1 = value5;
        goto done649;
    }
    if (value5 == value15) {
        value1 = value5;
        goto done649;
    }
    value1 = 0u;
    value10 = value5 + 1u;
    if (value15 < value10) {
        value10 = value5;
    } else {
        value1 = reader.varpayload(value7, value5, value10);
    }
    value8 = reader.appendvarbyte(value8, value1, 21);
    if (!reader.morevarbytes(value1)) {
        value1 = value10;
        goto done649;
    }
    if (value10 == value15) {
        value1 = value10;
        goto done649;
    }
    value5 = 0u;
    value1 = value10 + 1u;
    word1 = value1;
    if (value15 < word1) {
        value1 = value10;
        goto done663;
    }
    reader.seek(value1);
    value5 = U32(load<U8>((value7 + value10), 0u));
done663:;
    value8 = (value5 << 28) | value8;
done649:;
    entities::rosterownerview{value11}.setvalue(2, value8);
    value2 = value1 + 1u;
    word0 = value2;
    if (word0 > value15) goto done665;
    value5 = reader.data();
    reader.seek(value2);
    value4 = load<S8>((value1 + value5), 0u);
    value9 = value4 & 127u;
    if (S32(value4) >= 0) {
        value1 = value2;
        goto done665;
    }
    if (value2 == value15) {
        value1 = value2;
        goto done665;
    }
    value7 = 0u;
    value1 = value1 + 2u;
    if (value15 < value1) {
        value1 = value2;
    } else {
        value7 = reader.varpayload(value5, value2, value1);
    }
    value9 = reader.appendvarbyte(value9, value7, 7);
    if (!reader.morevarbytes(value7)) goto done665;
    if (value1 == value15) goto done665;
    value7 = 0u;
    value8 = value1 + 1u;
    if (value15 < value8) {
        value8 = value1;
    } else {
        value7 = reader.varpayload(value5, value1, value8);
    }
    value9 = reader.appendvarbyte(value9, value7, 14);
    if (!reader.morevarbytes(value7)) {
        value1 = value8;
        goto done665;
    }
    if (value8 == value15) {
        value1 = value8;
        goto done665;
    }
    value1 = 0u;
    value7 = value8 + 1u;
    if (value15 < value7) {
        value7 = value8;
    } else {
        value1 = reader.varpayload(value5, value8, value7);
    }
    value9 = reader.appendvarbyte(value9, value1, 21);
    if (!reader.morevarbytes(value1)) {
        value1 = value7;
        goto done665;
    }
    if (value7 == value15) {
        value1 = value7;
        goto done665;
    }
    value8 = 0u;
    value1 = value7 + 1u;
    word1 = value1;
    if (value15 < word1) {
        value1 = value7;
        goto done678;
    }
    reader.seek(value1);
    value8 = U32(load<U8>((value5 + value7), 0u));
done678:;
    value9 = (value8 << 28) | value9;
done665:;
    entities::rosterownerview{value11}.setvalue(3, value9);
    value9 = 0u;
    value2 = value1 + 1u;
    word1 = value2;
    if (value15 < word1) {
        value8 = 0u;
        goto done680;
    }
    value7 = reader.data();
    reader.seek(value2);
    value4 = load<S8>((value1 + value7), 0u);
    value8 = value4 & 127u;
    if (S32(value4) >= 0) {
        value1 = value2;
        goto done680;
    }
    if (value2 == value15) {
        value1 = value2;
        goto done680;
    }
    value10 = 0u;
    value1 = value1 + 2u;
    if (value15 < value1) {
        value1 = value2;
    } else {
        value10 = reader.varpayload(value7, value2, value1);
    }
    value8 = reader.appendvarbyte(value8, value10, 7);
    if (!reader.morevarbytes(value10)) goto done680;
    if (value1 == value15) goto done680;
    value10 = 0u;
    value5 = value1 + 1u;
    if (value15 < value5) {
        value5 = value1;
    } else {
        value10 = reader.varpayload(value7, value1, value5);
    }
    value8 = reader.appendvarbyte(value8, value10, 14);
    if (!reader.morevarbytes(value10)) {
        value1 = value5;
        goto done680;
    }
    if (value5 == value15) {
        value1 = value5;
        goto done680;
    }
    value1 = 0u;
    value10 = value5 + 1u;
    if (value15 < value10) {
        value10 = value5;
    } else {
        value1 = reader.varpayload(value7, value5, value10);
    }
    value8 = reader.appendvarbyte(value8, value1, 21);
    if (!reader.morevarbytes(value1)) {
        value1 = value10;
        goto done680;
    }
    if (value10 == value15) {
        value1 = value10;
        goto done680;
    }
    value5 = 0u;
    value1 = value10 + 1u;
    word1 = value1;
    if (value15 < word1) {
        value1 = value10;
        goto done694;
    }
    reader.seek(value1);
    value5 = U32(load<U8>((value7 + value10), 0u));
done694:;
    value8 = (value5 << 28) | value8;
done680:;
    entities::rosterownerview{value11}.setvalue(4, value8);
    value2 = value1 + 1u;
    word0 = value2;
    if (word0 > value15) goto done696;
    value5 = reader.data();
    reader.seek(value2);
    value4 = load<S8>((value1 + value5), 0u);
    value9 = value4 & 127u;
    if (S32(value4) >= 0) {
        value1 = value2;
        goto done696;
    }
    if (value2 == value15) {
        value1 = value2;
        goto done696;
    }
    value7 = 0u;
    value1 = value1 + 2u;
    if (value15 < value1) {
        value1 = value2;
    } else {
        value7 = reader.varpayload(value5, value2, value1);
    }
    value9 = reader.appendvarbyte(value9, value7, 7);
    if (!reader.morevarbytes(value7)) goto done696;
    if (value1 == value15) goto done696;
    value7 = 0u;
    value8 = value1 + 1u;
    if (value15 < value8) {
        value8 = value1;
    } else {
        value7 = reader.varpayload(value5, value1, value8);
    }
    value9 = reader.appendvarbyte(value9, value7, 14);
    if (!reader.morevarbytes(value7)) {
        value1 = value8;
        goto done696;
    }
    if (value8 == value15) {
        value1 = value8;
        goto done696;
    }
    value1 = 0u;
    value7 = value8 + 1u;
    if (value15 < value7) {
        value7 = value8;
    } else {
        value1 = reader.varpayload(value5, value8, value7);
    }
    value9 = reader.appendvarbyte(value9, value1, 21);
    if (!reader.morevarbytes(value1)) {
        value1 = value7;
        goto done696;
    }
    if (value7 == value15) {
        value1 = value7;
        goto done696;
    }
    value8 = 0u;
    value1 = value7 + 1u;
    word1 = value1;
    if (value15 < word1) {
        value1 = value7;
        goto done709;
    }
    reader.seek(value1);
    value8 = U32(load<U8>((value5 + value7), 0u));
done709:;
    value9 = (value8 << 28) | value9;
done696:;
    entities::rosterownerview{value11}.setvalue(5, value9);
    value9 = 0u;
    value2 = value1 + 1u;
    word1 = value2;
    if (value15 < word1) {
        value8 = 0u;
        goto done711;
    }
    value7 = reader.data();
    reader.seek(value2);
    value4 = load<S8>((value1 + value7), 0u);
    value8 = value4 & 127u;
    if (S32(value4) >= 0) {
        value1 = value2;
        goto done711;
    }
    if (value2 == value15) {
        value1 = value2;
        goto done711;
    }
    value10 = 0u;
    value1 = value1 + 2u;
    if (value15 < value1) {
        value1 = value2;
    } else {
        value10 = reader.varpayload(value7, value2, value1);
    }
    value8 = reader.appendvarbyte(value8, value10, 7);
    if (!reader.morevarbytes(value10)) goto done711;
    if (value1 == value15) goto done711;
    value10 = 0u;
    value5 = value1 + 1u;
    if (value15 < value5) {
        value5 = value1;
    } else {
        value10 = reader.varpayload(value7, value1, value5);
    }
    value8 = reader.appendvarbyte(value8, value10, 14);
    if (!reader.morevarbytes(value10)) {
        value1 = value5;
        goto done711;
    }
    if (value5 == value15) {
        value1 = value5;
        goto done711;
    }
    value1 = 0u;
    value10 = value5 + 1u;
    if (value15 < value10) {
        value10 = value5;
    } else {
        value1 = reader.varpayload(value7, value5, value10);
    }
    value8 = reader.appendvarbyte(value8, value1, 21);
    if (!reader.morevarbytes(value1)) {
        value1 = value10;
        goto done711;
    }
    if (value10 == value15) {
        value1 = value10;
        goto done711;
    }
    value5 = 0u;
    value1 = value10 + 1u;
    word1 = value1;
    if (value15 < word1) {
        value1 = value10;
        goto done725;
    }
    reader.seek(value1);
    value5 = U32(load<U8>((value7 + value10), 0u));
done725:;
    value8 = (value5 << 28) | value8;
done711:;
    entities::rosterownerview{value11}.setvalue(6, value8);
    value2 = value1 + 1u;
    word0 = value2;
    if (word0 > value15) goto done727;
    value5 = reader.data();
    reader.seek(value2);
    value4 = load<S8>((value1 + value5), 0u);
    value9 = value4 & 127u;
    if (S32(value4) >= 0) {
        value1 = value2;
        goto done727;
    }
    if (value2 == value15) {
        value1 = value2;
        goto done727;
    }
    value7 = 0u;
    value1 = value1 + 2u;
    if (value15 < value1) {
        value1 = value2;
    } else {
        value7 = reader.varpayload(value5, value2, value1);
    }
    value9 = reader.appendvarbyte(value9, value7, 7);
    if (!reader.morevarbytes(value7)) goto done727;
    if (value1 == value15) goto done727;
    value7 = 0u;
    value8 = value1 + 1u;
    if (value15 < value8) {
        value8 = value1;
    } else {
        value7 = reader.varpayload(value5, value1, value8);
    }
    value9 = reader.appendvarbyte(value9, value7, 14);
    if (!reader.morevarbytes(value7)) {
        value1 = value8;
        goto done727;
    }
    if (value8 == value15) {
        value1 = value8;
        goto done727;
    }
    value1 = 0u;
    value7 = value8 + 1u;
    if (value15 < value7) {
        value7 = value8;
    } else {
        value1 = reader.varpayload(value5, value8, value7);
    }
    value9 = reader.appendvarbyte(value9, value1, 21);
    if (!reader.morevarbytes(value1)) {
        value1 = value7;
        goto done727;
    }
    if (value7 == value15) {
        value1 = value7;
        goto done727;
    }
    value8 = 0u;
    value1 = value7 + 1u;
    word1 = value1;
    if (value15 < word1) {
        value1 = value7;
        goto done740;
    }
    reader.seek(value1);
    value8 = U32(load<U8>((value5 + value7), 0u));
done740:;
    value9 = (value8 << 28) | value9;
done727:;
    entities::rosterownerview{value11}.setvalue(7, value9);
    value9 = 0u;
    value2 = value1 + 1u;
    word1 = value2;
    if (value15 < word1) {
        value8 = 0u;
        goto done742;
    }
    value7 = reader.data();
    reader.seek(value2);
    value4 = load<S8>((value1 + value7), 0u);
    value8 = value4 & 127u;
    if (S32(value4) >= 0) {
        value1 = value2;
        goto done742;
    }
    if (value2 == value15) {
        value1 = value2;
        goto done742;
    }
    value10 = 0u;
    value1 = value1 + 2u;
    if (value15 < value1) {
        value1 = value2;
    } else {
        value10 = reader.varpayload(value7, value2, value1);
    }
    value8 = reader.appendvarbyte(value8, value10, 7);
    if (!reader.morevarbytes(value10)) goto done742;
    if (value1 == value15) goto done742;
    value10 = 0u;
    value5 = value1 + 1u;
    if (value15 < value5) {
        value5 = value1;
    } else {
        value10 = reader.varpayload(value7, value1, value5);
    }
    value8 = reader.appendvarbyte(value8, value10, 14);
    if (!reader.morevarbytes(value10)) {
        value1 = value5;
        goto done742;
    }
    if (value5 == value15) {
        value1 = value5;
        goto done742;
    }
    value1 = 0u;
    value10 = value5 + 1u;
    if (value15 < value10) {
        value10 = value5;
    } else {
        value1 = reader.varpayload(value7, value5, value10);
    }
    value8 = reader.appendvarbyte(value8, value1, 21);
    if (!reader.morevarbytes(value1)) {
        value1 = value10;
        goto done742;
    }
    if (value10 == value15) {
        value1 = value10;
        goto done742;
    }
    value5 = 0u;
    value1 = value10 + 1u;
    word1 = value1;
    if (value15 < word1) {
        value1 = value10;
        goto done756;
    }
    reader.seek(value1);
    value5 = U32(load<U8>((value7 + value10), 0u)) << 28;
done756:;
    value8 = value5 | value8;
done742:;
    entities::rosterownerview{value11}.setvalue(8, value8);
    value2 = value1 + 1u;
    word0 = value2;
    if (word0 > value15) goto done758;
    value5 = reader.data();
    reader.seek(value2);
    value4 = load<S8>((value1 + value5), 0u);
    value9 = value4 & 127u;
    if (S32(value4) >= 0) {
        value1 = value2;
        goto done758;
    }
    if (value2 == value15) {
        value1 = value2;
        goto done758;
    }
    value7 = 0u;
    value1 = value1 + 2u;
    if (value15 < value1) {
        value1 = value2;
    } else {
        value7 = reader.varpayload(value5, value2, value1);
    }
    value9 = reader.appendvarbyte(value9, value7, 7);
    if (!reader.morevarbytes(value7)) goto done758;
    if (value1 == value15) goto done758;
    value7 = 0u;
    value8 = value1 + 1u;
    if (value15 < value8) {
        value8 = value1;
    } else {
        value7 = reader.varpayload(value5, value1, value8);
    }
    value9 = reader.appendvarbyte(value9, value7, 14);
    if (!reader.morevarbytes(value7)) {
        value1 = value8;
        goto done758;
    }
    if (value8 == value15) {
        value1 = value8;
        goto done758;
    }
    value1 = 0u;
    value7 = value8 + 1u;
    if (value15 < value7) {
        value7 = value8;
    } else {
        value1 = reader.varpayload(value5, value8, value7);
    }
    value9 = reader.appendvarbyte(value9, value1, 21);
    if (!reader.morevarbytes(value1)) {
        value1 = value7;
        goto done758;
    }
    if (value7 == value15) {
        value1 = value7;
        goto done758;
    }
    value8 = 0u;
    value1 = value7 + 1u;
    word1 = value1;
    if (value15 < word1) {
        value1 = value7;
        goto done771;
    }
    reader.seek(value1);
    value8 = U32(load<U8>((value5 + value7), 0u)) << 28;
done771:;
    value9 = value8 | value9;
done758:;
    entities::rosterownerview{value11}.setvalue(9, value9);
    value9 = 0u;
    word0 = value11;
    value2 = value1 + 1u;
    word2 = value2;
    if (value15 >= word2) {
        reader.seek(value2);
        word1 = reader.data() + value1;
        word1 = load<U8>(word1, 0);
        goto done773;
    }
    word1 = 0u;
done773:;
    store<U8>(word0, 280, word1);
    value6 = reader.data();
    value15 = reader.length();
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value5 = reader.position();
        value4 = value5 + 1u;
        reader.seek(value4);
        value1 = value5 + 2u;
        word0 = value1;
        if (word0 > value15) goto done774;
        reader.seek(value1);
        value2 = load<S8>((value4 + value6), 0u);
        value9 = value2 & 127u;
        if (S32(value2) >= 0) {
            value4 = value1;
            goto done774;
        }
        if (value1 != value15) goto done775;
        value4 = value1;
        goto done774;
    }
    value4 = reader.position();
    value1 = value4 + 1u;
    word0 = value1;
    if (word0 > value15) goto done774;
    reader.seek(value1);
    value2 = load<S8>((value4 + value6), 0u);
    value9 = value2 & 127u;
    if (S32(value2) >= 0) {
        value4 = value1;
        goto done774;
    }
    if (value1 == value15) {
        value4 = value1;
        goto done774;
    }
    value7 = 0u;
    value4 = value4 + 2u;
    if (value15 < value4) {
        value4 = value1;
    } else {
        value7 = reader.varpayload(value6, value1, value4);
    }
    value9 = reader.appendvarbyte(value9, value7, 7);
    if (!reader.morevarbytes(value7)) goto done774;
    if (value4 == value15) goto done774;
    value7 = 0u;
    value5 = value4 + 1u;
    if (value15 < value5) {
        value5 = value4;
    } else {
        value7 = reader.varpayload(value6, value4, value5);
    }
    value9 = reader.appendvarbyte(value9, value7, 14);
    if (!reader.morevarbytes(value7)) {
        value4 = value5;
        goto done774;
    }
    if (value5 == value15) {
        value4 = value5;
        goto done774;
    }
    value4 = 0u;
    value7 = value5 + 1u;
    if (value15 < value7) {
        value7 = value5;
    } else {
        value4 = reader.varpayload(value6, value5, value7);
    }
    value9 = reader.appendvarbyte(value9, value4, 21);
    if (!reader.morevarbytes(value4)) {
        value4 = value7;
        goto done774;
    }
    if (value7 == value15) {
        value4 = value7;
        goto done774;
    }
    value4 = value7 + 1u;
    word1 = value4;
    if (value15 < word1) {
        value4 = value7;
        goto done774;
    }
    reader.seek(value4);
    value9 = (U32(load<U8>((value6 + value7), 0u)) << 28) | value9;
    goto done774;
done775:;
    value10 = 0u;
    value4 = value5 + 3u;
    if (value15 < value4) {
        value4 = value1;
    } else {
        value10 = reader.varpayload(value6, value1, value4);
    }
    value9 = reader.appendvarbyte(value9, value10, 7);
    if (!reader.morevarbytes(value10)) goto done774;
    if (value4 == value15) goto done774;
    value7 = 0u;
    value5 = value4 + 1u;
    if (value15 < value5) {
        value5 = value4;
    } else {
        value7 = reader.varpayload(value6, value4, value5);
    }
    value9 = reader.appendvarbyte(value9, value7, 14);
    if (!reader.morevarbytes(value7)) {
        value4 = value5;
        goto done774;
    }
    if (value5 == value15) {
        value4 = value5;
        goto done774;
    }
    value4 = 0u;
    value7 = value5 + 1u;
    if (value15 < value7) {
        value7 = value5;
    } else {
        value4 = reader.varpayload(value6, value5, value7);
    }
    value9 = reader.appendvarbyte(value9, value4, 21);
    if (!reader.morevarbytes(value4)) {
        value4 = value7;
        goto done774;
    }
    if (value7 == value15) {
        value4 = value7;
        goto done774;
    }
    value5 = 0u;
    value4 = value7 + 1u;
    word1 = value4;
    if (value15 < word1) {
        value4 = value7;
        goto done801;
    }
    reader.seek(value4);
    value5 = U32(load<U8>((value6 + value7), 0u)) << 28;
done801:;
    value9 = value5 | value9;
done774:;
    store<U32>(value11, 284, value9);
    value9 = 0u;
    value1 = value4 + 1u;
    word0 = value1;
    if (word0 > value15) goto done803;
    value5 = reader.data();
    reader.seek(value1);
    value2 = load<S8>((value4 + value5), 0u);
    value9 = value2 & 127u;
    if (S32(value2) >= 0) goto done803;
    if (value1 == value15) goto done803;
    value7 = 0u;
    value4 = value4 + 2u;
    if (value15 < value4) {
        value4 = value1;
    } else {
        value7 = reader.varpayload(value5, value1, value4);
    }
    value9 = reader.appendvarbyte(value9, value7, 7);
    if (!reader.morevarbytes(value7)) goto done803;
    if (value4 == value15) goto done803;
    value7 = 0u;
    value8 = value4 + 1u;
    if (value15 < value8) {
        value8 = value4;
    } else {
        value7 = reader.varpayload(value5, value4, value8);
    }
    value9 = reader.appendvarbyte(value9, value7, 14);
    if (!reader.morevarbytes(value7)) goto done803;
    if (value8 == value15) goto done803;
    value4 = 0u;
    value7 = value8 + 1u;
    if (value15 < value7) {
        value7 = value8;
    } else {
        value4 = reader.varpayload(value5, value8, value7);
    }
    value9 = reader.appendvarbyte(value9, value4, 21);
    if (!reader.morevarbytes(value4)) goto done803;
    if (value7 == value15) goto done803;
    value1 = value7 + 1u;
    word1 = value1;
    if (value15 >= word1) {
        reader.seek(value1);
        word0 = U32(load<U8>((value5 + value7), 0u)) << 28;
        goto done810;
    }
    word0 = 0u;
done810:;
    value9 = word0 | value9;
done803:;
    store<U32>(value11, 288, value9);
    value8 = entities::rosterownerview{value11}.texts();
    value10 = 0u;
    do {
        value7 = reader.alignbyte();
        value11 = reader.data();
        value1 = value11 + value7;
        value4 = value1;
        value9 = reader.length();
        if (value7 >= value9) goto done814;
        value6 = value9 + value11;
        value2 = value7;
        do {
            value5 = value2 + 1u;
            if (!reader.readtextbyte(value11, value2)) goto done814;
            ++value4;
            value2 = value5;
        } while (value2 != value9);
        value4 = value6;
    done814:;
        value9 = value4 - value1;
        word0 = value9;
        if (word0 >= 4294967280u) goto done517;
        value6 = value10 * 12u;
        value2 = value9 <= 10u ? reader.shorttext(scratch13, value9) : reader.longtext(scratch13, value9);
        value6 = value6 + value8;
        if (value1 == value4) goto done818;
        value9 = 0u;
        value5 = (value4 - (value7 + value11)) & 7u;
        if (value5) {
            do {
                store<U8>(value2, 0, U32(load<U8>(value1, 0)));
                ++value2;
                ++value1;
                ++value9;
                word0 = value9;
            } while (word0 != value5);
        }
        if ((((value7 ^ 4294967295u) + value4) - value11) < 7u) goto done818;
        do {
            store<U8>(value2, 0, U32(load<U8>(value1, 0)));
            store<U8>(value2, 1, U32(load<U8>(value1, 1)));
            store<U8>(value2, 2, U32(load<U8>(value1, 2)));
            store<U8>(value2, 3, U32(load<U8>(value1, 3)));
            store<U8>(value2, 4, U32(load<U8>(value1, 4)));
            store<U8>(value2, 5, U32(load<U8>(value1, 5)));
            store<U8>(value2, 6, U32(load<U8>(value1, 6)));
            store<U8>(value2, 7, U32(load<U8>(value1, 7)));
            value2 = value2 + 8u;
            value1 = value1 + 8u;
            word0 = value1;
        } while (word0 != value4);
    done818:;
        store<U8>(value2, 0, 0u);
        textview{value6}.release();
        store<U64>(value6, 0, load<U64>(scratch13, 8));
        store<U32>(value6, 8, load<U32>(scratch13, 16));
        ++value10;
        word0 = value10;
    } while (word0 != 10u);
    value6 = U32(load<U8>(value12, 59));
branch557:;
    if (!(value6 & 8u)) goto done823;
    value9 = load<U32>(value12, 28);
    value34 = (U64(((value9 & 32767u) ^ (value9 >> 15)))) * 3432918353ull;
    value34 = (value34 >> (32ull & 63)) ^ value34;
    value36 = (value34 & 127ull) * 72340172838076673ull;
    value1 = U32(value34) >> 7;
    value2 = load<U32>(value12, 0);
    value4 = load<U32>(value2, 928);
    value8 = load<U32>(value2, 936);
    value2 = load<U32>(value2, 924);
    value5 = 0u;
repeat824:;
    value7 = value1 & value8;
    value34 = (load<U64>((value2 + value7), 0u)) ^ value36;
    value35 = ((value34 ^ 18446744073709551615ull) & (value34 - 72340172838076673ull)) & 9259542123273814144ull;
    wide0 = value35;
    if (!U32(!wide0)) {
        do {
            value1 = value4 + ((((U32(U64(__builtin_ctzg(value35, 64))) >> 3) + value7) & value8) << 3);
            word0 = value1;
            if (load<U32>(word0, 0) == value9) goto done825;
            value35 = (value35 - 1ull) & value35;
            wide0 = value35;
        } while (wide0 != 0ull);
    }
    value5 = value5 + 8u;
    value1 = value5 + value7;
    goto repeat824;
done825:;
    value7 = load<U32>(value1, 4);
    word0 = value7;
    if (!word0) goto done823;
    value4 = reader.alignbyte();
    value6 = 0u;
    value9 = value4 + 1u;
    word0 = value9;
    value5 = reader.length();
    word1 = value5;
    if (word0 > word1) {
        value2 = value9;
        value9 = value4;
        word0 = 0u;
        goto done830;
    }
    reader.seek(value9);
    value2 = value4 + 2u;
    word0 = reader.data() + value4;
    word0 = load<U8>(word0, 0);
done830:;
    value1 = word0;
    if (value2 > value5) {
        value4 = value2;
        value2 = value9;
        goto done832;
    }
    reader.seek(value2);
    value4 = value2 + 1u;
    word0 = reader.data() + value9;
    value6 = U32(load<U8>(word0, 0));
done832:;
    value9 = 0u;
    if (value4 <= value5) {
        reader.seek(value4);
        word0 = reader.data() + value2;
        value9 = U32(load<U8>(word0, 0));
    }
    store<U8>(value7, 12, value1);
    store<U8>(value7, 14, value9);
    store<U8>(value7, 13, value6);
    value6 = U32(load<U8>(value12, 59));
done823:;
    if (value6 & 16u) {
        word0 = load<U32>(value12, 0);
        value5 = load<U32>(word0, 1388);
        value1 = reader.alignbyte();
        value2 = 0u;
        value4 = 0u;
        if (value1 != reader.length()) {
            value4 = 1u;
            word0 = reader.data() + value1;
            value2 = U32(load<U8>(word0, 0)) & 1u;
        }
        reader.seek((value1 + value4));
        store<U8>(value5, 492, value2);
        value6 = U32(load<U8>(value12, 59));
    }
    if (!(value6 & 32u)) goto done839;
    value9 = load<U32>(value12, 28);
    value34 = (U64(((value9 & 32767u) ^ (value9 >> 15)))) * 3432918353ull;
    value34 = (value34 >> (32ull & 63)) ^ value34;
    value36 = (value34 & 127ull) * 72340172838076673ull;
    value1 = U32(value34) >> 7;
    value2 = load<U32>(value12, 0);
    value4 = load<U32>(value2, 1008);
    value8 = load<U32>(value2, 1016);
    value2 = load<U32>(value2, 1004);
    value5 = 0u;
repeat840:;
    value7 = value1 & value8;
    value34 = (load<U64>((value2 + value7), 0u)) ^ value36;
    value35 = ((value34 ^ 18446744073709551615ull) & (value34 - 72340172838076673ull)) & 9259542123273814144ull;
    wide0 = value35;
    if (!U32(!wide0)) {
        do {
            value1 = value4 + ((((U32(U64(__builtin_ctzg(value35, 64))) >> 3) + value7) & value8) << 3);
            word0 = value1;
            if (load<U32>(word0, 0) == value9) goto done841;
            value35 = (value35 - 1ull) & value35;
            wide0 = value35;
        } while (wide0 != 0ull);
    }
    value5 = value5 + 8u;
    value1 = value5 + value7;
    goto repeat840;
done841:;
    value16 = load<U32>(value1, 4);
    word0 = value16;
    if (!word0) goto done839;
    value8 = value16 + 32u;
    value10 = 0u;
    do {
        value7 = reader.alignbyte();
        value11 = reader.data();
        value1 = value11 + value7;
        value4 = value1;
        value9 = reader.length();
        if (value7 >= value9) goto done847;
        value6 = value9 + value11;
        value2 = value7;
        do {
            value5 = value2 + 1u;
            if (!reader.readtextbyte(value11, value2)) goto done847;
            ++value4;
            value2 = value5;
        } while (value2 != value9);
        value4 = value6;
    done847:;
        value9 = value4 - value1;
        word0 = value9;
        if (word0 >= 4294967280u) goto done517;
        value6 = value10 * 12u;
        value2 = value9 <= 10u ? reader.shorttext(scratch13, value9) : reader.longtext(scratch13, value9);
        value6 = value6 + value8;
        if (value1 == value4) goto done851;
        value9 = 0u;
        value5 = (value4 - (value7 + value11)) & 7u;
        if (value5) {
            do {
                store<U8>(value2, 0, U32(load<U8>(value1, 0)));
                ++value2;
                ++value1;
                ++value9;
                word0 = value9;
            } while (word0 != value5);
        }
        if ((((value7 ^ 4294967295u) + value4) - value11) < 7u) goto done851;
        do {
            store<U8>(value2, 0, U32(load<U8>(value1, 0)));
            store<U8>(value2, 1, U32(load<U8>(value1, 1)));
            store<U8>(value2, 2, U32(load<U8>(value1, 2)));
            store<U8>(value2, 3, U32(load<U8>(value1, 3)));
            store<U8>(value2, 4, U32(load<U8>(value1, 4)));
            store<U8>(value2, 5, U32(load<U8>(value1, 5)));
            store<U8>(value2, 6, U32(load<U8>(value1, 6)));
            store<U8>(value2, 7, U32(load<U8>(value1, 7)));
            value2 = value2 + 8u;
            value1 = value1 + 8u;
            word0 = value1;
        } while (word0 != value4);
    done851:;
        store<U8>(value2, 0, 0u);
        textview{value6}.release();
        store<U64>(value6, 0, load<U64>(scratch13, 8));
        store<U32>(value6, 8, load<U32>(scratch13, 16));
        ++value10;
        word0 = value10;
    } while (word0 != 100u);
    value9 = value16 + 1632u;
    value2 = 0u;
    do {
        store<U32>((value2 << 2) + value9, 0, reader.readhandleat(reader.alignbyte()));
        ++value2;
        word0 = value2;
    } while (word0 != 100u);
    value7 = reader.alignbyte();
    value10 = reader.data();
    value1 = value10 + value7;
    value4 = value1;
    value8 = reader.length();
    if (value7 >= value8) goto done862;
    value6 = value8 + value10;
    value2 = value7;
    do {
        value5 = value2 + 1u;
        if (!reader.readtextbyte(value10, value2)) goto done862;
        ++value4;
        value2 = value5;
    } while (value2 != value8);
    value4 = value6;
done862:;
    value6 = value4 - value1;
    word0 = value6;
    if (word0 >= 4294967280u) goto done517;
    value2 = value6 <= 10u ? reader.shorttext(scratch13, value6) : reader.longtext(scratch13, value6);
    if (value1 == value4) goto done866;
    value5 = (value4 - (value7 + value10)) & 7u;
    if (value5) {
        value9 = 0u;
        do {
            store<U8>(value2, 0, U32(load<U8>(value1, 0)));
            ++value2;
            ++value1;
            ++value9;
            word0 = value9;
        } while (word0 != value5);
    }
    if ((((value7 ^ 4294967295u) + value4) - value10) < 7u) goto done866;
    do {
        store<U8>(value2, 0, U32(load<U8>(value1, 0)));
        store<U8>(value2, 1, U32(load<U8>(value1, 1)));
        store<U8>(value2, 2, U32(load<U8>(value1, 2)));
        store<U8>(value2, 3, U32(load<U8>(value1, 3)));
        store<U8>(value2, 4, U32(load<U8>(value1, 4)));
        store<U8>(value2, 5, U32(load<U8>(value1, 5)));
        store<U8>(value2, 6, U32(load<U8>(value1, 6)));
        store<U8>(value2, 7, U32(load<U8>(value1, 7)));
        value2 = value2 + 8u;
        value1 = value1 + 8u;
        word0 = value1;
    } while (word0 != value4);
done866:;
    value1 = value16 + 2432u;
    store<U8>(value2, 0, 0u);
    if (S32(load<S8>(value16, 2443)) < 0) {
        freeblock(load<U32>(value1, 0));
    }
    store<U64>(value1, 0, load<U64>(scratch13, 8));
    store<U32>(value1, 8, load<U32>(scratch13, 16));
    value5 = value16 + 2444u;
    value1 = 0u;
    do {
        value4 = reader.alignbyte();
        word0 = value1 + value5;
        value2 = value4 + 1u;
        word1 = reader.readbyte(value4);
        store<U8>(word0, 0, word1);
        ++value1;
        word0 = value1;
    } while (word0 != 100u);
    value7 = reader.alignbyte();
    value10 = reader.data();
    value1 = value10 + value7;
    value4 = value1;
    value8 = reader.length();
    if (value7 >= value8) goto done877;
    value6 = value8 + value10;
    value2 = value7;
    do {
        value5 = value2 + 1u;
        if (!reader.readtextbyte(value10, value2)) goto done877;
        ++value4;
        value2 = value5;
    } while (value2 != value8);
    value4 = value6;
done877:;
    value6 = value4 - value1;
    word0 = value6;
    if (word0 >= 4294967280u) goto done517;
    value2 = value6 <= 10u ? reader.shorttext(scratch13, value6) : reader.longtext(scratch13, value6);
    if (value1 == value4) goto done881;
    value5 = (value4 - (value7 + value10)) & 7u;
    if (value5) {
        value9 = 0u;
        do {
            store<U8>(value2, 0, U32(load<U8>(value1, 0)));
            ++value2;
            ++value1;
            ++value9;
            word0 = value9;
        } while (word0 != value5);
    }
    if ((((value7 ^ 4294967295u) + value4) - value10) < 7u) goto done881;
    do {
        store<U8>(value2, 0, U32(load<U8>(value1, 0)));
        store<U8>(value2, 1, U32(load<U8>(value1, 1)));
        store<U8>(value2, 2, U32(load<U8>(value1, 2)));
        store<U8>(value2, 3, U32(load<U8>(value1, 3)));
        store<U8>(value2, 4, U32(load<U8>(value1, 4)));
        store<U8>(value2, 5, U32(load<U8>(value1, 5)));
        store<U8>(value2, 6, U32(load<U8>(value1, 6)));
        store<U8>(value2, 7, U32(load<U8>(value1, 7)));
        value2 = value2 + 8u;
        value1 = value1 + 8u;
        word0 = value1;
    } while (word0 != value4);
done881:;
    value1 = value16 + 2944u;
    value9 = 0u;
    store<U8>(value2, 0, 0u);
    if (S32(load<S8>(value16, 2955)) < 0) {
        freeblock(load<U32>(value1, 0));
    }
    store<U64>(value1, 0, load<U64>(scratch13, 8));
    store<U32>(value1, 8, load<U32>(scratch13, 16));
    value8 = value16 + 2956u;
    value15 = reader.length();
    value6 = reader.bitoffset();
    if (!value6) goto branch887;
    value1 = 0u;
    do {
        value7 = value8 + (value1 << 1);
        value11 = reader.data();
        if (!(value9 & 1u)) {
            value6 = 0u;
            reader.setbitoffset(0u);
            value5 = reader.position();
            value4 = value5 + 1u;
            reader.seek(value4);
            value2 = value5 + 2u;
            word1 = value2;
            if (value15 < word1) {
                value9 = 0u;
                goto done889;
            }
            reader.seek(value2);
            value4 = load<S8>((value4 + value11), 0u);
            value9 = value4 & 127u;
            if (S32(value4) >= 0) {
                value4 = value2;
                goto done889;
            }
            if (value2 != value15) goto done891;
            value4 = value2;
            goto done889;
        }
        value9 = 0u;
        value4 = reader.position();
        value5 = value4 + 1u;
        word0 = value5;
        if (word0 > value15) goto done889;
        reader.seek(value5);
        value2 = load<S8>((value4 + value11), 0u);
        value9 = value2 & 127u;
        if (S32(value2) >= 0) {
            value4 = value5;
            goto done889;
        }
        if (value5 == value15) {
            value4 = value5;
            goto done889;
        }
        value2 = 0u;
        value4 = value4 + 2u;
        if (value15 < value4) {
            value4 = value5;
        } else {
            value2 = reader.varpayload(value11, value5, value4);
        }
        value9 = reader.appendvarbyte(value9, value2, 7);
        if (!reader.morevarbytes(value2)) goto done889;
        if (value4 == value15) goto done889;
        value2 = 0u;
        value10 = value4 + 1u;
        if (value15 < value10) {
            value10 = value4;
        } else {
            value2 = reader.varpayload(value11, value4, value10);
        }
        value9 = reader.appendvarbyte(value9, value2, 14);
        if (!reader.morevarbytes(value2)) {
            value4 = value10;
            goto done889;
        }
        if (value10 == value15) {
            value4 = value10;
            goto done889;
        }
        value2 = value10 + 1u;
        word1 = value2;
        if (value15 < word1) {
            value4 = value10;
            goto done889;
        }
        reader.seek(value2);
        if (S32(U32(load<S8>((value10 + value11), 0u))) >= 0) {
            value4 = value2;
            goto done889;
        }
        if (value2 == value15) {
            value4 = value2;
            goto done889;
        }
        value4 = value2 + 1u;
        word0 = value4;
        if (word0 <= value15) goto done890;
        value4 = value2;
        goto done889;
    done891:;
        value4 = value5 + 3u;
        word1 = value4;
        if (value15 < word1) {
            value4 = value2;
            word0 = 0u;
            goto done906;
        }
        reader.seek(value4);
        word0 = load<U8>((value2 + value11), 0u);
    done906:;
        value2 = word0;
        value9 = ((word0 & 127u) << 7) | value9;
        if (S32(S8(value2)) >= 0) goto done889;
        if (value4 == value15) goto done889;
        value10 = value4 + 1u;
        word1 = value10;
        if (value15 < word1) {
            value10 = value4;
            word0 = 0u;
            goto done908;
        }
        reader.seek(value10);
        word0 = load<U8>((value4 + value11), 0u);
    done908:;
        value2 = word0;
        value9 = ((word0 & 127u) << 14) | value9;
        if (S32(S8(value2)) >= 0) {
            value4 = value10;
            goto done889;
        }
        if (value10 == value15) {
            value4 = value10;
            goto done889;
        }
        value2 = value10 + 1u;
        word1 = value2;
        if (value15 < word1) {
            value4 = value10;
            goto done889;
        }
        reader.seek(value2);
        if (S32(U32(load<S8>((value10 + value11), 0u))) >= 0) {
            value4 = value2;
            goto done889;
        }
        if (value2 == value15) {
            value4 = value2;
            goto done889;
        }
        value4 = value2 + 1u;
        word0 = value4;
        if (word0 <= value15) goto done890;
        value4 = value2;
        goto done889;
    done890:;
        reader.seek(value4);
    done889:;
        store<U16>(value7, 0, value9);
        value9 = 1u;
        ++value1;
        word0 = value1;
    } while (word0 != 100u);
    value10 = value16 + 3556u;
    if (!value6) goto done886;
    reader.setbitoffset(0u);
    ++value4;
    reader.seek(value4);
    goto done886;
branch887:;
    value4 = reader.position();
    value1 = 0u;
    do {
        value2 = value4 + 1u;
        word1 = value2;
        if (value15 < word1) {
            value9 = 0u;
            goto done916;
        }
        value7 = reader.data();
        reader.seek(value2);
        value5 = load<S8>((value4 + value7), 0u);
        value9 = value5 & 127u;
        if (S32(value5) >= 0) {
            value4 = value2;
            goto done916;
        }
        if (value2 == value15) {
            value4 = value2;
            goto done916;
        }
        value10 = 0u;
        value4 = value4 + 2u;
        if (value15 < value4) {
            value4 = value2;
        } else {
            value10 = reader.varpayload(value7, value2, value4);
        }
        value9 = reader.appendvarbyte(value9, value10, 7);
        if (!reader.morevarbytes(value10)) goto done916;
        if (value4 == value15) goto done916;
        value10 = 0u;
        value6 = value4 + 1u;
        if (value15 < value6) {
            value6 = value4;
        } else {
            value10 = reader.varpayload(value7, value4, value6);
        }
        value9 = reader.appendvarbyte(value9, value10, 14);
        if (!reader.morevarbytes(value10)) {
            value4 = value6;
            goto done916;
        }
        if (value6 == value15) {
            value4 = value6;
            goto done916;
        }
        value2 = value6 + 1u;
        word1 = value2;
        if (value15 < word1) {
            value4 = value6;
            goto done916;
        }
        reader.seek(value2);
        if (S32(U32(load<S8>((value6 + value7), 0u))) >= 0) {
            value4 = value2;
            goto done916;
        }
        if (value2 == value15) {
            value4 = value2;
            goto done916;
        }
        value4 = value2 + 1u;
        word1 = value4;
        if (value15 < word1) {
            value4 = value2;
            goto done916;
        }
        reader.seek(value4);
    done916:;
        store<U16>((value8 + (value1 << 1)), 0u, value9);
        ++value1;
        word0 = value1;
    } while (word0 != 100u);
    value10 = value16 + 3556u;
done886:;
    value8 = reader.data();
    value1 = value8 + value4;
    value9 = value1;
    if (value4 >= value15) goto done930;
    value5 = value8 + value15;
    value6 = value4;
    do {
        value2 = value6 + 1u;
        if (!reader.readtextbyte(value8, value6)) goto done930;
        ++value9;
        value6 = value2;
    } while (value6 != value15);
    value9 = value5;
done930:;
    value7 = value9 - value1;
    word0 = value7;
    if (word0 >= 4294967280u) goto done517;
    value2 = value7 <= 10u ? reader.shorttext(scratch13, value7) : reader.longtext(scratch13, value7);
    if (value1 == value9) goto done934;
    value7 = ((value4 ^ 4294967295u) + value9) - value8;
    value5 = (value9 - (value4 + value8)) & 7u;
    if (value5) {
        value4 = 0u;
        do {
            store<U8>(value2, 0, U32(load<U8>(value1, 0)));
            ++value2;
            ++value1;
            ++value4;
            word0 = value4;
        } while (word0 != value5);
    }
    if (value7 < 7u) goto done934;
    do {
        store<U8>(value2, 0, U32(load<U8>(value1, 0)));
        store<U8>(value2, 1, U32(load<U8>(value1, 1)));
        store<U8>(value2, 2, U32(load<U8>(value1, 2)));
        store<U8>(value2, 3, U32(load<U8>(value1, 3)));
        store<U8>(value2, 4, U32(load<U8>(value1, 4)));
        store<U8>(value2, 5, U32(load<U8>(value1, 5)));
        store<U8>(value2, 6, U32(load<U8>(value1, 6)));
        store<U8>(value2, 7, U32(load<U8>(value1, 7)));
        value2 = value2 + 8u;
        value1 = value1 + 8u;
        word0 = value1;
    } while (word0 != value9);
done934:;
    store<U8>(value2, 0, 0u);
    if (S32(load<S8>(value16, 3567)) < 0) {
        freeblock(load<U32>(value10, 0));
    }
    value11 = scratch13 + 16u;
    store<U64>(value10, 0, load<U64>(scratch13, 8));
    store<U32>(value10, 8, load<U32>(scratch13, 16));
    value10 = value16 + 3568u;
    value2 = 0u;
    do {
        word0 = load<U32>(value16, 0);
        value9 = load<U32>(word0, 0);
        value1 = reader.alignbyte();
        value4 = 0u;
        value8 = value1 + 4u;
        word0 = value8;
        if (word0 <= reader.length()) {
            value4 = value1 + 1u;
            reader.seek(value4);
            value15 = reader.data();
            value6 = U32(load<U8>((value15 + value1), 0u));
            value7 = value1 + 2u;
            reader.seek(value7);
            value5 = U32(load<U8>((value4 + value15), 0u));
            value4 = value1 + 3u;
            reader.seek(value4);
            value1 = U32(load<U8>((value7 + value15), 0u));
            reader.seek(value8);
            value4 = ((value6 | (value5 << 8)) | (value1 << 16)) | (U32(load<U8>((value4 + value15), 0u)) << 24);
        }
        value7 = (value2 * 12u) + value10;
        store<U32>(scratch13, 24, U32(__builtin_rotateleft32(value4, 15u)));
        value1 = scratch13 + 32u;
        bindreference(value1, value9, (scratch13 + 24u));
        value5 = load<U32>(scratch13, 32);
        store<U32>(scratch13, 8, value5);
        store<U32>(scratch13, 16, (scratch13 + 8u));
        value4 = load<U32>(scratch13, 36);
        word1 = value4;
        if (value1 == word1) {
            store<U32>(scratch13, 12, (scratch13 + 8u));
            word0 = value11;
            goto done943;
        }
        store<U32>(scratch13, 12, value4);
        store<U32>(scratch13, 16, load<U32>(scratch13, 40));
        store<U32>(value4, 8, (scratch13 + 8u));
        word0 = load<U32>(scratch13, 40) + 4u;
    done943:;
        value4 = scratch13 + 8u;
        store<U32>(word0, 0, value4);
        store<U32>(scratch13, 32, 0u);
        value1 = scratch13 + 32u;
        store<U32>(scratch13, 40, value1);
        store<U32>(scratch13, 36, value1);
        if (value4 == value7) {
            value1 = load<U32>(scratch13, 12);
            word0 = load<U32>(scratch13, 16);
            goto done945;
        }
        value1 = load<U32>(value7, 4);
        store<U32>(value1, 8, load<U32>(value7, 8));
        store<U32>(load<U32>(value7, 8), 4u, value1);
        store<U32>(value7, 8, value7);
        value1 = load<U32>(scratch13, 12);
        store<U32>(value7, 0, value5);
        if ((scratch13 + 8u) == value1) {
            store<U32>(value7, 4, value7);
            word0 = value7 + 8u;
            goto done947;
        }
        store<U32>(value7, 4, value1);
        store<U32>(value7, 8, load<U32>(scratch13, 16));
        store<U32>(value1, 8, value7);
        word0 = load<U32>(scratch13, 16) + 4u;
    done947:;
        store<U32>(word0, 0, value7);
        store<U32>(scratch13, 8, 0u);
        value1 = scratch13 + 8u;
        store<U32>(scratch13, 16, value1);
        store<U32>(scratch13, 12, value1);
        word0 = value1;
    done945:;
        value4 = word0;
        store<U32>(value1, 8, value4);
        store<U32>(load<U32>(scratch13, 16), 4u, value1);
        value1 = load<U32>(scratch13, 36);
        store<U32>(value1, 8, load<U32>(scratch13, 40));
        store<U32>(load<U32>(scratch13, 40), 4u, value1);
        ++value2;
        word0 = value2;
    } while (word0 != 100u);
    value7 = reader.alignbyte();
    value10 = reader.data();
    value1 = value10 + value7;
    value4 = value1;
    value8 = reader.length();
    if (value7 >= value8) goto done951;
    value6 = value8 + value10;
    value2 = value7;
    do {
        value5 = value2 + 1u;
        if (!reader.readtextbyte(value10, value2)) goto done951;
        ++value4;
        value2 = value5;
    } while (value2 != value8);
    value4 = value6;
done951:;
    value6 = value4 - value1;
    word0 = value6;
    if (word0 >= 4294967280u) goto done517;
    value2 = value6 <= 10u ? reader.shorttext(scratch13, value6) : reader.longtext(scratch13, value6);
    if (value1 == value4) goto done955;
    value5 = (value4 - (value7 + value10)) & 7u;
    if (value5) {
        value9 = 0u;
        do {
            store<U8>(value2, 0, U32(load<U8>(value1, 0)));
            ++value2;
            ++value1;
            ++value9;
            word0 = value9;
        } while (word0 != value5);
    }
    if ((((value7 ^ 4294967295u) + value4) - value10) < 7u) goto done955;
    do {
        store<U8>(value2, 0, U32(load<U8>(value1, 0)));
        store<U8>(value2, 1, U32(load<U8>(value1, 1)));
        store<U8>(value2, 2, U32(load<U8>(value1, 2)));
        store<U8>(value2, 3, U32(load<U8>(value1, 3)));
        store<U8>(value2, 4, U32(load<U8>(value1, 4)));
        store<U8>(value2, 5, U32(load<U8>(value1, 5)));
        store<U8>(value2, 6, U32(load<U8>(value1, 6)));
        store<U8>(value2, 7, U32(load<U8>(value1, 7)));
        value2 = value2 + 8u;
        value1 = value1 + 8u;
        word0 = value1;
    } while (word0 != value4);
done955:;
    value1 = value16 + 5168u;
    store<U8>(value2, 0, 0u);
    if (S32(load<S8>(value16, 5179)) < 0) {
        freeblock(load<U32>(value1, 0));
    }
    store<U64>(value1, 0, load<U64>(scratch13, 8));
    store<U32>(value1, 8, load<U32>(scratch13, 16));
    value8 = value16 + 5180u;
    value10 = 0u;
    do {
        value7 = reader.alignbyte();
        value11 = reader.data();
        value1 = value11 + value7;
        value4 = value1;
        value9 = reader.length();
        if (value7 >= value9) goto done963;
        value6 = value9 + value11;
        value2 = value7;
        do {
            value5 = value2 + 1u;
            if (!reader.readtextbyte(value11, value2)) goto done963;
            ++value4;
            value2 = value5;
        } while (value2 != value9);
        value4 = value6;
    done963:;
        value9 = value4 - value1;
        word0 = value9;
        if (word0 >= 4294967280u) goto done517;
        value6 = value10 * 12u;
        value2 = value9 <= 10u ? reader.shorttext(scratch13, value9) : reader.longtext(scratch13, value9);
        value6 = value6 + value8;
        if (value1 == value4) goto done967;
        value9 = 0u;
        value5 = (value4 - (value7 + value11)) & 7u;
        if (value5) {
            do {
                store<U8>(value2, 0, U32(load<U8>(value1, 0)));
                ++value2;
                ++value1;
                ++value9;
                word0 = value9;
            } while (word0 != value5);
        }
        if ((((value7 ^ 4294967295u) + value4) - value11) < 7u) goto done967;
        do {
            store<U8>(value2, 0, U32(load<U8>(value1, 0)));
            store<U8>(value2, 1, U32(load<U8>(value1, 1)));
            store<U8>(value2, 2, U32(load<U8>(value1, 2)));
            store<U8>(value2, 3, U32(load<U8>(value1, 3)));
            store<U8>(value2, 4, U32(load<U8>(value1, 4)));
            store<U8>(value2, 5, U32(load<U8>(value1, 5)));
            store<U8>(value2, 6, U32(load<U8>(value1, 6)));
            store<U8>(value2, 7, U32(load<U8>(value1, 7)));
            value2 = value2 + 8u;
            value1 = value1 + 8u;
            word0 = value1;
        } while (word0 != value4);
    done967:;
        store<U8>(value2, 0, 0u);
        textview{value6}.release();
        store<U64>(value6, 0, load<U64>(scratch13, 8));
        store<U32>(value6, 8, load<U32>(scratch13, 16));
        ++value10;
        word0 = value10;
    } while (word0 != 100u);
    value7 = reader.alignbyte();
    value10 = reader.data();
    value1 = value10 + value7;
    value4 = value1;
    value8 = reader.length();
    if (value7 >= value8) goto done974;
    value6 = value8 + value10;
    value2 = value7;
    do {
        value5 = value2 + 1u;
        if (!reader.readtextbyte(value10, value2)) goto done974;
        ++value4;
        value2 = value5;
    } while (value2 != value8);
    value4 = value6;
done974:;
    value6 = value4 - value1;
    word0 = value6;
    if (word0 >= 4294967280u) goto done517;
    value2 = value6 <= 10u ? reader.shorttext(scratch13, value6) : reader.longtext(scratch13, value6);
    if (value1 == value4) goto done978;
    value5 = (value4 - (value7 + value10)) & 7u;
    if (value5) {
        value9 = 0u;
        do {
            store<U8>(value2, 0, U32(load<U8>(value1, 0)));
            ++value2;
            ++value1;
            ++value9;
            word0 = value9;
        } while (word0 != value5);
    }
    if ((((value7 ^ 4294967295u) + value4) - value10) < 7u) goto done978;
    do {
        store<U8>(value2, 0, U32(load<U8>(value1, 0)));
        store<U8>(value2, 1, U32(load<U8>(value1, 1)));
        store<U8>(value2, 2, U32(load<U8>(value1, 2)));
        store<U8>(value2, 3, U32(load<U8>(value1, 3)));
        store<U8>(value2, 4, U32(load<U8>(value1, 4)));
        store<U8>(value2, 5, U32(load<U8>(value1, 5)));
        store<U8>(value2, 6, U32(load<U8>(value1, 6)));
        store<U8>(value2, 7, U32(load<U8>(value1, 7)));
        value2 = value2 + 8u;
        value1 = value1 + 8u;
        word0 = value1;
    } while (word0 != value4);
done978:;
    value1 = value16 + 6780u;
    store<U8>(value2, 0, 0u);
    if (S32(load<S8>(value16, 6791)) < 0) {
        freeblock(load<U32>(value1, 0));
    }
    store<U64>(value1, 0, load<U64>(scratch13, 8));
    store<U32>(value1, 8, load<U32>(scratch13, 16));
    value6 = U32(load<U8>(value12, 59));
done839:;
    if (!(value6 & 64u)) goto done983;
    value8 = load<U32>(value12, 28);
    value34 = (U64(((value8 & 32767u) ^ (value8 >> 15)))) * 3432918353ull;
    value34 = (value34 >> (32ull & 63)) ^ value34;
    value36 = (value34 & 127ull) * 72340172838076673ull;
    value1 = U32(value34) >> 7;
    value2 = load<U32>(value12, 0);
    value4 = load<U32>((value2 + 1076u), 0u);
    value7 = load<U32>((value2 + 1084u), 0u);
    value2 = load<U32>(value2, 1072);
    value6 = 0u;
repeat984:;
    value5 = value1 & value7;
    value34 = (load<U64>((value2 + value5), 0u)) ^ value36;
    value35 = ((value34 ^ 18446744073709551615ull) & (value34 - 72340172838076673ull)) & 9259542123273814144ull;
    wide0 = value35;
    if (!U32(!wide0)) {
        do {
            value1 = value4 + ((((U32(U64(__builtin_ctzg(value35, 64))) >> 3) + value5) & value7) << 3);
            word0 = value1;
            if (load<U32>(word0, 0) == value8) goto done985;
            value35 = (value35 - 1ull) & value35;
            wide0 = value35;
        } while (wide0 != 0ull);
    }
    value6 = value6 + 8u;
    value1 = value6 + value5;
    goto repeat984;
done985:;
    value10 = load<U32>(value1, 4);
    word0 = value10;
    if (!word0) goto done983;
    reader.readpairedhandles(value10);
    value4 = reader.alignbyte();
    value9 = reader.data();
    value1 = value9 + value4;
    value8 = value1;
    value6 = reader.length();
    if (value4 >= value6) goto done1014;
    value7 = value6 + value9;
    value2 = value4;
    do {
        value5 = value2 + 1u;
        if (!reader.readtextbyte(value9, value2)) goto done1014;
        ++value8;
        value2 = value5;
    } while (value2 != value6);
    value8 = value7;
done1014:;
    value7 = value8 - value1;
    word0 = value7;
    if (word0 >= 4294967280u) goto done517;
    value2 = value7 <= 10u ? reader.shorttext(scratch13, value7) : reader.longtext(scratch13, value7);
    value7 = reader.copytext(value2, value1, value8, value4, value9);
    reader.taketext(value10, entities::pairedlayout::firsttext(0), scratch13);
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value4 = reader.position() + 1u;
        reader.seek(value4);
        goto done1023;
    }
    value4 = reader.position();
done1023:;
    value9 = reader.data();
    value1 = value9 + value4;
    value8 = value1;
    value6 = reader.length();
    if (value4 >= value6) goto done1025;
    value7 = value6 + value9;
    value2 = value4;
    do {
        value5 = value2 + 1u;
        if (!reader.readtextbyte(value9, value2)) goto done1025;
        ++value8;
        value2 = value5;
    } while (value2 != value6);
    value8 = value7;
done1025:;
    value7 = value8 - value1;
    word0 = value7;
    if (word0 > 4294967279u) goto done517;
    value2 = value7 >= 11u ? reader.longtext(scratch13, value7) : reader.shorttext(scratch13, value7);
    value7 = reader.copytext(value2, value1, value8, value4, value9);
    reader.taketext(value10, entities::pairedlayout::firsttext(1), scratch13);
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value4 = reader.position() + 1u;
        reader.seek(value4);
        goto done1034;
    }
    value4 = reader.position();
done1034:;
    value9 = reader.data();
    value1 = value9 + value4;
    value8 = value1;
    value6 = reader.length();
    if (value4 >= value6) goto done1036;
    value7 = value6 + value9;
    value2 = value4;
    do {
        value5 = value2 + 1u;
        if (!reader.readtextbyte(value9, value2)) goto done1036;
        ++value8;
        value2 = value5;
    } while (value2 != value6);
    value8 = value7;
done1036:;
    value7 = value8 - value1;
    word0 = value7;
    if (word0 > 4294967279u) goto done517;
    value2 = value7 >= 11u ? reader.longtext(scratch13, value7) : reader.shorttext(scratch13, value7);
    value7 = reader.copytext(value2, value1, value8, value4, value9);
    reader.taketext(value10, entities::pairedlayout::firsttext(2), scratch13);
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value4 = reader.position() + 1u;
        reader.seek(value4);
        goto done1045;
    }
    value4 = reader.position();
done1045:;
    value9 = reader.data();
    value1 = value9 + value4;
    value8 = value1;
    value6 = reader.length();
    if (value4 >= value6) goto done1047;
    value7 = value6 + value9;
    value2 = value4;
    do {
        value5 = value2 + 1u;
        if (!reader.readtextbyte(value9, value2)) goto done1047;
        ++value8;
        value2 = value5;
    } while (value2 != value6);
    value8 = value7;
done1047:;
    value7 = value8 - value1;
    word0 = value7;
    if (word0 > 4294967279u) goto done517;
    value2 = value7 >= 11u ? reader.longtext(scratch13, value7) : reader.shorttext(scratch13, value7);
    value7 = reader.copytext(value2, value1, value8, value4, value9);
    reader.taketext(value10, entities::pairedlayout::firsttext(3), scratch13);
    value4 = reader.alignbyte();
    value9 = reader.data();
    value1 = value9 + value4;
    value8 = value1;
    value6 = reader.length();
    if (value4 >= value6) goto done1058;
    value7 = value6 + value9;
    value2 = value4;
    do {
        value5 = value2 + 1u;
        if (!reader.readtextbyte(value9, value2)) goto done1058;
        ++value8;
        value2 = value5;
    } while (value2 != value6);
    value8 = value7;
done1058:;
    value7 = value8 - value1;
    word0 = value7;
    if (word0 >= 4294967280u) goto done517;
    value2 = value7 <= 10u ? reader.shorttext(scratch13, value7) : reader.longtext(scratch13, value7);
    value7 = reader.copytext(value2, value1, value8, value4, value9);
    reader.taketext(value10, entities::pairedlayout::secondtext(0), scratch13);
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value4 = reader.position() + 1u;
        reader.seek(value4);
        goto done1067;
    }
    value4 = reader.position();
done1067:;
    value9 = reader.data();
    value1 = value9 + value4;
    value8 = value1;
    value6 = reader.length();
    if (value4 >= value6) goto done1069;
    value7 = value6 + value9;
    value2 = value4;
    do {
        value5 = value2 + 1u;
        if (!reader.readtextbyte(value9, value2)) goto done1069;
        ++value8;
        value2 = value5;
    } while (value2 != value6);
    value8 = value7;
done1069:;
    value7 = value8 - value1;
    word0 = value7;
    if (word0 > 4294967279u) goto done517;
    value2 = value7 >= 11u ? reader.longtext(scratch13, value7) : reader.shorttext(scratch13, value7);
    value7 = reader.copytext(value2, value1, value8, value4, value9);
    reader.taketext(value10, entities::pairedlayout::secondtext(1), scratch13);
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value4 = reader.position() + 1u;
        reader.seek(value4);
        goto done1078;
    }
    value4 = reader.position();
done1078:;
    value9 = reader.data();
    value1 = value9 + value4;
    value8 = value1;
    value6 = reader.length();
    if (value4 >= value6) goto done1080;
    value7 = value6 + value9;
    value2 = value4;
    do {
        value5 = value2 + 1u;
        if (!reader.readtextbyte(value9, value2)) goto done1080;
        ++value8;
        value2 = value5;
    } while (value2 != value6);
    value8 = value7;
done1080:;
    value7 = value8 - value1;
    word0 = value7;
    if (word0 > 4294967279u) goto done517;
    value2 = value7 >= 11u ? reader.longtext(scratch13, value7) : reader.shorttext(scratch13, value7);
    value7 = reader.copytext(value2, value1, value8, value4, value9);
    reader.taketext(value10, entities::pairedlayout::secondtext(2), scratch13);
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value4 = reader.position() + 1u;
        reader.seek(value4);
        goto done1089;
    }
    value4 = reader.position();
done1089:;
    value9 = reader.data();
    value1 = value9 + value4;
    value8 = value1;
    value6 = reader.length();
    if (value4 >= value6) goto done1091;
    value7 = value6 + value9;
    value2 = value4;
    do {
        value5 = value2 + 1u;
        if (!reader.readtextbyte(value9, value2)) goto done1091;
        ++value8;
        value2 = value5;
    } while (value2 != value6);
    value8 = value7;
done1091:;
    value7 = value8 - value1;
    word0 = value7;
    if (word0 > 4294967279u) goto done517;
    value2 = value7 >= 11u ? reader.longtext(scratch13, value7) : reader.shorttext(scratch13, value7);
    value7 = reader.copytext(value2, value1, value8, value4, value9);
    reader.taketext(value10, entities::pairedlayout::secondtext(3), scratch13);
    store<U8>(value10, 204, reader.readbyte());
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value2 = reader.position() + 1u;
        reader.seek(value2);
        goto done1103;
    }
    value2 = reader.position();
done1103:;
    word0 = value10;
    value1 = value2 + 1u;
    word1 = reader.readbyte(value2);
    store<U8>(word0, 205, word1);
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value2 = reader.position() + 1u;
        reader.seek(value2);
        goto done1106;
    }
    value2 = reader.position();
done1106:;
    word0 = value10;
    value1 = value2 + 1u;
    word1 = reader.readbyte(value2);
    store<U8>(word0, 206, word1);
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value2 = reader.position() + 1u;
        reader.seek(value2);
        goto done1109;
    }
    value2 = reader.position();
done1109:;
    word0 = value10;
    value1 = value2 + 1u;
    word1 = reader.readbyte(value2);
    store<U8>(word0, 207, word1);
done983:;
    value6 = load<U32>(value12, 104);
    if (value6) {
        value8 = reader.data();
        value10 = reader.length();
        if (reader.bitoffset()) {
            value9 = 0u;
            reader.setbitoffset(0u);
            value4 = reader.position();
            value1 = value4 + 1u;
            reader.seek(value1);
            value2 = value4 + 2u;
            word0 = value2;
            if (word0 > value10) goto done1113;
            reader.seek(value2);
            value1 = load<S8>((value1 + value8), 0u);
            value9 = value1 & 127u;
            if (S32(value1) >= 0) {
                value1 = value2;
                goto done1113;
            }
            if (value2 != value10) goto done1115;
            value1 = value2;
            goto done1113;
        }
        value9 = 0u;
        value1 = reader.position();
        value2 = value1 + 1u;
        word0 = value2;
        if (word0 > value10) goto done1113;
        reader.seek(value2);
        value4 = load<S8>((value1 + value8), 0u);
        value9 = value4 & 127u;
        if (S32(value4) >= 0) {
            value1 = value2;
            goto done1113;
        }
        if (value2 == value10) {
            value1 = value2;
            goto done1113;
        }
        value5 = 0u;
        value1 = value1 + 2u;
        if (value10 < value1) {
            value1 = value2;
        } else {
            value5 = reader.varpayload(value8, value2, value1);
        }
        value9 = reader.appendvarbyte(value9, value5, 7);
        if (!reader.morevarbytes(value5)) goto done1113;
        if (value1 == value10) goto done1113;
        value4 = value1 + 1u;
        word0 = value4;
        if (word0 > value10) goto done1113;
        reader.seek(value4);
        if (S32(U32(load<S8>((value1 + value8), 0u))) >= 0) {
            value1 = value4;
            goto done1113;
        }
        if (value4 == value10) {
            value1 = value4;
            goto done1113;
        }
        value2 = value4 + 1u;
        word1 = value2;
        if (value10 < word1) {
            value1 = value4;
            goto done1113;
        }
        reader.seek(value2);
        if (S32(U32(load<S8>((value4 + value8), 0u))) >= 0) {
            value1 = value2;
            goto done1113;
        }
        if (value2 == value10) {
            value1 = value2;
            goto done1113;
        }
        value1 = value2 + 1u;
        word0 = value1;
        if (word0 <= value10) goto done1114;
        value1 = value2;
        goto done1113;
    done1115:;
        value7 = 0u;
        value1 = value4 + 3u;
        if (value10 < value1) {
            value1 = value2;
        } else {
            value7 = reader.varpayload(value8, value2, value1);
        }
        value9 = reader.appendvarbyte(value9, value7, 7);
        if (!reader.morevarbytes(value7)) goto done1113;
        if (value1 == value10) goto done1113;
        value4 = value1 + 1u;
        word0 = value4;
        if (word0 > value10) goto done1113;
        reader.seek(value4);
        if (S32(U32(load<S8>((value1 + value8), 0u))) >= 0) {
            value1 = value4;
            goto done1113;
        }
        if (value4 == value10) {
            value1 = value4;
            goto done1113;
        }
        value2 = value4 + 1u;
        word1 = value2;
        if (value10 < word1) {
            value1 = value4;
            goto done1113;
        }
        reader.seek(value2);
        if (S32(U32(load<S8>((value4 + value8), 0u))) >= 0) {
            value1 = value2;
            goto done1113;
        }
        if (value2 == value10) {
            value1 = value2;
            goto done1113;
        }
        value1 = value2 + 1u;
        word0 = value1;
        if (word0 <= value10) goto done1114;
        value1 = value2;
        goto done1113;
    done1114:;
        reader.seek(value1);
    done1113:;
        store<U8>(value6, 12, value9);
        word0 = value6;
        value2 = value1 + 1u;
        word2 = value2;
        if (value10 >= word2) {
            reader.seek(value2);
            word1 = load<U8>((value1 + value8), 0u);
            goto done1134;
        }
        word1 = 0u;
    done1134:;
        store<U8>(word0, 13, word1);
    }
    value1 = load<U8>(value12, 60);
    word0 = value1;
    if (!(word0 & 1u)) goto branch1135;
    word0 = load<U32>(value12, 0);
    value11 = load<U32>(word0, 1388);
    value7 = reader.alignbyte();
    value10 = reader.data();
    value1 = value10 + value7;
    value4 = value1;
    value8 = reader.length();
    if (value7 >= value8) goto done1138;
    value6 = value8 + value10;
    value2 = value7;
    do {
        value5 = value2 + 1u;
        if (!reader.readtextbyte(value10, value2)) goto done1138;
        ++value4;
        value2 = value5;
    } while (value2 != value8);
    value4 = value6;
done1138:;
    value6 = value4 - value1;
    word0 = value6;
    if (word0 >= 4294967280u) goto done517;
    value2 = value6 <= 10u ? reader.shorttext(scratch13, value6) : reader.longtext(scratch13, value6);
    if (value1 == value4) goto done1142;
    value5 = (value4 - (value7 + value10)) & 7u;
    if (value5) {
        value9 = 0u;
        do {
            store<U8>(value2, 0, U32(load<U8>(value1, 0)));
            ++value2;
            ++value1;
            ++value9;
            word0 = value9;
        } while (word0 != value5);
    }
    if ((((value7 ^ 4294967295u) + value4) - value10) < 7u) goto done1142;
    do {
        store<U8>(value2, 0, U32(load<U8>(value1, 0)));
        store<U8>(value2, 1, U32(load<U8>(value1, 1)));
        store<U8>(value2, 2, U32(load<U8>(value1, 2)));
        store<U8>(value2, 3, U32(load<U8>(value1, 3)));
        store<U8>(value2, 4, U32(load<U8>(value1, 4)));
        store<U8>(value2, 5, U32(load<U8>(value1, 5)));
        store<U8>(value2, 6, U32(load<U8>(value1, 6)));
        store<U8>(value2, 7, U32(load<U8>(value1, 7)));
        value2 = value2 + 8u;
        value1 = value1 + 8u;
        word0 = value1;
    } while (word0 != value4);
done1142:;
    store<U8>(value2, 0, 0u);
    textview{value11, 516}.release();
    store<U64>(value11, 516, load<U64>(scratch13, 8));
    store<U32>(value11, 524, load<U32>(scratch13, 16));
    value8 = reader.data();
    value10 = reader.length();
    if (reader.bitoffset()) {
        value2 = 0u;
        reader.setbitoffset(0u);
        value5 = reader.position();
        value1 = value5 + 1u;
        reader.seek(value1);
        value4 = value5 + 2u;
        word0 = value4;
        if (word0 > value10) goto done1147;
        reader.seek(value4);
        value1 = load<S8>((value1 + value8), 0u);
        value2 = value1 & 127u;
        if (S32(value1) >= 0) {
            value1 = value4;
            goto done1147;
        }
        if (value4 != value10) goto done1148;
        value1 = value4;
        goto done1147;
    }
    value2 = 0u;
    value1 = reader.position();
    value4 = value1 + 1u;
    word0 = value4;
    if (word0 > value10) goto done1147;
    reader.seek(value4);
    value5 = load<S8>((value1 + value8), 0u);
    value2 = value5 & 127u;
    if (S32(value5) >= 0) {
        value1 = value4;
        goto done1147;
    }
    if (value4 == value10) {
        value1 = value4;
        goto done1147;
    }
    value6 = 0u;
    value1 = value1 + 2u;
    if (value10 < value1) {
        value1 = value4;
    } else {
        value6 = reader.varpayload(value8, value4, value1);
    }
    value2 = reader.appendvarbyte(value2, value6, 7);
    if (!reader.morevarbytes(value6)) goto done1147;
    if (value1 == value10) goto done1147;
    value6 = 0u;
    value9 = value1 + 1u;
    if (value10 < value9) {
        value9 = value1;
    } else {
        value6 = reader.varpayload(value8, value1, value9);
    }
    value2 = reader.appendvarbyte(value2, value6, 14);
    if (!reader.morevarbytes(value6)) {
        value1 = value9;
        goto done1147;
    }
    if (value9 == value10) {
        value1 = value9;
        goto done1147;
    }
    value1 = 0u;
    value6 = value9 + 1u;
    if (value10 < value6) {
        value6 = value9;
    } else {
        value1 = reader.varpayload(value8, value9, value6);
    }
    value2 = reader.appendvarbyte(value2, value1, 21);
    if (!reader.morevarbytes(value1)) {
        value1 = value6;
        goto done1147;
    }
    if (value6 == value10) {
        value1 = value6;
        goto done1147;
    }
    value1 = value6 + 1u;
    word1 = value1;
    if (value10 < word1) {
        value1 = value6;
        goto done1147;
    }
    reader.seek(value1);
    value2 = (U32(load<U8>((value6 + value8), 0u)) << 28) | value2;
    goto done1147;
done1148:;
    value7 = 0u;
    value1 = value5 + 3u;
    if (value10 < value1) {
        value1 = value4;
    } else {
        value7 = reader.varpayload(value8, value4, value1);
    }
    value2 = reader.appendvarbyte(value2, value7, 7);
    if (!reader.morevarbytes(value7)) goto done1147;
    if (value1 == value10) goto done1147;
    value6 = 0u;
    value9 = value1 + 1u;
    if (value10 < value9) {
        value9 = value1;
    } else {
        value6 = reader.varpayload(value8, value1, value9);
    }
    value2 = reader.appendvarbyte(value2, value6, 14);
    if (!reader.morevarbytes(value6)) {
        value1 = value9;
        goto done1147;
    }
    if (value9 == value10) {
        value1 = value9;
        goto done1147;
    }
    value1 = 0u;
    value6 = value9 + 1u;
    if (value10 < value6) {
        value6 = value9;
    } else {
        value1 = reader.varpayload(value8, value9, value6);
    }
    value2 = reader.appendvarbyte(value2, value1, 21);
    if (!reader.morevarbytes(value1)) {
        value1 = value6;
        goto done1147;
    }
    if (value6 == value10) {
        value1 = value6;
        goto done1147;
    }
    value9 = 0u;
    value1 = value6 + 1u;
    word1 = value1;
    if (value10 < word1) {
        value1 = value6;
        goto done1174;
    }
    reader.seek(value1);
    value9 = U32(load<U8>((value6 + value8), 0u)) << 28;
done1174:;
    value2 = value2 | value9;
done1147:;
    store<U32>(value11, 528, value2);
    value40 = 0.0;
    value7 = value1 + 8u;
    word1 = value7;
    if (value10 < word1) {
        value7 = value1;
        goto done1176;
    }
    value39 = load<F64>((value1 + value8), 0u);
    reader.seek(value7);
    value40 = __builtin_fabs(value39);
    word3 = value40 >= __builtin_inf();
    word2 = value40 < 2.2250738585072014e-308;
    value40 = word2 ? 0.0 : (U32(value39 == value39) ? (word3 ? 0.0 : value39) : 0.0);
done1176:;
    store<F64>(value11, 536, value40);
    value8 = reader.data();
    value1 = value8 + value7;
    value4 = value1;
    if (value7 >= value10) goto done1178;
    value6 = value8 + value10;
    value2 = value7;
    do {
        value5 = value2 + 1u;
        if (!reader.readtextbyte(value8, value2)) goto done1178;
        ++value4;
        value2 = value5;
    } while (value2 != value10);
    value4 = value6;
done1178:;
    value6 = value4 - value1;
    word0 = value6;
    if (word0 >= 4294967280u) goto done517;
    value2 = value6 <= 10u ? reader.shorttext(scratch13, value6) : reader.longtext(scratch13, value6);
    if (value1 == value4) goto done1182;
    value5 = (value4 - (value7 + value8)) & 7u;
    if (value5) {
        value9 = 0u;
        do {
            store<U8>(value2, 0, U32(load<U8>(value1, 0)));
            ++value2;
            ++value1;
            ++value9;
            word0 = value9;
        } while (word0 != value5);
    }
    if ((((value7 ^ 4294967295u) + value4) - value8) < 7u) goto done1182;
    do {
        store<U8>(value2, 0, U32(load<U8>(value1, 0)));
        store<U8>(value2, 1, U32(load<U8>(value1, 1)));
        store<U8>(value2, 2, U32(load<U8>(value1, 2)));
        store<U8>(value2, 3, U32(load<U8>(value1, 3)));
        store<U8>(value2, 4, U32(load<U8>(value1, 4)));
        store<U8>(value2, 5, U32(load<U8>(value1, 5)));
        store<U8>(value2, 6, U32(load<U8>(value1, 6)));
        store<U8>(value2, 7, U32(load<U8>(value1, 7)));
        value2 = value2 + 8u;
        value1 = value1 + 8u;
        word0 = value1;
    } while (word0 != value4);
done1182:;
    store<U8>(value2, 0, 0u);
    textview{value11, 544}.release();
    store<U64>(value11, 544, load<U64>(scratch13, 8));
    store<U32>(value11, 552, load<U32>(scratch13, 16));
    store<F64>(value11, 560, reader.readdouble());
    value1 = U32(load<U8>(value12, 60));
branch1135:;
    if (!(value1 & 2u)) goto branch1190;
    value8 = reader.data();
    value11 = reader.length();
    word0 = load<U32>(value12, 0);
    value10 = load<U32>(word0, 1388);
    if (reader.bitoffset()) {
        value1 = 0u;
        reader.setbitoffset(0u);
        value7 = reader.position();
        value2 = value7 + 1u;
        reader.seek(value2);
        value4 = value7 + 2u;
        word0 = value4;
        if (word0 > value11) goto done1191;
        reader.seek(value4);
        value2 = load<S8>((value2 + value8), 0u);
        value1 = value2 & 127u;
        if (S32(value2) >= 0) {
            value2 = value4;
            goto done1191;
        }
        if (value4 != value11) goto done1192;
        value2 = value4;
        goto done1191;
    }
    value1 = 0u;
    value2 = reader.position();
    value4 = value2 + 1u;
    word0 = value4;
    if (word0 > value11) goto done1191;
    reader.seek(value4);
    value5 = load<S8>((value2 + value8), 0u);
    value1 = value5 & 127u;
    if (S32(value5) >= 0) {
        value2 = value4;
        goto done1191;
    }
    if (value4 == value11) {
        value2 = value4;
        goto done1191;
    }
    value6 = 0u;
    value2 = value2 + 2u;
    if (value11 < value2) {
        value2 = value4;
    } else {
        value6 = reader.varpayload(value8, value4, value2);
    }
    value1 = reader.appendvarbyte(value1, value6, 7);
    if (!reader.morevarbytes(value6)) goto done1191;
    if (value2 == value11) goto done1191;
    value6 = 0u;
    value9 = value2 + 1u;
    if (value11 < value9) {
        value9 = value2;
    } else {
        value6 = reader.varpayload(value8, value2, value9);
    }
    value1 = reader.appendvarbyte(value1, value6, 14);
    if (!reader.morevarbytes(value6)) {
        value2 = value9;
        goto done1191;
    }
    if (value9 == value11) {
        value2 = value9;
        goto done1191;
    }
    value2 = 0u;
    value6 = value9 + 1u;
    if (value11 < value6) {
        value6 = value9;
    } else {
        value2 = reader.varpayload(value8, value9, value6);
    }
    value1 = reader.appendvarbyte(value1, value2, 21);
    if (!reader.morevarbytes(value2)) {
        value2 = value6;
        goto done1191;
    }
    if (value6 == value11) {
        value2 = value6;
        goto done1191;
    }
    value2 = value6 + 1u;
    word1 = value2;
    if (value11 < word1) {
        value2 = value6;
        goto done1191;
    }
    reader.seek(value2);
    value1 = (U32(load<U8>((value6 + value8), 0u)) << 28) | value1;
    goto done1191;
done1192:;
    value5 = 0u;
    value2 = value7 + 3u;
    if (value11 < value2) {
        value2 = value4;
    } else {
        value5 = reader.varpayload(value8, value4, value2);
    }
    value1 = reader.appendvarbyte(value1, value5, 7);
    if (!reader.morevarbytes(value5)) goto done1191;
    if (value2 == value11) goto done1191;
    value6 = 0u;
    value9 = value2 + 1u;
    if (value11 < value9) {
        value9 = value2;
    } else {
        value6 = reader.varpayload(value8, value2, value9);
    }
    value1 = reader.appendvarbyte(value1, value6, 14);
    if (!reader.morevarbytes(value6)) {
        value2 = value9;
        goto done1191;
    }
    if (value9 == value11) {
        value2 = value9;
        goto done1191;
    }
    value2 = 0u;
    value6 = value9 + 1u;
    if (value11 < value6) {
        value6 = value9;
    } else {
        value2 = reader.varpayload(value8, value9, value6);
    }
    value1 = reader.appendvarbyte(value1, value2, 21);
    if (!reader.morevarbytes(value2)) {
        value2 = value6;
        goto done1191;
    }
    if (value6 == value11) {
        value2 = value6;
        goto done1191;
    }
    value9 = 0u;
    value2 = value6 + 1u;
    word1 = value2;
    if (value11 < word1) {
        value2 = value6;
        goto done1218;
    }
    reader.seek(value2);
    value9 = U32(load<U8>((value6 + value8), 0u)) << 28;
done1218:;
    value1 = value1 | value9;
done1191:;
    store<U32>(value10, 604, value1);
    value4 = 0u;
    value7 = value2 + 1u;
    word1 = value7;
    if (value11 < word1) {
        value1 = 0u;
        goto done1220;
    }
    value6 = reader.data();
    reader.seek(value7);
    value5 = load<S8>((value2 + value6), 0u);
    value1 = value5 & 127u;
    if (S32(value5) >= 0) {
        value2 = value7;
        goto done1220;
    }
    if (value7 == value11) {
        value2 = value7;
        goto done1220;
    }
    value5 = 0u;
    value2 = value2 + 2u;
    if (value11 < value2) {
        value2 = value7;
    } else {
        value5 = reader.varpayload(value6, value7, value2);
    }
    value1 = reader.appendvarbyte(value1, value5, 7);
    if (!reader.morevarbytes(value5)) goto done1220;
    if (value2 == value11) goto done1220;
    value5 = 0u;
    value9 = value2 + 1u;
    if (value11 < value9) {
        value9 = value2;
    } else {
        value5 = reader.varpayload(value6, value2, value9);
    }
    value1 = reader.appendvarbyte(value1, value5, 14);
    if (!reader.morevarbytes(value5)) {
        value2 = value9;
        goto done1220;
    }
    if (value9 == value11) {
        value2 = value9;
        goto done1220;
    }
    value2 = 0u;
    value5 = value9 + 1u;
    if (value11 < value5) {
        value5 = value9;
    } else {
        value2 = reader.varpayload(value6, value9, value5);
    }
    value1 = reader.appendvarbyte(value1, value2, 21);
    if (!reader.morevarbytes(value2)) {
        value2 = value5;
        goto done1220;
    }
    if (value5 == value11) {
        value2 = value5;
        goto done1220;
    }
    value9 = 0u;
    value2 = value5 + 1u;
    word1 = value2;
    if (value11 < word1) {
        value2 = value5;
        goto done1234;
    }
    reader.seek(value2);
    value9 = U32(load<U8>((value5 + value6), 0u)) << 28;
done1234:;
    value1 = value1 | value9;
done1220:;
    store<U32>(value10, 608, value1);
    value6 = value10 + 612u;
    do {
        value1 = 0u;
        value5 = value2 + 1u;
        word0 = value5;
        if (word0 > value11) goto done1237;
        value8 = reader.data();
        reader.seek(value5);
        value7 = load<S8>((value2 + value8), 0u);
        value1 = value7 & 127u;
        if (S32(value7) >= 0) {
            value2 = value5;
            goto done1237;
        }
        if (value5 == value11) {
            value2 = value5;
            goto done1237;
        }
        value7 = 0u;
        value2 = value2 + 2u;
        if (value11 < value2) {
            value2 = value5;
        } else {
            value7 = reader.varpayload(value8, value5, value2);
        }
        value1 = reader.appendvarbyte(value1, value7, 7);
        if (!reader.morevarbytes(value7)) goto done1237;
        if (value2 == value11) goto done1237;
        value7 = 0u;
        value9 = value2 + 1u;
        if (value11 < value9) {
            value9 = value2;
        } else {
            value7 = reader.varpayload(value8, value2, value9);
        }
        value1 = reader.appendvarbyte(value1, value7, 14);
        if (!reader.morevarbytes(value7)) {
            value2 = value9;
            goto done1237;
        }
        if (value9 == value11) {
            value2 = value9;
            goto done1237;
        }
        value2 = 0u;
        value7 = value9 + 1u;
        if (value11 < value7) {
            value7 = value9;
        } else {
            value2 = reader.varpayload(value8, value9, value7);
        }
        value1 = reader.appendvarbyte(value1, value2, 21);
        if (!reader.morevarbytes(value2)) {
            value2 = value7;
            goto done1237;
        }
        if (value7 == value11) {
            value2 = value7;
            goto done1237;
        }
        value9 = 0u;
        value2 = value7 + 1u;
        word1 = value2;
        if (value11 < word1) {
            value2 = value7;
            goto done1250;
        }
        reader.seek(value2);
        value9 = U32(load<U8>((value7 + value8), 0u));
    done1250:;
        value1 = (value9 << 28) | value1;
    done1237:;
        store<U32>((value6 + (value4 << 2)), 0u, value1);
        ++value4;
        word0 = value4;
    } while (word0 != 850u);
    word0 = value10;
    value1 = value2 + 1u;
    word2 = value1;
    if (value11 >= word2) {
        reader.seek(value1);
        word1 = reader.data() + value2;
        word1 = load<U8>(word1, 0);
        goto done1252;
    }
    word1 = 0u;
done1252:;
    store<U8>(word0, 7412, word1);
    value2 = reader.alignbyte();
    word0 = value10 + 7413u;
    value1 = value2 + 1u;
    word1 = reader.readbyte(value2);
    store<U8>(word0, 0, word1);
    word0 = load<U8>(value12, 60);
    goto done1190;
branch1190:;
    word0 = value1;
done1190:;
    if (word0 & 4u) {
        word0 = load<U32>(value12, 120);
        value8 = load<U32>(word0, 0);
        value1 = reader.alignbyte();
        word0 = scratch13;
        value6 = value1 + 4u;
        word1 = value6;
        if (word1 <= reader.length()) {
            value2 = value1 + 1u;
            reader.seek(value2);
            value9 = reader.data();
            value7 = U32(load<U8>((value9 + value1), 0u));
            value5 = value1 + 2u;
            reader.seek(value5);
            value4 = U32(load<U8>((value2 + value9), 0u));
            value2 = value1 + 3u;
            reader.seek(value2);
            value1 = U32(load<U8>((value5 + value9), 0u));
            reader.seek(value6);
            word1 = ((value7 | (value4 << 8)) | (value1 << 16)) | (U32(load<U8>((value2 + value9), 0u)) << 24);
            goto done1259;
        }
        word1 = 0u;
    done1259:;
        store<U32>(word0, 32, U32(__builtin_rotateleft32(word1, 15u)));
        value2 = scratch13 + 8u;
        bindreference(value2, value8, (scratch13 + 32u));
        value1 = load<U32>(value12, 140);
        value4 = value12 + 144u;
        value9 = load<U32>(value4, 0);
        value5 = value12 + 136u;
        word1 = value5;
        if (value2 != word1) {
            store<U32>(value1, 8, value9);
            store<U32>(load<U32>(value12, 144), 4u, value1);
            store<U32>(value12, 144, value5);
            value1 = load<U32>(scratch13, 12);
            store<U32>(value12, 136, load<U32>(scratch13, 8));
            if ((scratch13 + 8u) == value1) {
                store<U32>(value12, 140, value5);
                goto done1261;
            }
            store<U32>(value12, 140, value1);
            store<U32>(value12, 144, load<U32>(scratch13, 16));
            store<U32>(value1, 8, value5);
            value4 = load<U32>(scratch13, 16) + 4u;
        done1261:;
            store<U32>(value4, 0, value5);
            store<U32>(scratch13, 8, 0u);
            value1 = scratch13 + 8u;
            store<U32>(scratch13, 16, value1);
            store<U32>(scratch13, 12, value1);
            value9 = value1;
        }
        store<U32>(value1, 8, value9);
        store<U32>(load<U32>(scratch13, 16), 4u, value1);
        word0 = load<U32>(value12, 120);
        value8 = load<U32>(word0, 0);
        value1 = reader.alignbyte();
        word0 = scratch13;
        value6 = value1 + 4u;
        word1 = value6;
        if (word1 <= reader.length()) {
            value2 = value1 + 1u;
            reader.seek(value2);
            value9 = reader.data();
            value7 = U32(load<U8>((value9 + value1), 0u));
            value5 = value1 + 2u;
            reader.seek(value5);
            value4 = U32(load<U8>((value2 + value9), 0u));
            value2 = value1 + 3u;
            reader.seek(value2);
            value1 = U32(load<U8>((value5 + value9), 0u));
            reader.seek(value6);
            word1 = ((value7 | (value4 << 8)) | (value1 << 16)) | (U32(load<U8>((value2 + value9), 0u)) << 24);
            goto done1265;
        }
        word1 = 0u;
    done1265:;
        store<U32>(word0, 32, U32(__builtin_rotateleft32(word1, 15u)));
        value2 = scratch13 + 8u;
        bindreference(value2, value8, (scratch13 + 32u));
        value1 = load<U32>(value12, 152);
        value4 = value12 + 156u;
        value9 = load<U32>(value4, 0);
        value5 = value12 + 148u;
        word1 = value5;
        if (value2 != word1) {
            store<U32>(value1, 8, value9);
            store<U32>(load<U32>(value12, 156), 4u, value1);
            store<U32>(value12, 156, value5);
            value1 = load<U32>(scratch13, 12);
            store<U32>(value12, 148, load<U32>(scratch13, 8));
            if ((scratch13 + 8u) == value1) {
                store<U32>(value12, 152, value5);
                goto done1267;
            }
            store<U32>(value12, 152, value1);
            store<U32>(value12, 156, load<U32>(scratch13, 16));
            store<U32>(value1, 8, value5);
            value4 = load<U32>(scratch13, 16) + 4u;
        done1267:;
            store<U32>(value4, 0, value5);
            store<U32>(scratch13, 8, 0u);
            value1 = scratch13 + 8u;
            store<U32>(scratch13, 16, value1);
            store<U32>(scratch13, 12, value1);
            value9 = value1;
        }
        store<U32>(value1, 8, value9);
        store<U32>(load<U32>(scratch13, 16), 4u, value1);
    }
    value10 = load<U32>(value12, 108);
    if (value10) {
        word0 = load<U32>(value10, 0);
        value6 = load<U32>(word0, 0);
        value2 = reader.alignbyte();
        value7 = value2 + 4u;
        store<U32>(scratch13, 32, reader.readhandleat(value2));
        value1 = scratch13 + 8u;
        bindreference(value1, value6, (scratch13 + 32u));
        value2 = load<U32>(value10, 16);
        value9 = value10 + 20u;
        value8 = load<U32>(value9, 0);
        value4 = value10 + 12u;
        word1 = value4;
        if (value1 != word1) {
            store<U32>(value2, 8, value8);
            store<U32>(load<U32>(value10, 20), 4u, value2);
            store<U32>(value10, 20, value4);
            value1 = load<U32>(scratch13, 12);
            store<U32>(value10, 12, load<U32>(scratch13, 8));
            if ((scratch13 + 8u) == value1) {
                store<U32>(value10, 16, value4);
                goto done1274;
            }
            store<U32>(value10, 16, value1);
            store<U32>(value10, 20, load<U32>(scratch13, 16));
            store<U32>(value1, 8, value4);
            value9 = load<U32>(scratch13, 16) + 4u;
        done1274:;
            store<U32>(value9, 0, value4);
            store<U32>(scratch13, 8, 0u);
            value2 = scratch13 + 8u;
            store<U32>(scratch13, 16, value2);
            store<U32>(scratch13, 12, value2);
            value8 = value2;
        }
        store<U32>(value2, 8, value8);
        store<U32>(load<U32>(scratch13, 16), 4u, value2);
    }
    value1 = load<U8>(value12, 60);
    word0 = value1;
    if (!(word0 & 16u)) goto branch1276;
    value8 = reader.data();
    value10 = reader.length();
    word0 = load<U32>(value12, 0);
    value15 = load<U32>(word0, 1388);
    if (reader.bitoffset()) {
        value4 = 0u;
        reader.setbitoffset(0u);
        value5 = reader.position();
        value2 = value5 + 1u;
        reader.seek(value2);
        value1 = value5 + 2u;
        word0 = value1;
        if (word0 > value10) goto done1277;
        reader.seek(value1);
        value2 = load<S8>((value2 + value8), 0u);
        value4 = value2 & 127u;
        if (S32(value2) >= 0) {
            value2 = value1;
            goto done1277;
        }
        if (value1 != value10) goto done1278;
        value2 = value1;
        goto done1277;
    }
    value4 = 0u;
    value2 = reader.position();
    value1 = value2 + 1u;
    word0 = value1;
    if (word0 > value10) goto done1277;
    reader.seek(value1);
    value5 = load<S8>((value2 + value8), 0u);
    value4 = value5 & 127u;
    if (S32(value5) >= 0) {
        value2 = value1;
        goto done1277;
    }
    if (value1 == value10) {
        value2 = value1;
        goto done1277;
    }
    value5 = 0u;
    value2 = value2 + 2u;
    if (value10 < value2) {
        value2 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value2);
    }
    value4 = reader.appendvarbyte(value4, value5, 7);
    if (!reader.morevarbytes(value5)) goto done1277;
    if (value2 == value10) goto done1277;
    value5 = 0u;
    value6 = value2 + 1u;
    if (value10 < value6) {
        value6 = value2;
    } else {
        value5 = reader.varpayload(value8, value2, value6);
    }
    value4 = reader.appendvarbyte(value4, value5, 14);
    if (!reader.morevarbytes(value5)) {
        value2 = value6;
        goto done1277;
    }
    if (value6 == value10) {
        value2 = value6;
        goto done1277;
    }
    value2 = 0u;
    value5 = value6 + 1u;
    if (value10 < value5) {
        value5 = value6;
    } else {
        value2 = reader.varpayload(value8, value6, value5);
    }
    value4 = reader.appendvarbyte(value4, value2, 21);
    if (!reader.morevarbytes(value2)) {
        value2 = value5;
        goto done1277;
    }
    if (value5 == value10) {
        value2 = value5;
        goto done1277;
    }
    value6 = 0u;
    value2 = value5 + 1u;
    word1 = value2;
    if (value10 < word1) {
        value2 = value5;
        goto done1293;
    }
    reader.seek(value2);
    value6 = U32(load<U8>((value5 + value8), 0u));
done1293:;
    value4 = (value6 << 28) | value4;
    goto done1277;
done1278:;
    value7 = 0u;
    value2 = value5 + 3u;
    if (value10 < value2) {
        value2 = value1;
    } else {
        value7 = reader.varpayload(value8, value1, value2);
    }
    value4 = reader.appendvarbyte(value4, value7, 7);
    if (!reader.morevarbytes(value7)) goto done1277;
    if (value2 == value10) goto done1277;
    value5 = 0u;
    value6 = value2 + 1u;
    if (value10 < value6) {
        value6 = value2;
    } else {
        value5 = reader.varpayload(value8, value2, value6);
    }
    value4 = reader.appendvarbyte(value4, value5, 14);
    if (!reader.morevarbytes(value5)) {
        value2 = value6;
        goto done1277;
    }
    if (value6 == value10) {
        value2 = value6;
        goto done1277;
    }
    value2 = 0u;
    value5 = value6 + 1u;
    if (value10 < value5) {
        value5 = value6;
    } else {
        value2 = reader.varpayload(value8, value6, value5);
    }
    value4 = reader.appendvarbyte(value4, value2, 21);
    if (!reader.morevarbytes(value2)) {
        value2 = value5;
        goto done1277;
    }
    if (value5 == value10) {
        value2 = value5;
        goto done1277;
    }
    value6 = 0u;
    value2 = value5 + 1u;
    word1 = value2;
    if (value10 < word1) {
        value2 = value5;
        goto done1305;
    }
    reader.seek(value2);
    value6 = U32(load<U8>((value5 + value8), 0u));
done1305:;
    value4 = (value6 << 28) | value4;
done1277:;
    store<U32>(value15, 7452, value4);
    value4 = 0u;
    value1 = value2 + 1u;
    word0 = value1;
    if (word0 > value10) goto done1307;
    value7 = reader.data();
    reader.seek(value1);
    value5 = load<S8>((value2 + value7), 0u);
    value4 = value5 & 127u;
    if (S32(value5) >= 0) goto done1307;
    if (value1 == value10) goto done1307;
    value5 = 0u;
    value2 = value2 + 2u;
    if (value10 < value2) {
        value2 = value1;
    } else {
        value5 = reader.varpayload(value7, value1, value2);
    }
    value4 = reader.appendvarbyte(value4, value5, 7);
    if (!reader.morevarbytes(value5)) goto done1307;
    if (value2 == value10) goto done1307;
    value5 = 0u;
    value9 = value2 + 1u;
    if (value10 < value9) {
        value9 = value2;
    } else {
        value5 = reader.varpayload(value7, value2, value9);
    }
    value4 = reader.appendvarbyte(value4, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1307;
    if (value9 == value10) goto done1307;
    value2 = 0u;
    value5 = value9 + 1u;
    if (value10 < value5) {
        value5 = value9;
    } else {
        value2 = reader.varpayload(value7, value9, value5);
    }
    value4 = reader.appendvarbyte(value4, value2, 21);
    if (!reader.morevarbytes(value2)) goto done1307;
    if (value5 == value10) goto done1307;
    value1 = value5 + 1u;
    word1 = value1;
    if (value10 >= word1) {
        reader.seek(value1);
        word0 = load<U8>((value5 + value7), 0u);
        goto done1314;
    }
    word0 = 0u;
done1314:;
    value4 = (word0 << 28) | value4;
done1307:;
    store<U32>(value15, 7456, value4);
    value8 = value15 + 7460u;
    value10 = 0u;
    do {
        value7 = reader.alignbyte();
        value11 = reader.data();
        value1 = value11 + value7;
        value4 = value1;
        value9 = reader.length();
        if (value7 >= value9) goto done1318;
        value6 = value9 + value11;
        value2 = value7;
        do {
            value5 = value2 + 1u;
            if (!reader.readtextbyte(value11, value2)) goto done1318;
            ++value4;
            value2 = value5;
        } while (value2 != value9);
        value4 = value6;
    done1318:;
        value9 = value4 - value1;
        word0 = value9;
        if (word0 >= 4294967280u) goto done517;
        value6 = value10 * 12u;
        value2 = value9 <= 10u ? reader.shorttext(scratch13, value9) : reader.longtext(scratch13, value9);
        value6 = value6 + value8;
        if (value1 == value4) goto done1322;
        value9 = 0u;
        value5 = (value4 - (value7 + value11)) & 7u;
        if (value5) {
            do {
                store<U8>(value2, 0, U32(load<U8>(value1, 0)));
                ++value2;
                ++value1;
                ++value9;
                word0 = value9;
            } while (word0 != value5);
        }
        if ((((value7 ^ 4294967295u) + value4) - value11) < 7u) goto done1322;
        do {
            store<U8>(value2, 0, U32(load<U8>(value1, 0)));
            store<U8>(value2, 1, U32(load<U8>(value1, 1)));
            store<U8>(value2, 2, U32(load<U8>(value1, 2)));
            store<U8>(value2, 3, U32(load<U8>(value1, 3)));
            store<U8>(value2, 4, U32(load<U8>(value1, 4)));
            store<U8>(value2, 5, U32(load<U8>(value1, 5)));
            store<U8>(value2, 6, U32(load<U8>(value1, 6)));
            store<U8>(value2, 7, U32(load<U8>(value1, 7)));
            value2 = value2 + 8u;
            value1 = value1 + 8u;
            word0 = value1;
        } while (word0 != value4);
    done1322:;
        store<U8>(value2, 0, 0u);
        textview{value6}.release();
        store<U64>(value6, 0, load<U64>(scratch13, 8));
        store<U32>(value6, 8, load<U32>(scratch13, 16));
        ++value10;
        word0 = value10;
    } while (word0 != 220u);
    value1 = reader.alignbyte();
    word0 = value15;
    value4 = value1 + 4u;
    word1 = value4;
    value11 = reader.length();
    word2 = value11;
    if (word1 > word2) {
        value4 = value1;
        real1 = 0.0f;
        goto done1329;
    }
    word1 = reader.data() + value1;
    value31 = load<F32>(word1, 0);
    reader.seek(value4);
    value32 = __builtin_fabsf(value31);
    word4 = value32 >= __builtin_inff();
    word3 = value32 < 1.1754944e-38f;
    real1 = word3 ? 0.0f : (U32(value31 == value31) ? (word4 ? 0.0f : value31) : 0.0f);
done1329:;
    store<F32>(word0, 10980, real1);
    value6 = value15 + 10984u;
    value8 = reader.data();
    value9 = 0u;
    value5 = 0u;
    value2 = 0u;
repeat1335:;
    value10 = value6 + (value2 << 3);
    value1 = value4 + 1u;
    word0 = value1;
    if (word0 > value11) goto done1339;
    value7 = U32(load<U8>((value4 + value8), 0u));
    value9 = value5 + 1u;
    reader.setbitoffset(value9);
    value5 = value7 & (1u << (value5 & 31));
    if (value9 == 8u) {
        reader.seek(value1);
        value9 = 0u;
        reader.setbitoffset(0u);
        if (!(value5 & 255u)) {
            value5 = 0u;
            value4 = value1;
            goto done1339;
        }
        store<U8>(value10, 4, 1u);
        store<U32>(value10, 0, 0u);
        goto done1337;
    }
    if (!((value5 & 255u))) {
        value5 = value9;
    done1339:;
        if (load<U8>(value10, 4)) {
            store<U8>(value10, 4, 0u);
        }
        ++value2;
        word0 = value2;
        if (word0 != 220u) goto repeat1335;
        value7 = reader.data();
        word0 = value7;
        if (!value9) goto done1334;
        value1 = 0u;
        reader.setbitoffset(0u);
        value5 = value4 + 1u;
        reader.seek(value5);
        value2 = value4 + 2u;
        word0 = value2;
        if (word0 > value11) goto done1331;
        reader.seek(value2);
        value5 = load<S8>((value5 + value7), 0u);
        value1 = value5 & 127u;
        if (S32(value5) >= 0) goto done1331;
        if (value2 == value11) goto done1331;
        value6 = 0u;
        value4 = value4 + 3u;
        word0 = value4;
        if (word0 <= value11) goto done1333;
        value4 = value2;
        goto done1332;
    }
    store<U8>(value10, 4, 1u);
    store<U32>(value10, 0, 0u);
    if (value9) {
        reader.seek(value1);
        reader.setbitoffset(0u);
    done1337:;
        value4 = value1;
    }
    value32 = 0.0f;
    value1 = value4 + 4u;
    word1 = value1;
    if (value11 >= word1) {
        value31 = load<F32>((value4 + value8), 0u);
        reader.seek(value1);
        value32 = __builtin_fabsf(value31);
        word3 = value32 >= __builtin_inff();
        word2 = value32 < 1.1754944e-38f;
        value32 = word2 ? 0.0f : (U32(value31 == value31) ? (word3 ? 0.0f : value31) : 0.0f);
        value4 = value1;
    }
    store<F32>(value10, 0, value32);
    value9 = 0u;
    value5 = 0u;
    ++value2;
    word0 = value2;
    if (word0 != 220u) goto repeat1335;
    word0 = reader.data();
done1334:;
    value7 = word0;
    value1 = 0u;
    value2 = value4 + 1u;
    word0 = value2;
    if (word0 > value11) goto done1331;
    reader.seek(value2);
    value5 = load<S8>((value4 + value7), 0u);
    value1 = value5 & 127u;
    if (S32(value5) >= 0) goto done1331;
    if (value2 == value11) goto done1331;
    value6 = 0u;
    value4 = value4 + 2u;
    if (value11 < value4) {
        value4 = value2;
    } else {
        value6 = reader.varpayload(value7, value2, value4);
    }
    value1 = reader.appendvarbyte(value1, value6, 7);
    if (!reader.morevarbytes(value6)) goto done1331;
    if (value4 == value11) goto done1331;
    value6 = 0u;
    value9 = value4 + 1u;
    if (value11 < value9) {
        value9 = value4;
    } else {
        value6 = reader.varpayload(value7, value4, value9);
    }
    value1 = reader.appendvarbyte(value1, value6, 14);
    if (!reader.morevarbytes(value6)) goto done1331;
    if (value9 == value11) goto done1331;
    value4 = 0u;
    value6 = value9 + 1u;
    if (value11 < value6) {
        value6 = value9;
    } else {
        value4 = reader.varpayload(value7, value9, value6);
    }
    value1 = reader.appendvarbyte(value1, value4, 21);
    if (!reader.morevarbytes(value4)) goto done1331;
    if (value6 == value11) goto done1331;
    word0 = value1;
    value2 = value6 + 1u;
    word2 = value2;
    if (value11 >= word2) {
        reader.seek(value2);
        word1 = load<U8>((value6 + value7), 0u);
        goto done1350;
    }
    word1 = 0u;
done1350:;
    value1 = word0 | (word1 << 28);
    goto done1331;
done1333:;
    reader.seek(value4);
    value6 = U32(load<U8>((value2 + value7), 0u));
done1332:;
    value1 = ((value6 & 127u) << 7) | value1;
    if (S32(S8(value6)) >= 0) goto done1331;
    if (value4 == value11) goto done1331;
    value6 = 0u;
    value9 = value4 + 1u;
    if (value11 < value9) {
        value9 = value4;
    } else {
        value6 = reader.varpayload(value7, value4, value9);
    }
    value1 = reader.appendvarbyte(value1, value6, 14);
    if (!reader.morevarbytes(value6)) goto done1331;
    if (value9 == value11) goto done1331;
    value4 = 0u;
    value6 = value9 + 1u;
    if (value11 < value6) {
        value6 = value9;
    } else {
        value4 = reader.varpayload(value7, value9, value6);
    }
    value1 = reader.appendvarbyte(value1, value4, 21);
    if (!reader.morevarbytes(value4)) goto done1331;
    if (value6 == value11) goto done1331;
    word0 = value1;
    value2 = value6 + 1u;
    word2 = value2;
    if (value11 >= word2) {
        reader.seek(value2);
        word1 = load<U8>((value6 + value7), 0u);
        goto done1355;
    }
    word1 = 0u;
done1355:;
    value1 = word0 | (word1 << 28);
done1331:;
    store<U32>(value15, 13624, value1);
    value8 = value15 + 13628u;
    value10 = 0u;
    do {
        value7 = reader.alignbyte();
        value11 = reader.data();
        value1 = value11 + value7;
        value4 = value1;
        value9 = reader.length();
        if (value7 >= value9) goto done1359;
        value6 = value9 + value11;
        value2 = value7;
        do {
            value5 = value2 + 1u;
            if (!reader.readtextbyte(value11, value2)) goto done1359;
            ++value4;
            value2 = value5;
        } while (value2 != value9);
        value4 = value6;
    done1359:;
        value9 = value4 - value1;
        word0 = value9;
        if (word0 >= 4294967280u) goto done517;
        value6 = value10 * 12u;
        value2 = value9 <= 10u ? reader.shorttext(scratch13, value9) : reader.longtext(scratch13, value9);
        value6 = value6 + value8;
        if (value1 == value4) goto done1363;
        value9 = 0u;
        value5 = (value4 - (value7 + value11)) & 7u;
        if (value5) {
            do {
                store<U8>(value2, 0, U32(load<U8>(value1, 0)));
                ++value2;
                ++value1;
                ++value9;
                word0 = value9;
            } while (word0 != value5);
        }
        if ((((value7 ^ 4294967295u) + value4) - value11) < 7u) goto done1363;
        do {
            store<U8>(value2, 0, U32(load<U8>(value1, 0)));
            store<U8>(value2, 1, U32(load<U8>(value1, 1)));
            store<U8>(value2, 2, U32(load<U8>(value1, 2)));
            store<U8>(value2, 3, U32(load<U8>(value1, 3)));
            store<U8>(value2, 4, U32(load<U8>(value1, 4)));
            store<U8>(value2, 5, U32(load<U8>(value1, 5)));
            store<U8>(value2, 6, U32(load<U8>(value1, 6)));
            store<U8>(value2, 7, U32(load<U8>(value1, 7)));
            value2 = value2 + 8u;
            value1 = value1 + 8u;
            word0 = value1;
        } while (word0 != value4);
    done1363:;
        store<U8>(value2, 0, 0u);
        textview{value6}.release();
        store<U64>(value6, 0, load<U64>(scratch13, 8));
        store<U32>(value6, 8, load<U32>(scratch13, 16));
        ++value10;
        word0 = value10;
    } while (word0 != 220u);
    value11 = value15 + 17148u;
    value6 = reader.position();
    value10 = reader.data();
    value16 = reader.length();
    value1 = 0u;
    do {
        value8 = value1 + value11;
        value2 = value6 + 1u;
        word1 = value2;
        if (value16 < word1) {
            value9 = 0u;
            goto done1369;
        }
        value7 = U32(load<U8>((value6 + value10), 0u));
        value5 = reader.bitoffset();
        value4 = value5 + 1u;
        reader.setbitoffset(value4);
        value9 = (value7 >> (value5 & 31)) & 1u;
        if (value4 != 8u) goto done1369;
        reader.seek(value2);
        reader.setbitoffset(0u);
        value6 = value2;
    done1369:;
        store<U8>(value8, 0, value9);
        ++value1;
        word0 = value1;
    } while (word0 != 220u);
    value8 = reader.data();
    if (reader.bitoffset()) {
        value4 = 0u;
        reader.setbitoffset(0u);
        value1 = value6 + 1u;
        reader.seek(value1);
        value2 = value6 + 2u;
        word0 = value2;
        if (word0 > value16) goto done1371;
        reader.seek(value2);
        value1 = load<S8>((value1 + value8), 0u);
        value4 = value1 & 127u;
        if (S32(value1) >= 0) {
            value1 = value2;
            goto done1371;
        }
        if (value2 != value16) goto done1372;
        value1 = value2;
        goto done1371;
    }
    value4 = 0u;
    value1 = value6 + 1u;
    word1 = value1;
    if (value16 < word1) {
        value1 = value6;
        goto done1371;
    }
    reader.seek(value1);
    value2 = load<S8>((value6 + value8), 0u);
    value4 = value2 & 127u;
    if (S32(value2) >= 0) goto done1371;
    if (value1 == value16) goto done1371;
    value5 = 0u;
    value6 = value6 + 2u;
    if (value16 < value6) {
        value6 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value6);
    }
    value4 = reader.appendvarbyte(value4, value5, 7);
    if (!reader.morevarbytes(value5)) {
        value1 = value6;
        goto done1371;
    }
    if (value6 == value16) {
        value1 = value6;
        goto done1371;
    }
    value5 = 0u;
    value1 = value6 + 1u;
    if (value16 < value1) {
        value1 = value6;
    } else {
        value5 = reader.varpayload(value8, value6, value1);
    }
    value4 = reader.appendvarbyte(value4, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1371;
    if (value1 == value16) goto done1371;
    value5 = 0u;
    value6 = value1 + 1u;
    if (value16 < value6) {
        value6 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value6);
    }
    value4 = reader.appendvarbyte(value4, value5, 21);
    if (!reader.morevarbytes(value5)) {
        value1 = value6;
        goto done1371;
    }
    if (value6 == value16) {
        value1 = value6;
        goto done1371;
    }
    value5 = 0u;
    value1 = value6 + 1u;
    word1 = value1;
    if (value16 < word1) {
        value1 = value6;
        goto done1386;
    }
    reader.seek(value1);
    value5 = U32(load<U8>((value6 + value8), 0u));
done1386:;
    value4 = (value5 << 28) | value4;
    goto done1371;
done1372:;
    value7 = 0u;
    value1 = value6 + 3u;
    if (value16 < value1) {
        value1 = value2;
    } else {
        value7 = reader.varpayload(value8, value2, value1);
    }
    value4 = reader.appendvarbyte(value4, value7, 7);
    if (!reader.morevarbytes(value7)) goto done1371;
    if (value1 == value16) goto done1371;
    value5 = 0u;
    value6 = value1 + 1u;
    if (value16 < value6) {
        value6 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value6);
    }
    value4 = reader.appendvarbyte(value4, value5, 14);
    if (!reader.morevarbytes(value5)) {
        value1 = value6;
        goto done1371;
    }
    if (value6 == value16) {
        value1 = value6;
        goto done1371;
    }
    value1 = 0u;
    value5 = value6 + 1u;
    if (value16 < value5) {
        value5 = value6;
    } else {
        value1 = reader.varpayload(value8, value6, value5);
    }
    value4 = reader.appendvarbyte(value4, value1, 21);
    if (!reader.morevarbytes(value1)) {
        value1 = value5;
        goto done1371;
    }
    if (value5 == value16) {
        value1 = value5;
        goto done1371;
    }
    value6 = 0u;
    value1 = value5 + 1u;
    word1 = value1;
    if (value16 < word1) {
        value1 = value5;
        goto done1398;
    }
    reader.seek(value1);
    value6 = U32(load<U8>((value5 + value8), 0u));
done1398:;
    value4 = (value6 << 28) | value4;
done1371:;
    store<U32>(value15, 18248, value4);
    word0 = value15;
    value4 = value1 + 8u;
    word2 = value4;
    if (value16 < word2) {
        value4 = value1;
        decimal1 = 0.0;
        goto done1400;
    }
    value39 = load<F64>((value1 + value8), 0u);
    reader.seek(value4);
    value40 = __builtin_fabs(value39);
    word4 = value40 >= __builtin_inf();
    word3 = value40 < 2.2250738585072014e-308;
    decimal1 = word3 ? 0.0 : (U32(value39 == value39) ? (word4 ? 0.0 : value39) : 0.0);
done1400:;
    store<F64>(word0, 18256, decimal1);
    value7 = value15 + 18264u;
    value5 = reader.data();
    value1 = 0u;
    do {
        value40 = 0.0;
        value2 = value4 + 8u;
        word1 = value2;
        if (value16 >= word1) {
            value39 = load<F64>((value4 + value5), 0u);
            reader.seek(value2);
            value40 = __builtin_fabs(value39);
            word3 = value40 >= __builtin_inf();
            word2 = value40 < 2.2250738585072014e-308;
            value40 = word2 ? 0.0 : (U32(value39 == value39) ? (word3 ? 0.0 : value39) : 0.0);
            value4 = value2;
        }
        store<F64>((value7 + (value1 << 3)), 0u, value40);
        ++value1;
        word0 = value1;
    } while (word0 != 220u);
    value1 = 0u;
    value2 = value4 + 1u;
    word1 = value2;
    if (value16 < word1) {
        value9 = 0u;
        goto done1404;
    }
    value8 = reader.data();
    reader.seek(value2);
    value5 = load<S8>((value4 + value8), 0u);
    value9 = value5 & 127u;
    if (S32(value5) >= 0) {
        value4 = value2;
        goto done1404;
    }
    if (value2 == value16) {
        value4 = value2;
        goto done1404;
    }
    value7 = 0u;
    value4 = value4 + 2u;
    if (value16 < value4) {
        value4 = value2;
    } else {
        value7 = reader.varpayload(value8, value2, value4);
    }
    value9 = reader.appendvarbyte(value9, value7, 7);
    if (!reader.morevarbytes(value7)) goto done1404;
    if (value4 == value16) goto done1404;
    value7 = 0u;
    value6 = value4 + 1u;
    if (value16 < value6) {
        value6 = value4;
    } else {
        value7 = reader.varpayload(value8, value4, value6);
    }
    value9 = reader.appendvarbyte(value9, value7, 14);
    if (!reader.morevarbytes(value7)) {
        value4 = value6;
        goto done1404;
    }
    if (value6 == value16) {
        value4 = value6;
        goto done1404;
    }
    value4 = 0u;
    value7 = value6 + 1u;
    if (value16 < value7) {
        value7 = value6;
    } else {
        value4 = reader.varpayload(value8, value6, value7);
    }
    value9 = reader.appendvarbyte(value9, value4, 21);
    if (!reader.morevarbytes(value4)) {
        value4 = value7;
        goto done1404;
    }
    if (value7 == value16) {
        value4 = value7;
        goto done1404;
    }
    value6 = 0u;
    value4 = value7 + 1u;
    word1 = value4;
    if (value16 < word1) {
        value4 = value7;
        goto done1418;
    }
    reader.seek(value4);
    value6 = U32(load<U8>((value7 + value8), 0u)) << 28;
done1418:;
    value9 = value6 | value9;
done1404:;
    store<U32>(value15, 20904, value9);
    value2 = value4 + 1u;
    word0 = value2;
    if (word0 > value16) goto done1420;
    value7 = reader.data();
    reader.seek(value2);
    value5 = load<S8>((value4 + value7), 0u);
    value1 = value5 & 127u;
    if (S32(value5) >= 0) goto done1420;
    if (value2 == value16) goto done1420;
    value5 = 0u;
    value4 = value4 + 2u;
    if (value16 < value4) {
        value4 = value2;
    } else {
        value5 = reader.varpayload(value7, value2, value4);
    }
    value1 = reader.appendvarbyte(value1, value5, 7);
    if (!reader.morevarbytes(value5)) goto done1420;
    if (value4 == value16) goto done1420;
    value5 = 0u;
    value9 = value4 + 1u;
    if (value16 < value9) {
        value9 = value4;
    } else {
        value5 = reader.varpayload(value7, value4, value9);
    }
    value1 = reader.appendvarbyte(value1, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1420;
    if (value9 == value16) goto done1420;
    value4 = 0u;
    value5 = value9 + 1u;
    if (value16 < value5) {
        value5 = value9;
    } else {
        value4 = reader.varpayload(value7, value9, value5);
    }
    value1 = reader.appendvarbyte(value1, value4, 21);
    if (!reader.morevarbytes(value4)) goto done1420;
    if (value5 == value16) goto done1420;
    value2 = value5 + 1u;
    word1 = value2;
    if (value16 >= word1) {
        reader.seek(value2);
        word0 = U32(load<U8>((value5 + value7), 0u)) << 28;
        goto done1427;
    }
    word0 = 0u;
done1427:;
    value1 = word0 | value1;
done1420:;
    store<U32>((value15 + 20908u), 0u, value1);
    word0 = load<U8>(value12, 60);
    goto done1276;
branch1276:;
    word0 = value1;
done1276:;
    if (!(word0 & 32u)) goto done515;
    word0 = load<U32>(value12, 0);
    value4 = load<U32>(word0, 1388);
    value2 = value4 + 20980u;
    value1 = 0u;
    do {
        browserhooks971(frame, (value2 + (value1 << 4)));
        ++value1;
        word0 = value1;
    } while (word0 != 119u);
    value7 = value4 + 23360u;
    value9 = reader.length();
    if (reader.bitoffset()) {
        value2 = 0u;
        value6 = 0u;
        do {
            value5 = value7 + (value6 << 3);
            value8 = reader.data();
            if (!(value2 & 1u)) {
                reader.setbitoffset(0u);
                value2 = reader.position();
                value1 = value2 + 1u;
                reader.seek(value1);
                value34 = 0ull;
                value4 = value2 + 2u;
                word0 = value4;
                if (word0 > value9) goto done1430;
                reader.seek(value4);
                value1 = load<S8>((value1 + value8), 0u);
                value34 = U64((value1 & 127u));
                if (S32(value1) >= 0) goto done1430;
                value35 = 7ull;
                if (value4 == value9) goto done1430;
                do {
                    value2 = 0u;
                    value1 = value4 + 1u;
                    word1 = value1;
                    if (value9 >= word1) {
                        reader.seek(value1);
                        value2 = U32(load<U8>((value4 + value8), 0u));
                        value4 = value1;
                    }
                    value34 = ((U64(value2) & 127ull) << (value35 & 63)) | value34;
                    if (S32(S8(value2)) >= 0) goto done1430;
                    if (value35 > 56ull) goto done1430;
                    value35 = value35 + 7ull;
                } while (value4 != value9);
                goto done1430;
            }
            value4 = reader.position();
            value35 = 0ull;
            value34 = 0ull;
            do {
                value2 = 0u;
                value1 = value4 + 1u;
                word1 = value1;
                if (value9 >= word1) {
                    reader.seek(value1);
                    value2 = U32(load<U8>((value4 + value8), 0u));
                    value4 = value1;
                }
                value34 = ((U64(value2) & 127ull) << (value35 & 63)) | value34;
                if (S32(S8(value2)) >= 0) goto done1430;
                if (value35 > 56ull) goto done1430;
                value35 = value35 + 7ull;
            } while (value4 != value9);
        done1430:;
            store<U64>(value5, 0, value34);
            value2 = 1u;
            ++value6;
            word0 = value6;
        } while (word0 != 119u);
        goto done515;
    done517:;
        abortapp();
        __builtin_trap();
    }
    value4 = reader.position();
    value6 = 0u;
    do {
        value5 = reader.data();
        value35 = 0ull;
        value34 = 0ull;
        do {
            value2 = 0u;
            value1 = value4 + 1u;
            word1 = value1;
            if (value9 >= word1) {
                reader.seek(value1);
                value2 = U32(load<U8>((value4 + value5), 0u));
                value4 = value1;
            }
            value34 = ((U64(value2) & 127ull) << (value35 & 63)) | value34;
            if (S32(S8(value2)) >= 0) goto done1439;
            if (value35 > 56ull) goto done1439;
            value35 = value35 + 7ull;
        } while (value4 != value9);
    done1439:;
        store<U64>((value7 + (value6 << 3)), 0u, value34);
        ++value6;
        word0 = value6;
    } while (word0 != 119u);
done515:;
    clientmem::popframe(scratch13, 48);
    goto done133;
branch133:;
    value10 = value1;
    value21 = 0u;
    scratch14 = clientmem::pushframe(48);
    entities::installsnapshotcomponents(value10, frame, value11);
    value16 = scratch14 + 16u;
    value15 = value10 + 120u;
    scratch13 = value10 + 156u;
    value22 = value10 + 148u;
    value18 = value10 + 144u;
    value23 = value10 + 136u;
repeat1442:;
    value8 = reader.data();
    value2 = reader.length();
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value6 = 1u;
        value5 = reader.position();
        value4 = value5 + 1u;
        reader.seek(value4);
        value1 = value5 + 2u;
        word1 = value1;
        if (value2 < word1) {
            value1 = value4;
            goto done1465;
        }
        reader.seek(value1);
        value4 = load<S8>((value4 + value8), 0u);
        value6 = value4 & 127u;
        if (S32(value4) >= 0) goto done1466;
        if (value1 == value2) goto done1466;
        value4 = 0u;
        value7 = value5 + 3u;
        word0 = value7;
        if (word0 <= value2) goto done1468;
        value7 = value1;
        goto done1467;
    }
    value6 = 1u;
    value5 = reader.position();
    value1 = value5 + 1u;
    word1 = value1;
    if (value2 < word1) {
        value1 = value5;
        goto done1465;
    }
    reader.seek(value1);
    value4 = load<S8>((value5 + value8), 0u);
    value6 = value4 & 127u;
    if (S32(value4) >= 0) goto done1466;
    if (value1 == value2) goto done1466;
    value4 = 0u;
    value7 = value5 + 2u;
    if (value2 < value7) {
        value7 = value1;
    } else {
        value4 = reader.varpayload(value8, value1, value7);
    }
    value6 = reader.appendvarbyte(value6, value4, 7);
    if (!reader.morevarbytes(value4)) {
        value1 = value7;
        goto done1466;
    }
    if (value2 == value7) {
        value1 = value7;
        goto done1466;
    }
    value4 = 0u;
    value1 = value7 + 1u;
    if (value2 < value1) {
        value1 = value7;
    } else {
        value4 = reader.varpayload(value8, value7, value1);
    }
    value6 = reader.appendvarbyte(value6, value4, 14);
    if (!reader.morevarbytes(value4)) goto done1466;
    if (value1 == value2) goto done1466;
    value4 = 0u;
    value7 = value1 + 1u;
    if (value2 < value7) {
        value7 = value1;
    } else {
        value4 = reader.varpayload(value8, value1, value7);
    }
    value6 = reader.appendvarbyte(value6, value4, 21);
    if (!reader.morevarbytes(value4)) {
        value1 = value7;
        goto done1466;
    }
    if (value2 == value7) {
        value1 = value7;
        goto done1466;
    }
    value4 = 0u;
    value1 = value7 + 1u;
    word1 = value1;
    if (value2 < word1) {
        value1 = value7;
        goto done1482;
    }
    reader.seek(value1);
    value4 = U32(load<U8>((value7 + value8), 0u));
done1482:;
    value6 = (value4 << 28) | value6;
    goto done1466;
done1468:;
    reader.seek(value7);
    value4 = U32(load<U8>((value1 + value8), 0u));
done1467:;
    value6 = ((value4 & 127u) << 7) | value6;
    if (S32(S8(value4)) >= 0) {
        value1 = value7;
        goto done1466;
    }
    if (value2 == value7) {
        value1 = value7;
        goto done1466;
    }
    value4 = 0u;
    value1 = value7 + 1u;
    if (value2 < value1) {
        value1 = value7;
    } else {
        value4 = reader.varpayload(value8, value7, value1);
    }
    value6 = reader.appendvarbyte(value6, value4, 14);
    if (!reader.morevarbytes(value4)) goto done1466;
    if (value1 == value2) goto done1466;
    value4 = 0u;
    value7 = value1 + 1u;
    if (value2 < value7) {
        value7 = value1;
    } else {
        value4 = reader.varpayload(value8, value1, value7);
    }
    value6 = reader.appendvarbyte(value6, value4, 21);
    if (!reader.morevarbytes(value4)) {
        value1 = value7;
        goto done1466;
    }
    if (value2 == value7) {
        value1 = value7;
        goto done1466;
    }
    value4 = 0u;
    value1 = value7 + 1u;
    word1 = value1;
    if (value2 < word1) {
        value1 = value7;
        goto done1492;
    }
    reader.seek(value1);
    value4 = U32(load<U8>((value7 + value8), 0u));
done1492:;
    value6 = (value4 << 28) | value6;
done1466:;
    value6 = value6 ^ 1u;
    word0 = value6;
    if (!word0) goto done1464;
done1465:;
    value21 = value6 + value21;
    switch ((value21 - 2u)) {
        case 0: goto done1609;
        case 1: goto done1608;
        case 2: goto done1607;
        case 3: goto done1606;
        case 4: goto done1605;
        case 5: goto done1604;
        case 6: goto done1603;
        case 7: goto done1602;
        case 8: goto done1601;
        case 9: goto done1600;
        case 10: goto done1599;
        case 11: goto done1598;
        case 12: goto done1597;
        case 13: goto done1596;
        case 14: goto done1595;
        case 15: goto done1594;
        case 16: goto done1593;
        case 17: goto done1592;
        case 18: goto done1591;
        case 19: goto done1590;
        case 20: goto done1589;
        case 21: goto done1588;
        case 22: goto done1587;
        case 23: goto done1586;
        case 24: goto done1585;
        case 25: goto done1584;
        case 26: goto done1583;
        case 27: goto done1582;
        case 28: goto done1581;
        case 29: goto done1580;
        case 30: goto done1579;
        case 31: goto done1578;
        case 32: goto done1577;
        case 33: goto done1576;
        case 34: goto done1575;
        case 35: goto done1574;
        case 36: goto done1573;
        case 37: goto done1572;
        case 38: goto done1571;
        case 39: goto done1570;
        case 40: goto done1569;
        case 41: goto done1568;
        case 42: goto done1567;
        case 43: goto done1566;
        case 44: goto done1565;
        case 45: goto done1564;
        case 46: goto done1563;
        case 47: goto done1562;
        case 48: goto done1561;
        case 49: goto done1560;
        case 50: goto done1559;
        case 51: goto done1558;
        case 52: goto done1557;
        case 53: goto done1556;
        case 54: goto done1555;
        case 55: goto done1554;
        case 56: goto done1553;
        case 57: goto done1552;
        case 58: goto done1551;
        case 59: goto done1550;
        case 60: goto done1549;
        case 61: goto done1548;
        case 62: goto done1547;
        case 63: goto done1546;
        case 64: goto done1545;
        case 65: goto done1544;
        case 66: goto done1543;
        case 67: goto done1542;
        case 68: goto done1541;
        case 69: goto done1540;
        case 70: goto done1539;
        case 71: goto done1538;
        case 72: goto done1537;
        case 73: goto done1536;
        case 74: goto done1535;
        case 75: goto done1534;
        case 76: goto done1533;
        case 77: goto done1532;
        case 78: goto done1531;
        case 79: goto done1530;
        case 80: goto done1529;
        case 81: goto done1528;
        case 82: goto done1527;
        case 83: goto done1526;
        case 84: goto done1525;
        case 85: goto done1524;
        case 86: goto done1523;
        case 87: goto done1522;
        case 88: goto done1521;
        case 89: goto done1520;
        case 90: goto done1519;
        case 91: goto done1518;
        case 92: goto done1517;
        case 93: goto done1516;
        case 94: goto done1515;
        case 95: goto done1514;
        case 96: goto done1513;
        case 97: goto done1512;
        case 98: goto done1511;
        case 99: goto done1510;
        case 100: goto done1509;
        case 101: goto done1508;
        case 102: goto done1507;
        case 103: goto done1506;
        case 104: goto done1505;
        case 105: goto done1504;
        case 106: goto done1503;
        case 107: goto done1502;
        case 108: goto done1501;
        case 109: goto done1500;
        case 110: goto done1499;
        case 111: goto done1498;
        case 112: goto done1497;
        case 113: goto done1496;
        case 114: goto done1495;
        case 115: goto done1494;
        default: goto done1610;
    }
done1610:;
    value2 = owners1067(value10);
    store<U8>(value2, 12, reader.readbyte());
    goto repeat1442;
done1609:;
    value2 = owners1067(value10);
    store<U8>(value2, 13, reader.readbyte());
    goto repeat1442;
done1608:;
    value2 = owners1067(value10);
    store<U8>(value2, 14, reader.readbyte());
    goto repeat1442;
done1607:;
    value6 = owners650(value10);
    value8 = reader.data();
    value9 = reader.length();
    if (reader.bitoffset()) {
        value2 = 0u;
        reader.setbitoffset(0u);
        value7 = reader.position();
        value4 = value7 + 1u;
        reader.seek(value4);
        value1 = value7 + 2u;
        word0 = value1;
        if (word0 > value9) goto done1620;
        reader.seek(value1);
        value4 = load<S8>((value4 + value8), 0u);
        value2 = value4 & 127u;
        if (S32(value4) >= 0) goto done1620;
        if (value1 == value9) goto done1620;
        value5 = 0u;
        value7 = value7 + 3u;
        word0 = value7;
        if (word0 <= value9) goto done1622;
        value7 = value1;
        goto done1621;
    }
    value2 = 0u;
    value7 = reader.position();
    value1 = value7 + 1u;
    word0 = value1;
    if (word0 > value9) goto done1620;
    reader.seek(value1);
    value4 = load<S8>((value7 + value8), 0u);
    value2 = value4 & 127u;
    if (S32(value4) >= 0) goto done1620;
    if (value1 == value9) goto done1620;
    value5 = 0u;
    value4 = value7 + 2u;
    if (value9 < value4) {
        value4 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value4);
    }
    value2 = reader.appendvarbyte(value2, value5, 7);
    if (!reader.morevarbytes(value5)) goto done1620;
    if (value4 == value9) goto done1620;
    value7 = 0u;
    value5 = value4 + 1u;
    if (value9 < value5) {
        value5 = value4;
    } else {
        value7 = reader.varpayload(value8, value4, value5);
    }
    value2 = reader.appendvarbyte(value2, value7, 14);
    if (!reader.morevarbytes(value7)) goto done1620;
    if (value5 == value9) goto done1620;
    value1 = value5 + 1u;
    word0 = value1;
    if (word0 > value9) goto done1620;
    reader.seek(value1);
    if (S32(U32(load<S8>((value5 + value8), 0u))) >= 0) goto done1620;
    if (value1 == value9) goto done1620;
    ++value1;
    word0 = value1;
    if (word0 > value9) goto done1620;
    reader.seek(value1);
    store<U16>(value6, 12, value2);
    goto repeat1442;
done1622:;
    reader.seek(value7);
    value5 = U32(load<U8>((value1 + value8), 0u));
done1621:;
    value2 = ((value5 & 127u) << 7) | value2;
    if (S32(S8(value5)) >= 0) goto done1620;
    if (value7 == value9) goto done1620;
    value4 = 0u;
    value5 = value7 + 1u;
    if (value9 < value5) {
        value5 = value7;
    } else {
        value4 = reader.varpayload(value8, value7, value5);
    }
    value2 = reader.appendvarbyte(value2, value4, 14);
    if (!reader.morevarbytes(value4)) goto done1620;
    if (value5 == value9) goto done1620;
    value1 = value5 + 1u;
    word0 = value1;
    if (word0 > value9) goto done1620;
    reader.seek(value1);
    if (S32(U32(load<S8>((value5 + value8), 0u))) >= 0) goto done1620;
    if (value1 == value9) goto done1620;
    ++value1;
    word0 = value1;
    if (word0 > value9) goto done1620;
    reader.seek(value1);
done1620:;
    store<U16>(value6, 12, value2);
    goto repeat1442;
done1606:;
    value6 = owners650(value10);
    value8 = reader.data();
    value9 = reader.length();
    if (reader.bitoffset()) {
        value1 = 0u;
        reader.setbitoffset(0u);
        value7 = reader.position();
        value4 = value7 + 1u;
        reader.seek(value4);
        value2 = value7 + 2u;
        word0 = value2;
        if (word0 > value9) goto done1630;
        reader.seek(value2);
        value4 = load<S8>((value4 + value8), 0u);
        value1 = value4 & 127u;
        if (S32(value4) >= 0) goto done1630;
        if (value2 == value9) goto done1630;
        value5 = 0u;
        value7 = value7 + 3u;
        word0 = value7;
        if (word0 <= value9) goto done1632;
        value7 = value2;
        goto done1631;
    }
    value1 = 0u;
    value7 = reader.position();
    value2 = value7 + 1u;
    word0 = value2;
    if (word0 > value9) goto done1630;
    reader.seek(value2);
    value4 = load<S8>((value7 + value8), 0u);
    value1 = value4 & 127u;
    if (S32(value4) >= 0) goto done1630;
    if (value2 == value9) goto done1630;
    value5 = 0u;
    value4 = value7 + 2u;
    if (value9 < value4) {
        value4 = value2;
    } else {
        value5 = reader.varpayload(value8, value2, value4);
    }
    value1 = reader.appendvarbyte(value1, value5, 7);
    if (!reader.morevarbytes(value5)) goto done1630;
    if (value4 == value9) goto done1630;
    value5 = value4 + 1u;
    word0 = value5;
    if (word0 > value9) goto done1630;
    reader.seek(value5);
    if (S32(U32(load<S8>((value4 + value8), 0u))) >= 0) goto done1630;
    if (value5 == value9) goto done1630;
    value2 = value5 + 1u;
    word0 = value2;
    if (word0 > value9) goto done1630;
    reader.seek(value2);
    if (S32(U32(load<S8>((value5 + value8), 0u))) >= 0) goto done1630;
    if (value2 == value9) goto done1630;
    ++value2;
    word0 = value2;
    if (word0 > value9) goto done1630;
    reader.seek(value2);
    store<U8>(value6, 14, value1);
    goto repeat1442;
done1632:;
    reader.seek(value7);
    value5 = U32(load<U8>((value2 + value8), 0u));
done1631:;
    value1 = ((value5 & 127u) << 7) | value1;
    if (S32(S8(value5)) >= 0) goto done1630;
    if (value7 == value9) goto done1630;
    value4 = value7 + 1u;
    word0 = value4;
    if (word0 > value9) goto done1630;
    reader.seek(value4);
    if (S32(U32(load<S8>((value7 + value8), 0u))) >= 0) goto done1630;
    if (value4 == value9) goto done1630;
    value2 = value4 + 1u;
    word0 = value2;
    if (word0 > value9) goto done1630;
    reader.seek(value2);
    if (S32(U32(load<S8>((value4 + value8), 0u))) >= 0) goto done1630;
    if (value2 == value9) goto done1630;
    ++value2;
    word0 = value2;
    if (word0 > value9) goto done1630;
    reader.seek(value2);
done1630:;
    store<U8>(value6, 14, value1);
    goto repeat1442;
done1605:;
    value2 = owners650(value10);
    store<U8>(value2, 15, reader.readbyte());
    goto repeat1442;
done1604:;
    value2 = owners650(value10);
    store<U8>(value2, 16, reader.readbyte());
    goto repeat1442;
done1603:;
    value6 = owners650(value10);
    value8 = reader.data();
    value9 = reader.length();
    if (reader.bitoffset()) {
        value2 = 0u;
        reader.setbitoffset(0u);
        value7 = reader.position();
        value4 = value7 + 1u;
        reader.seek(value4);
        value1 = value7 + 2u;
        word0 = value1;
        if (word0 > value9) goto done1642;
        reader.seek(value1);
        value4 = load<S8>((value4 + value8), 0u);
        value2 = value4 & 127u;
        if (S32(value4) >= 0) goto done1642;
        if (value1 == value9) goto done1642;
        value5 = 0u;
        value7 = value7 + 3u;
        word0 = value7;
        if (word0 <= value9) goto done1644;
        value7 = value1;
        goto done1643;
    }
    value2 = 0u;
    value7 = reader.position();
    value1 = value7 + 1u;
    word0 = value1;
    if (word0 > value9) goto done1642;
    reader.seek(value1);
    value4 = load<S8>((value7 + value8), 0u);
    value2 = value4 & 127u;
    if (S32(value4) >= 0) goto done1642;
    if (value1 == value9) goto done1642;
    value5 = 0u;
    value4 = value7 + 2u;
    if (value9 < value4) {
        value4 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value4);
    }
    value2 = reader.appendvarbyte(value2, value5, 7);
    if (!reader.morevarbytes(value5)) goto done1642;
    if (value4 == value9) goto done1642;
    value5 = 0u;
    value7 = value4 + 1u;
    if (value9 < value7) {
        value7 = value4;
    } else {
        value5 = reader.varpayload(value8, value4, value7);
    }
    value2 = reader.appendvarbyte(value2, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1642;
    if (value7 == value9) goto done1642;
    value4 = 0u;
    value5 = value7 + 1u;
    if (value9 < value5) {
        value5 = value7;
    } else {
        value4 = reader.varpayload(value8, value7, value5);
    }
    value2 = reader.appendvarbyte(value2, value4, 21);
    if (!reader.morevarbytes(value4)) goto done1642;
    if (value5 == value9) goto done1642;
    word0 = value6;
    value1 = value5 + 1u;
    word2 = value1;
    if (value9 >= word2) {
        reader.seek(value1);
        word1 = load<U8>((value5 + value8), 0u);
        goto done1652;
    }
    word1 = 0u;
done1652:;
    store<U32>(word0, 20, ((word1 << 28) | value2));
    goto repeat1442;
done1644:;
    reader.seek(value7);
    value5 = U32(load<U8>((value1 + value8), 0u));
done1643:;
    value2 = ((value5 & 127u) << 7) | value2;
    if (S32(S8(value5)) >= 0) goto done1642;
    if (value7 == value9) goto done1642;
    value5 = 0u;
    value4 = value7 + 1u;
    if (value9 < value4) {
        value4 = value7;
    } else {
        value5 = reader.varpayload(value8, value7, value4);
    }
    value2 = reader.appendvarbyte(value2, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1642;
    if (value4 == value9) goto done1642;
    value7 = 0u;
    value5 = value4 + 1u;
    if (value9 < value5) {
        value5 = value4;
    } else {
        value7 = reader.varpayload(value8, value4, value5);
    }
    value2 = reader.appendvarbyte(value2, value7, 21);
    if (!reader.morevarbytes(value7)) goto done1642;
    if (value5 == value9) goto done1642;
    value1 = value5 + 1u;
    word1 = value1;
    if (value9 >= word1) {
        reader.seek(value1);
        word0 = load<U8>((value5 + value8), 0u);
        goto done1657;
    }
    word0 = 0u;
done1657:;
    value2 = (word0 << 28) | value2;
done1642:;
    store<U32>(value6, 20, value2);
    goto repeat1442;
done1602:;
    value2 = owners650(value10);
    store<U8>(value2, 24, reader.readbyte());
    goto repeat1442;
done1601:;
    value6 = owners650(value10);
    value8 = reader.data();
    value9 = reader.length();
    if (reader.bitoffset()) {
        value2 = 0u;
        reader.setbitoffset(0u);
        value7 = reader.position();
        value4 = value7 + 1u;
        reader.seek(value4);
        value1 = value7 + 2u;
        word0 = value1;
        if (word0 > value9) goto done1661;
        reader.seek(value1);
        value4 = load<S8>((value4 + value8), 0u);
        value2 = value4 & 127u;
        if (S32(value4) >= 0) goto done1661;
        if (value1 == value9) goto done1661;
        value5 = 0u;
        value7 = value7 + 3u;
        word0 = value7;
        if (word0 <= value9) goto done1663;
        value7 = value1;
        goto done1662;
    }
    value2 = 0u;
    value7 = reader.position();
    value1 = value7 + 1u;
    word0 = value1;
    if (word0 > value9) goto done1661;
    reader.seek(value1);
    value4 = load<S8>((value7 + value8), 0u);
    value2 = value4 & 127u;
    if (S32(value4) >= 0) goto done1661;
    if (value1 == value9) goto done1661;
    value5 = 0u;
    value4 = value7 + 2u;
    if (value9 < value4) {
        value4 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value4);
    }
    value2 = reader.appendvarbyte(value2, value5, 7);
    if (!reader.morevarbytes(value5)) goto done1661;
    if (value4 == value9) goto done1661;
    value5 = 0u;
    value7 = value4 + 1u;
    if (value9 < value7) {
        value7 = value4;
    } else {
        value5 = reader.varpayload(value8, value4, value7);
    }
    value2 = reader.appendvarbyte(value2, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1661;
    if (value7 == value9) goto done1661;
    value4 = 0u;
    value5 = value7 + 1u;
    if (value9 < value5) {
        value5 = value7;
    } else {
        value4 = reader.varpayload(value8, value7, value5);
    }
    value2 = reader.appendvarbyte(value2, value4, 21);
    if (!reader.morevarbytes(value4)) goto done1661;
    if (value5 == value9) goto done1661;
    word0 = value6;
    value1 = value5 + 1u;
    word2 = value1;
    if (value9 >= word2) {
        reader.seek(value1);
        word1 = load<U8>((value5 + value8), 0u);
        goto done1671;
    }
    word1 = 0u;
done1671:;
    store<U32>(word0, 28, ((word1 << 28) | value2));
    goto repeat1442;
done1663:;
    reader.seek(value7);
    value5 = U32(load<U8>((value1 + value8), 0u));
done1662:;
    value2 = ((value5 & 127u) << 7) | value2;
    if (S32(S8(value5)) >= 0) goto done1661;
    if (value7 == value9) goto done1661;
    value5 = 0u;
    value4 = value7 + 1u;
    if (value9 < value4) {
        value4 = value7;
    } else {
        value5 = reader.varpayload(value8, value7, value4);
    }
    value2 = reader.appendvarbyte(value2, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1661;
    if (value4 == value9) goto done1661;
    value7 = 0u;
    value5 = value4 + 1u;
    if (value9 < value5) {
        value5 = value4;
    } else {
        value7 = reader.varpayload(value8, value4, value5);
    }
    value2 = reader.appendvarbyte(value2, value7, 21);
    if (!reader.morevarbytes(value7)) goto done1661;
    if (value5 == value9) goto done1661;
    value1 = value5 + 1u;
    word1 = value1;
    if (value9 >= word1) {
        reader.seek(value1);
        word0 = load<U8>((value5 + value8), 0u);
        goto done1676;
    }
    word0 = 0u;
done1676:;
    value2 = (word0 << 28) | value2;
done1661:;
    store<U32>(value6, 28, value2);
    goto repeat1442;
done1600:;
    value2 = owners650(value10);
    store<U8>(value2, 32, reader.readbyte());
    goto repeat1442;
done1599:;
    value5 = owners650(value10);
    store<U64>(scratch14, 14, 0ull);
    store<U64>(scratch14, 8, 0ull);
    value1 = reader.alignbyte();
    value2 = reader.length() - value1;
    word0 = value2;
    if (word0 <= 13u) {
        value4 = scratch14 + 8u;
        word0 = fillmemory((value4 + value2), 0u, (14u - value2));
        word1 = reader.data() + value1;
        word0 = copymemory(value4, word1, value2);
        goto done1682;
    }
    value2 = reader.data() + value1;
    store<U64>(scratch14, 8, load<U64>(value2, 0));
    store<U64>(scratch14, 14, load<U64>(value2, 6));
    value2 = 14u;
done1682:;
    reader.seek((value1 + value2));
    store<U64>(value5, 39, load<U64>(scratch14, 14));
    store<U64>(value5, 33, load<U64>(scratch14, 8));
    goto repeat1442;
done1598:;
    value1 = owners650(value10);
    store<F32>(value1, 48, reader.readfloat());
    goto repeat1442;
done1597:;
    value5 = owners650(value10) + 52u;
    value6 = 0u;
repeat1687:;
    value8 = reader.data();
    value11 = reader.length();
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value1 = 1u;
        value7 = reader.position();
        value4 = value7 + 1u;
        reader.seek(value4);
        value2 = value7 + 2u;
        word0 = value2;
        if (word0 > value11) goto done1688;
        reader.seek(value2);
        value4 = load<S8>((value4 + value8), 0u);
        value1 = value4 & 127u;
        if (S32(value4) >= 0) goto done1689;
        if (value2 == value11) goto done1689;
        value9 = 0u;
        value7 = value7 + 3u;
        word0 = value7;
        if (word0 <= value11) goto done1691;
        value7 = value2;
        goto done1690;
    }
    value1 = 1u;
    value7 = reader.position();
    value2 = value7 + 1u;
    word0 = value2;
    if (word0 > value11) goto done1688;
    reader.seek(value2);
    value4 = load<S8>((value7 + value8), 0u);
    value1 = value4 & 127u;
    if (S32(value4) >= 0) goto done1689;
    if (value2 == value11) goto done1689;
    value9 = 0u;
    value4 = value7 + 2u;
    if (value11 < value4) {
        value4 = value2;
    } else {
        value9 = reader.varpayload(value8, value2, value4);
    }
    value1 = reader.appendvarbyte(value1, value9, 7);
    if (!reader.morevarbytes(value9)) goto done1689;
    if (value4 == value11) goto done1689;
    value9 = 0u;
    value7 = value4 + 1u;
    if (value11 < value7) {
        value7 = value4;
    } else {
        value9 = reader.varpayload(value8, value4, value7);
    }
    value1 = reader.appendvarbyte(value1, value9, 14);
    if (!reader.morevarbytes(value9)) goto done1689;
    if (value7 == value11) goto done1689;
    value4 = 0u;
    value9 = value7 + 1u;
    if (value11 < value9) {
        value9 = value7;
    } else {
        value4 = reader.varpayload(value8, value7, value9);
    }
    value1 = reader.appendvarbyte(value1, value4, 21);
    if (!reader.morevarbytes(value4)) goto done1689;
    if (value9 == value11) goto done1689;
    word0 = value1;
    value2 = value9 + 1u;
    word2 = value2;
    if (value11 >= word2) {
        reader.seek(value2);
        word1 = load<U8>((value8 + value9), 0u);
        goto done1699;
    }
    word1 = 0u;
done1699:;
    value1 = word0 | (word1 << 28);
    goto done1689;
done1691:;
    reader.seek(value7);
    value9 = U32(load<U8>((value2 + value8), 0u));
done1690:;
    value1 = ((value9 & 127u) << 7) | value1;
    if (S32(S8(value9)) >= 0) goto done1689;
    if (value7 == value11) goto done1689;
    value9 = 0u;
    value4 = value7 + 1u;
    if (value11 < value4) {
        value4 = value7;
    } else {
        value9 = reader.varpayload(value8, value7, value4);
    }
    value1 = reader.appendvarbyte(value1, value9, 14);
    if (!reader.morevarbytes(value9)) goto done1689;
    if (value4 == value11) goto done1689;
    value7 = 0u;
    value9 = value4 + 1u;
    if (value11 < value9) {
        value9 = value4;
    } else {
        value7 = reader.varpayload(value8, value4, value9);
    }
    value1 = reader.appendvarbyte(value1, value7, 21);
    if (!reader.morevarbytes(value7)) goto done1689;
    if (value9 == value11) goto done1689;
    word0 = value1;
    value2 = value9 + 1u;
    word2 = value2;
    if (value11 >= word2) {
        reader.seek(value2);
        word1 = load<U8>((value8 + value9), 0u);
        goto done1704;
    }
    word1 = 0u;
done1704:;
    value1 = word0 | (word1 << 28);
done1689:;
    value1 = value1 ^ 1u;
    word0 = value1;
    if (!word0) goto repeat1442;
done1688:;
    recordwriters479((scratch14 + 8u), frame);
    value6 = value1 + value6;
    store<U16>((((value6 << 1) + value5) - 2u), 0u, U32(load<U16>(scratch14, 8)));
    goto repeat1687;
done1596:;
    value2 = owners650(value10);
    store<U8>(value2, 172, reader.readbyte());
    goto repeat1442;
done1595:;
    value2 = owners650(value10);
    word0 = value2;
    if (!load<U8>(word0, 192)) {
        real0 = load<F32>(value2, 176);
        goto done1708;
    }
    value40 = clockms();
    real0 = load<F32>(value2, 176);
    value32 = load<F32>(value2, 180);
    decimal1 = (value40 - load<F64>(value2, 184)) / 120.0;
    decimal1 = __builtin_wasm_max_f64(decimal1, 0.0);
    real0 = F32((((F64((real0 - value32))) * __builtin_wasm_min_f64(decimal1, 1.0)) + F64(value32)));
done1708:;
    value32 = real0;
    store<F32>(value2, 180, value32);
    store<F64>(value2, 184, clockms());
    if (!load<U8>(value2, 192)) {
        store<U8>(value2, 192, 1u);
    }
    store<F32>(value2, 176, reader.readfloat());
    goto repeat1442;
done1594:;
    value2 = owners1241(value10);
    store<U8>(value2, 12, reader.readbyte());
    goto repeat1442;
done1593:;
    value1 = owners1241(value10);
    recordwriters479((scratch14 + 8u), frame);
    store<U16>(value1, 13, U32(load<U16>(scratch14, 8)));
    goto repeat1442;
done1592:;
    value2 = owners1240(value10);
    store<U8>(value2, 12, reader.readbyte());
    goto repeat1442;
done1591:;
    value2 = owners1240(value10);
    word0 = value2;
    if (!load<U8>(word0, 32)) {
        real0 = load<F32>(value2, 16);
        goto done1720;
    }
    value40 = clockms();
    real0 = load<F32>(value2, 16);
    value32 = load<F32>(value2, 20);
    decimal1 = (value40 - load<F64>(value2, 24)) / 120.0;
    decimal1 = __builtin_wasm_max_f64(decimal1, 0.0);
    real0 = F32((((F64((real0 - value32))) * __builtin_wasm_min_f64(decimal1, 1.0)) + F64(value32)));
done1720:;
    value32 = real0;
    store<F32>(value2, 20, value32);
    store<F64>(value2, 24, clockms());
    if (!load<U8>(value2, 32)) {
        store<U8>(value2, 32, 1u);
    }
    store<F32>(value2, 16, reader.readfloat());
    goto repeat1442;
done1590:;
    value6 = owners840(value10);
    value8 = reader.data();
    value9 = reader.length();
    if (reader.bitoffset()) {
        value2 = 0u;
        reader.setbitoffset(0u);
        value7 = reader.position();
        value4 = value7 + 1u;
        reader.seek(value4);
        value1 = value7 + 2u;
        word0 = value1;
        if (word0 > value9) goto done1726;
        reader.seek(value1);
        value4 = load<S8>((value4 + value8), 0u);
        value2 = value4 & 127u;
        if (S32(value4) >= 0) goto done1726;
        if (value1 == value9) goto done1726;
        value5 = 0u;
        value7 = value7 + 3u;
        word0 = value7;
        if (word0 <= value9) goto done1728;
        value7 = value1;
        goto done1727;
    }
    value2 = 0u;
    value7 = reader.position();
    value1 = value7 + 1u;
    word0 = value1;
    if (word0 > value9) goto done1726;
    reader.seek(value1);
    value4 = load<S8>((value7 + value8), 0u);
    value2 = value4 & 127u;
    if (S32(value4) >= 0) goto done1726;
    if (value1 == value9) goto done1726;
    value5 = 0u;
    value4 = value7 + 2u;
    if (value9 < value4) {
        value4 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value4);
    }
    value2 = reader.appendvarbyte(value2, value5, 7);
    if (!reader.morevarbytes(value5)) goto done1726;
    if (value4 == value9) goto done1726;
    value5 = 0u;
    value7 = value4 + 1u;
    if (value9 < value7) {
        value7 = value4;
    } else {
        value5 = reader.varpayload(value8, value4, value7);
    }
    value2 = reader.appendvarbyte(value2, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1726;
    if (value7 == value9) goto done1726;
    value4 = 0u;
    value5 = value7 + 1u;
    if (value9 < value5) {
        value5 = value7;
    } else {
        value4 = reader.varpayload(value8, value7, value5);
    }
    value2 = reader.appendvarbyte(value2, value4, 21);
    if (!reader.morevarbytes(value4)) goto done1726;
    if (value5 == value9) goto done1726;
    word0 = value6;
    value1 = value5 + 1u;
    word2 = value1;
    if (value9 >= word2) {
        reader.seek(value1);
        word1 = load<U8>((value5 + value8), 0u);
        goto done1736;
    }
    word1 = 0u;
done1736:;
    store<U32>(word0, 12, ((word1 << 28) | value2));
    goto repeat1442;
done1728:;
    reader.seek(value7);
    value5 = U32(load<U8>((value1 + value8), 0u));
done1727:;
    value2 = ((value5 & 127u) << 7) | value2;
    if (S32(S8(value5)) >= 0) goto done1726;
    if (value7 == value9) goto done1726;
    value5 = 0u;
    value4 = value7 + 1u;
    if (value9 < value4) {
        value4 = value7;
    } else {
        value5 = reader.varpayload(value8, value7, value4);
    }
    value2 = reader.appendvarbyte(value2, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1726;
    if (value4 == value9) goto done1726;
    value7 = 0u;
    value5 = value4 + 1u;
    if (value9 < value5) {
        value5 = value4;
    } else {
        value7 = reader.varpayload(value8, value4, value5);
    }
    value2 = reader.appendvarbyte(value2, value7, 21);
    if (!reader.morevarbytes(value7)) goto done1726;
    if (value5 == value9) goto done1726;
    value1 = value5 + 1u;
    word1 = value1;
    if (value9 >= word1) {
        reader.seek(value1);
        word0 = load<U8>((value5 + value8), 0u);
        goto done1741;
    }
    word0 = 0u;
done1741:;
    value2 = (word0 << 28) | value2;
done1726:;
    store<U32>(value6, 12, value2);
    goto repeat1442;
done1589:;
    value6 = owners840(value10);
    value8 = reader.data();
    value9 = reader.length();
    if (reader.bitoffset()) {
        value2 = 0u;
        reader.setbitoffset(0u);
        value7 = reader.position();
        value4 = value7 + 1u;
        reader.seek(value4);
        value1 = value7 + 2u;
        word0 = value1;
        if (word0 > value9) goto done1742;
        reader.seek(value1);
        value4 = load<S8>((value4 + value8), 0u);
        value2 = value4 & 127u;
        if (S32(value4) >= 0) goto done1742;
        if (value1 == value9) goto done1742;
        value5 = 0u;
        value7 = value7 + 3u;
        word0 = value7;
        if (word0 <= value9) goto done1744;
        value7 = value1;
        goto done1743;
    }
    value2 = 0u;
    value7 = reader.position();
    value1 = value7 + 1u;
    word0 = value1;
    if (word0 > value9) goto done1742;
    reader.seek(value1);
    value4 = load<S8>((value7 + value8), 0u);
    value2 = value4 & 127u;
    if (S32(value4) >= 0) goto done1742;
    if (value1 == value9) goto done1742;
    value5 = 0u;
    value4 = value7 + 2u;
    if (value9 < value4) {
        value4 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value4);
    }
    value2 = reader.appendvarbyte(value2, value5, 7);
    if (!reader.morevarbytes(value5)) goto done1742;
    if (value4 == value9) goto done1742;
    value7 = 0u;
    value5 = value4 + 1u;
    if (value9 < value5) {
        value5 = value4;
    } else {
        value7 = reader.varpayload(value8, value4, value5);
    }
    value2 = reader.appendvarbyte(value2, value7, 14);
    if (!reader.morevarbytes(value7)) goto done1742;
    if (value5 == value9) goto done1742;
    value1 = value5 + 1u;
    word0 = value1;
    if (word0 > value9) goto done1742;
    reader.seek(value1);
    if (S32(U32(load<S8>((value5 + value8), 0u))) >= 0) goto done1742;
    if (value1 == value9) goto done1742;
    ++value1;
    word0 = value1;
    if (word0 > value9) goto done1742;
    reader.seek(value1);
    store<U16>(value6, 16, value2);
    goto repeat1442;
done1744:;
    reader.seek(value7);
    value5 = U32(load<U8>((value1 + value8), 0u));
done1743:;
    value2 = ((value5 & 127u) << 7) | value2;
    if (S32(S8(value5)) >= 0) goto done1742;
    if (value7 == value9) goto done1742;
    value4 = 0u;
    value5 = value7 + 1u;
    if (value9 < value5) {
        value5 = value7;
    } else {
        value4 = reader.varpayload(value8, value7, value5);
    }
    value2 = reader.appendvarbyte(value2, value4, 14);
    if (!reader.morevarbytes(value4)) goto done1742;
    if (value5 == value9) goto done1742;
    value1 = value5 + 1u;
    word0 = value1;
    if (word0 > value9) goto done1742;
    reader.seek(value1);
    if (S32(U32(load<S8>((value5 + value8), 0u))) >= 0) goto done1742;
    if (value1 == value9) goto done1742;
    ++value1;
    word0 = value1;
    if (word0 > value9) goto done1742;
    reader.seek(value1);
done1742:;
    store<U16>(value6, 16, value2);
    goto repeat1442;
done1588:;
    value2 = owners840(value10);
    store<U8>(value2, 18, reader.readbyte());
    goto repeat1442;
done1587:;
    value2 = owners840(value10);
    store<U8>(value2, 19, reader.readbyte());
    goto repeat1442;
done1586:;
    value4 = owners840(value10);
    value2 = reader.alignbyte();
    value1 = 0u;
    value6 = 0u;
    if (value2 != reader.length()) {
        value6 = 1u;
        word0 = reader.data() + value2;
        value1 = U32(load<U8>(word0, 0)) & 3u;
    }
    reader.seek((value2 + value6));
    store<U8>(value4, 20, value1);
    goto repeat1442;
done1585:;
    value11 = owners840(value10);
    value12 = value11 + 24u;
    value4 = 0u;
repeat1761:;
    value19 = reader.data();
    value20 = reader.length();
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value1 = 1u;
        value7 = reader.position();
        value5 = value7 + 1u;
        reader.seek(value5);
        value2 = value7 + 2u;
        word1 = value2;
        if (value20 < word1) {
            value2 = value5;
            goto done1762;
        }
        reader.seek(value2);
        value5 = load<S8>((value5 + value19), 0u);
        value1 = value5 & 127u;
        if (S32(value5) >= 0) goto done1763;
        if (value2 == value20) goto done1763;
        value5 = 0u;
        value7 = value7 + 3u;
        word0 = value7;
        if (word0 <= value20) goto done1765;
        value7 = value2;
        goto done1764;
    }
    value1 = 1u;
    value7 = reader.position();
    value2 = value7 + 1u;
    word1 = value2;
    if (value20 < word1) {
        value2 = value7;
        goto done1762;
    }
    reader.seek(value2);
    value5 = load<S8>((value7 + value19), 0u);
    value1 = value5 & 127u;
    if (S32(value5) >= 0) goto done1763;
    if (value2 == value20) goto done1763;
    value5 = 0u;
    value7 = value7 + 2u;
    if (value20 < value7) {
        value7 = value2;
    } else {
        value5 = reader.varpayload(value19, value2, value7);
    }
    value1 = reader.appendvarbyte(value1, value5, 7);
    if (!reader.morevarbytes(value5)) {
        value2 = value7;
        goto done1763;
    }
    if (value7 == value20) {
        value2 = value7;
        goto done1763;
    }
    value5 = 0u;
    value2 = value7 + 1u;
    if (value20 < value2) {
        value2 = value7;
    } else {
        value5 = reader.varpayload(value19, value7, value2);
    }
    value1 = reader.appendvarbyte(value1, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1763;
    if (value2 == value20) goto done1763;
    value5 = 0u;
    value7 = value2 + 1u;
    if (value20 < value7) {
        value7 = value2;
    } else {
        value5 = reader.varpayload(value19, value2, value7);
    }
    value1 = reader.appendvarbyte(value1, value5, 21);
    if (!reader.morevarbytes(value5)) {
        value2 = value7;
        goto done1763;
    }
    if (value7 == value20) {
        value2 = value7;
        goto done1763;
    }
    value5 = 0u;
    value2 = value7 + 1u;
    word1 = value2;
    if (value20 < word1) {
        value2 = value7;
        goto done1779;
    }
    reader.seek(value2);
    value5 = U32(load<U8>((value7 + value19), 0u));
done1779:;
    value1 = (value5 << 28) | value1;
    goto done1763;
done1765:;
    reader.seek(value7);
    value5 = U32(load<U8>((value2 + value19), 0u));
done1764:;
    value1 = ((value5 & 127u) << 7) | value1;
    if (S32(S8(value5)) >= 0) {
        value2 = value7;
        goto done1763;
    }
    if (value7 == value20) {
        value2 = value7;
        goto done1763;
    }
    value5 = 0u;
    value2 = value7 + 1u;
    if (value20 < value2) {
        value2 = value7;
    } else {
        value5 = reader.varpayload(value19, value7, value2);
    }
    value1 = reader.appendvarbyte(value1, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1763;
    if (value2 == value20) goto done1763;
    value5 = 0u;
    value7 = value2 + 1u;
    if (value20 < value7) {
        value7 = value2;
    } else {
        value5 = reader.varpayload(value19, value2, value7);
    }
    value1 = reader.appendvarbyte(value1, value5, 21);
    if (!reader.morevarbytes(value5)) {
        value2 = value7;
        goto done1763;
    }
    if (value7 == value20) {
        value2 = value7;
        goto done1763;
    }
    value5 = 0u;
    value2 = value7 + 1u;
    word1 = value2;
    if (value20 < word1) {
        value2 = value7;
        goto done1789;
    }
    reader.seek(value2);
    value5 = U32(load<U8>((value7 + value19), 0u));
done1789:;
    value1 = (value5 << 28) | value1;
done1763:;
    value1 = value1 ^ 1u;
    word0 = value1;
    if (!word0) goto repeat1442;
done1762:;
    value4 = value1 + value4;
    value9 = value4 - 1u;
    value17 = value12 + (value9 * 12u);
    word0 = load<U32>(value11, 0);
    value8 = load<U32>(word0, 0);
    store<U32>(scratch14, 32, reader.readcachedhandle(value2, value19, value20));
    value1 = scratch14 + 8u;
    bindreference(value1, value8, (scratch14 + 32u));
    if (value1 == value17) {
        value2 = load<U32>(scratch14, 12);
        word0 = load<U32>(scratch14, 16);
        goto done1792;
    }
    value5 = value12 + (value9 * 12u);
    value1 = load<U32>(value5, 4);
    store<U32>(value1, 8, load<U32>(value5, 8));
    store<U32>(load<U32>(value5, 8), 4u, value1);
    store<U32>(value5, 8, value17);
    value1 = load<U32>(scratch14, 12);
    store<U32>(value17, 0, load<U32>(scratch14, 8));
    value2 = value5 + 8u;
    if ((scratch14 + 8u) == value1) {
        store<U32>(value5, 4, value17);
        goto done1794;
    }
    store<U32>(value5, 4, value1);
    store<U32>(value5, 8, load<U32>(scratch14, 16));
    store<U32>(value1, 8, value17);
    value2 = load<U32>(scratch14, 16) + 4u;
done1794:;
    store<U32>(value2, 0, value17);
    store<U32>(scratch14, 8, 0u);
    value2 = scratch14 + 8u;
    store<U32>(scratch14, 16, value2);
    store<U32>(scratch14, 12, value2);
    word0 = value2;
done1792:;
    value1 = word0;
    store<U32>(value2, 8, value1);
    store<U32>(load<U32>(scratch14, 16), 4u, value2);
    goto repeat1761;
done1584:;
    value2 = owners1239(value10);
    store<U8>(value2, 12, reader.readbyte());
    goto repeat1442;
done1583:;
    value2 = owners1239(value10);
    store<U8>(value2, 13, reader.readbyte());
    goto repeat1442;
done1582:;
    value4 = owners970(value10);
    value31 = load<F32>(value4, 12);
    value1 = reader.alignbyte();
    value32 = 0.0f;
    value2 = value1 + 4u;
    word0 = value2;
    if (word0 <= reader.length()) {
        word0 = reader.data() + value1;
        value33 = load<F32>(word0, 0);
        reader.seek(value2);
        value32 = __builtin_fabsf(value33);
        word3 = value32 >= __builtin_inff();
        word2 = value32 < 1.1754944e-38f;
        value32 = word2 ? 0.0f : (U32(value33 == value33) ? (word3 ? 0.0f : value33) : 0.0f);
    }
    store<F32>(value4, 12, value32);
    if (value31 == value32) goto repeat1442;
    store<U8>(value4, 168, 1u);
    store<F64>(value4, 160, F64(load<F32>(value4, 12)));
    goto repeat1442;
done1581:;
    value4 = owners970(value10);
    value31 = load<F32>(value4, 16);
    value1 = reader.alignbyte();
    value32 = 0.0f;
    value2 = value1 + 4u;
    word0 = value2;
    if (word0 <= reader.length()) {
        word0 = reader.data() + value1;
        value33 = load<F32>(word0, 0);
        reader.seek(value2);
        value32 = __builtin_fabsf(value33);
        word3 = value32 >= __builtin_inff();
        word2 = value32 < 1.1754944e-38f;
        value32 = word2 ? 0.0f : (U32(value33 == value33) ? (word3 ? 0.0f : value33) : 0.0f);
    }
    store<F32>(value4, 16, value32);
    if (value31 == value32) goto repeat1442;
    store<U8>(value4, 184, 1u);
    store<F64>(value4, 176, F64(load<F32>(value4, 16)));
    goto repeat1442;
done1580:;
    value11 = owners970(value10);
    word0 = load<U32>(value11, 0);
    value9 = load<U32>(word0, 0);
    value1 = reader.alignbyte();
    value6 = 0u;
    value8 = value1 + 4u;
    word0 = value8;
    if (word0 <= reader.length()) {
        value2 = value1 + 1u;
        reader.seek(value2);
        value6 = reader.data();
        value7 = U32(load<U8>((value6 + value1), 0u));
        value5 = value1 + 2u;
        reader.seek(value5);
        value4 = U32(load<U8>((value2 + value6), 0u));
        value2 = value1 + 3u;
        reader.seek(value2);
        value1 = U32(load<U8>((value5 + value6), 0u));
        reader.seek(value8);
        value6 = ((value7 | (value4 << 8)) | (value1 << 16)) | (U32(load<U8>((value2 + value6), 0u)) << 24);
    }
    value5 = value11 + 20u;
    store<U32>(scratch14, 24, U32(__builtin_rotateleft32(value6, 15u)));
    value1 = scratch14 + 32u;
    bindreference(value1, value9, (scratch14 + 24u));
    value4 = load<U32>(scratch14, 32);
    store<U32>(scratch14, 8, value4);
    store<U32>(scratch14, 16, (scratch14 + 8u));
    value2 = load<U32>(scratch14, 36);
    word1 = value2;
    if (value1 == word1) {
        store<U32>(scratch14, 12, (scratch14 + 8u));
        word0 = value16;
        goto done1811;
    }
    store<U32>(scratch14, 12, value2);
    store<U32>(scratch14, 16, load<U32>(scratch14, 40));
    store<U32>(value2, 8, (scratch14 + 8u));
    word0 = load<U32>(scratch14, 40) + 4u;
done1811:;
    value2 = scratch14 + 8u;
    store<U32>(word0, 0, value2);
    store<U32>(scratch14, 32, 0u);
    value1 = scratch14 + 32u;
    store<U32>(scratch14, 40, value1);
    store<U32>(scratch14, 36, value1);
    if (value2 == value5) {
        value2 = load<U32>(scratch14, 12);
        word0 = load<U32>(scratch14, 16);
        goto done1813;
    }
    value1 = load<U32>(value11, 24);
    value6 = value11 + 28u;
    store<U32>(value1, 8, load<U32>(value6, 0));
    store<U32>(load<U32>(value11, 28), 4u, value1);
    store<U32>(value11, 28, value5);
    value1 = load<U32>(scratch14, 12);
    store<U32>(value11, 20, value4);
    if ((scratch14 + 8u) == value1) {
        store<U32>(value11, 24, value5);
        goto done1815;
    }
    store<U32>(value11, 24, value1);
    store<U32>(value11, 28, load<U32>(scratch14, 16));
    store<U32>(value1, 8, value5);
    value6 = load<U32>(scratch14, 16) + 4u;
done1815:;
    store<U32>(value6, 0, value5);
    store<U32>(scratch14, 8, 0u);
    value2 = scratch14 + 8u;
    store<U32>(scratch14, 16, value2);
    store<U32>(scratch14, 12, value2);
    word0 = value2;
done1813:;
    value1 = word0;
    store<U32>(value2, 8, value1);
    store<U32>(load<U32>(scratch14, 16), 4u, value2);
    value1 = load<U32>(scratch14, 36);
    store<U32>(value1, 8, load<U32>(scratch14, 40));
    store<U32>(load<U32>(scratch14, 40), 4u, value1);
    goto repeat1442;
done1579:;
    value7 = owners970(value10);
    value39 = load<F64>(value7, 32);
    value1 = reader.alignbyte();
    value40 = 0.0;
    value5 = value1 + 2u;
    word0 = value5;
    if (word0 <= reader.length()) {
        value4 = value1 + 1u;
        reader.seek(value4);
        value2 = reader.data();
        value1 = U32(load<U8>((value1 + value2), 0u));
        reader.seek(value5);
        value40 = (F64(((U32(load<U8>((value2 + value4), 0u)) << 8) | value1))) * 9.587526218325454e-05;
    }
    store<F64>(value7, 32, value40);
    if (value39 == value40) goto repeat1442;
    store<U8>(value7, 200, 1u);
    store<F64>(value7, 192, load<F64>(value7, 32));
    goto repeat1442;
done1578:;
    value2 = owners1066(value10);
    store<U8>(value2, 12, reader.readbyte());
    goto repeat1442;
done1577:;
    value6 = owners1066(value10);
    value8 = reader.data();
    value9 = reader.length();
    if (reader.bitoffset()) {
        value2 = 0u;
        reader.setbitoffset(0u);
        value7 = reader.position();
        value4 = value7 + 1u;
        reader.seek(value4);
        value1 = value7 + 2u;
        word0 = value1;
        if (word0 > value9) goto done1823;
        reader.seek(value1);
        value4 = load<S8>((value4 + value8), 0u);
        value2 = value4 & 127u;
        if (S32(value4) >= 0) goto done1824;
        if (value1 == value9) goto done1824;
        value5 = 0u;
        value7 = value7 + 3u;
        word0 = value7;
        if (word0 <= value9) goto done1826;
        value7 = value1;
        goto done1825;
    }
    value2 = 0u;
    value7 = reader.position();
    value1 = value7 + 1u;
    word0 = value1;
    if (word0 > value9) goto done1823;
    reader.seek(value1);
    value4 = load<S8>((value7 + value8), 0u);
    value2 = value4 & 127u;
    if (S32(value4) >= 0) goto done1824;
    if (value1 == value9) goto done1824;
    value5 = 0u;
    value4 = value7 + 2u;
    if (value9 < value4) {
        value4 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value4);
    }
    value2 = reader.appendvarbyte(value2, value5, 7);
    if (!reader.morevarbytes(value5)) goto done1824;
    if (value4 == value9) goto done1824;
    value5 = 0u;
    value7 = value4 + 1u;
    if (value9 < value7) {
        value7 = value4;
    } else {
        value5 = reader.varpayload(value8, value4, value7);
    }
    value2 = reader.appendvarbyte(value2, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1824;
    if (value7 == value9) goto done1824;
    value4 = 0u;
    value5 = value7 + 1u;
    if (value9 < value5) {
        value5 = value7;
    } else {
        value4 = reader.varpayload(value8, value7, value5);
    }
    value2 = reader.appendvarbyte(value2, value4, 21);
    if (!reader.morevarbytes(value4)) goto done1824;
    if (value5 == value9) goto done1824;
    value1 = value5 + 1u;
    word1 = value1;
    if (value9 >= word1) {
        reader.seek(value1);
        word0 = U32(load<U8>((value5 + value8), 0u)) << 28;
        goto done1834;
    }
    word0 = 0u;
done1834:;
    value2 = word0 | value2;
    goto done1824;
done1826:;
    reader.seek(value7);
    value5 = U32(load<U8>((value1 + value8), 0u));
done1825:;
    value2 = ((value5 & 127u) << 7) | value2;
    if (S32(S8(value5)) >= 0) goto done1824;
    if (value7 == value9) goto done1824;
    value5 = 0u;
    value4 = value7 + 1u;
    if (value9 < value4) {
        value4 = value7;
    } else {
        value5 = reader.varpayload(value8, value7, value4);
    }
    value2 = reader.appendvarbyte(value2, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1824;
    if (value4 == value9) goto done1824;
    value7 = 0u;
    value5 = value4 + 1u;
    if (value9 < value5) {
        value5 = value4;
    } else {
        value7 = reader.varpayload(value8, value4, value5);
    }
    value2 = reader.appendvarbyte(value2, value7, 21);
    if (!reader.morevarbytes(value7)) goto done1824;
    if (value5 == value9) goto done1824;
    value1 = value5 + 1u;
    word1 = value1;
    if (value9 >= word1) {
        reader.seek(value1);
        word0 = U32(load<U8>((value5 + value8), 0u)) << 28;
        goto done1839;
    }
    word0 = 0u;
done1839:;
    value2 = word0 | value2;
done1824:;
    if (value2 > 1u) goto repeat1442;
done1823:;
    recordwriters2371(frame, (value6 + 13u), value2);
    goto repeat1442;
done1576:;
    value6 = owners1066(value10);
    value8 = reader.data();
    value9 = reader.length();
    if (reader.bitoffset()) {
        value2 = 0u;
        reader.setbitoffset(0u);
        value7 = reader.position();
        value4 = value7 + 1u;
        reader.seek(value4);
        value1 = value7 + 2u;
        word0 = value1;
        if (word0 > value9) goto done1840;
        reader.seek(value1);
        value4 = load<S8>((value4 + value8), 0u);
        value2 = value4 & 127u;
        if (S32(value4) >= 0) goto done1840;
        if (value1 == value9) goto done1840;
        value5 = 0u;
        value7 = value7 + 3u;
        word0 = value7;
        if (word0 <= value9) goto done1842;
        value7 = value1;
        goto done1841;
    }
    value2 = 0u;
    value7 = reader.position();
    value1 = value7 + 1u;
    word0 = value1;
    if (word0 > value9) goto done1840;
    reader.seek(value1);
    value4 = load<S8>((value7 + value8), 0u);
    value2 = value4 & 127u;
    if (S32(value4) >= 0) goto done1840;
    if (value1 == value9) goto done1840;
    value5 = 0u;
    value4 = value7 + 2u;
    if (value9 < value4) {
        value4 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value4);
    }
    value2 = reader.appendvarbyte(value2, value5, 7);
    if (!reader.morevarbytes(value5)) goto done1840;
    if (value4 == value9) goto done1840;
    value5 = 0u;
    value7 = value4 + 1u;
    if (value9 < value7) {
        value7 = value4;
    } else {
        value5 = reader.varpayload(value8, value4, value7);
    }
    value2 = reader.appendvarbyte(value2, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1840;
    if (value7 == value9) goto done1840;
    value4 = 0u;
    value5 = value7 + 1u;
    if (value9 < value5) {
        value5 = value7;
    } else {
        value4 = reader.varpayload(value8, value7, value5);
    }
    value2 = reader.appendvarbyte(value2, value4, 21);
    if (!reader.morevarbytes(value4)) goto done1840;
    if (value5 == value9) goto done1840;
    word0 = value6;
    value1 = value5 + 1u;
    word2 = value1;
    if (value9 >= word2) {
        reader.seek(value1);
        word1 = load<U8>((value5 + value8), 0u);
        goto done1850;
    }
    word1 = 0u;
done1850:;
    store<U32>(word0, 16, ((word1 << 28) | value2));
    goto repeat1442;
done1842:;
    reader.seek(value7);
    value5 = U32(load<U8>((value1 + value8), 0u));
done1841:;
    value2 = ((value5 & 127u) << 7) | value2;
    if (S32(S8(value5)) >= 0) goto done1840;
    if (value7 == value9) goto done1840;
    value5 = 0u;
    value4 = value7 + 1u;
    if (value9 < value4) {
        value4 = value7;
    } else {
        value5 = reader.varpayload(value8, value7, value4);
    }
    value2 = reader.appendvarbyte(value2, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1840;
    if (value4 == value9) goto done1840;
    value7 = 0u;
    value5 = value4 + 1u;
    if (value9 < value5) {
        value5 = value4;
    } else {
        value7 = reader.varpayload(value8, value4, value5);
    }
    value2 = reader.appendvarbyte(value2, value7, 21);
    if (!reader.morevarbytes(value7)) goto done1840;
    if (value5 == value9) goto done1840;
    value1 = value5 + 1u;
    word1 = value1;
    if (value9 >= word1) {
        reader.seek(value1);
        word0 = load<U8>((value5 + value8), 0u);
        goto done1855;
    }
    word0 = 0u;
done1855:;
    value2 = (word0 << 28) | value2;
done1840:;
    store<U32>(value6, 16, value2);
    goto repeat1442;
done1575:;
    value1 = load<U32>(value10, 0);
    if (U32(load<U8>(value10, 58)) & 1u) {
        value8 = load<U32>(value1, 1388);
        goto done1856;
    }
    store<U8>(value1, 0, 1u);
    value8 = load<U32>(value1, 1388);
    store<U32>(value8, 8, value10);
    store<U32>(value8, 16, 0u);
    value1 = load<U32>(value1, 1344);
    store<U64>(value8, 20, 0ull);
    store<U32>(value8, 16, value1);
    store<U64>(value8, 28, 0ull);
    store<U64>(value8, 36, 0ull);
    store<U64>(value8, 42, 0ull);
    store<U64>(value8, 56, 0ull);
    store<U64>((value8 + 64u), 0u, 0ull);
    store<U8>(value10, 58, (U32(load<U8>(value10, 58)) | 1u));
    value11 = load<U32>(value10, 0);
    value9 = load<U32>(value11, 384);
    store<U16>(value8, 12, value9);
    value5 = value8 + 8u;
    value1 = load<U32>(value11, 388);
    word0 = value1;
    value6 = value9 + 1u;
    word1 = value6;
    if (word0 >= word1) {
        value1 = load<U32>(value11, 392);
        goto done1858;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value6);
    value7 = load<U32>(value11, 392);
    value1 = allocblock((value2 << 2));
    value4 = copymemory(value1, value7, (value9 << 2));
    freeblock(value7);
    store<U32>(value11, 392, value4);
    store<U32>(value11, 388, value2);
done1858:;
    store<U32>((value1 + (value9 << 2)), 0u, value5);
    store<U32>(value11, 384, value6);
done1856:;
    recordwriters1608(frame, (value8 + 20u));
    goto repeat1442;
done1574:;
    value2 = load<U32>(value10, 0);
    if (U32(load<U8>(value10, 58)) & 1u) {
        value7 = load<U32>(value2, 1388) + 56u;
        goto done1861;
    }
    store<U8>(value2, 0, 1u);
    value4 = load<U32>(value2, 1388);
    store<U32>(value4, 8, value10);
    store<U32>(value4, 16, 0u);
    value1 = load<U32>(value2, 1344);
    store<U64>(value4, 20, 0ull);
    store<U32>(value4, 16, value1);
    store<U64>(value4, 28, 0ull);
    store<U64>(value4, 36, 0ull);
    store<U64>(value4, 42, 0ull);
    value7 = value4 + 56u;
    store<U64>(value7, 0, 0ull);
    store<U64>((value4 + 64u), 0u, 0ull);
    store<U8>(value10, 58, (U32(load<U8>(value10, 58)) | 1u));
    value11 = load<U32>(value10, 0);
    value9 = load<U32>(value11, 384);
    store<U16>(value4, 12, value9);
    value5 = value4 + 8u;
    value1 = load<U32>(value11, 388);
    word0 = value1;
    value8 = value9 + 1u;
    word1 = value8;
    if (word0 >= word1) {
        value1 = load<U32>(value11, 392);
        goto done1863;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value8);
    value6 = load<U32>(value11, 392);
    value1 = allocblock((value2 << 2));
    value4 = copymemory(value1, value6, (value9 << 2));
    freeblock(value6);
    store<U32>(value11, 392, value4);
    store<U32>(value11, 388, value2);
done1863:;
    store<U32>((value1 + (value9 << 2)), 0u, value5);
    store<U32>(value11, 384, value8);
    if (!reader.bitoffset()) {
        value1 = reader.position();
        goto done1861;
    }
    reader.setbitoffset(0u);
    value1 = reader.position() + 1u;
    reader.seek(value1);
done1861:;
    word0 = value7;
    value2 = value1 + 8u;
    word1 = value2;
    if (word1 <= reader.length()) {
        word1 = reader.data() + value1;
        value39 = load<F64>(word1, 0);
        reader.seek(value2);
        value40 = __builtin_fabs(value39);
        word4 = value40 >= __builtin_inf();
        word3 = value40 < 2.2250738585072014e-308;
        decimal1 = word3 ? 0.0 : (U32(value39 == value39) ? (word4 ? 0.0 : value39) : 0.0);
        goto done1867;
    }
    decimal1 = 0.0;
done1867:;
    store<F64>(word0, 0, decimal1);
    goto repeat1442;
done1573:;
    value2 = owners1544(value10);
    store<U8>(value2, 12, reader.readbyte());
    goto repeat1442;
done1572:;
    value11 = owners1065(value10);
    word0 = load<U32>(value11, 0);
    value8 = load<U32>(word0, 0);
    store<U32>(scratch14, 32, reader.readhandleat(reader.alignbyte()));
    value2 = scratch14 + 8u;
    bindreference(value2, value8, (scratch14 + 32u));
    value1 = load<U32>(value11, 16);
    value8 = value11 + 20u;
    value7 = load<U32>(value8, 0);
    value4 = value11 + 12u;
    word1 = value4;
    if (value2 != word1) {
        store<U32>(value1, 8, value7);
        store<U32>(load<U32>(value11, 20), 4u, value1);
        store<U32>(value11, 20, value4);
        value1 = load<U32>(scratch14, 12);
        store<U32>(value11, 12, load<U32>(scratch14, 8));
        if ((scratch14 + 8u) == value1) {
            store<U32>(value11, 16, value4);
            goto done1875;
        }
        store<U32>(value11, 16, value1);
        store<U32>(value11, 20, load<U32>(scratch14, 16));
        store<U32>(value1, 8, value4);
        value8 = load<U32>(scratch14, 16) + 4u;
    done1875:;
        store<U32>(value8, 0, value4);
        store<U32>(scratch14, 8, 0u);
        value1 = scratch14 + 8u;
        store<U32>(scratch14, 16, value1);
        store<U32>(scratch14, 12, value1);
        value7 = value1;
    }
    store<U32>(value1, 8, value7);
    store<U32>(load<U32>(scratch14, 16), 4u, value1);
    goto repeat1442;
done1571:;
    value1 = owners1065(value10);
    recordwriters2370((scratch14 + 8u), frame);
    store<U64>(value1, 24, load<U64>(scratch14, 8));
    value34 = load<U64>(scratch14, 16);
    store<U64>(scratch14, 16, 0ull);
    value2 = load<U32>(value1, 36);
    store<U64>(value1, 32, value34);
    if (!value2) goto done1877;
    value1 = load<U32>(value2, 4);
    store<U32>(value2, 4, (value1 - 1u));
    if (value1) goto done1877;
    word0 = value2;
    word1 = load<U32>(value2, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(value2);
done1877:;
    value2 = load<U32>(scratch14, 20);
    word0 = value2;
    if (!word0) goto repeat1442;
    value1 = load<U32>(value2, 4);
    store<U32>(value2, 4, (value1 - 1u));
    if (value1) goto repeat1442;
    word0 = value2;
    word1 = load<U32>(value2, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(value2);
    goto repeat1442;
done1570:;
    value4 = owners1065(value10);
    value2 = reader.alignbyte();
    value1 = 0u;
    value6 = 0u;
    if (value2 != reader.length()) {
        value6 = 1u;
        word0 = reader.data() + value2;
        value1 = U32(load<U8>(word0, 0)) & 1u;
    }
    reader.seek((value2 + value6));
    store<U8>(value4, 40, value1);
    goto repeat1442;
done1569:;
    value1 = load<U32>(value10, 0);
    if (U32(load<U8>(value10, 58)) & 8u) {
        value8 = load<U32>(value1, 1388);
        goto done1881;
    }
    store<U8>(value1, 1, 1u);
    value8 = load<U32>(value1, 1388);
    store<U32>(value8, 72, value10);
    store<U32>(value8, 80, 0u);
    value1 = load<U32>(value1, 1344);
    store<U64>(value8, 84, 0ull);
    store<U32>(value8, 80, value1);
    store<U64>(value8, 92, 0ull);
    store<U32>(value8, 100, 0u);
    store<U8>(value10, 58, (U32(load<U8>(value10, 58)) | 8u));
    value11 = load<U32>(value10, 0);
    value9 = load<U32>(value11, 532);
    store<U16>(value8, 76, value9);
    value5 = value8 + 72u;
    value1 = load<U32>(value11, 536);
    word0 = value1;
    value6 = value9 + 1u;
    word1 = value6;
    if (word0 >= word1) {
        value1 = load<U32>(value11, 540);
        goto done1883;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value6);
    value7 = load<U32>(value11, 540);
    value1 = allocblock((value2 << 2));
    value4 = copymemory(value1, value7, (value9 << 2));
    freeblock(value7);
    store<U32>(value11, 540, value4);
    store<U32>(value11, 536, value2);
done1883:;
    store<U32>((value1 + (value9 << 2)), 0u, value5);
    store<U32>(value11, 532, value6);
done1881:;
    recordwriters2369(frame, (value8 + 84u));
    goto repeat1442;
done1568:;
    value2 = load<U32>(value10, 0);
    if (U32(load<U8>(value10, 58)) & 8u) {
        value8 = load<U32>(value2, 1388);
        goto done1886;
    }
    store<U8>(value2, 1, 1u);
    value8 = load<U32>(value2, 1388);
    store<U32>(value8, 72, value10);
    store<U32>(value8, 80, 0u);
    value1 = load<U32>(value2, 1344);
    store<U64>(value8, 84, 0ull);
    store<U32>(value8, 80, value1);
    store<U64>(value8, 92, 0ull);
    store<U32>(value8, 100, 0u);
    store<U8>(value10, 58, (U32(load<U8>(value10, 58)) | 8u));
    value11 = load<U32>(value10, 0);
    value9 = load<U32>(value11, 532);
    store<U16>(value8, 76, value9);
    value5 = value8 + 72u;
    value1 = load<U32>(value11, 536);
    word0 = value1;
    value6 = value9 + 1u;
    word1 = value6;
    if (word0 >= word1) {
        value1 = load<U32>(value11, 540);
        goto done1888;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value6);
    value7 = load<U32>(value11, 540);
    value1 = allocblock((value2 << 2));
    value4 = copymemory(value1, value7, (value9 << 2));
    freeblock(value7);
    store<U32>(value11, 540, value4);
    store<U32>(value11, 536, value2);
done1888:;
    store<U32>((value1 + (value9 << 2)), 0u, value5);
    store<U32>(value11, 532, value6);
    if (!reader.bitoffset()) {
        value1 = reader.position();
        goto done1886;
    }
    reader.setbitoffset(0u);
    value1 = reader.position() + 1u;
    reader.seek(value1);
done1886:;
    word0 = value8;
    value2 = value1 + 8u;
    word1 = value2;
    if (word1 <= reader.length()) {
        word1 = reader.data() + value1;
        value39 = load<F64>(word1, 0);
        reader.seek(value2);
        value40 = __builtin_fabs(value39);
        word4 = value40 >= __builtin_inf();
        word3 = value40 < 2.2250738585072014e-308;
        decimal1 = word3 ? 0.0 : (U32(value39 == value39) ? (word4 ? 0.0 : value39) : 0.0);
        goto done1892;
    }
    decimal1 = 0.0;
done1892:;
    store<F64>(word0, 88, decimal1);
    goto repeat1442;
done1567:;
    value11 = owners729(value10);
    word0 = load<U32>(value11, 0);
    value8 = load<U32>(word0, 0);
    store<U32>(scratch14, 32, reader.readhandleat(reader.alignbyte()));
    value2 = scratch14 + 8u;
    bindreference(value2, value8, (scratch14 + 32u));
    value1 = load<U32>(value11, 16);
    value8 = value11 + 20u;
    value7 = load<U32>(value8, 0);
    value4 = value11 + 12u;
    word1 = value4;
    if (value2 != word1) {
        store<U32>(value1, 8, value7);
        store<U32>(load<U32>(value11, 20), 4u, value1);
        store<U32>(value11, 20, value4);
        value1 = load<U32>(scratch14, 12);
        store<U32>(value11, 12, load<U32>(scratch14, 8));
        if ((scratch14 + 8u) == value1) {
            store<U32>(value11, 16, value4);
            goto done1897;
        }
        store<U32>(value11, 16, value1);
        store<U32>(value11, 20, load<U32>(scratch14, 16));
        store<U32>(value1, 8, value4);
        value8 = load<U32>(scratch14, 16) + 4u;
    done1897:;
        store<U32>(value8, 0, value4);
        store<U32>(scratch14, 8, 0u);
        value1 = scratch14 + 8u;
        store<U32>(scratch14, 16, value1);
        store<U32>(scratch14, 12, value1);
        value7 = value1;
    }
    store<U32>(value1, 8, value7);
    store<U32>(load<U32>(scratch14, 16), 4u, value1);
    goto repeat1442;
done1566:;
    indirect2368(frame, (owners729(value10) + 24u));
    goto repeat1442;
done1565:;
    browserhooks971(frame, (owners729(value10) + 40u));
    goto repeat1442;
done1564:;
    value2 = owners729(value10);
    word0 = value2;
    if (!load<U8>(word0, 72)) {
        real0 = load<F32>(value2, 56);
        goto done1899;
    }
    value40 = clockms();
    real0 = load<F32>(value2, 56);
    value32 = load<F32>(value2, 60);
    decimal1 = (value40 - (load<F64>((value2 + 64u), 0u))) / 120.0;
    decimal1 = __builtin_wasm_max_f64(decimal1, 0.0);
    real0 = F32((((F64((real0 - value32))) * __builtin_wasm_min_f64(decimal1, 1.0)) + F64(value32)));
done1899:;
    value32 = real0;
    store<F32>(value2, 60, value32);
    store<F64>((value2 + 64u), 0u, clockms());
    if (!load<U8>(value2, 72)) {
        store<U8>(value2, 72, 1u);
    }
    store<F32>(value2, 56, reader.readfloat());
    goto repeat1442;
done1563:;
    value12 = owners729(value10);
    value11 = value12 + 80u;
    value6 = reader.data();
    value8 = reader.length();
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value5 = reader.position();
        value2 = value5 + 1u;
        reader.seek(value2);
        value1 = value5 + 2u;
        word0 = value1;
        if (word0 > value8) goto done1906;
        reader.seek(value1);
        value4 = load<S8>((value2 + value6), 0u);
        value2 = value4 & 127u;
        if (S32(value4) >= 0) goto done1907;
        if (value1 == value8) goto done1907;
        value9 = 0u;
        value7 = value5 + 3u;
        word0 = value7;
        if (word0 <= value8) goto done1909;
        value7 = value1;
        goto done1908;
    }
    value5 = reader.position();
    value1 = value5 + 1u;
    word0 = value1;
    if (word0 > value8) goto done1906;
    reader.seek(value1);
    value4 = load<S8>((value5 + value6), 0u);
    value2 = value4 & 127u;
    if (S32(value4) >= 0) goto done1907;
    if (value1 == value8) goto done1907;
    value9 = 0u;
    value5 = value5 + 2u;
    if (value8 < value5) {
        value5 = value1;
    } else {
        value9 = reader.varpayload(value6, value1, value5);
    }
    value2 = reader.appendvarbyte(value2, value9, 7);
    if (!reader.morevarbytes(value9)) goto done1907;
    if (value5 == value8) goto done1907;
    value9 = 0u;
    value7 = value5 + 1u;
    if (value8 < value7) {
        value7 = value5;
    } else {
        value9 = reader.varpayload(value6, value5, value7);
    }
    value2 = reader.appendvarbyte(value2, value9, 14);
    if (!reader.morevarbytes(value9)) goto done1907;
    if (value7 == value8) goto done1907;
    value5 = 0u;
    value9 = value7 + 1u;
    if (value8 < value9) {
        value9 = value7;
    } else {
        value5 = reader.varpayload(value6, value7, value9);
    }
    value2 = reader.appendvarbyte(value2, value5, 21);
    if (!reader.morevarbytes(value5)) goto done1907;
    if (value8 == value9) goto done1907;
    value1 = value9 + 1u;
    word1 = value1;
    if (value8 >= word1) {
        reader.seek(value1);
        word0 = load<U8>((value6 + value9), 0u);
        goto done1917;
    }
    word0 = 0u;
done1917:;
    value2 = (word0 << 28) | value2;
    goto done1907;
done1909:;
    reader.seek(value7);
    value9 = U32(load<U8>((value1 + value6), 0u));
done1908:;
    value2 = ((value9 & 127u) << 7) | value2;
    if (S32(S8(value9)) >= 0) goto done1907;
    if (value7 == value8) goto done1907;
    value9 = 0u;
    value5 = value7 + 1u;
    if (value8 < value5) {
        value5 = value7;
    } else {
        value9 = reader.varpayload(value6, value7, value5);
    }
    value2 = reader.appendvarbyte(value2, value9, 14);
    if (!reader.morevarbytes(value9)) goto done1907;
    if (value5 == value8) goto done1907;
    value7 = 0u;
    value9 = value5 + 1u;
    if (value8 < value9) {
        value9 = value5;
    } else {
        value7 = reader.varpayload(value6, value5, value9);
    }
    value2 = reader.appendvarbyte(value2, value7, 21);
    if (!reader.morevarbytes(value7)) goto done1907;
    if (value8 == value9) goto done1907;
    value1 = value9 + 1u;
    word1 = value1;
    if (value8 >= word1) {
        reader.seek(value1);
        word0 = load<U8>((value6 + value9), 0u);
        goto done1922;
    }
    word0 = 0u;
done1922:;
    value2 = (word0 << 28) | value2;
done1907:;
    if (!value2) goto done1906;
    value6 = load<U32>(value11, 0);
    word0 = value6;
    if (!(word0 < value2)) {
        goto done1443;
    done1906:;
        value4 = load<U32>(value12, 80);
        word0 = value4;
        if (!word0) goto done1923;
        value1 = 0u;
        value8 = load<U32>(value12, 88);
        value2 = value8;
        word0 = value2;
        value6 = value4 * 12u;
        value7 = value6 - 12u;
        value5 = (udiv(value7, 12u) + 1u) & 3u;
        if (value5) {
            do {
                value4 = load<U32>(value2, 4);
                store<U32>(value4, 8, load<U32>(value2, 8));
                store<U32>(load<U32>(value2, 8), 4u, value4);
                value2 = value2 + 12u;
                ++value1;
                word0 = value1;
            } while (word0 != value5);
        }
        if (value7 < 36u) goto done1923;
        value4 = value6 + value8;
        do {
            value1 = load<U32>(value2, 4);
            store<U32>(value1, 8, load<U32>(value2, 8));
            store<U32>(load<U32>(value2, 8), 4u, value1);
            value1 = load<U32>(value2, 16);
            store<U32>(value1, 8, load<U32>(value2, 20));
            store<U32>(load<U32>(value2, 20), 4u, value1);
            value1 = load<U32>(value2, 28);
            store<U32>(value1, 8, load<U32>(value2, 32));
            store<U32>(load<U32>(value2, 32), 4u, value1);
            value1 = load<U32>(value2, 40);
            store<U32>(value1, 8, load<U32>(value2, 44));
            store<U32>(load<U32>(value2, 44), 4u, value1);
            value2 = value2 + 48u;
            word0 = value2;
        } while (word0 != value4);
    done1923:;
        store<U32>(value11, 0, 0u);
        goto repeat1442;
    }
    do {
        owners2367(value11);
        value6 = load<U32>(value11, 0);
        word0 = value6;
    } while (word0 < value2);
    goto done1443;
done1562:;
    browserhooks2366(frame, (owners729(value10) + 104u));
    goto repeat1442;
done1561:;
    value2 = owners729(value10);
    word0 = value2;
    if (!load<U8>(word0, 152)) {
        real0 = load<F32>(value2, 136);
        goto done1928;
    }
    value40 = clockms();
    real0 = load<F32>(value2, 136);
    value32 = load<F32>(value2, 140);
    decimal1 = (value40 - load<F64>(value2, 144)) / 120.0;
    decimal1 = __builtin_wasm_max_f64(decimal1, 0.0);
    real0 = F32((((F64((real0 - value32))) * __builtin_wasm_min_f64(decimal1, 1.0)) + F64(value32)));
done1928:;
    value32 = real0;
    store<F32>(value2, 140, value32);
    store<F64>(value2, 144, clockms());
    if (!load<U8>(value2, 152)) {
        store<U8>(value2, 152, 1u);
    }
    store<F32>(value2, 136, reader.readfloat());
    goto repeat1442;
done1560:;
    value1 = owners729(value10);
    store<F32>(value1, 160, reader.readfloat());
    goto repeat1442;
done1559:;
    value2 = owners729(value10);
    store<U8>(value2, 164, reader.readbyte());
    goto repeat1442;
done1558:;
    value5 = owners900(value10);
    store<U16>(scratch14, 8, 0u);
    value1 = reader.alignbyte();
    value2 = reader.length() - value1;
    word0 = value2;
    if (word0 <= 1u) {
        value4 = scratch14 + 8u;
        word0 = fillmemory((value4 + value2), 0u, (2u - value2));
        word1 = reader.data() + value1;
        word0 = copymemory(value4, word1, value2);
        value8 = U32(load<U8>(scratch14, 9));
        goto done1942;
    }
    word1 = reader.data() + value1;
    value2 = load<U16>(word1, 0);
    store<U16>(scratch14, 8, value2);
    value8 = value2 >> 8;
    value2 = 2u;
done1942:;
    reader.seek((value1 + value2));
    store<U8>(scratch14, 9, (value8 & 3u));
    store<U16>(value5, 12, U32(load<U16>(scratch14, 8)));
    goto repeat1442;
done1557:;
    value7 = owners900(value10);
    if (!reader.readbit(entities::snapshotreader::rollover::resetfirst)) goto done1444;
    store<U16>(value7, 14, 0u);
    store<U8>(value7, 16, 1u);
    recordwriters1545(frame, (value7 + 14u));
    goto repeat1442;
done1556:;
    value1 = owners900(value10);
    store<F32>(value1, 20, reader.readfloat());
    goto repeat1442;
done1555:;
    value8 = owners900(value10) + 24u;
    value7 = 0u;
repeat1949:;
    value9 = reader.data();
    value11 = reader.length();
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value6 = 1u;
        value4 = reader.position();
        value1 = value4 + 1u;
        reader.seek(value1);
        value2 = value4 + 2u;
        word1 = value2;
        if (value11 < word1) {
            value2 = value1;
            goto done1950;
        }
        reader.seek(value2);
        value1 = load<S8>((value1 + value9), 0u);
        value6 = value1 & 127u;
        if (S32(value1) >= 0) goto done1951;
        if (value2 == value11) goto done1951;
        value5 = 0u;
        value4 = value4 + 3u;
        word0 = value4;
        if (word0 <= value11) goto done1953;
        value4 = value2;
        goto done1952;
    }
    value6 = 1u;
    value1 = reader.position();
    value2 = value1 + 1u;
    word1 = value2;
    if (value11 < word1) {
        value2 = value1;
        goto done1950;
    }
    reader.seek(value2);
    value4 = load<S8>((value1 + value9), 0u);
    value6 = value4 & 127u;
    if (S32(value4) >= 0) goto done1951;
    if (value2 == value11) goto done1951;
    value5 = 0u;
    value4 = value1 + 2u;
    if (value11 < value4) {
        value4 = value2;
    } else {
        value5 = reader.varpayload(value9, value2, value4);
    }
    value6 = reader.appendvarbyte(value6, value5, 7);
    if (!reader.morevarbytes(value5)) {
        value2 = value4;
        goto done1951;
    }
    if (value4 == value11) {
        value2 = value4;
        goto done1951;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    if (value11 < value2) {
        value2 = value4;
    } else {
        value5 = reader.varpayload(value9, value4, value2);
    }
    value6 = reader.appendvarbyte(value6, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1951;
    if (value2 == value11) goto done1951;
    value5 = 0u;
    value4 = value2 + 1u;
    if (value11 < value4) {
        value4 = value2;
    } else {
        value5 = reader.varpayload(value9, value2, value4);
    }
    value6 = reader.appendvarbyte(value6, value5, 21);
    if (!reader.morevarbytes(value5)) {
        value2 = value4;
        goto done1951;
    }
    if (value4 == value11) {
        value2 = value4;
        goto done1951;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    word1 = value2;
    if (value11 < word1) {
        value2 = value4;
        goto done1967;
    }
    reader.seek(value2);
    value5 = U32(load<U8>((value4 + value9), 0u));
done1967:;
    value6 = (value5 << 28) | value6;
    goto done1951;
done1953:;
    reader.seek(value4);
    value5 = U32(load<U8>((value2 + value9), 0u));
done1952:;
    value6 = ((value5 & 127u) << 7) | value6;
    if (S32(S8(value5)) >= 0) {
        value2 = value4;
        goto done1951;
    }
    if (value4 == value11) {
        value2 = value4;
        goto done1951;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    if (value11 < value2) {
        value2 = value4;
    } else {
        value5 = reader.varpayload(value9, value4, value2);
    }
    value6 = reader.appendvarbyte(value6, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1951;
    if (value2 == value11) goto done1951;
    value5 = 0u;
    value4 = value2 + 1u;
    if (value11 < value4) {
        value4 = value2;
    } else {
        value5 = reader.varpayload(value9, value2, value4);
    }
    value6 = reader.appendvarbyte(value6, value5, 21);
    if (!reader.morevarbytes(value5)) {
        value2 = value4;
        goto done1951;
    }
    if (value4 == value11) {
        value2 = value4;
        goto done1951;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    word1 = value2;
    if (value11 < word1) {
        value2 = value4;
        goto done1977;
    }
    reader.seek(value2);
    value5 = U32(load<U8>((value4 + value9), 0u));
done1977:;
    value6 = (value5 << 28) | value6;
done1951:;
    value6 = value6 ^ 1u;
    word0 = value6;
    if (!word0) goto repeat1442;
done1950:;
    value7 = value6 + value7;
    value4 = ((value7 * 20u) + value8) - 20u;
    if ((value2 + 1u) > value11) goto done1979;
    value1 = U32(load<U8>((value2 + value9), 0u));
    reader.setbitoffset(1u);
    if (!(value1 & 1u)) goto done1979;
    store<U64>(value4, 0, 0ull);
    store<U8>(value4, 16, 1u);
    store<U64>(value4, 8, 0ull);
    recordwriters2365((scratch14 + 8u), frame);
    store<U64>(value4, 8, load<U64>(scratch14, 16));
    store<U64>(value4, 0, load<U64>(scratch14, 8));
    goto repeat1949;
done1979:;
    if (!load<U8>(value4, 16)) goto repeat1949;
    store<U8>(value4, 16, 0u);
    goto repeat1949;
done1554:;
    value1 = owners900(value10);
    store<F32>(value1, 408, reader.readfloat());
    goto repeat1442;
done1553:;
    value11 = owners1238(value10);
    value5 = reader.alignbyte();
    value9 = reader.data();
    value2 = value9 + value5;
    value6 = value2;
    value8 = reader.length();
    if (value5 >= value8) goto done1985;
    value7 = value8 + value9;
    value1 = value5;
    do {
        value4 = value1 + 1u;
        if (!reader.readtextbyte(value9, value1)) goto done1985;
        ++value6;
        value1 = value4;
    } while (value1 != value8);
    value6 = value7;
done1985:;
    value7 = value6 - value2;
    word0 = value7;
    if (word0 >= 4294967280u) goto done1463;
    value1 = value7 <= 10u ? reader.shorttext(scratch14, value7) : reader.longtext(scratch14, value7);
    if (value2 == value6) goto done1989;
    value8 = 0u;
    value4 = (value6 - (value5 + value9)) & 7u;
    if (value4) {
        do {
            store<U8>(value1, 0, U32(load<U8>(value2, 0)));
            ++value1;
            ++value2;
            ++value8;
            word0 = value8;
        } while (word0 != value4);
    }
    if ((((value5 ^ 4294967295u) + value6) - value9) < 7u) goto done1989;
    do {
        store<U8>(value1, 0, U32(load<U8>(value2, 0)));
        store<U8>(value1, 1, U32(load<U8>(value2, 1)));
        store<U8>(value1, 2, U32(load<U8>(value2, 2)));
        store<U8>(value1, 3, U32(load<U8>(value2, 3)));
        store<U8>(value1, 4, U32(load<U8>(value2, 4)));
        store<U8>(value1, 5, U32(load<U8>(value2, 5)));
        store<U8>(value1, 6, U32(load<U8>(value2, 6)));
        store<U8>(value1, 7, U32(load<U8>(value2, 7)));
        value1 = value1 + 8u;
        value2 = value2 + 8u;
        word0 = value2;
    } while (word0 != value6);
done1989:;
    store<U8>(value1, 0, 0u);
    textview{value11, 12}.release();
    store<U64>(value11, 12, load<U64>(scratch14, 8));
    store<U32>(value11, 20, load<U32>(scratch14, 16));
    goto repeat1442;
done1552:;
    value11 = owners1238(value10);
    value5 = reader.alignbyte();
    value9 = reader.data();
    value2 = value9 + value5;
    value6 = value2;
    value8 = reader.length();
    if (value5 >= value8) goto done1996;
    value7 = value8 + value9;
    value1 = value5;
    do {
        value4 = value1 + 1u;
        if (!reader.readtextbyte(value9, value1)) goto done1996;
        ++value6;
        value1 = value4;
    } while (value1 != value8);
    value6 = value7;
done1996:;
    value7 = value6 - value2;
    word0 = value7;
    if (word0 >= 4294967280u) goto done1463;
    value1 = value7 <= 10u ? reader.shorttext(scratch14, value7) : reader.longtext(scratch14, value7);
    if (value2 == value6) goto done2000;
    value8 = 0u;
    value4 = (value6 - (value5 + value9)) & 7u;
    if (value4) {
        do {
            store<U8>(value1, 0, U32(load<U8>(value2, 0)));
            ++value1;
            ++value2;
            ++value8;
            word0 = value8;
        } while (word0 != value4);
    }
    if ((((value5 ^ 4294967295u) + value6) - value9) < 7u) goto done2000;
    do {
        store<U8>(value1, 0, U32(load<U8>(value2, 0)));
        store<U8>(value1, 1, U32(load<U8>(value2, 1)));
        store<U8>(value1, 2, U32(load<U8>(value2, 2)));
        store<U8>(value1, 3, U32(load<U8>(value2, 3)));
        store<U8>(value1, 4, U32(load<U8>(value2, 4)));
        store<U8>(value1, 5, U32(load<U8>(value2, 5)));
        store<U8>(value1, 6, U32(load<U8>(value2, 6)));
        store<U8>(value1, 7, U32(load<U8>(value2, 7)));
        value1 = value1 + 8u;
        value2 = value2 + 8u;
        word0 = value2;
    } while (word0 != value6);
done2000:;
    store<U8>(value1, 0, 0u);
    textview{value11, 24}.release();
    store<U64>(value11, 24, load<U64>(scratch14, 8));
    store<U32>(value11, 32, load<U32>(scratch14, 16));
    goto repeat1442;
done1551:;
    value2 = owners1542(value10);
    store<U8>(value2, 12, reader.readbyte());
    goto repeat1442;
done1550:;
    value1 = owners1237(value10);
    recordwriters856((scratch14 + 8u), frame);
    store<U16>(value1, 12, U32(load<U16>(scratch14, 8)));
    goto repeat1442;
done1549:;
    value4 = owners1237(value10);
    value2 = reader.alignbyte();
    value1 = 0u;
    value6 = 0u;
    if (value2 != reader.length()) {
        value6 = 1u;
        word0 = reader.data() + value2;
        value1 = U32(load<U8>(word0, 0)) & 3u;
    }
    reader.seek((value2 + value6));
    store<U8>(value4, 14, value1);
    goto repeat1442;
done1548:;
    value9 = owners783(value10) + entities::rosterlayout::handles;
    value7 = 0u;
repeat2011:;
    value11 = reader.data();
    value12 = reader.length();
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value8 = 1u;
        value4 = reader.position();
        value1 = value4 + 1u;
        reader.seek(value1);
        value2 = value4 + 2u;
        word1 = value2;
        if (value12 < word1) {
            value2 = value1;
            goto done2012;
        }
        reader.seek(value2);
        value1 = load<S8>((value1 + value11), 0u);
        value8 = value1 & 127u;
        if (S32(value1) >= 0) goto done2013;
        if (value2 == value12) goto done2013;
        value5 = 0u;
        value4 = value4 + 3u;
        word0 = value4;
        if (word0 <= value12) goto done2015;
        value4 = value2;
        goto done2014;
    }
    value8 = 1u;
    value1 = reader.position();
    value2 = value1 + 1u;
    word1 = value2;
    if (value12 < word1) {
        value2 = value1;
        goto done2012;
    }
    reader.seek(value2);
    value4 = load<S8>((value1 + value11), 0u);
    value8 = value4 & 127u;
    if (S32(value4) >= 0) goto done2013;
    if (value2 == value12) goto done2013;
    value5 = 0u;
    value4 = value1 + 2u;
    if (value12 < value4) {
        value4 = value2;
    } else {
        value5 = reader.varpayload(value11, value2, value4);
    }
    value8 = reader.appendvarbyte(value8, value5, 7);
    if (!reader.morevarbytes(value5)) {
        value2 = value4;
        goto done2013;
    }
    if (value4 == value12) {
        value2 = value4;
        goto done2013;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    if (value12 < value2) {
        value2 = value4;
    } else {
        value5 = reader.varpayload(value11, value4, value2);
    }
    value8 = reader.appendvarbyte(value8, value5, 14);
    if (!reader.morevarbytes(value5)) goto done2013;
    if (value2 == value12) goto done2013;
    value5 = 0u;
    value4 = value2 + 1u;
    if (value12 < value4) {
        value4 = value2;
    } else {
        value5 = reader.varpayload(value11, value2, value4);
    }
    value8 = reader.appendvarbyte(value8, value5, 21);
    if (!reader.morevarbytes(value5)) {
        value2 = value4;
        goto done2013;
    }
    if (value4 == value12) {
        value2 = value4;
        goto done2013;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    word1 = value2;
    if (value12 < word1) {
        value2 = value4;
        goto done2029;
    }
    reader.seek(value2);
    value5 = U32(load<U8>((value4 + value11), 0u));
done2029:;
    value8 = (value5 << 28) | value8;
    goto done2013;
done2015:;
    reader.seek(value4);
    value5 = U32(load<U8>((value2 + value11), 0u));
done2014:;
    value8 = ((value5 & 127u) << 7) | value8;
    if (S32(S8(value5)) >= 0) {
        value2 = value4;
        goto done2013;
    }
    if (value4 == value12) {
        value2 = value4;
        goto done2013;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    if (value12 < value2) {
        value2 = value4;
    } else {
        value5 = reader.varpayload(value11, value4, value2);
    }
    value8 = reader.appendvarbyte(value8, value5, 14);
    if (!reader.morevarbytes(value5)) goto done2013;
    if (value2 == value12) goto done2013;
    value5 = 0u;
    value4 = value2 + 1u;
    if (value12 < value4) {
        value4 = value2;
    } else {
        value5 = reader.varpayload(value11, value2, value4);
    }
    value8 = reader.appendvarbyte(value8, value5, 21);
    if (!reader.morevarbytes(value5)) {
        value2 = value4;
        goto done2013;
    }
    if (value4 == value12) {
        value2 = value4;
        goto done2013;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    word1 = value2;
    if (value12 < word1) {
        value2 = value4;
        goto done2039;
    }
    reader.seek(value2);
    value5 = U32(load<U8>((value4 + value11), 0u));
done2039:;
    value8 = (value5 << 28) | value8;
done2013:;
    value8 = value8 ^ 1u;
    word0 = value8;
    if (!word0) goto repeat1442;
done2012:;
    value7 = value7 + value8;
    store<U32>(((value7 << 2) + value9) - 4u, 0, reader.readcachedhandle(value2, value11, value12));
    goto repeat2011;
done1547:;
    value6 = owners783(value10);
    value8 = reader.data();
    value9 = reader.length();
    if (reader.bitoffset()) {
        value2 = 0u;
        reader.setbitoffset(0u);
        value7 = reader.position();
        value4 = value7 + 1u;
        reader.seek(value4);
        value1 = value7 + 2u;
        word0 = value1;
        if (word0 > value9) goto done2042;
        reader.seek(value1);
        value4 = load<S8>((value4 + value8), 0u);
        value2 = value4 & 127u;
        if (S32(value4) >= 0) goto done2042;
        if (value1 == value9) goto done2042;
        value5 = 0u;
        value7 = value7 + 3u;
        word0 = value7;
        if (word0 <= value9) goto done2044;
        value7 = value1;
        goto done2043;
    }
    value2 = 0u;
    value7 = reader.position();
    value1 = value7 + 1u;
    word0 = value1;
    if (word0 > value9) goto done2042;
    reader.seek(value1);
    value4 = load<S8>((value7 + value8), 0u);
    value2 = value4 & 127u;
    if (S32(value4) >= 0) goto done2042;
    if (value1 == value9) goto done2042;
    value5 = 0u;
    value4 = value7 + 2u;
    if (value9 < value4) {
        value4 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value4);
    }
    value2 = reader.appendvarbyte(value2, value5, 7);
    if (!reader.morevarbytes(value5)) goto done2042;
    if (value4 == value9) goto done2042;
    value5 = 0u;
    value7 = value4 + 1u;
    if (value9 < value7) {
        value7 = value4;
    } else {
        value5 = reader.varpayload(value8, value4, value7);
    }
    value2 = reader.appendvarbyte(value2, value5, 14);
    if (!reader.morevarbytes(value5)) goto done2042;
    if (value7 == value9) goto done2042;
    value4 = 0u;
    value5 = value7 + 1u;
    if (value9 < value5) {
        value5 = value7;
    } else {
        value4 = reader.varpayload(value8, value7, value5);
    }
    value2 = reader.appendvarbyte(value2, value4, 21);
    if (!reader.morevarbytes(value4)) goto done2042;
    if (value5 == value9) goto done2042;
    word0 = value6;
    value1 = value5 + 1u;
    word2 = value1;
    if (value9 >= word2) {
        reader.seek(value1);
        word1 = load<U8>((value5 + value8), 0u);
        goto done2052;
    }
    word1 = 0u;
done2052:;
    store<U32>(word0, 92, ((word1 << 28) | value2));
    goto repeat1442;
done2044:;
    reader.seek(value7);
    value5 = U32(load<U8>((value1 + value8), 0u));
done2043:;
    value2 = ((value5 & 127u) << 7) | value2;
    if (S32(S8(value5)) >= 0) goto done2042;
    if (value7 == value9) goto done2042;
    value5 = 0u;
    value4 = value7 + 1u;
    if (value9 < value4) {
        value4 = value7;
    } else {
        value5 = reader.varpayload(value8, value7, value4);
    }
    value2 = reader.appendvarbyte(value2, value5, 14);
    if (!reader.morevarbytes(value5)) goto done2042;
    if (value4 == value9) goto done2042;
    value7 = 0u;
    value5 = value4 + 1u;
    if (value9 < value5) {
        value5 = value4;
    } else {
        value7 = reader.varpayload(value8, value4, value5);
    }
    value2 = reader.appendvarbyte(value2, value7, 21);
    if (!reader.morevarbytes(value7)) goto done2042;
    if (value5 == value9) goto done2042;
    value1 = value5 + 1u;
    word1 = value1;
    if (value9 >= word1) {
        reader.seek(value1);
        word0 = load<U8>((value5 + value8), 0u);
        goto done2057;
    }
    word0 = 0u;
done2057:;
    value2 = (word0 << 28) | value2;
done2042:;
    store<U32>(value6, 92, value2);
    goto repeat1442;
done1546:;
    value11 = owners783(value10) + entities::rosterlayout::values;
    value17 = reader.length();
    value4 = U32(!reader.bitoffset());
    value5 = 0u;
repeat2058:;
    value6 = 1u;
    value12 = reader.data();
    if (!(value4 & 1u)) {
        reader.setbitoffset(0u);
        value7 = reader.position();
        value1 = value7 + 1u;
        reader.seek(value1);
        value2 = value7 + 2u;
        word1 = value2;
        if (value17 < word1) {
            value2 = value1;
            goto done2059;
        }
        reader.seek(value2);
        value1 = load<S8>((value1 + value12), 0u);
        value6 = value1 & 127u;
        if (S32(value1) >= 0) goto done2060;
        if (value2 == value17) goto done2060;
        value4 = 0u;
        value7 = value7 + 3u;
        word0 = value7;
        if (word0 <= value17) goto done2062;
        value7 = value2;
        goto done2061;
    }
    value1 = reader.position();
    value2 = value1 + 1u;
    word1 = value2;
    if (value17 < word1) {
        value2 = value1;
        goto done2059;
    }
    reader.seek(value2);
    value4 = load<S8>((value1 + value12), 0u);
    value6 = value4 & 127u;
    if (S32(value4) >= 0) goto done2060;
    if (value2 == value17) goto done2060;
    value4 = 0u;
    value7 = value1 + 2u;
    if (value17 < value7) {
        value7 = value2;
    } else {
        value4 = reader.varpayload(value12, value2, value7);
    }
    value6 = reader.appendvarbyte(value6, value4, 7);
    if (!reader.morevarbytes(value4)) {
        value2 = value7;
        goto done2060;
    }
    if (value7 == value17) {
        value2 = value7;
        goto done2060;
    }
    value4 = 0u;
    value2 = value7 + 1u;
    if (value17 < value2) {
        value2 = value7;
    } else {
        value4 = reader.varpayload(value12, value7, value2);
    }
    value6 = reader.appendvarbyte(value6, value4, 14);
    if (!reader.morevarbytes(value4)) goto done2060;
    if (value2 == value17) goto done2060;
    value4 = 0u;
    value7 = value2 + 1u;
    if (value17 < value7) {
        value7 = value2;
    } else {
        value4 = reader.varpayload(value12, value2, value7);
    }
    value6 = reader.appendvarbyte(value6, value4, 21);
    if (!reader.morevarbytes(value4)) {
        value2 = value7;
        goto done2060;
    }
    if (value7 == value17) {
        value2 = value7;
        goto done2060;
    }
    value4 = 0u;
    value2 = value7 + 1u;
    word1 = value2;
    if (value17 < word1) {
        value2 = value7;
        goto done2076;
    }
    reader.seek(value2);
    value4 = U32(load<U8>((value7 + value12), 0u));
done2076:;
    value6 = (value4 << 28) | value6;
    goto done2060;
done2062:;
    reader.seek(value7);
    value4 = U32(load<U8>((value2 + value12), 0u));
done2061:;
    value6 = ((value4 & 127u) << 7) | value6;
    if (S32(S8(value4)) >= 0) {
        value2 = value7;
        goto done2060;
    }
    if (value7 == value17) {
        value2 = value7;
        goto done2060;
    }
    value4 = 0u;
    value2 = value7 + 1u;
    if (value17 < value2) {
        value2 = value7;
    } else {
        value4 = reader.varpayload(value12, value7, value2);
    }
    value6 = reader.appendvarbyte(value6, value4, 14);
    if (!reader.morevarbytes(value4)) goto done2060;
    if (value2 == value17) goto done2060;
    value4 = 0u;
    value7 = value2 + 1u;
    if (value17 < value7) {
        value7 = value2;
    } else {
        value4 = reader.varpayload(value12, value2, value7);
    }
    value6 = reader.appendvarbyte(value6, value4, 21);
    if (!reader.morevarbytes(value4)) {
        value2 = value7;
        goto done2060;
    }
    if (value7 == value17) {
        value2 = value7;
        goto done2060;
    }
    value4 = 0u;
    value2 = value7 + 1u;
    word1 = value2;
    if (value17 < word1) {
        value2 = value7;
        goto done2086;
    }
    reader.seek(value2);
    value4 = U32(load<U8>((value7 + value12), 0u));
done2086:;
    value6 = (value4 << 28) | value6;
done2060:;
    value6 = value6 ^ 1u;
    word0 = value6;
    if (!word0) goto repeat1442;
done2059:;
    value5 = value5 + value6;
    value9 = ((value5 << 2) + value11) - 4u;
    value4 = 1u;
    value6 = 0u;
    value1 = value2 + 1u;
    word0 = value1;
    if (word0 > value17) goto done2088;
    reader.seek(value1);
    value7 = load<S8>((value2 + value12), 0u);
    value6 = value7 & 127u;
    if (S32(value7) >= 0) goto done2088;
    if (value1 == value17) goto done2088;
    value8 = 0u;
    value2 = value2 + 2u;
    if (value17 < value2) {
        value2 = value1;
    } else {
        value8 = reader.varpayload(value12, value1, value2);
    }
    value6 = reader.appendvarbyte(value6, value8, 7);
    if (!reader.morevarbytes(value8)) goto done2088;
    if (value2 == value17) goto done2088;
    value8 = 0u;
    value7 = value2 + 1u;
    if (value17 < value7) {
        value7 = value2;
    } else {
        value8 = reader.varpayload(value12, value2, value7);
    }
    value6 = reader.appendvarbyte(value6, value8, 14);
    if (!reader.morevarbytes(value8)) goto done2088;
    if (value7 == value17) goto done2088;
    value2 = 0u;
    value8 = value7 + 1u;
    if (value17 < value8) {
        value8 = value7;
    } else {
        value2 = reader.varpayload(value12, value7, value8);
    }
    value6 = reader.appendvarbyte(value6, value2, 21);
    if (!reader.morevarbytes(value2)) goto done2088;
    if (value8 == value17) goto done2088;
    value1 = value8 + 1u;
    word1 = value1;
    if (value17 >= word1) {
        reader.seek(value1);
        word0 = load<U8>((value8 + value12), 0u);
        goto done2095;
    }
    word0 = 0u;
done2095:;
    value6 = (word0 << 28) | value6;
done2088:;
    store<U32>(value9, 0, value6);
    goto repeat2058;
done1545:;
    value2 = owners783(value10);
    store<U8>(value2, 176, reader.readbyte());
    goto repeat1442;
done1544:;
    value6 = owners783(value10);
    value8 = reader.data();
    value9 = reader.length();
    if (reader.bitoffset()) {
        value2 = 0u;
        reader.setbitoffset(0u);
        value7 = reader.position();
        value4 = value7 + 1u;
        reader.seek(value4);
        value1 = value7 + 2u;
        word0 = value1;
        if (word0 > value9) goto done2099;
        reader.seek(value1);
        value4 = load<S8>((value4 + value8), 0u);
        value2 = value4 & 127u;
        if (S32(value4) >= 0) goto done2099;
        if (value1 == value9) goto done2099;
        value5 = 0u;
        value7 = value7 + 3u;
        word0 = value7;
        if (word0 <= value9) goto done2101;
        value7 = value1;
        goto done2100;
    }
    value2 = 0u;
    value7 = reader.position();
    value1 = value7 + 1u;
    word0 = value1;
    if (word0 > value9) goto done2099;
    reader.seek(value1);
    value4 = load<S8>((value7 + value8), 0u);
    value2 = value4 & 127u;
    if (S32(value4) >= 0) goto done2099;
    if (value1 == value9) goto done2099;
    value5 = 0u;
    value4 = value7 + 2u;
    if (value9 < value4) {
        value4 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value4);
    }
    value2 = reader.appendvarbyte(value2, value5, 7);
    if (!reader.morevarbytes(value5)) goto done2099;
    if (value4 == value9) goto done2099;
    value5 = 0u;
    value7 = value4 + 1u;
    if (value9 < value7) {
        value7 = value4;
    } else {
        value5 = reader.varpayload(value8, value4, value7);
    }
    value2 = reader.appendvarbyte(value2, value5, 14);
    if (!reader.morevarbytes(value5)) goto done2099;
    if (value7 == value9) goto done2099;
    value4 = 0u;
    value5 = value7 + 1u;
    if (value9 < value5) {
        value5 = value7;
    } else {
        value4 = reader.varpayload(value8, value7, value5);
    }
    value2 = reader.appendvarbyte(value2, value4, 21);
    if (!reader.morevarbytes(value4)) goto done2099;
    if (value5 == value9) goto done2099;
    word0 = value6;
    value1 = value5 + 1u;
    word2 = value1;
    if (value9 >= word2) {
        reader.seek(value1);
        word1 = load<U8>((value5 + value8), 0u);
        goto done2109;
    }
    word1 = 0u;
done2109:;
    store<U32>(word0, 180, ((word1 << 28) | value2));
    goto repeat1442;
done2101:;
    reader.seek(value7);
    value5 = U32(load<U8>((value1 + value8), 0u));
done2100:;
    value2 = ((value5 & 127u) << 7) | value2;
    if (S32(S8(value5)) >= 0) goto done2099;
    if (value7 == value9) goto done2099;
    value5 = 0u;
    value4 = value7 + 1u;
    if (value9 < value4) {
        value4 = value7;
    } else {
        value5 = reader.varpayload(value8, value7, value4);
    }
    value2 = reader.appendvarbyte(value2, value5, 14);
    if (!reader.morevarbytes(value5)) goto done2099;
    if (value4 == value9) goto done2099;
    value7 = 0u;
    value5 = value4 + 1u;
    if (value9 < value5) {
        value5 = value4;
    } else {
        value7 = reader.varpayload(value8, value4, value5);
    }
    value2 = reader.appendvarbyte(value2, value7, 21);
    if (!reader.morevarbytes(value7)) goto done2099;
    if (value5 == value9) goto done2099;
    value1 = value5 + 1u;
    word1 = value1;
    if (value9 >= word1) {
        reader.seek(value1);
        word0 = load<U8>((value5 + value8), 0u);
        goto done2114;
    }
    word0 = 0u;
done2114:;
    value2 = (word0 << 28) | value2;
done2099:;
    store<U32>(value6, 180, value2);
    goto repeat1442;
done1543:;
    value6 = owners783(value10);
    value8 = reader.data();
    value9 = reader.length();
    if (reader.bitoffset()) {
        value2 = 0u;
        reader.setbitoffset(0u);
        value7 = reader.position();
        value4 = value7 + 1u;
        reader.seek(value4);
        value1 = value7 + 2u;
        word0 = value1;
        if (word0 > value9) goto done2115;
        reader.seek(value1);
        value4 = load<S8>((value4 + value8), 0u);
        value2 = value4 & 127u;
        if (S32(value4) >= 0) goto done2115;
        if (value1 == value9) goto done2115;
        value5 = 0u;
        value7 = value7 + 3u;
        word0 = value7;
        if (word0 <= value9) goto done2117;
        value7 = value1;
        goto done2116;
    }
    value2 = 0u;
    value7 = reader.position();
    value1 = value7 + 1u;
    word0 = value1;
    if (word0 > value9) goto done2115;
    reader.seek(value1);
    value4 = load<S8>((value7 + value8), 0u);
    value2 = value4 & 127u;
    if (S32(value4) >= 0) goto done2115;
    if (value1 == value9) goto done2115;
    value5 = 0u;
    value4 = value7 + 2u;
    if (value9 < value4) {
        value4 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value4);
    }
    value2 = reader.appendvarbyte(value2, value5, 7);
    if (!reader.morevarbytes(value5)) goto done2115;
    if (value4 == value9) goto done2115;
    value5 = 0u;
    value7 = value4 + 1u;
    if (value9 < value7) {
        value7 = value4;
    } else {
        value5 = reader.varpayload(value8, value4, value7);
    }
    value2 = reader.appendvarbyte(value2, value5, 14);
    if (!reader.morevarbytes(value5)) goto done2115;
    if (value7 == value9) goto done2115;
    value4 = 0u;
    value5 = value7 + 1u;
    if (value9 < value5) {
        value5 = value7;
    } else {
        value4 = reader.varpayload(value8, value7, value5);
    }
    value2 = reader.appendvarbyte(value2, value4, 21);
    if (!reader.morevarbytes(value4)) goto done2115;
    if (value5 == value9) goto done2115;
    word0 = value6;
    value1 = value5 + 1u;
    word2 = value1;
    if (value9 >= word2) {
        reader.seek(value1);
        word1 = load<U8>((value5 + value8), 0u);
        goto done2125;
    }
    word1 = 0u;
done2125:;
    store<U32>(word0, 184, ((word1 << 28) | value2));
    goto repeat1442;
done2117:;
    reader.seek(value7);
    value5 = U32(load<U8>((value1 + value8), 0u));
done2116:;
    value2 = ((value5 & 127u) << 7) | value2;
    if (S32(S8(value5)) >= 0) goto done2115;
    if (value7 == value9) goto done2115;
    value5 = 0u;
    value4 = value7 + 1u;
    if (value9 < value4) {
        value4 = value7;
    } else {
        value5 = reader.varpayload(value8, value7, value4);
    }
    value2 = reader.appendvarbyte(value2, value5, 14);
    if (!reader.morevarbytes(value5)) goto done2115;
    if (value4 == value9) goto done2115;
    value7 = 0u;
    value5 = value4 + 1u;
    if (value9 < value5) {
        value5 = value4;
    } else {
        value7 = reader.varpayload(value8, value4, value5);
    }
    value2 = reader.appendvarbyte(value2, value7, 21);
    if (!reader.morevarbytes(value7)) goto done2115;
    if (value5 == value9) goto done2115;
    value1 = value5 + 1u;
    word1 = value1;
    if (value9 >= word1) {
        reader.seek(value1);
        word0 = load<U8>((value5 + value8), 0u);
        goto done2130;
    }
    word0 = 0u;
done2130:;
    value2 = (word0 << 28) | value2;
done2115:;
    store<U32>(value6, 184, value2);
    goto repeat1442;
done1542:;
    value11 = owners783(value10) + entities::rosterlayout::texts;
    value17 = 0u;
repeat2131:;
    value12 = reader.data();
    value8 = reader.length();
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value9 = 1u;
        value4 = reader.position();
        value1 = value4 + 1u;
        reader.seek(value1);
        value5 = value4 + 2u;
        word1 = value5;
        if (value8 < word1) {
            value5 = value1;
            goto done2132;
        }
        reader.seek(value5);
        value1 = load<S8>((value1 + value12), 0u);
        value2 = value1 & 127u;
        if (S32(value1) >= 0) goto done2133;
        if (value5 == value8) goto done2133;
        value6 = 0u;
        value1 = value4 + 3u;
        word0 = value1;
        if (word0 <= value8) goto done2135;
        value1 = value5;
        goto done2134;
    }
    value9 = 1u;
    value1 = reader.position();
    value5 = value1 + 1u;
    word1 = value5;
    if (value8 < word1) {
        value5 = value1;
        goto done2132;
    }
    reader.seek(value5);
    value4 = load<S8>((value1 + value12), 0u);
    value2 = value4 & 127u;
    if (S32(value4) >= 0) goto done2133;
    if (value5 == value8) goto done2133;
    value6 = 0u;
    value1 = value1 + 2u;
    if (value8 < value1) {
        value1 = value5;
    } else {
        value6 = reader.varpayload(value12, value5, value1);
    }
    value2 = reader.appendvarbyte(value2, value6, 7);
    if (!reader.morevarbytes(value6)) {
        value5 = value1;
        goto done2133;
    }
    if (value1 == value8) {
        value5 = value1;
        goto done2133;
    }
    value6 = 0u;
    value5 = value1 + 1u;
    if (value8 < value5) {
        value5 = value1;
    } else {
        value6 = reader.varpayload(value12, value1, value5);
    }
    value2 = reader.appendvarbyte(value2, value6, 14);
    if (!reader.morevarbytes(value6)) goto done2133;
    if (value5 == value8) goto done2133;
    value6 = 0u;
    value1 = value5 + 1u;
    if (value8 < value1) {
        value1 = value5;
    } else {
        value6 = reader.varpayload(value12, value5, value1);
    }
    value2 = reader.appendvarbyte(value2, value6, 21);
    if (!reader.morevarbytes(value6)) {
        value5 = value1;
        goto done2133;
    }
    if (value1 == value8) {
        value5 = value1;
        goto done2133;
    }
    value6 = 0u;
    value5 = value1 + 1u;
    word1 = value5;
    if (value8 < word1) {
        value5 = value1;
        goto done2149;
    }
    reader.seek(value5);
    value6 = U32(load<U8>((value1 + value12), 0u));
done2149:;
    value2 = (value6 << 28) | value2;
    goto done2133;
done2135:;
    reader.seek(value1);
    value6 = U32(load<U8>((value5 + value12), 0u));
done2134:;
    value2 = ((value6 & 127u) << 7) | value2;
    if (S32(S8(value6)) >= 0) {
        value5 = value1;
        goto done2133;
    }
    if (value1 == value8) {
        value5 = value1;
        goto done2133;
    }
    value6 = 0u;
    value5 = value1 + 1u;
    if (value8 < value5) {
        value5 = value1;
    } else {
        value6 = reader.varpayload(value12, value1, value5);
    }
    value2 = reader.appendvarbyte(value2, value6, 14);
    if (!reader.morevarbytes(value6)) goto done2133;
    if (value5 == value8) goto done2133;
    value6 = 0u;
    value1 = value5 + 1u;
    if (value8 < value1) {
        value1 = value5;
    } else {
        value6 = reader.varpayload(value12, value5, value1);
    }
    value2 = reader.appendvarbyte(value2, value6, 21);
    if (!reader.morevarbytes(value6)) {
        value5 = value1;
        goto done2133;
    }
    if (value1 == value8) {
        value5 = value1;
        goto done2133;
    }
    value6 = 0u;
    value5 = value1 + 1u;
    word1 = value5;
    if (value8 < word1) {
        value5 = value1;
        goto done2159;
    }
    reader.seek(value5);
    value6 = U32(load<U8>((value1 + value12), 0u));
done2159:;
    value2 = (value6 << 28) | value2;
done2133:;
    value9 = value2 ^ 1u;
    word0 = value9;
    if (!word0) goto repeat1442;
done2132:;
    value2 = value5 + value12;
    value6 = value2;
    if (value5 >= value8) goto done2161;
    value7 = value8 + value12;
    value1 = value5;
    do {
        value4 = value1 + 1u;
        if (!reader.readtextbyte(value12, value1)) goto done2161;
        ++value6;
        value1 = value4;
    } while (value1 != value8);
    value6 = value7;
done2161:;
    value8 = value6 - value2;
    word0 = value8;
    if (word0 >= 4294967280u) goto done1463;
    value17 = value9 + value17;
    value7 = (value17 * 12u) + value11;
    value1 = value8 <= 10u ? reader.shorttext(scratch14, value8) : reader.longtext(scratch14, value8);
    value7 = value7 - 12u;
    if (value2 == value6) goto done2165;
    value8 = 0u;
    value4 = (value6 - (value5 + value12)) & 7u;
    if (value4) {
        do {
            store<U8>(value1, 0, U32(load<U8>(value2, 0)));
            ++value1;
            ++value2;
            ++value8;
            word0 = value8;
        } while (word0 != value4);
    }
    if ((((value5 ^ 4294967295u) + value6) - value12) < 7u) goto done2165;
    do {
        store<U8>(value1, 0, U32(load<U8>(value2, 0)));
        store<U8>(value1, 1, U32(load<U8>(value2, 1)));
        store<U8>(value1, 2, U32(load<U8>(value2, 2)));
        store<U8>(value1, 3, U32(load<U8>(value2, 3)));
        store<U8>(value1, 4, U32(load<U8>(value2, 4)));
        store<U8>(value1, 5, U32(load<U8>(value2, 5)));
        store<U8>(value1, 6, U32(load<U8>(value2, 6)));
        store<U8>(value1, 7, U32(load<U8>(value2, 7)));
        value1 = value1 + 8u;
        value2 = value2 + 8u;
        word0 = value2;
    } while (word0 != value6);
done2165:;
    store<U8>(value1, 0, 0u);
    textview{value7}.release();
    store<U64>(value7, 0, load<U64>(scratch14, 8));
    store<U32>(value7, 8, load<U32>(scratch14, 16));
    goto repeat2131;
done1541:;
    value7 = owners1541(value10);
    value8 = reader.alignbyte();
    value4 = 0u;
    value6 = value8 + 1u;
    word0 = value6;
    value5 = reader.length();
    word1 = value5;
    if (word0 > word1) {
        value2 = value6;
        value6 = value8;
        word0 = 0u;
        goto done2172;
    }
    reader.seek(value6);
    value2 = value8 + 2u;
    word0 = reader.data() + value8;
    word0 = load<U8>(word0, 0);
done2172:;
    value1 = word0;
    if (value2 > value5) {
        value8 = value2;
        value2 = value6;
        goto done2174;
    }
    reader.seek(value2);
    value8 = value2 + 1u;
    word0 = reader.data() + value6;
    value4 = U32(load<U8>(word0, 0));
done2174:;
    value6 = 0u;
    if (value5 >= value8) {
        reader.seek(value8);
        word0 = reader.data() + value2;
        value6 = U32(load<U8>(word0, 0));
    }
    store<U8>(value7, 12, value1);
    store<U8>(value7, 14, value6);
    store<U8>(value7, 13, value4);
    goto repeat1442;
done1540:;
    value2 = load<U32>(value10, 0);
    if (U32(load<U8>(value10, 59)) & 16u) {
        value7 = load<U32>(value2, 1388) + 492u;
        goto done2177;
    }
    store<U8>(value2, 3, 1u);
    value4 = load<U32>(value2, 1388);
    store<U32>(value4, 480, value10);
    store<U32>(value4, 488, 0u);
    value1 = load<U32>(value2, 1344);
    store<U32>(value4, 496, 0u);
    value7 = value4 + 492u;
    store<U8>(value7, 0, 0u);
    store<U32>(value4, 488, value1);
    store<U8>(value10, 59, (U32(load<U8>(value10, 59)) | 16u));
    value11 = load<U32>(value10, 0);
    value9 = load<U32>(value11, 960);
    store<U16>(value4, 484, value9);
    value5 = value4 + 480u;
    value1 = load<U32>(value11, 964);
    word0 = value1;
    value8 = value9 + 1u;
    word1 = value8;
    if (word0 >= word1) {
        value1 = load<U32>(value11, 968);
        goto done2179;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value8);
    value6 = load<U32>(value11, 968);
    value1 = allocblock((value2 << 2));
    value4 = copymemory(value1, value6, (value9 << 2));
    freeblock(value6);
    store<U32>(value11, 968, value4);
    store<U32>(value11, 964, value2);
done2179:;
    store<U32>((value1 + (value9 << 2)), 0u, value5);
    store<U32>(value11, 960, value8);
    if (!reader.bitoffset()) {
        value1 = reader.position();
        goto done2177;
    }
    reader.setbitoffset(0u);
    value1 = reader.position() + 1u;
    reader.seek(value1);
done2177:;
    value2 = 0u;
    value6 = 0u;
    if (value1 != reader.length()) {
        value6 = 1u;
        word0 = reader.data() + value1;
        value2 = U32(load<U8>(word0, 0)) & 1u;
    }
    reader.seek((value1 + value6));
    store<U8>(value7, 0, value2);
    goto repeat1442;
done1539:;
    value11 = owners682(value10) + 32u;
    value17 = 0u;
repeat2184:;
    value12 = reader.data();
    value8 = reader.length();
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value9 = 1u;
        value4 = reader.position();
        value1 = value4 + 1u;
        reader.seek(value1);
        value5 = value4 + 2u;
        word1 = value5;
        if (value8 < word1) {
            value5 = value1;
            goto done2185;
        }
        reader.seek(value5);
        value1 = load<S8>((value1 + value12), 0u);
        value2 = value1 & 127u;
        if (S32(value1) >= 0) goto done2186;
        if (value5 == value8) goto done2186;
        value6 = 0u;
        value1 = value4 + 3u;
        word0 = value1;
        if (word0 <= value8) goto done2188;
        value1 = value5;
        goto done2187;
    }
    value9 = 1u;
    value1 = reader.position();
    value5 = value1 + 1u;
    word1 = value5;
    if (value8 < word1) {
        value5 = value1;
        goto done2185;
    }
    reader.seek(value5);
    value4 = load<S8>((value1 + value12), 0u);
    value2 = value4 & 127u;
    if (S32(value4) >= 0) goto done2186;
    if (value5 == value8) goto done2186;
    value6 = 0u;
    value1 = value1 + 2u;
    if (value8 < value1) {
        value1 = value5;
    } else {
        value6 = reader.varpayload(value12, value5, value1);
    }
    value2 = reader.appendvarbyte(value2, value6, 7);
    if (!reader.morevarbytes(value6)) {
        value5 = value1;
        goto done2186;
    }
    if (value1 == value8) {
        value5 = value1;
        goto done2186;
    }
    value6 = 0u;
    value5 = value1 + 1u;
    if (value8 < value5) {
        value5 = value1;
    } else {
        value6 = reader.varpayload(value12, value1, value5);
    }
    value2 = reader.appendvarbyte(value2, value6, 14);
    if (!reader.morevarbytes(value6)) goto done2186;
    if (value5 == value8) goto done2186;
    value6 = 0u;
    value1 = value5 + 1u;
    if (value8 < value1) {
        value1 = value5;
    } else {
        value6 = reader.varpayload(value12, value5, value1);
    }
    value2 = reader.appendvarbyte(value2, value6, 21);
    if (!reader.morevarbytes(value6)) {
        value5 = value1;
        goto done2186;
    }
    if (value1 == value8) {
        value5 = value1;
        goto done2186;
    }
    value6 = 0u;
    value5 = value1 + 1u;
    word1 = value5;
    if (value8 < word1) {
        value5 = value1;
        goto done2202;
    }
    reader.seek(value5);
    value6 = U32(load<U8>((value1 + value12), 0u));
done2202:;
    value2 = (value6 << 28) | value2;
    goto done2186;
done2188:;
    reader.seek(value1);
    value6 = U32(load<U8>((value5 + value12), 0u));
done2187:;
    value2 = ((value6 & 127u) << 7) | value2;
    if (S32(S8(value6)) >= 0) {
        value5 = value1;
        goto done2186;
    }
    if (value1 == value8) {
        value5 = value1;
        goto done2186;
    }
    value6 = 0u;
    value5 = value1 + 1u;
    if (value8 < value5) {
        value5 = value1;
    } else {
        value6 = reader.varpayload(value12, value1, value5);
    }
    value2 = reader.appendvarbyte(value2, value6, 14);
    if (!reader.morevarbytes(value6)) goto done2186;
    if (value5 == value8) goto done2186;
    value6 = 0u;
    value1 = value5 + 1u;
    if (value8 < value1) {
        value1 = value5;
    } else {
        value6 = reader.varpayload(value12, value5, value1);
    }
    value2 = reader.appendvarbyte(value2, value6, 21);
    if (!reader.morevarbytes(value6)) {
        value5 = value1;
        goto done2186;
    }
    if (value1 == value8) {
        value5 = value1;
        goto done2186;
    }
    value6 = 0u;
    value5 = value1 + 1u;
    word1 = value5;
    if (value8 < word1) {
        value5 = value1;
        goto done2212;
    }
    reader.seek(value5);
    value6 = U32(load<U8>((value1 + value12), 0u));
done2212:;
    value2 = (value6 << 28) | value2;
done2186:;
    value9 = value2 ^ 1u;
    word0 = value9;
    if (!word0) goto repeat1442;
done2185:;
    value2 = value5 + value12;
    value6 = value2;
    if (value5 >= value8) goto done2214;
    value7 = value8 + value12;
    value1 = value5;
    do {
        value4 = value1 + 1u;
        if (!reader.readtextbyte(value12, value1)) goto done2214;
        ++value6;
        value1 = value4;
    } while (value1 != value8);
    value6 = value7;
done2214:;
    value8 = value6 - value2;
    word0 = value8;
    if (word0 >= 4294967280u) goto done1463;
    value17 = value9 + value17;
    value7 = (value17 * 12u) + value11;
    value1 = value8 <= 10u ? reader.shorttext(scratch14, value8) : reader.longtext(scratch14, value8);
    value7 = value7 - 12u;
    if (value2 == value6) goto done2218;
    value8 = 0u;
    value4 = (value6 - (value5 + value12)) & 7u;
    if (value4) {
        do {
            store<U8>(value1, 0, U32(load<U8>(value2, 0)));
            ++value1;
            ++value2;
            ++value8;
            word0 = value8;
        } while (word0 != value4);
    }
    if ((((value5 ^ 4294967295u) + value6) - value12) < 7u) goto done2218;
    do {
        store<U8>(value1, 0, U32(load<U8>(value2, 0)));
        store<U8>(value1, 1, U32(load<U8>(value2, 1)));
        store<U8>(value1, 2, U32(load<U8>(value2, 2)));
        store<U8>(value1, 3, U32(load<U8>(value2, 3)));
        store<U8>(value1, 4, U32(load<U8>(value2, 4)));
        store<U8>(value1, 5, U32(load<U8>(value2, 5)));
        store<U8>(value1, 6, U32(load<U8>(value2, 6)));
        store<U8>(value1, 7, U32(load<U8>(value2, 7)));
        value1 = value1 + 8u;
        value2 = value2 + 8u;
        word0 = value2;
    } while (word0 != value6);
done2218:;
    store<U8>(value1, 0, 0u);
    textview{value7}.release();
    store<U64>(value7, 0, load<U64>(scratch14, 8));
    store<U32>(value7, 8, load<U32>(scratch14, 16));
    goto repeat2184;
done1538:;
    value9 = owners682(value10) + 1632u;
    value7 = 0u;
repeat2223:;
    value11 = reader.data();
    value12 = reader.length();
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value8 = 1u;
        value4 = reader.position();
        value1 = value4 + 1u;
        reader.seek(value1);
        value2 = value4 + 2u;
        word1 = value2;
        if (value12 < word1) {
            value2 = value1;
            goto done2224;
        }
        reader.seek(value2);
        value1 = load<S8>((value1 + value11), 0u);
        value8 = value1 & 127u;
        if (S32(value1) >= 0) goto done2225;
        if (value2 == value12) goto done2225;
        value5 = 0u;
        value4 = value4 + 3u;
        word0 = value4;
        if (word0 <= value12) goto done2227;
        value4 = value2;
        goto done2226;
    }
    value8 = 1u;
    value1 = reader.position();
    value2 = value1 + 1u;
    word1 = value2;
    if (value12 < word1) {
        value2 = value1;
        goto done2224;
    }
    reader.seek(value2);
    value4 = load<S8>((value1 + value11), 0u);
    value8 = value4 & 127u;
    if (S32(value4) >= 0) goto done2225;
    if (value2 == value12) goto done2225;
    value5 = 0u;
    value4 = value1 + 2u;
    if (value12 < value4) {
        value4 = value2;
    } else {
        value5 = reader.varpayload(value11, value2, value4);
    }
    value8 = reader.appendvarbyte(value8, value5, 7);
    if (!reader.morevarbytes(value5)) {
        value2 = value4;
        goto done2225;
    }
    if (value4 == value12) {
        value2 = value4;
        goto done2225;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    if (value12 < value2) {
        value2 = value4;
    } else {
        value5 = reader.varpayload(value11, value4, value2);
    }
    value8 = reader.appendvarbyte(value8, value5, 14);
    if (!reader.morevarbytes(value5)) goto done2225;
    if (value2 == value12) goto done2225;
    value5 = 0u;
    value4 = value2 + 1u;
    if (value12 < value4) {
        value4 = value2;
    } else {
        value5 = reader.varpayload(value11, value2, value4);
    }
    value8 = reader.appendvarbyte(value8, value5, 21);
    if (!reader.morevarbytes(value5)) {
        value2 = value4;
        goto done2225;
    }
    if (value4 == value12) {
        value2 = value4;
        goto done2225;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    word1 = value2;
    if (value12 < word1) {
        value2 = value4;
        goto done2241;
    }
    reader.seek(value2);
    value5 = U32(load<U8>((value4 + value11), 0u));
done2241:;
    value8 = (value5 << 28) | value8;
    goto done2225;
done2227:;
    reader.seek(value4);
    value5 = U32(load<U8>((value2 + value11), 0u));
done2226:;
    value8 = ((value5 & 127u) << 7) | value8;
    if (S32(S8(value5)) >= 0) {
        value2 = value4;
        goto done2225;
    }
    if (value4 == value12) {
        value2 = value4;
        goto done2225;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    if (value12 < value2) {
        value2 = value4;
    } else {
        value5 = reader.varpayload(value11, value4, value2);
    }
    value8 = reader.appendvarbyte(value8, value5, 14);
    if (!reader.morevarbytes(value5)) goto done2225;
    if (value2 == value12) goto done2225;
    value5 = 0u;
    value4 = value2 + 1u;
    if (value12 < value4) {
        value4 = value2;
    } else {
        value5 = reader.varpayload(value11, value2, value4);
    }
    value8 = reader.appendvarbyte(value8, value5, 21);
    if (!reader.morevarbytes(value5)) {
        value2 = value4;
        goto done2225;
    }
    if (value4 == value12) {
        value2 = value4;
        goto done2225;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    word1 = value2;
    if (value12 < word1) {
        value2 = value4;
        goto done2251;
    }
    reader.seek(value2);
    value5 = U32(load<U8>((value4 + value11), 0u));
done2251:;
    value8 = (value5 << 28) | value8;
done2225:;
    value8 = value8 ^ 1u;
    word0 = value8;
    if (!word0) goto repeat1442;
done2224:;
    value7 = value7 + value8;
    store<U32>(((value7 << 2) + value9) - 4u, 0, reader.readcachedhandle(value2, value11, value12));
    goto repeat2223;
done1537:;
    value9 = owners682(value10);
    value5 = reader.alignbyte();
    value11 = reader.data();
    value2 = value11 + value5;
    value6 = value2;
    value8 = reader.length();
    if (value5 >= value8) goto done2256;
    value7 = value8 + value11;
    value1 = value5;
    do {
        value4 = value1 + 1u;
        if (!reader.readtextbyte(value11, value1)) goto done2256;
        ++value6;
        value1 = value4;
    } while (value1 != value8);
    value6 = value7;
done2256:;
    value7 = value6 - value2;
    word0 = value7;
    if (word0 >= 4294967280u) goto done1463;
    value1 = value7 <= 10u ? reader.shorttext(scratch14, value7) : reader.longtext(scratch14, value7);
    if (value2 == value6) goto done2260;
    value8 = 0u;
    value4 = (value6 - (value5 + value11)) & 7u;
    if (value4) {
        do {
            store<U8>(value1, 0, U32(load<U8>(value2, 0)));
            ++value1;
            ++value2;
            ++value8;
            word0 = value8;
        } while (word0 != value4);
    }
    if ((((value5 ^ 4294967295u) + value6) - value11) < 7u) goto done2260;
    do {
        store<U8>(value1, 0, U32(load<U8>(value2, 0)));
        store<U8>(value1, 1, U32(load<U8>(value2, 1)));
        store<U8>(value1, 2, U32(load<U8>(value2, 2)));
        store<U8>(value1, 3, U32(load<U8>(value2, 3)));
        store<U8>(value1, 4, U32(load<U8>(value2, 4)));
        store<U8>(value1, 5, U32(load<U8>(value2, 5)));
        store<U8>(value1, 6, U32(load<U8>(value2, 6)));
        store<U8>(value1, 7, U32(load<U8>(value2, 7)));
        value1 = value1 + 8u;
        value2 = value2 + 8u;
        word0 = value2;
    } while (word0 != value6);
done2260:;
    value2 = value9 + 2432u;
    store<U8>(value1, 0, 0u);
    if (S32(load<S8>(value9, 2443)) < 0) {
        freeblock(load<U32>(value2, 0));
    }
    store<U64>(value2, 0, load<U64>(scratch14, 8));
    store<U32>(value2, 8, load<U32>(scratch14, 16));
    goto repeat1442;
done1536:;
    value8 = owners682(value10) + 2444u;
    value7 = 0u;
repeat2265:;
    value9 = reader.data();
    value11 = reader.length();
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value6 = 1u;
        value4 = reader.position();
        value1 = value4 + 1u;
        reader.seek(value1);
        value2 = value4 + 2u;
        word1 = value2;
        if (value11 < word1) {
            value2 = value1;
            goto done2266;
        }
        reader.seek(value2);
        value1 = load<S8>((value1 + value9), 0u);
        value6 = value1 & 127u;
        if (S32(value1) >= 0) goto done2267;
        if (value2 == value11) goto done2267;
        value5 = 0u;
        value4 = value4 + 3u;
        word0 = value4;
        if (word0 <= value11) goto done2269;
        value4 = value2;
        goto done2268;
    }
    value6 = 1u;
    value1 = reader.position();
    value2 = value1 + 1u;
    word1 = value2;
    if (value11 < word1) {
        value2 = value1;
        goto done2266;
    }
    reader.seek(value2);
    value4 = load<S8>((value1 + value9), 0u);
    value6 = value4 & 127u;
    if (S32(value4) >= 0) goto done2267;
    if (value2 == value11) goto done2267;
    value5 = 0u;
    value4 = value1 + 2u;
    if (value11 < value4) {
        value4 = value2;
    } else {
        value5 = reader.varpayload(value9, value2, value4);
    }
    value6 = reader.appendvarbyte(value6, value5, 7);
    if (!reader.morevarbytes(value5)) {
        value2 = value4;
        goto done2267;
    }
    if (value4 == value11) {
        value2 = value4;
        goto done2267;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    if (value11 < value2) {
        value2 = value4;
    } else {
        value5 = reader.varpayload(value9, value4, value2);
    }
    value6 = reader.appendvarbyte(value6, value5, 14);
    if (!reader.morevarbytes(value5)) goto done2267;
    if (value2 == value11) goto done2267;
    value5 = 0u;
    value4 = value2 + 1u;
    if (value11 < value4) {
        value4 = value2;
    } else {
        value5 = reader.varpayload(value9, value2, value4);
    }
    value6 = reader.appendvarbyte(value6, value5, 21);
    if (!reader.morevarbytes(value5)) {
        value2 = value4;
        goto done2267;
    }
    if (value4 == value11) {
        value2 = value4;
        goto done2267;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    word1 = value2;
    if (value11 < word1) {
        value2 = value4;
        goto done2283;
    }
    reader.seek(value2);
    value5 = U32(load<U8>((value4 + value9), 0u));
done2283:;
    value6 = (value5 << 28) | value6;
    goto done2267;
done2269:;
    reader.seek(value4);
    value5 = U32(load<U8>((value2 + value9), 0u));
done2268:;
    value6 = ((value5 & 127u) << 7) | value6;
    if (S32(S8(value5)) >= 0) {
        value2 = value4;
        goto done2267;
    }
    if (value4 == value11) {
        value2 = value4;
        goto done2267;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    if (value11 < value2) {
        value2 = value4;
    } else {
        value5 = reader.varpayload(value9, value4, value2);
    }
    value6 = reader.appendvarbyte(value6, value5, 14);
    if (!reader.morevarbytes(value5)) goto done2267;
    if (value2 == value11) goto done2267;
    value5 = 0u;
    value4 = value2 + 1u;
    if (value11 < value4) {
        value4 = value2;
    } else {
        value5 = reader.varpayload(value9, value2, value4);
    }
    value6 = reader.appendvarbyte(value6, value5, 21);
    if (!reader.morevarbytes(value5)) {
        value2 = value4;
        goto done2267;
    }
    if (value4 == value11) {
        value2 = value4;
        goto done2267;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    word1 = value2;
    if (value11 < word1) {
        value2 = value4;
        goto done2293;
    }
    reader.seek(value2);
    value5 = U32(load<U8>((value4 + value9), 0u));
done2293:;
    value6 = (value5 << 28) | value6;
done2267:;
    value6 = value6 ^ 1u;
    word0 = value6;
    if (!word0) goto repeat1442;
done2266:;
    value7 = value6 + value7;
    word0 = (value7 + value8) - 1u;
    value1 = value2 + 1u;
    word2 = value1;
    if (value11 >= word2) {
        reader.seek(value1);
        word1 = load<U8>((value2 + value9), 0u);
        goto done2295;
    }
    word1 = 0u;
done2295:;
    store<U8>(word0, 0, word1);
    goto repeat2265;
done1535:;
    value9 = owners682(value10);
    value5 = reader.alignbyte();
    value11 = reader.data();
    value2 = value11 + value5;
    value6 = value2;
    value8 = reader.length();
    if (value5 >= value8) goto done2298;
    value7 = value8 + value11;
    value1 = value5;
    do {
        value4 = value1 + 1u;
        if (!reader.readtextbyte(value11, value1)) goto done2298;
        ++value6;
        value1 = value4;
    } while (value1 != value8);
    value6 = value7;
done2298:;
    value7 = value6 - value2;
    word0 = value7;
    if (word0 >= 4294967280u) goto done1463;
    value1 = value7 <= 10u ? reader.shorttext(scratch14, value7) : reader.longtext(scratch14, value7);
    if (value2 == value6) goto done2302;
    value8 = 0u;
    value4 = (value6 - (value5 + value11)) & 7u;
    if (value4) {
        do {
            store<U8>(value1, 0, U32(load<U8>(value2, 0)));
            ++value1;
            ++value2;
            ++value8;
            word0 = value8;
        } while (word0 != value4);
    }
    if ((((value5 ^ 4294967295u) + value6) - value11) < 7u) goto done2302;
    do {
        store<U8>(value1, 0, U32(load<U8>(value2, 0)));
        store<U8>(value1, 1, U32(load<U8>(value2, 1)));
        store<U8>(value1, 2, U32(load<U8>(value2, 2)));
        store<U8>(value1, 3, U32(load<U8>(value2, 3)));
        store<U8>(value1, 4, U32(load<U8>(value2, 4)));
        store<U8>(value1, 5, U32(load<U8>(value2, 5)));
        store<U8>(value1, 6, U32(load<U8>(value2, 6)));
        store<U8>(value1, 7, U32(load<U8>(value2, 7)));
        value1 = value1 + 8u;
        value2 = value2 + 8u;
        word0 = value2;
    } while (word0 != value6);
done2302:;
    value2 = value9 + 2944u;
    store<U8>(value1, 0, 0u);
    if (S32(load<S8>(value9, 2955)) < 0) {
        freeblock(load<U32>(value2, 0));
    }
    store<U64>(value2, 0, load<U64>(scratch14, 8));
    store<U32>(value2, 8, load<U32>(scratch14, 16));
    goto repeat1442;
done1534:;
    value11 = owners682(value10) + 2956u;
    value17 = reader.length();
    value4 = U32(!reader.bitoffset());
    value5 = 0u;
repeat2307:;
    value6 = 1u;
    value12 = reader.data();
    if (!(value4 & 1u)) {
        reader.setbitoffset(0u);
        value7 = reader.position();
        value1 = value7 + 1u;
        reader.seek(value1);
        value2 = value7 + 2u;
        word1 = value2;
        if (value17 < word1) {
            value2 = value1;
            goto done2308;
        }
        reader.seek(value2);
        value1 = load<S8>((value1 + value12), 0u);
        value6 = value1 & 127u;
        if (S32(value1) >= 0) goto done2309;
        if (value2 == value17) goto done2309;
        value4 = 0u;
        value7 = value7 + 3u;
        word0 = value7;
        if (word0 <= value17) goto done2311;
        value7 = value2;
        goto done2310;
    }
    value1 = reader.position();
    value2 = value1 + 1u;
    word1 = value2;
    if (value17 < word1) {
        value2 = value1;
        goto done2308;
    }
    reader.seek(value2);
    value4 = load<S8>((value1 + value12), 0u);
    value6 = value4 & 127u;
    if (S32(value4) >= 0) goto done2309;
    if (value2 == value17) goto done2309;
    value4 = 0u;
    value7 = value1 + 2u;
    if (value17 < value7) {
        value7 = value2;
    } else {
        value4 = reader.varpayload(value12, value2, value7);
    }
    value6 = reader.appendvarbyte(value6, value4, 7);
    if (!reader.morevarbytes(value4)) {
        value2 = value7;
        goto done2309;
    }
    if (value7 == value17) {
        value2 = value7;
        goto done2309;
    }
    value4 = 0u;
    value2 = value7 + 1u;
    if (value17 < value2) {
        value2 = value7;
    } else {
        value4 = reader.varpayload(value12, value7, value2);
    }
    value6 = reader.appendvarbyte(value6, value4, 14);
    if (!reader.morevarbytes(value4)) goto done2309;
    if (value2 == value17) goto done2309;
    value4 = 0u;
    value7 = value2 + 1u;
    if (value17 < value7) {
        value7 = value2;
    } else {
        value4 = reader.varpayload(value12, value2, value7);
    }
    value6 = reader.appendvarbyte(value6, value4, 21);
    if (!reader.morevarbytes(value4)) {
        value2 = value7;
        goto done2309;
    }
    if (value7 == value17) {
        value2 = value7;
        goto done2309;
    }
    value4 = 0u;
    value2 = value7 + 1u;
    word1 = value2;
    if (value17 < word1) {
        value2 = value7;
        goto done2325;
    }
    reader.seek(value2);
    value4 = U32(load<U8>((value7 + value12), 0u));
done2325:;
    value6 = (value4 << 28) | value6;
    goto done2309;
done2311:;
    reader.seek(value7);
    value4 = U32(load<U8>((value2 + value12), 0u));
done2310:;
    value6 = ((value4 & 127u) << 7) | value6;
    if (S32(S8(value4)) >= 0) {
        value2 = value7;
        goto done2309;
    }
    if (value7 == value17) {
        value2 = value7;
        goto done2309;
    }
    value4 = 0u;
    value2 = value7 + 1u;
    if (value17 < value2) {
        value2 = value7;
    } else {
        value4 = reader.varpayload(value12, value7, value2);
    }
    value6 = reader.appendvarbyte(value6, value4, 14);
    if (!reader.morevarbytes(value4)) goto done2309;
    if (value2 == value17) goto done2309;
    value4 = 0u;
    value7 = value2 + 1u;
    if (value17 < value7) {
        value7 = value2;
    } else {
        value4 = reader.varpayload(value12, value2, value7);
    }
    value6 = reader.appendvarbyte(value6, value4, 21);
    if (!reader.morevarbytes(value4)) {
        value2 = value7;
        goto done2309;
    }
    if (value7 == value17) {
        value2 = value7;
        goto done2309;
    }
    value4 = 0u;
    value2 = value7 + 1u;
    word1 = value2;
    if (value17 < word1) {
        value2 = value7;
        goto done2335;
    }
    reader.seek(value2);
    value4 = U32(load<U8>((value7 + value12), 0u));
done2335:;
    value6 = (value4 << 28) | value6;
done2309:;
    value6 = value6 ^ 1u;
    word0 = value6;
    if (!word0) goto repeat1442;
done2308:;
    value4 = 1u;
    value5 = value5 + value6;
    value9 = ((value5 << 1) + value11) - 2u;
    value6 = 0u;
    value1 = value2 + 1u;
    word0 = value1;
    if (word0 > value17) goto done2337;
    reader.seek(value1);
    value7 = load<S8>((value2 + value12), 0u);
    value6 = value7 & 127u;
    if (S32(value7) >= 0) goto done2337;
    if (value1 == value17) goto done2337;
    value8 = 0u;
    value2 = value2 + 2u;
    if (value17 < value2) {
        value2 = value1;
    } else {
        value8 = reader.varpayload(value12, value1, value2);
    }
    value6 = reader.appendvarbyte(value6, value8, 7);
    if (!reader.morevarbytes(value8)) goto done2337;
    if (value2 == value17) goto done2337;
    value7 = 0u;
    value8 = value2 + 1u;
    if (value17 < value8) {
        value8 = value2;
    } else {
        value7 = reader.varpayload(value12, value2, value8);
    }
    value6 = reader.appendvarbyte(value6, value7, 14);
    if (!reader.morevarbytes(value7)) goto done2337;
    if (value8 == value17) goto done2337;
    value1 = value8 + 1u;
    word0 = value1;
    if (word0 > value17) goto done2337;
    reader.seek(value1);
    if (S32(U32(load<S8>((value8 + value12), 0u))) >= 0) goto done2337;
    if (value1 == value17) goto done2337;
    ++value1;
    word0 = value1;
    if (word0 > value17) goto done2337;
    reader.seek(value1);
done2337:;
    store<U16>(value9, 0, value6);
    goto repeat2307;
done1533:;
    value9 = owners682(value10);
    value5 = reader.alignbyte();
    value11 = reader.data();
    value2 = value11 + value5;
    value6 = value2;
    value8 = reader.length();
    if (value5 >= value8) goto done2344;
    value7 = value8 + value11;
    value1 = value5;
    do {
        value4 = value1 + 1u;
        if (!reader.readtextbyte(value11, value1)) goto done2344;
        ++value6;
        value1 = value4;
    } while (value1 != value8);
    value6 = value7;
done2344:;
    value7 = value6 - value2;
    word0 = value7;
    if (word0 >= 4294967280u) goto done1463;
    value1 = value7 <= 10u ? reader.shorttext(scratch14, value7) : reader.longtext(scratch14, value7);
    if (value2 == value6) goto done2348;
    value8 = 0u;
    value4 = (value6 - (value5 + value11)) & 7u;
    if (value4) {
        do {
            store<U8>(value1, 0, U32(load<U8>(value2, 0)));
            ++value1;
            ++value2;
            ++value8;
            word0 = value8;
        } while (word0 != value4);
    }
    if ((((value5 ^ 4294967295u) + value6) - value11) < 7u) goto done2348;
    do {
        store<U8>(value1, 0, U32(load<U8>(value2, 0)));
        store<U8>(value1, 1, U32(load<U8>(value2, 1)));
        store<U8>(value1, 2, U32(load<U8>(value2, 2)));
        store<U8>(value1, 3, U32(load<U8>(value2, 3)));
        store<U8>(value1, 4, U32(load<U8>(value2, 4)));
        store<U8>(value1, 5, U32(load<U8>(value2, 5)));
        store<U8>(value1, 6, U32(load<U8>(value2, 6)));
        store<U8>(value1, 7, U32(load<U8>(value2, 7)));
        value1 = value1 + 8u;
        value2 = value2 + 8u;
        word0 = value2;
    } while (word0 != value6);
done2348:;
    value2 = value9 + 3556u;
    store<U8>(value1, 0, 0u);
    if (S32(load<S8>(value9, 3567)) < 0) {
        freeblock(load<U32>(value2, 0));
    }
    store<U64>(value2, 0, load<U64>(scratch14, 8));
    store<U32>(value2, 8, load<U32>(scratch14, 16));
    goto repeat1442;
done1532:;
    value12 = owners682(value10);
    value11 = value12 + 3568u;
    value7 = 0u;
repeat2353:;
    value17 = reader.data();
    value19 = reader.length();
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value8 = 1u;
        value4 = reader.position();
        value1 = value4 + 1u;
        reader.seek(value1);
        value2 = value4 + 2u;
        word1 = value2;
        if (value19 < word1) {
            value2 = value1;
            goto done2354;
        }
        reader.seek(value2);
        value1 = load<S8>((value1 + value17), 0u);
        value8 = value1 & 127u;
        if (S32(value1) >= 0) goto done2355;
        if (value2 == value19) goto done2355;
        value5 = 0u;
        value4 = value4 + 3u;
        word0 = value4;
        if (word0 <= value19) goto done2357;
        value4 = value2;
        goto done2356;
    }
    value8 = 1u;
    value1 = reader.position();
    value2 = value1 + 1u;
    word1 = value2;
    if (value19 < word1) {
        value2 = value1;
        goto done2354;
    }
    reader.seek(value2);
    value4 = load<S8>((value1 + value17), 0u);
    value8 = value4 & 127u;
    if (S32(value4) >= 0) goto done2355;
    if (value2 == value19) goto done2355;
    value5 = 0u;
    value4 = value1 + 2u;
    if (value19 < value4) {
        value4 = value2;
    } else {
        value5 = reader.varpayload(value17, value2, value4);
    }
    value8 = reader.appendvarbyte(value8, value5, 7);
    if (!reader.morevarbytes(value5)) {
        value2 = value4;
        goto done2355;
    }
    if (value4 == value19) {
        value2 = value4;
        goto done2355;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    if (value19 < value2) {
        value2 = value4;
    } else {
        value5 = reader.varpayload(value17, value4, value2);
    }
    value8 = reader.appendvarbyte(value8, value5, 14);
    if (!reader.morevarbytes(value5)) goto done2355;
    if (value2 == value19) goto done2355;
    value5 = 0u;
    value4 = value2 + 1u;
    if (value19 < value4) {
        value4 = value2;
    } else {
        value5 = reader.varpayload(value17, value2, value4);
    }
    value8 = reader.appendvarbyte(value8, value5, 21);
    if (!reader.morevarbytes(value5)) {
        value2 = value4;
        goto done2355;
    }
    if (value4 == value19) {
        value2 = value4;
        goto done2355;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    word1 = value2;
    if (value19 < word1) {
        value2 = value4;
        goto done2371;
    }
    reader.seek(value2);
    value5 = U32(load<U8>((value4 + value17), 0u));
done2371:;
    value8 = (value5 << 28) | value8;
    goto done2355;
done2357:;
    reader.seek(value4);
    value5 = U32(load<U8>((value2 + value17), 0u));
done2356:;
    value8 = ((value5 & 127u) << 7) | value8;
    if (S32(S8(value5)) >= 0) {
        value2 = value4;
        goto done2355;
    }
    if (value4 == value19) {
        value2 = value4;
        goto done2355;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    if (value19 < value2) {
        value2 = value4;
    } else {
        value5 = reader.varpayload(value17, value4, value2);
    }
    value8 = reader.appendvarbyte(value8, value5, 14);
    if (!reader.morevarbytes(value5)) goto done2355;
    if (value2 == value19) goto done2355;
    value5 = 0u;
    value4 = value2 + 1u;
    if (value19 < value4) {
        value4 = value2;
    } else {
        value5 = reader.varpayload(value17, value2, value4);
    }
    value8 = reader.appendvarbyte(value8, value5, 21);
    if (!reader.morevarbytes(value5)) {
        value2 = value4;
        goto done2355;
    }
    if (value4 == value19) {
        value2 = value4;
        goto done2355;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    word1 = value2;
    if (value19 < word1) {
        value2 = value4;
        goto done2381;
    }
    reader.seek(value2);
    value5 = U32(load<U8>((value4 + value17), 0u));
done2381:;
    value8 = (value5 << 28) | value8;
done2355:;
    value8 = value8 ^ 1u;
    word0 = value8;
    if (!word0) goto repeat1442;
done2354:;
    word0 = load<U32>(value12, 0);
    value9 = load<U32>(word0, 0);
    value7 = value7 + value8;
    value8 = ((value7 * 12u) + value11) - 12u;
    store<U32>(scratch14, 24, reader.readcachedhandle(value2, value17, value19));
    value1 = scratch14 + 32u;
    bindreference(value1, value9, (scratch14 + 24u));
    value4 = load<U32>(scratch14, 32);
    store<U32>(scratch14, 8, value4);
    store<U32>(scratch14, 16, (scratch14 + 8u));
    value2 = load<U32>(scratch14, 36);
    word1 = value2;
    if (value1 == word1) {
        store<U32>(scratch14, 12, (scratch14 + 8u));
        word0 = value16;
        goto done2384;
    }
    store<U32>(scratch14, 12, value2);
    store<U32>(scratch14, 16, load<U32>(scratch14, 40));
    store<U32>(value2, 8, (scratch14 + 8u));
    word0 = load<U32>(scratch14, 40) + 4u;
done2384:;
    value2 = scratch14 + 8u;
    store<U32>(word0, 0, value2);
    store<U32>(scratch14, 32, 0u);
    value1 = scratch14 + 32u;
    store<U32>(scratch14, 40, value1);
    store<U32>(scratch14, 36, value1);
    if (value2 == value8) {
        value2 = load<U32>(scratch14, 12);
        word0 = load<U32>(scratch14, 16);
        goto done2386;
    }
    value1 = load<U32>(value8, 4);
    store<U32>(value1, 8, load<U32>(value8, 8));
    store<U32>(load<U32>(value8, 8), 4u, value1);
    store<U32>(value8, 8, value8);
    value1 = load<U32>(scratch14, 12);
    store<U32>(value8, 0, value4);
    if ((scratch14 + 8u) == value1) {
        store<U32>(value8, 4, value8);
        word0 = value8 + 8u;
        goto done2388;
    }
    store<U32>(value8, 4, value1);
    store<U32>(value8, 8, load<U32>(scratch14, 16));
    store<U32>(value1, 8, value8);
    word0 = load<U32>(scratch14, 16) + 4u;
done2388:;
    store<U32>(word0, 0, value8);
    store<U32>(scratch14, 8, 0u);
    value2 = scratch14 + 8u;
    store<U32>(scratch14, 16, value2);
    store<U32>(scratch14, 12, value2);
    word0 = value2;
done2386:;
    value1 = word0;
    store<U32>(value2, 8, value1);
    store<U32>(load<U32>(scratch14, 16), 4u, value2);
    value1 = load<U32>(scratch14, 36);
    store<U32>(value1, 8, load<U32>(scratch14, 40));
    store<U32>(load<U32>(scratch14, 40), 4u, value1);
    goto repeat2353;
done1531:;
    value9 = owners682(value10);
    value5 = reader.alignbyte();
    value11 = reader.data();
    value2 = value11 + value5;
    value6 = value2;
    value8 = reader.length();
    if (value5 >= value8) goto done2392;
    value7 = value8 + value11;
    value1 = value5;
    do {
        value4 = value1 + 1u;
        if (!reader.readtextbyte(value11, value1)) goto done2392;
        ++value6;
        value1 = value4;
    } while (value1 != value8);
    value6 = value7;
done2392:;
    value7 = value6 - value2;
    word0 = value7;
    if (word0 >= 4294967280u) goto done1463;
    value1 = value7 <= 10u ? reader.shorttext(scratch14, value7) : reader.longtext(scratch14, value7);
    if (value2 == value6) goto done2396;
    value8 = 0u;
    value4 = (value6 - (value5 + value11)) & 7u;
    if (value4) {
        do {
            store<U8>(value1, 0, U32(load<U8>(value2, 0)));
            ++value1;
            ++value2;
            ++value8;
            word0 = value8;
        } while (word0 != value4);
    }
    if ((((value5 ^ 4294967295u) + value6) - value11) < 7u) goto done2396;
    do {
        store<U8>(value1, 0, U32(load<U8>(value2, 0)));
        store<U8>(value1, 1, U32(load<U8>(value2, 1)));
        store<U8>(value1, 2, U32(load<U8>(value2, 2)));
        store<U8>(value1, 3, U32(load<U8>(value2, 3)));
        store<U8>(value1, 4, U32(load<U8>(value2, 4)));
        store<U8>(value1, 5, U32(load<U8>(value2, 5)));
        store<U8>(value1, 6, U32(load<U8>(value2, 6)));
        store<U8>(value1, 7, U32(load<U8>(value2, 7)));
        value1 = value1 + 8u;
        value2 = value2 + 8u;
        word0 = value2;
    } while (word0 != value6);
done2396:;
    value2 = value9 + 5168u;
    store<U8>(value1, 0, 0u);
    if (S32(load<S8>(value9, 5179)) < 0) {
        freeblock(load<U32>(value2, 0));
    }
    store<U64>(value2, 0, load<U64>(scratch14, 8));
    store<U32>(value2, 8, load<U32>(scratch14, 16));
    goto repeat1442;
done1530:;
    value11 = owners682(value10) + 5180u;
    value17 = 0u;
repeat2401:;
    value12 = reader.data();
    value8 = reader.length();
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value9 = 1u;
        value4 = reader.position();
        value1 = value4 + 1u;
        reader.seek(value1);
        value5 = value4 + 2u;
        word1 = value5;
        if (value8 < word1) {
            value5 = value1;
            goto done2402;
        }
        reader.seek(value5);
        value1 = load<S8>((value1 + value12), 0u);
        value2 = value1 & 127u;
        if (S32(value1) >= 0) goto done2403;
        if (value5 == value8) goto done2403;
        value6 = 0u;
        value1 = value4 + 3u;
        word0 = value1;
        if (word0 <= value8) goto done2405;
        value1 = value5;
        goto done2404;
    }
    value9 = 1u;
    value1 = reader.position();
    value5 = value1 + 1u;
    word1 = value5;
    if (value8 < word1) {
        value5 = value1;
        goto done2402;
    }
    reader.seek(value5);
    value4 = load<S8>((value1 + value12), 0u);
    value2 = value4 & 127u;
    if (S32(value4) >= 0) goto done2403;
    if (value5 == value8) goto done2403;
    value6 = 0u;
    value1 = value1 + 2u;
    if (value8 < value1) {
        value1 = value5;
    } else {
        value6 = reader.varpayload(value12, value5, value1);
    }
    value2 = reader.appendvarbyte(value2, value6, 7);
    if (!reader.morevarbytes(value6)) {
        value5 = value1;
        goto done2403;
    }
    if (value1 == value8) {
        value5 = value1;
        goto done2403;
    }
    value6 = 0u;
    value5 = value1 + 1u;
    if (value8 < value5) {
        value5 = value1;
    } else {
        value6 = reader.varpayload(value12, value1, value5);
    }
    value2 = reader.appendvarbyte(value2, value6, 14);
    if (!reader.morevarbytes(value6)) goto done2403;
    if (value5 == value8) goto done2403;
    value6 = 0u;
    value1 = value5 + 1u;
    if (value8 < value1) {
        value1 = value5;
    } else {
        value6 = reader.varpayload(value12, value5, value1);
    }
    value2 = reader.appendvarbyte(value2, value6, 21);
    if (!reader.morevarbytes(value6)) {
        value5 = value1;
        goto done2403;
    }
    if (value1 == value8) {
        value5 = value1;
        goto done2403;
    }
    value6 = 0u;
    value5 = value1 + 1u;
    word1 = value5;
    if (value8 < word1) {
        value5 = value1;
        goto done2419;
    }
    reader.seek(value5);
    value6 = U32(load<U8>((value1 + value12), 0u));
done2419:;
    value2 = (value6 << 28) | value2;
    goto done2403;
done2405:;
    reader.seek(value1);
    value6 = U32(load<U8>((value5 + value12), 0u));
done2404:;
    value2 = ((value6 & 127u) << 7) | value2;
    if (S32(S8(value6)) >= 0) {
        value5 = value1;
        goto done2403;
    }
    if (value1 == value8) {
        value5 = value1;
        goto done2403;
    }
    value6 = 0u;
    value5 = value1 + 1u;
    if (value8 < value5) {
        value5 = value1;
    } else {
        value6 = reader.varpayload(value12, value1, value5);
    }
    value2 = reader.appendvarbyte(value2, value6, 14);
    if (!reader.morevarbytes(value6)) goto done2403;
    if (value5 == value8) goto done2403;
    value6 = 0u;
    value1 = value5 + 1u;
    if (value8 < value1) {
        value1 = value5;
    } else {
        value6 = reader.varpayload(value12, value5, value1);
    }
    value2 = reader.appendvarbyte(value2, value6, 21);
    if (!reader.morevarbytes(value6)) {
        value5 = value1;
        goto done2403;
    }
    if (value1 == value8) {
        value5 = value1;
        goto done2403;
    }
    value6 = 0u;
    value5 = value1 + 1u;
    word1 = value5;
    if (value8 < word1) {
        value5 = value1;
        goto done2429;
    }
    reader.seek(value5);
    value6 = U32(load<U8>((value1 + value12), 0u));
done2429:;
    value2 = (value6 << 28) | value2;
done2403:;
    value9 = value2 ^ 1u;
    word0 = value9;
    if (!word0) goto repeat1442;
done2402:;
    value2 = value5 + value12;
    value6 = value2;
    if (value5 >= value8) goto done2431;
    value7 = value8 + value12;
    value1 = value5;
    do {
        value4 = value1 + 1u;
        if (!reader.readtextbyte(value12, value1)) goto done2431;
        ++value6;
        value1 = value4;
    } while (value1 != value8);
    value6 = value7;
done2431:;
    value8 = value6 - value2;
    word0 = value8;
    if (word0 >= 4294967280u) goto done1463;
    value17 = value9 + value17;
    value7 = (value17 * 12u) + value11;
    value1 = value8 <= 10u ? reader.shorttext(scratch14, value8) : reader.longtext(scratch14, value8);
    value7 = value7 - 12u;
    if (value2 == value6) goto done2435;
    value8 = 0u;
    value4 = (value6 - (value5 + value12)) & 7u;
    if (value4) {
        do {
            store<U8>(value1, 0, U32(load<U8>(value2, 0)));
            ++value1;
            ++value2;
            ++value8;
            word0 = value8;
        } while (word0 != value4);
    }
    if ((((value5 ^ 4294967295u) + value6) - value12) < 7u) goto done2435;
    do {
        store<U8>(value1, 0, U32(load<U8>(value2, 0)));
        store<U8>(value1, 1, U32(load<U8>(value2, 1)));
        store<U8>(value1, 2, U32(load<U8>(value2, 2)));
        store<U8>(value1, 3, U32(load<U8>(value2, 3)));
        store<U8>(value1, 4, U32(load<U8>(value2, 4)));
        store<U8>(value1, 5, U32(load<U8>(value2, 5)));
        store<U8>(value1, 6, U32(load<U8>(value2, 6)));
        store<U8>(value1, 7, U32(load<U8>(value2, 7)));
        value1 = value1 + 8u;
        value2 = value2 + 8u;
        word0 = value2;
    } while (word0 != value6);
done2435:;
    store<U8>(value1, 0, 0u);
    textview{value7}.release();
    store<U64>(value7, 0, load<U64>(scratch14, 8));
    store<U32>(value7, 8, load<U32>(scratch14, 16));
    goto repeat2401;
done1529:;
    value9 = owners682(value10);
    value5 = reader.alignbyte();
    value11 = reader.data();
    value2 = value11 + value5;
    value6 = value2;
    value8 = reader.length();
    if (value5 >= value8) goto done2442;
    value7 = value8 + value11;
    value1 = value5;
    do {
        value4 = value1 + 1u;
        if (!reader.readtextbyte(value11, value1)) goto done2442;
        ++value6;
        value1 = value4;
    } while (value1 != value8);
    value6 = value7;
done2442:;
    value7 = value6 - value2;
    word0 = value7;
    if (word0 >= 4294967280u) goto done1463;
    value1 = value7 <= 10u ? reader.shorttext(scratch14, value7) : reader.longtext(scratch14, value7);
    if (value2 == value6) goto done2446;
    value8 = 0u;
    value4 = (value6 - (value5 + value11)) & 7u;
    if (value4) {
        do {
            store<U8>(value1, 0, U32(load<U8>(value2, 0)));
            ++value1;
            ++value2;
            ++value8;
            word0 = value8;
        } while (word0 != value4);
    }
    if ((((value5 ^ 4294967295u) + value6) - value11) < 7u) goto done2446;
    do {
        store<U8>(value1, 0, U32(load<U8>(value2, 0)));
        store<U8>(value1, 1, U32(load<U8>(value2, 1)));
        store<U8>(value1, 2, U32(load<U8>(value2, 2)));
        store<U8>(value1, 3, U32(load<U8>(value2, 3)));
        store<U8>(value1, 4, U32(load<U8>(value2, 4)));
        store<U8>(value1, 5, U32(load<U8>(value2, 5)));
        store<U8>(value1, 6, U32(load<U8>(value2, 6)));
        store<U8>(value1, 7, U32(load<U8>(value2, 7)));
        value1 = value1 + 8u;
        value2 = value2 + 8u;
        word0 = value2;
    } while (word0 != value6);
done2446:;
    value2 = value9 + 6780u;
    store<U8>(value1, 0, 0u);
    if (S32(load<S8>(value9, 6791)) < 0) {
        freeblock(load<U32>(value2, 0));
    }
    store<U64>(value2, 0, load<U64>(scratch14, 8));
    store<U32>(value2, 8, load<U32>(scratch14, 16));
    goto repeat1442;
done1528:;
    value9 = owners899(value10) + entities::pairedlayout::firsthandles;
    value7 = 0u;
repeat2451:;
    value11 = reader.data();
    value12 = reader.length();
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value8 = 1u;
        value4 = reader.position();
        value1 = value4 + 1u;
        reader.seek(value1);
        value2 = value4 + 2u;
        word1 = value2;
        if (value12 < word1) {
            value2 = value1;
            goto done2452;
        }
        reader.seek(value2);
        value1 = load<S8>((value1 + value11), 0u);
        value8 = value1 & 127u;
        if (S32(value1) >= 0) goto done2453;
        if (value2 == value12) goto done2453;
        value5 = 0u;
        value4 = value4 + 3u;
        word0 = value4;
        if (word0 <= value12) goto done2455;
        value4 = value2;
        goto done2454;
    }
    value8 = 1u;
    value1 = reader.position();
    value2 = value1 + 1u;
    word1 = value2;
    if (value12 < word1) {
        value2 = value1;
        goto done2452;
    }
    reader.seek(value2);
    value4 = load<S8>((value1 + value11), 0u);
    value8 = value4 & 127u;
    if (S32(value4) >= 0) goto done2453;
    if (value2 == value12) goto done2453;
    value5 = 0u;
    value4 = value1 + 2u;
    if (value12 < value4) {
        value4 = value2;
    } else {
        value5 = reader.varpayload(value11, value2, value4);
    }
    value8 = reader.appendvarbyte(value8, value5, 7);
    if (!reader.morevarbytes(value5)) {
        value2 = value4;
        goto done2453;
    }
    if (value4 == value12) {
        value2 = value4;
        goto done2453;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    if (value12 < value2) {
        value2 = value4;
    } else {
        value5 = reader.varpayload(value11, value4, value2);
    }
    value8 = reader.appendvarbyte(value8, value5, 14);
    if (!reader.morevarbytes(value5)) goto done2453;
    if (value2 == value12) goto done2453;
    value5 = 0u;
    value4 = value2 + 1u;
    if (value12 < value4) {
        value4 = value2;
    } else {
        value5 = reader.varpayload(value11, value2, value4);
    }
    value8 = reader.appendvarbyte(value8, value5, 21);
    if (!reader.morevarbytes(value5)) {
        value2 = value4;
        goto done2453;
    }
    if (value4 == value12) {
        value2 = value4;
        goto done2453;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    word1 = value2;
    if (value12 < word1) {
        value2 = value4;
        goto done2469;
    }
    reader.seek(value2);
    value5 = U32(load<U8>((value4 + value11), 0u));
done2469:;
    value8 = (value5 << 28) | value8;
    goto done2453;
done2455:;
    reader.seek(value4);
    value5 = U32(load<U8>((value2 + value11), 0u));
done2454:;
    value8 = ((value5 & 127u) << 7) | value8;
    if (S32(S8(value5)) >= 0) {
        value2 = value4;
        goto done2453;
    }
    if (value4 == value12) {
        value2 = value4;
        goto done2453;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    if (value12 < value2) {
        value2 = value4;
    } else {
        value5 = reader.varpayload(value11, value4, value2);
    }
    value8 = reader.appendvarbyte(value8, value5, 14);
    if (!reader.morevarbytes(value5)) goto done2453;
    if (value2 == value12) goto done2453;
    value5 = 0u;
    value4 = value2 + 1u;
    if (value12 < value4) {
        value4 = value2;
    } else {
        value5 = reader.varpayload(value11, value2, value4);
    }
    value8 = reader.appendvarbyte(value8, value5, 21);
    if (!reader.morevarbytes(value5)) {
        value2 = value4;
        goto done2453;
    }
    if (value4 == value12) {
        value2 = value4;
        goto done2453;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    word1 = value2;
    if (value12 < word1) {
        value2 = value4;
        goto done2479;
    }
    reader.seek(value2);
    value5 = U32(load<U8>((value4 + value11), 0u));
done2479:;
    value8 = (value5 << 28) | value8;
done2453:;
    value8 = value8 ^ 1u;
    word0 = value8;
    if (!word0) goto repeat1442;
done2452:;
    value7 = value7 + value8;
    store<U32>(((value7 << 2) + value9) - 4u, 0, reader.readcachedhandle(value2, value11, value12));
    goto repeat2451;
done1527:;
    value9 = owners899(value10) + entities::pairedlayout::secondhandles;
    value7 = 0u;
repeat2482:;
    value11 = reader.data();
    value12 = reader.length();
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value8 = 1u;
        value4 = reader.position();
        value1 = value4 + 1u;
        reader.seek(value1);
        value2 = value4 + 2u;
        word1 = value2;
        if (value12 < word1) {
            value2 = value1;
            goto done2483;
        }
        reader.seek(value2);
        value1 = load<S8>((value1 + value11), 0u);
        value8 = value1 & 127u;
        if (S32(value1) >= 0) goto done2484;
        if (value2 == value12) goto done2484;
        value5 = 0u;
        value4 = value4 + 3u;
        word0 = value4;
        if (word0 <= value12) goto done2486;
        value4 = value2;
        goto done2485;
    }
    value8 = 1u;
    value1 = reader.position();
    value2 = value1 + 1u;
    word1 = value2;
    if (value12 < word1) {
        value2 = value1;
        goto done2483;
    }
    reader.seek(value2);
    value4 = load<S8>((value1 + value11), 0u);
    value8 = value4 & 127u;
    if (S32(value4) >= 0) goto done2484;
    if (value2 == value12) goto done2484;
    value5 = 0u;
    value4 = value1 + 2u;
    if (value12 < value4) {
        value4 = value2;
    } else {
        value5 = reader.varpayload(value11, value2, value4);
    }
    value8 = reader.appendvarbyte(value8, value5, 7);
    if (!reader.morevarbytes(value5)) {
        value2 = value4;
        goto done2484;
    }
    if (value4 == value12) {
        value2 = value4;
        goto done2484;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    if (value12 < value2) {
        value2 = value4;
    } else {
        value5 = reader.varpayload(value11, value4, value2);
    }
    value8 = reader.appendvarbyte(value8, value5, 14);
    if (!reader.morevarbytes(value5)) goto done2484;
    if (value2 == value12) goto done2484;
    value5 = 0u;
    value4 = value2 + 1u;
    if (value12 < value4) {
        value4 = value2;
    } else {
        value5 = reader.varpayload(value11, value2, value4);
    }
    value8 = reader.appendvarbyte(value8, value5, 21);
    if (!reader.morevarbytes(value5)) {
        value2 = value4;
        goto done2484;
    }
    if (value4 == value12) {
        value2 = value4;
        goto done2484;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    word1 = value2;
    if (value12 < word1) {
        value2 = value4;
        goto done2500;
    }
    reader.seek(value2);
    value5 = U32(load<U8>((value4 + value11), 0u));
done2500:;
    value8 = (value5 << 28) | value8;
    goto done2484;
done2486:;
    reader.seek(value4);
    value5 = U32(load<U8>((value2 + value11), 0u));
done2485:;
    value8 = ((value5 & 127u) << 7) | value8;
    if (S32(S8(value5)) >= 0) {
        value2 = value4;
        goto done2484;
    }
    if (value4 == value12) {
        value2 = value4;
        goto done2484;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    if (value12 < value2) {
        value2 = value4;
    } else {
        value5 = reader.varpayload(value11, value4, value2);
    }
    value8 = reader.appendvarbyte(value8, value5, 14);
    if (!reader.morevarbytes(value5)) goto done2484;
    if (value2 == value12) goto done2484;
    value5 = 0u;
    value4 = value2 + 1u;
    if (value12 < value4) {
        value4 = value2;
    } else {
        value5 = reader.varpayload(value11, value2, value4);
    }
    value8 = reader.appendvarbyte(value8, value5, 21);
    if (!reader.morevarbytes(value5)) {
        value2 = value4;
        goto done2484;
    }
    if (value4 == value12) {
        value2 = value4;
        goto done2484;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    word1 = value2;
    if (value12 < word1) {
        value2 = value4;
        goto done2510;
    }
    reader.seek(value2);
    value5 = U32(load<U8>((value4 + value11), 0u));
done2510:;
    value8 = (value5 << 28) | value8;
done2484:;
    value8 = value8 ^ 1u;
    word0 = value8;
    if (!word0) goto repeat1442;
done2483:;
    value7 = value7 + value8;
    store<U32>(((value7 << 2) + value9) - 4u, 0, reader.readcachedhandle(value2, value11, value12));
    goto repeat2482;
done1526:;
    value11 = owners899(value10) + entities::pairedlayout::firsttexts;
    value17 = 0u;
repeat2513:;
    value12 = reader.data();
    value8 = reader.length();
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value9 = 1u;
        value4 = reader.position();
        value1 = value4 + 1u;
        reader.seek(value1);
        value5 = value4 + 2u;
        word1 = value5;
        if (value8 < word1) {
            value5 = value1;
            goto done2514;
        }
        reader.seek(value5);
        value1 = load<S8>((value1 + value12), 0u);
        value2 = value1 & 127u;
        if (S32(value1) >= 0) goto done2515;
        if (value5 == value8) goto done2515;
        value6 = 0u;
        value1 = value4 + 3u;
        word0 = value1;
        if (word0 <= value8) goto done2517;
        value1 = value5;
        goto done2516;
    }
    value9 = 1u;
    value1 = reader.position();
    value5 = value1 + 1u;
    word1 = value5;
    if (value8 < word1) {
        value5 = value1;
        goto done2514;
    }
    reader.seek(value5);
    value4 = load<S8>((value1 + value12), 0u);
    value2 = value4 & 127u;
    if (S32(value4) >= 0) goto done2515;
    if (value5 == value8) goto done2515;
    value6 = 0u;
    value1 = value1 + 2u;
    if (value8 < value1) {
        value1 = value5;
    } else {
        value6 = reader.varpayload(value12, value5, value1);
    }
    value2 = reader.appendvarbyte(value2, value6, 7);
    if (!reader.morevarbytes(value6)) {
        value5 = value1;
        goto done2515;
    }
    if (value1 == value8) {
        value5 = value1;
        goto done2515;
    }
    value6 = 0u;
    value5 = value1 + 1u;
    if (value8 < value5) {
        value5 = value1;
    } else {
        value6 = reader.varpayload(value12, value1, value5);
    }
    value2 = reader.appendvarbyte(value2, value6, 14);
    if (!reader.morevarbytes(value6)) goto done2515;
    if (value5 == value8) goto done2515;
    value6 = 0u;
    value1 = value5 + 1u;
    if (value8 < value1) {
        value1 = value5;
    } else {
        value6 = reader.varpayload(value12, value5, value1);
    }
    value2 = reader.appendvarbyte(value2, value6, 21);
    if (!reader.morevarbytes(value6)) {
        value5 = value1;
        goto done2515;
    }
    if (value1 == value8) {
        value5 = value1;
        goto done2515;
    }
    value6 = 0u;
    value5 = value1 + 1u;
    word1 = value5;
    if (value8 < word1) {
        value5 = value1;
        goto done2531;
    }
    reader.seek(value5);
    value6 = U32(load<U8>((value1 + value12), 0u));
done2531:;
    value2 = (value6 << 28) | value2;
    goto done2515;
done2517:;
    reader.seek(value1);
    value6 = U32(load<U8>((value5 + value12), 0u));
done2516:;
    value2 = ((value6 & 127u) << 7) | value2;
    if (S32(S8(value6)) >= 0) {
        value5 = value1;
        goto done2515;
    }
    if (value1 == value8) {
        value5 = value1;
        goto done2515;
    }
    value6 = 0u;
    value5 = value1 + 1u;
    if (value8 < value5) {
        value5 = value1;
    } else {
        value6 = reader.varpayload(value12, value1, value5);
    }
    value2 = reader.appendvarbyte(value2, value6, 14);
    if (!reader.morevarbytes(value6)) goto done2515;
    if (value5 == value8) goto done2515;
    value6 = 0u;
    value1 = value5 + 1u;
    if (value8 < value1) {
        value1 = value5;
    } else {
        value6 = reader.varpayload(value12, value5, value1);
    }
    value2 = reader.appendvarbyte(value2, value6, 21);
    if (!reader.morevarbytes(value6)) {
        value5 = value1;
        goto done2515;
    }
    if (value1 == value8) {
        value5 = value1;
        goto done2515;
    }
    value6 = 0u;
    value5 = value1 + 1u;
    word1 = value5;
    if (value8 < word1) {
        value5 = value1;
        goto done2541;
    }
    reader.seek(value5);
    value6 = U32(load<U8>((value1 + value12), 0u));
done2541:;
    value2 = (value6 << 28) | value2;
done2515:;
    value9 = value2 ^ 1u;
    word0 = value9;
    if (!word0) goto repeat1442;
done2514:;
    value2 = value5 + value12;
    value6 = value2;
    if (value5 >= value8) goto done2543;
    value7 = value8 + value12;
    value1 = value5;
    do {
        value4 = value1 + 1u;
        if (!reader.readtextbyte(value12, value1)) goto done2543;
        ++value6;
        value1 = value4;
    } while (value1 != value8);
    value6 = value7;
done2543:;
    value8 = value6 - value2;
    word0 = value8;
    if (word0 >= 4294967280u) goto done1463;
    value17 = value9 + value17;
    value7 = (value17 * 12u) + value11;
    value1 = value8 <= 10u ? reader.shorttext(scratch14, value8) : reader.longtext(scratch14, value8);
    value7 = value7 - 12u;
    if (value2 == value6) goto done2547;
    value8 = 0u;
    value4 = (value6 - (value5 + value12)) & 7u;
    if (value4) {
        do {
            store<U8>(value1, 0, U32(load<U8>(value2, 0)));
            ++value1;
            ++value2;
            ++value8;
            word0 = value8;
        } while (word0 != value4);
    }
    if ((((value5 ^ 4294967295u) + value6) - value12) < 7u) goto done2547;
    do {
        store<U8>(value1, 0, U32(load<U8>(value2, 0)));
        store<U8>(value1, 1, U32(load<U8>(value2, 1)));
        store<U8>(value1, 2, U32(load<U8>(value2, 2)));
        store<U8>(value1, 3, U32(load<U8>(value2, 3)));
        store<U8>(value1, 4, U32(load<U8>(value2, 4)));
        store<U8>(value1, 5, U32(load<U8>(value2, 5)));
        store<U8>(value1, 6, U32(load<U8>(value2, 6)));
        store<U8>(value1, 7, U32(load<U8>(value2, 7)));
        value1 = value1 + 8u;
        value2 = value2 + 8u;
        word0 = value2;
    } while (word0 != value6);
done2547:;
    store<U8>(value1, 0, 0u);
    textview{value7}.release();
    store<U64>(value7, 0, load<U64>(scratch14, 8));
    store<U32>(value7, 8, load<U32>(scratch14, 16));
    goto repeat2513;
done1525:;
    value11 = owners899(value10) + entities::pairedlayout::secondtexts;
    value17 = 0u;
repeat2552:;
    value12 = reader.data();
    value8 = reader.length();
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value9 = 1u;
        value4 = reader.position();
        value1 = value4 + 1u;
        reader.seek(value1);
        value5 = value4 + 2u;
        word1 = value5;
        if (value8 < word1) {
            value5 = value1;
            goto done2553;
        }
        reader.seek(value5);
        value1 = load<S8>((value1 + value12), 0u);
        value2 = value1 & 127u;
        if (S32(value1) >= 0) goto done2554;
        if (value5 == value8) goto done2554;
        value6 = 0u;
        value1 = value4 + 3u;
        word0 = value1;
        if (word0 <= value8) goto done2556;
        value1 = value5;
        goto done2555;
    }
    value9 = 1u;
    value1 = reader.position();
    value5 = value1 + 1u;
    word1 = value5;
    if (value8 < word1) {
        value5 = value1;
        goto done2553;
    }
    reader.seek(value5);
    value4 = load<S8>((value1 + value12), 0u);
    value2 = value4 & 127u;
    if (S32(value4) >= 0) goto done2554;
    if (value5 == value8) goto done2554;
    value6 = 0u;
    value1 = value1 + 2u;
    if (value8 < value1) {
        value1 = value5;
    } else {
        value6 = reader.varpayload(value12, value5, value1);
    }
    value2 = reader.appendvarbyte(value2, value6, 7);
    if (!reader.morevarbytes(value6)) {
        value5 = value1;
        goto done2554;
    }
    if (value1 == value8) {
        value5 = value1;
        goto done2554;
    }
    value6 = 0u;
    value5 = value1 + 1u;
    if (value8 < value5) {
        value5 = value1;
    } else {
        value6 = reader.varpayload(value12, value1, value5);
    }
    value2 = reader.appendvarbyte(value2, value6, 14);
    if (!reader.morevarbytes(value6)) goto done2554;
    if (value5 == value8) goto done2554;
    value6 = 0u;
    value1 = value5 + 1u;
    if (value8 < value1) {
        value1 = value5;
    } else {
        value6 = reader.varpayload(value12, value5, value1);
    }
    value2 = reader.appendvarbyte(value2, value6, 21);
    if (!reader.morevarbytes(value6)) {
        value5 = value1;
        goto done2554;
    }
    if (value1 == value8) {
        value5 = value1;
        goto done2554;
    }
    value6 = 0u;
    value5 = value1 + 1u;
    word1 = value5;
    if (value8 < word1) {
        value5 = value1;
        goto done2570;
    }
    reader.seek(value5);
    value6 = U32(load<U8>((value1 + value12), 0u));
done2570:;
    value2 = (value6 << 28) | value2;
    goto done2554;
done2556:;
    reader.seek(value1);
    value6 = U32(load<U8>((value5 + value12), 0u));
done2555:;
    value2 = ((value6 & 127u) << 7) | value2;
    if (S32(S8(value6)) >= 0) {
        value5 = value1;
        goto done2554;
    }
    if (value1 == value8) {
        value5 = value1;
        goto done2554;
    }
    value6 = 0u;
    value5 = value1 + 1u;
    if (value8 < value5) {
        value5 = value1;
    } else {
        value6 = reader.varpayload(value12, value1, value5);
    }
    value2 = reader.appendvarbyte(value2, value6, 14);
    if (!reader.morevarbytes(value6)) goto done2554;
    if (value5 == value8) goto done2554;
    value6 = 0u;
    value1 = value5 + 1u;
    if (value8 < value1) {
        value1 = value5;
    } else {
        value6 = reader.varpayload(value12, value5, value1);
    }
    value2 = reader.appendvarbyte(value2, value6, 21);
    if (!reader.morevarbytes(value6)) {
        value5 = value1;
        goto done2554;
    }
    if (value1 == value8) {
        value5 = value1;
        goto done2554;
    }
    value6 = 0u;
    value5 = value1 + 1u;
    word1 = value5;
    if (value8 < word1) {
        value5 = value1;
        goto done2580;
    }
    reader.seek(value5);
    value6 = U32(load<U8>((value1 + value12), 0u));
done2580:;
    value2 = (value6 << 28) | value2;
done2554:;
    value9 = value2 ^ 1u;
    word0 = value9;
    if (!word0) goto repeat1442;
done2553:;
    value2 = value5 + value12;
    value6 = value2;
    if (value5 >= value8) goto done2582;
    value7 = value8 + value12;
    value1 = value5;
    do {
        value4 = value1 + 1u;
        if (!reader.readtextbyte(value12, value1)) goto done2582;
        ++value6;
        value1 = value4;
    } while (value1 != value8);
    value6 = value7;
done2582:;
    value8 = value6 - value2;
    word0 = value8;
    if (word0 >= 4294967280u) goto done1463;
    value17 = value9 + value17;
    value7 = (value17 * 12u) + value11;
    value1 = value8 <= 10u ? reader.shorttext(scratch14, value8) : reader.longtext(scratch14, value8);
    value7 = value7 - 12u;
    if (value2 == value6) goto done2586;
    value8 = 0u;
    value4 = (value6 - (value5 + value12)) & 7u;
    if (value4) {
        do {
            store<U8>(value1, 0, U32(load<U8>(value2, 0)));
            ++value1;
            ++value2;
            ++value8;
            word0 = value8;
        } while (word0 != value4);
    }
    if ((((value5 ^ 4294967295u) + value6) - value12) < 7u) goto done2586;
    do {
        store<U8>(value1, 0, U32(load<U8>(value2, 0)));
        store<U8>(value1, 1, U32(load<U8>(value2, 1)));
        store<U8>(value1, 2, U32(load<U8>(value2, 2)));
        store<U8>(value1, 3, U32(load<U8>(value2, 3)));
        store<U8>(value1, 4, U32(load<U8>(value2, 4)));
        store<U8>(value1, 5, U32(load<U8>(value2, 5)));
        store<U8>(value1, 6, U32(load<U8>(value2, 6)));
        store<U8>(value1, 7, U32(load<U8>(value2, 7)));
        value1 = value1 + 8u;
        value2 = value2 + 8u;
        word0 = value2;
    } while (word0 != value6);
done2586:;
    store<U8>(value1, 0, 0u);
    textview{value7}.release();
    store<U64>(value7, 0, load<U64>(scratch14, 8));
    store<U32>(value7, 8, load<U32>(scratch14, 16));
    goto repeat2552;
done1524:;
    value8 = owners899(value10) + entities::pairedlayout::bytes;
    value7 = 0u;
repeat2591:;
    value9 = reader.data();
    value11 = reader.length();
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value6 = 1u;
        value4 = reader.position();
        value1 = value4 + 1u;
        reader.seek(value1);
        value2 = value4 + 2u;
        word1 = value2;
        if (value11 < word1) {
            value2 = value1;
            goto done2592;
        }
        reader.seek(value2);
        value1 = load<S8>((value1 + value9), 0u);
        value6 = value1 & 127u;
        if (S32(value1) >= 0) goto done2593;
        if (value2 == value11) goto done2593;
        value5 = 0u;
        value4 = value4 + 3u;
        word0 = value4;
        if (word0 <= value11) goto done2595;
        value4 = value2;
        goto done2594;
    }
    value6 = 1u;
    value1 = reader.position();
    value2 = value1 + 1u;
    word1 = value2;
    if (value11 < word1) {
        value2 = value1;
        goto done2592;
    }
    reader.seek(value2);
    value4 = load<S8>((value1 + value9), 0u);
    value6 = value4 & 127u;
    if (S32(value4) >= 0) goto done2593;
    if (value2 == value11) goto done2593;
    value5 = 0u;
    value4 = value1 + 2u;
    if (value11 < value4) {
        value4 = value2;
    } else {
        value5 = reader.varpayload(value9, value2, value4);
    }
    value6 = reader.appendvarbyte(value6, value5, 7);
    if (!reader.morevarbytes(value5)) {
        value2 = value4;
        goto done2593;
    }
    if (value4 == value11) {
        value2 = value4;
        goto done2593;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    if (value11 < value2) {
        value2 = value4;
    } else {
        value5 = reader.varpayload(value9, value4, value2);
    }
    value6 = reader.appendvarbyte(value6, value5, 14);
    if (!reader.morevarbytes(value5)) goto done2593;
    if (value2 == value11) goto done2593;
    value5 = 0u;
    value4 = value2 + 1u;
    if (value11 < value4) {
        value4 = value2;
    } else {
        value5 = reader.varpayload(value9, value2, value4);
    }
    value6 = reader.appendvarbyte(value6, value5, 21);
    if (!reader.morevarbytes(value5)) {
        value2 = value4;
        goto done2593;
    }
    if (value4 == value11) {
        value2 = value4;
        goto done2593;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    word1 = value2;
    if (value11 < word1) {
        value2 = value4;
        goto done2609;
    }
    reader.seek(value2);
    value5 = U32(load<U8>((value4 + value9), 0u));
done2609:;
    value6 = (value5 << 28) | value6;
    goto done2593;
done2595:;
    reader.seek(value4);
    value5 = U32(load<U8>((value2 + value9), 0u));
done2594:;
    value6 = ((value5 & 127u) << 7) | value6;
    if (S32(S8(value5)) >= 0) {
        value2 = value4;
        goto done2593;
    }
    if (value4 == value11) {
        value2 = value4;
        goto done2593;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    if (value11 < value2) {
        value2 = value4;
    } else {
        value5 = reader.varpayload(value9, value4, value2);
    }
    value6 = reader.appendvarbyte(value6, value5, 14);
    if (!reader.morevarbytes(value5)) goto done2593;
    if (value2 == value11) goto done2593;
    value5 = 0u;
    value4 = value2 + 1u;
    if (value11 < value4) {
        value4 = value2;
    } else {
        value5 = reader.varpayload(value9, value2, value4);
    }
    value6 = reader.appendvarbyte(value6, value5, 21);
    if (!reader.morevarbytes(value5)) {
        value2 = value4;
        goto done2593;
    }
    if (value4 == value11) {
        value2 = value4;
        goto done2593;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    word1 = value2;
    if (value11 < word1) {
        value2 = value4;
        goto done2619;
    }
    reader.seek(value2);
    value5 = U32(load<U8>((value4 + value9), 0u));
done2619:;
    value6 = (value5 << 28) | value6;
done2593:;
    value6 = value6 ^ 1u;
    word0 = value6;
    if (!word0) goto repeat1442;
done2592:;
    value7 = value6 + value7;
    word0 = (value7 + value8) - 1u;
    value1 = value2 + 1u;
    word2 = value1;
    if (value11 >= word2) {
        reader.seek(value1);
        word1 = load<U8>((value2 + value9), 0u);
        goto done2621;
    }
    word1 = 0u;
done2621:;
    store<U8>(word0, 0, word1);
    goto repeat2591;
done1523:;
    value6 = owners1236(value10);
    value8 = reader.data();
    value9 = reader.length();
    if (reader.bitoffset()) {
        value1 = 0u;
        reader.setbitoffset(0u);
        value7 = reader.position();
        value4 = value7 + 1u;
        reader.seek(value4);
        value2 = value7 + 2u;
        word0 = value2;
        if (word0 > value9) goto done2622;
        reader.seek(value2);
        value4 = load<S8>((value4 + value8), 0u);
        value1 = value4 & 127u;
        if (S32(value4) >= 0) goto done2622;
        if (value2 == value9) goto done2622;
        value5 = 0u;
        value7 = value7 + 3u;
        word0 = value7;
        if (word0 <= value9) goto done2624;
        value7 = value2;
        goto done2623;
    }
    value1 = 0u;
    value7 = reader.position();
    value2 = value7 + 1u;
    word0 = value2;
    if (word0 > value9) goto done2622;
    reader.seek(value2);
    value4 = load<S8>((value7 + value8), 0u);
    value1 = value4 & 127u;
    if (S32(value4) >= 0) goto done2622;
    if (value2 == value9) goto done2622;
    value5 = 0u;
    value4 = value7 + 2u;
    if (value9 < value4) {
        value4 = value2;
    } else {
        value5 = reader.varpayload(value8, value2, value4);
    }
    value1 = reader.appendvarbyte(value1, value5, 7);
    if (!reader.morevarbytes(value5)) goto done2622;
    if (value4 == value9) goto done2622;
    value5 = value4 + 1u;
    word0 = value5;
    if (word0 > value9) goto done2622;
    reader.seek(value5);
    if (S32(U32(load<S8>((value4 + value8), 0u))) >= 0) goto done2622;
    if (value5 == value9) goto done2622;
    value2 = value5 + 1u;
    word0 = value2;
    if (word0 > value9) goto done2622;
    reader.seek(value2);
    if (S32(U32(load<S8>((value5 + value8), 0u))) >= 0) goto done2622;
    if (value2 == value9) goto done2622;
    ++value2;
    word0 = value2;
    if (word0 > value9) goto done2622;
    reader.seek(value2);
    store<U8>(value6, 12, value1);
    goto repeat1442;
done2624:;
    reader.seek(value7);
    value5 = U32(load<U8>((value2 + value8), 0u));
done2623:;
    value1 = ((value5 & 127u) << 7) | value1;
    if (S32(S8(value5)) >= 0) goto done2622;
    if (value7 == value9) goto done2622;
    value4 = value7 + 1u;
    word0 = value4;
    if (word0 > value9) goto done2622;
    reader.seek(value4);
    if (S32(U32(load<S8>((value7 + value8), 0u))) >= 0) goto done2622;
    if (value4 == value9) goto done2622;
    value2 = value4 + 1u;
    word0 = value2;
    if (word0 > value9) goto done2622;
    reader.seek(value2);
    if (S32(U32(load<S8>((value4 + value8), 0u))) >= 0) goto done2622;
    if (value2 == value9) goto done2622;
    ++value2;
    word0 = value2;
    if (word0 > value9) goto done2622;
    reader.seek(value2);
done2622:;
    store<U8>(value6, 12, value1);
    goto repeat1442;
done1522:;
    value2 = owners1236(value10);
    store<U8>(value2, 13, reader.readbyte());
    goto repeat1442;
done1521:;
    value1 = load<U32>(value10, 0);
    if (U32(load<U8>(value10, 60)) & 1u) {
        value5 = load<U32>(value1, 1388);
        value17 = value5 + 516u;
        value9 = reader.position();
        goto done2631;
    }
    store<U8>(value1, 4, 1u);
    value5 = load<U32>(value1, 1388);
    store<U32>(value5, 504, value10);
    store<U32>(value5, 512, 0u);
    value1 = load<U32>(value1, 1344);
    store<U64>(value5, 516, 0ull);
    store<U32>(value5, 512, value1);
    store<U64>(value5, 524, 0ull);
    store<U64>(value5, 536, 0ull);
    store<U64>(value5, 544, 0ull);
    store<U32>(value5, 552, 0u);
    store<U64>(value5, 560, 0ull);
    store<U64>(value5, 568, 0ull);
    store<U64>(value5, 576, 0ull);
    store<U32>(value5, 584, 0u);
    store<U8>(value10, 60, (U32(load<U8>(value10, 60)) | 1u));
    value12 = load<U32>(value10, 0);
    value11 = load<U32>(value12, 1152);
    store<U16>(value5, 508, value11);
    value6 = value5 + 504u;
    value1 = load<U32>((value12 + 1156u), 0u);
    word0 = value1;
    value9 = value11 + 1u;
    word1 = value9;
    if (word0 >= word1) {
        value1 = load<U32>((value12 + 1160u), 0u);
        goto done2633;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value9);
    value7 = value12 + 1160u;
    value8 = load<U32>(value7, 0);
    value1 = allocblock((value2 << 2));
    value4 = copymemory(value1, value8, (value11 << 2));
    freeblock(value8);
    store<U32>(value7, 0, value4);
    store<U32>(value12, 1156, value2);
done2633:;
    store<U32>((value1 + (value11 << 2)), 0u, value6);
    store<U32>(value12, 1152, value9);
    value17 = value5 + 516u;
    if (!reader.bitoffset()) {
        value9 = reader.position();
        goto done2631;
    }
    reader.setbitoffset(0u);
    value9 = reader.position() + 1u;
    reader.seek(value9);
done2631:;
    value11 = reader.data();
    value2 = value11 + value9;
    value6 = value2;
    value8 = reader.length();
    if (value9 >= value8) goto done2637;
    value7 = value8 + value11;
    value1 = value9;
    do {
        value4 = value1 + 1u;
        if (!reader.readtextbyte(value11, value1)) goto done2637;
        ++value6;
        value1 = value4;
    } while (value1 != value8);
    value6 = value7;
done2637:;
    value7 = value6 - value2;
    word0 = value7;
    if (word0 >= 4294967280u) goto done1463;
    value1 = value7 <= 10u ? reader.shorttext(scratch14, value7) : reader.longtext(scratch14, value7);
    if (value2 == value6) goto done2641;
    value8 = 0u;
    value4 = (value6 - (value9 + value11)) & 7u;
    if (value4) {
        do {
            store<U8>(value1, 0, U32(load<U8>(value2, 0)));
            ++value1;
            ++value2;
            ++value8;
            word0 = value8;
        } while (word0 != value4);
    }
    if ((((value9 ^ 4294967295u) + value6) - value11) < 7u) goto done2641;
    do {
        store<U8>(value1, 0, U32(load<U8>(value2, 0)));
        store<U8>(value1, 1, U32(load<U8>(value2, 1)));
        store<U8>(value1, 2, U32(load<U8>(value2, 2)));
        store<U8>(value1, 3, U32(load<U8>(value2, 3)));
        store<U8>(value1, 4, U32(load<U8>(value2, 4)));
        store<U8>(value1, 5, U32(load<U8>(value2, 5)));
        store<U8>(value1, 6, U32(load<U8>(value2, 6)));
        store<U8>(value1, 7, U32(load<U8>(value2, 7)));
        value1 = value1 + 8u;
        value2 = value2 + 8u;
        word0 = value2;
    } while (word0 != value6);
done2641:;
    store<U8>(value1, 0, 0u);
    if (S32(load<S8>(value5, 527)) < 0) {
        freeblock(load<U32>(value17, 0));
    }
    store<U64>(value17, 0, load<U64>(scratch14, 8));
    store<U32>(value17, 8, load<U32>(scratch14, 16));
    goto repeat1442;
done1520:;
    value4 = load<U32>(value10, 0);
    if (U32(load<U8>(value10, 60)) & 1u) {
        value7 = load<U32>(value4, 1388) + 528u;
        goto done1446;
    }
    store<U8>(value4, 4, 1u);
    value12 = load<U32>(value4, 1388);
    store<U32>(value12, 504, value10);
    store<U32>(value12, 512, 0u);
    value1 = load<U32>(value4, 1344);
    store<U64>(value12, 516, 0ull);
    store<U32>(value12, 512, value1);
    store<U64>(value12, 524, 0ull);
    store<U64>(value12, 536, 0ull);
    store<U64>(value12, 544, 0ull);
    store<U32>(value12, 552, 0u);
    store<U64>(value12, 560, 0ull);
    store<U64>(value12, 568, 0ull);
    store<U64>(value12, 576, 0ull);
    store<U32>(value12, 584, 0u);
    store<U8>(value10, 60, (U32(load<U8>(value10, 60)) | 1u));
    value11 = load<U32>(value10, 0);
    value9 = load<U32>(value11, 1152);
    store<U16>(value12, 508, value9);
    value7 = value12 + 504u;
    value1 = load<U32>((value11 + 1156u), 0u);
    word0 = value1;
    value8 = value9 + 1u;
    word1 = value8;
    if (word0 >= word1) {
        value1 = load<U32>((value11 + 1160u), 0u);
        goto done2647;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value8);
    value5 = value11 + 1160u;
    value6 = load<U32>(value5, 0);
    value1 = allocblock((value2 << 2));
    value4 = copymemory(value1, value6, (value9 << 2));
    freeblock(value6);
    store<U32>(value5, 0, value4);
    store<U32>(value11, 1156, value2);
done2647:;
    store<U32>((value1 + (value9 << 2)), 0u, value7);
    store<U32>(value11, 1152, value8);
    value7 = value12 + 528u;
    value8 = reader.data();
    value2 = reader.length();
    if (!reader.bitoffset()) {
        value1 = reader.position();
        goto done1446;
    }
    value6 = 0u;
    reader.setbitoffset(0u);
    value9 = reader.position();
    value1 = value9 + 1u;
    reader.seek(value1);
    value4 = value9 + 2u;
    word0 = value4;
    if (word0 > value2) goto done1445;
    reader.seek(value4);
    value1 = load<S8>((value1 + value8), 0u);
    value6 = value1 & 127u;
    if (S32(value1) >= 0) goto done1445;
    if (value2 == value4) goto done1445;
    value5 = 0u;
    value1 = value9 + 3u;
    if (value2 < value1) {
        value1 = value4;
    } else {
        value5 = reader.varpayload(value8, value4, value1);
    }
    value6 = reader.appendvarbyte(value6, value5, 7);
    if (!reader.morevarbytes(value5)) goto done1445;
    if (value1 == value2) goto done1445;
    value5 = 0u;
    value4 = value1 + 1u;
    if (value2 < value4) {
        value4 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value4);
    }
    value6 = reader.appendvarbyte(value6, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1445;
    if (value2 == value4) goto done1445;
    value1 = 0u;
    value5 = value4 + 1u;
    if (value2 < value5) {
        value5 = value4;
    } else {
        value1 = reader.varpayload(value8, value4, value5);
    }
    value6 = reader.appendvarbyte(value6, value1, 21);
    if (!reader.morevarbytes(value1)) goto done1445;
    if (value2 == value5) goto done1445;
    value1 = value5 + 1u;
    word1 = value1;
    if (value2 >= word1) {
        reader.seek(value1);
        word0 = load<U8>((value5 + value8), 0u);
        goto done2657;
    }
    word0 = 0u;
done2657:;
    value6 = (word0 << 28) | value6;
    goto done1445;
done1519:;
    value2 = load<U32>(value10, 0);
    if (U32(load<U8>(value10, 60)) & 1u) {
        value7 = load<U32>(value2, 1388) + 536u;
        goto done2658;
    }
    store<U8>(value2, 4, 1u);
    value4 = load<U32>(value2, 1388);
    store<U32>(value4, 504, value10);
    store<U32>(value4, 512, 0u);
    value1 = load<U32>(value2, 1344);
    store<U64>(value4, 516, 0ull);
    store<U32>(value4, 512, value1);
    store<U64>(value4, 524, 0ull);
    value7 = value4 + 536u;
    store<U64>(value7, 0, 0ull);
    store<U64>(value4, 544, 0ull);
    store<U32>(value4, 552, 0u);
    store<U64>(value4, 560, 0ull);
    store<U64>(value4, 568, 0ull);
    store<U64>(value4, 576, 0ull);
    store<U32>(value4, 584, 0u);
    store<U8>(value10, 60, (U32(load<U8>(value10, 60)) | 1u));
    value12 = load<U32>(value10, 0);
    value11 = load<U32>(value12, 1152);
    store<U16>(value4, 508, value11);
    value6 = value4 + 504u;
    value1 = load<U32>((value12 + 1156u), 0u);
    word0 = value1;
    value9 = value11 + 1u;
    word1 = value9;
    if (word0 >= word1) {
        value1 = load<U32>((value12 + 1160u), 0u);
        goto done2660;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value9);
    value5 = value12 + 1160u;
    value8 = load<U32>(value5, 0);
    value1 = allocblock((value2 << 2));
    value4 = copymemory(value1, value8, (value11 << 2));
    freeblock(value8);
    store<U32>(value5, 0, value4);
    store<U32>(value12, 1156, value2);
done2660:;
    store<U32>((value1 + (value11 << 2)), 0u, value6);
    store<U32>(value12, 1152, value9);
    if (!reader.bitoffset()) {
        value1 = reader.position();
        goto done2658;
    }
    reader.setbitoffset(0u);
    value1 = reader.position() + 1u;
    reader.seek(value1);
done2658:;
    word0 = value7;
    value2 = value1 + 8u;
    word1 = value2;
    if (word1 <= reader.length()) {
        word1 = reader.data() + value1;
        value39 = load<F64>(word1, 0);
        reader.seek(value2);
        value40 = __builtin_fabs(value39);
        word4 = value40 >= __builtin_inf();
        word3 = value40 < 2.2250738585072014e-308;
        decimal1 = word3 ? 0.0 : (U32(value39 == value39) ? (word4 ? 0.0 : value39) : 0.0);
        goto done2664;
    }
    decimal1 = 0.0;
done2664:;
    store<F64>(word0, 0, decimal1);
    goto repeat1442;
done1518:;
    value1 = load<U32>(value10, 0);
    if (U32(load<U8>(value10, 60)) & 1u) {
        value5 = load<U32>(value1, 1388);
        value17 = value5 + 544u;
        value9 = reader.position();
        goto done2665;
    }
    store<U8>(value1, 4, 1u);
    value5 = load<U32>(value1, 1388);
    store<U32>(value5, 504, value10);
    store<U32>(value5, 512, 0u);
    value1 = load<U32>(value1, 1344);
    store<U64>(value5, 516, 0ull);
    store<U32>(value5, 512, value1);
    store<U64>(value5, 524, 0ull);
    store<U64>(value5, 536, 0ull);
    store<U64>(value5, 544, 0ull);
    store<U32>(value5, 552, 0u);
    store<U64>(value5, 560, 0ull);
    store<U64>(value5, 568, 0ull);
    store<U64>(value5, 576, 0ull);
    store<U32>(value5, 584, 0u);
    store<U8>(value10, 60, (U32(load<U8>(value10, 60)) | 1u));
    value12 = load<U32>(value10, 0);
    value11 = load<U32>(value12, 1152);
    store<U16>(value5, 508, value11);
    value6 = value5 + 504u;
    value1 = load<U32>((value12 + 1156u), 0u);
    word0 = value1;
    value9 = value11 + 1u;
    word1 = value9;
    if (word0 >= word1) {
        value1 = load<U32>((value12 + 1160u), 0u);
        goto done2667;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value9);
    value7 = value12 + 1160u;
    value8 = load<U32>(value7, 0);
    value1 = allocblock((value2 << 2));
    value4 = copymemory(value1, value8, (value11 << 2));
    freeblock(value8);
    store<U32>(value7, 0, value4);
    store<U32>(value12, 1156, value2);
done2667:;
    store<U32>((value1 + (value11 << 2)), 0u, value6);
    store<U32>(value12, 1152, value9);
    value17 = value5 + 544u;
    if (!reader.bitoffset()) {
        value9 = reader.position();
        goto done2665;
    }
    reader.setbitoffset(0u);
    value9 = reader.position() + 1u;
    reader.seek(value9);
done2665:;
    value11 = reader.data();
    value2 = value11 + value9;
    value6 = value2;
    value8 = reader.length();
    if (value9 >= value8) goto done2671;
    value7 = value8 + value11;
    value1 = value9;
    do {
        value4 = value1 + 1u;
        if (!reader.readtextbyte(value11, value1)) goto done2671;
        ++value6;
        value1 = value4;
    } while (value1 != value8);
    value6 = value7;
done2671:;
    value7 = value6 - value2;
    word0 = value7;
    if (word0 >= 4294967280u) goto done1463;
    value1 = value7 <= 10u ? reader.shorttext(scratch14, value7) : reader.longtext(scratch14, value7);
    if (value2 == value6) goto done2675;
    value8 = 0u;
    value4 = (value6 - (value9 + value11)) & 7u;
    if (value4) {
        do {
            store<U8>(value1, 0, U32(load<U8>(value2, 0)));
            ++value1;
            ++value2;
            ++value8;
            word0 = value8;
        } while (word0 != value4);
    }
    if ((((value9 ^ 4294967295u) + value6) - value11) < 7u) goto done2675;
    do {
        store<U8>(value1, 0, U32(load<U8>(value2, 0)));
        store<U8>(value1, 1, U32(load<U8>(value2, 1)));
        store<U8>(value1, 2, U32(load<U8>(value2, 2)));
        store<U8>(value1, 3, U32(load<U8>(value2, 3)));
        store<U8>(value1, 4, U32(load<U8>(value2, 4)));
        store<U8>(value1, 5, U32(load<U8>(value2, 5)));
        store<U8>(value1, 6, U32(load<U8>(value2, 6)));
        store<U8>(value1, 7, U32(load<U8>(value2, 7)));
        value1 = value1 + 8u;
        value2 = value2 + 8u;
        word0 = value2;
    } while (word0 != value6);
done2675:;
    store<U8>(value1, 0, 0u);
    if (S32(load<S8>(value5, 555)) < 0) {
        freeblock(load<U32>(value17, 0));
    }
    store<U64>(value17, 0, load<U64>(scratch14, 8));
    store<U32>(value17, 8, load<U32>(scratch14, 16));
    goto repeat1442;
done1517:;
    value2 = load<U32>(value10, 0);
    if (U32(load<U8>(value10, 60)) & 1u) {
        value7 = load<U32>(value2, 1388) + 560u;
        goto done2680;
    }
    store<U8>(value2, 4, 1u);
    value4 = load<U32>(value2, 1388);
    store<U32>(value4, 504, value10);
    store<U32>(value4, 512, 0u);
    value1 = load<U32>(value2, 1344);
    store<U64>(value4, 516, 0ull);
    store<U32>(value4, 512, value1);
    store<U64>(value4, 524, 0ull);
    store<U64>(value4, 536, 0ull);
    store<U64>(value4, 544, 0ull);
    store<U32>(value4, 552, 0u);
    value7 = value4 + 560u;
    store<U64>(value7, 0, 0ull);
    store<U64>(value4, 568, 0ull);
    store<U64>(value4, 576, 0ull);
    store<U32>(value4, 584, 0u);
    store<U8>(value10, 60, (U32(load<U8>(value10, 60)) | 1u));
    value12 = load<U32>(value10, 0);
    value11 = load<U32>(value12, 1152);
    store<U16>(value4, 508, value11);
    value6 = value4 + 504u;
    value1 = load<U32>((value12 + 1156u), 0u);
    word0 = value1;
    value9 = value11 + 1u;
    word1 = value9;
    if (word0 >= word1) {
        value1 = load<U32>((value12 + 1160u), 0u);
        goto done2682;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value9);
    value5 = value12 + 1160u;
    value8 = load<U32>(value5, 0);
    value1 = allocblock((value2 << 2));
    value4 = copymemory(value1, value8, (value11 << 2));
    freeblock(value8);
    store<U32>(value5, 0, value4);
    store<U32>(value12, 1156, value2);
done2682:;
    store<U32>((value1 + (value11 << 2)), 0u, value6);
    store<U32>(value12, 1152, value9);
    if (!reader.bitoffset()) {
        value1 = reader.position();
        goto done2680;
    }
    reader.setbitoffset(0u);
    value1 = reader.position() + 1u;
    reader.seek(value1);
done2680:;
    word0 = value7;
    value2 = value1 + 8u;
    word1 = value2;
    if (word1 <= reader.length()) {
        word1 = reader.data() + value1;
        value39 = load<F64>(word1, 0);
        reader.seek(value2);
        value40 = __builtin_fabs(value39);
        word4 = value40 >= __builtin_inf();
        word3 = value40 < 2.2250738585072014e-308;
        decimal1 = word3 ? 0.0 : (U32(value39 == value39) ? (word4 ? 0.0 : value39) : 0.0);
        goto done2686;
    }
    decimal1 = 0.0;
done2686:;
    store<F64>(word0, 0, decimal1);
    goto repeat1442;
done1516:;
    value4 = load<U32>(value10, 0);
    if (U32(load<U8>(value10, 60)) & 2u) {
        value7 = load<U32>(value4, 1388) + 604u;
        goto done1448;
    }
    store<U8>(value4, 5, 1u);
    value2 = load<U32>(value4, 1388);
    store<U32>(value2, 600, 0u);
    value6 = value2 + 592u;
    store<U32>(value6, 0, value10);
    value1 = load<U32>(value4, 1344);
    store<U64>((value2 + 7416u), 0u, 0ull);
    store<U32>(value2, 600, value1);
    store<U64>((value2 + 7424u), 0u, 0ull);
    store<U32>((value2 + 7432u), 0u, 0u);
    value7 = value2 + 604u;
    word0 = fillmemory(value7, 0u, 6810u);
    store<U8>(value10, 60, (U32(load<U8>(value10, 60)) | 2u));
    value12 = load<U32>(value10, 0);
    value11 = load<U32>(value12, 1164);
    store<U16>(value2, 596, value11);
    value1 = load<U32>((value12 + 1168u), 0u);
    word0 = value1;
    value9 = value11 + 1u;
    word1 = value9;
    if (word0 >= word1) {
        value1 = load<U32>((value12 + 1172u), 0u);
        goto done2688;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value9);
    value5 = value12 + 1172u;
    value8 = load<U32>(value5, 0);
    value1 = allocblock((value2 << 2));
    value4 = copymemory(value1, value8, (value11 << 2));
    freeblock(value8);
    store<U32>(value5, 0, value4);
    store<U32>(value12, 1168, value2);
done2688:;
    store<U32>((value1 + (value11 << 2)), 0u, value6);
    store<U32>(value12, 1164, value9);
    value8 = reader.data();
    value2 = reader.length();
    if (!reader.bitoffset()) {
        value1 = reader.position();
        goto done1448;
    }
    value6 = 0u;
    reader.setbitoffset(0u);
    value9 = reader.position();
    value1 = value9 + 1u;
    reader.seek(value1);
    value4 = value9 + 2u;
    word0 = value4;
    if (word0 > value2) goto done1447;
    reader.seek(value4);
    value1 = load<S8>((value1 + value8), 0u);
    value6 = value1 & 127u;
    if (S32(value1) >= 0) goto done1447;
    if (value2 == value4) goto done1447;
    value5 = 0u;
    value1 = value9 + 3u;
    if (value2 < value1) {
        value1 = value4;
    } else {
        value5 = reader.varpayload(value8, value4, value1);
    }
    value6 = reader.appendvarbyte(value6, value5, 7);
    if (!reader.morevarbytes(value5)) goto done1447;
    if (value1 == value2) goto done1447;
    value5 = 0u;
    value4 = value1 + 1u;
    if (value2 < value4) {
        value4 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value4);
    }
    value6 = reader.appendvarbyte(value6, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1447;
    if (value2 == value4) goto done1447;
    value1 = 0u;
    value5 = value4 + 1u;
    if (value2 < value5) {
        value5 = value4;
    } else {
        value1 = reader.varpayload(value8, value4, value5);
    }
    value6 = reader.appendvarbyte(value6, value1, 21);
    if (!reader.morevarbytes(value1)) goto done1447;
    if (value2 == value5) goto done1447;
    value1 = value5 + 1u;
    word1 = value1;
    if (value2 >= word1) {
        reader.seek(value1);
        word0 = load<U8>((value5 + value8), 0u);
        goto done2698;
    }
    word0 = 0u;
done2698:;
    value6 = (word0 << 28) | value6;
    goto done1447;
done1515:;
    value4 = load<U32>(value10, 0);
    if (U32(load<U8>(value10, 60)) & 2u) {
        value7 = load<U32>(value4, 1388) + 608u;
        goto done1450;
    }
    store<U8>(value4, 5, 1u);
    value12 = load<U32>(value4, 1388);
    value2 = value12;
    store<U32>(value2, 600, 0u);
    value7 = value12 + 592u;
    store<U32>(value7, 0, value10);
    value1 = load<U32>(value4, 1344);
    store<U64>((value12 + 7416u), 0u, 0ull);
    store<U32>(value2, 600, value1);
    store<U64>((value12 + 7424u), 0u, 0ull);
    store<U32>((value12 + 7432u), 0u, 0u);
    word0 = fillmemory((value12 + 604u), 0u, 6810u);
    store<U8>(value10, 60, (U32(load<U8>(value10, 60)) | 2u));
    value11 = load<U32>(value10, 0);
    value9 = load<U32>(value11, 1164);
    store<U16>(value12, 596, value9);
    value1 = load<U32>((value11 + 1168u), 0u);
    word0 = value1;
    value8 = value9 + 1u;
    word1 = value8;
    if (word0 >= word1) {
        value1 = load<U32>((value11 + 1172u), 0u);
        goto done2700;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value8);
    value5 = value11 + 1172u;
    value6 = load<U32>(value5, 0);
    value1 = allocblock((value2 << 2));
    value4 = copymemory(value1, value6, (value9 << 2));
    freeblock(value6);
    store<U32>(value5, 0, value4);
    store<U32>(value11, 1168, value2);
done2700:;
    store<U32>((value1 + (value9 << 2)), 0u, value7);
    store<U32>(value11, 1164, value8);
    value7 = value12 + 608u;
    value8 = reader.data();
    value2 = reader.length();
    if (!reader.bitoffset()) {
        value1 = reader.position();
        goto done1450;
    }
    value6 = 0u;
    reader.setbitoffset(0u);
    value9 = reader.position();
    value1 = value9 + 1u;
    reader.seek(value1);
    value4 = value9 + 2u;
    word0 = value4;
    if (word0 > value2) goto done1449;
    reader.seek(value4);
    value1 = load<S8>((value1 + value8), 0u);
    value6 = value1 & 127u;
    if (S32(value1) >= 0) goto done1449;
    if (value2 == value4) goto done1449;
    value5 = 0u;
    value1 = value9 + 3u;
    if (value2 < value1) {
        value1 = value4;
    } else {
        value5 = reader.varpayload(value8, value4, value1);
    }
    value6 = reader.appendvarbyte(value6, value5, 7);
    if (!reader.morevarbytes(value5)) goto done1449;
    if (value1 == value2) goto done1449;
    value5 = 0u;
    value4 = value1 + 1u;
    if (value2 < value4) {
        value4 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value4);
    }
    value6 = reader.appendvarbyte(value6, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1449;
    if (value2 == value4) goto done1449;
    value1 = 0u;
    value5 = value4 + 1u;
    if (value2 < value5) {
        value5 = value4;
    } else {
        value1 = reader.varpayload(value8, value4, value5);
    }
    value6 = reader.appendvarbyte(value6, value1, 21);
    if (!reader.morevarbytes(value1)) goto done1449;
    if (value2 == value5) goto done1449;
    value1 = value5 + 1u;
    word1 = value1;
    if (value2 >= word1) {
        reader.seek(value1);
        word0 = load<U8>((value5 + value8), 0u);
        goto done2710;
    }
    word0 = 0u;
done2710:;
    value6 = (word0 << 28) | value6;
    goto done1449;
done1514:;
    value1 = load<U32>(value10, 0);
    if (U32(load<U8>(value10, 60)) & 2u) {
        value8 = load<U32>(value1, 1388);
        word0 = 0u;
        goto done2711;
    }
    store<U8>(value1, 5, 1u);
    value8 = load<U32>(value1, 1388);
    value2 = value8;
    store<U32>(value2, 600, 0u);
    value7 = value8 + 592u;
    store<U32>(value7, 0, value10);
    value1 = load<U32>(value1, 1344);
    store<U64>((value8 + 7416u), 0u, 0ull);
    store<U32>(value2, 600, value1);
    store<U64>((value8 + 7424u), 0u, 0ull);
    store<U32>((value8 + 7432u), 0u, 0u);
    word0 = fillmemory((value8 + 604u), 0u, 6810u);
    store<U8>(value10, 60, (U32(load<U8>(value10, 60)) | 2u));
    value12 = load<U32>(value10, 0);
    value11 = load<U32>(value12, 1164);
    store<U16>(value8, 596, value11);
    value1 = load<U32>((value12 + 1168u), 0u);
    word0 = value1;
    value9 = value11 + 1u;
    word1 = value9;
    if (word0 >= word1) {
        value1 = load<U32>((value12 + 1172u), 0u);
        goto done2713;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value9);
    value5 = value12 + 1172u;
    value6 = load<U32>(value5, 0);
    value1 = allocblock((value2 << 2));
    value4 = copymemory(value1, value6, (value11 << 2));
    freeblock(value6);
    store<U32>(value5, 0, value4);
    store<U32>(value12, 1168, value2);
done2713:;
    store<U32>((value1 + (value11 << 2)), 0u, value7);
    store<U32>(value12, 1164, value9);
    value2 = reader.length();
    word0 = reader.bitoffset();
done2711:;
    value1 = word0;
    value11 = value8 + 612u;
    value4 = U32(!value1);
    value5 = 0u;
repeat2716:;
    value6 = 1u;
    value12 = reader.data();
    if (!(value4 & 1u)) {
        reader.setbitoffset(0u);
        value7 = reader.position();
        value4 = value7 + 1u;
        reader.seek(value4);
        value1 = value7 + 2u;
        word1 = value1;
        if (value2 < word1) {
            value1 = value4;
            goto done2717;
        }
        reader.seek(value1);
        value4 = load<S8>((value4 + value12), 0u);
        value6 = value4 & 127u;
        if (S32(value4) >= 0) goto done2718;
        if (value1 == value2) goto done2718;
        value4 = 0u;
        value7 = value7 + 3u;
        word0 = value7;
        if (word0 <= value2) goto done2720;
        value7 = value1;
        goto done2719;
    }
    value7 = reader.position();
    value1 = value7 + 1u;
    word1 = value1;
    if (value2 < word1) {
        value1 = value7;
        goto done2717;
    }
    reader.seek(value1);
    value4 = load<S8>((value7 + value12), 0u);
    value6 = value4 & 127u;
    if (S32(value4) >= 0) goto done2718;
    if (value1 == value2) goto done2718;
    value4 = 0u;
    value7 = value7 + 2u;
    if (value2 < value7) {
        value7 = value1;
    } else {
        value4 = reader.varpayload(value12, value1, value7);
    }
    value6 = reader.appendvarbyte(value6, value4, 7);
    if (!reader.morevarbytes(value4)) {
        value1 = value7;
        goto done2718;
    }
    if (value2 == value7) {
        value1 = value7;
        goto done2718;
    }
    value4 = 0u;
    value1 = value7 + 1u;
    if (value2 < value1) {
        value1 = value7;
    } else {
        value4 = reader.varpayload(value12, value7, value1);
    }
    value6 = reader.appendvarbyte(value6, value4, 14);
    if (!reader.morevarbytes(value4)) goto done2718;
    if (value1 == value2) goto done2718;
    value4 = 0u;
    value7 = value1 + 1u;
    if (value2 < value7) {
        value7 = value1;
    } else {
        value4 = reader.varpayload(value12, value1, value7);
    }
    value6 = reader.appendvarbyte(value6, value4, 21);
    if (!reader.morevarbytes(value4)) {
        value1 = value7;
        goto done2718;
    }
    if (value2 == value7) {
        value1 = value7;
        goto done2718;
    }
    value4 = 0u;
    value1 = value7 + 1u;
    word1 = value1;
    if (value2 < word1) {
        value1 = value7;
        goto done2734;
    }
    reader.seek(value1);
    value4 = U32(load<U8>((value7 + value12), 0u));
done2734:;
    value6 = (value4 << 28) | value6;
    goto done2718;
done2720:;
    reader.seek(value7);
    value4 = U32(load<U8>((value1 + value12), 0u));
done2719:;
    value6 = ((value4 & 127u) << 7) | value6;
    if (S32(S8(value4)) >= 0) {
        value1 = value7;
        goto done2718;
    }
    if (value2 == value7) {
        value1 = value7;
        goto done2718;
    }
    value4 = 0u;
    value1 = value7 + 1u;
    if (value2 < value1) {
        value1 = value7;
    } else {
        value4 = reader.varpayload(value12, value7, value1);
    }
    value6 = reader.appendvarbyte(value6, value4, 14);
    if (!reader.morevarbytes(value4)) goto done2718;
    if (value1 == value2) goto done2718;
    value4 = 0u;
    value7 = value1 + 1u;
    if (value2 < value7) {
        value7 = value1;
    } else {
        value4 = reader.varpayload(value12, value1, value7);
    }
    value6 = reader.appendvarbyte(value6, value4, 21);
    if (!reader.morevarbytes(value4)) {
        value1 = value7;
        goto done2718;
    }
    if (value2 == value7) {
        value1 = value7;
        goto done2718;
    }
    value4 = 0u;
    value1 = value7 + 1u;
    word1 = value1;
    if (value2 < word1) {
        value1 = value7;
        goto done2744;
    }
    reader.seek(value1);
    value4 = U32(load<U8>((value7 + value12), 0u));
done2744:;
    value6 = (value4 << 28) | value6;
done2718:;
    value6 = value6 ^ 1u;
    word0 = value6;
    if (!word0) goto repeat1442;
done2717:;
    value5 = value5 + value6;
    value9 = ((value5 << 2) + value11) - 4u;
    value4 = 1u;
    value6 = 0u;
    value7 = value1 + 1u;
    word0 = value7;
    if (word0 > value2) goto done2746;
    reader.seek(value7);
    value8 = load<S8>((value1 + value12), 0u);
    value6 = value8 & 127u;
    if (S32(value8) >= 0) goto done2746;
    if (value2 == value7) goto done2746;
    value8 = 0u;
    value1 = value1 + 2u;
    if (value2 < value1) {
        value1 = value7;
    } else {
        value8 = reader.varpayload(value12, value7, value1);
    }
    value6 = reader.appendvarbyte(value6, value8, 7);
    if (!reader.morevarbytes(value8)) goto done2746;
    if (value1 == value2) goto done2746;
    value8 = 0u;
    value7 = value1 + 1u;
    if (value2 < value7) {
        value7 = value1;
    } else {
        value8 = reader.varpayload(value12, value1, value7);
    }
    value6 = reader.appendvarbyte(value6, value8, 14);
    if (!reader.morevarbytes(value8)) goto done2746;
    if (value2 == value7) goto done2746;
    value1 = 0u;
    value8 = value7 + 1u;
    if (value2 < value8) {
        value8 = value7;
    } else {
        value1 = reader.varpayload(value12, value7, value8);
    }
    value6 = reader.appendvarbyte(value6, value1, 21);
    if (!reader.morevarbytes(value1)) goto done2746;
    if (value2 == value8) goto done2746;
    value1 = value8 + 1u;
    word1 = value1;
    if (value2 >= word1) {
        reader.seek(value1);
        word0 = load<U8>((value8 + value12), 0u);
        goto done2753;
    }
    word0 = 0u;
done2753:;
    value6 = (word0 << 28) | value6;
done2746:;
    store<U32>(value9, 0, value6);
    goto repeat2716;
done1513:;
    value4 = load<U32>(value10, 0);
    if (U32(load<U8>(value10, 60)) & 2u) {
        value8 = load<U32>(value4, 1388);
        goto done2754;
    }
    store<U8>(value4, 5, 1u);
    value8 = load<U32>(value4, 1388);
    value2 = value8;
    store<U32>(value2, 600, 0u);
    value7 = value8 + 592u;
    store<U32>(value7, 0, value10);
    value1 = load<U32>(value4, 1344);
    store<U64>((value8 + 7416u), 0u, 0ull);
    store<U32>(value2, 600, value1);
    store<U64>((value8 + 7424u), 0u, 0ull);
    store<U32>((value8 + 7432u), 0u, 0u);
    word0 = fillmemory((value8 + 604u), 0u, 6810u);
    store<U8>(value10, 60, (U32(load<U8>(value10, 60)) | 2u));
    value12 = load<U32>(value10, 0);
    value11 = load<U32>(value12, 1164);
    store<U16>(value8, 596, value11);
    value1 = load<U32>((value12 + 1168u), 0u);
    word0 = value1;
    value9 = value11 + 1u;
    word1 = value9;
    if (word0 >= word1) {
        value1 = load<U32>((value12 + 1172u), 0u);
        goto done2756;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value9);
    value5 = value12 + 1172u;
    value6 = load<U32>(value5, 0);
    value1 = allocblock((value2 << 2));
    value4 = copymemory(value1, value6, (value11 << 2));
    freeblock(value6);
    store<U32>(value5, 0, value4);
    store<U32>(value12, 1168, value2);
done2756:;
    store<U32>((value1 + (value11 << 2)), 0u, value7);
    store<U32>(value12, 1164, value9);
    if (!reader.bitoffset()) {
        value1 = reader.position();
        goto done2754;
    }
    reader.setbitoffset(0u);
    value1 = reader.position() + 1u;
    reader.seek(value1);
done2754:;
    word0 = value8;
    value2 = value1 + 1u;
    word1 = reader.readbyte(value1);
    store<U8>(word0, 7412, word1);
    goto repeat1442;
done1512:;
    value4 = load<U32>(value10, 0);
    if (U32(load<U8>(value10, 60)) & 2u) {
        value8 = load<U32>(value4, 1388);
        goto done2761;
    }
    store<U8>(value4, 5, 1u);
    value8 = load<U32>(value4, 1388);
    value2 = value8;
    store<U32>(value2, 600, 0u);
    value7 = value8 + 592u;
    store<U32>(value7, 0, value10);
    value1 = load<U32>(value4, 1344);
    store<U64>((value8 + 7416u), 0u, 0ull);
    store<U32>(value2, 600, value1);
    store<U64>((value8 + 7424u), 0u, 0ull);
    store<U32>((value8 + 7432u), 0u, 0u);
    word0 = fillmemory((value8 + 604u), 0u, 6810u);
    store<U8>(value10, 60, (U32(load<U8>(value10, 60)) | 2u));
    value12 = load<U32>(value10, 0);
    value11 = load<U32>(value12, 1164);
    store<U16>(value8, 596, value11);
    value1 = load<U32>((value12 + 1168u), 0u);
    word0 = value1;
    value9 = value11 + 1u;
    word1 = value9;
    if (word0 >= word1) {
        value1 = load<U32>((value12 + 1172u), 0u);
        goto done2763;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value9);
    value5 = value12 + 1172u;
    value6 = load<U32>(value5, 0);
    value1 = allocblock((value2 << 2));
    value4 = copymemory(value1, value6, (value11 << 2));
    freeblock(value6);
    store<U32>(value5, 0, value4);
    store<U32>(value12, 1168, value2);
done2763:;
    store<U32>((value1 + (value11 << 2)), 0u, value7);
    store<U32>(value12, 1164, value9);
    if (!reader.bitoffset()) {
        value1 = reader.position();
        goto done2761;
    }
    reader.setbitoffset(0u);
    value1 = reader.position() + 1u;
    reader.seek(value1);
done2761:;
    word0 = value8;
    value2 = value1 + 1u;
    word1 = reader.readbyte(value1);
    store<U8>(word0, 7413, word1);
    goto repeat1442;
done1511:;
    value2 = load<U8>(value10, 60);
    word0 = value2;
    if (word0 & 4u) {
        word0 = load<U32>(value10, 120);
        value6 = load<U32>(word0, 0);
        value2 = reader.position();
        goto done2768;
    }
    store<U32>(value10, 128, 0u);
    store<U32>(value10, 120, value10);
    value9 = load<U32>(value10, 0);
    value1 = load<U32>(value9, 1344);
    store<U64>(value10, 160, 0ull);
    store<U32>(value10, 156, value22);
    store<U32>(value10, 152, value22);
    store<U32>(value10, 148, 0u);
    store<U32>(value10, 144, value23);
    store<U32>(value10, 140, value23);
    store<U64>(value10, 132, 0ull);
    store<U32>(value10, 128, value1);
    store<U8>(value10, 60, (value2 | 4u));
    value8 = load<U32>(value9, 1176);
    store<U16>(value10, 124, value8);
    value1 = load<U32>((value9 + 1180u), 0u);
    word0 = value1;
    value6 = value8 + 1u;
    word1 = value6;
    if (word0 >= word1) {
        value1 = load<U32>((value9 + 1184u), 0u);
        goto done2770;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value6);
    value5 = value9 + 1184u;
    value7 = load<U32>(value5, 0);
    value1 = allocblock((value2 << 2));
    value4 = copymemory(value1, value7, (value8 << 2));
    freeblock(value7);
    store<U32>(value5, 0, value4);
    store<U32>(value9, 1180, value2);
done2770:;
    store<U32>((value1 + (value8 << 2)), 0u, value15);
    store<U32>(value9, 1176, value6);
    word0 = load<U32>(value10, 120);
    value6 = load<U32>(word0, 0);
    if (!reader.bitoffset()) {
        value2 = reader.position();
        goto done2768;
    }
    reader.setbitoffset(0u);
    value2 = reader.position() + 1u;
    reader.seek(value2);
done2768:;
    value7 = value2 + 4u;
    store<U32>(scratch14, 32, reader.readhandleat(value2));
    value4 = scratch14 + 8u;
    bindreference(value4, value6, (scratch14 + 32u));
    value2 = load<U32>(value10, 140);
    value1 = load<U32>(value10, 144);
    if (value4 != value23) {
        store<U32>(value2, 8, value1);
        store<U32>(load<U32>(value18, 0), 4u, value2);
        store<U32>(value18, 0, value23);
        value1 = load<U32>(scratch14, 12);
        store<U32>(value23, 0, load<U32>(scratch14, 8));
        if ((scratch14 + 8u) == value1) {
            store<U32>(value10, 140, value23);
            word0 = value18;
            goto done2776;
        }
        store<U32>(value10, 140, value1);
        store<U32>(value10, 144, load<U32>(scratch14, 16));
        store<U32>(value1, 8, value23);
        word0 = load<U32>(scratch14, 16) + 4u;
    done2776:;
        store<U32>(word0, 0, value23);
        store<U32>(scratch14, 8, 0u);
        value2 = scratch14 + 8u;
        store<U32>(scratch14, 16, value2);
        store<U32>(scratch14, 12, value2);
        value1 = value2;
    }
    store<U32>(value2, 8, value1);
    store<U32>(load<U32>(scratch14, 16), 4u, value2);
    goto repeat1442;
done1510:;
    value2 = load<U8>(value10, 60);
    word0 = value2;
    if (word0 & 4u) {
        word0 = load<U32>(value10, 120);
        value6 = load<U32>(word0, 0);
        value2 = reader.position();
        goto done2778;
    }
    store<U32>(value10, 128, 0u);
    store<U32>(value10, 120, value10);
    value9 = load<U32>(value10, 0);
    value1 = load<U32>(value9, 1344);
    store<U64>(value10, 160, 0ull);
    store<U32>(value10, 156, value22);
    store<U32>(value10, 152, value22);
    store<U32>(value10, 148, 0u);
    store<U32>(value10, 144, value23);
    store<U32>(value10, 140, value23);
    store<U64>(value10, 132, 0ull);
    store<U32>(value10, 128, value1);
    store<U8>(value10, 60, (value2 | 4u));
    value8 = load<U32>(value9, 1176);
    store<U16>(value10, 124, value8);
    value1 = load<U32>((value9 + 1180u), 0u);
    word0 = value1;
    value6 = value8 + 1u;
    word1 = value6;
    if (word0 >= word1) {
        value1 = load<U32>((value9 + 1184u), 0u);
        goto done2780;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value6);
    value5 = value9 + 1184u;
    value7 = load<U32>(value5, 0);
    value1 = allocblock((value2 << 2));
    value4 = copymemory(value1, value7, (value8 << 2));
    freeblock(value7);
    store<U32>(value5, 0, value4);
    store<U32>(value9, 1180, value2);
done2780:;
    store<U32>((value1 + (value8 << 2)), 0u, value15);
    store<U32>(value9, 1176, value6);
    word0 = load<U32>(value10, 120);
    value6 = load<U32>(word0, 0);
    if (!reader.bitoffset()) {
        value2 = reader.position();
        goto done2778;
    }
    reader.setbitoffset(0u);
    value2 = reader.position() + 1u;
    reader.seek(value2);
done2778:;
    value7 = value2 + 4u;
    store<U32>(scratch14, 32, reader.readhandleat(value2));
    value4 = scratch14 + 8u;
    bindreference(value4, value6, (scratch14 + 32u));
    value2 = load<U32>(value10, 152);
    value1 = load<U32>(value10, 156);
    if (value4 != value22) {
        store<U32>(value2, 8, value1);
        store<U32>(load<U32>(scratch13, 0), 4u, value2);
        store<U32>(scratch13, 0, value22);
        value1 = load<U32>(scratch14, 12);
        store<U32>(value22, 0, load<U32>(scratch14, 8));
        if ((scratch14 + 8u) == value1) {
            store<U32>(value10, 152, value22);
            word0 = scratch13;
            goto done2786;
        }
        store<U32>(value10, 152, value1);
        store<U32>(value10, 156, load<U32>(scratch14, 16));
        store<U32>(value1, 8, value22);
        word0 = load<U32>(scratch14, 16) + 4u;
    done2786:;
        store<U32>(word0, 0, value22);
        store<U32>(scratch14, 8, 0u);
        value2 = scratch14 + 8u;
        store<U32>(scratch14, 16, value2);
        store<U32>(scratch14, 12, value2);
        value1 = value2;
    }
    store<U32>(value2, 8, value1);
    store<U32>(load<U32>(scratch14, 16), 4u, value2);
    goto repeat1442;
done1509:;
    value11 = owners1540(value10);
    word0 = load<U32>(value11, 0);
    value8 = load<U32>(word0, 0);
    store<U32>(scratch14, 32, reader.readhandleat(reader.alignbyte()));
    value2 = scratch14 + 8u;
    bindreference(value2, value8, (scratch14 + 32u));
    value1 = load<U32>(value11, 16);
    value8 = value11 + 20u;
    value7 = load<U32>(value8, 0);
    value4 = value11 + 12u;
    word1 = value4;
    if (value2 != word1) {
        store<U32>(value1, 8, value7);
        store<U32>(load<U32>(value11, 20), 4u, value1);
        store<U32>(value11, 20, value4);
        value1 = load<U32>(scratch14, 12);
        store<U32>(value11, 12, load<U32>(scratch14, 8));
        if ((scratch14 + 8u) == value1) {
            store<U32>(value11, 16, value4);
            goto done2792;
        }
        store<U32>(value11, 16, value1);
        store<U32>(value11, 20, load<U32>(scratch14, 16));
        store<U32>(value1, 8, value4);
        value8 = load<U32>(scratch14, 16) + 4u;
    done2792:;
        store<U32>(value8, 0, value4);
        store<U32>(scratch14, 8, 0u);
        value1 = scratch14 + 8u;
        store<U32>(scratch14, 16, value1);
        store<U32>(scratch14, 12, value1);
        value7 = value1;
    }
    store<U32>(value1, 8, value7);
    store<U32>(load<U32>(scratch14, 16), 4u, value1);
    goto repeat1442;
done1508:;
    value4 = load<U32>(value10, 0);
    if (U32(load<U8>(value10, 60)) & 16u) {
        value7 = load<U32>(value4, 1388) + 7452u;
        goto done1452;
    }
    store<U8>(value4, 6, 1u);
    value9 = load<U32>(value4, 1388);
    value7 = owners649((value9 + 7440u), value10);
    store<U8>(value10, 60, (U32(load<U8>(value10, 60)) | 16u));
    value12 = load<U32>(value10, 0);
    value11 = load<U32>(value12, 1232);
    store<U16>((value9 + 7444u), 0u, value11);
    value1 = load<U32>((value12 + 1236u), 0u);
    word0 = value1;
    value8 = value11 + 1u;
    word1 = value8;
    if (word0 >= word1) {
        value1 = load<U32>((value12 + 1240u), 0u);
        goto done2795;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value8);
    value5 = value12 + 1240u;
    value6 = load<U32>(value5, 0);
    value1 = allocblock((value2 << 2));
    value4 = copymemory(value1, value6, (value11 << 2));
    freeblock(value6);
    store<U32>(value5, 0, value4);
    store<U32>(value12, 1236, value2);
done2795:;
    store<U32>((value1 + (value11 << 2)), 0u, value7);
    store<U32>(value12, 1232, value8);
    value7 = value9 + 7452u;
    value8 = reader.data();
    value2 = reader.length();
    if (!reader.bitoffset()) {
        value1 = reader.position();
        goto done1452;
    }
    value6 = 0u;
    reader.setbitoffset(0u);
    value9 = reader.position();
    value1 = value9 + 1u;
    reader.seek(value1);
    value4 = value9 + 2u;
    word0 = value4;
    if (word0 > value2) goto done1451;
    reader.seek(value4);
    value1 = load<S8>((value1 + value8), 0u);
    value6 = value1 & 127u;
    if (S32(value1) >= 0) goto done1451;
    if (value2 == value4) goto done1451;
    value5 = 0u;
    value1 = value9 + 3u;
    if (value2 < value1) {
        value1 = value4;
    } else {
        value5 = reader.varpayload(value8, value4, value1);
    }
    value6 = reader.appendvarbyte(value6, value5, 7);
    if (!reader.morevarbytes(value5)) goto done1451;
    if (value1 == value2) goto done1451;
    value5 = 0u;
    value4 = value1 + 1u;
    if (value2 < value4) {
        value4 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value4);
    }
    value6 = reader.appendvarbyte(value6, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1451;
    if (value2 == value4) goto done1451;
    value1 = 0u;
    value5 = value4 + 1u;
    if (value2 < value5) {
        value5 = value4;
    } else {
        value1 = reader.varpayload(value8, value4, value5);
    }
    value6 = reader.appendvarbyte(value6, value1, 21);
    if (!reader.morevarbytes(value1)) goto done1451;
    if (value2 == value5) goto done1451;
    value1 = value5 + 1u;
    word1 = value1;
    if (value2 >= word1) {
        reader.seek(value1);
        word0 = load<U8>((value5 + value8), 0u);
        goto done2805;
    }
    word0 = 0u;
done2805:;
    value6 = (word0 << 28) | value6;
    goto done1451;
done1507:;
    value4 = load<U32>(value10, 0);
    if (U32(load<U8>(value10, 60)) & 16u) {
        value7 = load<U32>(value4, 1388) + 7456u;
        goto done1454;
    }
    store<U8>(value4, 6, 1u);
    value9 = load<U32>(value4, 1388);
    value7 = owners649((value9 + 7440u), value10);
    store<U8>(value10, 60, (U32(load<U8>(value10, 60)) | 16u));
    value12 = load<U32>(value10, 0);
    value11 = load<U32>(value12, 1232);
    store<U16>((value9 + 7444u), 0u, value11);
    value1 = load<U32>((value12 + 1236u), 0u);
    word0 = value1;
    value8 = value11 + 1u;
    word1 = value8;
    if (word0 >= word1) {
        value1 = load<U32>((value12 + 1240u), 0u);
        goto done2807;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value8);
    value5 = value12 + 1240u;
    value6 = load<U32>(value5, 0);
    value1 = allocblock((value2 << 2));
    value4 = copymemory(value1, value6, (value11 << 2));
    freeblock(value6);
    store<U32>(value5, 0, value4);
    store<U32>(value12, 1236, value2);
done2807:;
    store<U32>((value1 + (value11 << 2)), 0u, value7);
    store<U32>(value12, 1232, value8);
    value7 = value9 + 7456u;
    value8 = reader.data();
    value2 = reader.length();
    if (!reader.bitoffset()) {
        value1 = reader.position();
        goto done1454;
    }
    value6 = 0u;
    reader.setbitoffset(0u);
    value9 = reader.position();
    value1 = value9 + 1u;
    reader.seek(value1);
    value4 = value9 + 2u;
    word0 = value4;
    if (word0 > value2) goto done1453;
    reader.seek(value4);
    value1 = load<S8>((value1 + value8), 0u);
    value6 = value1 & 127u;
    if (S32(value1) >= 0) goto done1453;
    if (value2 == value4) goto done1453;
    value5 = 0u;
    value1 = value9 + 3u;
    if (value2 < value1) {
        value1 = value4;
    } else {
        value5 = reader.varpayload(value8, value4, value1);
    }
    value6 = reader.appendvarbyte(value6, value5, 7);
    if (!reader.morevarbytes(value5)) goto done1453;
    if (value1 == value2) goto done1453;
    value5 = 0u;
    value4 = value1 + 1u;
    if (value2 < value4) {
        value4 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value4);
    }
    value6 = reader.appendvarbyte(value6, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1453;
    if (value2 == value4) goto done1453;
    value1 = 0u;
    value5 = value4 + 1u;
    if (value2 < value5) {
        value5 = value4;
    } else {
        value1 = reader.varpayload(value8, value4, value5);
    }
    value6 = reader.appendvarbyte(value6, value1, 21);
    if (!reader.morevarbytes(value1)) goto done1453;
    if (value2 == value5) goto done1453;
    value1 = value5 + 1u;
    word1 = value1;
    if (value2 >= word1) {
        reader.seek(value1);
        word0 = load<U8>((value5 + value8), 0u);
        goto done2817;
    }
    word0 = 0u;
done2817:;
    value6 = (word0 << 28) | value6;
    goto done1453;
done1506:;
    value1 = load<U32>(value10, 0);
    if (U32(load<U8>(value10, 60)) & 16u) {
        value8 = load<U32>(value1, 1388);
        goto done2818;
    }
    store<U8>(value1, 6, 1u);
    value8 = load<U32>(value1, 1388);
    value7 = owners649((value8 + 7440u), value10);
    store<U8>(value10, 60, (U32(load<U8>(value10, 60)) | 16u));
    value12 = load<U32>(value10, 0);
    value11 = load<U32>(value12, 1232);
    store<U16>((value8 + 7444u), 0u, value11);
    value1 = load<U32>((value12 + 1236u), 0u);
    word0 = value1;
    value9 = value11 + 1u;
    word1 = value9;
    if (word0 >= word1) {
        value1 = load<U32>((value12 + 1240u), 0u);
        goto done2820;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value9);
    value5 = value12 + 1240u;
    value6 = load<U32>(value5, 0);
    value1 = allocblock((value2 << 2));
    value4 = copymemory(value1, value6, (value11 << 2));
    freeblock(value6);
    store<U32>(value5, 0, value4);
    store<U32>(value12, 1236, value2);
done2820:;
    store<U32>((value1 + (value11 << 2)), 0u, value7);
    store<U32>(value12, 1232, value9);
done2818:;
    value11 = value8 + 7460u;
    value17 = 0u;
repeat2823:;
    value12 = reader.data();
    value8 = reader.length();
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value9 = 1u;
        value4 = reader.position();
        value1 = value4 + 1u;
        reader.seek(value1);
        value5 = value4 + 2u;
        word1 = value5;
        if (value8 < word1) {
            value5 = value1;
            goto done2824;
        }
        reader.seek(value5);
        value1 = load<S8>((value1 + value12), 0u);
        value2 = value1 & 127u;
        if (S32(value1) >= 0) goto done2825;
        if (value5 == value8) goto done2825;
        value6 = 0u;
        value1 = value4 + 3u;
        word0 = value1;
        if (word0 <= value8) goto done2827;
        value1 = value5;
        goto done2826;
    }
    value9 = 1u;
    value1 = reader.position();
    value5 = value1 + 1u;
    word1 = value5;
    if (value8 < word1) {
        value5 = value1;
        goto done2824;
    }
    reader.seek(value5);
    value4 = load<S8>((value1 + value12), 0u);
    value2 = value4 & 127u;
    if (S32(value4) >= 0) goto done2825;
    if (value5 == value8) goto done2825;
    value6 = 0u;
    value1 = value1 + 2u;
    if (value8 < value1) {
        value1 = value5;
    } else {
        value6 = reader.varpayload(value12, value5, value1);
    }
    value2 = reader.appendvarbyte(value2, value6, 7);
    if (!reader.morevarbytes(value6)) {
        value5 = value1;
        goto done2825;
    }
    if (value1 == value8) {
        value5 = value1;
        goto done2825;
    }
    value6 = 0u;
    value5 = value1 + 1u;
    if (value8 < value5) {
        value5 = value1;
    } else {
        value6 = reader.varpayload(value12, value1, value5);
    }
    value2 = reader.appendvarbyte(value2, value6, 14);
    if (!reader.morevarbytes(value6)) goto done2825;
    if (value5 == value8) goto done2825;
    value6 = 0u;
    value1 = value5 + 1u;
    if (value8 < value1) {
        value1 = value5;
    } else {
        value6 = reader.varpayload(value12, value5, value1);
    }
    value2 = reader.appendvarbyte(value2, value6, 21);
    if (!reader.morevarbytes(value6)) {
        value5 = value1;
        goto done2825;
    }
    if (value1 == value8) {
        value5 = value1;
        goto done2825;
    }
    value6 = 0u;
    value5 = value1 + 1u;
    word1 = value5;
    if (value8 < word1) {
        value5 = value1;
        goto done2841;
    }
    reader.seek(value5);
    value6 = U32(load<U8>((value1 + value12), 0u));
done2841:;
    value2 = (value6 << 28) | value2;
    goto done2825;
done2827:;
    reader.seek(value1);
    value6 = U32(load<U8>((value5 + value12), 0u));
done2826:;
    value2 = ((value6 & 127u) << 7) | value2;
    if (S32(S8(value6)) >= 0) {
        value5 = value1;
        goto done2825;
    }
    if (value1 == value8) {
        value5 = value1;
        goto done2825;
    }
    value6 = 0u;
    value5 = value1 + 1u;
    if (value8 < value5) {
        value5 = value1;
    } else {
        value6 = reader.varpayload(value12, value1, value5);
    }
    value2 = reader.appendvarbyte(value2, value6, 14);
    if (!reader.morevarbytes(value6)) goto done2825;
    if (value5 == value8) goto done2825;
    value6 = 0u;
    value1 = value5 + 1u;
    if (value8 < value1) {
        value1 = value5;
    } else {
        value6 = reader.varpayload(value12, value5, value1);
    }
    value2 = reader.appendvarbyte(value2, value6, 21);
    if (!reader.morevarbytes(value6)) {
        value5 = value1;
        goto done2825;
    }
    if (value1 == value8) {
        value5 = value1;
        goto done2825;
    }
    value6 = 0u;
    value5 = value1 + 1u;
    word1 = value5;
    if (value8 < word1) {
        value5 = value1;
        goto done2851;
    }
    reader.seek(value5);
    value6 = U32(load<U8>((value1 + value12), 0u));
done2851:;
    value2 = (value6 << 28) | value2;
done2825:;
    value9 = value2 ^ 1u;
    word0 = value9;
    if (!word0) goto repeat1442;
done2824:;
    value2 = value5 + value12;
    value6 = value2;
    if (value5 >= value8) goto done2853;
    value7 = value8 + value12;
    value1 = value5;
    do {
        value4 = value1 + 1u;
        if (!reader.readtextbyte(value12, value1)) goto done2853;
        ++value6;
        value1 = value4;
    } while (value1 != value8);
    value6 = value7;
done2853:;
    value8 = value6 - value2;
    word0 = value8;
    if (word0 >= 4294967280u) goto done1463;
    value17 = value9 + value17;
    value7 = (value17 * 12u) + value11;
    value1 = value8 <= 10u ? reader.shorttext(scratch14, value8) : reader.longtext(scratch14, value8);
    value7 = value7 - 12u;
    if (value2 == value6) goto done2857;
    value8 = 0u;
    value4 = (value6 - (value5 + value12)) & 7u;
    if (value4) {
        do {
            store<U8>(value1, 0, U32(load<U8>(value2, 0)));
            ++value1;
            ++value2;
            ++value8;
            word0 = value8;
        } while (word0 != value4);
    }
    if ((((value5 ^ 4294967295u) + value6) - value12) < 7u) goto done2857;
    do {
        store<U8>(value1, 0, U32(load<U8>(value2, 0)));
        store<U8>(value1, 1, U32(load<U8>(value2, 1)));
        store<U8>(value1, 2, U32(load<U8>(value2, 2)));
        store<U8>(value1, 3, U32(load<U8>(value2, 3)));
        store<U8>(value1, 4, U32(load<U8>(value2, 4)));
        store<U8>(value1, 5, U32(load<U8>(value2, 5)));
        store<U8>(value1, 6, U32(load<U8>(value2, 6)));
        store<U8>(value1, 7, U32(load<U8>(value2, 7)));
        value1 = value1 + 8u;
        value2 = value2 + 8u;
        word0 = value2;
    } while (word0 != value6);
done2857:;
    store<U8>(value1, 0, 0u);
    textview{value7}.release();
    store<U64>(value7, 0, load<U64>(scratch14, 8));
    store<U32>(value7, 8, load<U32>(scratch14, 16));
    goto repeat2823;
done1505:;
    value2 = load<U32>(value10, 0);
    if (U32(load<U8>(value10, 60)) & 16u) {
        value8 = load<U32>(value2, 1388);
        goto done2862;
    }
    store<U8>(value2, 6, 1u);
    value8 = load<U32>(value2, 1388);
    value7 = owners649((value8 + 7440u), value10);
    store<U8>(value10, 60, (U32(load<U8>(value10, 60)) | 16u));
    value12 = load<U32>(value10, 0);
    value11 = load<U32>(value12, 1232);
    store<U16>((value8 + 7444u), 0u, value11);
    value1 = load<U32>((value12 + 1236u), 0u);
    word0 = value1;
    value9 = value11 + 1u;
    word1 = value9;
    if (word0 >= word1) {
        value1 = load<U32>((value12 + 1240u), 0u);
        goto done2864;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value9);
    value5 = value12 + 1240u;
    value6 = load<U32>(value5, 0);
    value1 = allocblock((value2 << 2));
    value4 = copymemory(value1, value6, (value11 << 2));
    freeblock(value6);
    store<U32>(value5, 0, value4);
    store<U32>(value12, 1236, value2);
done2864:;
    store<U32>((value1 + (value11 << 2)), 0u, value7);
    store<U32>(value12, 1232, value9);
    if (!reader.bitoffset()) {
        value1 = reader.position();
        goto done2862;
    }
    reader.setbitoffset(0u);
    value1 = reader.position() + 1u;
    reader.seek(value1);
done2862:;
    word0 = value8;
    value2 = value1 + 4u;
    word1 = value2;
    if (word1 <= reader.length()) {
        word1 = reader.data() + value1;
        value31 = load<F32>(word1, 0);
        reader.seek(value2);
        value32 = __builtin_fabsf(value31);
        word4 = value32 >= __builtin_inff();
        word3 = value32 < 1.1754944e-38f;
        real1 = word3 ? 0.0f : (U32(value31 == value31) ? (word4 ? 0.0f : value31) : 0.0f);
        goto done2868;
    }
    real1 = 0.0f;
done2868:;
    store<F32>(word0, 10980, real1);
    goto repeat1442;
done1504:;
    value1 = load<U32>(value10, 0);
    if (U32(load<U8>(value10, 60)) & 16u) {
        value8 = load<U32>(value1, 1388);
        word0 = 0u;
        goto done2869;
    }
    store<U8>(value1, 6, 1u);
    value8 = load<U32>(value1, 1388);
    value7 = owners649((value8 + 7440u), value10);
    store<U8>(value10, 60, (U32(load<U8>(value10, 60)) | 16u));
    value12 = load<U32>(value10, 0);
    value11 = load<U32>(value12, 1232);
    store<U16>((value8 + 7444u), 0u, value11);
    value1 = load<U32>((value12 + 1236u), 0u);
    word0 = value1;
    value9 = value11 + 1u;
    word1 = value9;
    if (word0 >= word1) {
        value1 = load<U32>((value12 + 1240u), 0u);
        goto done2871;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value9);
    value5 = value12 + 1240u;
    value6 = load<U32>(value5, 0);
    value1 = allocblock((value2 << 2));
    value4 = copymemory(value1, value6, (value11 << 2));
    freeblock(value6);
    store<U32>(value5, 0, value4);
    store<U32>(value12, 1236, value2);
done2871:;
    store<U32>((value1 + (value11 << 2)), 0u, value7);
    store<U32>(value12, 1232, value9);
    value2 = reader.length();
    word0 = reader.bitoffset();
done2869:;
    value7 = word0;
    value11 = value8 + 10984u;
    value5 = 0u;
    value6 = value7;
repeat2874:;
    value12 = reader.data();
    if (value6) {
        value7 = 0u;
        reader.setbitoffset(0u);
        value6 = 1u;
        value8 = reader.position();
        value4 = value8 + 1u;
        reader.seek(value4);
        value1 = value8 + 2u;
        word1 = value1;
        if (value2 < word1) {
            value1 = value4;
            goto done2875;
        }
        reader.seek(value1);
        value4 = load<S8>((value4 + value12), 0u);
        value6 = value4 & 127u;
        if (S32(value4) >= 0) goto done2876;
        if (value1 == value2) goto done2876;
        value8 = value8 + 3u;
        word0 = value8;
        if (word0 <= value2) goto done2878;
        value8 = value1;
        word0 = 0u;
        goto done2877;
    }
    value6 = 1u;
    value4 = reader.position();
    value1 = value4 + 1u;
    word1 = value1;
    if (value2 < word1) {
        value1 = value4;
        goto done2875;
    }
    reader.seek(value1);
    value8 = load<S8>((value4 + value12), 0u);
    value6 = value8 & 127u;
    if (S32(value8) >= 0) goto done2876;
    if (value1 == value2) goto done2876;
    value9 = 0u;
    value8 = value4 + 2u;
    if (value2 < value8) {
        value8 = value1;
    } else {
        value9 = reader.varpayload(value12, value1, value8);
    }
    value6 = reader.appendvarbyte(value6, value9, 7);
    if (!reader.morevarbytes(value9)) {
        value1 = value8;
        goto done2876;
    }
    if (value2 == value8) {
        value1 = value8;
        goto done2876;
    }
    value9 = 0u;
    value1 = value8 + 1u;
    if (value2 < value1) {
        value1 = value8;
    } else {
        value9 = reader.varpayload(value12, value8, value1);
    }
    value6 = reader.appendvarbyte(value6, value9, 14);
    if (!reader.morevarbytes(value9)) goto done2876;
    if (value1 == value2) goto done2876;
    value9 = 0u;
    value8 = value1 + 1u;
    if (value2 < value8) {
        value8 = value1;
    } else {
        value9 = reader.varpayload(value12, value1, value8);
    }
    value6 = reader.appendvarbyte(value6, value9, 21);
    if (!reader.morevarbytes(value9)) {
        value1 = value8;
        goto done2876;
    }
    if (value2 == value8) {
        value1 = value8;
        goto done2876;
    }
    value9 = 0u;
    value1 = value8 + 1u;
    word1 = value1;
    if (value2 < word1) {
        value1 = value8;
        goto done2892;
    }
    reader.seek(value1);
    value9 = U32(load<U8>((value8 + value12), 0u));
done2892:;
    value6 = (value9 << 28) | value6;
    goto done2876;
done2878:;
    reader.seek(value8);
    word0 = load<U8>((value1 + value12), 0u);
done2877:;
    value1 = word0;
    value6 = ((value1 & 127u) << 7) | value6;
    if (S32(S8(value1)) >= 0) {
        value1 = value8;
        goto done2876;
    }
    if (value2 == value8) {
        value1 = value8;
        goto done2876;
    }
    value1 = value8 + 1u;
    word1 = value1;
    if (value2 < word1) {
        value1 = value8;
        word0 = 0u;
        goto done2896;
    }
    reader.seek(value1);
    word0 = load<U8>((value8 + value12), 0u);
done2896:;
    value4 = word0;
    value6 = ((word0 & 127u) << 14) | value6;
    if (S32(S8(value4)) >= 0) goto done2876;
    if (value1 == value2) goto done2876;
    value8 = value1 + 1u;
    word1 = value8;
    if (value2 < word1) {
        value8 = value1;
        word0 = 0u;
        goto done2898;
    }
    reader.seek(value8);
    word0 = load<U8>((value1 + value12), 0u);
done2898:;
    value1 = word0;
    value6 = ((word0 & 127u) << 21) | value6;
    if (S32(S8(value1)) >= 0) {
        value1 = value8;
        goto done2876;
    }
    if (value2 == value8) {
        value1 = value8;
        goto done2876;
    }
    value1 = value8 + 1u;
    word1 = value1;
    if (value2 < word1) {
        value1 = value8;
        word0 = 0u;
        goto done2902;
    }
    reader.seek(value1);
    word0 = load<U8>((value8 + value12), 0u);
done2902:;
    value6 = (word0 << 28) | value6;
done2876:;
    value6 = value6 ^ 1u;
    word0 = value6;
    if (!word0) goto repeat1442;
done2875:;
    value5 = value5 + value6;
    value9 = ((value5 << 3) + value11) - 8u;
    value6 = 0u;
    value4 = value1 + 1u;
    word0 = value4;
    if (word0 > value2) goto done2907;
    value8 = U32(load<U8>((value1 + value12), 0u));
    value6 = value7 + 1u;
    reader.setbitoffset(value6);
    value8 = value8 & (1u << (value7 & 31));
    if (value6 == 8u) {
        value7 = 0u;
        reader.setbitoffset(0u);
        reader.seek(value4);
        value6 = 0u;
        if (!(value8 & 255u)) goto done2907;
        store<U8>(value9, 4, 1u);
        store<U32>(value9, 0, 0u);
        goto done2905;
    }
    if (!((value8 & 255u))) {
        value7 = value6;
    done2907:;
        if (!load<U8>(value9, 4)) goto repeat2874;
        store<U8>(value9, 4, 0u);
        goto repeat2874;
    }
    store<U8>(value9, 4, 1u);
    store<U32>(value9, 0, 0u);
    if (value6) {
        reader.setbitoffset(0u);
        reader.seek(value4);
    done2905:;
        value1 = value4;
    }
    word0 = value9;
    value4 = value1 + 4u;
    word2 = value4;
    if (value2 >= word2) {
        value31 = load<F32>((value1 + value12), 0u);
        reader.seek(value4);
        value32 = __builtin_fabsf(value31);
        word4 = value32 >= __builtin_inff();
        word3 = value32 < 1.1754944e-38f;
        real1 = word3 ? 0.0f : (U32(value31 == value31) ? (word4 ? 0.0f : value31) : 0.0f);
        goto done2909;
    }
    real1 = 0.0f;
done2909:;
    store<F32>(word0, 0, real1);
    value7 = 0u;
    value6 = 0u;
    goto repeat2874;
done1503:;
    value4 = load<U32>(value10, 0);
    if (U32(load<U8>(value10, 60)) & 16u) {
        value7 = load<U32>(value4, 1388) + 13624u;
        goto done1456;
    }
    store<U8>(value4, 6, 1u);
    value9 = load<U32>(value4, 1388);
    value7 = owners649((value9 + 7440u), value10);
    store<U8>(value10, 60, (U32(load<U8>(value10, 60)) | 16u));
    value12 = load<U32>(value10, 0);
    value11 = load<U32>(value12, 1232);
    store<U16>((value9 + 7444u), 0u, value11);
    value1 = load<U32>((value12 + 1236u), 0u);
    word0 = value1;
    value8 = value11 + 1u;
    word1 = value8;
    if (word0 >= word1) {
        value1 = load<U32>((value12 + 1240u), 0u);
        goto done2911;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value8);
    value5 = value12 + 1240u;
    value6 = load<U32>(value5, 0);
    value1 = allocblock((value2 << 2));
    value4 = copymemory(value1, value6, (value11 << 2));
    freeblock(value6);
    store<U32>(value5, 0, value4);
    store<U32>(value12, 1236, value2);
done2911:;
    store<U32>((value1 + (value11 << 2)), 0u, value7);
    store<U32>(value12, 1232, value8);
    value7 = value9 + 13624u;
    value8 = reader.data();
    value2 = reader.length();
    if (!reader.bitoffset()) {
        value1 = reader.position();
        goto done1456;
    }
    value6 = 0u;
    reader.setbitoffset(0u);
    value9 = reader.position();
    value1 = value9 + 1u;
    reader.seek(value1);
    value4 = value9 + 2u;
    word0 = value4;
    if (word0 > value2) goto done1455;
    reader.seek(value4);
    value1 = load<S8>((value1 + value8), 0u);
    value6 = value1 & 127u;
    if (S32(value1) >= 0) goto done1455;
    if (value2 == value4) goto done1455;
    value5 = 0u;
    value1 = value9 + 3u;
    if (value2 < value1) {
        value1 = value4;
    } else {
        value5 = reader.varpayload(value8, value4, value1);
    }
    value6 = reader.appendvarbyte(value6, value5, 7);
    if (!reader.morevarbytes(value5)) goto done1455;
    if (value1 == value2) goto done1455;
    value5 = 0u;
    value4 = value1 + 1u;
    if (value2 < value4) {
        value4 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value4);
    }
    value6 = reader.appendvarbyte(value6, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1455;
    if (value2 == value4) goto done1455;
    value1 = 0u;
    value5 = value4 + 1u;
    if (value2 < value5) {
        value5 = value4;
    } else {
        value1 = reader.varpayload(value8, value4, value5);
    }
    value6 = reader.appendvarbyte(value6, value1, 21);
    if (!reader.morevarbytes(value1)) goto done1455;
    if (value2 == value5) goto done1455;
    value1 = value5 + 1u;
    word1 = value1;
    if (value2 >= word1) {
        reader.seek(value1);
        word0 = load<U8>((value5 + value8), 0u);
        goto done2921;
    }
    word0 = 0u;
done2921:;
    value6 = (word0 << 28) | value6;
    goto done1455;
done1502:;
    value1 = load<U32>(value10, 0);
    if (U32(load<U8>(value10, 60)) & 16u) {
        value8 = load<U32>(value1, 1388);
        goto done2922;
    }
    store<U8>(value1, 6, 1u);
    value8 = load<U32>(value1, 1388);
    value7 = owners649((value8 + 7440u), value10);
    store<U8>(value10, 60, (U32(load<U8>(value10, 60)) | 16u));
    value12 = load<U32>(value10, 0);
    value11 = load<U32>(value12, 1232);
    store<U16>((value8 + 7444u), 0u, value11);
    value1 = load<U32>((value12 + 1236u), 0u);
    word0 = value1;
    value9 = value11 + 1u;
    word1 = value9;
    if (word0 >= word1) {
        value1 = load<U32>((value12 + 1240u), 0u);
        goto done2924;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value9);
    value5 = value12 + 1240u;
    value6 = load<U32>(value5, 0);
    value1 = allocblock((value2 << 2));
    value4 = copymemory(value1, value6, (value11 << 2));
    freeblock(value6);
    store<U32>(value5, 0, value4);
    store<U32>(value12, 1236, value2);
done2924:;
    store<U32>((value1 + (value11 << 2)), 0u, value7);
    store<U32>(value12, 1232, value9);
done2922:;
    value11 = value8 + 13628u;
    value17 = 0u;
repeat2927:;
    value12 = reader.data();
    value8 = reader.length();
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value9 = 1u;
        value4 = reader.position();
        value1 = value4 + 1u;
        reader.seek(value1);
        value5 = value4 + 2u;
        word1 = value5;
        if (value8 < word1) {
            value5 = value1;
            goto done2928;
        }
        reader.seek(value5);
        value1 = load<S8>((value1 + value12), 0u);
        value2 = value1 & 127u;
        if (S32(value1) >= 0) goto done2929;
        if (value5 == value8) goto done2929;
        value6 = 0u;
        value1 = value4 + 3u;
        word0 = value1;
        if (word0 <= value8) goto done2931;
        value1 = value5;
        goto done2930;
    }
    value9 = 1u;
    value1 = reader.position();
    value5 = value1 + 1u;
    word1 = value5;
    if (value8 < word1) {
        value5 = value1;
        goto done2928;
    }
    reader.seek(value5);
    value4 = load<S8>((value1 + value12), 0u);
    value2 = value4 & 127u;
    if (S32(value4) >= 0) goto done2929;
    if (value5 == value8) goto done2929;
    value6 = 0u;
    value1 = value1 + 2u;
    if (value8 < value1) {
        value1 = value5;
    } else {
        value6 = reader.varpayload(value12, value5, value1);
    }
    value2 = reader.appendvarbyte(value2, value6, 7);
    if (!reader.morevarbytes(value6)) {
        value5 = value1;
        goto done2929;
    }
    if (value1 == value8) {
        value5 = value1;
        goto done2929;
    }
    value6 = 0u;
    value5 = value1 + 1u;
    if (value8 < value5) {
        value5 = value1;
    } else {
        value6 = reader.varpayload(value12, value1, value5);
    }
    value2 = reader.appendvarbyte(value2, value6, 14);
    if (!reader.morevarbytes(value6)) goto done2929;
    if (value5 == value8) goto done2929;
    value6 = 0u;
    value1 = value5 + 1u;
    if (value8 < value1) {
        value1 = value5;
    } else {
        value6 = reader.varpayload(value12, value5, value1);
    }
    value2 = reader.appendvarbyte(value2, value6, 21);
    if (!reader.morevarbytes(value6)) {
        value5 = value1;
        goto done2929;
    }
    if (value1 == value8) {
        value5 = value1;
        goto done2929;
    }
    value6 = 0u;
    value5 = value1 + 1u;
    word1 = value5;
    if (value8 < word1) {
        value5 = value1;
        goto done2945;
    }
    reader.seek(value5);
    value6 = U32(load<U8>((value1 + value12), 0u));
done2945:;
    value2 = (value6 << 28) | value2;
    goto done2929;
done2931:;
    reader.seek(value1);
    value6 = U32(load<U8>((value5 + value12), 0u));
done2930:;
    value2 = ((value6 & 127u) << 7) | value2;
    if (S32(S8(value6)) >= 0) {
        value5 = value1;
        goto done2929;
    }
    if (value1 == value8) {
        value5 = value1;
        goto done2929;
    }
    value6 = 0u;
    value5 = value1 + 1u;
    if (value8 < value5) {
        value5 = value1;
    } else {
        value6 = reader.varpayload(value12, value1, value5);
    }
    value2 = reader.appendvarbyte(value2, value6, 14);
    if (!reader.morevarbytes(value6)) goto done2929;
    if (value5 == value8) goto done2929;
    value6 = 0u;
    value1 = value5 + 1u;
    if (value8 < value1) {
        value1 = value5;
    } else {
        value6 = reader.varpayload(value12, value5, value1);
    }
    value2 = reader.appendvarbyte(value2, value6, 21);
    if (!reader.morevarbytes(value6)) {
        value5 = value1;
        goto done2929;
    }
    if (value1 == value8) {
        value5 = value1;
        goto done2929;
    }
    value6 = 0u;
    value5 = value1 + 1u;
    word1 = value5;
    if (value8 < word1) {
        value5 = value1;
        goto done2955;
    }
    reader.seek(value5);
    value6 = U32(load<U8>((value1 + value12), 0u));
done2955:;
    value2 = (value6 << 28) | value2;
done2929:;
    value9 = value2 ^ 1u;
    word0 = value9;
    if (!word0) goto repeat1442;
done2928:;
    value2 = value5 + value12;
    value6 = value2;
    if (value5 >= value8) goto done2957;
    value7 = value8 + value12;
    value1 = value5;
    do {
        value4 = value1 + 1u;
        if (!reader.readtextbyte(value12, value1)) goto done2957;
        ++value6;
        value1 = value4;
    } while (value1 != value8);
    value6 = value7;
done2957:;
    value8 = value6 - value2;
    word0 = value8;
    if (word0 >= 4294967280u) goto done1463;
    value17 = value9 + value17;
    value7 = (value17 * 12u) + value11;
    value1 = value8 <= 10u ? reader.shorttext(scratch14, value8) : reader.longtext(scratch14, value8);
    value7 = value7 - 12u;
    if (value2 == value6) goto done2961;
    value8 = 0u;
    value4 = (value6 - (value5 + value12)) & 7u;
    if (value4) {
        do {
            store<U8>(value1, 0, U32(load<U8>(value2, 0)));
            ++value1;
            ++value2;
            ++value8;
            word0 = value8;
        } while (word0 != value4);
    }
    if ((((value5 ^ 4294967295u) + value6) - value12) < 7u) goto done2961;
    do {
        store<U8>(value1, 0, U32(load<U8>(value2, 0)));
        store<U8>(value1, 1, U32(load<U8>(value2, 1)));
        store<U8>(value1, 2, U32(load<U8>(value2, 2)));
        store<U8>(value1, 3, U32(load<U8>(value2, 3)));
        store<U8>(value1, 4, U32(load<U8>(value2, 4)));
        store<U8>(value1, 5, U32(load<U8>(value2, 5)));
        store<U8>(value1, 6, U32(load<U8>(value2, 6)));
        store<U8>(value1, 7, U32(load<U8>(value2, 7)));
        value1 = value1 + 8u;
        value2 = value2 + 8u;
        word0 = value2;
    } while (word0 != value6);
done2961:;
    store<U8>(value1, 0, 0u);
    textview{value7}.release();
    store<U64>(value7, 0, load<U64>(scratch14, 8));
    store<U32>(value7, 8, load<U32>(scratch14, 16));
    goto repeat2927;
done1501:;
    value1 = load<U32>(value10, 0);
    if (U32(load<U8>(value10, 60)) & 16u) {
        value7 = load<U32>(value1, 1388);
        word0 = 0u;
        goto done2966;
    }
    store<U8>(value1, 6, 1u);
    value7 = load<U32>(value1, 1388);
    value6 = owners649((value7 + 7440u), value10);
    store<U8>(value10, 60, (U32(load<U8>(value10, 60)) | 16u));
    value12 = load<U32>(value10, 0);
    value11 = load<U32>(value12, 1232);
    store<U16>((value7 + 7444u), 0u, value11);
    value1 = load<U32>((value12 + 1236u), 0u);
    word0 = value1;
    value9 = value11 + 1u;
    word1 = value9;
    if (word0 >= word1) {
        value1 = load<U32>((value12 + 1240u), 0u);
        goto done2968;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value9);
    value5 = value12 + 1240u;
    value8 = load<U32>(value5, 0);
    value1 = allocblock((value2 << 2));
    value4 = copymemory(value1, value8, (value11 << 2));
    freeblock(value8);
    store<U32>(value5, 0, value4);
    store<U32>(value12, 1236, value2);
done2968:;
    store<U32>((value1 + (value11 << 2)), 0u, value6);
    store<U32>(value12, 1232, value9);
    value2 = reader.length();
    word0 = reader.bitoffset();
done2966:;
    value8 = word0;
    value11 = value7 + 17148u;
    value4 = 0u;
    value6 = value8;
repeat2971:;
    value12 = reader.data();
    if (value6) {
        value8 = 0u;
        reader.setbitoffset(0u);
        value6 = 1u;
        value7 = reader.position();
        value5 = value7 + 1u;
        reader.seek(value5);
        value1 = value7 + 2u;
        word1 = value1;
        if (value2 < word1) {
            value1 = value5;
            goto done2972;
        }
        reader.seek(value1);
        value5 = load<S8>((value5 + value12), 0u);
        value6 = value5 & 127u;
        if (S32(value5) >= 0) goto done2973;
        if (value1 == value2) goto done2973;
        value5 = value7 + 3u;
        word0 = value5;
        if (word0 <= value2) goto done2975;
        value5 = value1;
        word0 = 0u;
        goto done2974;
    }
    value6 = 1u;
    value5 = reader.position();
    value1 = value5 + 1u;
    word1 = value1;
    if (value2 < word1) {
        value1 = value5;
        goto done2972;
    }
    reader.seek(value1);
    value7 = load<S8>((value5 + value12), 0u);
    value6 = value7 & 127u;
    if (S32(value7) >= 0) goto done2973;
    if (value1 == value2) goto done2973;
    value9 = 0u;
    value5 = value5 + 2u;
    if (value2 < value5) {
        value5 = value1;
    } else {
        value9 = reader.varpayload(value12, value1, value5);
    }
    value6 = reader.appendvarbyte(value6, value9, 7);
    if (!reader.morevarbytes(value9)) {
        value1 = value5;
        goto done2973;
    }
    if (value2 == value5) {
        value1 = value5;
        goto done2973;
    }
    value9 = 0u;
    value1 = value5 + 1u;
    if (value2 < value1) {
        value1 = value5;
    } else {
        value9 = reader.varpayload(value12, value5, value1);
    }
    value6 = reader.appendvarbyte(value6, value9, 14);
    if (!reader.morevarbytes(value9)) goto done2973;
    if (value1 == value2) goto done2973;
    value9 = 0u;
    value5 = value1 + 1u;
    if (value2 < value5) {
        value5 = value1;
    } else {
        value9 = reader.varpayload(value12, value1, value5);
    }
    value6 = reader.appendvarbyte(value6, value9, 21);
    if (!reader.morevarbytes(value9)) {
        value1 = value5;
        goto done2973;
    }
    if (value2 == value5) {
        value1 = value5;
        goto done2973;
    }
    value9 = 0u;
    value1 = value5 + 1u;
    word1 = value1;
    if (value2 < word1) {
        value1 = value5;
        goto done2989;
    }
    reader.seek(value1);
    value9 = U32(load<U8>((value5 + value12), 0u));
done2989:;
    value6 = (value9 << 28) | value6;
    goto done2973;
done2975:;
    reader.seek(value5);
    word0 = load<U8>((value1 + value12), 0u);
done2974:;
    value1 = word0;
    value6 = ((value1 & 127u) << 7) | value6;
    if (S32(S8(value1)) >= 0) {
        value1 = value5;
        goto done2973;
    }
    if (value2 == value5) {
        value1 = value5;
        goto done2973;
    }
    value1 = value5 + 1u;
    word1 = value1;
    if (value2 < word1) {
        value1 = value5;
        word0 = 0u;
        goto done2993;
    }
    reader.seek(value1);
    word0 = load<U8>((value5 + value12), 0u);
done2993:;
    value5 = word0;
    value6 = ((word0 & 127u) << 14) | value6;
    if (S32(S8(value5)) >= 0) goto done2973;
    if (value1 == value2) goto done2973;
    value5 = value1 + 1u;
    word1 = value5;
    if (value2 < word1) {
        value5 = value1;
        word0 = 0u;
        goto done2995;
    }
    reader.seek(value5);
    word0 = load<U8>((value1 + value12), 0u);
done2995:;
    value1 = word0;
    value6 = ((word0 & 127u) << 21) | value6;
    if (S32(S8(value1)) >= 0) {
        value1 = value5;
        goto done2973;
    }
    if (value2 == value5) {
        value1 = value5;
        goto done2973;
    }
    value1 = value5 + 1u;
    word1 = value1;
    if (value2 < word1) {
        value1 = value5;
        word0 = 0u;
        goto done2999;
    }
    reader.seek(value1);
    word0 = load<U8>((value5 + value12), 0u);
done2999:;
    value6 = (word0 << 28) | value6;
done2973:;
    value6 = value6 ^ 1u;
    word0 = value6;
    if (!word0) goto repeat1442;
done2972:;
    value4 = value4 + value6;
    value7 = (value4 + value11) - 1u;
    value6 = 0u;
    value5 = value1 + 1u;
    word1 = value5;
    if (value2 < word1) {
        store<U8>(value7, 0, 0u);
        goto done3001;
    }
    value1 = U32(load<U8>((value1 + value12), 0u));
    value6 = value8 + 1u;
    reader.setbitoffset(value6);
    value1 = (value1 >> (value8 & 31)) & 1u;
    if (value6 != 8u) {
        word0 = value6;
        goto done3002;
    }
    reader.setbitoffset(0u);
    reader.seek(value5);
    value6 = 0u;
    word0 = 0u;
done3002:;
    value8 = word0;
    store<U8>(value7, 0, value1);
done3001:;
    goto repeat2971;
done1500:;
    value4 = load<U32>(value10, 0);
    if (U32(load<U8>(value10, 60)) & 16u) {
        value7 = load<U32>(value4, 1388) + 18248u;
        goto done1458;
    }
    store<U8>(value4, 6, 1u);
    value9 = load<U32>(value4, 1388);
    value7 = owners649((value9 + 7440u), value10);
    store<U8>(value10, 60, (U32(load<U8>(value10, 60)) | 16u));
    value12 = load<U32>(value10, 0);
    value11 = load<U32>(value12, 1232);
    store<U16>((value9 + 7444u), 0u, value11);
    value1 = load<U32>((value12 + 1236u), 0u);
    word0 = value1;
    value8 = value11 + 1u;
    word1 = value8;
    if (word0 >= word1) {
        value1 = load<U32>((value12 + 1240u), 0u);
        goto done3004;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value8);
    value5 = value12 + 1240u;
    value6 = load<U32>(value5, 0);
    value1 = allocblock((value2 << 2));
    value4 = copymemory(value1, value6, (value11 << 2));
    freeblock(value6);
    store<U32>(value5, 0, value4);
    store<U32>(value12, 1236, value2);
done3004:;
    store<U32>((value1 + (value11 << 2)), 0u, value7);
    store<U32>(value12, 1232, value8);
    value7 = value9 + 18248u;
    value8 = reader.data();
    value2 = reader.length();
    if (!reader.bitoffset()) {
        value1 = reader.position();
        goto done1458;
    }
    value6 = 0u;
    reader.setbitoffset(0u);
    value9 = reader.position();
    value1 = value9 + 1u;
    reader.seek(value1);
    value4 = value9 + 2u;
    word0 = value4;
    if (word0 > value2) goto done1457;
    reader.seek(value4);
    value1 = load<S8>((value1 + value8), 0u);
    value6 = value1 & 127u;
    if (S32(value1) >= 0) goto done1457;
    if (value2 == value4) goto done1457;
    value5 = 0u;
    value1 = value9 + 3u;
    if (value2 < value1) {
        value1 = value4;
    } else {
        value5 = reader.varpayload(value8, value4, value1);
    }
    value6 = reader.appendvarbyte(value6, value5, 7);
    if (!reader.morevarbytes(value5)) goto done1457;
    if (value1 == value2) goto done1457;
    value5 = 0u;
    value4 = value1 + 1u;
    if (value2 < value4) {
        value4 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value4);
    }
    value6 = reader.appendvarbyte(value6, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1457;
    if (value2 == value4) goto done1457;
    value1 = 0u;
    value5 = value4 + 1u;
    if (value2 < value5) {
        value5 = value4;
    } else {
        value1 = reader.varpayload(value8, value4, value5);
    }
    value6 = reader.appendvarbyte(value6, value1, 21);
    if (!reader.morevarbytes(value1)) goto done1457;
    if (value2 == value5) goto done1457;
    value1 = value5 + 1u;
    word1 = value1;
    if (value2 >= word1) {
        reader.seek(value1);
        word0 = load<U8>((value5 + value8), 0u);
        goto done3014;
    }
    word0 = 0u;
done3014:;
    value6 = (word0 << 28) | value6;
    goto done1457;
done1499:;
    value2 = load<U32>(value10, 0);
    if (U32(load<U8>(value10, 60)) & 16u) {
        value8 = load<U32>(value2, 1388);
        goto done3015;
    }
    store<U8>(value2, 6, 1u);
    value8 = load<U32>(value2, 1388);
    value7 = owners649((value8 + 7440u), value10);
    store<U8>(value10, 60, (U32(load<U8>(value10, 60)) | 16u));
    value12 = load<U32>(value10, 0);
    value11 = load<U32>(value12, 1232);
    store<U16>((value8 + 7444u), 0u, value11);
    value1 = load<U32>((value12 + 1236u), 0u);
    word0 = value1;
    value9 = value11 + 1u;
    word1 = value9;
    if (word0 >= word1) {
        value1 = load<U32>((value12 + 1240u), 0u);
        goto done3017;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value9);
    value5 = value12 + 1240u;
    value6 = load<U32>(value5, 0);
    value1 = allocblock((value2 << 2));
    value4 = copymemory(value1, value6, (value11 << 2));
    freeblock(value6);
    store<U32>(value5, 0, value4);
    store<U32>(value12, 1236, value2);
done3017:;
    store<U32>((value1 + (value11 << 2)), 0u, value7);
    store<U32>(value12, 1232, value9);
    if (!reader.bitoffset()) {
        value1 = reader.position();
        goto done3015;
    }
    reader.setbitoffset(0u);
    value1 = reader.position() + 1u;
    reader.seek(value1);
done3015:;
    word0 = value8;
    value2 = value1 + 8u;
    word1 = value2;
    if (word1 <= reader.length()) {
        word1 = reader.data() + value1;
        value39 = load<F64>(word1, 0);
        reader.seek(value2);
        value40 = __builtin_fabs(value39);
        word4 = value40 >= __builtin_inf();
        word3 = value40 < 2.2250738585072014e-308;
        decimal1 = word3 ? 0.0 : (U32(value39 == value39) ? (word4 ? 0.0 : value39) : 0.0);
        goto done3021;
    }
    decimal1 = 0.0;
done3021:;
    store<F64>(word0, 18256, decimal1);
    goto repeat1442;
done1498:;
    value1 = load<U32>(value10, 0);
    if (U32(load<U8>(value10, 60)) & 16u) {
        value8 = load<U32>(value1, 1388);
        word0 = 0u;
        goto done3022;
    }
    store<U8>(value1, 6, 1u);
    value8 = load<U32>(value1, 1388);
    value7 = owners649((value8 + 7440u), value10);
    store<U8>(value10, 60, (U32(load<U8>(value10, 60)) | 16u));
    value12 = load<U32>(value10, 0);
    value11 = load<U32>(value12, 1232);
    store<U16>((value8 + 7444u), 0u, value11);
    value1 = load<U32>((value12 + 1236u), 0u);
    word0 = value1;
    value9 = value11 + 1u;
    word1 = value9;
    if (word0 >= word1) {
        value1 = load<U32>((value12 + 1240u), 0u);
        goto done3024;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value9);
    value5 = value12 + 1240u;
    value6 = load<U32>(value5, 0);
    value1 = allocblock((value2 << 2));
    value4 = copymemory(value1, value6, (value11 << 2));
    freeblock(value6);
    store<U32>(value5, 0, value4);
    store<U32>(value12, 1236, value2);
done3024:;
    store<U32>((value1 + (value11 << 2)), 0u, value7);
    store<U32>(value12, 1232, value9);
    value2 = reader.length();
    word0 = reader.bitoffset();
done3022:;
    value1 = word0;
    value8 = value8 + 18264u;
    value1 = U32(!value1);
    value7 = 0u;
repeat3027:;
    value6 = 1u;
    value11 = reader.data();
    if (!(value1 & 1u)) {
        reader.setbitoffset(0u);
        value5 = reader.position();
        value4 = value5 + 1u;
        reader.seek(value4);
        value1 = value5 + 2u;
        word1 = value1;
        if (value2 < word1) {
            value1 = value4;
            goto done3028;
        }
        reader.seek(value1);
        value4 = load<S8>((value4 + value11), 0u);
        value6 = value4 & 127u;
        if (S32(value4) >= 0) goto done3029;
        if (value1 == value2) goto done3029;
        value9 = 0u;
        value4 = value5 + 3u;
        word0 = value4;
        if (word0 <= value2) goto done3031;
        value4 = value1;
        goto done3030;
    }
    value4 = reader.position();
    value1 = value4 + 1u;
    word1 = value1;
    if (value2 < word1) {
        value1 = value4;
        goto done3028;
    }
    reader.seek(value1);
    value5 = load<S8>((value4 + value11), 0u);
    value6 = value5 & 127u;
    if (S32(value5) >= 0) goto done3029;
    if (value1 == value2) goto done3029;
    value9 = 0u;
    value4 = value4 + 2u;
    if (value2 < value4) {
        value4 = value1;
    } else {
        value9 = reader.varpayload(value11, value1, value4);
    }
    value6 = reader.appendvarbyte(value6, value9, 7);
    if (!reader.morevarbytes(value9)) {
        value1 = value4;
        goto done3029;
    }
    if (value2 == value4) {
        value1 = value4;
        goto done3029;
    }
    value9 = 0u;
    value1 = value4 + 1u;
    if (value2 < value1) {
        value1 = value4;
    } else {
        value9 = reader.varpayload(value11, value4, value1);
    }
    value6 = reader.appendvarbyte(value6, value9, 14);
    if (!reader.morevarbytes(value9)) goto done3029;
    if (value1 == value2) goto done3029;
    value9 = 0u;
    value4 = value1 + 1u;
    if (value2 < value4) {
        value4 = value1;
    } else {
        value9 = reader.varpayload(value11, value1, value4);
    }
    value6 = reader.appendvarbyte(value6, value9, 21);
    if (!reader.morevarbytes(value9)) {
        value1 = value4;
        goto done3029;
    }
    if (value2 == value4) {
        value1 = value4;
        goto done3029;
    }
    value9 = 0u;
    value1 = value4 + 1u;
    word1 = value1;
    if (value2 < word1) {
        value1 = value4;
        goto done3045;
    }
    reader.seek(value1);
    value9 = U32(load<U8>((value4 + value11), 0u));
done3045:;
    value6 = (value9 << 28) | value6;
    goto done3029;
done3031:;
    reader.seek(value4);
    value9 = U32(load<U8>((value1 + value11), 0u));
done3030:;
    value6 = ((value9 & 127u) << 7) | value6;
    if (S32(S8(value9)) >= 0) {
        value1 = value4;
        goto done3029;
    }
    if (value2 == value4) {
        value1 = value4;
        goto done3029;
    }
    value9 = 0u;
    value1 = value4 + 1u;
    if (value2 < value1) {
        value1 = value4;
    } else {
        value9 = reader.varpayload(value11, value4, value1);
    }
    value6 = reader.appendvarbyte(value6, value9, 14);
    if (!reader.morevarbytes(value9)) goto done3029;
    if (value1 == value2) goto done3029;
    value9 = 0u;
    value4 = value1 + 1u;
    if (value2 < value4) {
        value4 = value1;
    } else {
        value9 = reader.varpayload(value11, value1, value4);
    }
    value6 = reader.appendvarbyte(value6, value9, 21);
    if (!reader.morevarbytes(value9)) {
        value1 = value4;
        goto done3029;
    }
    if (value2 == value4) {
        value1 = value4;
        goto done3029;
    }
    value9 = 0u;
    value1 = value4 + 1u;
    word1 = value1;
    if (value2 < word1) {
        value1 = value4;
        goto done3055;
    }
    reader.seek(value1);
    value9 = U32(load<U8>((value4 + value11), 0u));
done3055:;
    value6 = (value9 << 28) | value6;
done3029:;
    value6 = value6 ^ 1u;
    word0 = value6;
    if (!word0) goto repeat1442;
done3028:;
    value7 = value6 + value7;
    word0 = ((value7 << 3) + value8) - 8u;
    value4 = value1 + 8u;
    word2 = value4;
    if (value2 >= word2) {
        value39 = load<F64>((value1 + value11), 0u);
        reader.seek(value4);
        value40 = __builtin_fabs(value39);
        word4 = value40 >= __builtin_inf();
        word3 = value40 < 2.2250738585072014e-308;
        decimal1 = word3 ? 0.0 : (U32(value39 == value39) ? (word4 ? 0.0 : value39) : 0.0);
        goto done3057;
    }
    decimal1 = 0.0;
done3057:;
    store<F64>(word0, 0, decimal1);
    value1 = 1u;
    goto repeat3027;
done1497:;
    value4 = load<U32>(value10, 0);
    if (U32(load<U8>(value10, 60)) & 16u) {
        value7 = load<U32>(value4, 1388) + 20904u;
        goto done1460;
    }
    store<U8>(value4, 6, 1u);
    value9 = load<U32>(value4, 1388);
    value7 = owners649((value9 + 7440u), value10);
    store<U8>(value10, 60, (U32(load<U8>(value10, 60)) | 16u));
    value12 = load<U32>(value10, 0);
    value11 = load<U32>(value12, 1232);
    store<U16>((value9 + 7444u), 0u, value11);
    value1 = load<U32>((value12 + 1236u), 0u);
    word0 = value1;
    value8 = value11 + 1u;
    word1 = value8;
    if (word0 >= word1) {
        value1 = load<U32>((value12 + 1240u), 0u);
        goto done3059;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value8);
    value5 = value12 + 1240u;
    value6 = load<U32>(value5, 0);
    value1 = allocblock((value2 << 2));
    value4 = copymemory(value1, value6, (value11 << 2));
    freeblock(value6);
    store<U32>(value5, 0, value4);
    store<U32>(value12, 1236, value2);
done3059:;
    store<U32>((value1 + (value11 << 2)), 0u, value7);
    store<U32>(value12, 1232, value8);
    value7 = value9 + 20904u;
    value8 = reader.data();
    value2 = reader.length();
    if (!reader.bitoffset()) {
        value1 = reader.position();
        goto done1460;
    }
    value6 = 0u;
    reader.setbitoffset(0u);
    value9 = reader.position();
    value1 = value9 + 1u;
    reader.seek(value1);
    value4 = value9 + 2u;
    word0 = value4;
    if (word0 > value2) goto done1459;
    reader.seek(value4);
    value1 = load<S8>((value1 + value8), 0u);
    value6 = value1 & 127u;
    if (S32(value1) >= 0) goto done1459;
    if (value2 == value4) goto done1459;
    value5 = 0u;
    value1 = value9 + 3u;
    if (value2 < value1) {
        value1 = value4;
    } else {
        value5 = reader.varpayload(value8, value4, value1);
    }
    value6 = reader.appendvarbyte(value6, value5, 7);
    if (!reader.morevarbytes(value5)) goto done1459;
    if (value1 == value2) goto done1459;
    value5 = 0u;
    value4 = value1 + 1u;
    if (value2 < value4) {
        value4 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value4);
    }
    value6 = reader.appendvarbyte(value6, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1459;
    if (value2 == value4) goto done1459;
    value1 = 0u;
    value5 = value4 + 1u;
    if (value2 < value5) {
        value5 = value4;
    } else {
        value1 = reader.varpayload(value8, value4, value5);
    }
    value6 = reader.appendvarbyte(value6, value1, 21);
    if (!reader.morevarbytes(value1)) goto done1459;
    if (value2 == value5) goto done1459;
    value1 = value5 + 1u;
    word1 = value1;
    if (value2 >= word1) {
        reader.seek(value1);
        word0 = load<U8>((value5 + value8), 0u);
        goto done3069;
    }
    word0 = 0u;
done3069:;
    value6 = (word0 << 28) | value6;
    goto done1459;
done1496:;
    value4 = load<U32>(value10, 0);
    if (U32(load<U8>(value10, 60)) & 16u) {
        value7 = load<U32>(value4, 1388) + 20908u;
        goto done1462;
    }
    store<U8>(value4, 6, 1u);
    value9 = load<U32>(value4, 1388);
    value7 = owners649((value9 + 7440u), value10);
    store<U8>(value10, 60, (U32(load<U8>(value10, 60)) | 16u));
    value12 = load<U32>(value10, 0);
    value11 = load<U32>(value12, 1232);
    store<U16>((value9 + 7444u), 0u, value11);
    value1 = load<U32>((value12 + 1236u), 0u);
    word0 = value1;
    value8 = value11 + 1u;
    word1 = value8;
    if (word0 >= word1) {
        value1 = load<U32>((value12 + 1240u), 0u);
        goto done3071;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value8);
    value5 = value12 + 1240u;
    value6 = load<U32>(value5, 0);
    value1 = allocblock((value2 << 2));
    value4 = copymemory(value1, value6, (value11 << 2));
    freeblock(value6);
    store<U32>(value5, 0, value4);
    store<U32>(value12, 1236, value2);
done3071:;
    store<U32>((value1 + (value11 << 2)), 0u, value7);
    store<U32>(value12, 1232, value8);
    value7 = value9 + 20908u;
    value8 = reader.data();
    value2 = reader.length();
    if (!reader.bitoffset()) {
        value1 = reader.position();
        goto done1462;
    }
    value6 = 0u;
    reader.setbitoffset(0u);
    value9 = reader.position();
    value1 = value9 + 1u;
    reader.seek(value1);
    value4 = value9 + 2u;
    word0 = value4;
    if (word0 > value2) goto done1461;
    reader.seek(value4);
    value1 = load<S8>((value1 + value8), 0u);
    value6 = value1 & 127u;
    if (S32(value1) >= 0) goto done1461;
    if (value2 == value4) goto done1461;
    value5 = 0u;
    value1 = value9 + 3u;
    if (value2 < value1) {
        value1 = value4;
    } else {
        value5 = reader.varpayload(value8, value4, value1);
    }
    value6 = reader.appendvarbyte(value6, value5, 7);
    if (!reader.morevarbytes(value5)) goto done1461;
    if (value1 == value2) goto done1461;
    value5 = 0u;
    value4 = value1 + 1u;
    if (value2 < value4) {
        value4 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value4);
    }
    value6 = reader.appendvarbyte(value6, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1461;
    if (value2 == value4) goto done1461;
    value1 = 0u;
    value5 = value4 + 1u;
    if (value2 < value5) {
        value5 = value4;
    } else {
        value1 = reader.varpayload(value8, value4, value5);
    }
    value6 = reader.appendvarbyte(value6, value1, 21);
    if (!reader.morevarbytes(value1)) goto done1461;
    if (value2 == value5) goto done1461;
    value1 = value5 + 1u;
    word1 = value1;
    if (value2 >= word1) {
        reader.seek(value1);
        word0 = load<U8>((value5 + value8), 0u);
        goto done3081;
    }
    word0 = 0u;
done3081:;
    value6 = (word0 << 28) | value6;
    goto done1461;
done1495:;
    value5 = owners1235(value10) + 12u;
    value6 = 0u;
repeat3082:;
    value8 = reader.data();
    value11 = reader.length();
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value1 = 1u;
        value7 = reader.position();
        value4 = value7 + 1u;
        reader.seek(value4);
        value2 = value7 + 2u;
        word0 = value2;
        if (word0 > value11) goto done3083;
        reader.seek(value2);
        value4 = load<S8>((value4 + value8), 0u);
        value1 = value4 & 127u;
        if (S32(value4) >= 0) goto done3084;
        if (value2 == value11) goto done3084;
        value9 = 0u;
        value7 = value7 + 3u;
        word0 = value7;
        if (word0 <= value11) goto done3086;
        value7 = value2;
        goto done3085;
    }
    value1 = 1u;
    value7 = reader.position();
    value2 = value7 + 1u;
    word0 = value2;
    if (word0 > value11) goto done3083;
    reader.seek(value2);
    value4 = load<S8>((value7 + value8), 0u);
    value1 = value4 & 127u;
    if (S32(value4) >= 0) goto done3084;
    if (value2 == value11) goto done3084;
    value9 = 0u;
    value4 = value7 + 2u;
    if (value11 < value4) {
        value4 = value2;
    } else {
        value9 = reader.varpayload(value8, value2, value4);
    }
    value1 = reader.appendvarbyte(value1, value9, 7);
    if (!reader.morevarbytes(value9)) goto done3084;
    if (value4 == value11) goto done3084;
    value9 = 0u;
    value7 = value4 + 1u;
    if (value11 < value7) {
        value7 = value4;
    } else {
        value9 = reader.varpayload(value8, value4, value7);
    }
    value1 = reader.appendvarbyte(value1, value9, 14);
    if (!reader.morevarbytes(value9)) goto done3084;
    if (value7 == value11) goto done3084;
    value4 = 0u;
    value9 = value7 + 1u;
    if (value11 < value9) {
        value9 = value7;
    } else {
        value4 = reader.varpayload(value8, value7, value9);
    }
    value1 = reader.appendvarbyte(value1, value4, 21);
    if (!reader.morevarbytes(value4)) goto done3084;
    if (value9 == value11) goto done3084;
    word0 = value1;
    value2 = value9 + 1u;
    word2 = value2;
    if (value11 >= word2) {
        reader.seek(value2);
        word1 = load<U8>((value8 + value9), 0u);
        goto done3094;
    }
    word1 = 0u;
done3094:;
    value1 = word0 | (word1 << 28);
    goto done3084;
done3086:;
    reader.seek(value7);
    value9 = U32(load<U8>((value2 + value8), 0u));
done3085:;
    value1 = ((value9 & 127u) << 7) | value1;
    if (S32(S8(value9)) >= 0) goto done3084;
    if (value7 == value11) goto done3084;
    value9 = 0u;
    value4 = value7 + 1u;
    if (value11 < value4) {
        value4 = value7;
    } else {
        value9 = reader.varpayload(value8, value7, value4);
    }
    value1 = reader.appendvarbyte(value1, value9, 14);
    if (!reader.morevarbytes(value9)) goto done3084;
    if (value4 == value11) goto done3084;
    value7 = 0u;
    value9 = value4 + 1u;
    if (value11 < value9) {
        value9 = value4;
    } else {
        value7 = reader.varpayload(value8, value4, value9);
    }
    value1 = reader.appendvarbyte(value1, value7, 21);
    if (!reader.morevarbytes(value7)) goto done3084;
    if (value9 == value11) goto done3084;
    word0 = value1;
    value2 = value9 + 1u;
    word2 = value2;
    if (value11 >= word2) {
        reader.seek(value2);
        word1 = load<U8>((value8 + value9), 0u);
        goto done3099;
    }
    word1 = 0u;
done3099:;
    value1 = word0 | (word1 << 28);
done3084:;
    value1 = value1 ^ 1u;
    word0 = value1;
    if (!word0) goto repeat1442;
done3083:;
    value6 = value1 + value6;
    browserhooks971(frame, (((value6 << 4) + value5) - 16u));
    goto repeat3082;
done1494:;
    value6 = owners1235(value10) + 2392u;
    value11 = reader.length();
    value1 = U32(!reader.bitoffset());
    value4 = 0u;
repeat3100:;
    value2 = 1u;
    value9 = reader.data();
    if (!(value1 & 1u)) {
        reader.setbitoffset(0u);
        value7 = reader.position();
        value5 = value7 + 1u;
        reader.seek(value5);
        value1 = value7 + 2u;
        word1 = value1;
        if (value11 < word1) {
            value1 = value5;
            goto done3101;
        }
        reader.seek(value1);
        value5 = load<S8>((value5 + value9), 0u);
        value2 = value5 & 127u;
        if (S32(value5) >= 0) goto done3102;
        if (value1 == value11) goto done3102;
        value5 = 0u;
        value8 = value7 + 3u;
        word0 = value8;
        if (word0 <= value11) goto done3104;
        value8 = value1;
        goto done3103;
    }
    value7 = reader.position();
    value1 = value7 + 1u;
    word1 = value1;
    if (value11 < word1) {
        value1 = value7;
        goto done3101;
    }
    reader.seek(value1);
    value5 = load<S8>((value7 + value9), 0u);
    value2 = value5 & 127u;
    if (S32(value5) >= 0) goto done3102;
    if (value1 == value11) goto done3102;
    value5 = 0u;
    value8 = value7 + 2u;
    if (value11 < value8) {
        value8 = value1;
    } else {
        value5 = reader.varpayload(value9, value1, value8);
    }
    value2 = reader.appendvarbyte(value2, value5, 7);
    if (!reader.morevarbytes(value5)) {
        value1 = value8;
        goto done3102;
    }
    if (value8 == value11) {
        value1 = value8;
        goto done3102;
    }
    value5 = 0u;
    value1 = value8 + 1u;
    if (value11 < value1) {
        value1 = value8;
    } else {
        value5 = reader.varpayload(value9, value8, value1);
    }
    value2 = reader.appendvarbyte(value2, value5, 14);
    if (!reader.morevarbytes(value5)) goto done3102;
    if (value1 == value11) goto done3102;
    value5 = 0u;
    value8 = value1 + 1u;
    if (value11 < value8) {
        value8 = value1;
    } else {
        value5 = reader.varpayload(value9, value1, value8);
    }
    value2 = reader.appendvarbyte(value2, value5, 21);
    if (!reader.morevarbytes(value5)) {
        value1 = value8;
        goto done3102;
    }
    if (value8 == value11) {
        value1 = value8;
        goto done3102;
    }
    value5 = 0u;
    value1 = value8 + 1u;
    word1 = value1;
    if (value11 < word1) {
        value1 = value8;
        goto done3118;
    }
    reader.seek(value1);
    value5 = U32(load<U8>((value8 + value9), 0u));
done3118:;
    value2 = (value5 << 28) | value2;
    goto done3102;
done3104:;
    reader.seek(value8);
    value5 = U32(load<U8>((value1 + value9), 0u));
done3103:;
    value2 = ((value5 & 127u) << 7) | value2;
    if (S32(S8(value5)) >= 0) {
        value1 = value8;
        goto done3102;
    }
    if (value8 == value11) {
        value1 = value8;
        goto done3102;
    }
    value5 = 0u;
    value1 = value8 + 1u;
    if (value11 < value1) {
        value1 = value8;
    } else {
        value5 = reader.varpayload(value9, value8, value1);
    }
    value2 = reader.appendvarbyte(value2, value5, 14);
    if (!reader.morevarbytes(value5)) goto done3102;
    if (value1 == value11) goto done3102;
    value5 = 0u;
    value8 = value1 + 1u;
    if (value11 < value8) {
        value8 = value1;
    } else {
        value5 = reader.varpayload(value9, value1, value8);
    }
    value2 = reader.appendvarbyte(value2, value5, 21);
    if (!reader.morevarbytes(value5)) {
        value1 = value8;
        goto done3102;
    }
    if (value8 == value11) {
        value1 = value8;
        goto done3102;
    }
    value5 = 0u;
    value1 = value8 + 1u;
    word1 = value1;
    if (value11 < word1) {
        value1 = value8;
        goto done3128;
    }
    reader.seek(value1);
    value5 = U32(load<U8>((value8 + value9), 0u));
done3128:;
    value2 = (value5 << 28) | value2;
done3102:;
    value2 = value2 ^ 1u;
    word0 = value2;
    if (!word0) goto repeat1442;
done3101:;
    value4 = value2 + value4;
    value7 = value4 - 1u;
    value35 = 0ull;
    value34 = 0ull;
    do {
        value2 = 0u;
        value5 = value1 + 1u;
        word1 = value5;
        if (value11 >= word1) {
            reader.seek(value5);
            value2 = U32(load<U8>((value1 + value9), 0u));
            value1 = value5;
        }
        value34 = ((U64(value2) & 127ull) << (value35 & 63)) | value34;
        if (S32(S8(value2)) >= 0) goto done3132;
        if (value35 > 56ull) goto done3132;
        value35 = value35 + 7ull;
    } while (value1 != value11);
done3132:;
    store<U64>((value6 + (value7 << 3)), 0u, value34);
    value1 = 1u;
    goto repeat3100;
done1464:;
    clientmem::popframe(scratch14, 48);
    goto done1440;
done1463:;
    abortapp();
    __builtin_trap();
done1462:;
    value6 = 0u;
    value4 = value1 + 1u;
    word0 = value4;
    if (word0 > value2) goto done1461;
    reader.seek(value4);
    value5 = load<S8>((value1 + value8), 0u);
    value6 = value5 & 127u;
    if (S32(value5) >= 0) goto done1461;
    if (value2 == value4) goto done1461;
    value5 = 0u;
    value1 = value1 + 2u;
    if (value2 < value1) {
        value1 = value4;
    } else {
        value5 = reader.varpayload(value8, value4, value1);
    }
    value6 = reader.appendvarbyte(value6, value5, 7);
    if (!reader.morevarbytes(value5)) goto done1461;
    if (value1 == value2) goto done1461;
    value5 = 0u;
    value4 = value1 + 1u;
    if (value2 < value4) {
        value4 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value4);
    }
    value6 = reader.appendvarbyte(value6, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1461;
    if (value2 == value4) goto done1461;
    value1 = 0u;
    value5 = value4 + 1u;
    if (value2 < value5) {
        value5 = value4;
    } else {
        value1 = reader.varpayload(value8, value4, value5);
    }
    value6 = reader.appendvarbyte(value6, value1, 21);
    if (!reader.morevarbytes(value1)) goto done1461;
    if (value2 == value5) goto done1461;
    word0 = value7;
    value1 = value5 + 1u;
    word2 = value1;
    if (value2 >= word2) {
        reader.seek(value1);
        word1 = load<U8>((value5 + value8), 0u);
        goto done3139;
    }
    word1 = 0u;
done3139:;
    store<U32>(word0, 0, ((word1 << 28) | value6));
    goto repeat1442;
done1461:;
    store<U32>(value7, 0, value6);
    goto repeat1442;
done1460:;
    value6 = 0u;
    value4 = value1 + 1u;
    word0 = value4;
    if (word0 > value2) goto done1459;
    reader.seek(value4);
    value5 = load<S8>((value1 + value8), 0u);
    value6 = value5 & 127u;
    if (S32(value5) >= 0) goto done1459;
    if (value2 == value4) goto done1459;
    value5 = 0u;
    value1 = value1 + 2u;
    if (value2 < value1) {
        value1 = value4;
    } else {
        value5 = reader.varpayload(value8, value4, value1);
    }
    value6 = reader.appendvarbyte(value6, value5, 7);
    if (!reader.morevarbytes(value5)) goto done1459;
    if (value1 == value2) goto done1459;
    value5 = 0u;
    value4 = value1 + 1u;
    if (value2 < value4) {
        value4 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value4);
    }
    value6 = reader.appendvarbyte(value6, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1459;
    if (value2 == value4) goto done1459;
    value1 = 0u;
    value5 = value4 + 1u;
    if (value2 < value5) {
        value5 = value4;
    } else {
        value1 = reader.varpayload(value8, value4, value5);
    }
    value6 = reader.appendvarbyte(value6, value1, 21);
    if (!reader.morevarbytes(value1)) goto done1459;
    if (value2 == value5) goto done1459;
    word0 = value7;
    value1 = value5 + 1u;
    word2 = value1;
    if (value2 >= word2) {
        reader.seek(value1);
        word1 = load<U8>((value5 + value8), 0u);
        goto done3146;
    }
    word1 = 0u;
done3146:;
    store<U32>(word0, 0, ((word1 << 28) | value6));
    goto repeat1442;
done1459:;
    store<U32>(value7, 0, value6);
    goto repeat1442;
done1458:;
    value6 = 0u;
    value4 = value1 + 1u;
    word0 = value4;
    if (word0 > value2) goto done1457;
    reader.seek(value4);
    value5 = load<S8>((value1 + value8), 0u);
    value6 = value5 & 127u;
    if (S32(value5) >= 0) goto done1457;
    if (value2 == value4) goto done1457;
    value5 = 0u;
    value1 = value1 + 2u;
    if (value2 < value1) {
        value1 = value4;
    } else {
        value5 = reader.varpayload(value8, value4, value1);
    }
    value6 = reader.appendvarbyte(value6, value5, 7);
    if (!reader.morevarbytes(value5)) goto done1457;
    if (value1 == value2) goto done1457;
    value5 = 0u;
    value4 = value1 + 1u;
    if (value2 < value4) {
        value4 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value4);
    }
    value6 = reader.appendvarbyte(value6, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1457;
    if (value2 == value4) goto done1457;
    value1 = 0u;
    value5 = value4 + 1u;
    if (value2 < value5) {
        value5 = value4;
    } else {
        value1 = reader.varpayload(value8, value4, value5);
    }
    value6 = reader.appendvarbyte(value6, value1, 21);
    if (!reader.morevarbytes(value1)) goto done1457;
    if (value2 == value5) goto done1457;
    word0 = value7;
    value1 = value5 + 1u;
    word2 = value1;
    if (value2 >= word2) {
        reader.seek(value1);
        word1 = load<U8>((value5 + value8), 0u);
        goto done3153;
    }
    word1 = 0u;
done3153:;
    store<U32>(word0, 0, ((word1 << 28) | value6));
    goto repeat1442;
done1457:;
    store<U32>(value7, 0, value6);
    goto repeat1442;
done1456:;
    value6 = 0u;
    value4 = value1 + 1u;
    word0 = value4;
    if (word0 > value2) goto done1455;
    reader.seek(value4);
    value5 = load<S8>((value1 + value8), 0u);
    value6 = value5 & 127u;
    if (S32(value5) >= 0) goto done1455;
    if (value2 == value4) goto done1455;
    value5 = 0u;
    value1 = value1 + 2u;
    if (value2 < value1) {
        value1 = value4;
    } else {
        value5 = reader.varpayload(value8, value4, value1);
    }
    value6 = reader.appendvarbyte(value6, value5, 7);
    if (!reader.morevarbytes(value5)) goto done1455;
    if (value1 == value2) goto done1455;
    value5 = 0u;
    value4 = value1 + 1u;
    if (value2 < value4) {
        value4 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value4);
    }
    value6 = reader.appendvarbyte(value6, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1455;
    if (value2 == value4) goto done1455;
    value1 = 0u;
    value5 = value4 + 1u;
    if (value2 < value5) {
        value5 = value4;
    } else {
        value1 = reader.varpayload(value8, value4, value5);
    }
    value6 = reader.appendvarbyte(value6, value1, 21);
    if (!reader.morevarbytes(value1)) goto done1455;
    if (value2 == value5) goto done1455;
    word0 = value7;
    value1 = value5 + 1u;
    word2 = value1;
    if (value2 >= word2) {
        reader.seek(value1);
        word1 = load<U8>((value5 + value8), 0u);
        goto done3160;
    }
    word1 = 0u;
done3160:;
    store<U32>(word0, 0, ((word1 << 28) | value6));
    goto repeat1442;
done1455:;
    store<U32>(value7, 0, value6);
    goto repeat1442;
done1454:;
    value6 = 0u;
    value4 = value1 + 1u;
    word0 = value4;
    if (word0 > value2) goto done1453;
    reader.seek(value4);
    value5 = load<S8>((value1 + value8), 0u);
    value6 = value5 & 127u;
    if (S32(value5) >= 0) goto done1453;
    if (value2 == value4) goto done1453;
    value5 = 0u;
    value1 = value1 + 2u;
    if (value2 < value1) {
        value1 = value4;
    } else {
        value5 = reader.varpayload(value8, value4, value1);
    }
    value6 = reader.appendvarbyte(value6, value5, 7);
    if (!reader.morevarbytes(value5)) goto done1453;
    if (value1 == value2) goto done1453;
    value5 = 0u;
    value4 = value1 + 1u;
    if (value2 < value4) {
        value4 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value4);
    }
    value6 = reader.appendvarbyte(value6, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1453;
    if (value2 == value4) goto done1453;
    value1 = 0u;
    value5 = value4 + 1u;
    if (value2 < value5) {
        value5 = value4;
    } else {
        value1 = reader.varpayload(value8, value4, value5);
    }
    value6 = reader.appendvarbyte(value6, value1, 21);
    if (!reader.morevarbytes(value1)) goto done1453;
    if (value2 == value5) goto done1453;
    word0 = value7;
    value1 = value5 + 1u;
    word2 = value1;
    if (value2 >= word2) {
        reader.seek(value1);
        word1 = load<U8>((value5 + value8), 0u);
        goto done3167;
    }
    word1 = 0u;
done3167:;
    store<U32>(word0, 0, ((word1 << 28) | value6));
    goto repeat1442;
done1453:;
    store<U32>(value7, 0, value6);
    goto repeat1442;
done1452:;
    value6 = 0u;
    value4 = value1 + 1u;
    word0 = value4;
    if (word0 > value2) goto done1451;
    reader.seek(value4);
    value5 = load<S8>((value1 + value8), 0u);
    value6 = value5 & 127u;
    if (S32(value5) >= 0) goto done1451;
    if (value2 == value4) goto done1451;
    value5 = 0u;
    value1 = value1 + 2u;
    if (value2 < value1) {
        value1 = value4;
    } else {
        value5 = reader.varpayload(value8, value4, value1);
    }
    value6 = reader.appendvarbyte(value6, value5, 7);
    if (!reader.morevarbytes(value5)) goto done1451;
    if (value1 == value2) goto done1451;
    value5 = 0u;
    value4 = value1 + 1u;
    if (value2 < value4) {
        value4 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value4);
    }
    value6 = reader.appendvarbyte(value6, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1451;
    if (value2 == value4) goto done1451;
    value1 = 0u;
    value5 = value4 + 1u;
    if (value2 < value5) {
        value5 = value4;
    } else {
        value1 = reader.varpayload(value8, value4, value5);
    }
    value6 = reader.appendvarbyte(value6, value1, 21);
    if (!reader.morevarbytes(value1)) goto done1451;
    if (value2 == value5) goto done1451;
    word0 = value7;
    value1 = value5 + 1u;
    word2 = value1;
    if (value2 >= word2) {
        reader.seek(value1);
        word1 = load<U8>((value5 + value8), 0u);
        goto done3174;
    }
    word1 = 0u;
done3174:;
    store<U32>(word0, 0, ((word1 << 28) | value6));
    goto repeat1442;
done1451:;
    store<U32>(value7, 0, value6);
    goto repeat1442;
done1450:;
    value6 = 0u;
    value4 = value1 + 1u;
    word0 = value4;
    if (word0 > value2) goto done1449;
    reader.seek(value4);
    value5 = load<S8>((value1 + value8), 0u);
    value6 = value5 & 127u;
    if (S32(value5) >= 0) goto done1449;
    if (value2 == value4) goto done1449;
    value5 = 0u;
    value1 = value1 + 2u;
    if (value2 < value1) {
        value1 = value4;
    } else {
        value5 = reader.varpayload(value8, value4, value1);
    }
    value6 = reader.appendvarbyte(value6, value5, 7);
    if (!reader.morevarbytes(value5)) goto done1449;
    if (value1 == value2) goto done1449;
    value5 = 0u;
    value4 = value1 + 1u;
    if (value2 < value4) {
        value4 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value4);
    }
    value6 = reader.appendvarbyte(value6, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1449;
    if (value2 == value4) goto done1449;
    value1 = 0u;
    value5 = value4 + 1u;
    if (value2 < value5) {
        value5 = value4;
    } else {
        value1 = reader.varpayload(value8, value4, value5);
    }
    value6 = reader.appendvarbyte(value6, value1, 21);
    if (!reader.morevarbytes(value1)) goto done1449;
    if (value2 == value5) goto done1449;
    word0 = value7;
    value1 = value5 + 1u;
    word2 = value1;
    if (value2 >= word2) {
        reader.seek(value1);
        word1 = load<U8>((value5 + value8), 0u);
        goto done3181;
    }
    word1 = 0u;
done3181:;
    store<U32>(word0, 0, ((word1 << 28) | value6));
    goto repeat1442;
done1449:;
    store<U32>(value7, 0, value6);
    goto repeat1442;
done1448:;
    value6 = 0u;
    value4 = value1 + 1u;
    word0 = value4;
    if (word0 > value2) goto done1447;
    reader.seek(value4);
    value5 = load<S8>((value1 + value8), 0u);
    value6 = value5 & 127u;
    if (S32(value5) >= 0) goto done1447;
    if (value2 == value4) goto done1447;
    value5 = 0u;
    value1 = value1 + 2u;
    if (value2 < value1) {
        value1 = value4;
    } else {
        value5 = reader.varpayload(value8, value4, value1);
    }
    value6 = reader.appendvarbyte(value6, value5, 7);
    if (!reader.morevarbytes(value5)) goto done1447;
    if (value1 == value2) goto done1447;
    value5 = 0u;
    value4 = value1 + 1u;
    if (value2 < value4) {
        value4 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value4);
    }
    value6 = reader.appendvarbyte(value6, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1447;
    if (value2 == value4) goto done1447;
    value1 = 0u;
    value5 = value4 + 1u;
    if (value2 < value5) {
        value5 = value4;
    } else {
        value1 = reader.varpayload(value8, value4, value5);
    }
    value6 = reader.appendvarbyte(value6, value1, 21);
    if (!reader.morevarbytes(value1)) goto done1447;
    if (value2 == value5) goto done1447;
    word0 = value7;
    value1 = value5 + 1u;
    word2 = value1;
    if (value2 >= word2) {
        reader.seek(value1);
        word1 = load<U8>((value5 + value8), 0u);
        goto done3188;
    }
    word1 = 0u;
done3188:;
    store<U32>(word0, 0, ((word1 << 28) | value6));
    goto repeat1442;
done1447:;
    store<U32>(value7, 0, value6);
    goto repeat1442;
done1446:;
    value6 = 0u;
    value4 = value1 + 1u;
    word0 = value4;
    if (word0 > value2) goto done1445;
    reader.seek(value4);
    value5 = load<S8>((value1 + value8), 0u);
    value6 = value5 & 127u;
    if (S32(value5) >= 0) goto done1445;
    if (value2 == value4) goto done1445;
    value5 = 0u;
    value1 = value1 + 2u;
    if (value2 < value1) {
        value1 = value4;
    } else {
        value5 = reader.varpayload(value8, value4, value1);
    }
    value6 = reader.appendvarbyte(value6, value5, 7);
    if (!reader.morevarbytes(value5)) goto done1445;
    if (value1 == value2) goto done1445;
    value5 = 0u;
    value4 = value1 + 1u;
    if (value2 < value4) {
        value4 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value4);
    }
    value6 = reader.appendvarbyte(value6, value5, 14);
    if (!reader.morevarbytes(value5)) goto done1445;
    if (value2 == value4) goto done1445;
    value1 = 0u;
    value5 = value4 + 1u;
    if (value2 < value5) {
        value5 = value4;
    } else {
        value1 = reader.varpayload(value8, value4, value5);
    }
    value6 = reader.appendvarbyte(value6, value1, 21);
    if (!reader.morevarbytes(value1)) goto done1445;
    if (value2 == value5) goto done1445;
    word0 = value7;
    value1 = value5 + 1u;
    word2 = value1;
    if (value2 >= word2) {
        reader.seek(value1);
        word1 = load<U8>((value5 + value8), 0u);
        goto done3195;
    }
    word1 = 0u;
done3195:;
    store<U32>(word0, 0, ((word1 << 28) | value6));
    goto repeat1442;
done1445:;
    store<U32>(value7, 0, value6);
    goto repeat1442;
done1444:;
    if (!load<U8>(value7, 16)) goto repeat1442;
    store<U8>(value7, 16, 0u);
    goto repeat1442;
done1443:;
    if (value2 < value6) {
        value8 = load<U32>(value12, 88);
        value1 = value6;
        word0 = value1;
        if ((word0 - value2) & 1u) {
            value1 = value6 - 1u;
            value5 = value8 + (value1 * 12u);
            value4 = load<U32>(value5, 4);
            store<U32>(value4, 8, load<U32>(value5, 8));
            store<U32>(load<U32>(value5, 8), 4u, value4);
        }
        if ((value2 + 1u) != value6) {
            do {
                value5 = (value1 * 12u) + value8;
                value7 = value5 - 12u;
                value4 = load<U32>(value7, 4);
                store<U32>(value4, 8, load<U32>(value7, 8));
                store<U32>(load<U32>(value7, 8), 4u, value4);
                value5 = value5 - 24u;
                value4 = load<U32>(value5, 4);
                store<U32>(value4, 8, load<U32>(value5, 8));
                store<U32>(load<U32>(value5, 8), 4u, value4);
                value1 = value1 - 2u;
                word0 = value1;
            } while (word0 > value2);
        }
        store<U32>(value11, 0, value2);
    }
    value5 = 0u;
repeat3200:;
    value19 = reader.data();
    value20 = reader.length();
    if (reader.bitoffset()) {
        reader.setbitoffset(0u);
        value1 = 1u;
        value7 = reader.position();
        value4 = value7 + 1u;
        reader.seek(value4);
        value2 = value7 + 2u;
        word1 = value2;
        if (value20 < word1) {
            value2 = value4;
            goto done3201;
        }
        reader.seek(value2);
        value4 = load<S8>((value4 + value19), 0u);
        value1 = value4 & 127u;
        if (S32(value4) >= 0) goto done3202;
        if (value2 == value20) goto done3202;
        value9 = 0u;
        value7 = value7 + 3u;
        word0 = value7;
        if (word0 <= value20) goto done3204;
        value7 = value2;
        goto done3203;
    }
    value1 = 1u;
    value4 = reader.position();
    value2 = value4 + 1u;
    word1 = value2;
    if (value20 < word1) {
        value2 = value4;
        goto done3201;
    }
    reader.seek(value2);
    value7 = load<S8>((value4 + value19), 0u);
    value1 = value7 & 127u;
    if (S32(value7) >= 0) goto done3202;
    if (value2 == value20) goto done3202;
    value9 = 0u;
    value7 = value4 + 2u;
    if (value20 < value7) {
        value7 = value2;
    } else {
        value9 = reader.varpayload(value19, value2, value7);
    }
    value1 = reader.appendvarbyte(value1, value9, 7);
    if (!reader.morevarbytes(value9)) {
        value2 = value7;
        goto done3202;
    }
    if (value7 == value20) {
        value2 = value7;
        goto done3202;
    }
    value9 = 0u;
    value2 = value7 + 1u;
    if (value20 < value2) {
        value2 = value7;
    } else {
        value9 = reader.varpayload(value19, value7, value2);
    }
    value1 = reader.appendvarbyte(value1, value9, 14);
    if (!reader.morevarbytes(value9)) goto done3202;
    if (value2 == value20) goto done3202;
    value9 = 0u;
    value7 = value2 + 1u;
    if (value20 < value7) {
        value7 = value2;
    } else {
        value9 = reader.varpayload(value19, value2, value7);
    }
    value1 = reader.appendvarbyte(value1, value9, 21);
    if (!reader.morevarbytes(value9)) {
        value2 = value7;
        goto done3202;
    }
    if (value7 == value20) {
        value2 = value7;
        goto done3202;
    }
    value9 = 0u;
    value2 = value7 + 1u;
    word1 = value2;
    if (value20 < word1) {
        value2 = value7;
        goto done3218;
    }
    reader.seek(value2);
    value9 = U32(load<U8>((value7 + value19), 0u));
done3218:;
    value1 = (value9 << 28) | value1;
    goto done3202;
done3204:;
    reader.seek(value7);
    value9 = U32(load<U8>((value2 + value19), 0u));
done3203:;
    value1 = ((value9 & 127u) << 7) | value1;
    if (S32(S8(value9)) >= 0) {
        value2 = value7;
        goto done3202;
    }
    if (value7 == value20) {
        value2 = value7;
        goto done3202;
    }
    value9 = 0u;
    value2 = value7 + 1u;
    if (value20 < value2) {
        value2 = value7;
    } else {
        value9 = reader.varpayload(value19, value7, value2);
    }
    value1 = reader.appendvarbyte(value1, value9, 14);
    if (!reader.morevarbytes(value9)) goto done3202;
    if (value2 == value20) goto done3202;
    value9 = 0u;
    value7 = value2 + 1u;
    if (value20 < value7) {
        value7 = value2;
    } else {
        value9 = reader.varpayload(value19, value2, value7);
    }
    value1 = reader.appendvarbyte(value1, value9, 21);
    if (!reader.morevarbytes(value9)) {
        value2 = value7;
        goto done3202;
    }
    if (value7 == value20) {
        value2 = value7;
        goto done3202;
    }
    value9 = 0u;
    value2 = value7 + 1u;
    word1 = value2;
    if (value20 < word1) {
        value2 = value7;
        goto done3228;
    }
    reader.seek(value2);
    value9 = U32(load<U8>((value7 + value19), 0u));
done3228:;
    value1 = (value9 << 28) | value1;
done3202:;
    value1 = value1 ^ 1u;
    word0 = value1;
    if (!word0) goto repeat1442;
done3201:;
    value11 = load<U32>(value12, 88);
    value5 = value1 + value5;
    value9 = value5 - 1u;
    value17 = value11 + (value9 * 12u);
    word0 = load<U32>(value12, 0);
    value8 = load<U32>(word0, 0);
    store<U32>(scratch14, 32, reader.readcachedhandle(value2, value19, value20));
    value1 = scratch14 + 8u;
    bindreference(value1, value8, (scratch14 + 32u));
    if (value1 == value17) {
        value2 = load<U32>(scratch14, 12);
        word0 = load<U32>(scratch14, 16);
        goto done3231;
    }
    value4 = value11 + (value9 * 12u);
    value1 = load<U32>(value4, 4);
    store<U32>(value1, 8, load<U32>(value4, 8));
    store<U32>(load<U32>(value4, 8), 4u, value1);
    store<U32>(value17, 0, 0u);
    store<U32>(value4, 8, value17);
    store<U32>(value4, 4, value17);
    value1 = load<U32>(scratch14, 12);
    store<U32>(value17, 0, load<U32>(scratch14, 8));
    value2 = value4 + 8u;
    if ((scratch14 + 8u) == value1) {
        store<U32>(value4, 4, value17);
        goto done3233;
    }
    store<U32>(value4, 4, value1);
    store<U32>(value4, 8, load<U32>(scratch14, 16));
    store<U32>(load<U32>(scratch14, 12), 8u, value17);
    value2 = load<U32>(scratch14, 16) + 4u;
done3233:;
    store<U32>(value2, 0, value17);
    store<U32>(scratch14, 8, 0u);
    value2 = scratch14 + 8u;
    store<U32>(scratch14, 16, value2);
    store<U32>(scratch14, 12, value2);
    word0 = value2;
done3231:;
    value1 = word0;
    store<U32>(value2, 8, value1);
    store<U32>(load<U32>(scratch14, 16), 4u, value2);
    goto repeat3200;
done1440:;
done133:;
    goto repeat112;
done67:;
    reader.seek((value1 + 2u));
    value1 = 0u;
repeat3235:;
    value8 = reader.data();
    if (value1) {
        reader.setbitoffset(0u);
        value7 = reader.position();
        value2 = value7 + 1u;
        value1 = value7 + 2u;
        word1 = value1;
        if (value6 < word1) {
            value1 = value2;
            goto done3236;
        }
        reader.seek(value1);
        value2 = load<S8>((value2 + value8), 0u);
        value4 = value2 & 127u;
        if (S32(value2) >= 0) goto done3237;
        if (value1 == value6) goto done3237;
        value5 = 0u;
        value2 = value7 + 3u;
        word0 = value2;
        if (word0 <= value6) goto done3239;
        value2 = value1;
        goto done3238;
    }
    value2 = reader.position();
    value1 = value2 + 1u;
    word1 = value1;
    if (value6 < word1) {
        value1 = value2;
        goto done3236;
    }
    reader.seek(value1);
    value5 = load<S8>((value2 + value8), 0u);
    value4 = value5 & 127u;
    if (S32(value5) >= 0) goto done3237;
    if (value1 == value6) goto done3237;
    value5 = 0u;
    value2 = value2 + 2u;
    if (value6 < value2) {
        value2 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value2);
    }
    value4 = reader.appendvarbyte(value4, value5, 7);
    if (!reader.morevarbytes(value5)) {
        value1 = value2;
        goto done3237;
    }
    if (value2 == value6) {
        value1 = value2;
        goto done3237;
    }
    value5 = 0u;
    value1 = value2 + 1u;
    if (value6 < value1) {
        value1 = value2;
    } else {
        value5 = reader.varpayload(value8, value2, value1);
    }
    value4 = reader.appendvarbyte(value4, value5, 14);
    if (!reader.morevarbytes(value5)) goto done3237;
    if (value1 == value6) goto done3237;
    value5 = 0u;
    value2 = value1 + 1u;
    if (value6 < value2) {
        value2 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value2);
    }
    value4 = reader.appendvarbyte(value4, value5, 21);
    if (!reader.morevarbytes(value5)) {
        value1 = value2;
        goto done3237;
    }
    if (value2 == value6) {
        value1 = value2;
        goto done3237;
    }
    value5 = 0u;
    value1 = value2 + 1u;
    word1 = value1;
    if (value6 < word1) {
        value1 = value2;
        goto done3253;
    }
    reader.seek(value1);
    value5 = U32(load<U8>((value2 + value8), 0u));
done3253:;
    value4 = (value5 << 28) | value4;
    goto done3237;
done3239:;
    reader.seek(value2);
    value5 = U32(load<U8>((value1 + value8), 0u));
done3238:;
    value4 = ((value5 & 127u) << 7) | value4;
    if (S32(S8(value5)) >= 0) {
        value1 = value2;
        goto done3237;
    }
    if (value2 == value6) {
        value1 = value2;
        goto done3237;
    }
    value5 = 0u;
    value1 = value2 + 1u;
    if (value6 < value1) {
        value1 = value2;
    } else {
        value5 = reader.varpayload(value8, value2, value1);
    }
    value4 = reader.appendvarbyte(value4, value5, 14);
    if (!reader.morevarbytes(value5)) goto done3237;
    if (value1 == value6) goto done3237;
    value5 = 0u;
    value2 = value1 + 1u;
    if (value6 < value2) {
        value2 = value1;
    } else {
        value5 = reader.varpayload(value8, value1, value2);
    }
    value4 = reader.appendvarbyte(value4, value5, 21);
    if (!reader.morevarbytes(value5)) {
        value1 = value2;
        goto done3237;
    }
    if (value2 == value6) {
        value1 = value2;
        goto done3237;
    }
    value5 = 0u;
    value1 = value2 + 1u;
    word1 = value1;
    if (value6 < word1) {
        value1 = value2;
        goto done3263;
    }
    reader.seek(value1);
    value5 = U32(load<U8>((value2 + value8), 0u));
done3263:;
    value4 = (value5 << 28) | value4;
done3237:;
    value2 = 0u;
    switch (value4) {
        case 0: goto done3236;
        case 1: goto done3265;
        default: goto done3266;
    }
done3266:;
    value2 = U32((value4 - 1u) <= value26);
done3265:;
    receivecommands(value25, frame, value2);
    value1 = reader.bitoffset();
    value6 = reader.length();
    goto repeat3235;
done3236:;
    value4 = value1 + 1u;
    reader.seek(value4);
    value2 = value1 + 2u;
    word0 = value2;
    if (word0 > value6) goto done3267;
    reader.seek(value2);
    if (S32(U32(load<S8>((value4 + value8), 0u))) >= 0) {
        value4 = value2;
        goto done3267;
    }
    if (value2 == value6) {
        value4 = value2;
        goto done3267;
    }
    value4 = value1 + 3u;
    word1 = value4;
    if (value6 < word1) {
        value4 = value2;
        goto done3267;
    }
    reader.seek(value4);
    if (S32(U32(load<S8>((value2 + value8), 0u))) >= 0) goto done3267;
    if (value4 == value6) goto done3267;
    value2 = value1 + 4u;
    word0 = value2;
    if (word0 > value6) goto done3267;
    reader.seek(value2);
    if (S32(U32(load<S8>((value4 + value8), 0u))) >= 0) {
        value4 = value2;
        goto done3267;
    }
    if (value2 == value6) {
        value4 = value2;
        goto done3267;
    }
    value4 = value1 + 5u;
    word1 = value4;
    if (value6 < word1) {
        value4 = value2;
        goto done3267;
    }
    reader.seek(value4);
    if (S32(U32(load<S8>((value2 + value8), 0u))) >= 0) goto done3267;
    if (value4 == value6) goto done3267;
    value1 = value1 + 6u;
    word0 = value1;
    if (word0 > value6) goto done3267;
    reader.seek(value1);
    value4 = value1;
done3267:;
    value1 = value4 + value8;
    word0 = value1;
    if (word0 == value24) goto done3274;
    value2 = value1 - value24;
    value1 = U32(value2 > 1u) ? value2 : 1u;
    value5 = value1 & 1u;
    value6 = 0u;
    if (value2 >= 2u) {
        value4 = value1 & 4294967294u;
        do {
            value1 = value6 + value24;
            word1 = load<U8>(value1, 0);
            store<U8>(value1, 0, (word1 ^ U32(load<U8>(((value6 & 254u) + 443584u), 0u))));
            value2 = value6 | 1u;
            value1 = value24 + value2;
            word1 = load<U8>(value1, 0);
            store<U8>(value1, 0, (word1 ^ U32(load<U8>(((value2 & 255u) + 443584u), 0u))));
            value6 = value6 + 2u;
            word0 = value6;
        } while (word0 != value4);
    }
    if (!value5) goto done3274;
    value1 = value6 + value24;
    word1 = load<U8>(value1, 0);
    store<U8>(value1, 0, (word1 ^ U32(load<U8>(((value6 & 255u) + 443584u), 0u))));
done3274:;
    value40 = clockms();
    value6 = load<U32>(world, 1396);
    word0 = value6;
    if (!load<U8>(word0, 24929)) {
        strings610((frame + 32u), 383643u);
        if (!load<U8>(frame, 44)) goto done3278;
        store<U8>(value6, 24929, 1u);
        store<U32>(frame, 24, load<U32>(frame, 40));
        value34 = load<U64>(frame, 32);
        store<U8>(frame, 32, 0u);
        store<U8>(frame, 43, 0u);
        store<U64>(frame, 16, value34);
        value16 = load<U32>(value6, 0);
        value15 = newblock(28u);
        store<U32>(value15, 12, 0u);
        store<U32>(value15, 0, 4429636u);
        store<U64>(value15, 4, 0ull);
        value1 = allocblock(64u);
        store<U32>(value15, 24, value1);
        store<U32>(value15, 20, 64u);
        store<U8>(value1, 0, 53u);
        store<U32>(value15, 16, 1u);
        value9 = value15 + 12u;
        word1 = load<U32>(frame, 16);
        value2 = load<U8>(frame, 27);
        value1 = S32(S8(value2)) < 0;
        word2 = load<U32>(frame, 20);
        owners544(value9, (value1 ? word1 : (frame + 16u)), (value1 ? word2 : value2));
        value8 = load<U32>(value16, 1420);
        store<U32>(value16, 1420, (value8 + 1u));
        value1 = load<U32>((value16 + 1412u), 0u);
        word0 = value1;
        value5 = load<U32>(value16, 1408);
        value11 = value5 + 1u;
        word1 = value11;
        if (word0 < word1) {
            value6 = value1 ? (value1 << 1) : 4u;
            do {
                value1 = value6;
                value6 = value1 << 1;
            } while (value1 < value11);
            value10 = load<U32>((value16 + 1416u), 0u);
            value6 = allocblock((value1 << 4));
            value7 = 0u;
            value4 = load<U32>(value16, 1408);
            if (value4) {
                do {
                    value2 = value7 << 4;
                    value12 = value6 + value2;
                    value2 = value2 + value10;
                    store<U32>(value12, 0, load<U32>(value2, 0));
                    store<U32>(value12, 4, load<U32>(value2, 4));
                    store<U32>(value12, 8, load<U32>(value2, 8));
                    store<U64>(value2, 4, 0ull);
                    store<U8>(value12, 12, U32(load<U8>(value2, 12)));
                    ++value7;
                    word0 = value7;
                } while (word0 != value4);
            }
            freeblock(value10);
            store<U32>(value16, 1416, value6);
            store<U32>(value16, 1412, value1);
        }
        value1 = (load<U32>((value16 + 1416u), 0u)) + (value5 << 4);
        store<U32>(value1, 4, value9);
        store<U32>(value1, 0, value8);
        store<U8>(value1, 12, 1u);
        store<U32>(value1, 8, value15);
        store<U32>(value16, 1408, value11);
        textview{frame, 16}.release();
        if (!load<U8>(frame, 44)) goto done3278;
        textview{frame, 32}.release();
    done3278:;
        value6 = load<U32>(world, 1396);
    }
    if (load<U8>(value6, 26905)) {
        strings2417((value6 + 26905u));
        word0 = load<U32>(world, 1396);
        goto done3284;
    }
    word0 = value6;
done3284:;
    value8 = load<U32>(word0, 0);
    value5 = load<U32>(value8, 328);
    if (value5) {
        value9 = load<U32>(value8, 336);
        value7 = 0u;
        value1 = 0u;
        if ((value5 - 1u) >= 3u) {
            value2 = value5 & 4294967292u;
            do {
                value4 = value1 << 2;
                store<U8>((load<U32>((value9 + value4), 0u)), 56u, 0u);
                store<U8>((load<U32>((value9 + (value4 | 4u)), 0u)), 56u, 0u);
                store<U8>((load<U32>((value9 + (value4 | 8u)), 0u)), 56u, 0u);
                store<U8>((load<U32>((value9 + (value4 | 12u)), 0u)), 56u, 0u);
                value1 = value1 + 4u;
                word0 = value1;
            } while (word0 != value2);
        }
        value6 = 0u;
        value2 = value5 & 3u;
        if (value2) {
            do {
                store<U8>((load<U32>((value9 + (value1 << 2)), 0u)), 56u, 0u);
                ++value1;
                ++value7;
                word0 = value7;
            } while (word0 != value2);
        }
        do {
            word0 = load<U32>(value8, 336) + (value6 << 2);
            mathusers1251(load<U32>(word0, 0));
            ++value6;
            word0 = value6;
        } while (word0 < load<U32>(value8, 328));
    }
    value1 = load<U32>(world, 1488);
    value7 = load<U32>(world, 1484);
    value4 = value7;
    word0 = value4;
    if (S32(load<S8>(value7, 0)) <= (-2)) {
        do {
            value34 = load<U64>(value4, 0);
            wide1 = (((value34 >> (7ull & 63)) & (value34 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
            value2 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
            value1 = value1 + (value2 << 4);
            value4 = value2 + value4;
            word0 = value4;
        } while (S32(load<S8>(word0, 0)) < (-1));
    }
    value2 = load<U32>(world, 1496);
    word1 = value2;
    if ((value7 + word1) != value4) {
        do {
            if (load<U32>(value1, 8) == (value1 + 4u)) {
                recordwriters2419((frame + 32u), value27, (U64(value4) | (U64(value1) << (32ull & 63))));
                value1 = load<U32>(frame, 36);
                value2 = load<U32>(world, 1496);
                value7 = load<U32>(world, 1484);
                word0 = load<U32>(frame, 32);
                goto done3295;
            }
            value1 = value1 + 16u;
            value6 = value4 + 1u;
            if (S32(load<S8>(value4, 1)) <= (-2)) {
                do {
                    value34 = load<U64>(value6, 0);
                    wide1 = (((value34 >> (7ull & 63)) & (value34 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
                    value4 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
                    value1 = value1 + (value4 << 4);
                    value6 = value4 + value6;
                    word0 = value6;
                } while (S32(load<S8>(word0, 0)) < (-1));
            }
            word0 = value6;
        done3295:;
            value4 = word0;
        } while (value4 != (value2 + value7));
    }
    store<F64>(world, 1400, value40);
    if (!load<U8>(world, 1408)) {
        store<U8>(world, 1408, 1u);
    }
    value6 = load<U32>(world, 1848);
    word0 = world;
    value1 = load<U32>(world, 1840);
    word1 = value1;
    if (word1 != 1u) {
        value2 = value6 + (value1 * 12u);
        value1 = value6 + 12u;
        do {
            textview{value6}.release();
            store<U64>(value6, 0, load<U64>(value1, 0));
            store<U32>(value6, 8, load<U32>(value1, 8));
            store<U8>(value6, 23, 0u);
            store<U8>(value6, 12, 0u);
            value6 = value1;
            value1 = value6 + 12u;
            word1 = value1;
        } while (word1 != value2);
        value6 = load<U32>(world, 1848);
        word1 = load<U32>(world, 1840);
        goto done3300;
    }
    word1 = 1u;
done3300:;
    value1 = word1 - 1u;
    store<U32>(word0, 1840, value1);
    value2 = value6 + (value1 * 12u);
    word0 = value2;
    if (S32(load<S8>(word0, 11)) < 0) {
        freeblock(load<U32>(value2, 0));
        value1 = load<U32>(world, 1840);
    }
    store<U64>(6236049u, 0, value38);
    store<U8>(6236048u, 0, value30);
    if (value1) goto repeat3;
done2:;
    clientmem::popframe(frame, 48);
}

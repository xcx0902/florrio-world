#include "functions.hpp"
#include "flatset.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"
#include "ui/inventorygrid.hpp"

// 原函式 7579
void owners7579(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6355928u, 0)) goto done2;
    input = load<U32>(6355924u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6355924u, 0, 4294967295u);
done2:;
    if (!load<U8>(6355920u, 0)) goto done3;
    input = load<U32>(6355912u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6355888u, 0)) & 1u)) goto done4;
    input = load<U32>(6355880u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6355812u, 0)) & 1u)) goto done5;
    input = load<U32>(6355804u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6355768u, 0)) & 1u)) goto done6;
    input = load<U32>(6355760u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7580
void owners7580(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6355496u, 0)) goto done2;
    input = load<U32>(6355492u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6355492u, 0, 4294967295u);
done2:;
    if (!load<U8>(6355488u, 0)) goto done3;
    input = load<U32>(6355480u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6355456u, 0)) & 1u)) goto done4;
    input = load<U32>(6355448u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6355380u, 0)) & 1u)) goto done5;
    input = load<U32>(6355372u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6355336u, 0)) & 1u)) goto done6;
    input = load<U32>(6355328u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7581
void owners7581(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6355064u, 0)) goto done2;
    input = load<U32>(6355060u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6355060u, 0, 4294967295u);
done2:;
    if (!load<U8>(6355056u, 0)) goto done3;
    input = load<U32>(6355048u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6355024u, 0)) & 1u)) goto done4;
    input = load<U32>(6355016u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6354948u, 0)) & 1u)) goto done5;
    input = load<U32>(6354940u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6354904u, 0)) & 1u)) goto done6;
    input = load<U32>(6354896u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7582
void owners7582(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6354632u, 0)) goto done2;
    input = load<U32>(6354628u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6354628u, 0, 4294967295u);
done2:;
    if (!load<U8>(6354624u, 0)) goto done3;
    input = load<U32>(6354616u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6354592u, 0)) & 1u)) goto done4;
    input = load<U32>(6354584u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6354516u, 0)) & 1u)) goto done5;
    input = load<U32>(6354508u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6354472u, 0)) & 1u)) goto done6;
    input = load<U32>(6354464u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7583
void owners7583(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6354200u, 0)) goto done2;
    input = load<U32>(6354196u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6354196u, 0, 4294967295u);
done2:;
    if (!load<U8>(6354192u, 0)) goto done3;
    input = load<U32>(6354184u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6354160u, 0)) & 1u)) goto done4;
    input = load<U32>(6354152u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6354084u, 0)) & 1u)) goto done5;
    input = load<U32>(6354076u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6354040u, 0)) & 1u)) goto done6;
    input = load<U32>(6354032u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7584
void owners7584(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6353768u, 0)) goto done2;
    input = load<U32>(6353764u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6353764u, 0, 4294967295u);
done2:;
    if (!load<U8>(6353760u, 0)) goto done3;
    input = load<U32>(6353752u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6353728u, 0)) & 1u)) goto done4;
    input = load<U32>(6353720u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6353652u, 0)) & 1u)) goto done5;
    input = load<U32>(6353644u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6353608u, 0)) & 1u)) goto done6;
    input = load<U32>(6353600u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7585
void owners7585(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6353336u, 0)) goto done2;
    input = load<U32>(6353332u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6353332u, 0, 4294967295u);
done2:;
    if (!load<U8>(6353328u, 0)) goto done3;
    input = load<U32>(6353320u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6353296u, 0)) & 1u)) goto done4;
    input = load<U32>(6353288u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6353220u, 0)) & 1u)) goto done5;
    input = load<U32>(6353212u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6353176u, 0)) & 1u)) goto done6;
    input = load<U32>(6353168u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7586
void owners7586(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6352904u, 0)) goto done2;
    input = load<U32>(6352900u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6352900u, 0, 4294967295u);
done2:;
    if (!load<U8>(6352896u, 0)) goto done3;
    input = load<U32>(6352888u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6352864u, 0)) & 1u)) goto done4;
    input = load<U32>(6352856u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6352788u, 0)) & 1u)) goto done5;
    input = load<U32>(6352780u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6352744u, 0)) & 1u)) goto done6;
    input = load<U32>(6352736u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7587
void owners7587(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6352472u, 0)) goto done2;
    input = load<U32>(6352468u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6352468u, 0, 4294967295u);
done2:;
    if (!load<U8>(6352464u, 0)) goto done3;
    input = load<U32>(6352456u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6352432u, 0)) & 1u)) goto done4;
    input = load<U32>(6352424u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6352356u, 0)) & 1u)) goto done5;
    input = load<U32>(6352348u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6352312u, 0)) & 1u)) goto done6;
    input = load<U32>(6352304u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7589
void owners7589(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6352040u, 0)) goto done2;
    input = load<U32>(6352036u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6352036u, 0, 4294967295u);
done2:;
    if (!load<U8>(6352032u, 0)) goto done3;
    input = load<U32>(6352024u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6352000u, 0)) & 1u)) goto done4;
    input = load<U32>(6351992u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6351924u, 0)) & 1u)) goto done5;
    input = load<U32>(6351916u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6351880u, 0)) & 1u)) goto done6;
    input = load<U32>(6351872u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7590
void owners7590(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6351608u, 0)) goto done2;
    input = load<U32>(6351604u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6351604u, 0, 4294967295u);
done2:;
    if (!load<U8>(6351600u, 0)) goto done3;
    input = load<U32>(6351592u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6351568u, 0)) & 1u)) goto done4;
    input = load<U32>(6351560u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6351492u, 0)) & 1u)) goto done5;
    input = load<U32>(6351484u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6351448u, 0)) & 1u)) goto done6;
    input = load<U32>(6351440u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7591
void owners7591(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6351176u, 0)) goto done2;
    input = load<U32>(6351172u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6351172u, 0, 4294967295u);
done2:;
    if (!load<U8>(6351168u, 0)) goto done3;
    input = load<U32>(6351160u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6351136u, 0)) & 1u)) goto done4;
    input = load<U32>(6351128u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6351060u, 0)) & 1u)) goto done5;
    input = load<U32>(6351052u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6351016u, 0)) & 1u)) goto done6;
    input = load<U32>(6351008u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7592
void owners7592(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6350744u, 0)) goto done2;
    input = load<U32>(6350740u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6350740u, 0, 4294967295u);
done2:;
    if (!load<U8>(6350736u, 0)) goto done3;
    input = load<U32>(6350728u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6350704u, 0)) & 1u)) goto done4;
    input = load<U32>(6350696u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6350628u, 0)) & 1u)) goto done5;
    input = load<U32>(6350620u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6350584u, 0)) & 1u)) goto done6;
    input = load<U32>(6350576u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7593
void owners7593(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6350312u, 0)) goto done2;
    input = load<U32>(6350308u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6350308u, 0, 4294967295u);
done2:;
    if (!load<U8>(6350304u, 0)) goto done3;
    input = load<U32>(6350296u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6350272u, 0)) & 1u)) goto done4;
    input = load<U32>(6350264u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6350196u, 0)) & 1u)) goto done5;
    input = load<U32>(6350188u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6350152u, 0)) & 1u)) goto done6;
    input = load<U32>(6350144u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7594
void owners7594(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6349880u, 0)) goto done2;
    input = load<U32>(6349876u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6349876u, 0, 4294967295u);
done2:;
    if (!load<U8>(6349872u, 0)) goto done3;
    input = load<U32>(6349864u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6349840u, 0)) & 1u)) goto done4;
    input = load<U32>(6349832u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6349764u, 0)) & 1u)) goto done5;
    input = load<U32>(6349756u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6349720u, 0)) & 1u)) goto done6;
    input = load<U32>(6349712u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7595
void owners7595(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6349448u, 0)) goto done2;
    input = load<U32>(6349444u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6349444u, 0, 4294967295u);
done2:;
    if (!load<U8>(6349440u, 0)) goto done3;
    input = load<U32>(6349432u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6349408u, 0)) & 1u)) goto done4;
    input = load<U32>(6349400u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6349332u, 0)) & 1u)) goto done5;
    input = load<U32>(6349324u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6349288u, 0)) & 1u)) goto done6;
    input = load<U32>(6349280u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7596
void owners7596(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6349016u, 0)) goto done2;
    input = load<U32>(6349012u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6349012u, 0, 4294967295u);
done2:;
    if (!load<U8>(6349008u, 0)) goto done3;
    input = load<U32>(6349000u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6348976u, 0)) & 1u)) goto done4;
    input = load<U32>(6348968u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6348900u, 0)) & 1u)) goto done5;
    input = load<U32>(6348892u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6348856u, 0)) & 1u)) goto done6;
    input = load<U32>(6348848u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7597
void owners7597(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6348584u, 0)) goto done2;
    input = load<U32>(6348580u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6348580u, 0, 4294967295u);
done2:;
    if (!load<U8>(6348576u, 0)) goto done3;
    input = load<U32>(6348568u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6348544u, 0)) & 1u)) goto done4;
    input = load<U32>(6348536u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6348468u, 0)) & 1u)) goto done5;
    input = load<U32>(6348460u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6348424u, 0)) & 1u)) goto done6;
    input = load<U32>(6348416u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7598
void owners7598(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6348152u, 0)) goto done2;
    input = load<U32>(6348148u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6348148u, 0, 4294967295u);
done2:;
    if (!load<U8>(6348144u, 0)) goto done3;
    input = load<U32>(6348136u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6348112u, 0)) & 1u)) goto done4;
    input = load<U32>(6348104u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6348036u, 0)) & 1u)) goto done5;
    input = load<U32>(6348028u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6347992u, 0)) & 1u)) goto done6;
    input = load<U32>(6347984u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7599
void owners7599(U32 arg1, U32 arg2) {
    U32 frame = 0;
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    frame = clientmem::pushframe(48);
    value3 = load<F32>(arg2, 8);
    store<U8>(arg1, 48, 1u);
    value4 = load<F32>(arg1, 20);
    value6 = load<F32>(arg1, 4);
    value5 = value6 * 0.0f;
    value7 = load<F32>(arg1, 12);
    value8 = value7 * 0.0f;
    store<F32>(arg1, 20, (value4 + (value5 + value8)));
    value9 = load<F32>(arg1, 16);
    value10 = load<F32>(arg1, 0);
    value11 = value10 * 0.0f;
    value12 = load<F32>(arg1, 8);
    value13 = value12 * 0.0f;
    store<F32>(arg1, 16, (value9 + (value11 + value13)));
    value4 = value4 * 0.0f;
    value3 = F32((F64(value3) * 0.85));
    store<F32>(arg1, 12, (value4 + (value5 + (value7 * value3))));
    value5 = value9 * 0.0f;
    store<F32>(arg1, 8, (value5 + (value11 + (value12 * value3))));
    store<F32>(arg1, 4, (value4 + ((value6 * value3) + value8)));
    store<F32>(arg1, 0, (value5 + ((value10 * value3) + value13)));
    store<U8>(frame, 6, 255u);
    store<U8>(frame, 10, 255u);
    store<U16>(frame, 8, 65535u);
    store<U16>(frame, 4, 65535u);
    setfillcolor(arg1, (frame + 4u));
    if (!load<U8>(5454320u, 0)) {
        arg2 = newblock(208u);
        store<U32>(frame, 32, 2147483856u);
        store<U32>(frame, 24, arg2);
        arg2 = copymemory(arg2, 354348u, 205u);
        store<U8>(arg2, 205, 0u);
        indirect410(5453856u, arg2);
        textview{frame, 24}.release();
        store<U64>(5454288u, 0, 0ull);
        store<U8>(5454286u, 0, 255u);
        store<U16>(5454284u, 0, 65535u);
        store<U64>(5454296u, 0, 0ull);
        store<U64>(5454304u, 0, 0ull);
        store<U64>(5454312u, 0, 0ull);
        store<U8>(5454320u, 0, 1u);
    }
    store<U64>(frame, 40, load<U64>(arg1, 16));
    store<U64>(frame, 32, load<U64>(arg1, 8));
    store<U64>(frame, 24, load<U64>(arg1, 0));
    store<U8>(arg1, 48, 1u);
    value3 = load<F32>(arg1, 16);
    value4 = load<F32>(arg1, 0);
    value6 = value4 * 0.0f;
    value5 = load<F32>(arg1, 8);
    value7 = value5 * 0.0f;
    value8 = value3 + (value6 + value7);
    value9 = value8 * 0.0f;
    value10 = value3 * 0.0f;
    value3 = value10 + ((value4 * 0.001953125f) + value7);
    value4 = value10 + (value6 + (value5 * 0.001953125f));
    store<F32>(arg1, 0, (value9 + (value3 + (value4 * 0.0f))));
    store<F32>(arg1, 8, (value9 + ((value3 * 0.0f) + value4)));
    store<F32>(arg1, 16, (value8 + ((value3 * -256.0f) + (value4 * -256.0f))));
    value3 = load<F32>(arg1, 20);
    value4 = load<F32>(arg1, 4);
    value6 = value4 * 0.0f;
    value5 = load<F32>(arg1, 12);
    value7 = value5 * 0.0f;
    value8 = value3 + (value6 + value7);
    value9 = value8 * 0.0f;
    value10 = value3 * 0.0f;
    value3 = value10 + ((value4 * 0.001953125f) + value7);
    value4 = value10 + (value6 + (value5 * 0.001953125f));
    store<F32>(arg1, 4, (value9 + (value3 + (value4 * 0.0f))));
    store<F32>(arg1, 12, (value9 + ((value3 * 0.0f) + value4)));
    store<F32>(arg1, 20, (value8 + ((value3 * -256.0f) + (value4 * -256.0f))));
    store<U32>(frame, 20, 5453856u);
    store<U32>(frame, 16, 5454284u);
    paths787(5454288u, arg1, (frame + 16u));
    store<U64>(arg1, 16, load<U64>(frame, 40));
    store<U64>(arg1, 8, load<U64>(frame, 32));
    store<U64>(arg1, 0, load<U64>(frame, 24));
    store<U8>(arg1, 48, 1u);
    clientmem::popframe(frame, 48);
}

// 原函式 7600
void owners7600(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6347720u, 0)) goto done2;
    input = load<U32>(6347716u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6347716u, 0, 4294967295u);
done2:;
    if (!load<U8>(6347712u, 0)) goto done3;
    input = load<U32>(6347704u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6347680u, 0)) & 1u)) goto done4;
    input = load<U32>(6347672u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6347604u, 0)) & 1u)) goto done5;
    input = load<U32>(6347596u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6347560u, 0)) & 1u)) goto done6;
    input = load<U32>(6347552u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7601
void owners7601(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6347288u, 0)) goto done2;
    input = load<U32>(6347284u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6347284u, 0, 4294967295u);
done2:;
    if (!load<U8>(6347280u, 0)) goto done3;
    input = load<U32>(6347272u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6347248u, 0)) & 1u)) goto done4;
    input = load<U32>(6347240u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6347172u, 0)) & 1u)) goto done5;
    input = load<U32>(6347164u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6347128u, 0)) & 1u)) goto done6;
    input = load<U32>(6347120u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7602
void owners7602(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6346856u, 0)) goto done2;
    input = load<U32>(6346852u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6346852u, 0, 4294967295u);
done2:;
    if (!load<U8>(6346848u, 0)) goto done3;
    input = load<U32>(6346840u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6346816u, 0)) & 1u)) goto done4;
    input = load<U32>(6346808u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6346740u, 0)) & 1u)) goto done5;
    input = load<U32>(6346732u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6346696u, 0)) & 1u)) goto done6;
    input = load<U32>(6346688u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7603
void owners7603(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6346424u, 0)) goto done2;
    input = load<U32>(6346420u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6346420u, 0, 4294967295u);
done2:;
    if (!load<U8>(6346416u, 0)) goto done3;
    input = load<U32>(6346408u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6346384u, 0)) & 1u)) goto done4;
    input = load<U32>(6346376u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6346308u, 0)) & 1u)) goto done5;
    input = load<U32>(6346300u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6346264u, 0)) & 1u)) goto done6;
    input = load<U32>(6346256u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7604
void owners7604(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6345992u, 0)) goto done2;
    input = load<U32>(6345988u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6345988u, 0, 4294967295u);
done2:;
    if (!load<U8>(6345984u, 0)) goto done3;
    input = load<U32>(6345976u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6345952u, 0)) & 1u)) goto done4;
    input = load<U32>(6345944u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6345876u, 0)) & 1u)) goto done5;
    input = load<U32>(6345868u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6345832u, 0)) & 1u)) goto done6;
    input = load<U32>(6345824u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7605
void owners7605(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6345560u, 0)) goto done2;
    input = load<U32>(6345556u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6345556u, 0, 4294967295u);
done2:;
    if (!load<U8>(6345552u, 0)) goto done3;
    input = load<U32>(6345544u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6345520u, 0)) & 1u)) goto done4;
    input = load<U32>(6345512u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6345444u, 0)) & 1u)) goto done5;
    input = load<U32>(6345436u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6345400u, 0)) & 1u)) goto done6;
    input = load<U32>(6345392u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7606
void owners7606(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6345128u, 0)) goto done2;
    input = load<U32>(6345124u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6345124u, 0, 4294967295u);
done2:;
    if (!load<U8>(6345120u, 0)) goto done3;
    input = load<U32>(6345112u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6345088u, 0)) & 1u)) goto done4;
    input = load<U32>(6345080u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6345012u, 0)) & 1u)) goto done5;
    input = load<U32>(6345004u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6344968u, 0)) & 1u)) goto done6;
    input = load<U32>(6344960u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7607
void owners7607(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6344696u, 0)) goto done2;
    input = load<U32>(6344692u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6344692u, 0, 4294967295u);
done2:;
    if (!load<U8>(6344688u, 0)) goto done3;
    input = load<U32>(6344680u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6344656u, 0)) & 1u)) goto done4;
    input = load<U32>(6344648u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6344580u, 0)) & 1u)) goto done5;
    input = load<U32>(6344572u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6344536u, 0)) & 1u)) goto done6;
    input = load<U32>(6344528u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7612
void owners7612(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6363712u, 0)) goto done2;
    input = load<U32>(6363708u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6363708u, 0, 4294967295u);
done2:;
    if (!load<U8>(6363704u, 0)) goto done3;
    input = load<U32>(6363696u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6363672u, 0)) & 1u)) goto done4;
    input = load<U32>(6363664u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6363596u, 0)) & 1u)) goto done5;
    input = load<U32>(6363588u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6363552u, 0)) & 1u)) goto done6;
    input = load<U32>(6363544u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7613
void owners7613(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6363280u, 0)) goto done2;
    input = load<U32>(6363276u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6363276u, 0, 4294967295u);
done2:;
    if (!load<U8>(6363272u, 0)) goto done3;
    input = load<U32>(6363264u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6363240u, 0)) & 1u)) goto done4;
    input = load<U32>(6363232u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6363164u, 0)) & 1u)) goto done5;
    input = load<U32>(6363156u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6363120u, 0)) & 1u)) goto done6;
    input = load<U32>(6363112u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7614
void owners7614(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6362848u, 0)) goto done2;
    input = load<U32>(6362844u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6362844u, 0, 4294967295u);
done2:;
    if (!load<U8>(6362840u, 0)) goto done3;
    input = load<U32>(6362832u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6362808u, 0)) & 1u)) goto done4;
    input = load<U32>(6362800u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6362732u, 0)) & 1u)) goto done5;
    input = load<U32>(6362724u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6362688u, 0)) & 1u)) goto done6;
    input = load<U32>(6362680u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7615
void owners7615(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6362416u, 0)) goto done2;
    input = load<U32>(6362412u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6362412u, 0, 4294967295u);
done2:;
    if (!load<U8>(6362408u, 0)) goto done3;
    input = load<U32>(6362400u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6362376u, 0)) & 1u)) goto done4;
    input = load<U32>(6362368u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6362300u, 0)) & 1u)) goto done5;
    input = load<U32>(6362292u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6362256u, 0)) & 1u)) goto done6;
    input = load<U32>(6362248u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7616
void owners7616(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6361984u, 0)) goto done2;
    input = load<U32>(6361980u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6361980u, 0, 4294967295u);
done2:;
    if (!load<U8>(6361976u, 0)) goto done3;
    input = load<U32>(6361968u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6361944u, 0)) & 1u)) goto done4;
    input = load<U32>(6361936u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6361868u, 0)) & 1u)) goto done5;
    input = load<U32>(6361860u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6361824u, 0)) & 1u)) goto done6;
    input = load<U32>(6361816u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7617
void owners7617(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6361552u, 0)) goto done2;
    input = load<U32>(6361548u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6361548u, 0, 4294967295u);
done2:;
    if (!load<U8>(6361544u, 0)) goto done3;
    input = load<U32>(6361536u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6361512u, 0)) & 1u)) goto done4;
    input = load<U32>(6361504u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6361436u, 0)) & 1u)) goto done5;
    input = load<U32>(6361428u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6361392u, 0)) & 1u)) goto done6;
    input = load<U32>(6361384u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7618
void owners7618(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6361120u, 0)) goto done2;
    input = load<U32>(6361116u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6361116u, 0, 4294967295u);
done2:;
    if (!load<U8>(6361112u, 0)) goto done3;
    input = load<U32>(6361104u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6361080u, 0)) & 1u)) goto done4;
    input = load<U32>(6361072u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6361004u, 0)) & 1u)) goto done5;
    input = load<U32>(6360996u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6360960u, 0)) & 1u)) goto done6;
    input = load<U32>(6360952u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7619
void owners7619(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6360688u, 0)) goto done2;
    input = load<U32>(6360684u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6360684u, 0, 4294967295u);
done2:;
    if (!load<U8>(6360680u, 0)) goto done3;
    input = load<U32>(6360672u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6360648u, 0)) & 1u)) goto done4;
    input = load<U32>(6360640u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6360572u, 0)) & 1u)) goto done5;
    input = load<U32>(6360564u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6360528u, 0)) & 1u)) goto done6;
    input = load<U32>(6360520u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7621
void owners7621(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6360256u, 0)) goto done2;
    input = load<U32>(6360252u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6360252u, 0, 4294967295u);
done2:;
    if (!load<U8>(6360248u, 0)) goto done3;
    input = load<U32>(6360240u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6360216u, 0)) & 1u)) goto done4;
    input = load<U32>(6360208u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6360140u, 0)) & 1u)) goto done5;
    input = load<U32>(6360132u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6360096u, 0)) & 1u)) goto done6;
    input = load<U32>(6360088u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7622
void owners7622(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6359824u, 0)) goto done2;
    input = load<U32>(6359820u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6359820u, 0, 4294967295u);
done2:;
    if (!load<U8>(6359816u, 0)) goto done3;
    input = load<U32>(6359808u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6359784u, 0)) & 1u)) goto done4;
    input = load<U32>(6359776u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6359708u, 0)) & 1u)) goto done5;
    input = load<U32>(6359700u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6359664u, 0)) & 1u)) goto done6;
    input = load<U32>(6359656u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7623
void owners7623(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6359392u, 0)) goto done2;
    input = load<U32>(6359388u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6359388u, 0, 4294967295u);
done2:;
    if (!load<U8>(6359384u, 0)) goto done3;
    input = load<U32>(6359376u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6359352u, 0)) & 1u)) goto done4;
    input = load<U32>(6359344u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6359276u, 0)) & 1u)) goto done5;
    input = load<U32>(6359268u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6359232u, 0)) & 1u)) goto done6;
    input = load<U32>(6359224u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7624
void owners7624(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6358960u, 0)) goto done2;
    input = load<U32>(6358956u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6358956u, 0, 4294967295u);
done2:;
    if (!load<U8>(6358952u, 0)) goto done3;
    input = load<U32>(6358944u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6358920u, 0)) & 1u)) goto done4;
    input = load<U32>(6358912u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6358844u, 0)) & 1u)) goto done5;
    input = load<U32>(6358836u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6358800u, 0)) & 1u)) goto done6;
    input = load<U32>(6358792u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7625
void owners7625(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6358528u, 0)) goto done2;
    input = load<U32>(6358524u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6358524u, 0, 4294967295u);
done2:;
    if (!load<U8>(6358520u, 0)) goto done3;
    input = load<U32>(6358512u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6358488u, 0)) & 1u)) goto done4;
    input = load<U32>(6358480u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6358412u, 0)) & 1u)) goto done5;
    input = load<U32>(6358404u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6358368u, 0)) & 1u)) goto done6;
    input = load<U32>(6358360u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7626
void owners7626(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6358096u, 0)) goto done2;
    input = load<U32>(6358092u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6358092u, 0, 4294967295u);
done2:;
    if (!load<U8>(6358088u, 0)) goto done3;
    input = load<U32>(6358080u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6358056u, 0)) & 1u)) goto done4;
    input = load<U32>(6358048u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6357980u, 0)) & 1u)) goto done5;
    input = load<U32>(6357972u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6357936u, 0)) & 1u)) goto done6;
    input = load<U32>(6357928u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7627
void owners7627(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6357664u, 0)) goto done2;
    input = load<U32>(6357660u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6357660u, 0, 4294967295u);
done2:;
    if (!load<U8>(6357656u, 0)) goto done3;
    input = load<U32>(6357648u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6357624u, 0)) & 1u)) goto done4;
    input = load<U32>(6357616u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6357548u, 0)) & 1u)) goto done5;
    input = load<U32>(6357540u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6357504u, 0)) & 1u)) goto done6;
    input = load<U32>(6357496u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7628
void owners7628(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6357232u, 0)) goto done2;
    input = load<U32>(6357228u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6357228u, 0, 4294967295u);
done2:;
    if (!load<U8>(6357224u, 0)) goto done3;
    input = load<U32>(6357216u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6357192u, 0)) & 1u)) goto done4;
    input = load<U32>(6357184u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6357116u, 0)) & 1u)) goto done5;
    input = load<U32>(6357108u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6357072u, 0)) & 1u)) goto done6;
    input = load<U32>(6357064u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7630
void owners7630(U32 arg1, U32 arg2) {
    U32 frame = 0;
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    frame = clientmem::pushframe(48);
    value3 = load<F32>(arg2, 8);
    store<U8>(arg1, 48, 1u);
    value4 = load<F32>(arg1, 20);
    value6 = load<F32>(arg1, 4);
    value5 = value6 * 0.0f;
    value7 = load<F32>(arg1, 12);
    value8 = value7 * 0.0f;
    store<F32>(arg1, 20, (value4 + (value5 + value8)));
    value9 = load<F32>(arg1, 16);
    value10 = load<F32>(arg1, 0);
    value11 = value10 * 0.0f;
    value12 = load<F32>(arg1, 8);
    value13 = value12 * 0.0f;
    store<F32>(arg1, 16, (value9 + (value11 + value13)));
    value4 = value4 * 0.0f;
    value3 = F32((F64(value3) * 1.4));
    store<F32>(arg1, 12, (value4 + (value5 + (value7 * value3))));
    value5 = value9 * 0.0f;
    store<F32>(arg1, 8, (value5 + (value11 + (value12 * value3))));
    store<F32>(arg1, 4, (value4 + ((value6 * value3) + value8)));
    store<F32>(arg1, 0, (value5 + ((value10 * value3) + value13)));
    store<U8>(frame, 6, 255u);
    store<U8>(frame, 10, 255u);
    store<U16>(frame, 8, 65535u);
    store<U16>(frame, 4, 65535u);
    setfillcolor(arg1, (frame + 4u));
    if (!load<U8>(5454788u, 0)) {
        arg2 = newblock(640u);
        store<U32>(frame, 32, 2147484288u);
        store<U32>(frame, 24, arg2);
        arg2 = copymemory(arg2, 321872u, 639u);
        store<U8>(arg2, 639, 0u);
        indirect410(5454324u, arg2);
        textview{frame, 24}.release();
        store<U64>(5454756u, 0, 0ull);
        store<U8>(5454754u, 0, 255u);
        store<U16>(5454752u, 0, 65535u);
        store<U64>(5454764u, 0, 0ull);
        store<U64>(5454772u, 0, 0ull);
        store<U64>(5454780u, 0, 0ull);
        store<U8>(5454788u, 0, 1u);
    }
    store<U64>(frame, 40, load<U64>(arg1, 16));
    store<U64>(frame, 32, load<U64>(arg1, 8));
    store<U64>(frame, 24, load<U64>(arg1, 0));
    store<U8>(arg1, 48, 1u);
    value3 = load<F32>(arg1, 16);
    value4 = load<F32>(arg1, 0);
    value6 = value4 * 0.0f;
    value5 = load<F32>(arg1, 8);
    value7 = value5 * 0.0f;
    value8 = value3 + (value6 + value7);
    value9 = value8 * 0.0f;
    value10 = value3 * 0.0f;
    value3 = value10 + ((value4 * 0.001953125f) + value7);
    value4 = value10 + (value6 + (value5 * 0.001953125f));
    store<F32>(arg1, 0, (value9 + (value3 + (value4 * 0.0f))));
    store<F32>(arg1, 8, (value9 + ((value3 * 0.0f) + value4)));
    store<F32>(arg1, 16, (value8 + ((value3 * -256.0f) + (value4 * -256.0f))));
    value3 = load<F32>(arg1, 20);
    value4 = load<F32>(arg1, 4);
    value6 = value4 * 0.0f;
    value5 = load<F32>(arg1, 12);
    value7 = value5 * 0.0f;
    value8 = value3 + (value6 + value7);
    value9 = value8 * 0.0f;
    value10 = value3 * 0.0f;
    value3 = value10 + ((value4 * 0.001953125f) + value7);
    value4 = value10 + (value6 + (value5 * 0.001953125f));
    store<F32>(arg1, 4, (value9 + (value3 + (value4 * 0.0f))));
    store<F32>(arg1, 12, (value9 + ((value3 * 0.0f) + value4)));
    store<F32>(arg1, 20, (value8 + ((value3 * -256.0f) + (value4 * -256.0f))));
    store<U32>(frame, 20, 5454324u);
    store<U32>(frame, 16, 5454752u);
    paths787(5454756u, arg1, (frame + 16u));
    store<U64>(arg1, 16, load<U64>(frame, 40));
    store<U64>(arg1, 8, load<U64>(frame, 32));
    store<U64>(arg1, 0, load<U64>(frame, 24));
    store<U8>(arg1, 48, 1u);
    clientmem::popframe(frame, 48);
}

// 原函式 7634
void owners7634(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6313716u, 0)) goto done2;
    input = load<U32>(6313712u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6313712u, 0, 4294967295u);
done2:;
    if (!load<U8>(6313708u, 0)) goto done3;
    input = load<U32>(6313700u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6313676u, 0)) & 1u)) goto done4;
    input = load<U32>(6313668u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6313600u, 0)) & 1u)) goto done5;
    input = load<U32>(6313592u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6313556u, 0)) & 1u)) goto done6;
    input = load<U32>(6313548u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7635
void owners7635(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6313284u, 0)) goto done2;
    input = load<U32>(6313280u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6313280u, 0, 4294967295u);
done2:;
    if (!load<U8>(6313276u, 0)) goto done3;
    input = load<U32>(6313268u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6313244u, 0)) & 1u)) goto done4;
    input = load<U32>(6313236u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6313168u, 0)) & 1u)) goto done5;
    input = load<U32>(6313160u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6313124u, 0)) & 1u)) goto done6;
    input = load<U32>(6313116u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7636
void owners7636(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6312852u, 0)) goto done2;
    input = load<U32>(6312848u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6312848u, 0, 4294967295u);
done2:;
    if (!load<U8>(6312844u, 0)) goto done3;
    input = load<U32>(6312836u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6312812u, 0)) & 1u)) goto done4;
    input = load<U32>(6312804u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6312736u, 0)) & 1u)) goto done5;
    input = load<U32>(6312728u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6312692u, 0)) & 1u)) goto done6;
    input = load<U32>(6312684u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7637
void owners7637(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6312420u, 0)) goto done2;
    input = load<U32>(6312416u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6312416u, 0, 4294967295u);
done2:;
    if (!load<U8>(6312412u, 0)) goto done3;
    input = load<U32>(6312404u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6312380u, 0)) & 1u)) goto done4;
    input = load<U32>(6312372u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6312304u, 0)) & 1u)) goto done5;
    input = load<U32>(6312296u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6312260u, 0)) & 1u)) goto done6;
    input = load<U32>(6312252u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7638
void owners7638(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6311988u, 0)) goto done2;
    input = load<U32>(6311984u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6311984u, 0, 4294967295u);
done2:;
    if (!load<U8>(6311980u, 0)) goto done3;
    input = load<U32>(6311972u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6311948u, 0)) & 1u)) goto done4;
    input = load<U32>(6311940u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6311872u, 0)) & 1u)) goto done5;
    input = load<U32>(6311864u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6311828u, 0)) & 1u)) goto done6;
    input = load<U32>(6311820u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7639
void owners7639(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6311556u, 0)) goto done2;
    input = load<U32>(6311552u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6311552u, 0, 4294967295u);
done2:;
    if (!load<U8>(6311548u, 0)) goto done3;
    input = load<U32>(6311540u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6311516u, 0)) & 1u)) goto done4;
    input = load<U32>(6311508u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6311440u, 0)) & 1u)) goto done5;
    input = load<U32>(6311432u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6311396u, 0)) & 1u)) goto done6;
    input = load<U32>(6311388u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7640
void owners7640(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6311124u, 0)) goto done2;
    input = load<U32>(6311120u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6311120u, 0, 4294967295u);
done2:;
    if (!load<U8>(6311116u, 0)) goto done3;
    input = load<U32>(6311108u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6311084u, 0)) & 1u)) goto done4;
    input = load<U32>(6311076u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6311008u, 0)) & 1u)) goto done5;
    input = load<U32>(6311000u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6310964u, 0)) & 1u)) goto done6;
    input = load<U32>(6310956u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7643
void owners7643(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6310684u, 0)) goto done2;
    input = load<U32>(6310680u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6310680u, 0, 4294967295u);
done2:;
    if (!load<U8>(6310676u, 0)) goto done3;
    input = load<U32>(6310668u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6310644u, 0)) & 1u)) goto done4;
    input = load<U32>(6310636u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6310568u, 0)) & 1u)) goto done5;
    input = load<U32>(6310560u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6310524u, 0)) & 1u)) goto done6;
    input = load<U32>(6310516u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7644
void owners7644(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6310252u, 0)) goto done2;
    input = load<U32>(6310248u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6310248u, 0, 4294967295u);
done2:;
    if (!load<U8>(6310244u, 0)) goto done3;
    input = load<U32>(6310236u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6310212u, 0)) & 1u)) goto done4;
    input = load<U32>(6310204u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6310136u, 0)) & 1u)) goto done5;
    input = load<U32>(6310128u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6310092u, 0)) & 1u)) goto done6;
    input = load<U32>(6310084u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7645
void owners7645(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6309820u, 0)) goto done2;
    input = load<U32>(6309816u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6309816u, 0, 4294967295u);
done2:;
    if (!load<U8>(6309812u, 0)) goto done3;
    input = load<U32>(6309804u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6309780u, 0)) & 1u)) goto done4;
    input = load<U32>(6309772u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6309704u, 0)) & 1u)) goto done5;
    input = load<U32>(6309696u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6309660u, 0)) & 1u)) goto done6;
    input = load<U32>(6309652u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7646
void owners7646(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6309388u, 0)) goto done2;
    input = load<U32>(6309384u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6309384u, 0, 4294967295u);
done2:;
    if (!load<U8>(6309380u, 0)) goto done3;
    input = load<U32>(6309372u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6309348u, 0)) & 1u)) goto done4;
    input = load<U32>(6309340u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6309272u, 0)) & 1u)) goto done5;
    input = load<U32>(6309264u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6309228u, 0)) & 1u)) goto done6;
    input = load<U32>(6309220u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7647
void owners7647(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6308956u, 0)) goto done2;
    input = load<U32>(6308952u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6308952u, 0, 4294967295u);
done2:;
    if (!load<U8>(6308948u, 0)) goto done3;
    input = load<U32>(6308940u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6308916u, 0)) & 1u)) goto done4;
    input = load<U32>(6308908u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6308840u, 0)) & 1u)) goto done5;
    input = load<U32>(6308832u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6308796u, 0)) & 1u)) goto done6;
    input = load<U32>(6308788u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7648
void owners7648(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6308524u, 0)) goto done2;
    input = load<U32>(6308520u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6308520u, 0, 4294967295u);
done2:;
    if (!load<U8>(6308516u, 0)) goto done3;
    input = load<U32>(6308508u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6308484u, 0)) & 1u)) goto done4;
    input = load<U32>(6308476u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6308408u, 0)) & 1u)) goto done5;
    input = load<U32>(6308400u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6308364u, 0)) & 1u)) goto done6;
    input = load<U32>(6308356u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7649
void owners7649(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6308092u, 0)) goto done2;
    input = load<U32>(6308088u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6308088u, 0, 4294967295u);
done2:;
    if (!load<U8>(6308084u, 0)) goto done3;
    input = load<U32>(6308076u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6308052u, 0)) & 1u)) goto done4;
    input = load<U32>(6308044u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6307976u, 0)) & 1u)) goto done5;
    input = load<U32>(6307968u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6307932u, 0)) & 1u)) goto done6;
    input = load<U32>(6307924u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7732
U32 owners7732(U32 input) {
    const U32 allocatedblock = newblock(8u);
    store<U32>(allocatedblock, 0, 4429056u);
    store<U32>(allocatedblock, 4, load<U32>(input, 4));
    return allocatedblock;
}

// 原函式 7734
void owners7734(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6259476u, 0)) goto done2;
    input = load<U32>(6259472u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6259472u, 0, 4294967295u);
done2:;
    if (!load<U8>(6259468u, 0)) goto done3;
    input = load<U32>(6259460u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6259436u, 0)) & 1u)) goto done4;
    input = load<U32>(6259428u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6259360u, 0)) & 1u)) goto done5;
    input = load<U32>(6259352u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6259316u, 0)) & 1u)) goto done6;
    input = load<U32>(6259308u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7735
void owners7735(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6259044u, 0)) goto done2;
    input = load<U32>(6259040u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6259040u, 0, 4294967295u);
done2:;
    if (!load<U8>(6259036u, 0)) goto done3;
    input = load<U32>(6259028u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6259004u, 0)) & 1u)) goto done4;
    input = load<U32>(6258996u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6258928u, 0)) & 1u)) goto done5;
    input = load<U32>(6258920u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6258884u, 0)) & 1u)) goto done6;
    input = load<U32>(6258876u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7736
void owners7736(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6258612u, 0)) goto done2;
    input = load<U32>(6258608u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6258608u, 0, 4294967295u);
done2:;
    if (!load<U8>(6258604u, 0)) goto done3;
    input = load<U32>(6258596u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6258572u, 0)) & 1u)) goto done4;
    input = load<U32>(6258564u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6258496u, 0)) & 1u)) goto done5;
    input = load<U32>(6258488u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6258452u, 0)) & 1u)) goto done6;
    input = load<U32>(6258444u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7739
void owners7739(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6258168u, 0)) goto done2;
    input = load<U32>(6258164u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6258164u, 0, 4294967295u);
done2:;
    if (!load<U8>(6258160u, 0)) goto done3;
    input = load<U32>(6258152u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6258128u, 0)) & 1u)) goto done4;
    input = load<U32>(6258120u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6258052u, 0)) & 1u)) goto done5;
    input = load<U32>(6258044u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6258008u, 0)) & 1u)) goto done6;
    input = load<U32>(6258000u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7740
void owners7740(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6257736u, 0)) goto done2;
    input = load<U32>(6257732u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6257732u, 0, 4294967295u);
done2:;
    if (!load<U8>(6257728u, 0)) goto done3;
    input = load<U32>(6257720u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6257696u, 0)) & 1u)) goto done4;
    input = load<U32>(6257688u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6257620u, 0)) & 1u)) goto done5;
    input = load<U32>(6257612u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6257576u, 0)) & 1u)) goto done6;
    input = load<U32>(6257568u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7766
void owners7766(U32 arg1, U32 arg2) {
    F32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 allocatedblock;
    U32 copydest;
    arg2 = clientmem::pushframe(32);
    store<U8>(arg1, 48, 1u);
    value4 = load<F32>(arg1, 16);
    value6 = load<F32>(arg1, 0);
    value5 = value6 * 0.0f;
    value3 = load<F32>(arg1, 8);
    value2 = value3 * 0.0f;
    value7 = value4 + (value5 + value2);
    store<F32>(arg1, 16, value7);
    value8 = value4 * 0.0f;
    value4 = value8 + (value5 + (value3 * 40.0f));
    store<F32>(arg1, 8, value4);
    value6 = value8 + ((value6 * 40.0f) + value2);
    store<F32>(arg1, 0, value6);
    value3 = load<F32>(arg1, 20);
    value2 = load<F32>(arg1, 4);
    value8 = value2 * 0.0f;
    value9 = load<F32>(arg1, 12);
    value11 = value9 * 0.0f;
    value5 = value3 + (value8 + value11);
    store<F32>(arg1, 20, value5);
    value10 = value3 * 0.0f;
    value3 = value10 + (value8 + (value9 * 40.0f));
    store<F32>(arg1, 12, value3);
    value2 = value10 + ((value2 * 40.0f) + value11);
    store<F32>(arg1, 4, value2);
    if (!load<U8>(5453384u, 0)) {
        allocatedblock = newblock(1008u);
        store<U32>(arg2, 16, 2147484656u);
        store<U32>(arg2, 8, allocatedblock);
        copydest = copymemory(allocatedblock, 310811u, 996u);
        store<U8>(copydest, 996, 0u);
        indirect410(5452920u, copydest);
        textview{arg2, 8}.release();
        store<U64>(5453352u, 0, 0ull);
        store<U8>(5453350u, 0, 255u);
        store<U16>(5453348u, 0, 65535u);
        store<U64>(5453360u, 0, 0ull);
        store<U64>(5453368u, 0, 0ull);
        store<U64>(5453376u, 0, 0ull);
        store<U8>(5453384u, 0, 1u);
        value5 = load<F32>(arg1, 20);
        value3 = load<F32>(arg1, 12);
        value2 = load<F32>(arg1, 4);
        value4 = load<F32>(arg1, 8);
        value6 = load<F32>(arg1, 0);
        value7 = load<F32>(arg1, 16);
    }
    store<U64>(arg2, 24, load<U64>(arg1, 16));
    store<U64>(arg2, 16, load<U64>(arg1, 8));
    store<U64>(arg2, 8, load<U64>(arg1, 0));
    store<U8>(arg1, 48, 1u);
    value8 = value2 * 0.0f;
    value9 = value3 * 0.0f;
    value11 = value5 + (value8 + value9);
    value10 = value5 * 0.0f;
    value5 = value10 + ((value2 * 0.001953125f) + value9);
    value3 = value10 + (value8 + (value3 * 0.001953125f));
    store<F32>(arg1, 20, (value11 + ((value5 * -256.0f) + (value3 * -256.0f))));
    value2 = value6 * 0.0f;
    value8 = value4 * 0.0f;
    value9 = value7 + (value2 + value8);
    value10 = value7 * 0.0f;
    value7 = value10 + ((value6 * 0.001953125f) + value8);
    value4 = value10 + (value2 + (value4 * 0.001953125f));
    store<F32>(arg1, 16, (value9 + ((value7 * -256.0f) + (value4 * -256.0f))));
    value6 = value11 * 0.0f;
    store<F32>(arg1, 12, (value6 + ((value5 * 0.0f) + value3)));
    value2 = value9 * 0.0f;
    store<F32>(arg1, 8, (value2 + ((value7 * 0.0f) + value4)));
    store<F32>(arg1, 4, (value6 + (value5 + (value3 * 0.0f))));
    store<F32>(arg1, 0, (value2 + (value7 + (value4 * 0.0f))));
    store<U32>(arg2, 4, 5452920u);
    store<U32>(arg2, 0, 5453348u);
    paths787(5453352u, arg1, arg2);
    store<U64>(arg1, 16, load<U64>(arg2, 24));
    store<U64>(arg1, 8, load<U64>(arg2, 16));
    store<U64>(arg1, 0, load<U64>(arg2, 8));
    store<U8>(arg1, 48, 1u);
    clientmem::popframe(arg2, 32);
}

// 原函式 7791
void owners7791(U32 input) {
    if (load<U32>(5582760u, 0)) {
        freeblock(load<U32>(5582748u, 0));
        store<U64>(5582752u, 0, 0ull);
        store<U32>(5582748u, 0, 4436080u);
        store<U32>(5582768u, 0, 0u);
        store<U32>(5582760u, 0, 0u);
    }
}

// 原函式 7792
void owners7792(U32 input) {
    if (load<U32>(6553264u, 0)) {
        freeblock(load<U32>(6553252u, 0));
        store<U32>(6553252u, 0, 4557408u);
        store<U32>(6553256u, 0, 0u);
        store<U32>(6553260u, 0, 0u);
        store<U32>(6553264u, 0, 0u);
        store<U32>(6553268u, 0, 0u);
    }
}

// 原函式 7793
void owners7793(U32 arg1, F32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 allocatedblock;
    U32 copydest;
    U32 copydest2;
    F64 value8 = 0, value9 = 0;
    F64 minimum;
    F64 minimum2;
    F64 minimum3;
    allocatedblock = allocblock(64u);
    store<U8>(allocatedblock, 0, 36u);
    store<U64>(allocatedblock, 56, 4613937818241073152ull);
    store<U8>(allocatedblock, 48, 4u);
    store<U64>(allocatedblock, 40, 4613937818241073152ull);
    store<U8>(allocatedblock, 32, 3u);
    store<U64>(allocatedblock, 24, 4607182418800017408ull);
    value6 = 16u;
    store<U8>(allocatedblock, 16, 1u);
    value5 = 8u;
    store<U64>(allocatedblock, 8, 4602678819172646912ull);
    value3 = allocblock(128u);
    store<U64>(value3, 56, load<U64>(allocatedblock, 56));
    store<U64>(value3, 48, load<U64>(allocatedblock, 48));
    store<U64>(value3, 40, load<U64>(allocatedblock, 40));
    store<U64>(value3, 32, load<U64>(allocatedblock, 32));
    store<U64>(value3, 24, load<U64>(allocatedblock, 24));
    store<U64>(value3, 16, load<U64>(allocatedblock, 16));
    store<U64>(value3, 8, load<U64>(allocatedblock, 8));
    store<U64>(value3, 0, load<U64>(allocatedblock, 0));
    freeblock(allocatedblock);
    store<U32>(arg1, 8, value3);
    store<U32>(arg1, 4, 8u);
    store<U8>(value3, 112, 12u);
    store<U64>(value3, 104, 4607182418800017408ull);
    store<U8>(value3, 96, 6u);
    store<U64>(value3, 88, 4607182418800017408ull);
    store<U8>(value3, 80, 5u);
    store<U64>(value3, 72, 4603579539312869376ull);
    store<U8>(value3, 64, 27u);
    value9 = F64(arg2);
    value8 = value9 / 40.0;
    minimum = __builtin_wasm_min_f64(value8, 1.0);
    value8 = U32(value8 < 0.0) ? 0.0 : minimum;
    store<F64>(value3, 120, (F64((F32((((1.0 - value8) * 0.699999988079071) + (value8 * 0.20000000298023224)))))));
    store<U32>(arg1, 0, 8u);
    if (!U32(arg2 >= 0.0f)) {
        value2 = value3;
        value6 = 8u;
        goto done2;
    }
    value2 = allocblock(256u);
    copydest = copymemory(value2, value3, 128u);
    freeblock(value3);
    store<U32>(arg1, 8, copydest);
    store<U32>(arg1, 4, 16u);
    value5 = 11u;
    store<U8>(copydest, 160, 11u);
    store<U64>(copydest, 152, 4596373779801702400ull);
    store<U8>(copydest, 144, 9u);
    store<U64>(copydest, 136, 4607182418800017408ull);
    store<U8>(copydest, 128, 7u);
    value8 = value9 / 30.0;
    minimum2 = __builtin_wasm_min_f64(value8, 1.0);
    value8 = U32(value8 < 0.0) ? 0.0 : minimum2;
    store<F64>(copydest, 168, (F64((F32((((1.0 - value8) * 0.10000000149011612) + (value8 * 5.0)))))));
    store<U32>(arg1, 0, 11u);
done2:;
    if (arg2 >= 2.0f) {
        value9 = value9 / 50.0;
        minimum3 = __builtin_wasm_min_f64(value9, 1.0);
        value9 = U32(value9 < 0.0) ? 0.0 : minimum3;
        arg2 = F32((((1.0 - value9) * 0.0) + (value9 * 4.0)));
        value4 = value5 + 1u;
        if (value5 < value6) {
            value3 = value2;
            goto done5;
        }
        value3 = allocblock((value6 << 5));
        copydest2 = copymemory(value3, value2, (value5 << 4));
        freeblock(value2);
        store<U32>(arg1, 8, copydest2);
        store<U32>(arg1, 4, (value6 << 1));
    done5:;
        value2 = value3 + (value5 << 4);
        store<F64>(value2, 8, F64(arg2));
        store<U8>(value2, 0, 21u);
        store<U32>(arg1, 0, value4);
    }
}

// 原函式 7794
void owners7794(U32 arg1, F32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0, word1;
    U32 copydest;
    F32 value9 = 0;
    value2 = allocblock(64u);
    store<U32>(arg1, 8, value2);
    value5 = 4u;
    store<U32>(arg1, 4, 4u);
    store<U64>(value2, 56, 4611686018427387904ull);
    store<U8>(value2, 48, 16u);
    store<U64>(value2, 40, 4616189618054758400ull);
    store<U8>(value2, 32, 2u);
    store<U64>(value2, 24, 4621819117588971520ull);
    store<U8>(value2, 16, 25u);
    store<U64>(value2, 8, 4587366580546961408ull);
    store<U8>(value2, 0, 20u);
    store<U32>(arg1, 0, 4u);
    if (arg2 >= 2.0f) {
        value3 = allocblock(128u);
        store<U64>(value3, 56, load<U64>(value2, 56));
        store<U64>(value3, 48, load<U64>(value2, 48));
        store<U64>(value3, 40, load<U64>(value2, 40));
        store<U64>(value3, 32, load<U64>(value2, 32));
        store<U64>(value3, 24, load<U64>(value2, 24));
        store<U64>(value3, 16, load<U64>(value2, 16));
        value5 = 8u;
        store<U64>(value3, 8, load<U64>(value2, 8));
        store<U64>(value3, 0, load<U64>(value2, 0));
        freeblock(value2);
        store<U32>(arg1, 8, value3);
        store<U32>(arg1, 4, 8u);
        store<U8>(value3, 64, 10u);
        word0 = value3;
        value9 = ((arg2 + -1.0f) * 3.0f) + 7.0f;
        if (U32(value9 < 4294967296.0f) & U32(value9 >= 0.0f)) {
            word1 = __builtin_wasm_trunc_u_i32_f32(value9);
            goto done5;
        }
        word1 = 0u;
    done5:;
        store<F64>(word0, 72, (F64(U32(U32(word1 < 30u) ? word1 : 30u))));
        value4 = 5u;
        store<U32>(arg1, 0, 5u);
        word0 = 6u;
        if (arg2 >= 3.0f) goto done3;
        goto done2;
    }
    if (!U32(arg2 >= 3.0f)) {
        value3 = value2;
        value4 = 4u;
        goto done2;
    }
    value3 = allocblock(128u);
    store<U64>(value3, 56, load<U64>(value2, 56));
    store<U64>(value3, 48, load<U64>(value2, 48));
    store<U64>(value3, 40, load<U64>(value2, 40));
    store<U64>(value3, 32, load<U64>(value2, 32));
    store<U64>(value3, 24, load<U64>(value2, 24));
    store<U64>(value3, 16, load<U64>(value2, 16));
    store<U64>(value3, 8, load<U64>(value2, 8));
    store<U64>(value3, 0, load<U64>(value2, 0));
    freeblock(value2);
    store<U32>(arg1, 8, value3);
    store<U32>(arg1, 4, 8u);
    value4 = 4u;
    word0 = 5u;
done3:;
    value6 = word0;
    value2 = value3 + (value4 << 4);
    store<U64>(value2, 8, 4611686018427387904ull);
    store<U8>(value2, 0, 24u);
    store<U32>(arg1, 0, value6);
    value5 = 8u;
    value4 = value6;
done2:;
    if (arg2 >= 4.0f) {
        value2 = U32(value4 < value5);
        arg2 = ((arg2 + -1.0f) * 3.0f) + 7.0f;
        if (U32(arg2 < 4294967296.0f) & U32(arg2 >= 0.0f)) {
            word0 = __builtin_wasm_trunc_u_i32_f32(arg2);
            goto done9;
        }
        word0 = 0u;
    done9:;
        value6 = word0;
        value7 = value4 + 1u;
        if (value2) {
            value2 = value3;
            goto done11;
        }
        value2 = allocblock((value5 << 5));
        copydest = copymemory(value2, value3, (value4 << 4));
        freeblock(value3);
        store<U32>(arg1, 8, copydest);
        store<U32>(arg1, 4, (value5 << 1));
    done11:;
        value3 = value2 + (value4 << 4);
        store<U8>(value3, 0, 22u);
        store<F64>(value3, 8, (F64(U32(U32(value6 < 30u) ? value6 : 30u))));
        store<U32>(arg1, 0, value7);
    }
}

// 原函式 7795
void owners7795(U32 arg1, F32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 copydest;
    U32 copydest2;
    U32 copydest3;
    U32 word0, word1;
    F64 value8 = 0;
    value2 = allocblock(64u);
    store<U32>(arg1, 8, value2);
    value5 = 4u;
    store<U32>(arg1, 4, 4u);
    store<U64>(value2, 56, 4613937818241073152ull);
    store<U8>(value2, 48, 28u);
    store<U64>(value2, 40, 4613937818241073152ull);
    store<U8>(value2, 32, 33u);
    store<U64>(value2, 24, 4624633867356078080ull);
    store<U8>(value2, 16, 26u);
    store<U64>(value2, 8, 4587366580546961408ull);
    store<U8>(value2, 0, 82u);
    store<U32>(arg1, 0, 4u);
    if (!U32(arg2 >= 2.0f)) {
        value3 = value2;
        word0 = 4u;
        goto done2;
    }
    value3 = allocblock(128u);
    store<U64>(value3, 56, load<U64>(value2, 56));
    store<U64>(value3, 48, load<U64>(value2, 48));
    store<U64>(value3, 40, load<U64>(value2, 40));
    store<U64>(value3, 32, load<U64>(value2, 32));
    store<U64>(value3, 24, load<U64>(value2, 24));
    store<U64>(value3, 16, load<U64>(value2, 16));
    value5 = 8u;
    store<U64>(value3, 8, load<U64>(value2, 8));
    store<U64>(value3, 0, load<U64>(value2, 0));
    freeblock(value2);
    store<U32>(arg1, 8, value3);
    store<U32>(arg1, 4, 8u);
    store<U8>(value3, 64, 30u);
    word0 = value3;
    value8 = ((F64((arg2 + -1.0f))) * 0.2) + 3.0;
    if (U32(value8 < 4294967296.0) & U32(value8 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value8);
        goto done4;
    }
    word1 = 0u;
done4:;
    store<F64>(word0, 72, (F64(U32(U32(word1 < 10u) ? word1 : 10u))));
    store<U32>(arg1, 0, 5u);
    word0 = 5u;
done2:;
    value4 = word0;
    if (arg2 >= 3.0f) {
        value2 = U32(value4 < value5);
        value8 = ((F64((arg2 + -1.0f))) * 0.2) + 3.0;
        if (U32(value8 < 4294967296.0) & U32(value8 >= 0.0)) {
            word0 = __builtin_wasm_trunc_u_i32_f64(value8);
            goto done7;
        }
        word0 = 0u;
    done7:;
        value6 = word0;
        if (value2) {
            value2 = value3;
            goto done9;
        }
        value2 = allocblock((value5 << 5));
        copydest = copymemory(value2, value3, (value4 << 4));
        freeblock(value3);
        store<U32>(arg1, 8, copydest);
        value5 = value5 << 1;
        store<U32>(arg1, 4, value5);
    done9:;
        value7 = value4 + 1u;
        value3 = value2 + (value4 << 4);
        store<U8>(value3, 0, 29u);
        value8 = F64(U32(U32(value6 < 10u) ? value6 : 10u));
        store<F64>(value3, 8, value8);
        value4 = value4 | 2u;
        if (value4 <= value5) {
            value3 = value2;
            goto done11;
        }
        value3 = allocblock((value5 << 5));
        copydest2 = copymemory(value3, value2, (value7 << 4));
        freeblock(value2);
        store<U32>(arg1, 8, copydest2);
        value5 = value5 << 1;
        store<U32>(arg1, 4, value5);
    done11:;
        value2 = value3 + (value7 << 4);
        store<F64>(value2, 8, value8);
        store<U8>(value2, 0, 31u);
        store<U32>(arg1, 0, value4);
    }
    if (arg2 >= 4.0f) {
        value2 = value4 + 1u;
        if (value4 < value5) {
            value6 = value3;
            goto done14;
        }
        value6 = allocblock((value5 << 5));
        copydest3 = copymemory(value6, value3, (value4 << 4));
        freeblock(value3);
        store<U32>(arg1, 8, copydest3);
        store<U32>(arg1, 4, (value5 << 1));
    done14:;
        value3 = value6 + (value4 << 4);
        store<U64>(value3, 8, 4613937818241073152ull);
        store<U8>(value3, 0, 34u);
        store<U32>(arg1, 0, value2);
    }
}

// 原函式 7796
void owners7796(U32 arg1, F32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 copydest;
    U32 copydest3;
    U32 value8 = 0, word0, word1;
    U32 copydest2;
    F32 value10 = 0;
    value2 = allocblock(64u);
    store<U32>(arg1, 8, value2);
    value4 = 4u;
    store<U32>(arg1, 4, 4u);
    store<U64>(value2, 24, 4617315517961601024ull);
    store<U8>(value2, 16, 19u);
    store<U64>(value2, 8, 4617315517961601024ull);
    store<U8>(value2, 0, 51u);
    store<U32>(arg1, 0, 2u);
    store<U64>(value2, 56, 4607182418800017408ull);
    store<U8>(value2, 48, 14u);
    store<U64>(value2, 40, 4617315517961601024ull);
    store<U8>(value2, 32, 54u);
    if (!U32(arg2 >= 2.0f)) {
        value3 = value2;
        word0 = 4u;
        goto done2;
    }
    value3 = allocblock(128u);
    store<U64>(value3, 56, load<U64>(value2, 56));
    store<U64>(value3, 48, load<U64>(value2, 48));
    store<U64>(value3, 40, load<U64>(value2, 40));
    store<U64>(value3, 32, load<U64>(value2, 32));
    store<U64>(value3, 24, load<U64>(value2, 24));
    store<U64>(value3, 16, load<U64>(value2, 16));
    value4 = 8u;
    store<U64>(value3, 8, load<U64>(value2, 8));
    store<U64>(value3, 0, load<U64>(value2, 0));
    freeblock(value2);
    store<U32>(arg1, 8, value3);
    store<U32>(arg1, 4, 8u);
    store<U64>(value3, 72, 4599075939685498880ull);
    store<U8>(value3, 64, 49u);
    word0 = 5u;
done2:;
    value5 = word0;
    arg2 = arg2 + -1.0f;
    value10 = (arg2 + arg2) + 1.0f;
    if (__builtin_fabsf(value10) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value10);
        goto done4;
    }
    word0 = 2147483648u;
done4:;
    value2 = word0;
    value2 = U32(S32(value2) < 15) ? word0 : 15u;
    value6 = U32(U32(S32(value2) > 0) ? value2 : 0u);
    if (value4 > value5) {
        value2 = value3;
        goto done6;
    }
    value2 = allocblock((value4 << 5));
    copydest = copymemory(value2, value3, (value5 << 4));
    freeblock(value3);
    store<U32>(arg1, 8, copydest);
    value4 = value4 << 1;
    store<U32>(arg1, 4, value4);
done6:;
    value3 = value2 + (value5 << 4);
    store<F64>(value3, 8, F64(F32(S32(value6))));
    store<U8>(value3, 0, 56u);
    value6 = value5 + 1u;
    value10 = arg2 + 1.0f;
    if (__builtin_fabsf(value10) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value10);
        goto done8;
    }
    word0 = 2147483648u;
done8:;
    value3 = word0;
    value3 = U32(S32(value3) < 15) ? word0 : 15u;
    value8 = U32(U32(S32(value3) > 0) ? value3 : 0u);
    value7 = value5 | 2u;
    if (value7 <= value4) {
        value3 = value2;
        goto done10;
    }
    value3 = allocblock((value4 << 5));
    copydest2 = copymemory(value3, value2, (value6 << 4));
    freeblock(value2);
    store<U32>(arg1, 8, copydest2);
    value4 = value4 << 1;
    store<U32>(arg1, 4, value4);
done10:;
    value2 = value3 + (value6 << 4);
    store<F64>(value2, 8, F64(F32(S32(value8))));
    store<U8>(value2, 0, 44u);
    value2 = value5 + 3u;
    if (value2 <= value4) {
        value5 = value3;
        goto done12;
    }
    value5 = allocblock((value4 << 5));
    copydest3 = copymemory(value5, value3, (value7 << 4));
    freeblock(value3);
    store<U32>(arg1, 8, copydest3);
    store<U32>(arg1, 4, (value4 << 1));
done12:;
    value3 = value5 + (value7 << 4);
    store<U8>(value3, 0, 43u);
    word0 = value3;
    arg2 = arg2 + 3.0f;
    if (__builtin_fabsf(arg2) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(arg2);
        goto done14;
    }
    word1 = 2147483648u;
done14:;
    value3 = U32(S32(word1) < 10) ? word1 : 10u;
    store<F64>(word0, 8, (F64((F32(S32(U32(U32(S32(value3) > 0) ? value3 : 0u)))))));
    store<U32>(arg1, 0, value2);
}

// 原函式 7797
void owners7797(U32 arg1, F32 arg2) {
    F64 value4 = 0, value5 = 0, value6 = 0;
    const U32 allocatedblock = allocblock(64u);
    store<U8>(allocatedblock, 0, 21u);
    store<U8>(allocatedblock, 48, 53u);
    store<U64>(allocatedblock, 40, 4607182418800017408ull);
    store<U8>(allocatedblock, 32, 52u);
    store<U8>(allocatedblock, 16, 81u);
    store<U64>(allocatedblock, 8, 4607182418800017408ull);
    value6 = F64(arg2);
    value4 = value6 / 20.0;
    const F64 minimum = __builtin_wasm_min_f64(value4, 1.0);
    value4 = U32(value4 < 0.0) ? 0.0 : minimum;
    value5 = 1.0 - value4;
    store<F64>(allocatedblock, 24, (F64((F32((value5 + (value4 * 0.5)))))));
    store<F64>(allocatedblock, 56, (F64((F32(((value5 + value5) + value4))))));
    const U32 allocatedblock2 = allocblock(128u);
    store<U64>(allocatedblock2, 56, load<U64>(allocatedblock, 56));
    store<U64>(allocatedblock2, 48, load<U64>(allocatedblock, 48));
    store<U64>(allocatedblock2, 40, load<U64>(allocatedblock, 40));
    store<U64>(allocatedblock2, 32, load<U64>(allocatedblock, 32));
    store<U64>(allocatedblock2, 24, load<U64>(allocatedblock, 24));
    store<U64>(allocatedblock2, 16, load<U64>(allocatedblock, 16));
    store<U64>(allocatedblock2, 8, load<U64>(allocatedblock, 8));
    store<U64>(allocatedblock2, 0, load<U64>(allocatedblock, 0));
    freeblock(allocatedblock);
    store<U32>(arg1, 8, allocatedblock2);
    store<U32>(arg1, 4, 8u);
    value4 = value6 / 30.0;
    const F64 minimum2 = __builtin_wasm_min_f64(value4, 1.0);
    value4 = U32(value4 < 0.0) ? 0.0 : minimum2;
    store<F64>(allocatedblock2, 72, (F64((F32((((1.0 - value4) * 0.10000000149011612) + (value4 * 0.4000000059604645)))))));
    store<U8>(allocatedblock2, 64, 80u);
    store<U32>(arg1, 0, 5u);
}

// 原函式 7799
void owners7799(U32 input) {
    U32 value1 = 0, value2 = 0, word0;
    value1 = load<U32>(input, 24);
    value2 = load<U32>(input, 16);
    if (value2) {
        value2 = value1 + (value2 << 4);
        do {
            textview{value1}.release();
            value1 = value1 + 16u;
            word0 = value1;
        } while (word0 != value2);
        value1 = load<U32>(input, 24);
    }
    store<U32>(input, 16, 0u);
    freeblock(value1);
    store<U32>(input, 4, 0u);
    freeblock(load<U32>(input, 12));
    freeblock(input);
}

// 原函式 7800
void owners7800(U32 input) {
    U32 value1 = 0, value2 = 0, word0;
    value1 = load<U32>(input, 24);
    value2 = load<U32>(input, 16);
    if (value2) {
        value2 = value1 + (value2 << 4);
        do {
            textview{value1}.release();
            value1 = value1 + 16u;
            word0 = value1;
        } while (word0 != value2);
        value1 = load<U32>(input, 24);
    }
    store<U32>(input, 16, 0u);
    freeblock(value1);
    store<U32>(input, 4, 0u);
    freeblock(load<U32>(input, 12));
}

// 原函式 7802
U32 owners7802(U32 input) {
    const U32 allocatedblock = newblock(28u);
    store<U32>(allocatedblock, 0, 4557432u);
    owners2562((allocatedblock + 4u), (input + 4u));
    return allocatedblock;
}

// 原函式 7803
void owners7803(U32 input) {
    U32 value1 = 0, value2 = 0, word0;
    store<U32>(input, 0, 4557432u);
    value1 = load<U32>(input, 24);
    value2 = load<U32>(input, 16);
    if (value2) {
        value2 = value1 + (value2 << 4);
        do {
            textview{value1}.release();
            value1 = value1 + 16u;
            word0 = value1;
        } while (word0 != value2);
        value1 = load<U32>(input, 24);
    }
    store<U32>(input, 16, 0u);
    freeblock(value1);
    store<U32>(input, 4, 0u);
    freeblock(load<U32>(input, 12));
    freeblock(input);
}

// 原函式 7804
U32 owners7804(U32 input) {
    U32 value1 = 0, value2 = 0, word0;
    store<U32>(input, 0, 4557432u);
    value1 = load<U32>(input, 24);
    value2 = load<U32>(input, 16);
    if (value2) {
        value2 = value1 + (value2 << 4);
        do {
            textview{value1}.release();
            value1 = value1 + 16u;
            word0 = value1;
        } while (word0 != value2);
        value1 = load<U32>(input, 24);
    }
    store<U32>(input, 16, 0u);
    freeblock(value1);
    store<U32>(input, 4, 0u);
    freeblock(load<U32>(input, 12));
    return input;
}

// 原函式 7805
U32 owners7805(U32 input) {
    store<U32>(input, 4, 0u);
    store<U32>(input, 0, 4553628u);
    freeblock(load<U32>(input, 12));
    return input;
}

// 原函式 7810
void owners7810(U32 input) {
    if (load<U32>(5721036u, 0)) {
        freeblock(load<U32>(5721024u, 0));
        store<U32>(5721024u, 0, 4545280u);
        store<U32>(5721028u, 0, 0u);
        store<U32>(5721032u, 0, 0u);
        store<U32>(5721036u, 0, 0u);
        store<U32>(5721040u, 0, 0u);
    }
}

// 原函式 7815
void owners7815(U32 input) {
    if (load<U32>(5721200u, 0)) {
        freeblock(load<U32>(5721188u, 0));
        store<U64>(5721192u, 0, 0ull);
        store<U32>(5721188u, 0, 4545296u);
        store<U32>(5721208u, 0, 0u);
        store<U32>(5721200u, 0, 0u);
    }
}

// 原函式 7816
void owners7816(U32 input) {
    if (load<U32>(5582788u, 0)) {
        freeblock(load<U32>(5582776u, 0));
        store<U32>(5582776u, 0, 4436096u);
        store<U32>(5582780u, 0, 0u);
        store<U32>(5582784u, 0, 0u);
        store<U32>(5582788u, 0, 0u);
        store<U32>(5582792u, 0, 0u);
    }
}

// 原函式 7818
void owners7818(U32 arg1, U32 arg2) {
    store<U32>(arg2, 0, 0u);
    freeblock(load<U32>(arg2, 8));
}

// 原函式 7820
void owners7820(U32 arg1, U32 arg2) {
    arg1 = load<U32>(arg2, 12);
    store<U32>(arg2, 12, 0u);
    if (arg1) {
        freeblock(arg1);
    }
    arg1 = load<U32>(arg2, 8);
    store<U32>(arg2, 8, 0u);
    if (arg1) {
        freeblock(arg1);
    }
}

// 原函式 7821
void owners7821(U32 input) {
    U32 value1 = 0, word0;
    input = 5684200u;
    do {
        value1 = input - 12u;
        if (S32(U32(load<S8>((input - 1u), 0u))) < 0) {
            freeblock(load<U32>(value1, 0));
        }
        input = value1;
        word0 = input;
    } while (word0 != 5669920u);
}

// 原函式 7822
void owners7822(U32 input) {
    input = load<U32>(input, 12);
    if (input) {
        freeblock(indirect2574(input));
    }
}

// 原函式 7823
void owners7823(U32 input) {
    textview{5669052u}.release();
}

// 原函式 7824
void owners7824(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0;
    value1 = load<U32>(5664964u, 0);
    value2 = load<U32>(5664956u, 0);
    if (value2) {
        input = value1;
        value4 = value2 & 3u;
        if (value4) {
            do {
                store<U32>(input, 8, 0u);
                freeblock(load<U32>(input, 16));
                input = input + 20u;
                ++value3;
                word0 = value3;
            } while (word0 != value4);
        }
        if (((value2 - 1u) & 1073741823u) >= 3u) {
            value1 = value1 + (value2 * 20u);
            do {
                store<U32>(input, 8, 0u);
                freeblock(load<U32>(input, 16));
                store<U32>(input, 28, 0u);
                freeblock(load<U32>(input, 36));
                store<U32>(input, 48, 0u);
                freeblock(load<U32>(input, 56));
                store<U32>(input, 68, 0u);
                freeblock(load<U32>(input, 76));
                input = input + 80u;
                word0 = input;
            } while (word0 != value1);
        }
        value1 = load<U32>(5664964u, 0);
    }
    store<U32>(5664956u, 0, 0u);
    freeblock(value1);
}

// 原函式 7825
void owners7825(U32 arg1, U32 arg2) {
    freeblock(arg2);
}

// 原函式 7826
void owners7826(U32 input) {
    if (load<U32>(5328396u, 0)) {
        freeblock(load<U32>(5328384u, 0));
        store<U64>(5328388u, 0, 0ull);
        store<U32>(5328384u, 0, 4429664u);
        store<U32>(5328404u, 0, 0u);
        store<U32>(5328396u, 0, 0u);
    }
}

// 原函式 7827
void owners7827(U32 input) {
    if (!load<U8>(5650716u, 0)) goto done2;
    store<U32>(5650704u, 0, 0u);
    freeblock(load<U32>(5650712u, 0));
    textview{5650688u}.release();
    store<U32>(5650676u, 0, 0u);
    freeblock(load<U32>(5650684u, 0));
    store<U32>(5650660u, 0, 0u);
    freeblock(load<U32>(5650668u, 0));
    textview{5650644u}.release();
done2:;
}

// 原函式 7828
void owners7828(U32 input) {
    indirect2572();
    freeblock(load<U32>(5634060u, 0));
}

// 原函式 7829
void owners7829(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6408908u, 0)) goto done2;
    input = load<U32>(6408904u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6408904u, 0, 4294967295u);
done2:;
    if (!load<U8>(6408900u, 0)) goto done3;
    input = load<U32>(6408892u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6408868u, 0)) & 1u)) goto done4;
    input = load<U32>(6408860u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6408792u, 0)) & 1u)) goto done5;
    input = load<U32>(6408784u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6408748u, 0)) & 1u)) goto done6;
    input = load<U32>(6408740u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7830
void owners7830(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6408476u, 0)) goto done2;
    input = load<U32>(6408472u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6408472u, 0, 4294967295u);
done2:;
    if (!load<U8>(6408468u, 0)) goto done3;
    input = load<U32>(6408460u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6408436u, 0)) & 1u)) goto done4;
    input = load<U32>(6408428u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6408360u, 0)) & 1u)) goto done5;
    input = load<U32>(6408352u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6408316u, 0)) & 1u)) goto done6;
    input = load<U32>(6408308u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7832
void owners7832(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6408044u, 0)) goto done2;
    input = load<U32>(6408040u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6408040u, 0, 4294967295u);
done2:;
    if (!load<U8>(6408036u, 0)) goto done3;
    input = load<U32>(6408028u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6408004u, 0)) & 1u)) goto done4;
    input = load<U32>(6407996u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6407928u, 0)) & 1u)) goto done5;
    input = load<U32>(6407920u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6407884u, 0)) & 1u)) goto done6;
    input = load<U32>(6407876u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7833
void owners7833(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6407612u, 0)) goto done2;
    input = load<U32>(6407608u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6407608u, 0, 4294967295u);
done2:;
    if (!load<U8>(6407604u, 0)) goto done3;
    input = load<U32>(6407596u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6407572u, 0)) & 1u)) goto done4;
    input = load<U32>(6407564u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6407496u, 0)) & 1u)) goto done5;
    input = load<U32>(6407488u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6407452u, 0)) & 1u)) goto done6;
    input = load<U32>(6407444u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7834
void owners7834(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6407180u, 0)) goto done2;
    input = load<U32>(6407176u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6407176u, 0, 4294967295u);
done2:;
    if (!load<U8>(6407172u, 0)) goto done3;
    input = load<U32>(6407164u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6407140u, 0)) & 1u)) goto done4;
    input = load<U32>(6407132u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6407064u, 0)) & 1u)) goto done5;
    input = load<U32>(6407056u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6407020u, 0)) & 1u)) goto done6;
    input = load<U32>(6407012u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7837
void owners7837(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6409772u, 0)) goto done2;
    input = load<U32>(6409768u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6409768u, 0, 4294967295u);
done2:;
    if (!load<U8>(6409764u, 0)) goto done3;
    input = load<U32>(6409756u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6409732u, 0)) & 1u)) goto done4;
    input = load<U32>(6409724u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6409656u, 0)) & 1u)) goto done5;
    input = load<U32>(6409648u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6409612u, 0)) & 1u)) goto done6;
    input = load<U32>(6409604u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7838
void owners7838(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6409340u, 0)) goto done2;
    input = load<U32>(6409336u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6409336u, 0, 4294967295u);
done2:;
    if (!load<U8>(6409332u, 0)) goto done3;
    input = load<U32>(6409324u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6409300u, 0)) & 1u)) goto done4;
    input = load<U32>(6409292u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6409224u, 0)) & 1u)) goto done5;
    input = load<U32>(6409216u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6409180u, 0)) & 1u)) goto done6;
    input = load<U32>(6409172u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7840
void owners7840(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6411500u, 0)) goto done2;
    input = load<U32>(6411496u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6411496u, 0, 4294967295u);
done2:;
    if (!load<U8>(6411492u, 0)) goto done3;
    input = load<U32>(6411484u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6411460u, 0)) & 1u)) goto done4;
    input = load<U32>(6411452u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6411384u, 0)) & 1u)) goto done5;
    input = load<U32>(6411376u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6411340u, 0)) & 1u)) goto done6;
    input = load<U32>(6411332u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7842
void owners7842(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6411068u, 0)) goto done2;
    input = load<U32>(6411064u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6411064u, 0, 4294967295u);
done2:;
    if (!load<U8>(6411060u, 0)) goto done3;
    input = load<U32>(6411052u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6411028u, 0)) & 1u)) goto done4;
    input = load<U32>(6411020u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6410952u, 0)) & 1u)) goto done5;
    input = load<U32>(6410944u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6410908u, 0)) & 1u)) goto done6;
    input = load<U32>(6410900u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7843
void owners7843(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6410636u, 0)) goto done2;
    input = load<U32>(6410632u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6410632u, 0, 4294967295u);
done2:;
    if (!load<U8>(6410628u, 0)) goto done3;
    input = load<U32>(6410620u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6410596u, 0)) & 1u)) goto done4;
    input = load<U32>(6410588u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6410520u, 0)) & 1u)) goto done5;
    input = load<U32>(6410512u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6410476u, 0)) & 1u)) goto done6;
    input = load<U32>(6410468u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7844
void owners7844(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6410204u, 0)) goto done2;
    input = load<U32>(6410200u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6410200u, 0, 4294967295u);
done2:;
    if (!load<U8>(6410196u, 0)) goto done3;
    input = load<U32>(6410188u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6410164u, 0)) & 1u)) goto done4;
    input = load<U32>(6410156u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6410088u, 0)) & 1u)) goto done5;
    input = load<U32>(6410080u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6410044u, 0)) & 1u)) goto done6;
    input = load<U32>(6410036u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7846
void owners7846(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6412364u, 0)) goto done2;
    input = load<U32>(6412360u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6412360u, 0, 4294967295u);
done2:;
    if (!load<U8>(6412356u, 0)) goto done3;
    input = load<U32>(6412348u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6412324u, 0)) & 1u)) goto done4;
    input = load<U32>(6412316u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6412248u, 0)) & 1u)) goto done5;
    input = load<U32>(6412240u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6412204u, 0)) & 1u)) goto done6;
    input = load<U32>(6412196u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7847
void owners7847(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6411932u, 0)) goto done2;
    input = load<U32>(6411928u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6411928u, 0, 4294967295u);
done2:;
    if (!load<U8>(6411924u, 0)) goto done3;
    input = load<U32>(6411916u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6411892u, 0)) & 1u)) goto done4;
    input = load<U32>(6411884u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6411816u, 0)) & 1u)) goto done5;
    input = load<U32>(6411808u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6411772u, 0)) & 1u)) goto done6;
    input = load<U32>(6411764u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7849
void owners7849(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6413660u, 0)) goto done2;
    input = load<U32>(6413656u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6413656u, 0, 4294967295u);
done2:;
    if (!load<U8>(6413652u, 0)) goto done3;
    input = load<U32>(6413644u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6413620u, 0)) & 1u)) goto done4;
    input = load<U32>(6413612u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6413544u, 0)) & 1u)) goto done5;
    input = load<U32>(6413536u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6413500u, 0)) & 1u)) goto done6;
    input = load<U32>(6413492u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7850
void owners7850(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6413228u, 0)) goto done2;
    input = load<U32>(6413224u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6413224u, 0, 4294967295u);
done2:;
    if (!load<U8>(6413220u, 0)) goto done3;
    input = load<U32>(6413212u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6413188u, 0)) & 1u)) goto done4;
    input = load<U32>(6413180u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6413112u, 0)) & 1u)) goto done5;
    input = load<U32>(6413104u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6413068u, 0)) & 1u)) goto done6;
    input = load<U32>(6413060u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7851
void owners7851(U32 input) {
    textview{5455680u}.release();
}

// 原函式 7852
void owners7852(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6412796u, 0)) goto done2;
    input = load<U32>(6412792u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6412792u, 0, 4294967295u);
done2:;
    if (!load<U8>(6412788u, 0)) goto done3;
    input = load<U32>(6412780u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6412756u, 0)) & 1u)) goto done4;
    input = load<U32>(6412748u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6412680u, 0)) & 1u)) goto done5;
    input = load<U32>(6412672u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6412636u, 0)) & 1u)) goto done6;
    input = load<U32>(6412628u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7854
void owners7854(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6415404u, 0)) goto done2;
    input = load<U32>(6415400u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6415400u, 0, 4294967295u);
done2:;
    if (!load<U8>(6415396u, 0)) goto done3;
    input = load<U32>(6415388u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6415364u, 0)) & 1u)) goto done4;
    input = load<U32>(6415356u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6415288u, 0)) & 1u)) goto done5;
    input = load<U32>(6415280u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6415244u, 0)) & 1u)) goto done6;
    input = load<U32>(6415236u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7855
void owners7855(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6414972u, 0)) goto done2;
    input = load<U32>(6414968u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6414968u, 0, 4294967295u);
done2:;
    if (!load<U8>(6414964u, 0)) goto done3;
    input = load<U32>(6414956u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6414932u, 0)) & 1u)) goto done4;
    input = load<U32>(6414924u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6414856u, 0)) & 1u)) goto done5;
    input = load<U32>(6414848u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6414812u, 0)) & 1u)) goto done6;
    input = load<U32>(6414804u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7856
void owners7856(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6414540u, 0)) goto done2;
    input = load<U32>(6414536u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6414536u, 0, 4294967295u);
done2:;
    if (!load<U8>(6414532u, 0)) goto done3;
    input = load<U32>(6414524u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6414500u, 0)) & 1u)) goto done4;
    input = load<U32>(6414492u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6414424u, 0)) & 1u)) goto done5;
    input = load<U32>(6414416u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6414380u, 0)) & 1u)) goto done6;
    input = load<U32>(6414372u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7857
void owners7857(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6414108u, 0)) goto done2;
    input = load<U32>(6414104u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6414104u, 0, 4294967295u);
done2:;
    if (!load<U8>(6414100u, 0)) goto done3;
    input = load<U32>(6414092u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6414068u, 0)) & 1u)) goto done4;
    input = load<U32>(6414060u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6413992u, 0)) & 1u)) goto done5;
    input = load<U32>(6413984u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6413948u, 0)) & 1u)) goto done6;
    input = load<U32>(6413940u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7860
void owners7860(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6416708u, 0)) goto done2;
    input = load<U32>(6416704u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6416704u, 0, 4294967295u);
done2:;
    if (!load<U8>(6416700u, 0)) goto done3;
    input = load<U32>(6416692u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6416668u, 0)) & 1u)) goto done4;
    input = load<U32>(6416660u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6416592u, 0)) & 1u)) goto done5;
    input = load<U32>(6416584u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6416548u, 0)) & 1u)) goto done6;
    input = load<U32>(6416540u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7861
void owners7861(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6416276u, 0)) goto done2;
    input = load<U32>(6416272u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6416272u, 0, 4294967295u);
done2:;
    if (!load<U8>(6416268u, 0)) goto done3;
    input = load<U32>(6416260u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6416236u, 0)) & 1u)) goto done4;
    input = load<U32>(6416228u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6416160u, 0)) & 1u)) goto done5;
    input = load<U32>(6416152u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6416116u, 0)) & 1u)) goto done6;
    input = load<U32>(6416108u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7862
void owners7862(U32 input) {
    textview{5455668u}.release();
}

// 原函式 7863
void owners7863(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6415844u, 0)) goto done2;
    input = load<U32>(6415840u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6415840u, 0, 4294967295u);
done2:;
    if (!load<U8>(6415836u, 0)) goto done3;
    input = load<U32>(6415828u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6415804u, 0)) & 1u)) goto done4;
    input = load<U32>(6415796u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6415728u, 0)) & 1u)) goto done5;
    input = load<U32>(6415720u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6415684u, 0)) & 1u)) goto done6;
    input = load<U32>(6415676u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7864
void owners7864(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, word0, word1;
    F32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    F32 real1;
    arg1 = clientmem::pushframe(224);
    savecanvas(load<U32>(arg2, 228));
    value6 = copymemory(((arg1 + 32u) | 4u), arg2, 184u);
    store<U8>(arg2, 48, 1u);
    value10 = load<F32>(arg2, 20);
    value8 = load<F32>(arg2, 4);
    value7 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value10 + ((value8 * 0.0f) + (value7 * 0.0f))));
    value11 = load<F32>(arg2, 16);
    value9 = load<F32>(arg2, 0);
    value12 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value11 + ((value9 * 0.0f) + (value12 * 0.0f))));
    value10 = value10 * 0.0f;
    store<F32>(arg2, 12, (value10 + ((value8 * (-1.2246469e-16f)) - value7)));
    value11 = value11 * 0.0f;
    store<F32>(arg2, 8, (value11 + ((value9 * (-1.2246469e-16f)) - value12)));
    store<F32>(arg2, 4, (value10 + ((value7 * 1.2246469e-16f) - value8)));
    store<F32>(arg2, 0, (value11 + ((value12 * 1.2246469e-16f) - value9)));
    if (U32(load<U8>(arg2, 56)) != 1u) {
        store<U8>(arg2, 56, 1u);
        setlinejoin(load<U32>(arg2, 228), 1u);
    }
    if (load<U32>(arg2, 52) != 1u) {
        store<U32>(arg2, 52, 1u);
        setlinecap(load<U32>(arg2, 228), 1u);
    }
    if (!(!(U32(load<U8>(6415848u, 0)) & 1u))) goto branch4;
    frame = clientmem::pushframe(16);
    store<U32>(6415820u, 0, 4294967295u);
    store<U32>(6415796u, 0, 6415732u);
    store<U32>(6415720u, 0, 6415688u);
    store<U32>(6415676u, 0, 6415420u);
    store<U64>(6415812u, 0, 4ull);
    store<U64>(6415800u, 0, 137438953472ull);
    store<U64>(6415724u, 0, 274877906944ull);
    store<U64>(6415680u, 0, 274877906944ull);
    store<U8>(6415826u, 0, 0u);
    store<U16>(6415808u, 0, 0u);
    store<U16>(6415824u, 0, 0u);
    store<U8>(6415844u, 0, 0u);
    store<U8>(6415840u, 0, 0u);
    store<U8>(6415836u, 0, 0u);
    store<U8>(6415828u, 0, 0u);
    store<U32>(6415820u, 0, 0u);
    store<U64>(frame, 0, 1097859072ull);
    browserhooks395(6415676u, frame);
    store<U8>(frame, 15, 0u);
    browserhooks380(6415720u, (frame + 15u));
    if (((U32(load<U8>(6415824u, 0)) - 1u) & 255u) <= 1u) {
        store<U8>(6415824u, 0, 0u);
    }
    store<U32>(6415812u, 0, 4u);
    if (load<U8>(6415836u, 0)) {
        value3 = load<U32>(6415828u, 0);
        if (!value3) goto done7;
        value5 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value5 - 1u));
        if (value5 != 1u) goto done7;
        indirect371((value3 + 4u));
        freeblock(value3);
    done7:;
        store<U8>(6415836u, 0, 0u);
    }
    if (load<U8>(6415844u, 0)) {
        value3 = load<U32>(6415840u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6415840u, 0, 4294967295u);
        }
        store<U8>(6415844u, 0, 0u);
    }
    store<U64>(frame, 0, 4687422057628183042ull);
    recordwriters387(6415420u);
    browserhooks395(6415676u, frame);
    store<U8>(frame, 15, 1u);
    browserhooks380(6415720u, (frame + 15u));
    store<U32>(6415816u, 0, (load<U32>(6415816u, 0) | 1u));
    if (load<U8>(6415836u, 0)) {
        value3 = load<U32>(6415828u, 0);
        if (!value3) goto done11;
        value5 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value5 - 1u));
        if (value5 != 1u) goto done11;
        indirect371((value3 + 4u));
        freeblock(value3);
    done11:;
        store<U8>(6415836u, 0, 0u);
    }
    if (load<U8>(6415844u, 0)) {
        value3 = load<U32>(6415840u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6415840u, 0, 4294967295u);
        }
        store<U8>(6415844u, 0, 0u);
    }
    store<U64>(frame, 0, 13935334517546177542ull);
    recordwriters387(6415420u);
    browserhooks395(6415676u, frame);
    store<U8>(frame, 15, 1u);
    browserhooks380(6415720u, (frame + 15u));
    store<U32>(6415816u, 0, (load<U32>(6415816u, 0) | 1u));
    if (load<U8>(6415836u, 0)) {
        value3 = load<U32>(6415828u, 0);
        if (!value3) goto done15;
        value5 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value5 - 1u));
        if (value5 != 1u) goto done15;
        indirect371((value3 + 4u));
        freeblock(value3);
    done15:;
        store<U8>(6415836u, 0, 0u);
    }
    if (load<U8>(6415844u, 0)) {
        value3 = load<U32>(6415840u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6415840u, 0, 4294967295u);
        }
        store<U8>(6415844u, 0, 0u);
    }
    store<U64>(frame, 0, 4711962484986369025ull);
    recordwriters387(6415420u);
    browserhooks395(6415676u, frame);
    store<U8>(frame, 15, 1u);
    browserhooks380(6415720u, (frame + 15u));
    store<U32>(6415816u, 0, (load<U32>(6415816u, 0) | 1u));
    if (load<U8>(6415836u, 0)) {
        value3 = load<U32>(6415828u, 0);
        if (!value3) goto done19;
        value5 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value5 - 1u));
        if (value5 != 1u) goto done19;
        indirect371((value3 + 4u));
        freeblock(value3);
    done19:;
        store<U8>(6415836u, 0, 0u);
    }
    if (load<U8>(6415844u, 0)) {
        value3 = load<U32>(6415840u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6415840u, 0, 4294967295u);
        }
        store<U8>(6415844u, 0, 0u);
    }
    store<U64>(frame, 0, 13910794103072893440ull);
    recordwriters387(6415420u);
    browserhooks395(6415676u, frame);
    store<U8>(frame, 15, 1u);
    browserhooks380(6415720u, (frame + 15u));
    store<U32>(6415816u, 0, (load<U32>(6415816u, 0) | 1u));
    if (load<U8>(6415836u, 0)) {
        value3 = load<U32>(6415828u, 0);
        if (!value3) goto done23;
        value5 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value5 - 1u));
        if (value5 != 1u) goto done23;
        indirect371((value3 + 4u));
        freeblock(value3);
    done23:;
        store<U8>(6415836u, 0, 0u);
    }
    if (load<U8>(6415844u, 0)) {
        value3 = load<U32>(6415840u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6415840u, 0, 4294967295u);
        }
        store<U8>(6415844u, 0, 0u);
    }
    value3 = load<U32>(6415724u, 0);
    if (!value3) goto done26;
    word0 = (value3 + load<U32>(6415720u, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done26;
    recordwriters387(6415420u);
    store<U8>(frame, 0, 5u);
    browserhooks380(6415720u, frame);
done26:;
    if (load<U8>(6415836u, 0)) {
        value3 = load<U32>(6415828u, 0);
        if (!value3) goto done28;
        value5 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value5 - 1u));
        if (value5 != 1u) goto done28;
        indirect371((value3 + 4u));
        freeblock(value3);
    done28:;
        store<U8>(6415836u, 0, 0u);
    }
    if (load<U8>(6415844u, 0)) {
        value3 = load<U32>(6415840u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6415840u, 0, 4294967295u);
        }
        store<U8>(6415844u, 0, 0u);
    }
    clientmem::popframe(frame, 16);
    store<U8>(6415848u, 0, 1u);
branch4:;
    if (!(U32(load<U8>(6416280u, 0)) & 1u)) {
        owners629(6415852u, 6415420u);
        store<U8>(6416280u, 0, 1u);
    }
    if (!(U32(load<U8>(6416712u, 0)) & 1u)) {
        browserhooks403(6416284u, 6415420u, 2.0f, 1u, 1u, 1.0f);
        store<U8>(6416712u, 0, 1u);
    }
    frame = U32(load<U8>(arg3, 9));
    value3 = U32(load<U8>(arg3, 8));
    word0 = arg1;
    value8 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value9 = value8 * 0.09019608050584793f;
    value12 = F32((F64(U32(load<U8>(arg3, 10))) / 255.0));
    value7 = (value9 + value12) * 255.0f;
    if (U32(value7 < 4294967296.0f) & U32(value7 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value7);
        goto done33;
    }
    word1 = 0u;
done33:;
    arg3 = word1;
    store<U8>(word0, 14, word1);
    word0 = arg1;
    real1 = value9;
    value9 = F32((F64(frame) / 255.0));
    value7 = (real1 + value9) * 255.0f;
    if (U32(value7 < 4294967296.0f) & U32(value7 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value7);
        goto done35;
    }
    word1 = 0u;
done35:;
    store<U8>(word0, 25, word1);
    word0 = arg1;
    value10 = F32((F64(value3) / 255.0));
    value7 = ((value8 * 0.6784313917160034f) + value10) * 255.0f;
    if (U32(value7 < 4294967296.0f) & U32(value7 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value7);
        goto done37;
    }
    word1 = 0u;
done37:;
    store<U8>(word0, 24, word1);
    store<U8>(arg1, 26, arg3);
    store<U16>(arg1, 12, U32(load<U16>(arg1, 24)));
    setfillcolor(arg2, (arg1 + 12u));
    value11 = value8 * 0.07450980693101883f;
    value7 = (value11 + value12) * 255.0f;
    if (U32(value7 < 4294967296.0f) & U32(value7 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value7);
        goto done39;
    }
    word0 = 0u;
done39:;
    arg3 = word0;
    value7 = (value11 + value9) * 255.0f;
    if (U32(value7 < 4294967296.0f) & U32(value7 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value7);
        goto done41;
    }
    word0 = 0u;
done41:;
    frame = word0;
    value8 = ((value8 * 0.5490196347236633f) + value10) * 255.0f;
    if (U32(value8 < 4294967296.0f) & U32(value8 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value8);
        goto done43;
    }
    word0 = 0u;
done43:;
    value3 = word0;
    value5 = owners382(6415852u);
    if (load<U32>(value5, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value5, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6416240u, 0)));
    }
    store<U8>(arg1, 10, arg3);
    store<U8>(arg1, 17, frame);
    store<U8>(arg1, 16, value3);
    store<U8>(arg1, 18, arg3);
    store<U16>(arg1, 8, U32(load<U16>(arg1, 16)));
    setfillcolor(arg2, (arg1 + 8u));
    arg3 = owners382(6416284u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6416672u, 0)));
    }
    arg2 = copymemory(arg2, value6, 178u);
    beginpath(load<U32>(arg2, 228));
    restorecanvas(load<U32>(arg2, 228));
    clientmem::popframe(arg1, 224);
}

// 原函式 7867
void owners7867(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6417580u, 0)) goto done2;
    input = load<U32>(6417576u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6417576u, 0, 4294967295u);
done2:;
    if (!load<U8>(6417572u, 0)) goto done3;
    input = load<U32>(6417564u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6417540u, 0)) & 1u)) goto done4;
    input = load<U32>(6417532u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6417464u, 0)) & 1u)) goto done5;
    input = load<U32>(6417456u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6417420u, 0)) & 1u)) goto done6;
    input = load<U32>(6417412u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7868
void owners7868(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6417148u, 0)) goto done2;
    input = load<U32>(6417144u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6417144u, 0, 4294967295u);
done2:;
    if (!load<U8>(6417140u, 0)) goto done3;
    input = load<U32>(6417132u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6417108u, 0)) & 1u)) goto done4;
    input = load<U32>(6417100u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6417032u, 0)) & 1u)) goto done5;
    input = load<U32>(6417024u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6416988u, 0)) & 1u)) goto done6;
    input = load<U32>(6416980u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7871
void owners7871(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6418452u, 0)) goto done2;
    input = load<U32>(6418448u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6418448u, 0, 4294967295u);
done2:;
    if (!load<U8>(6418444u, 0)) goto done3;
    input = load<U32>(6418436u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6418412u, 0)) & 1u)) goto done4;
    input = load<U32>(6418404u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6418336u, 0)) & 1u)) goto done5;
    input = load<U32>(6418328u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6418292u, 0)) & 1u)) goto done6;
    input = load<U32>(6418284u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7872
void owners7872(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6418020u, 0)) goto done2;
    input = load<U32>(6418016u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6418016u, 0, 4294967295u);
done2:;
    if (!load<U8>(6418012u, 0)) goto done3;
    input = load<U32>(6418004u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6417980u, 0)) & 1u)) goto done4;
    input = load<U32>(6417972u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6417904u, 0)) & 1u)) goto done5;
    input = load<U32>(6417896u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6417860u, 0)) & 1u)) goto done6;
    input = load<U32>(6417852u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7873
void owners7873(U32 input) {
    textview{5455656u}.release();
}

// 原函式 7878
void owners7878(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6418900u, 0)) goto done2;
    input = load<U32>(6418896u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6418896u, 0, 4294967295u);
done2:;
    if (!load<U8>(6418892u, 0)) goto done3;
    input = load<U32>(6418884u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6418860u, 0)) & 1u)) goto done4;
    input = load<U32>(6418852u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6418784u, 0)) & 1u)) goto done5;
    input = load<U32>(6418776u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6418740u, 0)) & 1u)) goto done6;
    input = load<U32>(6418732u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7881
void owners7881(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6419788u, 0)) goto done2;
    input = load<U32>(6419784u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6419784u, 0, 4294967295u);
done2:;
    if (!load<U8>(6419780u, 0)) goto done3;
    input = load<U32>(6419772u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6419748u, 0)) & 1u)) goto done4;
    input = load<U32>(6419740u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6419672u, 0)) & 1u)) goto done5;
    input = load<U32>(6419664u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6419628u, 0)) & 1u)) goto done6;
    input = load<U32>(6419620u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7882
void owners7882(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6419356u, 0)) goto done2;
    input = load<U32>(6419352u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6419352u, 0, 4294967295u);
done2:;
    if (!load<U8>(6419348u, 0)) goto done3;
    input = load<U32>(6419340u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6419316u, 0)) & 1u)) goto done4;
    input = load<U32>(6419308u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6419240u, 0)) & 1u)) goto done5;
    input = load<U32>(6419232u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6419196u, 0)) & 1u)) goto done6;
    input = load<U32>(6419188u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7883
void releasestartuptextset(U32 unused) {
    flatset::releasetext<flatset::startuptext>(unused);
}

// 原函式 7886
void owners7886(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6420652u, 0)) goto done2;
    input = load<U32>(6420648u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6420648u, 0, 4294967295u);
done2:;
    if (!load<U8>(6420644u, 0)) goto done3;
    input = load<U32>(6420636u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6420612u, 0)) & 1u)) goto done4;
    input = load<U32>(6420604u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6420536u, 0)) & 1u)) goto done5;
    input = load<U32>(6420528u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6420492u, 0)) & 1u)) goto done6;
    input = load<U32>(6420484u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7887
void owners7887(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6420220u, 0)) goto done2;
    input = load<U32>(6420216u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6420216u, 0, 4294967295u);
done2:;
    if (!load<U8>(6420212u, 0)) goto done3;
    input = load<U32>(6420204u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6420180u, 0)) & 1u)) goto done4;
    input = load<U32>(6420172u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6420104u, 0)) & 1u)) goto done5;
    input = load<U32>(6420096u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6420060u, 0)) & 1u)) goto done6;
    input = load<U32>(6420052u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7891
void owners7891(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6421516u, 0)) goto done2;
    input = load<U32>(6421512u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6421512u, 0, 4294967295u);
done2:;
    if (!load<U8>(6421508u, 0)) goto done3;
    input = load<U32>(6421500u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6421476u, 0)) & 1u)) goto done4;
    input = load<U32>(6421468u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6421400u, 0)) & 1u)) goto done5;
    input = load<U32>(6421392u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6421356u, 0)) & 1u)) goto done6;
    input = load<U32>(6421348u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7892
void owners7892(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6421084u, 0)) goto done2;
    input = load<U32>(6421080u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6421080u, 0, 4294967295u);
done2:;
    if (!load<U8>(6421076u, 0)) goto done3;
    input = load<U32>(6421068u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6421044u, 0)) & 1u)) goto done4;
    input = load<U32>(6421036u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6420968u, 0)) & 1u)) goto done5;
    input = load<U32>(6420960u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6420924u, 0)) & 1u)) goto done6;
    input = load<U32>(6420916u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7894
void owners7894(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6422716u, 0)) goto done2;
    input = load<U32>(6422712u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6422712u, 0, 4294967295u);
done2:;
    if (!load<U8>(6422708u, 0)) goto done3;
    input = load<U32>(6422700u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6422676u, 0)) & 1u)) goto done4;
    input = load<U32>(6422668u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6422600u, 0)) & 1u)) goto done5;
    input = load<U32>(6422592u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6422556u, 0)) & 1u)) goto done6;
    input = load<U32>(6422548u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7895
void owners7895(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6422284u, 0)) goto done2;
    input = load<U32>(6422280u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6422280u, 0, 4294967295u);
done2:;
    if (!load<U8>(6422276u, 0)) goto done3;
    input = load<U32>(6422268u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6422244u, 0)) & 1u)) goto done4;
    input = load<U32>(6422236u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6422168u, 0)) & 1u)) goto done5;
    input = load<U32>(6422160u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6422124u, 0)) & 1u)) goto done6;
    input = load<U32>(6422116u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7898
void owners7898(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6425332u, 0)) goto done2;
    input = load<U32>(6425328u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6425328u, 0, 4294967295u);
done2:;
    if (!load<U8>(6425324u, 0)) goto done3;
    input = load<U32>(6425316u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6425292u, 0)) & 1u)) goto done4;
    input = load<U32>(6425284u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6425216u, 0)) & 1u)) goto done5;
    input = load<U32>(6425208u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6425172u, 0)) & 1u)) goto done6;
    input = load<U32>(6425164u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7899
void owners7899(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6424900u, 0)) goto done2;
    input = load<U32>(6424896u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6424896u, 0, 4294967295u);
done2:;
    if (!load<U8>(6424892u, 0)) goto done3;
    input = load<U32>(6424884u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6424860u, 0)) & 1u)) goto done4;
    input = load<U32>(6424852u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6424784u, 0)) & 1u)) goto done5;
    input = load<U32>(6424776u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6424740u, 0)) & 1u)) goto done6;
    input = load<U32>(6424732u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7900
void owners7900(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6424468u, 0)) goto done2;
    input = load<U32>(6424464u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6424464u, 0, 4294967295u);
done2:;
    if (!load<U8>(6424460u, 0)) goto done3;
    input = load<U32>(6424452u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6424428u, 0)) & 1u)) goto done4;
    input = load<U32>(6424420u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6424352u, 0)) & 1u)) goto done5;
    input = load<U32>(6424344u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6424308u, 0)) & 1u)) goto done6;
    input = load<U32>(6424300u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7901
void owners7901(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6424036u, 0)) goto done2;
    input = load<U32>(6424032u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6424032u, 0, 4294967295u);
done2:;
    if (!load<U8>(6424028u, 0)) goto done3;
    input = load<U32>(6424020u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6423996u, 0)) & 1u)) goto done4;
    input = load<U32>(6423988u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6423920u, 0)) & 1u)) goto done5;
    input = load<U32>(6423912u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6423876u, 0)) & 1u)) goto done6;
    input = load<U32>(6423868u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7902
void owners7902(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6423604u, 0)) goto done2;
    input = load<U32>(6423600u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6423600u, 0, 4294967295u);
done2:;
    if (!load<U8>(6423596u, 0)) goto done3;
    input = load<U32>(6423588u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6423564u, 0)) & 1u)) goto done4;
    input = load<U32>(6423556u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6423488u, 0)) & 1u)) goto done5;
    input = load<U32>(6423480u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6423444u, 0)) & 1u)) goto done6;
    input = load<U32>(6423436u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7903
void owners7903(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6423172u, 0)) goto done2;
    input = load<U32>(6423168u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6423168u, 0, 4294967295u);
done2:;
    if (!load<U8>(6423164u, 0)) goto done3;
    input = load<U32>(6423156u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6423132u, 0)) & 1u)) goto done4;
    input = load<U32>(6423124u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6423056u, 0)) & 1u)) goto done5;
    input = load<U32>(6423048u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6423012u, 0)) & 1u)) goto done6;
    input = load<U32>(6423004u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7906
void owners7906(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6427068u, 0)) goto done2;
    input = load<U32>(6427064u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6427064u, 0, 4294967295u);
done2:;
    if (!load<U8>(6427060u, 0)) goto done3;
    input = load<U32>(6427052u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6427028u, 0)) & 1u)) goto done4;
    input = load<U32>(6427020u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6426952u, 0)) & 1u)) goto done5;
    input = load<U32>(6426944u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6426908u, 0)) & 1u)) goto done6;
    input = load<U32>(6426900u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7907
void owners7907(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6426636u, 0)) goto done2;
    input = load<U32>(6426632u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6426632u, 0, 4294967295u);
done2:;
    if (!load<U8>(6426628u, 0)) goto done3;
    input = load<U32>(6426620u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6426596u, 0)) & 1u)) goto done4;
    input = load<U32>(6426588u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6426520u, 0)) & 1u)) goto done5;
    input = load<U32>(6426512u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6426476u, 0)) & 1u)) goto done6;
    input = load<U32>(6426468u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7908
void owners7908(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6426204u, 0)) goto done2;
    input = load<U32>(6426200u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6426200u, 0, 4294967295u);
done2:;
    if (!load<U8>(6426196u, 0)) goto done3;
    input = load<U32>(6426188u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6426164u, 0)) & 1u)) goto done4;
    input = load<U32>(6426156u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6426088u, 0)) & 1u)) goto done5;
    input = load<U32>(6426080u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6426044u, 0)) & 1u)) goto done6;
    input = load<U32>(6426036u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7909
void owners7909(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6425772u, 0)) goto done2;
    input = load<U32>(6425768u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6425768u, 0, 4294967295u);
done2:;
    if (!load<U8>(6425764u, 0)) goto done3;
    input = load<U32>(6425756u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6425732u, 0)) & 1u)) goto done4;
    input = load<U32>(6425724u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6425656u, 0)) & 1u)) goto done5;
    input = load<U32>(6425648u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6425612u, 0)) & 1u)) goto done6;
    input = load<U32>(6425604u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7912
void owners7912(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6427524u, 0)) goto done2;
    input = load<U32>(6427520u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6427520u, 0, 4294967295u);
done2:;
    if (!load<U8>(6427516u, 0)) goto done3;
    input = load<U32>(6427508u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6427484u, 0)) & 1u)) goto done4;
    input = load<U32>(6427476u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6427408u, 0)) & 1u)) goto done5;
    input = load<U32>(6427400u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6427364u, 0)) & 1u)) goto done6;
    input = load<U32>(6427356u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7918
void owners7918(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6430124u, 0)) goto done2;
    input = load<U32>(6430120u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6430120u, 0, 4294967295u);
done2:;
    if (!load<U8>(6430116u, 0)) goto done3;
    input = load<U32>(6430108u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6430084u, 0)) & 1u)) goto done4;
    input = load<U32>(6430076u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6430008u, 0)) & 1u)) goto done5;
    input = load<U32>(6430000u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6429964u, 0)) & 1u)) goto done6;
    input = load<U32>(6429956u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7919
void owners7919(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6429692u, 0)) goto done2;
    input = load<U32>(6429688u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6429688u, 0, 4294967295u);
done2:;
    if (!load<U8>(6429684u, 0)) goto done3;
    input = load<U32>(6429676u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6429652u, 0)) & 1u)) goto done4;
    input = load<U32>(6429644u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6429576u, 0)) & 1u)) goto done5;
    input = load<U32>(6429568u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6429532u, 0)) & 1u)) goto done6;
    input = load<U32>(6429524u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7920
void owners7920(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6429260u, 0)) goto done2;
    input = load<U32>(6429256u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6429256u, 0, 4294967295u);
done2:;
    if (!load<U8>(6429252u, 0)) goto done3;
    input = load<U32>(6429244u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6429220u, 0)) & 1u)) goto done4;
    input = load<U32>(6429212u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6429144u, 0)) & 1u)) goto done5;
    input = load<U32>(6429136u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6429100u, 0)) & 1u)) goto done6;
    input = load<U32>(6429092u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7921
void owners7921(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6428828u, 0)) goto done2;
    input = load<U32>(6428824u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6428824u, 0, 4294967295u);
done2:;
    if (!load<U8>(6428820u, 0)) goto done3;
    input = load<U32>(6428812u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6428788u, 0)) & 1u)) goto done4;
    input = load<U32>(6428780u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6428712u, 0)) & 1u)) goto done5;
    input = load<U32>(6428704u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6428668u, 0)) & 1u)) goto done6;
    input = load<U32>(6428660u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7922
void owners7922(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6428396u, 0)) goto done2;
    input = load<U32>(6428392u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6428392u, 0, 4294967295u);
done2:;
    if (!load<U8>(6428388u, 0)) goto done3;
    input = load<U32>(6428380u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6428356u, 0)) & 1u)) goto done4;
    input = load<U32>(6428348u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6428280u, 0)) & 1u)) goto done5;
    input = load<U32>(6428272u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6428236u, 0)) & 1u)) goto done6;
    input = load<U32>(6428228u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7923
void owners7923(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6427964u, 0)) goto done2;
    input = load<U32>(6427960u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6427960u, 0, 4294967295u);
done2:;
    if (!load<U8>(6427956u, 0)) goto done3;
    input = load<U32>(6427948u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6427924u, 0)) & 1u)) goto done4;
    input = load<U32>(6427916u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6427848u, 0)) & 1u)) goto done5;
    input = load<U32>(6427840u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6427804u, 0)) & 1u)) goto done6;
    input = load<U32>(6427796u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7926
void owners7926(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6430556u, 0)) goto done2;
    input = load<U32>(6430552u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6430552u, 0, 4294967295u);
done2:;
    if (!load<U8>(6430548u, 0)) goto done3;
    input = load<U32>(6430540u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6430516u, 0)) & 1u)) goto done4;
    input = load<U32>(6430508u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6430440u, 0)) & 1u)) goto done5;
    input = load<U32>(6430432u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6430396u, 0)) & 1u)) goto done6;
    input = load<U32>(6430388u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7928
void owners7928(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6430996u, 0)) goto done2;
    input = load<U32>(6430992u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6430992u, 0, 4294967295u);
done2:;
    if (!load<U8>(6430988u, 0)) goto done3;
    input = load<U32>(6430980u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6430956u, 0)) & 1u)) goto done4;
    input = load<U32>(6430948u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6430880u, 0)) & 1u)) goto done5;
    input = load<U32>(6430872u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6430836u, 0)) & 1u)) goto done6;
    input = load<U32>(6430828u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7931
void owners7931(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6434888u, 0)) goto done2;
    input = load<U32>(6434884u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6434884u, 0, 4294967295u);
done2:;
    if (!load<U8>(6434880u, 0)) goto done3;
    input = load<U32>(6434872u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6434848u, 0)) & 1u)) goto done4;
    input = load<U32>(6434840u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6434772u, 0)) & 1u)) goto done5;
    input = load<U32>(6434764u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6434728u, 0)) & 1u)) goto done6;
    input = load<U32>(6434720u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7932
void owners7932(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6434456u, 0)) goto done2;
    input = load<U32>(6434452u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6434452u, 0, 4294967295u);
done2:;
    if (!load<U8>(6434448u, 0)) goto done3;
    input = load<U32>(6434440u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6434416u, 0)) & 1u)) goto done4;
    input = load<U32>(6434408u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6434340u, 0)) & 1u)) goto done5;
    input = load<U32>(6434332u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6434296u, 0)) & 1u)) goto done6;
    input = load<U32>(6434288u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7933
void owners7933(U32 input) {
    textview{5440320u}.release();
    textview{5440308u}.release();
    textview{5440296u}.release();
}

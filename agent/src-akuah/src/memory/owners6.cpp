#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"
#include "ui/inventorygrid.hpp"

// 原函式 2768
void owners2768(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6471196u, 0)) goto done2;
    input = load<U32>(6471192u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6471192u, 0, 4294967295u);
done2:;
    if (!load<U8>(6471188u, 0)) goto done3;
    input = load<U32>(6471180u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6471156u, 0)) & 1u)) goto done4;
    input = load<U32>(6471148u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6471080u, 0)) & 1u)) goto done5;
    input = load<U32>(6471072u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6471036u, 0)) & 1u)) goto done6;
    input = load<U32>(6471028u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2772
void owners2772(U32 input) {
    owners805((input + 60u));
    freeblock(input);
}

// 原函式 2777
void owners2777(U32 input) {
    U32 value1 = 0, value2 = 0;
    store<U32>(input, 0, 4543760u);
    if (!load<U8>(input, 488)) goto done2;
    if (!load<U8>(input, 484)) goto done3;
    value1 = load<U32>(input, 480);
    if (value1 == 4294967295u) goto done3;
    releasepathid(value1);
    store<U32>(input, 480, 4294967295u);
done3:;
    if (!load<U8>(input, 476)) goto done4;
    value1 = load<U32>(input, 468);
    if (!value1) goto done4;
    value2 = load<U32>(value1, 0);
    store<U32>(value1, 0, (value2 - 1u));
    if (value2 != 1u) goto done4;
    indirect371((value1 + 4u));
    freeblock(value1);
done4:;
    if (!(U32(load<U8>(input, 444)) & 1u)) goto done5;
    value1 = load<U32>(input, 436);
    if (!value1) goto done5;
    freeblock(value1);
done5:;
    if (!(U32(load<U8>(input, 368)) & 1u)) goto done6;
    value1 = load<U32>(input, 360);
    if (!value1) goto done6;
    freeblock(value1);
done6:;
    if (!(U32(load<U8>(input, 324)) & 1u)) goto done2;
    value1 = load<U32>(input, 316);
    if (!value1) goto done2;
    freeblock(value1);
done2:;
    freeblock(input);
}

// 原函式 2778
U32 owners2778(U32 input) {
    U32 value1 = 0, value2 = 0;
    store<U32>(input, 0, 4543760u);
    if (!load<U8>(input, 488)) goto done2;
    if (!load<U8>(input, 484)) goto done3;
    value1 = load<U32>(input, 480);
    if (value1 == 4294967295u) goto done3;
    releasepathid(value1);
    store<U32>(input, 480, 4294967295u);
done3:;
    if (!load<U8>(input, 476)) goto done4;
    value1 = load<U32>(input, 468);
    if (!value1) goto done4;
    value2 = load<U32>(value1, 0);
    store<U32>(value1, 0, (value2 - 1u));
    if (value2 != 1u) goto done4;
    indirect371((value1 + 4u));
    freeblock(value1);
done4:;
    if (!(U32(load<U8>(input, 444)) & 1u)) goto done5;
    value1 = load<U32>(input, 436);
    if (!value1) goto done5;
    freeblock(value1);
done5:;
    if (!(U32(load<U8>(input, 368)) & 1u)) goto done6;
    value1 = load<U32>(input, 360);
    if (!value1) goto done6;
    freeblock(value1);
done6:;
    if (!(U32(load<U8>(input, 324)) & 1u)) goto done2;
    value1 = load<U32>(input, 316);
    if (!value1) goto done2;
    freeblock(value1);
done2:;
    return input;
}

// 原函式 2784
void owners2784(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6472552u, 0)) goto done2;
    input = load<U32>(6472548u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6472548u, 0, 4294967295u);
done2:;
    if (!load<U8>(6472544u, 0)) goto done3;
    input = load<U32>(6472536u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6472512u, 0)) & 1u)) goto done4;
    input = load<U32>(6472504u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6472436u, 0)) & 1u)) goto done5;
    input = load<U32>(6472428u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6472392u, 0)) & 1u)) goto done6;
    input = load<U32>(6472384u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2785
void owners2785(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6472120u, 0)) goto done2;
    input = load<U32>(6472116u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6472116u, 0, 4294967295u);
done2:;
    if (!load<U8>(6472112u, 0)) goto done3;
    input = load<U32>(6472104u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6472080u, 0)) & 1u)) goto done4;
    input = load<U32>(6472072u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6472004u, 0)) & 1u)) goto done5;
    input = load<U32>(6471996u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6471960u, 0)) & 1u)) goto done6;
    input = load<U32>(6471952u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2788
void owners2788(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6384308u, 0)) goto done2;
    input = load<U32>(6384304u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6384304u, 0, 4294967295u);
done2:;
    if (!load<U8>(6384300u, 0)) goto done3;
    input = load<U32>(6384292u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6384268u, 0)) & 1u)) goto done4;
    input = load<U32>(6384260u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6384192u, 0)) & 1u)) goto done5;
    input = load<U32>(6384184u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6384148u, 0)) & 1u)) goto done6;
    input = load<U32>(6384140u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2789
void owners2789(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6383876u, 0)) goto done2;
    input = load<U32>(6383872u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6383872u, 0, 4294967295u);
done2:;
    if (!load<U8>(6383868u, 0)) goto done3;
    input = load<U32>(6383860u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6383836u, 0)) & 1u)) goto done4;
    input = load<U32>(6383828u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6383760u, 0)) & 1u)) goto done5;
    input = load<U32>(6383752u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6383716u, 0)) & 1u)) goto done6;
    input = load<U32>(6383708u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2790
void owners2790(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6383444u, 0)) goto done2;
    input = load<U32>(6383440u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6383440u, 0, 4294967295u);
done2:;
    if (!load<U8>(6383436u, 0)) goto done3;
    input = load<U32>(6383428u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6383404u, 0)) & 1u)) goto done4;
    input = load<U32>(6383396u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6383328u, 0)) & 1u)) goto done5;
    input = load<U32>(6383320u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6383284u, 0)) & 1u)) goto done6;
    input = load<U32>(6383276u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2791
void owners2791(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6383012u, 0)) goto done2;
    input = load<U32>(6383008u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6383008u, 0, 4294967295u);
done2:;
    if (!load<U8>(6383004u, 0)) goto done3;
    input = load<U32>(6382996u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6382972u, 0)) & 1u)) goto done4;
    input = load<U32>(6382964u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6382896u, 0)) & 1u)) goto done5;
    input = load<U32>(6382888u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6382852u, 0)) & 1u)) goto done6;
    input = load<U32>(6382844u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2793
void owners2793(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6382580u, 0)) goto done2;
    input = load<U32>(6382576u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6382576u, 0, 4294967295u);
done2:;
    if (!load<U8>(6382572u, 0)) goto done3;
    input = load<U32>(6382564u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6382540u, 0)) & 1u)) goto done4;
    input = load<U32>(6382532u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6382464u, 0)) & 1u)) goto done5;
    input = load<U32>(6382456u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6382420u, 0)) & 1u)) goto done6;
    input = load<U32>(6382412u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2794
void owners2794(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6382148u, 0)) goto done2;
    input = load<U32>(6382144u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6382144u, 0, 4294967295u);
done2:;
    if (!load<U8>(6382140u, 0)) goto done3;
    input = load<U32>(6382132u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6382108u, 0)) & 1u)) goto done4;
    input = load<U32>(6382100u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6382032u, 0)) & 1u)) goto done5;
    input = load<U32>(6382024u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6381988u, 0)) & 1u)) goto done6;
    input = load<U32>(6381980u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2799
void owners2799(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6263572u, 0)) goto done2;
    input = load<U32>(6263568u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6263568u, 0, 4294967295u);
done2:;
    if (!load<U8>(6263564u, 0)) goto done3;
    input = load<U32>(6263556u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6263532u, 0)) & 1u)) goto done4;
    input = load<U32>(6263524u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6263456u, 0)) & 1u)) goto done5;
    input = load<U32>(6263448u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6263412u, 0)) & 1u)) goto done6;
    input = load<U32>(6263404u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2803
void owners2803(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(4649476u, 0)) goto done2;
    input = load<U32>(4649472u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(4649472u, 0, 4294967295u);
done2:;
    if (!load<U8>(4649468u, 0)) goto done3;
    input = load<U32>(4649460u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(4649436u, 0)) & 1u)) goto done4;
    input = load<U32>(4649428u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(4649360u, 0)) & 1u)) goto done5;
    input = load<U32>(4649352u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(4649316u, 0)) & 1u)) goto done6;
    input = load<U32>(4649308u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2823
void owners2823(U32 input) {
    freeblock(indirect1655(input));
}

// 原函式 2832
void owners2832(U32 input) {
    freeblock(owners1656(input));
}

// 原函式 2855
void owners2855(U32 input) {
    freeblock(recordwriters1660(input));
}

// 原函式 2861
void owners2861(U32 input) {
    freeblock(recordwriters1667(input));
}

// 原函式 2867
void owners2867(U32 input) {
    freeblock(recordwriters1669(input));
}

// 原函式 2873
void owners2873(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5335960u, 0)) goto done2;
    input = load<U32>(5335956u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5335956u, 0, 4294967295u);
done2:;
    if (!load<U8>(5335952u, 0)) goto done3;
    input = load<U32>(5335944u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5335920u, 0)) & 1u)) goto done4;
    input = load<U32>(5335912u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5335844u, 0)) & 1u)) goto done5;
    input = load<U32>(5335836u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5335800u, 0)) & 1u)) goto done6;
    input = load<U32>(5335792u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
    if (!load<U8>(5335532u, 0)) goto done7;
    input = load<U32>(5335528u, 0);
    if (input == 4294967295u) goto done7;
    releasepathid(input);
    store<U32>(5335528u, 0, 4294967295u);
done7:;
    if (!load<U8>(5335524u, 0)) goto done8;
    input = load<U32>(5335516u, 0);
    if (!input) goto done8;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done8;
    indirect371((input + 4u));
    freeblock(input);
done8:;
    if (!(U32(load<U8>(5335492u, 0)) & 1u)) goto done9;
    input = load<U32>(5335484u, 0);
    if (!input) goto done9;
    freeblock(input);
done9:;
    if (!(U32(load<U8>(5335416u, 0)) & 1u)) goto done10;
    input = load<U32>(5335408u, 0);
    if (!input) goto done10;
    freeblock(input);
done10:;
    if (!(U32(load<U8>(5335372u, 0)) & 1u)) goto done11;
    input = load<U32>(5335364u, 0);
    if (!input) goto done11;
    freeblock(input);
done11:;
    if (!load<U8>(5335104u, 0)) goto done12;
    input = load<U32>(5335100u, 0);
    if (input == 4294967295u) goto done12;
    releasepathid(input);
    store<U32>(5335100u, 0, 4294967295u);
done12:;
    if (!load<U8>(5335096u, 0)) goto done13;
    input = load<U32>(5335088u, 0);
    if (!input) goto done13;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done13;
    indirect371((input + 4u));
    freeblock(input);
done13:;
    if (!(U32(load<U8>(5335064u, 0)) & 1u)) goto done14;
    input = load<U32>(5335056u, 0);
    if (!input) goto done14;
    freeblock(input);
done14:;
    if (!(U32(load<U8>(5334988u, 0)) & 1u)) goto done15;
    input = load<U32>(5334980u, 0);
    if (!input) goto done15;
    freeblock(input);
done15:;
    if (!(U32(load<U8>(5334944u, 0)) & 1u)) goto done16;
    input = load<U32>(5334936u, 0);
    if (!input) goto done16;
    freeblock(input);
done16:;
}

// 原函式 2884
void owners2884(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5334672u, 0)) goto done2;
    input = load<U32>(5334668u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5334668u, 0, 4294967295u);
done2:;
    if (!load<U8>(5334664u, 0)) goto done3;
    input = load<U32>(5334656u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5334632u, 0)) & 1u)) goto done4;
    input = load<U32>(5334624u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5334556u, 0)) & 1u)) goto done5;
    input = load<U32>(5334548u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5334512u, 0)) & 1u)) goto done6;
    input = load<U32>(5334504u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
    if (!load<U8>(5334244u, 0)) goto done7;
    input = load<U32>(5334240u, 0);
    if (input == 4294967295u) goto done7;
    releasepathid(input);
    store<U32>(5334240u, 0, 4294967295u);
done7:;
    if (!load<U8>(5334236u, 0)) goto done8;
    input = load<U32>(5334228u, 0);
    if (!input) goto done8;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done8;
    indirect371((input + 4u));
    freeblock(input);
done8:;
    if (!(U32(load<U8>(5334204u, 0)) & 1u)) goto done9;
    input = load<U32>(5334196u, 0);
    if (!input) goto done9;
    freeblock(input);
done9:;
    if (!(U32(load<U8>(5334128u, 0)) & 1u)) goto done10;
    input = load<U32>(5334120u, 0);
    if (!input) goto done10;
    freeblock(input);
done10:;
    if (!(U32(load<U8>(5334084u, 0)) & 1u)) goto done11;
    input = load<U32>(5334076u, 0);
    if (!input) goto done11;
    freeblock(input);
done11:;
}

// 原函式 2903
void owners2903(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5333812u, 0)) goto done2;
    input = load<U32>(5333808u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5333808u, 0, 4294967295u);
done2:;
    if (!load<U8>(5333804u, 0)) goto done3;
    input = load<U32>(5333796u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5333772u, 0)) & 1u)) goto done4;
    input = load<U32>(5333764u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5333696u, 0)) & 1u)) goto done5;
    input = load<U32>(5333688u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5333652u, 0)) & 1u)) goto done6;
    input = load<U32>(5333644u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2906
void owners2906(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5333380u, 0)) goto done2;
    input = load<U32>(5333376u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5333376u, 0, 4294967295u);
done2:;
    if (!load<U8>(5333372u, 0)) goto done3;
    input = load<U32>(5333364u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5333340u, 0)) & 1u)) goto done4;
    input = load<U32>(5333332u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5333264u, 0)) & 1u)) goto done5;
    input = load<U32>(5333256u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5333220u, 0)) & 1u)) goto done6;
    input = load<U32>(5333212u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2916
void owners2916(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5332948u, 0)) goto done2;
    input = load<U32>(5332944u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5332944u, 0, 4294967295u);
done2:;
    if (!load<U8>(5332940u, 0)) goto done3;
    input = load<U32>(5332932u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5332908u, 0)) & 1u)) goto done4;
    input = load<U32>(5332900u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5332832u, 0)) & 1u)) goto done5;
    input = load<U32>(5332824u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5332788u, 0)) & 1u)) goto done6;
    input = load<U32>(5332780u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2922
void owners2922(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5332516u, 0)) goto done2;
    input = load<U32>(5332512u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5332512u, 0, 4294967295u);
done2:;
    if (!load<U8>(5332508u, 0)) goto done3;
    input = load<U32>(5332500u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5332476u, 0)) & 1u)) goto done4;
    input = load<U32>(5332468u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5332400u, 0)) & 1u)) goto done5;
    input = load<U32>(5332392u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5332356u, 0)) & 1u)) goto done6;
    input = load<U32>(5332348u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2930
void owners2930(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5332084u, 0)) goto done2;
    input = load<U32>(5332080u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5332080u, 0, 4294967295u);
done2:;
    if (!load<U8>(5332076u, 0)) goto done3;
    input = load<U32>(5332068u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5332044u, 0)) & 1u)) goto done4;
    input = load<U32>(5332036u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5331968u, 0)) & 1u)) goto done5;
    input = load<U32>(5331960u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5331924u, 0)) & 1u)) goto done6;
    input = load<U32>(5331916u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2937
void owners2937(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5331652u, 0)) goto done2;
    input = load<U32>(5331648u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5331648u, 0, 4294967295u);
done2:;
    if (!load<U8>(5331644u, 0)) goto done3;
    input = load<U32>(5331636u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5331612u, 0)) & 1u)) goto done4;
    input = load<U32>(5331604u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5331536u, 0)) & 1u)) goto done5;
    input = load<U32>(5331528u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5331492u, 0)) & 1u)) goto done6;
    input = load<U32>(5331484u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2955
void owners2955(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5331220u, 0)) goto done2;
    input = load<U32>(5331216u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5331216u, 0, 4294967295u);
done2:;
    if (!load<U8>(5331212u, 0)) goto done3;
    input = load<U32>(5331204u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5331180u, 0)) & 1u)) goto done4;
    input = load<U32>(5331172u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5331104u, 0)) & 1u)) goto done5;
    input = load<U32>(5331096u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5331060u, 0)) & 1u)) goto done6;
    input = load<U32>(5331052u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2960
void owners2960(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5330788u, 0)) goto done2;
    input = load<U32>(5330784u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5330784u, 0, 4294967295u);
done2:;
    if (!load<U8>(5330780u, 0)) goto done3;
    input = load<U32>(5330772u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5330748u, 0)) & 1u)) goto done4;
    input = load<U32>(5330740u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5330672u, 0)) & 1u)) goto done5;
    input = load<U32>(5330664u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5330628u, 0)) & 1u)) goto done6;
    input = load<U32>(5330620u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2963
void owners2963(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5330356u, 0)) goto done2;
    input = load<U32>(5330352u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5330352u, 0, 4294967295u);
done2:;
    if (!load<U8>(5330348u, 0)) goto done3;
    input = load<U32>(5330340u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5330316u, 0)) & 1u)) goto done4;
    input = load<U32>(5330308u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5330240u, 0)) & 1u)) goto done5;
    input = load<U32>(5330232u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5330196u, 0)) & 1u)) goto done6;
    input = load<U32>(5330188u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2968
void owners2968(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5329924u, 0)) goto done2;
    input = load<U32>(5329920u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5329920u, 0, 4294967295u);
done2:;
    if (!load<U8>(5329916u, 0)) goto done3;
    input = load<U32>(5329908u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5329884u, 0)) & 1u)) goto done4;
    input = load<U32>(5329876u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5329808u, 0)) & 1u)) goto done5;
    input = load<U32>(5329800u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5329764u, 0)) & 1u)) goto done6;
    input = load<U32>(5329756u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2976
void owners2976(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5329492u, 0)) goto done2;
    input = load<U32>(5329488u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5329488u, 0, 4294967295u);
done2:;
    if (!load<U8>(5329484u, 0)) goto done3;
    input = load<U32>(5329476u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5329452u, 0)) & 1u)) goto done4;
    input = load<U32>(5329444u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5329376u, 0)) & 1u)) goto done5;
    input = load<U32>(5329368u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5329332u, 0)) & 1u)) goto done6;
    input = load<U32>(5329324u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2977
void owners2977(U32 input) {
    freeblock(indirect1329(input));
}

// 原函式 2983
void owners2983(U32 input) {
    freeblock(recordwriters1327(input));
}

// 原函式 3002
void owners3002(U32 input) {
    freeblock(indirect669(input));
}

// 原函式 3017
void owners3017(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, word0, word1, word4;
    U32 allocatedblock;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 12, arg2);
    store<U32>(frame, 8, arg2);
    arg2 = 4294967295u;
    value2 = load<U32>(6568932u, 0);
    if (value2 != 4294967295u) {
        freeblock(value2);
    }
    word0 = 6568932u;
    word4 = load<U32>(frame, 8);
    value2 = buffers736(0u, 0u, arg1, word4);
    value4 = U32(U32(value2 > 4u) ? value2 : 4u) + 1u;
    allocatedblock = allocblock(value4);
    if (allocatedblock) {
        word4 = load<U32>(frame, 12);
        word1 = buffers736(allocatedblock, value4, arg1, word4);
        word1 = allocatedblock;
        goto done3;
    }
    word1 = 4294967295u;
done3:;
    store<U32>(word0, 0, word1);
    store<U8>(6568870u, 0, (U32(load<U8>(6568870u, 0)) | 2u));
    clientmem::popframe(frame, 16);
}

// 原函式 3019
void owners3019(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6474352u, 0)) goto done2;
    input = load<U32>(6474348u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6474348u, 0, 4294967295u);
done2:;
    if (!load<U8>(6474344u, 0)) goto done3;
    input = load<U32>(6474336u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6474312u, 0)) & 1u)) goto done4;
    input = load<U32>(6474304u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6474236u, 0)) & 1u)) goto done5;
    input = load<U32>(6474228u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6474192u, 0)) & 1u)) goto done6;
    input = load<U32>(6474184u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 3027
void owners3027(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6473920u, 0)) goto done2;
    input = load<U32>(6473916u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6473916u, 0, 4294967295u);
done2:;
    if (!load<U8>(6473912u, 0)) goto done3;
    input = load<U32>(6473904u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6473880u, 0)) & 1u)) goto done4;
    input = load<U32>(6473872u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6473804u, 0)) & 1u)) goto done5;
    input = load<U32>(6473796u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6473760u, 0)) & 1u)) goto done6;
    input = load<U32>(6473752u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 3038
void owners3038(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6473488u, 0)) goto done2;
    input = load<U32>(6473484u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6473484u, 0, 4294967295u);
done2:;
    if (!load<U8>(6473480u, 0)) goto done3;
    input = load<U32>(6473472u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6473448u, 0)) & 1u)) goto done4;
    input = load<U32>(6473440u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6473372u, 0)) & 1u)) goto done5;
    input = load<U32>(6473364u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6473328u, 0)) & 1u)) goto done6;
    input = load<U32>(6473320u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 3065
void owners3065(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6473056u, 0)) goto done2;
    input = load<U32>(6473052u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6473052u, 0, 4294967295u);
done2:;
    if (!load<U8>(6473048u, 0)) goto done3;
    input = load<U32>(6473040u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6473016u, 0)) & 1u)) goto done4;
    input = load<U32>(6473008u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6472940u, 0)) & 1u)) goto done5;
    input = load<U32>(6472932u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6472896u, 0)) & 1u)) goto done6;
    input = load<U32>(6472888u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 3166
void owners3166(U32 input) {
    textview{5435504u}.release();
}

// 原函式 3262
U32 owners3262(U32 input) {
    return allocblock(input);
}

// 原函式 3373
void owners3373(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0;
    F32 value5 = 0, value6 = 0, value7 = 0, real2;
    F32 minimum;
    F32 minimum2;
    value2 = load<U32>(arg2, 0);
    if (value2 & 3u) {
        value3 = U32(load<U8>(arg2, 97));
        goto done4;
    }
    value3 = U32(load<U8>(arg2, 97));
    if (!((load<U32>(arg2, 4) - value2) > 3u)) {
    done4:;
        if (value3) goto done2;
        value3 = 1u;
        store<U8>(arg2, 97, 1u);
        value2 = load<U32>(arg2, 4);
        store<U32>(arg2, 0, value2);
        goto done2;
    }
    if (value3) goto done2;
    value5 = load<F32>(value2, 0);
    value2 = value2 + 4u;
    store<U32>(arg2, 0, value2);
    value3 = 0u;
done2:;
    if (!(value2 & 3u)) {
        if ((load<U32>(arg2, 4) - value2) > 3u) goto done7;
    }
    if (value3) {
        value4 = value2;
        goto done6;
    }
    value3 = 1u;
    store<U8>(arg2, 97, 1u);
    value4 = load<U32>(arg2, 4);
    store<U32>(arg2, 0, value4);
    goto done6;
done7:;
    if (value3) {
        value4 = value2;
        goto done6;
    }
    value6 = load<F32>(value2, 0);
    value4 = value2 + 4u;
    store<U32>(arg2, 0, value4);
    value3 = 0u;
done6:;
    if (!(value4 & 3u)) {
        if ((load<U32>(arg2, 4) - value4) > 3u) goto done12;
    }
    value2 = 0u;
    if (value3) goto done11;
    store<U8>(arg2, 97, 1u);
    store<U32>(arg2, 0, load<U32>(arg2, 4));
    goto done11;
done12:;
    value2 = 0u;
    if (value3) goto done11;
    value2 = load<U32>(value4, 0);
    store<U32>(arg2, 0, (value4 + 4u));
    value2 = value2 & 1u;
done11:;
    arg2 = 0u;
    value7 = (value5 - value5) * value6;
    if (value7 != value7) goto done14;
    if (!U32(value5 <= 0.0f)) goto done15;
    if (!U32(value6 >= 1.0f)) goto done15;
    if (!value2) goto done14;
done15:;
    minimum = __builtin_wasm_min_f32(value6, 1.0f);
    value6 = U32(minimum > 0.0f) ? minimum : 0.0f;
    real2 = value6;
    minimum2 = __builtin_wasm_min_f32(value5, 1.0f);
    value5 = U32(minimum2 > 0.0f) ? minimum2 : 0.0f;
    if (U32(real2 <= value5) ? value2 : 0u) goto done14;
    arg2 = newblock(20u);
    store<U32>(arg2, 16, value2);
    store<F32>(arg2, 12, value6);
    store<F32>(arg2, 8, value5);
    store<U32>(arg2, 0, 4560072u);
    store<U32>(arg2, 4, 1u);
done14:;
    store<U32>(arg1, 0, arg2);
}

// 原函式 3390
void owners3390(U32 input) {
    U32 value1 = 0;
    store<U32>(input, 0, 4559760u);
    value1 = load<U32>(input, 28);
    if (value1) {
        freeblock(value1);
    }
    value1 = load<U32>(input, 12);
    if (value1) {
        freeblock(value1);
    }
    freeblock(input);
}

// 原函式 3391
U32 owners3391(U32 input) {
    U32 value1 = 0;
    store<U32>(input, 0, 4559760u);
    value1 = load<U32>(input, 28);
    if (value1) {
        freeblock(value1);
    }
    value1 = load<U32>(input, 12);
    if (value1) {
        freeblock(value1);
    }
    return input;
}

// 原函式 3396
void owners3396(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2;
    F64 decimal1;
    F64 minimum;
    frame = clientmem::pushframe(160);
    word0 = load<U32>(5442228u, 0);
    if (word0 != load<U32>(arg1, 4)) goto done2;
    arg1 = load<U32>(arg2, 0);
    store<U8>(5442224u, 0, 0u);
    if (!arg1) goto done4;
    word0 = load<U32>(arg1, 4);
    arg2 = load<U8>(arg1, 11);
    value3 = S32(S8(arg2)) < 0;
    arg2 = value3 ? word0 : arg2;
    word0 = arg2;
    word1 = load<U32>(5440264u, 0);
    value5 = load<U8>(5440271u, 0);
    word2 = value5;
    value5 = S32((value5 << 24)) >> (24 & 31);
    if (word0 != U32(U32(S32(value5) < 0) ? word1 : word2)) goto done4;
    if (!arg2) goto done3;
    word0 = load<U32>(arg1, 0);
    word1 = load<U32>(5440260u, 0);
    word0 = !U32(comparebytes((value3 ? word0 : arg1), U32(U32(S32(value5) < 0) ? word1 : 5440260u), arg2));
    if (word0) goto done3;
done4:;
    decimal1 = (load<F64>(5442240u, 0) + 5.0) * 1.3;
    minimum = __builtin_wasm_min_f64(decimal1, 120.0);
    store<F64>(5442232u, 0, minimum);
    store<F64>(5442240u, 0, minimum);
    goto done2;
done3:;
    store<U32>(frame, 80, 4598368u);
    store<U32>(frame, 16, 4598348u);
    store<U32>(frame, 24, 4598308u);
    store<U32>(frame, 20, 0u);
    value5 = frame + 80u;
    arg2 = frame + 28u;
    buffers735(value5, arg2);
    store<U32>(frame, 80, 4598328u);
    store<U32>(frame, 16, 4598288u);
    store<U64>(frame, 152, 18446744069414584320ull);
    store<U32>(frame, 24, 4598308u);
    arg2 = recordwriters734(arg2);
    store<U32>(arg2, 0, 4597800u);
    store<U64>(frame, 68, 0ull);
    store<U64>(frame, 60, 0ull);
    store<U32>(frame, 76, 24u);
    value3 = frame + 24u;
    if (load<U8>(5442251u, 0)) {
        word0 = value3;
        word1 = load<U32>(arg1, 0);
        value3 = load<U8>(arg1, 11);
        value4 = S32(S8(value3)) < 0;
        word2 = load<U32>(arg1, 4);
        word0 = indirect412(word0, (value4 ? word1 : arg1), (value4 ? word2 : value3));
        word0 = indirect412(word0, 371156u, 11u);
        goto done5;
    }
    word0 = load<U32>(arg1, 16);
    value4 = load<U8>(arg1, 23);
    word1 = value4;
    value4 = S32((value4 << 24)) >> (24 & 31);
    value6 = U32(S32(value4) < 0) ? word0 : word1;
    if (value6) {
        word1 = load<U32>(arg1, 12);
        word0 = indirect412(value3, U32(U32(S32(value4) < 0) ? word1 : (arg1 + 12u)), value6);
        goto done5;
    }
    word0 = !textview{arg1, 24}.size();
    if (word0) goto done5;
    word0 = indirect412(value3, 402523u, 1u);
    word1 = load<U32>(arg1, 24);
    value3 = load<U8>(arg1, 35);
    value4 = S32(S8(value3)) < 0;
    word2 = load<U32>(arg1, 28);
    word0 = indirect412(word0, (value4 ? word1 : (arg1 + 24u)), (value4 ? word2 : value3));
    word0 = indirect412(word0, 402520u, 1u);
done5:;
    value3 = load<U8>(clientmem::worldactive, 0);
    word1 = load<U32>(arg1, 0);
    value4 = load<U8>(arg1, 11);
    value6 = S32(S8(value4)) < 0;
    word2 = load<U32>(arg1, 4);
    assigntextbytes((value3 ? 5442116u : 1780u), (value6 ? word1 : arg1), (value6 ? word2 : value4));
    textfromstreambuffer(frame, arg2);
    word0 = value3 ? 5442104u : 1768u;
    word1 = load<U32>(frame, 0);
    arg1 = load<U8>(frame, 11);
    value3 = S32(S8(arg1)) < 0;
    word2 = load<U32>(frame, 4);
    assigntextbytes(word0, (value3 ? word1 : frame), (value3 ? word2 : arg1));
    textview{frame}.release();
    store<U32>(frame, 80, 4598328u);
    store<U32>(frame, 16, 4598288u);
    store<U32>(frame, 24, 4598308u);
    store<U32>(arg2, 0, 4597800u);
    textview{frame, 60}.release();
    word0 = indirect669(arg2);
    actions685(value5);
done2:;
    clientmem::popframe(frame, 160);
}

// 原函式 3398
U32 owners3398(U32 input) {
    const U32 allocatedblock = newblock(8u);
    store<U32>(allocatedblock, 4, load<U32>(input, 4));
    store<U32>(allocatedblock, 0, 4557160u);
    return allocatedblock;
}

// 原函式 3409
void owners3409(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2;
    F64 decimal1;
    F64 minimum;
    frame = clientmem::pushframe(160);
    word0 = load<U32>(5442228u, 0);
    if (word0 != load<U32>(arg1, 4)) goto done2;
    arg1 = load<U32>(arg2, 0);
    store<U8>(5442224u, 0, 0u);
    if (!arg1) {
        decimal1 = (load<F64>(5442240u, 0) + 5.0) * 1.3;
        minimum = __builtin_wasm_min_f64(decimal1, 120.0);
        store<F64>(5442232u, 0, minimum);
        store<F64>(5442240u, 0, minimum);
        goto done2;
    }
    store<U32>(frame, 80, 4598368u);
    store<U32>(frame, 16, 4598348u);
    store<U32>(frame, 24, 4598308u);
    store<U32>(frame, 20, 0u);
    value6 = frame + 80u;
    arg2 = frame + 28u;
    buffers735(value6, arg2);
    store<U32>(frame, 80, 4598328u);
    store<U32>(frame, 16, 4598288u);
    store<U64>(frame, 152, 18446744069414584320ull);
    store<U32>(frame, 24, 4598308u);
    arg2 = recordwriters734(arg2);
    store<U32>(arg2, 0, 4597800u);
    store<U64>(frame, 68, 0ull);
    store<U64>(frame, 60, 0ull);
    store<U32>(frame, 76, 24u);
    value3 = frame + 24u;
    if (load<U8>(5442251u, 0)) {
        word0 = value3;
        word1 = load<U32>(arg1, 0);
        value3 = load<U8>(arg1, 11);
        value4 = S32(S8(value3)) < 0;
        word2 = load<U32>(arg1, 4);
        word0 = indirect412(word0, (value4 ? word1 : arg1), (value4 ? word2 : value3));
        word0 = indirect412(word0, 371156u, 11u);
        goto done4;
    }
    word0 = load<U32>(arg1, 16);
    value4 = load<U8>(arg1, 23);
    word1 = value4;
    value4 = S32((value4 << 24)) >> (24 & 31);
    value5 = U32(S32(value4) < 0) ? word0 : word1;
    if (value5) {
        word1 = load<U32>(arg1, 12);
        word0 = indirect412(value3, U32(U32(S32(value4) < 0) ? word1 : (arg1 + 12u)), value5);
        goto done4;
    }
    word0 = !textview{arg1, 24}.size();
    if (word0) goto done4;
    word0 = indirect412(value3, 402523u, 1u);
    word1 = load<U32>(arg1, 24);
    value3 = load<U8>(arg1, 35);
    value4 = S32(S8(value3)) < 0;
    word2 = load<U32>(arg1, 28);
    word0 = indirect412(word0, (value4 ? word1 : (arg1 + 24u)), (value4 ? word2 : value3));
    word0 = indirect412(word0, 402520u, 1u);
done4:;
    value3 = load<U8>(clientmem::worldactive, 0);
    word1 = load<U32>(arg1, 0);
    value4 = load<U8>(arg1, 11);
    value5 = S32(S8(value4)) < 0;
    word2 = load<U32>(arg1, 4);
    assigntextbytes((value3 ? 5442116u : 1780u), (value5 ? word1 : arg1), (value5 ? word2 : value4));
    textfromstreambuffer(frame, arg2);
    word0 = value3 ? 5442104u : 1768u;
    word1 = load<U32>(frame, 0);
    arg1 = load<U8>(frame, 11);
    value3 = S32(S8(arg1)) < 0;
    word2 = load<U32>(frame, 4);
    assigntextbytes(word0, (value3 ? word1 : frame), (value3 ? word2 : arg1));
    textview{frame}.release();
    store<U32>(frame, 80, 4598328u);
    store<U32>(frame, 16, 4598288u);
    store<U32>(frame, 24, 4598308u);
    store<U32>(arg2, 0, 4597800u);
    textview{frame, 60}.release();
    word0 = indirect669(arg2);
    actions685(value6);
done2:;
    clientmem::popframe(frame, 160);
}

// 原函式 3411
U32 owners3411(U32 input) {
    const U32 allocatedblock = newblock(8u);
    store<U32>(allocatedblock, 4, load<U32>(input, 4));
    store<U32>(allocatedblock, 0, 4557196u);
    return allocatedblock;
}

// 原函式 3426
U32 owners3426(U32 input) {
    const U32 allocatedblock = newblock(8u);
    store<U32>(allocatedblock, 4, load<U32>(input, 4));
    store<U32>(allocatedblock, 0, 4557908u);
    return allocatedblock;
}

// 原函式 3429
U32 owners3429(U32 input) {
    const U32 allocatedblock = newblock(8u);
    store<U32>(allocatedblock, 4, load<U32>(input, 4));
    store<U32>(allocatedblock, 0, 4557944u);
    return allocatedblock;
}

// 原函式 3432
U32 owners3432(U32 input) {
    const U32 allocatedblock = newblock(8u);
    store<U32>(allocatedblock, 4, load<U32>(input, 4));
    store<U32>(allocatedblock, 0, 4557980u);
    return allocatedblock;
}

// 原函式 3437
U32 owners3437(U32 input) {
    const U32 allocatedblock = newblock(48u);
    store<U32>(allocatedblock, 0, 4557836u);
    indirect1931((allocatedblock + 8u), (input + 8u));
    return allocatedblock;
}

// 原函式 3471
void owners3471(U32 input) {
    textview{6553284u}.release();
}

// 原函式 3472
void owners3472(U32 input) {
    textview{6489432u}.release();
}

// 原函式 3473
void owners3473(U32 input) {
    textview{6489380u}.release();
    textview{6489332u}.release();
    textview{6489284u}.release();
    textview{6489236u}.release();
    textview{6489188u}.release();
    textview{6489140u}.release();
    textview{6489092u}.release();
    textview{6489044u}.release();
    textview{6488996u}.release();
    textview{6488948u}.release();
}

// 原函式 3475
void owners3475(U32 input) {
    textview{6488884u}.release();
    textview{6488836u}.release();
    textview{6488788u}.release();
    textview{6488740u}.release();
    textview{6488692u}.release();
    textview{6488644u}.release();
    textview{6488596u}.release();
    textview{6488548u}.release();
    textview{6488500u}.release();
    textview{6488452u}.release();
}

// 原函式 3479
void owners3479(U32 input) {
    U32 value1 = 0, value2 = 0, word0;
    store<U32>(input, 0, 4559264u);
    textview{input, 192}.release();
    value1 = load<U32>(input, 112);
    value2 = load<U32>(input, 104);
    if (value2) {
        value2 = value1 + (value2 * 48u);
        do {
            textview{value1, 20}.release();
            value1 = value1 + 48u;
            word0 = value1;
        } while (word0 != value2);
        value1 = load<U32>(input, 112);
    }
    store<U32>(input, 104, 0u);
    freeblock(value1);
    textview{input, 88}.release();
    textview{input, 48}.release();
    freeblock(input);
}

// 原函式 3481
U32 owners3481(U32 input) {
    U32 value1 = 0, value2 = 0, word0;
    store<U32>(input, 0, 4559264u);
    textview{input, 192}.release();
    value1 = load<U32>(input, 112);
    value2 = load<U32>(input, 104);
    if (value2) {
        value2 = value1 + (value2 * 48u);
        do {
            textview{value1, 20}.release();
            value1 = value1 + 48u;
            word0 = value1;
        } while (word0 != value2);
        value1 = load<U32>(input, 112);
    }
    store<U32>(input, 104, 0u);
    freeblock(value1);
    textview{input, 88}.release();
    textview{input, 48}.release();
    return input;
}

// 原函式 3483
void owners3483(U32 input) {
    textview{6304024u}.release();
}

// 原函式 3484
void owners3484(U32 input) {
    U32 word0;
    textview{5485080u}.release();
    word0 = owners370(5484416u);
    textview{5484360u}.release();
    word0 = owners370(5483696u);
    textview{5483644u}.release();
    word0 = owners370(5482976u);
}

// 原函式 3485
void owners3485(U32 input) {
    textview{5482856u}.release();
}

// 原函式 3487
void owners3487(U32 input) {
    U32 value1 = 0, word0;
    input = load<U32>(5482828u, 0);
    value1 = load<U32>(5482820u, 0);
    if (value1) {
        value1 = input + (value1 << 2);
        do {
            input = owners1937(input) + 4u;
            word0 = input;
        } while (word0 != value1);
        input = load<U32>(5482828u, 0);
    }
    store<U32>(5482820u, 0, 0u);
    freeblock(input);
}

// 原函式 3488
void owners3488(U32 input) {
    textview{5482804u}.release();
}

// 原函式 3489
void owners3489(U32 input) {
    textview{5482788u}.release();
}

// 原函式 3490
void owners3490(U32 input) {
    U32 word0;
    word0 = owners370(5482152u);
    textview{5482020u}.release();
    textview{5481972u}.release();
    textview{5481924u}.release();
    textview{5481684u}.release();
    textview{5481636u}.release();
}

// 原函式 3492
void owners3492(U32 input) {
    textview{4655444u}.release();
    textview{4655396u}.release();
    textview{4655348u}.release();
    textview{4655300u}.release();
}

// 原函式 3493
void owners3493(U32 input) {
    U32 word0;
    input = 4655264u;
    do {
        if (S32(U32(load<S8>((input - 17u), 0u))) < 0) {
            freeblock((load<U32>((input - 28u), 0u)));
        }
        input = input - 48u;
        word0 = input;
    } while (word0 != 4650464u);
}

// 原函式 3497
void owners3497(U32 input) {
    textview{4650348u}.release();
}

// 原函式 3498
void owners3498(U32 input) {
    textview{4650296u}.release();
}

// 原函式 3499
void owners3499(U32 input) {
    textview{4650244u}.release();
}

// 原函式 3524
void owners3524(U32 input) {
    U32 value1 = 0, word0;
    word0 = browserhooks398(6476204u);
    if (!load<U8>(6476196u, 0)) goto done2;
    input = load<U32>(6476192u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6476192u, 0, 4294967295u);
done2:;
    if (!load<U8>(6476188u, 0)) goto done3;
    input = load<U32>(6476180u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6476156u, 0)) & 1u)) goto done4;
    input = load<U32>(6476148u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6476080u, 0)) & 1u)) goto done5;
    input = load<U32>(6476072u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6476036u, 0)) & 1u)) goto done6;
    input = load<U32>(6476028u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 3525
void owners3525(U32 input) {
    U32 value1 = 0, word0;
    word0 = browserhooks398(6475736u);
    if (!load<U8>(6475728u, 0)) goto done2;
    input = load<U32>(6475724u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6475724u, 0, 4294967295u);
done2:;
    if (!load<U8>(6475720u, 0)) goto done3;
    input = load<U32>(6475712u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6475688u, 0)) & 1u)) goto done4;
    input = load<U32>(6475680u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6475612u, 0)) & 1u)) goto done5;
    input = load<U32>(6475604u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6475568u, 0)) & 1u)) goto done6;
    input = load<U32>(6475560u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 3534
void owners3534(U32 input) {
    U32 word0;
    store<U32>(input, 3352, 4552876u);
    store<U32>(input, 0, 4552852u);
    word0 = owners370((input + 3392u));
    owners873((input + 16u));
    freeblock(input);
}

// 原函式 3540
void owners3540(U32 input) {
    U32 word0;
    store<U32>(input, 0, 4552876u);
    word0 = owners370((input + 40u));
    freeblock(input);
}

// 原函式 3544
U32 owners3544(U32 input) {
    const U32 allocatedblock = newblock(8u);
    store<U32>(allocatedblock, 4, load<U32>(input, 4));
    store<U32>(allocatedblock, 0, 4552816u);
    return allocatedblock;
}

// 原函式 3545
void owners3545(U32 arg1, U32 arg2, U32 arg3) {
    U64 value3 = 0, value4 = 0, value5 = 0, value6 = 0, wide0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, word0;
    value8 = stackptr + 4294967232u;
    stackptr = value8;
    value10 = load<U32>(arg2, 0);
    word0 = load<U32>(value10, 100);
    value3 = load<U64>(word0, 0);
    arg2 = U32(value3);
    value7 = U32((value3 >> (32ull & 63)));
    if (!(value7 == 3u)) goto branch5;
    value11 = load<U32>(value10, 104);
    if (!(!comparebytes(arg2, 394504u, 3u))) goto branch6;
    if (!(load<U8>(arg3, 8))) goto branch7;
    value13 = load<U32>(arg3, 4);
    if (!value13) goto branch8;
    value14 = load<U32>(arg3, 0);
    if (!(U32(load<U8>(value14, 0)) == 35u)) goto branch9;
    value3 = (U64((value14 + 1u))) | ((U64((value13 - 1u))) << (32ull & 63));
    value12 = U32(value3);
    value9 = U32((value3 >> (32ull & 63)));
    if (value9 < 4u) {
        arg3 = value12;
        arg2 = value9;
        value7 = arg2;
        word0 = value7;
        goto done10;
    }
    value7 = value9 - 4u;
    if (value7 & 4u) {
        arg3 = value12;
        value10 = value9;
        word0 = value10;
        goto done12;
    }
    arg3 = value12 + 4u;
    value10 = value7;
    arg2 = load<U32>(value12, 0) * 1540483477u;
    word0 = (((arg2 >> 24) ^ arg2) * 1540483477u) ^ (value9 * 1540483477u);
done12:;
    arg2 = word0;
    if (value7 < 4u) goto done10;
    value7 = value10;
    do {
        value10 = load<U32>(arg3, 4) * 1540483477u;
        word0 = ((value10 >> 24) ^ value10) * 1540483477u;
        value10 = load<U32>(arg3, 0) * 1540483477u;
        arg2 = word0 ^ (((((value10 >> 24) ^ value10) * 1540483477u) ^ (arg2 * 1540483477u)) * 1540483477u);
        arg3 = arg3 + 8u;
        value7 = value7 - 8u;
        word0 = value7;
    } while (word0 > 3u);
done10:;
    switch ((value7 - 1u)) {
        case 0: goto done16;
        case 1: goto done17;
        case 2: goto done18;
        default: goto done15;
    }
done18:;
    arg2 = (U32(load<U8>(arg3, 2)) << 16) ^ arg2;
done17:;
    arg2 = (U32(load<U8>(arg3, 1)) << 8) ^ arg2;
done16:;
    arg2 = (arg2 ^ U32(load<U8>(arg3, 0))) * 1540483477u;
done15:;
    arg2 = ((arg2 >> 13) ^ arg2) * 1540483477u;
    value3 = (U64(((arg2 >> 15) ^ arg2))) * 3432918353ull;
    value3 = (value3 >> (32ull & 63)) ^ value3;
    value5 = (value3 & 127ull) * 72340172838076673ull;
    value7 = U32(value3) >> 7;
    value15 = load<U32>(value11, 16);
    arg2 = load<U32>(value11, 24);
    value16 = load<U32>(value11, 12);
    arg3 = 0u;
    if (!value9) {
    repeat19:;
        value9 = arg2 & value7;
        value4 = load<U64>((value16 + value9), 0u);
        value3 = value4 ^ value5;
        value3 = ((value3 ^ 18446744073709551615ull) & (value3 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value3)) {
            do {
                value7 = ((U32(U64(__builtin_ctzg(value3, 64))) >> 3) + value9) & arg2;
                value10 = value15 + (value7 * 12u);
                if (load<U64>(value10, 0) < 4294967296ull) goto done3;
                value3 = (value3 - 1ull) & value3;
                wide0 = value3;
            } while (!U32(!wide0));
        }
        word0 = ((value4 & ((value4 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
        if (word0) goto done2;
        arg3 = arg3 + 8u;
        value7 = arg3 + value9;
        goto repeat19;
    branch9:;
        store<U32>(value8, 20, value14);
        store<U32>(value8, 16, value13);
        browserhooks436(377084u, (value8 + 16u));
        __builtin_trap();
    branch8:;
        browserhooks436(393043u, 0u);
        __builtin_trap();
    branch7:;
        browserhooks436(393076u, 0u);
        __builtin_trap();
    branch6:;
        store<U32>(value8, 36, arg2);
        store<U32>(value8, 32, 3u);
        browserhooks436(377046u, (value8 + 32u));
        __builtin_trap();
    branch5:;
        store<U32>(value8, 52, arg2);
        store<U32>(value8, 48, value7);
        browserhooks436(377046u, (value8 + 48u));
        __builtin_trap();
    }
repeat22:;
    value17 = arg2 & value7;
    value4 = load<U64>((value16 + value17), 0u);
    value3 = value4 ^ value5;
    value3 = ((value3 ^ 18446744073709551615ull) & (value3 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value3)) {
        do {
            value7 = ((U32(U64(__builtin_ctzg(value3, 64))) >> 3) + value17) & arg2;
            value10 = value15 + (value7 * 12u);
            value6 = load<U64>(value10, 0);
            if (value9 == (U32((value6 >> (32ull & 63))))) {
                if (!comparebytes(U32(value6), value12, value9)) goto done3;
            }
            value3 = (value3 - 1ull) & value3;
            wide0 = value3;
        } while (wide0 != 0ull);
    }
    word0 = ((value4 & ((value4 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done2;
    arg3 = arg3 + 8u;
    value7 = arg3 + value17;
    goto repeat22;
done3:;
    if (arg2 == value7) goto done2;
    arg2 = load<U32>(value11, 40);
    word0 = arg2;
    value7 = load<U32>(value11, 36);
    value9 = value7 + 1u;
    if (word0 >= value9) {
        arg2 = load<U32>(value11, 44);
        goto done26;
    }
    arg2 = arg2 ? (arg2 << 1) : 16u;
    do {
        arg3 = arg2;
        arg2 = arg3 << 1;
    } while (arg3 < value9);
    value12 = load<U32>(value11, 44);
    arg2 = allocblock((arg3 << 2));
    value13 = copymemory(arg2, value12, (value7 << 2));
    freeblock(value12);
    store<U32>(value11, 44, value13);
    store<U32>(value11, 40, arg3);
done26:;
    store<U32>((arg2 + (value7 << 2)), 0u, load<U32>(value10, 8));
    store<U32>(value11, 36, value9);
    store<U8>(arg1, 48, 1u);
    store<U8>(arg1, 44, 1u);
    clientmem::popframe(value8, 64);
    return;
done2:;
    store<U32>(value8, 4, value14);
    store<U32>(value8, 0, value13);
    browserhooks436(376962u, value8);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3546
void owners3546(U32 input) {
    U32 word0;
    textview{5989028u}.release();
    word0 = owners370(5988352u);
    textview{5988172u}.release();
    word0 = owners370(5987496u);
    textview{5987316u}.release();
    word0 = owners370(5986640u);
    textview{5986460u}.release();
    word0 = owners370(5985784u);
}

// 原函式 3548
void owners3548(U32 input) {
    textview{5985692u}.release();
}

// 原函式 3550
void owners3550(U32 input) {
    textview{5985640u}.release();
}

// 原函式 3551
void owners3551(U32 input) {
    textview{5985588u}.release();
}

// 原函式 3552
void owners3552(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5985560u, 0)) goto done2;
    input = load<U32>(5985556u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5985556u, 0, 4294967295u);
done2:;
    if (!load<U8>(5985552u, 0)) goto done3;
    input = load<U32>(5985544u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5985520u, 0)) & 1u)) goto done4;
    input = load<U32>(5985512u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5985444u, 0)) & 1u)) goto done5;
    input = load<U32>(5985436u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5985400u, 0)) & 1u)) goto done6;
    input = load<U32>(5985392u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
    if (!load<U8>(5985132u, 0)) goto done7;
    input = load<U32>(5985128u, 0);
    if (input == 4294967295u) goto done7;
    releasepathid(input);
    store<U32>(5985128u, 0, 4294967295u);
done7:;
    if (!load<U8>(5985124u, 0)) goto done8;
    input = load<U32>(5985116u, 0);
    if (!input) goto done8;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done8;
    indirect371((input + 4u));
    freeblock(input);
done8:;
    if (!(U32(load<U8>(5985092u, 0)) & 1u)) goto done9;
    input = load<U32>(5985084u, 0);
    if (!input) goto done9;
    freeblock(input);
done9:;
    if (!(U32(load<U8>(5985016u, 0)) & 1u)) goto done10;
    input = load<U32>(5985008u, 0);
    if (!input) goto done10;
    freeblock(input);
done10:;
    if (!(U32(load<U8>(5984972u, 0)) & 1u)) goto done11;
    input = load<U32>(5984964u, 0);
    if (!input) goto done11;
    freeblock(input);
done11:;
}

// 原函式 3554
void owners3554(U32 input) {
    textview{5984036u}.release();
}

// 原函式 3556
void owners3556(U32 input) {
    textview{5219080u}.release();
}

// 原函式 3558
void owners3558(U32 input) {
    textview{5218392u}.release();
}

// 原函式 3560
void owners3560(U32 input) {
    textview{5217700u}.release();
}

// 原函式 3561
void owners3561(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5213056u, 0)) goto done2;
    input = load<U32>(5213052u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5213052u, 0, 4294967295u);
done2:;
    if (!load<U8>(5213048u, 0)) goto done3;
    input = load<U32>(5213040u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5213016u, 0)) & 1u)) goto done4;
    input = load<U32>(5213008u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5212940u, 0)) & 1u)) goto done5;
    input = load<U32>(5212932u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5212896u, 0)) & 1u)) goto done6;
    input = load<U32>(5212888u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 3562
void owners3562(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5212624u, 0)) goto done2;
    input = load<U32>(5212620u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5212620u, 0, 4294967295u);
done2:;
    if (!load<U8>(5212616u, 0)) goto done3;
    input = load<U32>(5212608u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5212584u, 0)) & 1u)) goto done4;
    input = load<U32>(5212576u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5212508u, 0)) & 1u)) goto done5;
    input = load<U32>(5212500u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5212464u, 0)) & 1u)) goto done6;
    input = load<U32>(5212456u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 3564
void owners3564(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5211552u, 0)) goto done2;
    input = load<U32>(5211548u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5211548u, 0, 4294967295u);
done2:;
    if (!load<U8>(5211544u, 0)) goto done3;
    input = load<U32>(5211536u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5211512u, 0)) & 1u)) goto done4;
    input = load<U32>(5211504u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5211436u, 0)) & 1u)) goto done5;
    input = load<U32>(5211428u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5211392u, 0)) & 1u)) goto done6;
    input = load<U32>(5211384u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 3566
void owners3566(U32 input) {
    textview{5210728u}.release();
}

// 原函式 3567
void owners3567(U32 input) {
    textview{5210676u}.release();
}

// 原函式 3568
void owners3568(U32 input) {
    textview{5210596u}.release();
}

// 原函式 3569
void owners3569(U32 input) {
    textview{5210544u}.release();
}

// 原函式 3572
void owners3572(U32 input) {
    textview{5209212u}.release();
}

// 原函式 3573
void owners3573(U32 input) {
    textview{5209160u}.release();
}

// 原函式 3574
void owners3574(U32 arg1, U32 arg2) {
    store<U32>(arg2, 20, 0u);
    freeblock(load<U32>(arg2, 28));
}

// 原函式 3575
void owners3575(U32 input) {
    U32 value1 = 0, word0;
    input = load<U32>(5209132u, 0);
    value1 = load<U32>(5209124u, 0);
    if (value1) {
        value1 = input + (value1 * 76u);
        do {
            textview{input, 48}.release();
            input = input + 76u;
            word0 = input;
        } while (word0 != value1);
        input = load<U32>(5209132u, 0);
    }
    store<U32>(5209124u, 0, 0u);
    freeblock(input);
}

// 原函式 3576
void owners3576(U32 input) {
    textview{5209092u}.release();
}

// 原函式 3577
void owners3577(U32 input) {
    textview{5209040u}.release();
}

// 原函式 3579
void owners3579(U32 arg1, U32 arg2) {
    U32 value2 = 0;
    if (!load<U8>(arg2, 912)) goto done2;
    arg1 = load<U32>(arg2, 908);
    if (arg1 == 4294967295u) goto done2;
    releasepathid(arg1);
    store<U32>(arg2, 908, 4294967295u);
done2:;
    if (!load<U8>(arg2, 904)) goto done3;
    arg1 = load<U32>(arg2, 896);
    if (!arg1) goto done3;
    value2 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, (value2 - 1u));
    if (value2 != 1u) goto done3;
    indirect371((arg1 + 4u));
    freeblock(arg1);
done3:;
    if (!(U32(load<U8>(arg2, 872)) & 1u)) goto done4;
    arg1 = load<U32>(arg2, 864);
    if (!arg1) goto done4;
    freeblock(arg1);
done4:;
    if (!(U32(load<U8>(arg2, 796)) & 1u)) goto done5;
    arg1 = load<U32>(arg2, 788);
    if (!arg1) goto done5;
    freeblock(arg1);
done5:;
    if (!(U32(load<U8>(arg2, 752)) & 1u)) goto done6;
    arg1 = load<U32>(arg2, 744);
    if (!arg1) goto done6;
    freeblock(arg1);
done6:;
    if (!load<U8>(arg2, 484)) goto done7;
    arg1 = load<U32>(arg2, 480);
    if (arg1 == 4294967295u) goto done7;
    releasepathid(arg1);
    store<U32>(arg2, 480, 4294967295u);
done7:;
    if (!load<U8>(arg2, 476)) goto done8;
    arg1 = load<U32>(arg2, 468);
    if (!arg1) goto done8;
    value2 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, (value2 - 1u));
    if (value2 != 1u) goto done8;
    indirect371((arg1 + 4u));
    freeblock(arg1);
done8:;
    if (!(U32(load<U8>(arg2, 444)) & 1u)) goto done9;
    arg1 = load<U32>(arg2, 436);
    if (!arg1) goto done9;
    freeblock(arg1);
done9:;
    if (!(U32(load<U8>(arg2, 368)) & 1u)) goto done10;
    arg1 = load<U32>(arg2, 360);
    if (!arg1) goto done10;
    freeblock(arg1);
done10:;
    if (!(U32(load<U8>(arg2, 324)) & 1u)) goto done11;
    arg1 = load<U32>(arg2, 316);
    if (!arg1) goto done11;
    freeblock(arg1);
done11:;
}

// 原函式 3582
void owners3582(U32 input) {
    textview{5190516u}.release();
    textview{5190468u}.release();
    textview{5190420u}.release();
    textview{5190372u}.release();
    textview{5190324u}.release();
    textview{5190276u}.release();
    textview{5190228u}.release();
    textview{5190180u}.release();
    textview{5190132u}.release();
    textview{5190084u}.release();
    textview{5190036u}.release();
    textview{5189988u}.release();
    textview{5189940u}.release();
    textview{5189892u}.release();
    textview{5189844u}.release();
    textview{5189796u}.release();
    textview{5189748u}.release();
    textview{5189700u}.release();
    textview{5189652u}.release();
    textview{5189604u}.release();
}

// 原函式 3583
void owners3583(U32 input) {
    textview{5189540u}.release();
    textview{5189492u}.release();
    textview{5189444u}.release();
    textview{5189396u}.release();
    textview{5189348u}.release();
    textview{5189300u}.release();
    textview{5189252u}.release();
    textview{5189204u}.release();
    textview{5189156u}.release();
    textview{5189108u}.release();
}

// 原函式 3584
void owners3584(U32 input) {
    U32 word0;
    store<U32>(5474656u, 0, 4428312u);
    word0 = owners370(5476096u);
    word0 = owners370(5475440u);
    word0 = owners370(5474656u);
    store<U32>(5474556u, 0, 0u);
    freeblock(load<U32>(5474564u, 0));
    if (load<U8>(5474552u, 0)) {
        store<U32>(5474540u, 0, 0u);
        freeblock(load<U32>(5474548u, 0));
    }
    if (load<U32>(5474504u, 0)) {
        owners622(load<U32>(5474496u, 0));
    }
    store<U32>(5474500u, 0, 4432184u);
    store<U32>(5474496u, 0, 4432184u);
    store<U32>(5474504u, 0, 0u);
    textview{5474452u}.release();
}

// 原函式 3586
void owners3586(U32 input) {
    textview{5474328u}.release();
}

// 原函式 3589
void owners3589(U32 input) {
    textview{5473640u}.release();
}

// 原函式 3591
void owners3591(U32 input) {
    textview{5473568u}.release();
}

// 原函式 3593
void owners3593(U32 input) {
    textview{5472880u}.release();
}

// 原函式 3595
void owners3595(U32 input) {
    textview{5472192u}.release();
}

// 原函式 3597
void owners3597(U32 input) {
    textview{5471504u}.release();
}

// 原函式 3598
void owners3598(U32 input) {
    textview{5471452u}.release();
}

// 原函式 3601
void owners3601(U32 input) {
    U32 value1 = 0, word0;
    value1 = load<U8>(5777160u, 0);
    if (value1) {
        input = 5777168u;
        value1 = (value1 * 440u) + 5777168u;
        do {
            textview{input, 164}.release();
            textview{input, 116}.release();
            textview{input, 68}.release();
            input = input + 440u;
            word0 = input;
        } while (word0 != value1);
    }
    store<U8>(5777160u, 0, 0u);
}

// 原函式 3603
void owners3603(U32 input) {
    textview{5221588u}.release();
}

// 原函式 3608
void owners3608(U32 input) {
    U32 value1 = 0, word0;
    word0 = browserhooks398(5452452u);
    if (!load<U8>(5452444u, 0)) goto done2;
    input = load<U32>(5452440u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5452440u, 0, 4294967295u);
done2:;
    if (!load<U8>(5452436u, 0)) goto done3;
    input = load<U32>(5452428u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5452404u, 0)) & 1u)) goto done4;
    input = load<U32>(5452396u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5452328u, 0)) & 1u)) goto done5;
    input = load<U32>(5452320u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5452284u, 0)) & 1u)) goto done6;
    input = load<U32>(5452276u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 3613
void owners3613(U32 input) {
    store<U32>(input, 0, 4554032u);
    indirect947((input + 8u));
    freeblock(input);
}

// 原函式 3617
void owners3617(U32 input) {
    textview{6486420u}.release();
}

// 原函式 3620
void owners3620(U32 input) {
    store<U32>(input, 0, 4554060u);
    indirect946((input + 8u));
    freeblock(input);
}

// 原函式 3628
void owners3628(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, word0, word2, word4;
    U32 word5;
    value2 = stackptr + 4294967232u;
    stackptr = value2;
    store<U8>(value2, 40, 0u);
    store<U8>(value2, 52, 0u);
    store<U32>(value2, 16, 0u);
    store<U64>(value2, 32, 0ull);
    store<U64>(value2, 44, 0ull);
    store<U32>(value2, 60, 0u);
    store<U8>(value2, 56, 0u);
    store<U64>(value2, 8, 0ull);
    value5 = load<U32>(arg1, 24);
    value3 = load<U32>(arg2, 8);
    value4 = load<U32>(arg2, 12);
    store<U8>(value2, 28, 0u);
    store<U32>(value2, 24, value4);
    store<U32>(value2, 20, value4);
    value4 = value2 + 8u;
    assignrecordarray(value4, (value5 + 1u), (value2 + 20u));
    store<U8>(value2, 40, 0u);
    store<U32>(value2, 36, value3);
    store<U8>(value2, 52, U32(load<U8>(value2, 28)));
    store<U32>(value2, 32, value3);
    store<U32>(value2, 60, value3);
    store<U8>(value2, 56, 1u);
    store<U64>(value2, 44, load<U64>(value2, 20));
    value3 = load<U32>(arg2, 8);
    word2 = load<U32>(arg2, 12);
    word4 = (load<U32>(arg2, 44) & 4031u) | 64u;
    word5 = value3 == load<U32>(arg2, 4);
    word5 = word5 & U32(U32(load<U8>(arg2, 48)) != 0u);
    word0 = browserhooks1441((arg1 + 8u), value3, word2, value4, word4, word5);
    if (word0 != U32(load<U8>(arg1, 52))) {
        store<U32>(arg2, 0, 4294966302u);
        store<U32>(arg2, 40, load<U32>(arg1, 4));
        word0 = load<U32>(value2, 12);
        value4 = load<U32>(value2, 8);
        value6 = word0 - value4;
        value5 = sdiv<S32>(value6, 12u);
        if (value5 < 2u) goto done4;
        value3 = 1u;
        value7 = value5 - 1u;
        value9 = value7 & 1u;
        value5 = load<U32>(arg2, 16);
        value8 = load<U32>(arg1, 48);
        if (value6 != 24u) {
            value10 = value7 & 4294967294u;
            value6 = 0u;
            do {
                arg2 = value5 + ((value3 + value8) * 12u);
                value7 = arg2 - 12u;
                arg1 = value4 + (value3 * 12u);
                store<U32>(value7, 0, load<U32>(arg1, 0));
                store<U32>(value7, 4, load<U32>(arg1, 4));
                store<U8>(value7, 8, U32(load<U8>(arg1, 8)));
                store<U32>(arg2, 0, load<U32>(arg1, 12));
                store<U32>(arg2, 4, load<U32>(arg1, 16));
                store<U8>(arg2, 8, U32(load<U8>(arg1, 20)));
                value3 = value3 + 2u;
                value6 = value6 + 2u;
                word0 = value6;
            } while (word0 != value10);
        }
        if (!value9) goto done3;
        arg1 = (((value3 + value8) * 12u) + value5) - 12u;
        arg2 = value4 + (value3 * 12u);
        store<U32>(arg1, 0, load<U32>(arg2, 0));
        store<U32>(arg1, 4, load<U32>(arg2, 4));
        store<U8>(arg1, 8, U32(load<U8>(arg2, 8)));
        goto done3;
    }
    store<U32>(arg2, 40, 0u);
    store<U32>(arg2, 0, 4294966303u);
    value4 = load<U32>(value2, 8);
done4:;
    if (value4) {
    done3:;
        freeblock(value4);
    }
    clientmem::popframe(value2, 64);
}

// 原函式 3640
void owners3640(U32 input) {
    freeblock(indirect1983(input));
}

// 原函式 3665
void owners3665(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word1, word2;
    U32 word3;
    U64 value6 = 0, value7 = 0;
    frame = clientmem::pushframe(480);
    arg2 = load<U32>(arg2, 0);
    value4 = load<U32>(arg2, 12);
    word0 = load<U32>(value4, 8);
    arg3 = word0 + (load<U32>(arg3, 0) * 924u);
    if (!(!load<U8>(arg3, 920))) goto branch3;
    word0 = load<U32>(arg2, 16);
    value6 = load<U64>(word0, 0);
    word1 = load<U32>(arg2, 20);
    value7 = load<U64>(word1, 0);
    store<U64>(frame, 16, value7);
    store<U64>(frame, 472, value7);
    if ((buffers875(value4, arg3, value6, (frame + 16u)))) goto done4;
    word0 = load<U32>(arg2, 16);
    value6 = load<U64>(word0, 0);
    value4 = U32(value6);
    value5 = U32((value6 >> (32ull & 63)));
    switch ((value5 - 6u)) {
        case 0: goto done5;
        case 1: goto done6;
        default: goto done2;
    }
done6:;
    if (comparebytes(value4, 363617u, 7u)) goto done2;
    word1 = load<U32>(arg2, 20);
    word1 = load<U32>(word1, 0);
    store<F32>(arg3, 56, F32(values460(word1)));
    goto done4;
done5:;
    if (comparebytes(value4, 372465u, 6u)) goto done2;
    arg2 = load<U32>(arg2, 20);
    value4 = load<U32>(arg2, 4);
    store<U32>(frame, 32, 0u);
    store<U64>(frame, 24, 0ull);
    value5 = frame + 24u;
    reservetext(value5, (value4 + 2u));
    value4 = frame + 40u;
    word1 = appendcstring(value5, 416170u);
    word2 = load<U32>(arg2, 0);
    word3 = load<U32>(arg2, 4);
    word1 = appendtextbytes(word1, word2, word3);
    arg2 = appendcstring(word1, 413886u);
    word1 = load<U32>(arg2, 0);
    word3 = S32(load<S8>(arg2, 11)) < 0;
    indirect410(value4, (word3 ? word1 : arg2));
    word0 = owners516((arg3 + 60u), value4);
    if (!load<U8>(frame, 464)) goto done7;
    arg3 = load<U32>(frame, 460);
    if (arg3 == 4294967295u) goto done7;
    releasepathid(arg3);
    store<U32>(frame, 460, 4294967295u);
done7:;
    if (!load<U8>(frame, 456)) goto done8;
    arg3 = load<U32>(frame, 448);
    if (!arg3) goto done8;
    value4 = load<U32>(arg3, 0);
    store<U32>(arg3, 0, (value4 - 1u));
    if (value4 != 1u) goto done8;
    indirect371((arg3 + 4u));
    freeblock(arg3);
done8:;
    if (!(U32(load<U8>(frame, 424)) & 1u)) goto done9;
    arg3 = load<U32>(frame, 416);
    if (!arg3) goto done9;
    freeblock(arg3);
done9:;
    if (!(U32(load<U8>(frame, 348)) & 1u)) goto done10;
    arg3 = load<U32>(frame, 340);
    if (!arg3) goto done10;
    freeblock(arg3);
done10:;
    if (!(U32(load<U8>(frame, 304)) & 1u)) goto done11;
    arg3 = load<U32>(frame, 296);
    if (!arg3) goto done11;
    freeblock(arg3);
done11:;
    textview{arg2}.release();
done4:;
    store<U8>(arg1, 48, 0u);
    store<U8>(arg1, 0, 0u);
    clientmem::popframe(frame, 480);
    return;
branch3:;
    browserhooks413();
    __builtin_trap();
done2:;
    word0 = load<U32>(arg2, 20);
    value6 = load<U64>(word0, 0);
    store<U32>(frame, 4, value4);
    store<U32>(frame, 0, value5);
    store<U64>(frame, 8, U64(__builtin_rotateleft64(value6, 32ull)));
    browserhooks436(376458u, frame);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3667
void owners3667(U32 input) {
    store<U32>(input, 0, 4429608u);
    owners1032((input + 8u));
    freeblock(input);
}

// 原函式 3669
void owners3669(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5326328u, 0)) goto done2;
    input = load<U32>(5326324u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5326324u, 0, 4294967295u);
done2:;
    if (!load<U8>(5326320u, 0)) goto done3;
    input = load<U32>(5326312u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5326288u, 0)) & 1u)) goto done4;
    input = load<U32>(5326280u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5326212u, 0)) & 1u)) goto done5;
    input = load<U32>(5326204u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5326168u, 0)) & 1u)) goto done6;
    input = load<U32>(5326160u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 3670
void owners3670(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5325896u, 0)) goto done2;
    input = load<U32>(5325892u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5325892u, 0, 4294967295u);
done2:;
    if (!load<U8>(5325888u, 0)) goto done3;
    input = load<U32>(5325880u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5325856u, 0)) & 1u)) goto done4;
    input = load<U32>(5325848u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5325780u, 0)) & 1u)) goto done5;
    input = load<U32>(5325772u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5325736u, 0)) & 1u)) goto done6;
    input = load<U32>(5325728u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 3673
void owners3673(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word1, word2;
    U32 word3;
    U64 value6 = 0, value7 = 0;
    frame = clientmem::pushframe(480);
    arg2 = load<U32>(arg2, 0);
    value4 = load<U32>(arg2, 24);
    word0 = load<U32>(value4, 8);
    arg3 = word0 + (load<U32>(arg3, 0) * 924u);
    if (!(!load<U8>(arg3, 920))) goto branch3;
    word0 = load<U32>(arg2, 28);
    value6 = load<U64>(word0, 0);
    word1 = load<U32>(arg2, 32);
    value7 = load<U64>(word1, 0);
    store<U64>(frame, 16, value7);
    store<U64>(frame, 472, value7);
    if ((buffers875(value4, arg3, value6, (frame + 16u)))) goto done4;
    word0 = load<U32>(arg2, 28);
    value6 = load<U64>(word0, 0);
    value4 = U32(value6);
    value5 = U32((value6 >> (32ull & 63)));
    switch ((value5 - 6u)) {
        case 0: goto done5;
        case 1: goto done6;
        default: goto done2;
    }
done6:;
    if (comparebytes(value4, 363617u, 7u)) goto done2;
    word1 = load<U32>(arg2, 32);
    word1 = load<U32>(word1, 0);
    store<F32>(arg3, 56, F32(values460(word1)));
    goto done4;
done5:;
    if (comparebytes(value4, 372465u, 6u)) goto done2;
    arg2 = load<U32>(arg2, 32);
    value4 = load<U32>(arg2, 4);
    store<U32>(frame, 32, 0u);
    store<U64>(frame, 24, 0ull);
    value5 = frame + 24u;
    reservetext(value5, (value4 + 1u));
    value4 = frame + 40u;
    word1 = appendcstring(value5, 416170u);
    word2 = load<U32>(arg2, 0);
    word3 = load<U32>(arg2, 4);
    arg2 = appendtextbytes(word1, word2, word3);
    word1 = load<U32>(arg2, 0);
    word3 = S32(load<S8>(arg2, 11)) < 0;
    indirect410(value4, (word3 ? word1 : arg2));
    word0 = owners516((arg3 + 60u), value4);
    if (!load<U8>(frame, 464)) goto done7;
    arg3 = load<U32>(frame, 460);
    if (arg3 == 4294967295u) goto done7;
    releasepathid(arg3);
    store<U32>(frame, 460, 4294967295u);
done7:;
    if (!load<U8>(frame, 456)) goto done8;
    arg3 = load<U32>(frame, 448);
    if (!arg3) goto done8;
    value4 = load<U32>(arg3, 0);
    store<U32>(arg3, 0, (value4 - 1u));
    if (value4 != 1u) goto done8;
    indirect371((arg3 + 4u));
    freeblock(arg3);
done8:;
    if (!(U32(load<U8>(frame, 424)) & 1u)) goto done9;
    arg3 = load<U32>(frame, 416);
    if (!arg3) goto done9;
    freeblock(arg3);
done9:;
    if (!(U32(load<U8>(frame, 348)) & 1u)) goto done10;
    arg3 = load<U32>(frame, 340);
    if (!arg3) goto done10;
    freeblock(arg3);
done10:;
    if (!(U32(load<U8>(frame, 304)) & 1u)) goto done11;
    arg3 = load<U32>(frame, 296);
    if (!arg3) goto done11;
    freeblock(arg3);
done11:;
    textview{arg2}.release();
done4:;
    store<U8>(arg1, 48, 0u);
    store<U8>(arg1, 0, 0u);
    clientmem::popframe(frame, 480);
    return;
branch3:;
    browserhooks413();
    __builtin_trap();
done2:;
    word0 = load<U32>(arg2, 32);
    value6 = load<U64>(word0, 0);
    store<U32>(frame, 4, value4);
    store<U32>(frame, 0, value5);
    store<U64>(frame, 8, U64(__builtin_rotateleft64(value6, 32ull)));
    browserhooks436(376458u, frame);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3676
void owners3676(U32 input) {
    U32 word0;
    store<U32>(input, 0, 4519720u);
    if (S32(load<S8>(input, 1279)) < 0) {
        freeblock((load<U32>((input + 1268u), 0u)));
    }
    if (S32(load<S8>(input, 1147)) < 0) {
        freeblock((load<U32>((input + 1136u), 0u)));
    }
    textview{input, 732}.release();
    word0 = owners370((input + 80u));
    textview{input, 40}.release();
    freeblock(input);
}

// 原函式 3677
U32 owners3677(U32 input) {
    U32 word0;
    store<U32>(input, 0, 4519720u);
    if (S32(load<S8>(input, 1279)) < 0) {
        freeblock((load<U32>((input + 1268u), 0u)));
    }
    if (S32(load<S8>(input, 1147)) < 0) {
        freeblock((load<U32>((input + 1136u), 0u)));
    }
    textview{input, 732}.release();
    word0 = owners370((input + 80u));
    textview{input, 40}.release();
    return input;
}

// 原函式 3678
void owners3678(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5636004u, 0)) goto done2;
    input = load<U32>(5636000u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5636000u, 0, 4294967295u);
done2:;
    if (!load<U8>(5635996u, 0)) goto done3;
    input = load<U32>(5635988u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5635964u, 0)) & 1u)) goto done4;
    input = load<U32>(5635956u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5635888u, 0)) & 1u)) goto done5;
    input = load<U32>(5635880u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5635844u, 0)) & 1u)) goto done6;
    input = load<U32>(5635836u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 3679
void owners3679(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5635572u, 0)) goto done2;
    input = load<U32>(5635568u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5635568u, 0, 4294967295u);
done2:;
    if (!load<U8>(5635564u, 0)) goto done3;
    input = load<U32>(5635556u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5635532u, 0)) & 1u)) goto done4;
    input = load<U32>(5635524u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5635456u, 0)) & 1u)) goto done5;
    input = load<U32>(5635448u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5635412u, 0)) & 1u)) goto done6;
    input = load<U32>(5635404u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 3680
void owners3680(U32 input) {
    U32 word0;
    store<U32>(5648816u, 0, 4519720u);
    textview{5650084u}.release();
    textview{5649952u}.release();
    textview{5649548u}.release();
    word0 = owners370(5648896u);
    textview{5648856u}.release();
}

// 原函式 3681
void owners3681(U32 input) {
    U32 value1 = 0, word0;
    store<U8>(5648612u, 0, 0u);
    value1 = load<U8>(5636024u, 0);
    if (value1) {
        input = 5636032u;
        value1 = (value1 * 744u) + 5636032u;
        do {
            textview{input, 712}.release();
            word0 = owners370((input + 40u));
            input = input + 744u;
            word0 = input;
        } while (word0 != value1);
    }
    store<U8>(5636024u, 0, 0u);
}

// 原函式 3683
void owners3683(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(4663820u, 0)) goto done2;
    input = load<U32>(4663816u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(4663816u, 0, 4294967295u);
done2:;
    if (!load<U8>(4663812u, 0)) goto done3;
    input = load<U32>(4663804u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(4663780u, 0)) & 1u)) goto done4;
    input = load<U32>(4663772u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(4663704u, 0)) & 1u)) goto done5;
    input = load<U32>(4663696u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(4663660u, 0)) & 1u)) goto done6;
    input = load<U32>(4663652u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 3685
void owners3685(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(4663388u, 0)) goto done2;
    input = load<U32>(4663384u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(4663384u, 0, 4294967295u);
done2:;
    if (!load<U8>(4663380u, 0)) goto done3;
    input = load<U32>(4663372u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(4663348u, 0)) & 1u)) goto done4;
    input = load<U32>(4663340u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(4663272u, 0)) & 1u)) goto done5;
    input = load<U32>(4663264u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(4663228u, 0)) & 1u)) goto done6;
    input = load<U32>(4663220u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 3687
void owners3687(U32 input) {
    U32 value1 = 0, value2 = 0, word0;
    store<U32>(input, 8, 443532u);
    value1 = input + 664u;
    store<U32>(value1, 0, 4428312u);
    word0 = owners370((input + 2104u));
    word0 = owners370((input + 1448u));
    word0 = owners370(value1);
    value1 = load<U32>(input, 660);
    value2 = load<U32>(input, 652);
    if (value2) {
        value2 = value1 + (value2 * 52u);
        do {
            textview{value1, 20}.release();
            value1 = value1 + 52u;
            word0 = value1;
        } while (word0 != value2);
        value1 = load<U32>(input, 660);
    }
    store<U32>(input, 652, 0u);
    freeblock(value1);
    word0 = owners370((input + 8u));
    freeblock(input);
}

// 原函式 3688
U32 owners3688(U32 input) {
    U32 value1 = 0, value2 = 0, word0;
    store<U32>(input, 8, 443532u);
    value1 = input + 664u;
    store<U32>(value1, 0, 4428312u);
    word0 = owners370((input + 2104u));
    word0 = owners370((input + 1448u));
    word0 = owners370(value1);
    value1 = load<U32>(input, 660);
    value2 = load<U32>(input, 652);
    if (value2) {
        value2 = value1 + (value2 * 52u);
        do {
            textview{value1, 20}.release();
            value1 = value1 + 52u;
            word0 = value1;
        } while (word0 != value2);
        value1 = load<U32>(input, 660);
    }
    store<U32>(input, 652, 0u);
    freeblock(value1);
    word0 = owners370((input + 8u));
    return input;
}

// 原函式 3689
void owners3689(U32 input) {
    U32 value1 = 0, value2 = 0, word0;
    store<U32>(input, 656, 4428312u);
    store<U32>(input, 0, 443532u);
    word0 = owners370((input + 2096u));
    word0 = owners370((input + 1440u));
    word0 = owners370((input + 656u));
    value1 = load<U32>(input, 652);
    value2 = load<U32>(input, 644);
    if (value2) {
        value2 = value1 + (value2 * 52u);
        do {
            textview{value1, 20}.release();
            value1 = value1 + 52u;
            word0 = value1;
        } while (word0 != value2);
        value1 = load<U32>(input, 652);
    }
    store<U32>(input, 644, 0u);
    freeblock(value1);
    freeblock(owners370(input));
}

// 原函式 3694
void owners3694(U32 input) {
    U32 value1 = 0, word0;
    store<U32>(input, 0, 4552672u);
    value1 = input + 4696u;
    store<U32>(value1, 0, 4428312u);
    word0 = owners370((input + 6136u));
    word0 = owners370((input + 5480u));
    word0 = owners370(value1);
    owners663((input + 32u));
    freeblock(input);
}

// 原函式 3700
void owners3700(U32 input) {
    store<U32>(input, 0, 4552700u);
    owners718((input + 24u));
    freeblock(input);
}

// 原函式 3706
void owners3706(U32 input) {
    U32 value1 = 0, word0;
    store<U32>(input, 0, 4552728u);
    value1 = input + 8368u;
    store<U32>(value1, 0, 4428312u);
    word0 = owners370((input + 9808u));
    word0 = owners370((input + 9152u));
    word0 = owners370(value1);
    owners662((input + 32u));
    freeblock(input);
}

// 原函式 3712
void owners3712(U32 input) {
    U32 value1 = 0, word0;
    store<U32>(input, 0, 4552756u);
    value1 = input + 3856u;
    store<U32>(value1, 0, 4428312u);
    word0 = owners370((input + 5296u));
    word0 = owners370((input + 4640u));
    word0 = owners370(value1);
    owners724((input + 24u));
    freeblock(input);
}

// 原函式 3716
void owners3716(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5452912u, 0)) goto done2;
    input = load<U32>(5452908u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5452908u, 0, 4294967295u);
done2:;
    if (!load<U8>(5452904u, 0)) goto done3;
    input = load<U32>(5452896u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5452872u, 0)) & 1u)) goto done4;
    input = load<U32>(5452864u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5452796u, 0)) & 1u)) goto done5;
    input = load<U32>(5452788u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5452752u, 0)) & 1u)) goto done6;
    input = load<U32>(5452744u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 3717
void owners3717(U32 input) {
    U32 value1 = 0, word0;
    word0 = browserhooks398(6486236u);
    if (!load<U8>(6486228u, 0)) goto done2;
    input = load<U32>(6486224u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6486224u, 0, 4294967295u);
done2:;
    if (!load<U8>(6486220u, 0)) goto done3;
    input = load<U32>(6486212u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6486188u, 0)) & 1u)) goto done4;
    input = load<U32>(6486180u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6486112u, 0)) & 1u)) goto done5;
    input = load<U32>(6486104u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6486068u, 0)) & 1u)) goto done6;
    input = load<U32>(6486060u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 3718
void owners3718(U32 input) {
    textview{6486360u}.release();
}

// 原函式 3720
void owners3720(U32 input) {
    textview{6486300u}.release();
}

// 原函式 3721
void owners3721(U32 input) {
    textview{6485772u}.release();
}

// 原函式 3736
void owners3736(U32 input) {
    textview{6489544u}.release();
}

// 原函式 3737
void owners3737(U32 input) {
    textview{6489492u}.release();
}

// 原函式 3742
void owners3742(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 allocatedblock;
    U32 allocatedblock2;
    U32 worldbase2;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, word0;
    U32 worldactive3;
    U32 worldactive2;
    F32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    F32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    F32 value25 = 0, value26 = 0, value27 = 0, value28 = 0, value29 = 0, value30 = 0;
    F32 value31 = 0, value32 = 0, value33 = 0, value34 = 0, value35 = 0, value36 = 0;
    F32 value37 = 0, real0, real1, real2, real3;
    F64 value38 = 0;
    frame = clientmem::pushframe(720);
    recordwriters2100((frame + 264u), (arg1 + 8u), arg2);
    value31 = load<F32>((arg1 + 2384u), 0u);
    value4 = load<U32>(arg2, 24);
    store<U64>(frame, 24, load<U64>(value4, 16));
    store<U64>(frame, 16, load<U64>(value4, 8));
    store<U64>(frame, 8, load<U64>(value4, 0));
    value17 = load<F32>((arg1 + 2428u), 0u);
    value14 = load<F32>(arg2, 28);
    real0 = value14;
    value5 = load<U32>((arg1 + 2380u), 0u);
    switch ((value5 - 1u)) {
        case 0: goto done5;
        case 1: goto done4;
        default: goto done6;
    }
done6:;
    value15 = load<F32>(arg1, 2424);
    real1 = 0.0f;
    goto done3;
done5:;
    value15 = load<F32>(arg1, 2424);
    real1 = (value31 * 0.5f) - (value15 * 0.5f);
    goto done3;
done4:;
    value15 = load<F32>(arg1, 2424);
    real1 = value31 - value15;
done3:;
    value29 = real1;
    value22 = real1 + load<F32>(arg2, 44);
    real1 = value22;
    value19 = load<F32>(arg1, 2408);
    real3 = value19;
    if (real0 > (real1 + (U32(value15 < value19) ? value15 : real3))) goto done2;
    value20 = load<F32>(arg2, 36);
    value30 = value14 + value20;
    if (value30 < value22) goto done2;
    value16 = load<F32>(arg2, 32);
    real0 = value16;
    value18 = load<F32>(arg2, 48) + 0.0f;
    real1 = value18;
    value21 = load<F32>((arg1 + 2412u), 0u);
    real3 = value21;
    if (real0 > (real1 + (U32(value17 < value21) ? value17 : real3))) goto done2;
    value23 = load<F32>(arg2, 40);
    if ((value16 + value23) < value18) goto done2;
    value17 = 0.0f;
    value27 = load<F32>((arg1 + 2416u), 0u);
    value33 = load<F32>((arg1 + 2420u), 0u);
    value38 = load<F64>(arg2, 16);
    value5 = load<U32>(arg2, 60);
    value25 = load<F32>(value4, 20);
    value34 = value25 * 0.0f;
    value15 = load<F32>(value4, 4);
    value24 = load<F32>(value4, 12);
    value26 = value34 + ((value15 * 0.0f) + value24);
    store<F32>(value4, 12, value26);
    value32 = load<F32>(value4, 16);
    value35 = value32 * 0.0f;
    value13 = load<F32>(value4, 0);
    value36 = load<F32>(value4, 8);
    value28 = value35 + ((value13 * 0.0f) + value36);
    store<F32>(value4, 8, value28);
    value37 = value24 * 0.0f;
    value25 = value25 + ((value15 * value29) + value37);
    store<F32>(value4, 20, value25);
    real1 = value32;
    value32 = value36 * 0.0f;
    value24 = real1 + ((value13 * value29) + value32);
    store<F32>(value4, 16, value24);
    value15 = value34 + (value15 + value37);
    store<F32>(value4, 4, value15);
    value13 = value35 + (value13 + value32);
    store<F32>(value4, 0, value13);
    store<U64>(frame, 112, load<U64>(value4, 16));
    store<U64>(frame, 104, load<U64>(value4, 8));
    store<U64>(frame, 96, load<U64>(value4, 0));
    store<U8>(value4, 48, 1u);
    value34 = value26 * 0.0f;
    store<F32>(value4, 20, (value25 + ((value15 * 20.0f) + value34)));
    value32 = value28 * 0.0f;
    store<F32>(value4, 16, (value24 + ((value13 * 20.0f) + value32)));
    value25 = value25 * 0.0f;
    store<F32>(value4, 12, (value25 + ((value15 * 0.0f) + value26)));
    value26 = value24 * 0.0f;
    store<F32>(value4, 8, (value26 + ((value13 * 0.0f) + value28)));
    store<F32>(value4, 4, (value25 + (value15 + value34)));
    store<F32>(value4, 0, (value26 + (value13 + value32)));
    store<U32>(frame, 92, value5);
    store<F32>(frame, 72, value23);
    store<F32>(frame, 68, value20);
    store<F32>(frame, 64, value16);
    store<F32>(frame, 60, value14);
    store<U32>(frame, 56, value4);
    store<F64>(frame, 48, value38);
    value15 = __builtin_wasm_max_f32(value21, 0.0f);
    store<F32>(frame, 88, value15);
    value13 = __builtin_wasm_max_f32((value19 + -40.0f), 0.0f);
    store<F32>(frame, 84, value13);
    store<F32>(frame, 44, __builtin_wasm_max_f32(value33, 0.0f));
    store<F32>(frame, 40, (__builtin_wasm_max_f32((value27 + -40.0f), 0.0f)));
    store<F32>(frame, 36, value15);
    store<F32>(frame, 32, value13);
    store<F32>(frame, 80, value18);
    value19 = value22 + 20.0f;
    store<F32>(frame, 76, value19);
    recordwriters2099((frame + 264u), (arg1 + 16u), (frame + 32u));
    value22 = load<F32>((arg1 + 1064u), 0u);
    value6 = load<U32>((arg1 + 1060u), 0u);
    switch ((value6 - 1u)) {
        case 0: goto done9;
        case 1: goto done8;
        default: goto done10;
    }
done10:;
    value15 = load<F32>(arg1, 1104);
    goto done7;
done9:;
    value15 = load<F32>(arg1, 1104);
    value17 = (value22 * 0.5f) - (value15 * 0.5f);
    goto done7;
done8:;
    value15 = load<F32>(arg1, 1104);
    value17 = value22 - value15;
done7:;
    value13 = load<F32>((arg1 + 1108u), 0u);
    value21 = value17 + value19;
    real0 = value21;
    value19 = load<F32>(arg1, 1088);
    real2 = value19;
    if ((real0 + (U32(value15 < value19) ? value15 : real2)) < value14) {
        value3 = value4;
        goto done11;
    }
    if (value21 > value30) {
        value3 = value4;
        goto done11;
    }
    value3 = value4;
    value15 = load<F32>((arg1 + 1092u), 0u);
    real3 = value15;
    if (value16 > (value18 + (U32(value13 < value15) ? value13 : real3))) goto done11;
    value26 = load<F32>((arg1 + 1096u), 0u);
    value24 = load<F32>((arg1 + 1100u), 0u);
    store<U8>(value4, 48, 1u);
    value13 = 0.0f;
    value30 = load<F32>(value4, 20);
    value28 = load<F32>(value4, 4);
    value27 = load<F32>(value4, 12);
    value33 = value27 * 0.0f;
    store<F32>(value4, 20, (value30 + ((value28 * value17) + value33)));
    value34 = load<F32>(value4, 16);
    value25 = load<F32>(value4, 0);
    value32 = load<F32>(value4, 8);
    value35 = value32 * 0.0f;
    store<F32>(value4, 16, (value34 + ((value25 * value17) + value35)));
    value30 = value30 * 0.0f;
    store<F32>(value4, 12, (value30 + (value27 + (value28 * 0.0f))));
    value27 = value34 * 0.0f;
    store<F32>(value4, 8, (value27 + (value32 + (value25 * 0.0f))));
    store<F32>(value4, 4, (value30 + (value28 + value33)));
    store<F32>(value4, 0, (value27 + (value25 + value35)));
    value28 = load<F32>(5380532u, 0);
    store<U32>(frame, 144, load<U32>(frame, 56));
    store<U64>(frame, 136, load<U64>(frame, 48));
    store<U32>(frame, 180, value5);
    store<F32>(frame, 168, value18);
    store<F32>(frame, 164, value21);
    store<F32>(frame, 160, value23);
    store<F32>(frame, 156, value20);
    store<F32>(frame, 152, value16);
    store<F32>(frame, 148, value14);
    store<F32>(frame, 176, value15);
    store<F32>(frame, 132, value24);
    store<F32>(frame, 124, value15);
    value15 = value28 + -20.0f;
    value14 = U32(value15 > value19) ? value19 : value15;
    store<F32>(frame, 172, value14);
    store<F32>(frame, 128, (U32(value15 > value26) ? value26 : value15));
    store<F32>(frame, 120, value14);
    value7 = arg1 + 24u;
    recordwriters2098((frame + 264u), value7, (frame + 120u));
    value16 = load<F32>(arg1, 972);
    value14 = 0.0f;
    switch ((load<U32>(arg1, 968) - 1u)) {
        case 0: goto done16;
        case 1: goto done15;
        default: goto done14;
    }
done16:;
    value14 = (value16 * 0.5f) - (load<F32>(arg1, 996) * 0.5f);
    goto done14;
done15:;
    value14 = value16 - load<F32>(arg1, 996);
done14:;
    value18 = load<F32>(arg1, 976);
    switch ((load<U32>(arg1, 964) - 1u)) {
        case 0: goto done19;
        case 1: goto done18;
        default: goto done17;
    }
done19:;
    value13 = (value18 * 0.5f) - (load<F32>(arg1, 1000) * 0.5f);
    goto done17;
done18:;
    value13 = value18 - load<F32>(arg1, 1000);
done17:;
    value5 = load<U32>(frame, 144);
    value3 = value5;
    store<U64>(frame, 192, load<U64>(value3, 8));
    store<U64>(frame, 200, load<U64>(value5, 16));
    store<U64>(frame, 184, load<U64>(value5, 0));
    store<U8>(value5, 48, 1u);
    value15 = 0.0f;
    value21 = load<F32>(value5, 16);
    value26 = value21 * 0.0f;
    value19 = load<F32>(value5, 0);
    value20 = load<F32>(value3, 8);
    store<F32>(value3, 8, (value26 + ((value19 * 0.0f) + value20)));
    store<F32>(value5, 16, (value21 + ((value19 * value14) + (value13 * value20))));
    value28 = load<F32>(value5, 20);
    value25 = value28 * 0.0f;
    value21 = load<F32>(value5, 4);
    value23 = load<F32>(value5, 12);
    store<F32>(value5, 12, (value25 + ((value21 * 0.0f) + value23)));
    store<F32>(value5, 20, (value28 + ((value21 * value14) + (value13 * value23))));
    store<F32>(value5, 0, (value26 + (value19 + (value20 * 0.0f))));
    store<F32>(value5, 4, (value25 + (value21 + (value23 * 0.0f))));
    store<U64>(frame, 312, load<U64>(frame, 168));
    store<U64>(frame, 304, load<U64>(frame, 160));
    store<U64>(frame, 320, load<U64>(frame, 176));
    store<U64>(frame, 296, load<U64>(frame, 152));
    store<U64>(frame, 288, load<U64>(frame, 144));
    store<U64>(frame, 280, load<U64>(frame, 136));
    store<U64>(frame, 272, load<U64>(frame, 128));
    value20 = value13 + load<F32>(frame, 312);
    store<F32>(frame, 312, value20);
    store<U64>(frame, 264, load<U64>(frame, 120));
    value21 = value14 + load<F32>(frame, 308);
    store<F32>(frame, 308, value21);
    recordwriters2097((frame + 696u), value7, (frame + 264u));
    value19 = load<F32>(arg1, 128);
    value3 = load<U32>(frame, 288);
    store<U64>(frame, 224, load<U64>(value3, 16));
    store<U64>(frame, 216, load<U64>(value3, 8));
    store<U64>(frame, 208, load<U64>(value3, 0));
    value6 = load<U32>(arg1, 124);
    switch ((value6 - 1u)) {
        case 0: goto done22;
        case 1: goto done21;
        default: goto done23;
    }
done23:;
    value13 = load<F32>(arg1, 168);
    goto done20;
done22:;
    value13 = load<F32>(arg1, 168);
    value15 = (value19 * 0.5f) - (value13 * 0.5f);
    goto done20;
done21:;
    value13 = load<F32>(arg1, 168);
    value15 = value19 - value13;
done20:;
    value14 = load<F32>(arg1, 172);
    value23 = load<F32>(frame, 296);
    value26 = value23 + load<F32>(frame, 304);
    value28 = load<F32>(frame, 292);
    value25 = value28 + load<F32>(frame, 300);
    value24 = value15 + value21;
    real1 = value24;
    value30 = load<F32>(arg1, 152);
    real3 = value30;
    if (value28 > (real1 + (U32(value13 < value30) ? value13 : real3))) goto done24;
    if (value24 > value25) goto done24;
    value13 = value20 + 0.0f;
    real1 = value13;
    value24 = load<F32>(arg1, 156);
    real3 = value24;
    if (value23 > (real1 + (U32(value14 < value24) ? value14 : real3))) goto done24;
    if (value13 > value26) goto done24;
    value27 = load<F32>(value3, 20);
    value34 = value27 * 0.0f;
    value13 = load<F32>(value3, 4);
    value33 = load<F32>(value3, 12);
    value14 = value34 + ((value13 * 0.0f) + value33);
    store<F32>(value3, 12, value14);
    value32 = load<F32>(value3, 16);
    value35 = value32 * 0.0f;
    value24 = load<F32>(value3, 0);
    value36 = load<F32>(value3, 8);
    value30 = value35 + ((value24 * 0.0f) + value36);
    store<F32>(value3, 8, value30);
    value37 = value33 * 0.0f;
    value27 = value27 + ((value13 * value15) + value37);
    store<F32>(value3, 20, value27);
    real1 = value32;
    value32 = value36 * 0.0f;
    value33 = real1 + ((value24 * value15) + value32);
    store<F32>(value3, 16, value33);
    value13 = value34 + (value13 + value37);
    store<F32>(value3, 4, value13);
    value24 = value35 + (value24 + value32);
    store<F32>(value3, 0, value24);
    store<U64>(frame, 712, load<U64>(value3, 16));
    store<U64>(frame, 704, load<U64>(value3, 8));
    store<U64>(frame, 696, load<U64>(value3, 0));
    store<U8>(value3, 48, 1u);
    value34 = value13 * 0.0f;
    value32 = value14 * 0.0f;
    store<F32>(value3, 20, (value27 + (value34 + value32)));
    value35 = value24 * 0.0f;
    value36 = value30 * 0.0f;
    store<F32>(value3, 16, (value33 + (value35 + value36)));
    value27 = value27 * 0.0f;
    store<F32>(value3, 12, (value27 + (value34 + value14)));
    value14 = value33 * 0.0f;
    store<F32>(value3, 8, (value14 + (value35 + value30)));
    store<F32>(value3, 4, (value27 + (value13 + value32)));
    store<F32>(value3, 0, (value14 + (value24 + value36)));
    paths401(value7, value3);
    store<U64>(value3, 16, load<U64>(frame, 712));
    store<U64>(value3, 8, load<U64>(frame, 704));
    store<U64>(value3, 0, load<U64>(frame, 696));
    store<U8>(value3, 48, 1u);
    value27 = load<F32>(value3, 20);
    value13 = load<F32>(value3, 12);
    value14 = load<F32>(value3, 4);
    store<F32>(value3, 20, (value27 + ((value13 * -0.0f) - (value14 * value15))));
    value33 = load<F32>(value3, 16);
    value24 = load<F32>(value3, 8);
    value30 = load<F32>(value3, 0);
    store<F32>(value3, 16, (value33 + ((value24 * -0.0f) - (value30 * value15))));
    value15 = value27 * 0.0f;
    store<F32>(value3, 12, (value15 + (value13 + (value14 * 0.0f))));
    value27 = value33 * 0.0f;
    store<F32>(value3, 8, (value27 + (value24 + (value30 * 0.0f))));
    store<F32>(value3, 4, (value15 + (value14 + (value13 * 0.0f))));
    store<F32>(value3, 0, (value27 + (value30 + (value24 * 0.0f))));
    value6 = load<U32>(arg1, 124);
    value14 = load<F32>(arg1, 172);
done24:;
    real0 = value28;
    switch ((value6 - 1u)) {
        case 0: goto done28;
        case 1: goto done27;
        default: goto done29;
    }
done29:;
    value13 = load<F32>(arg1, 208);
    real1 = 0.0f;
    goto done26;
done28:;
    value13 = load<F32>(arg1, 208);
    real1 = (value19 * 0.5f) - (value13 * 0.5f);
    goto done26;
done27:;
    value13 = load<F32>(arg1, 208);
    real1 = value19 - value13;
done26:;
    value19 = real1;
    value15 = real1 + value21;
    real1 = value15;
    value21 = load<F32>(arg1, 192);
    real3 = value21;
    if (real0 > (real1 + (U32(value13 < value21) ? value13 : real3))) goto done25;
    if (value15 > value25) goto done25;
    value15 = value14 + 0.0f;
    value13 = value15 + value20;
    real1 = value13;
    value14 = load<F32>(arg1, 212);
    real2 = value14;
    value20 = load<F32>(arg1, 196);
    real3 = value20;
    if (value23 > (real1 + (U32(value14 < value20) ? real2 : real3))) goto done25;
    if (value13 > value26) goto done25;
    store<U8>(value3, 48, 1u);
    value23 = load<F32>(value3, 20);
    value26 = value23 * 0.0f;
    value13 = load<F32>(value3, 4);
    value14 = load<F32>(value3, 12);
    store<F32>(value3, 12, (value26 + ((value13 * 0.0f) + value14)));
    value28 = load<F32>(value3, 16);
    value25 = value28 * 0.0f;
    value20 = load<F32>(value3, 0);
    value21 = load<F32>(value3, 8);
    store<F32>(value3, 8, (value25 + ((value20 * 0.0f) + value21)));
    store<F32>(value3, 20, (value23 + ((value13 * value19) + (value15 * value14))));
    store<F32>(value3, 16, (value28 + ((value20 * value19) + (value15 * value21))));
    store<F32>(value3, 4, (value26 + (value13 + (value14 * 0.0f))));
    store<F32>(value3, 0, (value25 + (value20 + (value21 * 0.0f))));
    value6 = arg1 + 72u;
    localization2096(value6);
    store<U64>(frame, 712, load<U64>(value3, 16));
    store<U64>(frame, 704, load<U64>(value3, 8));
    store<U64>(frame, 696, load<U64>(value3, 0));
    store<U8>(value3, 48, 1u);
    value13 = load<F32>(value3, 16);
    value14 = value13 * 0.0f;
    value20 = load<F32>(value3, 0);
    value21 = load<F32>(value3, 8);
    value23 = value21 * 0.0f;
    store<F32>(value3, 0, (value14 + (value20 + value23)));
    real1 = value14;
    value14 = value20 * 0.0f;
    store<F32>(value3, 8, (real1 + (value21 + value14)));
    store<F32>(value3, 16, (value13 + (value14 + value23)));
    value13 = load<F32>(value3, 20);
    value14 = value13 * 0.0f;
    value20 = load<F32>(value3, 4);
    value21 = load<F32>(value3, 12);
    value23 = value21 * 0.0f;
    store<F32>(value3, 4, (value14 + (value20 + value23)));
    real1 = value14;
    value14 = value20 * 0.0f;
    store<F32>(value3, 12, (real1 + (value21 + value14)));
    store<F32>(value3, 20, (value13 + (value14 + value23)));
    paths401(value6, value3);
    store<U64>(value3, 16, load<U64>(frame, 712));
    store<U64>(value3, 8, load<U64>(frame, 704));
    store<U64>(value3, 0, load<U64>(frame, 696));
    store<U8>(value3, 48, 1u);
    value21 = load<F32>(value3, 20);
    value13 = load<F32>(value3, 4);
    value20 = -value19;
    value14 = load<F32>(value3, 12);
    store<F32>(value3, 20, (value21 + ((value13 * value20) - (value14 * value15))));
    value23 = load<F32>(value3, 16);
    value19 = load<F32>(value3, 0);
    real2 = value19 * value20;
    value20 = load<F32>(value3, 8);
    store<F32>(value3, 16, (value23 + (real2 - (value20 * value15))));
    value15 = value21 * 0.0f;
    store<F32>(value3, 12, (value15 + (value14 + (value13 * 0.0f))));
    value21 = value23 * 0.0f;
    store<F32>(value3, 8, (value21 + (value20 + (value19 * 0.0f))));
    store<F32>(value3, 4, (value15 + (value13 + (value14 * 0.0f))));
    store<F32>(value3, 0, (value21 + (value19 + (value20 * 0.0f))));
done25:;
    store<U64>(value3, 0, load<U64>(frame, 208));
    store<U64>(value3, 16, load<U64>(frame, 224));
    store<U64>(value3, 8, load<U64>(frame, 216));
    store<U8>(value3, 48, 1u);
    store<U64>(value5, 16, load<U64>(frame, 200));
    store<U64>(value5, 8, load<U64>(frame, 192));
    store<U64>(value5, 0, load<U64>(frame, 184));
    store<U8>(value5, 48, 1u);
    value15 = 0.0f;
    value14 = 0.0f;
    switch ((load<U32>(arg1, 968) - 1u)) {
        case 0: goto done32;
        case 1: goto done31;
        default: goto done30;
    }
done32:;
    value14 = (value16 * 0.5f) - (load<F32>(arg1, 1020) * 0.5f);
    goto done30;
done31:;
    value14 = value16 - load<F32>(arg1, 1020);
done30:;
    switch ((load<U32>(arg1, 964) - 1u)) {
        case 0: goto done35;
        case 1: goto done34;
        default: goto done33;
    }
done35:;
    value15 = (value18 * 0.5f) - ((load<F32>((arg1 + 1024u), 0u)) * 0.5f);
    goto done33;
done34:;
    value15 = value18 - (load<F32>((arg1 + 1024u), 0u));
done33:;
    value3 = load<U32>(frame, 144);
    store<U64>(frame, 704, load<U64>(value3, 8));
    store<U64>(frame, 712, load<U64>(value3, 16));
    store<U64>(frame, 696, load<U64>(value3, 0));
    value26 = load<F32>(value3, 16);
    value28 = value26 * 0.0f;
    value16 = load<F32>(value3, 0);
    value19 = load<F32>(value3, 8);
    value13 = value28 + (value16 + (value19 * 0.0f));
    store<F32>(value3, 0, value13);
    value25 = load<F32>(value3, 20);
    value18 = value25 * 0.0f;
    value20 = load<F32>(value3, 4);
    value21 = load<F32>(value3, 12);
    value23 = value18 + ((value20 * 0.0f) + value21);
    store<F32>(value3, 12, value23);
    value18 = value18 + (value20 + (value21 * 0.0f));
    store<F32>(value3, 4, value18);
    value26 = value26 + ((value16 * value14) + (value15 * value19));
    store<F32>(value3, 16, value26);
    value19 = value28 + (value19 + (value16 * 0.0f));
    store<F32>(value3, 8, value19);
    value20 = value25 + ((value20 * value14) + (value15 * value21));
    store<F32>(value3, 20, value20);
    value21 = load<F32>(arg1, 256);
    value28 = load<F32>(frame, 168);
    value25 = load<F32>(frame, 164);
    value24 = load<F32>(frame, 128);
    value16 = load<F32>(frame, 120);
    store<U8>(value3, 48, 1u);
    value30 = value20 * 0.0f;
    store<F32>(value3, 12, (value30 + ((value18 * 0.0f) + value23)));
    value27 = value26 * 0.0f;
    store<F32>(value3, 8, (value27 + ((value13 * 0.0f) + value19)));
    value23 = value23 * 0.0f;
    store<F32>(value3, 4, (value30 + (value18 + value23)));
    value19 = value19 * 0.0f;
    store<F32>(value3, 0, (value27 + (value13 + value19)));
    real2 = value18;
    value18 = value16 - (U32(value21 < 0.0f) ? value16 : value21);
    store<F32>(value3, 20, (value20 + ((real2 * value18) + value23)));
    store<F32>(value3, 16, (value26 + ((value13 * value18) + value19)));
    store<U32>(frame, 256, load<U32>(frame, 140));
    store<U64>(frame, 248, load<U64>(frame, 132));
    store<U64>(frame, 216, load<U64>(frame, 156));
    store<U64>(frame, 208, load<U64>(frame, 148));
    store<U32>(frame, 240, load<U32>(frame, 180));
    store<U64>(frame, 232, load<U64>(frame, 172));
    value13 = load<F32>(arg1, 896);
    store<U64>(frame, 188, 27822532959141888ull);
    store<F32>(frame, 184, value13);
    value10 = arg1 + 264u;
    value5 = 0u;
    if (load<U8>(5662554u, 0)) {
        clientstate::ensurediscovery();
        if (clientstate::discoveryactive::get()) goto done37;
    }
    value13 = U32(value13 < 0.0f) ? value16 : value13;
    goto done36;
done37:;
    value13 = U32(value13 < 0.0f) ? value16 : value13;
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    if (!U32(load<U8>((worldactive2 ? clientmem::worldbase : 0u), 8u))) goto done36;
    value5 = 1u;
    word0 = load<U32>(arg1, 712);
    if (word0 != load<U32>(5438104u, 0)) goto done36;
    if (!load<U8>(arg1, 704)) {
        if (!load<U32>(arg1, 776)) goto done36;
    }
    if (!load<U8>(5662554u, 0)) goto done36;
    if (clientstate::discoveryinit::get()) goto done42;
    clientstate::discoveryinit::set(1u);
    if (clientstate::discoveryloaded::get()) goto done42;
    strings394();
    clientstate::discoveryloaded::set(1u);
done42:;
    if (!clientstate::discoveryactive::get()) goto done36;
    worldactive3 = U32(load<U8>(clientmem::worldactive, 0));
    value9 = U32(load<U8>(5661254u, 0));
    allocatedblock = newblock(28u);
    store<U32>(allocatedblock, 0, 4429636u);
    store<U64>(allocatedblock, 4, 0ull);
    allocatedblock2 = allocblock(64u);
    store<U32>(allocatedblock, 24, allocatedblock2);
    store<U32>(allocatedblock, 20, 64u);
    store<U8>(allocatedblock2, 1, U32(value9 != 1u));
    store<U8>(allocatedblock2, 0, 44u);
    store<U64>(allocatedblock, 12, 8589934593ull);
    worldbase2 = worldactive3 ? clientmem::worldbase : 0u;
    value11 = load<U32>(worldbase2, 1428);
    store<U32>(worldbase2, 1428, (value11 + 1u));
    value12 = load<U32>(worldbase2, 1416);
    value9 = value12 + 1u;
    if (value9 > load<U32>(worldbase2, 1420)) {
        owners545((worldactive3 ? 5441752u : 1416u), value9);
    }
    value8 = (load<U32>((worldactive3 ? clientmem::worldbase : 0u), 1424u)) + (value12 << 4);
    store<U32>(value8, 4, (allocatedblock + 12u));
    store<U32>(value8, 0, value11);
    store<U8>(value8, 12, 1u);
    store<U32>(value8, 8, allocatedblock);
    store<U32>(worldbase2, 1416, value9);
done36:;
    value6 = frame + 264u;
    owners418(value6, value3, 0.0f, 0.0f, value13, 25.0f);
    store<U8>(arg1, 892, value5);
    owners426(value10, value6);
    if (!load<U8>(frame, 692)) goto done44;
    value6 = load<U32>(frame, 688);
    if (value6 == 4294967295u) goto done44;
    releasepathid(value6);
    store<U32>(frame, 688, 4294967295u);
done44:;
    if (!load<U8>(frame, 684)) goto done45;
    value6 = load<U32>(frame, 676);
    if (!value6) goto done45;
    value7 = load<U32>(value6, 0);
    store<U32>(value6, 0, (value7 - 1u));
    if (value7 != 1u) goto done45;
    indirect371((value6 + 4u));
    freeblock(value6);
done45:;
    if (!(U32(load<U8>(frame, 652)) & 1u)) goto done46;
    value6 = load<U32>(frame, 644);
    if (!value6) goto done46;
    freeblock(value6);
done46:;
    if (!(U32(load<U8>(frame, 576)) & 1u)) goto done47;
    value6 = load<U32>(frame, 568);
    if (!value6) goto done47;
    freeblock(value6);
done47:;
    value6 = frame + 192u;
    if (!(U32(load<U8>(frame, 532)) & 1u)) goto done48;
    value7 = load<U32>(frame, 524);
    if (!value7) goto done48;
    freeblock(value7);
done48:;
    value5 = value5 ? value6 : 444512u;
    store<U16>(frame, 264, U32(load<U16>(value5, 0)));
    store<U8>(frame, 266, U32(load<U8>(value5, 2)));
    word0 = 0u;
    if (!load<U8>(5662554u, 0)) goto done49;
    clientstate::ensurediscovery();
    word0 = 0u;
    if (!clientstate::discoveryactive::get()) goto done49;
    word0 = U32(load<U8>(5661254u, 0)) == 1u;
done49:;
    value5 = word0;
    store<U8>(frame, 6, U32(load<U8>(frame, 266)));
    store<U16>(frame, 4, U32(load<U16>(frame, 264)));
    owners470(value3, value10, (frame + 4u), 4.0f, 4.0f, 0.0f, 0.0f, value13, 25.0f, 0u, value5);
    value13 = load<F32>(arg1, 256);
    store<U32>(frame, 284, load<U32>(frame, 256));
    store<U64>(frame, 300, load<U64>(frame, 216));
    store<U32>(frame, 324, load<U32>(frame, 240));
    store<U64>(frame, 316, load<U64>(frame, 232));
    store<U32>(frame, 320, 1103626240u);
    store<U64>(frame, 276, load<U64>(frame, 248));
    store<U32>(frame, 288, value3);
    store<U64>(frame, 292, load<U64>(frame, 208));
    store<F32>(frame, 312, ((value15 + value28) + 0.0f));
    store<F32>(frame, 308, ((value14 + value25) + value18));
    store<U32>(frame, 268, 1103626240u);
    value5 = value13 < 0.0f;
    value15 = value5 ? value16 : value13;
    store<F32>(frame, 316, value15);
    store<U32>(frame, 276, 1103626240u);
    store<F32>(frame, 272, (value5 ? value24 : value13));
    store<F32>(frame, 264, value15);
    recordwriters535((arg1 + 904u), (frame + 264u));
    store<U64>(value3, 16, load<U64>(frame, 712));
    store<U64>(value3, 8, load<U64>(frame, 704));
    store<U64>(value3, 0, load<U64>(frame, 696));
    store<U8>(value3, 48, 1u);
    value3 = load<U32>(frame, 56);
    store<U8>(value3, 48, 1u);
    value18 = load<F32>(value3, 16);
    value19 = value18 * 0.0f;
    value15 = load<F32>(value3, 0);
    value13 = load<F32>(value3, 8);
    store<F32>(value3, 0, (value19 + (value15 + (value13 * 0.0f))));
    value20 = load<F32>(value3, 20);
    value14 = load<F32>(value3, 12);
    value16 = load<F32>(value3, 4);
    store<F32>(value3, 20, (value20 + ((value14 * -0.0f) - (value16 * value17))));
    store<F32>(value3, 16, (value18 + ((value13 * -0.0f) - (value15 * value17))));
    value17 = value20 * 0.0f;
    store<F32>(value3, 12, (value17 + (value14 + (value16 * 0.0f))));
    store<F32>(value3, 8, (value19 + (value13 + (value15 * 0.0f))));
    store<F32>(value3, 4, (value17 + (value16 + (value14 * 0.0f))));
    value6 = load<U32>(arg1, 1060);
    value13 = load<F32>(arg1, 1108);
done11:;
    value7 = arg1 + 1128u;
    value15 = 0.0f;
    value13 = value13 + 0.0f;
    switch ((value6 - 1u)) {
        case 0: goto done54;
        case 1: goto done53;
        default: goto done55;
    }
done55:;
    value17 = load<F32>(arg1, 1144);
    goto done52;
done54:;
    value17 = load<F32>(arg1, 1144);
    value15 = (value22 * 0.5f) - (value17 * 0.5f);
    goto done52;
done53:;
    value17 = load<F32>(arg1, 1144);
    value15 = value22 - value17;
done52:;
    value5 = load<U32>(arg1, 1048);
    store<U32>(frame, 160, load<U32>(frame, 72));
    store<U64>(frame, 152, (load<U64>((frame + 64u), 0u)));
    store<U64>(frame, 144, load<U64>(frame, 56));
    store<U64>(frame, 136, load<U64>(frame, 48));
    store<U64>(frame, 128, load<U64>(frame, 40));
    store<U64>(frame, 120, load<U64>(frame, 32));
    store<U64>(frame, 128, load<U64>(value7, 8));
    store<U64>(frame, 120, load<U64>(value7, 0));
    value14 = load<F32>((arg1 + 1132u), 0u);
    value16 = load<F32>((arg1 + 1148u), 0u);
    value18 = load<F32>(arg1, 1128);
    value19 = load<F32>(frame, 76);
    value22 = load<F32>(frame, 80);
    value6 = load<U32>(frame, 92);
    store<U32>(frame, 304, load<U32>(frame, 160));
    store<U64>(frame, 296, load<U64>(frame, 152));
    store<U64>(frame, 288, load<U64>(frame, 144));
    store<U64>(frame, 280, load<U64>(frame, 136));
    store<U64>(frame, 272, load<U64>(frame, 128));
    store<U32>(frame, 324, value6);
    value22 = value13 + value22;
    store<F32>(frame, 312, value22);
    value19 = value15 + value19;
    store<F32>(frame, 308, value19);
    store<U64>(frame, 264, load<U64>(frame, 120));
    value14 = U32(value14 > value16) ? value16 : value14;
    store<F32>(frame, 320, value14);
    value17 = U32(value17 < value18) ? value17 : value18;
    store<F32>(frame, 316, value17);
    value16 = load<F32>(frame, 292);
    real0 = value16;
    if (real0 > (value19 + value17)) goto done56;
    if ((value16 + load<F32>(frame, 300)) < value19) goto done56;
    value17 = load<F32>(frame, 296);
    real0 = value17;
    if (real0 > (value22 + value14)) goto done56;
    if ((value17 + load<F32>(frame, 304)) < value22) goto done56;
    store<U8>(value3, 48, 1u);
    value22 = load<F32>(value3, 16);
    value17 = load<F32>(value3, 0);
    value14 = load<F32>(value3, 8);
    store<F32>(value3, 16, (value22 + ((value17 * value15) + (value13 * value14))));
    value19 = load<F32>(value3, 20);
    value20 = value19 * 0.0f;
    value16 = load<F32>(value3, 4);
    value18 = load<F32>(value3, 12);
    store<F32>(value3, 12, (value20 + ((value16 * 0.0f) + value18)));
    value22 = value22 * 0.0f;
    store<F32>(value3, 8, (value22 + (value14 + (value17 * 0.0f))));
    store<F32>(value3, 0, (value22 + (value17 + (value14 * 0.0f))));
    store<F32>(value3, 20, (value19 + ((value16 * value15) + (value13 * value18))));
    store<F32>(value3, 4, (value20 + (value16 + (value18 * 0.0f))));
    value7 = frame + 264u;
    recordwriters1478((frame + 120u), value5, value7);
    store<F32>(frame, 208, load<F32>(value5, 21368));
    value6 = load<U32>(frame, 288);
    store<U64>(frame, 128, load<U64>(value6, 8));
    store<U64>(frame, 136, load<U64>(value6, 16));
    store<U64>(frame, 120, load<U64>(value6, 0));
    store<U32>(frame, 184, 4294967295u);
    store<U32>(frame, 248, 0u);
    store<U32>(frame, 704, value5);
    store<U32>(frame, 700, (value5 + 21368u));
    store<U32>(frame, 716, (frame + 248u));
    store<U32>(frame, 712, value7);
    store<U32>(frame, 708, (frame + 208u));
    store<U32>(frame, 696, (frame + 184u));
    value7 = frame + 696u;
    recordwriters2095(value7, value5);
    recordwriters2095(value7, (value5 + 10680u));
    store<U64>(value6, 16, load<U64>(frame, 136));
    store<U64>(value6, 8, load<U64>(frame, 128));
    store<U64>(value6, 0, load<U64>(frame, 120));
    store<U8>(value6, 48, 1u);
    store<U8>(value3, 48, 1u);
    value18 = load<F32>(value3, 20);
    value17 = load<F32>(value3, 4);
    value16 = -value15;
    value15 = load<F32>(value3, 12);
    store<F32>(value3, 20, (value18 + ((value17 * value16) - (value15 * value13))));
    value22 = load<F32>(value3, 16);
    value14 = load<F32>(value3, 0);
    real2 = value14 * value16;
    value16 = load<F32>(value3, 8);
    store<F32>(value3, 16, (value22 + (real2 - (value16 * value13))));
    value13 = value18 * 0.0f;
    store<F32>(value3, 12, (value13 + (value15 + (value17 * 0.0f))));
    value18 = value22 * 0.0f;
    store<F32>(value3, 8, (value18 + (value16 + (value14 * 0.0f))));
    store<F32>(value3, 4, (value13 + (value17 + (value15 * 0.0f))));
    store<F32>(value3, 0, (value18 + (value14 + (value16 * 0.0f))));
done56:;
    store<U64>(value4, 0, load<U64>(frame, 96));
    store<U64>(value4, 16, load<U64>(frame, 112));
    store<U64>(value4, 8, load<U64>(frame, 104));
    store<U8>(value4, 48, 1u);
    value3 = load<U32>(arg2, 24);
    store<U8>(value3, 48, 1u);
    value16 = load<F32>(value3, 16);
    value15 = load<F32>(value3, 8);
    value13 = load<F32>(value3, 0);
    store<F32>(value3, 16, (value16 + ((value15 * -0.0f) - (value13 * value29))));
    value18 = load<F32>(value3, 20);
    value22 = value18 * 0.0f;
    value17 = load<F32>(value3, 4);
    value14 = load<F32>(value3, 12);
    store<F32>(value3, 12, (value22 + ((value17 * 0.0f) + value14)));
    value16 = value16 * 0.0f;
    store<F32>(value3, 8, (value16 + (value15 + (value13 * 0.0f))));
    store<F32>(value3, 0, (value16 + (value13 + (value15 * 0.0f))));
    store<F32>(value3, 20, (value18 + ((value14 * -0.0f) - (value17 * value29))));
    store<F32>(value3, 4, (value22 + (value17 + (value14 * 0.0f))));
    value5 = load<U32>(arg1, 2380);
    value17 = load<F32>(arg1, 2428);
done2:;
    value3 = arg1 + 2448u;
    value15 = value17 + 0.0f;
    switch ((value5 - 1u)) {
        case 0: goto done59;
        case 1: goto done58;
        default: goto done60;
    }
done60:;
    value17 = load<F32>(arg1, 2464);
    real0 = 0.0f;
    goto done57;
done59:;
    value17 = load<F32>(arg1, 2464);
    real0 = (value31 * 0.5f) - (value17 * 0.5f);
    goto done57;
done58:;
    value17 = load<F32>(arg1, 2464);
    real0 = value31 - value17;
done57:;
    value13 = real0;
    store<U32>(frame, 160, load<U32>(arg2, 40));
    store<U64>(frame, 152, load<U64>(arg2, 32));
    store<U64>(frame, 144, load<U64>(arg2, 24));
    store<U64>(frame, 136, load<U64>(arg2, 16));
    store<U64>(frame, 128, load<U64>(arg2, 8));
    store<U64>(frame, 120, load<U64>(arg2, 0));
    value18 = load<F32>(arg2, 44);
    value29 = load<F32>(arg2, 48);
    value5 = load<U32>(arg2, 60);
    store<U64>(frame, 128, load<U64>(value3, 8));
    store<U64>(frame, 120, load<U64>(value3, 0));
    value14 = load<F32>((arg1 + 2452u), 0u);
    value16 = load<F32>((arg1 + 2468u), 0u);
    value31 = load<F32>(arg1, 2448);
    store<U32>(frame, 304, load<U32>(frame, 160));
    store<U64>(frame, 296, load<U64>(frame, 152));
    store<U64>(frame, 288, load<U64>(frame, 144));
    store<U64>(frame, 280, load<U64>(frame, 136));
    store<U64>(frame, 272, load<U64>(frame, 128));
    store<U32>(frame, 324, value5);
    value29 = value15 + value29;
    store<F32>(frame, 312, value29);
    value18 = value13 + value18;
    store<F32>(frame, 308, value18);
    store<U64>(frame, 264, load<U64>(frame, 120));
    value14 = U32(value14 > value16) ? value16 : value14;
    store<F32>(frame, 320, value14);
    value17 = U32(value17 < value31) ? value17 : value31;
    store<F32>(frame, 316, value17);
    value16 = load<F32>(frame, 292);
    real0 = value16;
    if (real0 > (value18 + value17)) goto done61;
    if ((value16 + load<F32>(frame, 300)) < value18) goto done61;
    value17 = load<F32>(frame, 296);
    real0 = value17;
    if (real0 > (value29 + value14)) goto done61;
    if ((value17 + load<F32>(frame, 304)) < value29) goto done61;
    value3 = load<U32>(arg2, 24);
    store<U8>(value3, 48, 1u);
    value29 = load<F32>(value3, 16);
    value17 = load<F32>(value3, 0);
    value14 = load<F32>(value3, 8);
    store<F32>(value3, 16, (value29 + ((value17 * value13) + (value15 * value14))));
    value18 = load<F32>(value3, 20);
    value22 = value18 * 0.0f;
    value16 = load<F32>(value3, 4);
    value31 = load<F32>(value3, 12);
    store<F32>(value3, 12, (value22 + ((value16 * 0.0f) + value31)));
    value29 = value29 * 0.0f;
    store<F32>(value3, 8, (value29 + (value14 + (value17 * 0.0f))));
    store<F32>(value3, 0, (value29 + (value17 + (value14 * 0.0f))));
    store<F32>(value3, 20, (value18 + ((value16 * value13) + (value15 * value31))));
    store<F32>(value3, 4, (value22 + (value16 + (value31 * 0.0f))));
    owners1472((arg1 + 1176u), (frame + 264u));
    arg1 = load<U32>(arg2, 24);
    store<U8>(arg1, 48, 1u);
    value31 = load<F32>(arg1, 16);
    value17 = load<F32>(arg1, 0);
    value29 = -value13;
    value13 = load<F32>(arg1, 8);
    store<F32>(arg1, 16, (value31 + ((value17 * value29) - (value13 * value15))));
    value18 = load<F32>(arg1, 20);
    value22 = value18 * 0.0f;
    value14 = load<F32>(arg1, 4);
    value16 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (value22 + ((value14 * 0.0f) + value16)));
    value31 = value31 * 0.0f;
    store<F32>(arg1, 8, (value31 + (value13 + (value17 * 0.0f))));
    store<F32>(arg1, 0, (value31 + (value17 + (value13 * 0.0f))));
    store<F32>(arg1, 20, (value18 + ((value14 * value29) - (value16 * value15))));
    store<F32>(arg1, 4, (value22 + (value14 + (value16 * 0.0f))));
done61:;
    store<U64>(value4, 0, load<U64>(frame, 8));
    store<U64>(value4, 16, load<U64>(frame, 24));
    store<U64>(value4, 8, load<U64>(frame, 16));
    store<U8>(value4, 48, 1u);
    clientmem::popframe(frame, 720);
}

// 原函式 3744
void owners3744(U32 input) {
    store<U32>(input, 0, 4429716u);
    owners958((input + 8u));
    freeblock(input);
}

// 原函式 3752
void owners3752(U32 input) {
    store<U32>(input, 0, 4429744u);
    owners957((input + 8u));
    freeblock(input);
}

// 原函式 3756
U32 owners3756(U32 input) {
    input = newblock(8u);
    store<U32>(input, 0, 4429868u);
    return input;
}

// 原函式 3757
void owners3757(U32 input) {
    textview{6287012u}.release();
    textview{6286964u}.release();
    textview{6286916u}.release();
    textview{6286868u}.release();
    textview{6286820u}.release();
    textview{6286772u}.release();
    textview{6286724u}.release();
}

// 原函式 3758
void owners3758(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6286624u, 0)) goto done2;
    input = load<U32>(6286620u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6286620u, 0, 4294967295u);
done2:;
    if (!load<U8>(6286616u, 0)) goto done3;
    input = load<U32>(6286608u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6286584u, 0)) & 1u)) goto done4;
    input = load<U32>(6286576u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6286508u, 0)) & 1u)) goto done5;
    input = load<U32>(6286500u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6286464u, 0)) & 1u)) goto done6;
    input = load<U32>(6286456u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
    if (!load<U8>(6286196u, 0)) goto done7;
    input = load<U32>(6286192u, 0);
    if (input == 4294967295u) goto done7;
    releasepathid(input);
    store<U32>(6286192u, 0, 4294967295u);
done7:;
    if (!load<U8>(6286188u, 0)) goto done8;
    input = load<U32>(6286180u, 0);
    if (!input) goto done8;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done8;
    indirect371((input + 4u));
    freeblock(input);
done8:;
    if (!(U32(load<U8>(6286156u, 0)) & 1u)) goto done9;
    input = load<U32>(6286148u, 0);
    if (!input) goto done9;
    freeblock(input);
done9:;
    if (!(U32(load<U8>(6286080u, 0)) & 1u)) goto done10;
    input = load<U32>(6286072u, 0);
    if (!input) goto done10;
    freeblock(input);
done10:;
    if (!(U32(load<U8>(6286036u, 0)) & 1u)) goto done11;
    input = load<U32>(6286028u, 0);
    if (!input) goto done11;
    freeblock(input);
done11:;
    if (!load<U8>(6285768u, 0)) goto done12;
    input = load<U32>(6285764u, 0);
    if (input == 4294967295u) goto done12;
    releasepathid(input);
    store<U32>(6285764u, 0, 4294967295u);
done12:;
    if (!load<U8>(6285760u, 0)) goto done13;
    input = load<U32>(6285752u, 0);
    if (!input) goto done13;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done13;
    indirect371((input + 4u));
    freeblock(input);
done13:;
    if (!(U32(load<U8>(6285728u, 0)) & 1u)) goto done14;
    input = load<U32>(6285720u, 0);
    if (!input) goto done14;
    freeblock(input);
done14:;
    if (!(U32(load<U8>(6285652u, 0)) & 1u)) goto done15;
    input = load<U32>(6285644u, 0);
    if (!input) goto done15;
    freeblock(input);
done15:;
    if (!(U32(load<U8>(6285608u, 0)) & 1u)) goto done16;
    input = load<U32>(6285600u, 0);
    if (!input) goto done16;
    freeblock(input);
done16:;
    if (!load<U8>(6285340u, 0)) goto done17;
    input = load<U32>(6285336u, 0);
    if (input == 4294967295u) goto done17;
    releasepathid(input);
    store<U32>(6285336u, 0, 4294967295u);
done17:;
    if (!load<U8>(6285332u, 0)) goto done18;
    input = load<U32>(6285324u, 0);
    if (!input) goto done18;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done18;
    indirect371((input + 4u));
    freeblock(input);
done18:;
    if (!(U32(load<U8>(6285300u, 0)) & 1u)) goto done19;
    input = load<U32>(6285292u, 0);
    if (!input) goto done19;
    freeblock(input);
done19:;
    if (!(U32(load<U8>(6285224u, 0)) & 1u)) goto done20;
    input = load<U32>(6285216u, 0);
    if (!input) goto done20;
    freeblock(input);
done20:;
    if (!(U32(load<U8>(6285180u, 0)) & 1u)) goto done21;
    input = load<U32>(6285172u, 0);
    if (!input) goto done21;
    freeblock(input);
done21:;
    if (!load<U8>(6284912u, 0)) goto done22;
    input = load<U32>(6284908u, 0);
    if (input == 4294967295u) goto done22;
    releasepathid(input);
    store<U32>(6284908u, 0, 4294967295u);
done22:;
    if (!load<U8>(6284904u, 0)) goto done23;
    input = load<U32>(6284896u, 0);
    if (!input) goto done23;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done23;
    indirect371((input + 4u));
    freeblock(input);
done23:;
    if (!(U32(load<U8>(6284872u, 0)) & 1u)) goto done24;
    input = load<U32>(6284864u, 0);
    if (!input) goto done24;
    freeblock(input);
done24:;
    if (!(U32(load<U8>(6284796u, 0)) & 1u)) goto done25;
    input = load<U32>(6284788u, 0);
    if (!input) goto done25;
    freeblock(input);
done25:;
    if (!(U32(load<U8>(6284752u, 0)) & 1u)) goto done26;
    input = load<U32>(6284744u, 0);
    if (!input) goto done26;
    freeblock(input);
done26:;
    if (!load<U8>(6284484u, 0)) goto done27;
    input = load<U32>(6284480u, 0);
    if (input == 4294967295u) goto done27;
    releasepathid(input);
    store<U32>(6284480u, 0, 4294967295u);
done27:;
    if (!load<U8>(6284476u, 0)) goto done28;
    input = load<U32>(6284468u, 0);
    if (!input) goto done28;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done28;
    indirect371((input + 4u));
    freeblock(input);
done28:;
    if (!(U32(load<U8>(6284444u, 0)) & 1u)) goto done29;
    input = load<U32>(6284436u, 0);
    if (!input) goto done29;
    freeblock(input);
done29:;
    if (!(U32(load<U8>(6284368u, 0)) & 1u)) goto done30;
    input = load<U32>(6284360u, 0);
    if (!input) goto done30;
    freeblock(input);
done30:;
    if (!(U32(load<U8>(6284324u, 0)) & 1u)) goto done31;
    input = load<U32>(6284316u, 0);
    if (!input) goto done31;
    freeblock(input);
done31:;
    if (!load<U8>(6284056u, 0)) goto done32;
    input = load<U32>(6284052u, 0);
    if (input == 4294967295u) goto done32;
    releasepathid(input);
    store<U32>(6284052u, 0, 4294967295u);
done32:;
    if (!load<U8>(6284048u, 0)) goto done33;
    input = load<U32>(6284040u, 0);
    if (!input) goto done33;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done33;
    indirect371((input + 4u));
    freeblock(input);
done33:;
    if (!(U32(load<U8>(6284016u, 0)) & 1u)) goto done34;
    input = load<U32>(6284008u, 0);
    if (!input) goto done34;
    freeblock(input);
done34:;
    if (!(U32(load<U8>(6283940u, 0)) & 1u)) goto done35;
    input = load<U32>(6283932u, 0);
    if (!input) goto done35;
    freeblock(input);
done35:;
    if (!(U32(load<U8>(6283896u, 0)) & 1u)) goto done36;
    input = load<U32>(6283888u, 0);
    if (!input) goto done36;
    freeblock(input);
done36:;
}

// 原函式 3759
void owners3759(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6283616u, 0)) goto done2;
    input = load<U32>(6283612u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6283612u, 0, 4294967295u);
done2:;
    if (!load<U8>(6283608u, 0)) goto done3;
    input = load<U32>(6283600u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6283576u, 0)) & 1u)) goto done4;
    input = load<U32>(6283568u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6283500u, 0)) & 1u)) goto done5;
    input = load<U32>(6283492u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6283456u, 0)) & 1u)) goto done6;
    input = load<U32>(6283448u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
    if (!load<U8>(6283188u, 0)) goto done7;
    input = load<U32>(6283184u, 0);
    if (input == 4294967295u) goto done7;
    releasepathid(input);
    store<U32>(6283184u, 0, 4294967295u);
done7:;
    if (!load<U8>(6283180u, 0)) goto done8;
    input = load<U32>(6283172u, 0);
    if (!input) goto done8;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done8;
    indirect371((input + 4u));
    freeblock(input);
done8:;
    if (!(U32(load<U8>(6283148u, 0)) & 1u)) goto done9;
    input = load<U32>(6283140u, 0);
    if (!input) goto done9;
    freeblock(input);
done9:;
    if (!(U32(load<U8>(6283072u, 0)) & 1u)) goto done10;
    input = load<U32>(6283064u, 0);
    if (!input) goto done10;
    freeblock(input);
done10:;
    if (!(U32(load<U8>(6283028u, 0)) & 1u)) goto done11;
    input = load<U32>(6283020u, 0);
    if (!input) goto done11;
    freeblock(input);
done11:;
    if (!load<U8>(6282760u, 0)) goto done12;
    input = load<U32>(6282756u, 0);
    if (input == 4294967295u) goto done12;
    releasepathid(input);
    store<U32>(6282756u, 0, 4294967295u);
done12:;
    if (!load<U8>(6282752u, 0)) goto done13;
    input = load<U32>(6282744u, 0);
    if (!input) goto done13;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done13;
    indirect371((input + 4u));
    freeblock(input);
done13:;
    if (!(U32(load<U8>(6282720u, 0)) & 1u)) goto done14;
    input = load<U32>(6282712u, 0);
    if (!input) goto done14;
    freeblock(input);
done14:;
    if (!(U32(load<U8>(6282644u, 0)) & 1u)) goto done15;
    input = load<U32>(6282636u, 0);
    if (!input) goto done15;
    freeblock(input);
done15:;
    if (!(U32(load<U8>(6282600u, 0)) & 1u)) goto done16;
    input = load<U32>(6282592u, 0);
    if (!input) goto done16;
    freeblock(input);
done16:;
    if (!load<U8>(6282332u, 0)) goto done17;
    input = load<U32>(6282328u, 0);
    if (input == 4294967295u) goto done17;
    releasepathid(input);
    store<U32>(6282328u, 0, 4294967295u);
done17:;
    if (!load<U8>(6282324u, 0)) goto done18;
    input = load<U32>(6282316u, 0);
    if (!input) goto done18;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done18;
    indirect371((input + 4u));
    freeblock(input);
done18:;
    if (!(U32(load<U8>(6282292u, 0)) & 1u)) goto done19;
    input = load<U32>(6282284u, 0);
    if (!input) goto done19;
    freeblock(input);
done19:;
    if (!(U32(load<U8>(6282216u, 0)) & 1u)) goto done20;
    input = load<U32>(6282208u, 0);
    if (!input) goto done20;
    freeblock(input);
done20:;
    if (!(U32(load<U8>(6282172u, 0)) & 1u)) goto done21;
    input = load<U32>(6282164u, 0);
    if (!input) goto done21;
    freeblock(input);
done21:;
    if (!load<U8>(6281904u, 0)) goto done22;
    input = load<U32>(6281900u, 0);
    if (input == 4294967295u) goto done22;
    releasepathid(input);
    store<U32>(6281900u, 0, 4294967295u);
done22:;
    if (!load<U8>(6281896u, 0)) goto done23;
    input = load<U32>(6281888u, 0);
    if (!input) goto done23;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done23;
    indirect371((input + 4u));
    freeblock(input);
done23:;
    if (!(U32(load<U8>(6281864u, 0)) & 1u)) goto done24;
    input = load<U32>(6281856u, 0);
    if (!input) goto done24;
    freeblock(input);
done24:;
    if (!(U32(load<U8>(6281788u, 0)) & 1u)) goto done25;
    input = load<U32>(6281780u, 0);
    if (!input) goto done25;
    freeblock(input);
done25:;
    if (!(U32(load<U8>(6281744u, 0)) & 1u)) goto done26;
    input = load<U32>(6281736u, 0);
    if (!input) goto done26;
    freeblock(input);
done26:;
    if (!load<U8>(6281476u, 0)) goto done27;
    input = load<U32>(6281472u, 0);
    if (input == 4294967295u) goto done27;
    releasepathid(input);
    store<U32>(6281472u, 0, 4294967295u);
done27:;
    if (!load<U8>(6281468u, 0)) goto done28;
    input = load<U32>(6281460u, 0);
    if (!input) goto done28;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done28;
    indirect371((input + 4u));
    freeblock(input);
done28:;
    if (!(U32(load<U8>(6281436u, 0)) & 1u)) goto done29;
    input = load<U32>(6281428u, 0);
    if (!input) goto done29;
    freeblock(input);
done29:;
    if (!(U32(load<U8>(6281360u, 0)) & 1u)) goto done30;
    input = load<U32>(6281352u, 0);
    if (!input) goto done30;
    freeblock(input);
done30:;
    if (!(U32(load<U8>(6281316u, 0)) & 1u)) goto done31;
    input = load<U32>(6281308u, 0);
    if (!input) goto done31;
    freeblock(input);
done31:;
    if (!load<U8>(6281048u, 0)) goto done32;
    input = load<U32>(6281044u, 0);
    if (input == 4294967295u) goto done32;
    releasepathid(input);
    store<U32>(6281044u, 0, 4294967295u);
done32:;
    if (!load<U8>(6281040u, 0)) goto done33;
    input = load<U32>(6281032u, 0);
    if (!input) goto done33;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done33;
    indirect371((input + 4u));
    freeblock(input);
done33:;
    if (!(U32(load<U8>(6281008u, 0)) & 1u)) goto done34;
    input = load<U32>(6281000u, 0);
    if (!input) goto done34;
    freeblock(input);
done34:;
    if (!(U32(load<U8>(6280932u, 0)) & 1u)) goto done35;
    input = load<U32>(6280924u, 0);
    if (!input) goto done35;
    freeblock(input);
done35:;
    if (!(U32(load<U8>(6280888u, 0)) & 1u)) goto done36;
    input = load<U32>(6280880u, 0);
    if (!input) goto done36;
    freeblock(input);
done36:;
}

// 原函式 3760
void owners3760(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6280612u, 0)) goto done2;
    input = load<U32>(6280608u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6280608u, 0, 4294967295u);
done2:;
    if (!load<U8>(6280604u, 0)) goto done3;
    input = load<U32>(6280596u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6280572u, 0)) & 1u)) goto done4;
    input = load<U32>(6280564u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6280496u, 0)) & 1u)) goto done5;
    input = load<U32>(6280488u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6280452u, 0)) & 1u)) goto done6;
    input = load<U32>(6280444u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
    if (!load<U8>(6280184u, 0)) goto done7;
    input = load<U32>(6280180u, 0);
    if (input == 4294967295u) goto done7;
    releasepathid(input);
    store<U32>(6280180u, 0, 4294967295u);
done7:;
    if (!load<U8>(6280176u, 0)) goto done8;
    input = load<U32>(6280168u, 0);
    if (!input) goto done8;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done8;
    indirect371((input + 4u));
    freeblock(input);
done8:;
    if (!(U32(load<U8>(6280144u, 0)) & 1u)) goto done9;
    input = load<U32>(6280136u, 0);
    if (!input) goto done9;
    freeblock(input);
done9:;
    if (!(U32(load<U8>(6280068u, 0)) & 1u)) goto done10;
    input = load<U32>(6280060u, 0);
    if (!input) goto done10;
    freeblock(input);
done10:;
    if (!(U32(load<U8>(6280024u, 0)) & 1u)) goto done11;
    input = load<U32>(6280016u, 0);
    if (!input) goto done11;
    freeblock(input);
done11:;
    if (!load<U8>(6279756u, 0)) goto done12;
    input = load<U32>(6279752u, 0);
    if (input == 4294967295u) goto done12;
    releasepathid(input);
    store<U32>(6279752u, 0, 4294967295u);
done12:;
    if (!load<U8>(6279748u, 0)) goto done13;
    input = load<U32>(6279740u, 0);
    if (!input) goto done13;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done13;
    indirect371((input + 4u));
    freeblock(input);
done13:;
    if (!(U32(load<U8>(6279716u, 0)) & 1u)) goto done14;
    input = load<U32>(6279708u, 0);
    if (!input) goto done14;
    freeblock(input);
done14:;
    if (!(U32(load<U8>(6279640u, 0)) & 1u)) goto done15;
    input = load<U32>(6279632u, 0);
    if (!input) goto done15;
    freeblock(input);
done15:;
    if (!(U32(load<U8>(6279596u, 0)) & 1u)) goto done16;
    input = load<U32>(6279588u, 0);
    if (!input) goto done16;
    freeblock(input);
done16:;
    if (!load<U8>(6279328u, 0)) goto done17;
    input = load<U32>(6279324u, 0);
    if (input == 4294967295u) goto done17;
    releasepathid(input);
    store<U32>(6279324u, 0, 4294967295u);
done17:;
    if (!load<U8>(6279320u, 0)) goto done18;
    input = load<U32>(6279312u, 0);
    if (!input) goto done18;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done18;
    indirect371((input + 4u));
    freeblock(input);
done18:;
    if (!(U32(load<U8>(6279288u, 0)) & 1u)) goto done19;
    input = load<U32>(6279280u, 0);
    if (!input) goto done19;
    freeblock(input);
done19:;
    if (!(U32(load<U8>(6279212u, 0)) & 1u)) goto done20;
    input = load<U32>(6279204u, 0);
    if (!input) goto done20;
    freeblock(input);
done20:;
    if (!(U32(load<U8>(6279168u, 0)) & 1u)) goto done21;
    input = load<U32>(6279160u, 0);
    if (!input) goto done21;
    freeblock(input);
done21:;
    if (!load<U8>(6278900u, 0)) goto done22;
    input = load<U32>(6278896u, 0);
    if (input == 4294967295u) goto done22;
    releasepathid(input);
    store<U32>(6278896u, 0, 4294967295u);
done22:;
    if (!load<U8>(6278892u, 0)) goto done23;
    input = load<U32>(6278884u, 0);
    if (!input) goto done23;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done23;
    indirect371((input + 4u));
    freeblock(input);
done23:;
    if (!(U32(load<U8>(6278860u, 0)) & 1u)) goto done24;
    input = load<U32>(6278852u, 0);
    if (!input) goto done24;
    freeblock(input);
done24:;
    if (!(U32(load<U8>(6278784u, 0)) & 1u)) goto done25;
    input = load<U32>(6278776u, 0);
    if (!input) goto done25;
    freeblock(input);
done25:;
    if (!(U32(load<U8>(6278740u, 0)) & 1u)) goto done26;
    input = load<U32>(6278732u, 0);
    if (!input) goto done26;
    freeblock(input);
done26:;
    if (!load<U8>(6278472u, 0)) goto done27;
    input = load<U32>(6278468u, 0);
    if (input == 4294967295u) goto done27;
    releasepathid(input);
    store<U32>(6278468u, 0, 4294967295u);
done27:;
    if (!load<U8>(6278464u, 0)) goto done28;
    input = load<U32>(6278456u, 0);
    if (!input) goto done28;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done28;
    indirect371((input + 4u));
    freeblock(input);
done28:;
    if (!(U32(load<U8>(6278432u, 0)) & 1u)) goto done29;
    input = load<U32>(6278424u, 0);
    if (!input) goto done29;
    freeblock(input);
done29:;
    if (!(U32(load<U8>(6278356u, 0)) & 1u)) goto done30;
    input = load<U32>(6278348u, 0);
    if (!input) goto done30;
    freeblock(input);
done30:;
    if (!(U32(load<U8>(6278312u, 0)) & 1u)) goto done31;
    input = load<U32>(6278304u, 0);
    if (!input) goto done31;
    freeblock(input);
done31:;
}

// 原函式 3762
void owners3762(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6278004u, 0)) goto done2;
    input = load<U32>(6278000u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6278000u, 0, 4294967295u);
done2:;
    if (!load<U8>(6277996u, 0)) goto done3;
    input = load<U32>(6277988u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6277964u, 0)) & 1u)) goto done4;
    input = load<U32>(6277956u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6277888u, 0)) & 1u)) goto done5;
    input = load<U32>(6277880u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6277844u, 0)) & 1u)) goto done6;
    input = load<U32>(6277836u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 3768
void owners3768(U32 input) {
    store<U32>(input, 0, 4429784u);
    owners1044((input + 8u));
    freeblock(input);
}

// 原函式 3774
void owners3774(U32 input) {
    U32 word0;
    store<U32>(input, 0, 4429904u);
    if (S32(load<S8>(input, 1639)) < 0) {
        freeblock((load<U32>((input + 1628u), 0u)));
    }
    word0 = owners370((input + 968u));
    textview{input, 812}.release();
    textview{input, 764}.release();
    textview{input, 80}.release();
    textview{input, 32}.release();
    freeblock(input);
}

// 原函式 3775
U32 owners3775(U32 input) {
    U32 word0;
    store<U32>(input, 0, 4429904u);
    if (S32(load<S8>(input, 1639)) < 0) {
        freeblock((load<U32>((input + 1628u), 0u)));
    }
    word0 = owners370((input + 968u));
    textview{input, 812}.release();
    textview{input, 764}.release();
    textview{input, 80}.release();
    textview{input, 32}.release();
    return input;
}

// 原函式 3783
void owners3783(U32 input) {
    if (load<U8>(input, 56)) {
        store<U32>(input, 44, 0u);
        freeblock(load<U32>(input, 52));
        store<U8>(input, 56, 0u);
    }
}

// 原函式 3784
void owners3784(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, word0;
    F32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    F32 value22 = 0, value23 = 0, value24 = 0, value25 = 0, value26 = 0, value27 = 0;
    F32 value28 = 0, value29 = 0, value30 = 0, value31 = 0, value32 = 0, value33 = 0;
    F32 value34 = 0, value35 = 0, real0, real1, real2, real3;
    F64 value36 = 0;
    frame = clientmem::pushframe(496);
    if (!load<U8>(arg1, 56)) {
        owners2139((frame + 64u), (arg1 + 4u), arg2);
        value4 = U32(load<U8>(arg1, 56));
        value3 = arg1 + 20u;
        store<U64>(value3, 16, load<U64>(frame, 80));
        store<U64>(value3, 8, load<U64>(frame, 72));
        store<U64>(value3, 0, load<U64>(frame, 64));
        if (value4) {
            if (value3 == (frame + 64u)) {
                word0 = load<U32>(arg1, 52);
                goto done3;
            }
            store<U32>(arg1, 44, 0u);
            freeblock(load<U32>(arg1, 52));
            store<U32>(arg1, 44, load<U32>(frame, 88));
            store<U32>(arg1, 48, load<U32>(frame, 92));
            store<U32>(arg1, 52, load<U32>(frame, 96));
            store<U64>(frame, 92, 0ull);
            word0 = 0u;
            goto done3;
        }
        store<U32>(arg1, 44, load<U32>(frame, 88));
        store<U32>(arg1, 48, load<U32>(frame, 92));
        store<U32>(arg1, 52, load<U32>(frame, 96));
        store<U64>(frame, 92, 0ull);
        store<U8>(arg1, 56, 1u);
        word0 = 0u;
    done3:;
        value3 = word0;
        store<U32>(frame, 88, 0u);
        freeblock(value3);
    }
    value6 = load<U32>(arg2, 24);
    store<U64>(frame, 24, load<U64>(value6, 16));
    store<U64>(frame, 16, load<U64>(value6, 8));
    store<U64>(frame, 8, load<U64>(value6, 0));
    value3 = load<U32>(arg1, 4);
    if (!value3) goto branch6;
    value4 = load<U32>(arg1, 12);
    value12 = value4 + (value3 * 744u);
    value30 = load<F32>(arg1, 24);
    value31 = value30 * 0.5f;
    value8 = 4294967295u;
repeat7:;
    ++value8;
    value3 = load<U32>(arg1, 52) + (value8 * 40u);
    value9 = value3;
    word0 = value9;
    switch ((load<U32>(arg1, 16) - 1u)) {
        case 0: goto done10;
        case 1: goto done9;
        default: goto done11;
    }
done11:;
    value16 = load<F32>(value3, 20);
    real0 = 0.0f;
    goto done8;
done10:;
    value16 = load<F32>(value3, 20);
    real0 = value31 + (value16 * -0.5f);
    goto done8;
done9:;
    value16 = load<F32>(value3, 20);
    real0 = value30 - value16;
done8:;
    value23 = real0;
    value24 = load<F32>(arg2, 28);
    real0 = value24;
    value17 = load<F32>(value9, 16);
    value19 = load<F32>(value3, 0);
    real1 = U32(value17 < value19) ? value17 : value19;
    value19 = load<F32>(arg2, 44) + value25;
    real2 = value19;
    if (real0 > (real1 + real2)) goto done12;
    value32 = load<F32>(arg2, 36);
    if ((value24 + value32) < value19) goto done12;
    value20 = load<F32>(arg2, 32);
    real0 = value20;
    value26 = value23 + load<F32>(arg2, 48);
    real1 = value26;
    value18 = load<F32>(value3, 4);
    real3 = value18;
    if (real0 > (real1 + (U32(value16 < value18) ? value16 : real3))) goto done12;
    value33 = load<F32>(arg2, 40);
    if ((value20 + value33) < value26) goto done12;
    value36 = load<F64>(arg2, 16);
    value13 = load<U32>(arg2, 60);
    value3 = load<U32>(arg2, 24);
    value21 = load<F32>(value3, 20);
    value34 = value21 * 0.0f;
    value16 = load<F32>(value3, 4);
    value17 = load<F32>(value3, 12);
    value18 = value34 + ((value16 * 0.0f) + value17);
    store<F32>(value3, 12, value18);
    value27 = load<F32>(value3, 16);
    value35 = value27 * 0.0f;
    value22 = load<F32>(value3, 0);
    value28 = load<F32>(value3, 8);
    value29 = value35 + ((value22 * 0.0f) + value28);
    store<F32>(value3, 8, value29);
    value21 = value21 + ((value16 * value25) + (value23 * value17));
    store<F32>(value3, 20, value21);
    value27 = value27 + ((value22 * value25) + (value23 * value28));
    store<F32>(value3, 16, value27);
    value16 = value34 + (value16 + (value17 * 0.0f));
    store<F32>(value3, 4, value16);
    value17 = value35 + (value22 + (value28 * 0.0f));
    store<F32>(value3, 0, value17);
    store<U64>(frame, 48, load<U64>(value3, 16));
    store<U64>(frame, 40, load<U64>(value3, 8));
    store<U64>(frame, 32, load<U64>(value3, 0));
    store<U8>(value3, 48, 1u);
    value22 = value18 * 0.0f;
    store<F32>(value3, 20, (value21 + ((value16 * 5.0f) + value22)));
    value28 = value29 * 0.0f;
    store<F32>(value3, 16, (value27 + ((value17 * 5.0f) + value28)));
    value21 = value21 * 0.0f;
    store<F32>(value3, 12, (value21 + ((value16 * 0.0f) + value18)));
    value18 = value27 * 0.0f;
    store<F32>(value3, 8, (value18 + ((value17 * 0.0f) + value29)));
    store<F32>(value3, 4, (value21 + (value16 + value22)));
    store<F32>(value3, 0, (value18 + (value17 + value28)));
    value10 = value4 + 24u;
    value11 = U32(load<U8>(value4, 658));
    value7 = U32(load<U8>(value4, 657));
    value14 = U32(load<U8>(value4, 656));
    word0 = load<U32>(value4, 472);
    if (word0 != load<U32>(5438104u, 0)) goto done13;
    if (!load<U8>(value4, 464)) {
        if (!load<U32>(value4, 536)) goto done13;
    }
    word0 = load<U32>(value4, 660);
    store<U32>(word0, 36, load<U32>(value4, 668));
done13:;
    value5 = frame + 64u;
    owners418(value5, value3, 0.0f, 0.0f, 100.0f, 30.0f);
    store<U8>(value4, 652, 1u);
    owners426(value10, value5);
    if (!load<U8>(frame, 492)) goto done15;
    value5 = load<U32>(frame, 488);
    if (value5 == 4294967295u) goto done15;
    releasepathid(value5);
    store<U32>(frame, 488, 4294967295u);
done15:;
    if (!load<U8>(frame, 484)) goto done16;
    value5 = load<U32>(frame, 476);
    if (!value5) goto done16;
    value15 = load<U32>(value5, 0);
    store<U32>(value5, 0, (value15 - 1u));
    if (value15 != 1u) goto done16;
    indirect371((value5 + 4u));
    freeblock(value5);
done16:;
    if (!(U32(load<U8>(frame, 452)) & 1u)) goto done17;
    value5 = load<U32>(frame, 444);
    if (!value5) goto done17;
    freeblock(value5);
done17:;
    if (!(U32(load<U8>(frame, 376)) & 1u)) goto done18;
    value5 = load<U32>(frame, 368);
    if (!value5) goto done18;
    freeblock(value5);
done18:;
    value16 = value26 + 0.0f;
    value17 = value19 + 5.0f;
    if (!(U32(load<U8>(frame, 332)) & 1u)) goto done19;
    value5 = load<U32>(frame, 324);
    if (!value5) goto done19;
    freeblock(value5);
done19:;
    store<U8>(frame, 57, value7);
    store<U8>(frame, 56, value14);
    store<U8>(frame, 58, value11);
    value5 = load<U32>(value4, 684);
    word0 = load<U32>(value4, 676);
    value7 = load<U32>(word0, 32);
    store<U8>(frame, 6, value11);
    store<U16>(frame, 4, U32(load<U16>(frame, 56)));
    owners470(value3, value10, (frame + 4u), 4.0f, 4.0f, 0.0f, 0.0f, 100.0f, 30.0f, 0u, U32(value5 == value7));
    store<U32>(frame, 124, value13);
    store<F32>(frame, 112, value16);
    store<F32>(frame, 108, value17);
    store<F32>(frame, 104, value33);
    store<F32>(frame, 100, value32);
    store<F32>(frame, 96, value20);
    store<F32>(frame, 92, value24);
    store<U32>(frame, 88, value3);
    store<F64>(frame, 80, value36);
    store<U64>(frame, 116, 4751297607996276736ull);
    store<U64>(frame, 72, 4751297607996276736ull);
    store<U64>(frame, 64, 4751297607996276736ull);
    recordwriters535((value4 + 688u), (frame + 64u));
    store<U64>(value3, 16, load<U64>(frame, 48));
    store<U64>(value3, 8, load<U64>(frame, 40));
    store<U64>(value3, 0, load<U64>(frame, 32));
    store<U8>(value3, 48, 1u);
    value3 = load<U32>(arg2, 24);
    store<U8>(value3, 48, 1u);
    value20 = load<F32>(value3, 16);
    value16 = load<F32>(value3, 0);
    value26 = -value25;
    value17 = load<F32>(value3, 8);
    store<F32>(value3, 16, (value20 + ((value16 * value26) - (value17 * value23))));
    value18 = load<F32>(value3, 20);
    value22 = value18 * 0.0f;
    value24 = load<F32>(value3, 4);
    value19 = load<F32>(value3, 12);
    store<F32>(value3, 12, (value22 + ((value24 * 0.0f) + value19)));
    value20 = value20 * 0.0f;
    store<F32>(value3, 8, (value20 + (value17 + (value16 * 0.0f))));
    store<F32>(value3, 0, (value20 + (value16 + (value17 * 0.0f))));
    store<F32>(value3, 20, (value18 + ((value24 * value26) - (value19 * value23))));
    store<F32>(value3, 4, (value22 + (value24 + (value19 * 0.0f))));
    value17 = load<F32>(value9, 16);
done12:;
    value25 = value17 + value25;
    value4 = value4 + 744u;
    if (value4 != value12) goto repeat7;
branch6:;
    store<U64>(value6, 0, load<U64>(frame, 8));
    store<U64>(value6, 16, load<U64>(frame, 24));
    store<U64>(value6, 8, load<U64>(frame, 16));
    store<U8>(value6, 48, 1u);
    clientmem::popframe(frame, 496);
}

// 原函式 3785
void owners3785(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, word0;
    frame = clientmem::pushframe(48);
    value4 = arg2 + 20u;
    if (!load<U8>(arg2, 56)) {
        owners2139((frame + 8u), (arg2 + 4u), arg3);
        arg3 = U32(load<U8>(arg2, 56));
        store<U64>(value4, 16, load<U64>(frame, 24));
        store<U64>(value4, 8, load<U64>(frame, 16));
        store<U64>(value4, 0, load<U64>(frame, 8));
        if (arg3) {
            if (value4 == (frame + 8u)) {
                word0 = load<U32>(arg2, 52);
                goto done3;
            }
            store<U32>(arg2, 44, 0u);
            freeblock(load<U32>(arg2, 52));
            store<U32>(arg2, 44, load<U32>(frame, 32));
            store<U32>(arg2, 48, load<U32>(frame, 36));
            store<U32>(arg2, 52, load<U32>(frame, 40));
            store<U64>(frame, 36, 0ull);
            word0 = 0u;
            goto done3;
        }
        store<U32>(arg2, 44, load<U32>(frame, 32));
        store<U32>(arg2, 48, load<U32>(frame, 36));
        store<U32>(arg2, 52, load<U32>(frame, 40));
        store<U64>(frame, 36, 0ull);
        store<U8>(arg2, 56, 1u);
        word0 = 0u;
    done3:;
        arg3 = word0;
        store<U32>(frame, 32, 0u);
        freeblock(arg3);
    }
    store<U64>(arg1, 0, load<U64>(value4, 0));
    store<U64>(arg1, 16, load<U64>(value4, 16));
    store<U64>(arg1, 8, load<U64>(value4, 8));
    clientmem::popframe(frame, 48);
}

// 原函式 3786
void owners3786(U32 input) {
    store<U32>(input, 0, 4429988u);
    if (load<U8>(input, 56)) {
        store<U32>(input, 44, 0u);
        freeblock(load<U32>(input, 52));
    }
    indirect829((input + 4u));
    freeblock(load<U32>(input, 12));
    freeblock(input);
}

// 原函式 3787
U32 owners3787(U32 input) {
    store<U32>(input, 0, 4429988u);
    if (load<U8>(input, 56)) {
        store<U32>(input, 44, 0u);
        freeblock(load<U32>(input, 52));
    }
    indirect829((input + 4u));
    freeblock(load<U32>(input, 12));
    return input;
}

// 原函式 3809
void owners3809(U32 input) {
    store<U32>(input, 0, 4553572u);
    owners886((input + 8u));
    freeblock(input);
}

// 原函式 3813
void owners3813(U32 input) {
    store<U32>(input, 0, 4552376u);
    textview{input, 40}.release();
    freeblock(input);
}

// 原函式 3814
U32 owners3814(U32 input) {
    store<U32>(input, 0, 4552376u);
    textview{input, 40}.release();
    return input;
}

// 原函式 3819
void owners3819(U32 input) {
    U32 value1 = 0, word0;
    store<U32>(input, 0, 4552404u);
    if (S32(load<S8>(input, 2999)) < 0) {
        freeblock((load<U32>((input + 2988u), 0u)));
    }
    word0 = owners370((input + 2312u));
    value1 = input + 200u;
    store<U32>(value1, 0, 4428312u);
    word0 = owners370((input + 1640u));
    word0 = owners370((input + 984u));
    word0 = owners370(value1);
    textview{input, 68}.release();
    freeblock(input);
}

// 原函式 3821
U32 owners3821(U32 input) {
    U32 value1 = 0, word0;
    store<U32>(input, 0, 4552404u);
    if (S32(load<S8>(input, 2999)) < 0) {
        freeblock((load<U32>((input + 2988u), 0u)));
    }
    word0 = owners370((input + 2312u));
    value1 = input + 200u;
    store<U32>(value1, 0, 4428312u);
    word0 = owners370((input + 1640u));
    word0 = owners370((input + 984u));
    word0 = owners370(value1);
    textview{input, 68}.release();
    return input;
}

// 原函式 3822
void owners3822(U32 input) {
    store<U32>(6474724u, 0, 0u);
    freeblock(load<U32>(6474732u, 0));
    store<U32>(6474712u, 0, 0u);
    freeblock(load<U32>(6474720u, 0));
    store<U32>(6474700u, 0, 0u);
    freeblock(load<U32>(6474708u, 0));
    store<U32>(6474688u, 0, 0u);
    freeblock(load<U32>(6474696u, 0));
    store<U32>(6474676u, 0, 0u);
    freeblock(load<U32>(6474684u, 0));
    store<U32>(6474664u, 0, 0u);
    freeblock(load<U32>(6474672u, 0));
    store<U32>(6474652u, 0, 0u);
    freeblock(load<U32>(6474660u, 0));
    store<U32>(6474640u, 0, 0u);
    freeblock(load<U32>(6474648u, 0));
    store<U32>(6474628u, 0, 0u);
    freeblock(load<U32>(6474636u, 0));
    store<U32>(6474616u, 0, 0u);
    freeblock(load<U32>(6474624u, 0));
}

// 原函式 3825
void owners3825(U32 input) {
    U32 word0;
    store<U32>(5399344u, 0, 4429904u);
    textview{5400972u}.release();
    word0 = owners370(5400312u);
    textview{5400156u}.release();
    textview{5400108u}.release();
    textview{5399424u}.release();
    textview{5399376u}.release();
}

// 原函式 3834
void owners3834(U32 input) {
    textview{5349712u}.release();
}

// 原函式 3835
void owners3835(U32 input) {
    U32 word0;
    indirect830(5341168u);
    textview{5340936u}.release();
    word0 = owners370(5340272u);
    textview{5340220u}.release();
    textview{5340172u}.release();
    word0 = owners370(5339512u);
    word0 = owners370(5338824u);
}

// 原函式 3838
void owners3838(U32 input) {
    U32 word0;
    store<U32>(5666824u, 0, 4428312u);
    word0 = owners370(5668264u);
    word0 = owners370(5667608u);
    word0 = owners370(5666824u);
    textview{5666552u}.release();
    word0 = owners370(5665784u);
    textview{5665736u}.release();
    word0 = owners370(5665064u);
}

// 原函式 3839
void owners3839(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    if (load<U8>(5665040u, 0)) {
        store<U32>(5665028u, 0, 0u);
        freeblock(load<U32>(5665036u, 0));
    }
    input = load<U32>(5664996u, 0);
    value1 = load<U32>(5664988u, 0);
    if (value1) {
        value4 = input + (value1 * 268u);
        do {
            if (load<U8>(input, 104)) {
                store<U32>(input, 92, 0u);
                freeblock(load<U32>(input, 100));
            }
            value1 = load<U32>(input, 60);
            value2 = load<U32>(input, 52);
            if (value2) {
                value5 = value1 + (value2 << 5);
                do {
                    value2 = load<U32>(value1, 28);
                    value3 = load<U32>(value1, 20);
                    if (value3) {
                        value3 = value2 + (value3 * 48u);
                        do {
                            if (!(S32(load<S8>(value2, 31)) < 0)) goto branch10;
                            freeblock(load<U32>(value2, 20));
                        branch10:;
                            value2 = value2 + 48u;
                            word0 = value2;
                        } while (word0 != value3);
                        value2 = load<U32>(value1, 28);
                    }
                    store<U32>(value1, 20, 0u);
                    freeblock(value2);
                    textview{value1, 4}.release();
                    value1 = value1 + 32u;
                    word0 = value1;
                } while (word0 != value5);
                value1 = load<U32>(input, 60);
            }
            store<U32>(input, 52, 0u);
            freeblock(value1);
            textview{input, 20}.release();
            input = input + 268u;
            word0 = input;
        } while (word0 != value4);
        input = load<U32>(5664996u, 0);
    }
    store<U32>(5664988u, 0, 0u);
    freeblock(input);
}

// 原函式 3847
void owners3847(U32 input) {
    U32 value1 = 0, word0;
    store<U32>(5743064u, 0, 4428312u);
    store<U32>(5742408u, 0, 443532u);
    word0 = owners370(5744504u);
    word0 = owners370(5743848u);
    word0 = owners370(5743064u);
    input = load<U32>(5743060u, 0);
    value1 = load<U32>(5743052u, 0);
    if (value1) {
        value1 = input + (value1 * 52u);
        do {
            textview{input, 20}.release();
            input = input + 52u;
            word0 = input;
        } while (word0 != value1);
        input = load<U32>(5743060u, 0);
    }
    store<U32>(5743052u, 0, 0u);
    freeblock(input);
    word0 = owners370(5742408u);
}

// 原函式 3848
void owners3848(U32 input) {
    U32 value1 = 0, word0;
    store<U32>(5740240u, 0, 4428312u);
    store<U32>(5739584u, 0, 443532u);
    word0 = owners370(5741680u);
    word0 = owners370(5741024u);
    word0 = owners370(5740240u);
    input = load<U32>(5740236u, 0);
    value1 = load<U32>(5740228u, 0);
    if (value1) {
        value1 = input + (value1 * 52u);
        do {
            textview{input, 20}.release();
            input = input + 52u;
            word0 = input;
        } while (word0 != value1);
        input = load<U32>(5740236u, 0);
    }
    store<U32>(5740228u, 0, 0u);
    freeblock(input);
    word0 = owners370(5739584u);
}

// 原函式 3850
void owners3850(U32 input) {
    store<U32>(5739556u, 0, 0u);
    freeblock(load<U32>(5739564u, 0));
}

// 原函式 3851
void owners3851(U32 input) {
    U32 value1 = 0, word0;
    store<U32>(5737400u, 0, 4428312u);
    store<U32>(5736744u, 0, 443532u);
    word0 = owners370(5738840u);
    word0 = owners370(5738184u);
    word0 = owners370(5737400u);
    input = load<U32>(5737396u, 0);
    value1 = load<U32>(5737388u, 0);
    if (value1) {
        value1 = input + (value1 * 52u);
        do {
            textview{input, 20}.release();
            input = input + 52u;
            word0 = input;
        } while (word0 != value1);
        input = load<U32>(5737396u, 0);
    }
    store<U32>(5737388u, 0, 0u);
    freeblock(input);
    word0 = owners370(5736744u);
}

// 原函式 3857
void owners3857(U32 input) {
    store<U32>(input, 0, 4552624u);
    textview{input, 28}.release();
    freeblock(input);
}

// 原函式 3858
U32 owners3858(U32 input) {
    store<U32>(input, 0, 4552624u);
    textview{input, 28}.release();
    return input;
}

// 原函式 3861
void owners3861(U32 input) {
    textview{6245688u}.release();
}

// 原函式 3862
void owners3862(U32 input) {
    textview{6245636u}.release();
}

// 原函式 3867
void owners3867(U32 input) {
    U32 word0;
    word0 = owners370(5731512u);
    textview{5731464u}.release();
}

// 原函式 3868
void owners3868(U32 input) {
    U32 word0;
    store<U32>(5728000u, 0, 4552404u);
    textview{5730988u}.release();
    word0 = owners370(5730312u);
    store<U32>(5728200u, 0, 4428312u);
    word0 = owners370(5729640u);
    word0 = owners370(5728984u);
    word0 = owners370(5728200u);
    textview{5728068u}.release();
}

// 原函式 3872
void owners3872(U32 input) {
    U32 word0;
    word0 = owners370(6234408u);
    textview{6234360u}.release();
}

// 原函式 3873
void owners3873(U32 input) {
    U32 word0;
    textview{6233856u}.release();
    word0 = owners370(6233192u);
    textview{6233128u}.release();
    word0 = owners370(6232464u);
    textview{6232408u}.release();
    textview{6232356u}.release();
    word0 = owners370(6231696u);
    word0 = owners370(6231016u);
}

// 原函式 3876
void owners3876(U32 input) {
    U32 word0;
    textview{6224312u}.release();
    word0 = owners370(6223648u);
}

// 原函式 3877
void owners3877(U32 input) {
    U32 value1 = 0, word0;
    input = load<U32>(6223608u, 0);
    value1 = load<U32>(6223600u, 0);
    if (value1) {
        value1 = input + (value1 * 48u);
        do {
            textview{input, 20}.release();
            input = input + 48u;
            word0 = input;
        } while (word0 != value1);
        input = load<U32>(6223608u, 0);
    }
    store<U32>(6223600u, 0, 0u);
    freeblock(input);
    textview{6223584u}.release();
}

// 原函式 3878
void owners3878(U32 input) {
    U32 value1 = 0, word0;
    value1 = load<U8>(5990736u, 0);
    if (value1) {
        input = 5990744u;
        value1 = (value1 * 2288u) + 5990744u;
        do {
            textview{input, 1776}.release();
            word0 = owners370((input + 1104u));
            textview{input, 920}.release();
            word0 = owners370((input + 248u));
            textview{input, 180}.release();
            textview{input, 120}.release();
            textview{input, 64}.release();
            input = input + 2288u;
            word0 = input;
        } while (word0 != value1);
    }
    store<U8>(5990736u, 0, 0u);
}

// 原函式 3879
void owners3879(U32 input) {
    textview{5990704u}.release();
}

// 原函式 3880
void owners3880(U32 input) {
    textview{5990652u}.release();
}

// 原函式 3881
void owners3881(U32 input) {
    textview{5990600u}.release();
}

// 原函式 3883
void owners3883(U32 input) {
    U32 word0;
    textview{5310008u}.release();
    word0 = owners370(5309344u);
    word0 = owners370(5308664u);
}

// 原函式 3887
void owners3887(U32 input) {
    U32 word0;
    word0 = owners370(5221976u);
    textview{5221928u}.release();
}

// 原函式 3889
void owners3889(U32 input) {
    U32 word0;
    store<U32>(5734080u, 0, 4428312u);
    word0 = owners370(5735520u);
    word0 = owners370(5734864u);
    word0 = owners370(5734080u);
    word0 = owners370(5733248u);
    textview{5733200u}.release();
}

// 原函式 3890
void owners3890(U32 input) {
    if (load<U8>(5733148u, 0)) {
        store<U32>(5733136u, 0, 0u);
        freeblock(load<U32>(5733144u, 0));
    }
    if (load<U32>(5733104u, 0)) {
        owners2081(load<U32>(5733096u, 0));
    }
    store<U32>(5733100u, 0, 4552608u);
    store<U32>(5733096u, 0, 4552608u);
    store<U32>(5733104u, 0, 0u);
}

// 原函式 3895
void owners3895(U32 input) {
    U32 word0;
    textview{5688856u}.release();
    word0 = owners370(5688176u);
    textview{5688120u}.release();
}

// 原函式 3896
void owners3896(U32 input) {
    U32 word0;
    word0 = owners370(5687360u);
    textview{5687312u}.release();
}

// 原函式 3899
void owners3899(U32 input) {
    U32 value1 = 0, word0;
    value1 = load<U8>(5684276u, 0);
    if (value1) {
        input = 5684280u;
        value1 = (value1 << 8) + 5684280u;
        do {
            store<U32>(input, 132, 0u);
            freeblock(load<U32>(input, 140));
            if (load<U8>(input, 128)) {
                store<U32>(input, 116, 0u);
                freeblock(load<U32>(input, 124));
            }
            if (load<U32>(input, 80)) {
                owners2065(load<U32>(input, 72));
            }
            store<U32>(input, 76, 4521304u);
            store<U32>(input, 72, 4521304u);
            store<U32>(input, 80, 0u);
            textview{input, 36}.release();
            input = input + 256u;
            word0 = input;
        } while (word0 != value1);
    }
    store<U8>(5684276u, 0, 0u);
}

// 原函式 3900
void owners3900(U32 input) {
    store<U32>(5684260u, 0, 0u);
    freeblock(load<U32>(5684268u, 0));
    if (load<U8>(5684256u, 0)) {
        store<U32>(5684244u, 0, 0u);
        freeblock(load<U32>(5684252u, 0));
    }
    if (load<U32>(5684208u, 0)) {
        owners2066(load<U32>(5684200u, 0));
    }
    store<U32>(5684204u, 0, 4521312u);
    store<U32>(5684200u, 0, 4521312u);
    store<U32>(5684208u, 0, 0u);
}

// 原函式 3904
void owners3904(U32 input) {
    U32 value1 = 0, word0;
    input = load<U32>(5189052u, 0);
    value1 = load<U32>(5189044u, 0);
    if (value1) {
        value1 = input + (value1 * 384u);
        do {
            input = indirect908(input) + 384u;
            word0 = input;
        } while (word0 != value1);
        input = load<U32>(5189052u, 0);
    }
    store<U32>(5189044u, 0, 0u);
    freeblock(input);
}

// 原函式 3907
void owners3907(U32 input) {
    U32 word0;
    word0 = owners370(4655952u);
    textview{4655904u}.release();
}

// 原函式 3909
void owners3909(U32 input) {
    textview{5702884u}.release();
}

// 原函式 3914
void owners3914(U32 input) {
    textview{5456784u}.release();
    textview{5456712u}.release();
    textview{5456640u}.release();
    textview{5456436u}.release();
}

// 原函式 3918
void owners3918(U32 input) {
    textview{5455716u}.release();
}

// 原函式 3924
void owners3924(U32 input) {
    U32 word0;
    textview{5664656u}.release();
    word0 = owners370(5663992u);
    textview{5663944u}.release();
    textview{5663892u}.release();
    word0 = owners370(5663232u);
}

// 原函式 3927
void owners3927(U32 input) {
    textview{5777140u}.release();
}

// 原函式 3929
void owners3929(U32 input) {
    textview{5775984u}.release();
}

// 原函式 3930
void owners3930(U32 input) {
    textview{5775932u}.release();
}

// 原函式 3931
void owners3931(U32 input) {
    textview{5776872u}.release();
}

// 原函式 3932
void owners3932(U32 input) {
    textview{5776820u}.release();
}

// 原函式 3933
void owners3933(U32 input) {
    textview{5776768u}.release();
}

// 原函式 3935
void owners3935(U32 input) {
    store<U32>(5776728u, 0, 0u);
    freeblock(load<U32>(5776736u, 0));
}

// 原函式 3936
void owners3936(U32 input) {
    textview{5776696u}.release();
}

// 原函式 3938
void owners3938(U32 input) {
    owners606(5185472u);
    textview{5184836u}.release();
    textview{5184776u}.release();
}

// 原函式 3941
void owners3941(U32 input) {
    U32 value1 = 0, word0;
    value1 = 5175000u;
    do {
        input = value1;
        value1 = input - 2128u;
        if (!U32(load<U8>((value1 + 2120u), 0u))) goto done3;
        word0 = owners370((input - 1336u));
        word0 = owners370((input - 1984u));
        if (S32(U32(load<S8>((input - 2065u), 0u))) >= 0) goto done3;
        freeblock((load<U32>((input - 2076u), 0u)));
    done3:;
    } while (value1 != 4706840u);
}

// 原函式 3942
void owners3942(U32 input) {
    textview{4706800u}.release();
}

// 原函式 3943
void owners3943(U32 input) {
    textview{4706748u}.release();
}

// 原函式 3944
void owners3944(U32 input) {
    textview{4706696u}.release();
}

// 原函式 3945
void owners3945(U32 input) {
    textview{4706644u}.release();
}

// 原函式 3946
void owners3946(U32 input) {
    textview{4706592u}.release();
}

// 原函式 3947
void owners3947(U32 input) {
    textview{4706540u}.release();
}

// 原函式 3948
void owners3948(U32 input) {
    textview{4706488u}.release();
}

// 原函式 3949
void owners3949(U32 input) {
    textview{4706436u}.release();
}

// 原函式 3950
void owners3950(U32 input) {
    textview{4706384u}.release();
}

// 原函式 3952
void owners3952(U32 input) {
    U32 word0;
    input = 4706128u;
    do {
        if (S32(U32(load<S8>((input - 17u), 0u))) < 0) {
            freeblock((load<U32>((input - 28u), 0u)));
        }
        input = input - 48u;
        word0 = input;
    } while (word0 != 4695568u);
}

// 原函式 3953
void owners3953(U32 input) {
    U32 word0;
    input = 4695552u;
    do {
        if (S32(U32(load<S8>((input - 17u), 0u))) < 0) {
            freeblock((load<U32>((input - 28u), 0u)));
        }
        input = input - 48u;
        word0 = input;
    } while (word0 != 4684992u);
}

// 原函式 3954
void owners3954(U32 input) {
    U32 word0;
    input = 4684976u;
    do {
        if (S32(U32(load<S8>((input - 17u), 0u))) < 0) {
            freeblock((load<U32>((input - 28u), 0u)));
        }
        input = input - 48u;
        word0 = input;
    } while (word0 != 4674416u);
}

// 原函式 3955
void owners3955(U32 input) {
    U32 word0;
    input = 4674400u;
    do {
        if (S32(U32(load<S8>((input - 17u), 0u))) < 0) {
            freeblock((load<U32>((input - 28u), 0u)));
        }
        input = input - 48u;
        word0 = input;
    } while (word0 != 4663840u);
}

// 原函式 3956
void owners3956(U32 input) {
    textview{5704500u}.release();
}

// 原函式 3957
void owners3957(U32 input) {
    textview{5775876u}.release();
}

// 原函式 3958
void owners3958(U32 input) {
    textview{5775824u}.release();
}

// 原函式 3959
void owners3959(U32 input) {
    store<U32>(5736388u, 0, 4552624u);
    textview{5736416u}.release();
}

// 原函式 3960
void owners3960(U32 input) {
    textview{5736356u}.release();
}

// 原函式 3962
void owners3962(U32 input) {
    textview{5716232u}.release();
}

// 原函式 3965
void owners3965(U32 input) {
    textview{5440192u}.release();
}

// 原函式 3968
void owners3968(U32 input) {
    textview{5707720u}.release();
    textview{5707668u}.release();
    textview{5707616u}.release();
    textview{5707568u}.release();
}

// 原函式 3971
void owners3971(U32 input) {
    U32 value1 = 0, value2 = 0, word0;
    value2 = load<U32>(5189032u, 0);
    if (value2) {
        value1 = load<U32>(5189020u, 0);
        input = 0u;
        do {
            if (S32(U32(load<S8>((input + value1), 0u))) >= 0) {
                indirect766(((load<U32>(5189024u, 0) + (input * 44u)) + 40u), 0u);
                value2 = load<U32>(5189032u, 0);
                value1 = load<U32>(5189020u, 0);
            }
            ++input;
            word0 = input;
        } while (word0 != value2);
        freeblock(value1);
        store<U64>(5189024u, 0, 0ull);
        store<U32>(5189020u, 0, 4428656u);
        store<U32>(5189040u, 0, 0u);
        store<U32>(5189032u, 0, 0u);
    }
}

// 原函式 3974
U32 owners3974(U32 input) {
    input = newblock(8u);
    store<U32>(input, 0, 4553960u);
    return input;
}

// 原函式 3977
U32 owners3977(U32 input) {
    input = newblock(8u);
    store<U32>(input, 0, 4553996u);
    return input;
}

// 原函式 3978
void owners3978(U32 input) {
    U32 value1 = 0, value2 = 0, word0;
    input = load<U32>(6363980u, 0);
    if (input) {
        value2 = load<U32>(6363984u, 0);
        word0 = value2;
        value1 = input;
        if (word0 != value1) {
            do {
                value1 = value2 - 12u;
                if (S32(U32(load<S8>((value2 - 1u), 0u))) < 0) {
                    freeblock(load<U32>(value1, 0));
                }
                value2 = value1;
                word0 = value2;
            } while (word0 != input);
            value1 = load<U32>(6363980u, 0);
        }
        store<U32>(6363984u, 0, input);
        freeblock(value1);
    }
}

// 原函式 3988
void owners3988(U32 input) {
    textview{5402280u}.release();
    textview{5402232u}.release();
    textview{5402184u}.release();
    textview{5402136u}.release();
    textview{5402088u}.release();
    textview{5402040u}.release();
    textview{5401992u}.release();
    textview{5401944u}.release();
    textview{5401896u}.release();
    textview{5401848u}.release();
    textview{5401800u}.release();
    textview{5401752u}.release();
    textview{5401704u}.release();
    textview{5401656u}.release();
    textview{5401608u}.release();
    textview{5401560u}.release();
    textview{5401512u}.release();
}

// 原函式 4000
void owners4000(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5435944u, 0)) goto done2;
    input = load<U32>(5435940u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5435940u, 0, 4294967295u);
done2:;
    if (!load<U8>(5435936u, 0)) goto done3;
    input = load<U32>(5435928u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5435904u, 0)) & 1u)) goto done4;
    input = load<U32>(5435896u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5435828u, 0)) & 1u)) goto done5;
    input = load<U32>(5435820u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5435784u, 0)) & 1u)) goto done6;
    input = load<U32>(5435776u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 4011
void owners4011(U32 input) {
    U32 word0;
    word0 = owners370(4644152u);
    textview{4644112u}.release();
}

// 原函式 4012
void owners4012(U32 input) {
    if (load<U8>(4644072u, 0)) {
        store<U32>(4644060u, 0, 0u);
        freeblock(load<U32>(4644068u, 0));
    }
    if (load<U32>(4644028u, 0)) {
        owners2270(load<U32>(4644020u, 0));
    }
    store<U32>(4644024u, 0, 4428296u);
    store<U32>(4644020u, 0, 4428296u);
    store<U32>(4644028u, 0, 0u);
}

// 原函式 4017
U32 owners4017(U32 input) {
    input = newblock(8u);
    store<U32>(input, 0, 4428080u);
    return input;
}

// 原函式 4020
U32 owners4020(U32 input) {
    const U32 allocatedblock = newblock(8u);
    store<U32>(allocatedblock, 0, 4428116u);
    store<U32>(allocatedblock, 4, load<U32>(input, 4));
    return allocatedblock;
}

// 原函式 4022
U32 owners4022(U32 input) {
    input = newblock(8u);
    store<U32>(input, 0, 4428152u);
    return input;
}

// 原函式 4023
void owners4023(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    value2 = load<U32>(input, 4);
    word0 = !textview{value2, 120}.size();
    if (!(!word0)) {
        store<U16>(value2, 132, 1u);
        goto done2;
    }
    indirect1224(value2);
done2:;
    value3 = load<U32>(value2, 140);
    word0 = value3;
    if (!word0) goto done4;
    value1 = load<U32>(value2, 148);
    value3 = value1 + (value3 << 2);
    input = load<U32>(input, 8);
    do {
        if (input == load<U32>(value1, 0)) {
            owners2278((value2 + 152u), value1);
            input = value1 + 4u;
            word0 = input;
            value3 = load<U32>(value2, 148);
            value4 = load<U32>(value2, 140);
            value5 = value3 + (value4 << 2);
            if (word0 != value5) {
                do {
                    value4 = load<U32>(value1, 4);
                    store<U32>(value1, 4, 0u);
                    value3 = load<U32>(value1, 0);
                    store<U32>(value1, 0, value4);
                    if (value3) {
                        freeblock(indirect681(value3));
                    }
                    value1 = input;
                    input = value1 + 4u;
                    word0 = input;
                } while (word0 != value5);
                value4 = load<U32>(value2, 140);
                value3 = load<U32>(value2, 148);
            }
            input = value4 - 1u;
            store<U32>(value2, 140, input);
            value1 = value3 + (input << 2);
            input = load<U32>(value1, 0);
            store<U32>(value1, 0, 0u);
            if (!input) goto done4;
            freeblock(indirect681(input));
            return;
        }
        value1 = value1 + 4u;
        word0 = value1;
    } while (word0 != value3);
done4:;
}

// 原函式 4026
U32 owners4026(U32 input) {
    const U32 allocatedblock = newblock(12u);
    store<U32>(allocatedblock, 0, 4428188u);
    store<U64>(allocatedblock, 4, load<U64>(input, 4));
    return allocatedblock;
}

// 原函式 4029
U32 owners4029(U32 input) {
    const U32 allocatedblock = newblock(8u);
    store<U32>(allocatedblock, 4, load<U32>(input, 4));
    store<U32>(allocatedblock, 0, 4556876u);
    return allocatedblock;
}

// 原函式 4034
U32 owners4034(U32 input) {
    const U32 allocatedblock = newblock(8u);
    store<U32>(allocatedblock, 4, load<U32>(input, 4));
    store<U32>(allocatedblock, 0, 4556912u);
    return allocatedblock;
}

// 原函式 4037
void owners4037(U32 input) {
    if (!load<U8>(4655652u, 0)) goto done2;
    textview{4655640u}.release();
    textview{4655628u}.release();
    textview{4655616u}.release();
    textview{4655604u}.release();
done2:;
}

// 原函式 4039
U32 owners4039(U32 input) {
    const U32 allocatedblock = newblock(8u);
    store<U32>(allocatedblock, 4, load<U32>(input, 4));
    store<U32>(allocatedblock, 0, 4557028u);
    return allocatedblock;
}

// 原函式 4042
U32 owners4042(U32 input) {
    const U32 allocatedblock = newblock(8u);
    store<U32>(allocatedblock, 4, load<U32>(input, 4));
    store<U32>(allocatedblock, 0, 4557064u);
    return allocatedblock;
}

// 原函式 4701
void owners4701(U32 input) {
    textview{6235996u}.release();
}

// 原函式 5114
void owners5114(U32 input) {
    freeblock(indirect681(input));
}

// 原函式 5117
U32 owners5117(U32 input) {
    const U32 allocatedblock = newblock(8u);
    store<U32>(allocatedblock, 0, 4427936u);
    store<U32>(allocatedblock, 4, load<U32>(input, 4));
    return allocatedblock;
}

// 原函式 5120
U32 owners5120(U32 input) {
    const U32 allocatedblock = newblock(12u);
    store<U32>(allocatedblock, 0, 4427972u);
    store<U64>(allocatedblock, 4, load<U64>(input, 4));
    return allocatedblock;
}

// 原函式 5123
U32 owners5123(U32 input) {
    input = newblock(8u);
    store<U32>(input, 0, 4428008u);
    return input;
}

// 原函式 5124
void owners5124(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    value3 = load<U32>(input, 4);
    value2 = load<U32>(value3, 140);
    if (!value2) goto done2;
    value1 = load<U32>(value3, 148);
    value2 = value1 + (value2 << 2);
    input = load<U32>(input, 8);
    do {
        if (input == load<U32>(value1, 0)) {
            owners2278((value3 + 152u), value1);
            input = value1 + 4u;
            word0 = input;
            value2 = load<U32>(value3, 148);
            value4 = load<U32>(value3, 140);
            value5 = value2 + (value4 << 2);
            if (word0 != value5) {
                do {
                    value4 = load<U32>(value1, 4);
                    store<U32>(value1, 4, 0u);
                    value2 = load<U32>(value1, 0);
                    store<U32>(value1, 0, value4);
                    if (value2) {
                        freeblock(indirect681(value2));
                    }
                    value1 = input;
                    input = value1 + 4u;
                    word0 = input;
                } while (word0 != value5);
                value4 = load<U32>(value3, 140);
                value2 = load<U32>(value3, 148);
            }
            input = value4 - 1u;
            store<U32>(value3, 140, input);
            value1 = value2 + (input << 2);
            input = load<U32>(value1, 0);
            store<U32>(value1, 0, 0u);
            if (!input) goto done2;
            freeblock(indirect681(input));
            return;
        }
        value1 = value1 + 4u;
        word0 = value1;
    } while (word0 != value2);
done2:;
}

// 原函式 5126
U32 owners5126(U32 input) {
    const U32 allocatedblock = newblock(12u);
    store<U32>(allocatedblock, 0, 4428044u);
    store<U64>(allocatedblock, 4, load<U64>(input, 4));
    return allocatedblock;
}

// 原函式 5128
void owners5128(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 copydest;
    if (load<U32>(arg2, 0)) {
        store<U32>(arg2, 0, 0u);
    }
    arg1 = load<U32>(arg2, 8);
    word0 = arg1;
    value4 = load<U32>(arg2, 4);
    value5 = value4 + 1u;
    if (word0 >= value5) {
        arg1 = load<U32>(arg2, 12);
        goto done3;
    }
    arg1 = arg1 ? (arg1 << 1) : 64u;
    do {
        value3 = arg1;
        arg1 = value3 << 1;
    } while (value3 < value5);
    value6 = load<U32>(arg2, 12);
    arg1 = allocblock(value3);
    copydest = copymemory(arg1, value6, value4);
    freeblock(value6);
    store<U32>(arg2, 12, copydest);
    store<U32>(arg2, 8, value3);
done3:;
    store<U8>((arg1 + value4), 0u, arg3);
    store<U32>(arg2, 4, value5);
}

// 原函式 5134
void owners5134(U32 input) {
    freeblock(indirect2281(input));
}

// 原函式 5137
U32 owners5137(U32 input) {
    const U32 allocatedblock = newblock(8u);
    store<U32>(allocatedblock, 4, load<U32>(input, 4));
    store<U32>(allocatedblock, 0, 4553656u);
    return allocatedblock;
}

// 原函式 5141
U32 owners5141(U32 input) {
    input = newblock(8u);
    store<U32>(input, 0, 4553692u);
    return input;
}

// 原函式 5144
U32 owners5144(U32 input) {
    input = newblock(8u);
    store<U32>(input, 0, 4553728u);
    return input;
}

// 原函式 5148
U32 owners5148(U32 input) {
    const U32 allocatedblock = newblock(8u);
    store<U32>(allocatedblock, 4, load<U32>(input, 4));
    store<U32>(allocatedblock, 0, 4553764u);
    return allocatedblock;
}

// 原函式 5150
void owners5150(U32 input) {
    if (!load<U8>(6257168u, 0)) goto done2;
    textview{6257120u}.release();
done2:;
}

// 原函式 5156
void owners5156(U32 input) {
    U32 word0;
    word0 = owners370(5214536u);
    textview{5214508u}.release();
    textview{5214460u}.release();
}

// 原函式 5161
void owners5161(U32 input) {
    U32 value1 = 0, value2 = 0, word0;
    value2 = load<U32>(5215224u, 0);
    if (value2) {
        value1 = load<U32>(5215212u, 0);
        input = 0u;
        do {
            if (S32(U32(load<S8>((input + value1), 0u))) >= 0) {
                indirect538(((load<U32>(5215216u, 0) + (input * 928u)) + 8u));
                value2 = load<U32>(5215224u, 0);
                value1 = load<U32>(5215212u, 0);
            }
            ++input;
            word0 = input;
        } while (word0 != value2);
        freeblock(value1);
        store<U32>(5215212u, 0, 4429152u);
        store<U32>(5215216u, 0, 0u);
        store<U32>(5215220u, 0, 0u);
        store<U32>(5215224u, 0, 0u);
        store<U32>(5215228u, 0, 0u);
    }
}

// 原函式 5165
U32 owners5165(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 worldactive2;
    U32 copydest;
    U32 frame = 0, value8 = 0, value9 = 0, value10 = 0, value12 = 0;
    U32 worldbase2;
    U32 allocatedblock;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 word0, word1;
    U64 value19 = 0, wide1;
    frame = clientmem::pushframe(32);
    if (load<U8>(input, 48)) goto done2;
    if (!load<U32>(input, 32)) goto done2;
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    if (!(load<U32>((worldactive2 ? clientmem::worldbase : 0u), 584u))) goto done2;
    word0 = load<U32>((worldactive2 ? clientmem::worldbase : 0u), 592u);
    if (!load<U32>(word0, 0)) goto done2;
    value8 = load<U32>(input, 28);
    value1 = load<U32>(input, 24);
    word0 = value1;
    if (S32(load<S8>(word0, 0)) > (-2)) {
        value6 = value1;
        goto done3;
    }
    value6 = value1;
    do {
        value19 = load<U64>(value6, 0);
        wide1 = (((value19 >> (7ull & 63)) & (value19 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
        value2 = U32(U64(__builtin_ctzg(wide1, 64))) + 7u;
        value8 = value8 + (value2 & 248u);
        value6 = value6 + (value2 >> 3);
        word0 = value6;
    } while (S32(load<S8>(word0, 0)) < (-1));
done3:;
    value18 = value1 + load<U32>(input, 36);
    if (value18 != value6) {
        value17 = frame + 16u;
        do {
            store<U16>(value17, 0, 0u);
            store<U64>(frame, 8, 0ull);
            value3 = load<U32>(value8, 4);
            store<U32>(frame, 8, value3);
            value5 = U32(load<U16>(value8, 0));
            clientstate::ensurediscovery();
            value1 = 0u;
            value2 = 0u;
            if (clientstate::discoveryactive::get()) {
                value2 = load<U32>((((((value5 & 255u) * 10u) + ((value5 & 65280u) >> 8)) << 2) + 5650824u), 0u);
            }
            store<U32>(frame, 12, value2);
            store<U16>(frame, 16, U32(load<U16>(value8, 0)));
            value14 = U32(load<U8>(clientmem::worldactive, 0));
            value4 = newblock(28u);
            store<U32>(value4, 12, 0u);
            store<U32>(value4, 0, 4429636u);
            store<U64>(value4, 4, 0ull);
            value9 = allocblock(64u);
            store<U32>(value4, 24, value9);
            store<U32>(value4, 20, 64u);
            store<U8>(value9, 0, 66u);
            store<U32>(value4, 16, 1u);
            value13 = value4 + 12u;
            do {
                value5 = value1;
                value12 = value3 > 127u;
                store<U8>((value5 + (frame + 24u)), 0u, ((value3 & 127u) | (value12 << 7)));
                ++value1;
                value3 = value3 >> 7;
            } while (value12);
            if (load<U32>(value13, 0)) {
                store<U32>(value13, 0, 0u);
            }
            value10 = value5 + 2u;
            value3 = 128u;
            if (value5 < 63u) {
                value3 = value9;
                goto done13;
            }
            do {
                value5 = value3;
                value3 = value5 << 1;
            } while (value5 < value10);
            value3 = allocblock(value5);
            store<U8>(value3, 0, U32(load<U8>(value9, 0)));
            freeblock(value9);
            store<U32>(value4, 24, value3);
            store<U32>(value4, 20, value5);
        done13:;
            word0 = copymemory((value3 + 1u), (frame + 24u), value1);
            store<U32>(value4, 16, value10);
            value3 = 0u;
            do {
                value1 = value2 > 127u;
                store<U8>(((frame + 24u) + value3), 0u, ((value2 & 127u) | (value1 << 7)));
                ++value3;
                value2 = value2 >> 7;
            } while (value1);
            if (load<U32>(value13, 0)) {
                store<U32>(value13, 0, 0u);
            }
            value1 = load<U32>(value4, 20);
            word0 = value1;
            value12 = value3 + value10;
            if (word0 >= value12) {
                value1 = load<U32>(value4, 24);
                goto done18;
            }
            value1 = value1 ? (value1 << 1) : 64u;
            do {
                value2 = value1;
                value1 = value2 << 1;
            } while (value2 < value12);
            value9 = load<U32>(value4, 24);
            value1 = allocblock(value2);
            copydest = copymemory(value1, value9, value10);
            freeblock(value9);
            store<U32>(value4, 24, copydest);
            store<U32>(value4, 20, value2);
        done18:;
            word0 = copymemory((value1 + value10), (frame + 24u), value3);
            store<U32>(value4, 16, value12);
            owners493(value17, value13);
            value3 = value14 & 1u;
            worldbase2 = value3 ? clientmem::worldbase : 0u;
            value9 = load<U32>(worldbase2, 1428);
            store<U32>(worldbase2, 1428, (value9 + 1u));
            value1 = load<U32>(worldbase2, 1420);
            word0 = value1;
            value5 = load<U32>(worldbase2, 1416);
            value10 = value5 + 1u;
            if (word0 < value10) {
                value2 = value1 ? (value1 << 1) : 4u;
                do {
                    value1 = value2;
                    value2 = value1 << 1;
                } while (value1 < value10);
                value15 = 0u;
                value3 = value3 ? clientmem::worldbase : 0u;
                value14 = load<U32>(value3, 1424);
                allocatedblock = allocblock((value1 << 4));
                if (load<U32>(worldbase2, 1416)) {
                    do {
                        value2 = value15 << 4;
                        value16 = allocatedblock + value2;
                        value2 = value2 + value14;
                        store<U32>(value16, 0, load<U32>(value2, 0));
                        store<U32>(value16, 4, load<U32>(value2, 4));
                        store<U32>(value16, 8, load<U32>(value2, 8));
                        store<U64>(value2, 4, 0ull);
                        store<U8>(value16, 12, U32(load<U8>(value2, 12)));
                        indirect534(value2);
                        ++value15;
                        word0 = value15;
                    } while (word0 < load<U32>(worldbase2, 1416));
                }
                freeblock(value14);
                store<U32>(worldbase2, 1420, value1);
                store<U32>(value3, 1424, allocatedblock);
            }
            value1 = load<U32>(worldbase2, 1424) + (value5 << 4);
            store<U32>(value1, 4, value13);
            store<U32>(value1, 0, value9);
            store<U8>(value1, 12, 1u);
            store<U32>(value1, 8, value4);
            store<U32>(worldbase2, 1416, value10);
            value8 = value8 + 8u;
            value2 = value6 + 1u;
            if (S32(load<S8>(value6, 1)) <= (-2)) {
                do {
                    value19 = load<U64>(value2, 0);
                    wide1 = (((value19 >> (7ull & 63)) & (value19 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
                    value6 = U32(U64(__builtin_ctzg(wide1, 64))) + 7u;
                    value8 = value8 + (value6 & 248u);
                    value2 = value2 + (value6 >> 3);
                    word0 = value2;
                } while (S32(load<S8>(word0, 0)) < (-1));
            }
            value6 = value2;
            word1 = value6;
        } while (value18 != word1);
    }
    value2 = 1u;
    store<U8>(input, 48, 1u);
done2:;
    clientmem::popframe(frame, 32);
    return value2;
}

// 原函式 5170
void owners5170(U32 input) {
    store<U32>(input, 0, 4423792u);
    if (load<U32>(input, 36)) {
        freeblock(load<U32>(input, 24));
        store<U32>(input, 44, 0u);
        store<U32>(input, 36, 0u);
        store<U64>(input, 28, 0ull);
        store<U32>(input, 24, 4429200u);
    }
    freeblock(indirect737(input));
}

// 原函式 5171
U32 owners5171(U32 input) {
    store<U32>(input, 0, 4423792u);
    if (load<U32>(input, 36)) {
        freeblock(load<U32>(input, 24));
        store<U32>(input, 44, 0u);
        store<U32>(input, 36, 0u);
        store<U64>(input, 28, 0ull);
        store<U32>(input, 24, 4429200u);
    }
    return indirect737(input);
}

// 原函式 5174
U32 owners5174(U32 input) {
    input = newblock(8u);
    store<U32>(input, 0, 4557240u);
    return input;
}

// 原函式 5196
void owners5196(U32 input) {
    textview{6238072u}.release();
}

// 原函式 5205
void owners5205(U32 input) {
    store<U32>(input, 0, 4428224u);
    textview{input, 28}.release();
    freeblock(input);
}

// 原函式 5206
U32 owners5206(U32 input) {
    store<U32>(input, 0, 4428224u);
    textview{input, 28}.release();
    return input;
}

// 原函式 5209
void owners5209(U32 input) {
    store<U32>(4643700u, 0, 4428224u);
    textview{4643728u}.release();
}

// 原函式 5210
U32 owners5210(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 copydest;
    U32 value7 = 0, word0;
    input = stackptr - 240u;
    stackptr = input;
    if (!load<U8>(4643696u, 0)) {
        if (!load<U8>(4643688u, 0)) {
            recordwriters1519();
            store<U8>(4643688u, 0, 1u);
        }
        store<U8>(4643696u, 0, 1u);
        store<U32>(4643692u, 0, 4643600u);
    }
    if (!load<U8>(4643698u, 0)) {
        store<U8>(4643698u, 0, 1u);
    }
    if (!load<U8>(4643868u, 0)) {
        store<U8>(input, 6, 255u);
        store<U8>(input, 2, 0u);
        store<U8>(input, 18, 255u);
        store<U16>(input, 8, 0u);
        store<U8>(input, 10, 0u);
        store<U16>(input, 16, 65535u);
        store<U16>(input, 4, 65535u);
        store<U16>(input, 0, 0u);
        value3 = browserhooks402((input + 24u), 4601969u, 0u, 16.0f, (input + 4u), 0.11999999731779099f, input);
        value1 = load<U32>(value3, 20);
        store<U32>(input, 103, load<U32>(value3, 27));
        store<U32>(input, 100, load<U32>(value3, 24));
        store<U64>(value3, 20, 0ull);
        frame = U32(load<U8>(value3, 31));
        store<U32>(value3, 28, 0u);
        store<U32>(input, 72, 4643697u);
        store<U8>(input, 92, U32(load<U8>(value3, 16)));
        store<U64>(input, 84, load<U64>(value3, 8));
        store<U64>(input, 76, load<U64>(value3, 0));
        store<U8>(input, 107, frame);
        store<U32>(input, 96, value1);
        store<U64>(input, 116, load<U64>(value3, 40));
        store<U64>(input, 108, load<U64>(value3, 32));
        store<U8>(input, 232, 0u);
        store<U8>(input, 128, 0u);
        store<U32>(input, 124, 1u);
        frame = clientmem::pushframe(160);
        value1 = input + 72u;
        value4 = load<U32>(value1, 0);
        store<U8>(frame, 152, U32(load<U8>(value1, 20)));
        store<U64>(frame, 144, load<U64>(value1, 12));
        store<U64>(frame, 136, load<U64>(value1, 4));
        value5 = load<U32>(value1, 24);
        store<U32>(frame, 131, load<U32>(value1, 31));
        store<U32>(frame, 128, load<U32>(value1, 28));
        store<U64>(value1, 24, 0ull);
        value6 = U32(load<U8>(value1, 35));
        store<U32>(value1, 32, 0u);
        store<U64>(frame, 120, load<U64>(value1, 44));
        store<U64>(frame, 112, load<U64>(value1, 36));
        value7 = load<U32>(value1, 52);
        copydest = copymemory(frame, (value1 + 56u), 108u);
        store<U32>(4643704u, 0, value4);
        store<U32>(4643700u, 0, 4428224u);
        store<U32>(4643728u, 0, value5);
        store<U8>(4643739u, 0, value6);
        store<U32>(4643756u, 0, value7);
        store<U64>(4643708u, 0, load<U64>(copydest, 136));
        store<U64>(4643716u, 0, load<U64>(frame, 144));
        store<U8>(4643724u, 0, U32(load<U8>(frame, 152)));
        store<U32>(4643732u, 0, load<U32>(copydest, 128));
        store<U32>(4643735u, 0, load<U32>(copydest, 131));
        store<U64>(4643740u, 0, load<U64>(copydest, 112));
        store<U64>(4643748u, 0, load<U64>(frame, 120));
        word0 = copymemory(4643760u, copydest, 108u);
        clientmem::popframe(copydest, 160);
        textview{input, 96}.release();
        textview{value3, 20}.release();
        store<U8>(4643868u, 0, 1u);
    }
    stackptr = (input + 240u);
    return 4643700u;
}

// 原函式 5213
U32 owners5213(U32 input) {
    U32 value2 = 0, frame = 0, value5 = 0, value6 = 0;
    U32 worldactive2;
    U32 allocatedblock;
    U32 worldbase2;
    U32 value7 = 0, value8 = 0, value9 = 0, value11 = 0, value12 = 0;
    U32 allocatedblock2;
    U32 value13 = 0, word0;
    U32 worldbase3;
    F64 time_ms;
    frame = clientmem::pushframe(32);
    if (load<U8>(input, 80)) goto done2;
    value2 = load<U16>(input, 24);
    store<U16>(frame, 14, value2);
    store<U16>(frame, 24, value2);
    if (!(indirect2306(input, (frame + 14u)))) goto done2;
    if (load<U8>(input, 80)) {
        store<U8>(input, 80, 0u);
    }
    value2 = input + 64u;
    store<U64>(value2, 0, 0ull);
    store<U64>(value2, 8, 0ull);
    value7 = 1u;
    time_ms = clockms();
    store<U8>(input, 80, 1u);
    store<F64>(input, 72, time_ms);
    word0 = input;
    input = load<U16>(input, 24);
    store<U16>(word0, 64, input);
    store<U16>(frame, 16, input);
    worldactive2 = U32(load<U8>(clientmem::worldactive, 0));
    allocatedblock = newblock(28u);
    store<U32>(allocatedblock, 12, 0u);
    store<U32>(allocatedblock, 0, 4429636u);
    store<U64>(allocatedblock, 4, 0ull);
    input = allocblock(64u);
    store<U32>(allocatedblock, 24, input);
    store<U32>(allocatedblock, 20, 64u);
    store<U8>(input, 0, 58u);
    store<U32>(allocatedblock, 16, 1u);
    value11 = allocatedblock + 12u;
    owners493((frame + 16u), value11);
    worldbase2 = worldactive2 ? clientmem::worldbase : 0u;
    value12 = load<U32>(worldbase2, 1428);
    store<U32>(worldbase2, 1428, (value12 + 1u));
    input = load<U32>(worldbase2, 1420);
    word0 = input;
    value13 = load<U32>(worldbase2, 1416);
    value8 = value13 + 1u;
    if (word0 < value8) {
        input = input ? (input << 1) : 4u;
        do {
            value2 = input;
            input = value2 << 1;
        } while (value2 < value8);
        worldbase3 = worldactive2 ? clientmem::worldbase : 0u;
        value9 = load<U32>(worldbase3, 1424);
        allocatedblock2 = allocblock((value2 << 4));
        if (load<U32>(worldbase2, 1416)) {
            do {
                input = value6 << 4;
                value5 = allocatedblock2 + input;
                input = input + value9;
                store<U32>(value5, 0, load<U32>(input, 0));
                store<U32>(value5, 4, load<U32>(input, 4));
                store<U32>(value5, 8, load<U32>(input, 8));
                store<U64>(input, 4, 0ull);
                store<U8>(value5, 12, U32(load<U8>(input, 12)));
                indirect534(input);
                ++value6;
                word0 = value6;
            } while (word0 < load<U32>(worldbase2, 1416));
        }
        freeblock(value9);
        store<U32>(worldbase2, 1420, value2);
        store<U32>(worldbase3, 1424, allocatedblock2);
    }
    input = load<U32>(worldbase2, 1424) + (value13 << 4);
    store<U32>(input, 4, value11);
    store<U32>(input, 0, value12);
    store<U8>(input, 12, 1u);
    store<U32>(input, 8, allocatedblock);
    store<U32>(worldbase2, 1416, value8);
done2:;
    clientmem::popframe(frame, 32);
    return value7;
}

// 原函式 5218
void owners5218(U32 input) {
    textview{6262152u}.release();
}

// 原函式 5227
void owners5227(U32 input) {
    store<U32>(input, 0, 4429224u);
    textview{input, 28}.release();
    freeblock(input);
}

// 原函式 5228
U32 owners5228(U32 input) {
    store<U32>(input, 0, 4429224u);
    textview{input, 28}.release();
    return input;
}

// 原函式 5231
void owners5231(U32 input) {
    store<U32>(5221628u, 0, 4429224u);
    textview{5221656u}.release();
}

// 原函式 5232
U32 owners5232(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 copydest;
    U32 value7 = 0, word0;
    input = stackptr - 240u;
    stackptr = input;
    if (!load<U8>(5221624u, 0)) {
        if (!load<U8>(5221880u, 0)) {
            owners551(5221800u);
            store<U32>(5221800u, 0, 4423860u);
            store<U8>(5221872u, 0, 0u);
            store<U8>(5221856u, 0, 0u);
            store<U32>(5221848u, 0, 0u);
            store<U8>(5221840u, 0, 0u);
            store<U8>(5221832u, 0, 0u);
            store<U32>(5221824u, 0, 0u);
            store<U8>(5221880u, 0, 1u);
        }
        store<U8>(5221624u, 0, 1u);
        store<U32>(5221620u, 0, 5221800u);
    }
    if (!load<U8>(5221626u, 0)) {
        store<U8>(5221626u, 0, 1u);
    }
    if (!load<U8>(5221796u, 0)) {
        store<U8>(input, 6, 255u);
        store<U8>(input, 2, 0u);
        store<U8>(input, 18, 255u);
        store<U16>(input, 8, 0u);
        store<U8>(input, 10, 0u);
        store<U16>(input, 16, 65535u);
        store<U16>(input, 4, 65535u);
        store<U16>(input, 0, 0u);
        value3 = browserhooks402((input + 24u), 4601969u, 0u, 16.0f, (input + 4u), 0.11999999731779099f, input);
        value1 = load<U32>(value3, 20);
        store<U32>(input, 103, load<U32>(value3, 27));
        store<U32>(input, 100, load<U32>(value3, 24));
        store<U64>(value3, 20, 0ull);
        frame = U32(load<U8>(value3, 31));
        store<U32>(value3, 28, 0u);
        store<U32>(input, 72, 5221625u);
        store<U8>(input, 92, U32(load<U8>(value3, 16)));
        store<U64>(input, 84, load<U64>(value3, 8));
        store<U64>(input, 76, load<U64>(value3, 0));
        store<U8>(input, 107, frame);
        store<U32>(input, 96, value1);
        store<U64>(input, 116, load<U64>(value3, 40));
        store<U64>(input, 108, load<U64>(value3, 32));
        store<U8>(input, 232, 0u);
        store<U8>(input, 128, 0u);
        store<U32>(input, 124, 1u);
        frame = clientmem::pushframe(160);
        value1 = input + 72u;
        value4 = load<U32>(value1, 0);
        store<U8>(frame, 152, U32(load<U8>(value1, 20)));
        store<U64>(frame, 144, load<U64>(value1, 12));
        store<U64>(frame, 136, load<U64>(value1, 4));
        value5 = load<U32>(value1, 24);
        store<U32>(frame, 131, load<U32>(value1, 31));
        store<U32>(frame, 128, load<U32>(value1, 28));
        store<U64>(value1, 24, 0ull);
        value6 = U32(load<U8>(value1, 35));
        store<U32>(value1, 32, 0u);
        store<U64>(frame, 120, load<U64>(value1, 44));
        store<U64>(frame, 112, load<U64>(value1, 36));
        value7 = load<U32>(value1, 52);
        copydest = copymemory(frame, (value1 + 56u), 108u);
        store<U32>(5221632u, 0, value4);
        store<U32>(5221628u, 0, 4429224u);
        store<U32>(5221656u, 0, value5);
        store<U8>(5221667u, 0, value6);
        store<U32>(5221684u, 0, value7);
        store<U64>(5221636u, 0, load<U64>(copydest, 136));
        store<U64>(5221644u, 0, load<U64>(frame, 144));
        store<U8>(5221652u, 0, U32(load<U8>(frame, 152)));
        store<U32>(5221660u, 0, load<U32>(copydest, 128));
        store<U32>(5221663u, 0, load<U32>(copydest, 131));
        store<U64>(5221668u, 0, load<U64>(copydest, 112));
        store<U64>(5221676u, 0, load<U64>(frame, 120));
        word0 = copymemory(5221688u, copydest, 108u);
        clientmem::popframe(copydest, 160);
        textview{input, 96}.release();
        textview{value3, 20}.release();
        store<U8>(5221796u, 0, 1u);
    }
    stackptr = (input + 240u);
    return 5221628u;
}

// 原函式 5235
U32 owners5235(U32 input) {
    U32 value2 = 0, frame = 0, value5 = 0, value6 = 0;
    U32 worldactive2;
    U32 allocatedblock;
    U32 worldbase2;
    U32 value7 = 0, value8 = 0, value9 = 0, value11 = 0, value12 = 0;
    U32 allocatedblock2;
    U32 value13 = 0, word0;
    U32 worldbase3;
    F64 time_ms;
    frame = clientmem::pushframe(32);
    if (load<U8>(input, 72)) goto done2;
    value2 = load<U16>(input, 24);
    store<U16>(frame, 14, value2);
    store<U16>(frame, 24, value2);
    if (!(indirect2311(input, (frame + 14u)))) goto done2;
    if (load<U8>(input, 72)) {
        store<U8>(input, 72, 0u);
    }
    value2 = input + 56u;
    store<U64>(value2, 0, 0ull);
    store<U64>(value2, 8, 0ull);
    value7 = 1u;
    time_ms = clockms();
    store<U8>(input, 72, 1u);
    store<F64>((input + 64u), 0u, time_ms);
    word0 = input;
    input = load<U16>(input, 24);
    store<U16>(word0, 56, input);
    store<U16>(frame, 16, input);
    worldactive2 = U32(load<U8>(clientmem::worldactive, 0));
    allocatedblock = newblock(28u);
    store<U32>(allocatedblock, 12, 0u);
    store<U32>(allocatedblock, 0, 4429636u);
    store<U64>(allocatedblock, 4, 0ull);
    input = allocblock(64u);
    store<U32>(allocatedblock, 24, input);
    store<U32>(allocatedblock, 20, 64u);
    store<U8>(input, 0, 50u);
    store<U32>(allocatedblock, 16, 1u);
    value11 = allocatedblock + 12u;
    owners493((frame + 16u), value11);
    worldbase2 = worldactive2 ? clientmem::worldbase : 0u;
    value12 = load<U32>(worldbase2, 1428);
    store<U32>(worldbase2, 1428, (value12 + 1u));
    input = load<U32>(worldbase2, 1420);
    word0 = input;
    value13 = load<U32>(worldbase2, 1416);
    value8 = value13 + 1u;
    if (word0 < value8) {
        input = input ? (input << 1) : 4u;
        do {
            value2 = input;
            input = value2 << 1;
        } while (value2 < value8);
        worldbase3 = worldactive2 ? clientmem::worldbase : 0u;
        value9 = load<U32>(worldbase3, 1424);
        allocatedblock2 = allocblock((value2 << 4));
        if (load<U32>(worldbase2, 1416)) {
            do {
                input = value6 << 4;
                value5 = allocatedblock2 + input;
                input = input + value9;
                store<U32>(value5, 0, load<U32>(input, 0));
                store<U32>(value5, 4, load<U32>(input, 4));
                store<U32>(value5, 8, load<U32>(input, 8));
                store<U64>(input, 4, 0ull);
                store<U8>(value5, 12, U32(load<U8>(input, 12)));
                indirect534(input);
                ++value6;
                word0 = value6;
            } while (word0 < load<U32>(worldbase2, 1416));
        }
        freeblock(value9);
        store<U32>(worldbase2, 1420, value2);
        store<U32>(worldbase3, 1424, allocatedblock2);
    }
    input = load<U32>(worldbase2, 1424) + (value13 << 4);
    store<U32>(input, 4, value11);
    store<U32>(input, 0, value12);
    store<U8>(input, 12, 1u);
    store<U32>(input, 8, allocatedblock);
    store<U32>(worldbase2, 1416, value8);
done2:;
    clientmem::popframe(frame, 32);
    return value7;
}

// 原函式 5247
void owners5247(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6275732u, 0)) goto done2;
    input = load<U32>(6275728u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6275728u, 0, 4294967295u);
done2:;
    if (!load<U8>(6275724u, 0)) goto done3;
    input = load<U32>(6275716u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6275692u, 0)) & 1u)) goto done4;
    input = load<U32>(6275684u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6275616u, 0)) & 1u)) goto done5;
    input = load<U32>(6275608u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6275572u, 0)) & 1u)) goto done6;
    input = load<U32>(6275564u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 5248
void owners5248(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6275300u, 0)) goto done2;
    input = load<U32>(6275296u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6275296u, 0, 4294967295u);
done2:;
    if (!load<U8>(6275292u, 0)) goto done3;
    input = load<U32>(6275284u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6275260u, 0)) & 1u)) goto done4;
    input = load<U32>(6275252u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6275184u, 0)) & 1u)) goto done5;
    input = load<U32>(6275176u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6275140u, 0)) & 1u)) goto done6;
    input = load<U32>(6275132u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 5249
void owners5249(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6274868u, 0)) goto done2;
    input = load<U32>(6274864u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6274864u, 0, 4294967295u);
done2:;
    if (!load<U8>(6274860u, 0)) goto done3;
    input = load<U32>(6274852u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6274828u, 0)) & 1u)) goto done4;
    input = load<U32>(6274820u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6274752u, 0)) & 1u)) goto done5;
    input = load<U32>(6274744u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6274708u, 0)) & 1u)) goto done6;
    input = load<U32>(6274700u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 5251
void owners5251(U32 input) {
    textview{6273776u}.release();
}

// 原函式 5262
void owners5262(U32 input) {
    store<U32>(input, 0, 4429688u);
    textview{input, 32}.release();
    freeblock(input);
}

// 原函式 5263
U32 owners5263(U32 input) {
    store<U32>(input, 0, 4429688u);
    textview{input, 32}.release();
    return input;
}

// 原函式 5266
void owners5266(U32 input) {
    store<U32>(5338396u, 0, 4429688u);
    textview{5338428u}.release();
}

// 原函式 5267
U32 owners5267(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, word0;
    U64 value10 = 0, value11 = 0;
    input = stackptr - 304u;
    stackptr = input;
    if (!load<U8>(5338392u, 0)) {
        if (!load<U8>(5338704u, 0)) {
            recordwriters1522();
            store<U8>(5338704u, 0, 1u);
        }
        store<U8>(5338392u, 0, 1u);
        store<U32>(5338388u, 0, 5338616u);
    }
    if (!load<U8>(5338394u, 0)) {
        store<U8>(5338394u, 0, 1u);
    }
    if (!load<U8>(5338612u, 0)) {
        store<U8>(input, 14, 255u);
        store<U8>(input, 10, 0u);
        store<U8>(input, 26, 255u);
        store<U16>(input, 16, 0u);
        store<U8>(input, 18, 0u);
        store<U16>(input, 24, 65535u);
        store<U16>(input, 12, 65535u);
        store<U16>(input, 8, 0u);
        value3 = browserhooks402((input + 32u), 4601969u, 0u, 16.0f, (input + 12u), 0.11999999731779099f, (input + 8u));
        frame = load<U32>(value3, 20);
        store<U32>(input, 83, load<U32>(value3, 27));
        store<U32>(input, 80, load<U32>(value3, 24));
        store<U64>(value3, 20, 0ull);
        value2 = U32(load<U8>(value3, 31));
        store<U32>(value3, 28, 0u);
        value10 = load<U64>(value3, 0);
        value11 = load<U64>(value3, 8);
        value4 = U32(load<U8>(value3, 16));
        store<U32>(input, 116, frame);
        store<U8>(input, 112, value4);
        store<U64>(input, 104, value11);
        store<U64>(input, 96, value10);
        store<U32>(input, 120, load<U32>(input, 80));
        store<U32>(input, 123, load<U32>(input, 83));
        store<U32>(input, 92, 5338393u);
        store<U8>(input, 127, value2);
        store<U32>(input, 80, 0u);
        store<U32>(input, 83, 0u);
        value10 = load<U64>(value3, 32);
        value11 = load<U64>(value3, 40);
        store<U8>(input, 152, 0u);
        store<U8>(input, 296, 0u);
        store<U64>(input, 136, value11);
        store<U64>(input, 128, value10);
        store<U32>(input, 148, 1u);
        frame = clientmem::pushframe(208);
        value2 = input + 88u;
        value4 = load<U32>(value2, 4);
        store<U8>(frame, 200, U32(load<U8>(value2, 24)));
        store<U64>(frame, 192, load<U64>(value2, 16));
        store<U64>(frame, 184, load<U64>(value2, 8));
        value5 = load<U32>(value2, 28);
        store<U32>(frame, 179, load<U32>(value2, 35));
        store<U32>(frame, 176, load<U32>(value2, 32));
        store<U64>(value2, 28, 0ull);
        value6 = U32(load<U8>(value2, 39));
        store<U32>(value2, 36, 0u);
        store<U64>(frame, 168, load<U64>(value2, 48));
        store<U64>(frame, 160, load<U64>(value2, 40));
        value7 = U32(load<U8>(value2, 56));
        value8 = load<U32>(value2, 60);
        value9 = frame + 8u;
        word0 = copymemory(value9, (value2 + 64u), 148u);
        store<U32>(5338404u, 0, value4);
        store<U32>(5338396u, 0, 4429688u);
        store<U32>(5338428u, 0, value5);
        store<U8>(5338439u, 0, value6);
        store<U32>(5338460u, 0, value8);
        store<U8>(5338456u, 0, value7);
        store<U64>(5338408u, 0, load<U64>(frame, 184));
        store<U64>(5338416u, 0, load<U64>(frame, 192));
        store<U8>(5338424u, 0, U32(load<U8>(frame, 200)));
        store<U32>(5338432u, 0, load<U32>(frame, 176));
        store<U32>(5338435u, 0, load<U32>(frame, 179));
        store<U64>(5338440u, 0, load<U64>(frame, 160));
        store<U64>(5338448u, 0, load<U64>(frame, 168));
        word0 = copymemory(5338464u, value9, 148u);
        clientmem::popframe(frame, 208);
        textview{input, 116}.release();
        textview{value3, 20}.release();
        store<U8>(5338612u, 0, 1u);
    }
    stackptr = (input + 304u);
    return 5338396u;
}

// 原函式 5270
void owners5270(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 copydest;
    U32 copydest2;
    U32 copydest3;
    U32 copydest4;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    U32 word0, word1;
    F32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0;
    F32 value26 = 0, value27 = 0, value28 = 0, value29 = 0, value30 = 0, value31 = 0;
    F32 value32 = 0, value33 = 0, value34 = 0, value35 = 0, value36 = 0, value37 = 0;
    F32 value38 = 0, value39 = 0, value40 = 0, value41 = 0, value42 = 0, value43 = 0;
    F32 real0, real1, real2, real3, real4, real5;
    F64 value44 = 0, value45 = 0, value46 = 0, value47 = 0, decimal0, decimal1;
    F64 time_ms;
    U64 value48 = 0;
    frame = clientmem::pushframe(672);
    value44 = load<F64>(arg2, 16);
    value8 = load<U32>(arg2, 24);
    savecanvas(load<U32>(value8, 228));
    value16 = copymemory(((frame + 440u) | 4u), value8, 184u);
    beginpath(load<U32>(value8, 228));
    value22 = load<F32>(arg2, 4);
    value20 = load<F32>(arg2, 0);
    applytransform(value8);
    rectpath(load<U32>(value8, 228), 0.0f, 0.0f, value20, value22);
    clippath(load<U32>(value8, 228));
    value3 = frame + 8u;
    real4 = load<F32>(arg2, 0);
    owners418(value3, value8, 0.0f, 0.0f, real4, load<F32>(arg2, 4));
    owners426((arg1 + 16u), value3);
    if (!load<U8>(frame, 436)) goto done2;
    value3 = load<U32>(frame, 432);
    if (value3 == 4294967295u) goto done2;
    releasepathid(value3);
    store<U32>(frame, 432, 4294967295u);
done2:;
    if (!load<U8>(frame, 428)) goto done3;
    value7 = load<U32>(frame, 420);
    if (!value7) goto done3;
    value3 = load<U32>(value7, 0);
    store<U32>(value7, 0, (value3 - 1u));
    if (value3 != 1u) goto done3;
    indirect371((value7 + 4u));
    freeblock(value7);
done3:;
    if (!(U32(load<U8>(frame, 396)) & 1u)) goto done4;
    value3 = load<U32>(frame, 388);
    if (!value3) goto done4;
    freeblock(value3);
done4:;
    if (!(U32(load<U8>(frame, 320)) & 1u)) goto done5;
    value3 = load<U32>(frame, 312);
    if (!value3) goto done5;
    freeblock(value3);
done5:;
    if (!(U32(load<U8>(frame, 276)) & 1u)) goto done6;
    value3 = load<U32>(frame, 268);
    if (!value3) goto done6;
    freeblock(value3);
done6:;
    word0 = load<U32>(arg1, 464);
    value7 = word0 != load<U32>(5438104u, 0);
    word0 = value7;
    value3 = load<U8>(arg1, 453);
    if (!(value3 ? word0 : 1u)) goto done8;
    if (value7) goto done9;
    if (value3) goto done8;
    value7 = load<U32>(arg1, 472);
    if (!value7) goto done9;
    value5 = load<U32>(5438160u, 0);
    word0 = value5;
    if (!word0) goto done9;
    value3 = load<U32>(arg1, 480);
    value3 = value3 ? value3 : (arg1 + 488u);
    value9 = value3 + (value7 << 3);
    value7 = load<U32>(5438168u, 0);
    value7 = value7 ? value7 : 5438176u;
    value5 = value7 + (value5 * 48u);
    do {
        value48 = load<U64>(value3, 0);
        value2 = value7;
        do {
            if (!(value48 != load<U64>(value2, 0))) goto branch13;
            value2 = value2 + 48u;
            word0 = value2;
        } while (word0 != value5);
        goto done11;
    branch13:;
        if (load<U8>(value2, 24)) goto done8;
    done11:;
        value3 = value3 + 8u;
        word0 = value3;
    } while (word0 != value9);
done9:;
    word0 = load<U8>(arg1, 455);
    if (!(word0 | U32(load<U8>(5774556u, 0)))) goto done7;
done8:;
    value3 = load<U32>(arg1, 648);
    if (value3) {
        word0 = value3;
        goto done16;
    }
    store<U32>(arg1, 648, 1u);
    store<F64>(arg1, 680, clockms());
    word0 = load<U32>(arg1, 648);
done16:;
    switch ((word0 - 1u)) {
        case 0: goto done15;
        case 1: goto done14;
        default: goto done7;
    }
done15:;
    store<U32>(arg1, 672, 3212836864u);
    goto done7;
done14:;
    store<U32>(arg1, 652, 0u);
    freeblock(load<U32>(arg1, 660));
    owners2354((arg1 + 648u), load<U32>(arg1, 4));
done7:;
    if (!load<U32>(arg1, 648)) {
        value22 = load<F32>(arg1, 668);
        word0 = 0u;
        goto done17;
    }
    value21 = __builtin_wasm_min_f32(F32(value44), 100.0f);
    time_ms = clockms();
    value22 = F32(((((time_ms - load<F64>(arg1, 680)) * 0.1) / 1000.0) + 1.0));
    if (load<U32>(arg1, 648) == 1u) {
        store<F32>(arg1, 664, (F32((((F64((value21 * (value22 * 0.5f)))) / 1000.0) + F64(load<F32>(arg1, 664))))));
    }
    value20 = load<F32>(arg1, 672);
    store<F32>(arg1, 672, (F32((((F64(value21) * 4.0) / 1000.0) + F64(value20)))));
    value22 = F32((((F64((value21 * (value20 * value22)))) / 1000.0) + F64(load<F32>(arg1, 668))));
    store<F32>(arg1, 668, value22);
    value20 = 0.0f;
    if (!U32(value22 < 0.0f)) {
        value20 = 1.0f;
        word0 = 0u;
        if (!U32(value22 >= 1.0f)) goto done17;
    }
    store<F32>(arg1, 668, value20);
    value22 = value20;
    word0 = 1u;
done17:;
    value17 = word0;
    value2 = load<U32>(arg2, 24);
    value3 = load<U32>(arg1, 652);
    if (!value3) goto branch21;
    value15 = load<U32>(arg1, 660);
    value18 = value15 + (value3 << 3);
    value39 = load<F32>(arg1, 664);
    value40 = value39 + -0.10000000149011612f;
    value47 = F64(value39);
    value46 = F64(value22);
    value14 = value2 + 24u;
repeat22:;
    value26 = load<F32>(value15, 4);
    value34 = load<F32>(value15, 0);
    value41 = (value34 + 0.10000000149011612f) - value34;
    value21 = load<F32>(arg2, 4);
    value20 = load<F32>(arg2, 0);
    value23 = U32(value20 > value21) ? value21 : value20;
    value21 = value41 * value23;
    store<F32>(frame, 664, value21);
    value20 = (value34 - value40) * value23;
    store<F32>(frame, 656, value20);
    store<F32>(frame, 648, value21);
    value35 = value26 + 0.17499999701976776f;
    store<F32>(frame, 644, ((value35 + 0.0f) * value23));
    store<F32>(frame, 640, value20);
    value45 = F64(value23);
    value44 = value45 * 0.1;
    value42 = value26 + -0.17499999701976776f;
    store<F32>(frame, 668, (F32((value44 + (F64((value42 * value23)))))));
    store<F32>(frame, 660, (F32(((value45 * -0.1) + (F64((value23 * 0.0f)))))));
    value43 = 1.0f - value35;
    store<F32>(frame, 652, (F32((value44 + (F64((value43 * value23)))))));
    store<U32>(frame, 636, (frame + 640u));
    store<U32>(frame, 632, (frame + 656u));
    value5 = 0u;
repeat23:;
    value7 = value5;
    value12 = load<U32>(((frame + 632u) + (value7 << 2)), 0u);
    value20 = load<F32>(value12, 0);
    real0 = value20;
    if ((real0 + load<F32>(value12, 8)) < 0.0f) goto done24;
    if (value20 > load<F32>(arg2, 0)) goto done24;
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value6 = load<U32>(value2, 228);
    value3 = clientstate::commandcapacity::get();
    word0 = value3;
    value10 = clientstate::commandbytes::get();
    value13 = value10 + 1u;
    if (word0 >= value13) {
        value3 = clientstate::commanddata::get();
        goto done26;
    }
    value3 = value3 ? (value3 << 1) : 64u;
    do {
        value5 = value3;
        value3 = value5 << 1;
    } while (value5 < value13);
    value11 = clientstate::commanddata::get();
    value3 = allocblock(value5);
    copydest = copymemory(value3, value11, value10);
    freeblock(value11);
    clientstate::commanddata::set(copydest);
    clientstate::commandcapacity::set(value5);
done26:;
    store<U8>((value3 + value10), 0u, 14u);
    clientstate::commandbytes::set(value13);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value3 = clientstate::commandcapacity::get();
    word0 = value3;
    value10 = value10 + 5u;
    if (word0 >= value10) {
        value3 = clientstate::commanddata::get();
        goto done30;
    }
    value3 = value3 ? (value3 << 1) : 64u;
    do {
        value5 = value3;
        value3 = value5 << 1;
    } while (value5 < value10);
    value11 = clientstate::commanddata::get();
    value3 = allocblock(value5);
    copydest2 = copymemory(value3, value11, value13);
    freeblock(value11);
    clientstate::commanddata::set(copydest2);
    clientstate::commandcapacity::set(value5);
done30:;
    store<U32>((value3 + value13), 0u, value6);
    clientstate::commandbytes::set(value10);
    value21 = load<F32>(arg2, 4);
    value20 = load<F32>(arg2, 0);
    value44 = (F64((U32(value20 > value21) ? value21 : value20))) * 0.01;
    value36 = load<F32>(value12, 12);
    value37 = load<F32>(value12, 8);
    value38 = load<F32>(value12, 4);
    value23 = load<F32>(value12, 0);
    if (!load<U8>(value2, 48)) goto done33;
    store<U8>(value2, 48, 0u);
    if (load<U8>(value2, 144)) {
        value27 = load<F32>(value2, 0);
        value28 = load<F32>(value2, 4);
        value29 = load<F32>(value2, 8);
        value30 = load<F32>(value2, 12);
        value31 = load<F32>(value2, 120);
        value24 = load<F32>(value2, 104);
        value25 = load<F32>(value2, 112);
        value26 = load<F32>(value2, 124);
        value32 = load<F32>(value2, 108);
        value21 = load<F32>(value2, 16);
        value33 = load<F32>(value2, 116);
        value20 = load<F32>(value2, 20);
        store<F32>(frame, 28, (value26 + ((value32 * value21) + (value33 * value20))));
        store<F32>(frame, 24, (value31 + ((value24 * value21) + (value25 * value20))));
        value21 = value26 * 0.0f;
        store<F32>(frame, 20, (value21 + ((value32 * value29) + (value33 * value30))));
        value20 = value31 * 0.0f;
        store<F32>(frame, 16, (value20 + ((value24 * value29) + (value25 * value30))));
        store<F32>(frame, 12, (value21 + ((value32 * value27) + (value33 * value28))));
        store<F32>(frame, 8, (value20 + ((value24 * value27) + (value25 * value28))));
        goto done34;
    }
    store<U64>(frame, 24, load<U64>(value2, 16));
    store<U64>(frame, 16, load<U64>(value2, 8));
    store<U64>(frame, 8, load<U64>(value2, 0));
done34:;
    if (!(comparebytes(value14, (frame + 8u), 24u))) goto done33;
    store<U64>(value14, 0, load<U64>(frame, 8));
    store<U64>(value14, 16, load<U64>(frame, 24));
    store<U64>(value14, 8, load<U64>(frame, 16));
    word0 = load<U32>(value2, 228);
    real1 = load<F32>(frame, 8);
    real2 = load<F32>(frame, 12);
    real3 = load<F32>(frame, 16);
    real4 = load<F32>(frame, 20);
    real5 = load<F32>(frame, 24);
    settransform(word0, real1, real2, real3, real4, real5, load<F32>(frame, 28));
done33:;
    value20 = F32(value44);
    roundedrect(load<U32>(value2, 228), value23, value38, value37, value36, value20, value20, value20, value20);
    decimal0 = F64(U32(load<U8>(arg1, 13))) / 255.0;
    value44 = __builtin_sqrt(decimal0) * 0.8999999985098839;
    value44 = values379(((value44 * value44) * 255.0));
    decimal0 = value44;
    if (U32(decimal0 < 4294967296.0) & U32(value44 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value44);
        goto done36;
    }
    word0 = 0u;
done36:;
    value3 = word0;
    decimal0 = F64(U32(load<U8>(arg1, 12))) / 255.0;
    value44 = __builtin_sqrt(decimal0) * 0.8999999985098839;
    value44 = values379(((value44 * value44) * 255.0));
    decimal0 = value44;
    if (U32(decimal0 < 4294967296.0) & U32(value44 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value44);
        goto done38;
    }
    word0 = 0u;
done38:;
    value6 = word0;
    decimal0 = F64(U32(load<U8>(arg1, 11))) / 255.0;
    value44 = __builtin_sqrt(decimal0) * 0.8999999985098839;
    value44 = values379(((value44 * value44) * 255.0));
    decimal0 = value44;
    if (U32(decimal0 < 4294967296.0) & U32(value44 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value44);
        goto done40;
    }
    word0 = 0u;
done40:;
    value5 = word0;
    if (load<U8>(value2, 192)) {
        value44 = (F64(value3) * 0.0722) + ((F64(value5) * 0.2126) + (F64(value6) * 0.7152));
        decimal0 = value44;
        if (U32(decimal0 < 4294967296.0) & U32(value44 >= 0.0)) {
            word0 = __builtin_wasm_trunc_u_i32_f64(value44);
            goto done43;
        }
        word0 = 0u;
    done43:;
        value5 = word0;
        value6 = word0;
        value3 = word0;
    }
    value9 = load<U8>(value2, 219);
    if (!value9) goto done45;
    value21 = 1.0f - (F32((F64(value9) / 255.0)));
    value20 = ((value21 * (F32((F64(value3) / 255.0)))) + (F32((F64(U32(load<U8>(value2, 218))) / 255.0)))) * 255.0f;
    real0 = value20;
    if (U32(real0 < 4294967296.0f) & U32(value20 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value20);
        goto done46;
    }
    word0 = 0u;
done46:;
    value3 = word0;
    value20 = ((value21 * (F32((F64(value6) / 255.0)))) + (F32((F64(U32(load<U8>(value2, 217))) / 255.0)))) * 255.0f;
    real0 = value20;
    if (U32(real0 < 4294967296.0f) & U32(value20 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value20);
        goto done48;
    }
    word0 = 0u;
done48:;
    value6 = word0;
    value20 = ((value21 * (F32((F64(value5) / 255.0)))) + (F32((F64(U32(load<U8>(value2, 216))) / 255.0)))) * 255.0f;
    real0 = value20;
    if (U32(real0 < 4294967296.0f) & U32(value20 >= 0.0f)) {
        value5 = U32(__builtin_wasm_trunc_u_i32_f32(value20));
        goto done45;
    }
    value5 = 0u;
done45:;
    store<U8>(value2, 76, 0u);
    store<U8>(value2, 66, value3);
    store<U8>(value2, 65, value6);
    store<U8>(value2, 64, value5);
    setfillrgb(load<U32>(value2, 228), value5, value6, value3);
    value6 = load<U32>(value2, 228);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value3 = clientstate::commandcapacity::get();
    word0 = value3;
    value10 = clientstate::commandbytes::get();
    value13 = value10 + 1u;
    if (word0 >= value13) {
        value3 = clientstate::commanddata::get();
        goto done52;
    }
    value3 = value3 ? (value3 << 1) : 64u;
    do {
        value5 = value3;
        value3 = value5 << 1;
    } while (value5 < value13);
    value11 = clientstate::commanddata::get();
    value3 = allocblock(value5);
    copydest3 = copymemory(value3, value11, value10);
    freeblock(value11);
    clientstate::commanddata::set(copydest3);
    clientstate::commandcapacity::set(value5);
done52:;
    store<U8>((value3 + value10), 0u, 8u);
    clientstate::commandbytes::set(value13);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value3 = clientstate::commandcapacity::get();
    word0 = value3;
    value10 = value10 + 5u;
    if (word0 >= value10) {
        value3 = clientstate::commanddata::get();
        goto done56;
    }
    value3 = value3 ? (value3 << 1) : 64u;
    do {
        value5 = value3;
        value3 = value5 << 1;
    } while (value5 < value10);
    value11 = clientstate::commanddata::get();
    value3 = allocblock(value5);
    copydest4 = copymemory(value3, value11, value13);
    freeblock(value11);
    clientstate::commanddata::set(copydest4);
    clientstate::commandcapacity::set(value5);
done56:;
    store<U32>((value3 + value13), 0u, value6);
    clientstate::commandbytes::set(value10);
    value3 = U32(load<U8>(arg1, 13));
    value6 = U32(load<U8>(arg1, 12));
    value5 = U32(load<U8>(arg1, 11));
    if (load<U8>(value2, 192)) {
        value44 = ((F64((value3 & 255u))) * 0.0722) + (((F64((value5 & 255u))) * 0.2126) + ((F64((value6 & 255u))) * 0.7152));
        decimal0 = value44;
        if (U32(decimal0 < 4294967296.0) & U32(value44 >= 0.0)) {
            word0 = __builtin_wasm_trunc_u_i32_f64(value44);
            goto done60;
        }
        word0 = 0u;
    done60:;
        value5 = word0;
        value6 = word0;
        value3 = word0;
    }
    value9 = load<U8>(value2, 219);
    if (!value9) goto done62;
    value21 = 1.0f - (F32((F64(value9) / 255.0)));
    value20 = ((value21 * (F32(((F64((value3 & 255u))) / 255.0)))) + (F32((F64(U32(load<U8>(value2, 218))) / 255.0)))) * 255.0f;
    real0 = value20;
    if (U32(real0 < 4294967296.0f) & U32(value20 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value20);
        goto done63;
    }
    word0 = 0u;
done63:;
    value3 = word0;
    value20 = ((value21 * (F32(((F64((value6 & 255u))) / 255.0)))) + (F32((F64(U32(load<U8>(value2, 217))) / 255.0)))) * 255.0f;
    real0 = value20;
    if (U32(real0 < 4294967296.0f) & U32(value20 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value20);
        goto done65;
    }
    word0 = 0u;
done65:;
    value6 = word0;
    value20 = ((value21 * (F32(((F64((value5 & 255u))) / 255.0)))) + (F32((F64(U32(load<U8>(value2, 216))) / 255.0)))) * 255.0f;
    real0 = value20;
    if (U32(real0 < 4294967296.0f) & U32(value20 >= 0.0f)) {
        value5 = U32(__builtin_wasm_trunc_u_i32_f32(value20));
        goto done62;
    }
    value5 = 0u;
done62:;
    store<U8>(value2, 76, 0u);
    store<U8>(value2, 66, value3);
    store<U8>(value2, 65, value6);
    store<U8>(value2, 64, value5);
    setfillrgb(load<U32>(value2, 228), (value5 & 255u), (value6 & 255u), (value3 & 255u));
    real0 = load<F32>(value12, 4);
    value21 = load<F32>(arg2, 4);
    value20 = load<F32>(arg2, 0);
    value20 = F32(((F64((U32(value20 > value21) ? value21 : value20))) * -0.01));
    value36 = real0 - value20;
    value37 = load<F32>(value12, 0) - value20;
    value20 = value20 + value20;
    value38 = value20 + load<F32>(value12, 12);
    value23 = value20 + load<F32>(value12, 8);
    if (!load<U8>(value2, 48)) goto done68;
    store<U8>(value2, 48, 0u);
    if (load<U8>(value2, 144)) {
        value27 = load<F32>(value2, 0);
        value28 = load<F32>(value2, 4);
        value29 = load<F32>(value2, 8);
        value30 = load<F32>(value2, 12);
        value31 = load<F32>(value2, 120);
        value24 = load<F32>(value2, 104);
        value25 = load<F32>(value2, 112);
        value26 = load<F32>(value2, 124);
        value32 = load<F32>(value2, 108);
        value21 = load<F32>(value2, 16);
        value33 = load<F32>(value2, 116);
        value20 = load<F32>(value2, 20);
        store<F32>(frame, 28, (value26 + ((value32 * value21) + (value33 * value20))));
        store<F32>(frame, 24, (value31 + ((value24 * value21) + (value25 * value20))));
        value21 = value26 * 0.0f;
        store<F32>(frame, 20, (value21 + ((value32 * value29) + (value33 * value30))));
        value20 = value31 * 0.0f;
        store<F32>(frame, 16, (value20 + ((value24 * value29) + (value25 * value30))));
        store<F32>(frame, 12, (value21 + ((value32 * value27) + (value33 * value28))));
        store<F32>(frame, 8, (value20 + ((value24 * value27) + (value25 * value28))));
        goto done69;
    }
    store<U64>(frame, 24, load<U64>(value2, 16));
    store<U64>(frame, 16, load<U64>(value2, 8));
    store<U64>(frame, 8, load<U64>(value2, 0));
done69:;
    if (!(comparebytes(value14, (frame + 8u), 24u))) goto done68;
    store<U64>(value14, 0, load<U64>(frame, 8));
    store<U64>(value14, 16, load<U64>(frame, 24));
    store<U64>(value14, 8, load<U64>(frame, 16));
    word0 = load<U32>(value2, 228);
    real1 = load<F32>(frame, 8);
    real2 = load<F32>(frame, 12);
    real3 = load<F32>(frame, 16);
    real4 = load<F32>(frame, 20);
    real5 = load<F32>(frame, 24);
    settransform(word0, real1, real2, real3, real4, real5, load<F32>(frame, 28));
done68:;
    fillrect(load<U32>(value2, 228), value37, value36, value23, value38);
done24:;
    value5 = 1u;
    if (!(value7 & 1u)) goto repeat23;
    value45 = F64(value34);
    value20 = value34 + value41;
    value44 = U32(value20 > value39) ? value47 : F64(value20);
    value44 = value47 - (U32(value44 < value45) ? value45 : value44);
    value45 = value44 * value44;
    decimal0 = value45;
    value20 = value42 + 0.0f;
    value44 = value46 - (__builtin_wasm_max_f64((U32(value20 > value22) ? value46 : F64(value20)), 0.0));
    decimal1 = value44;
    if (!U32((decimal0 + (decimal1 * value44)) < 0.0025000000745058065)) {
        decimal0 = value45;
        value45 = F64(value35);
        value20 = value35 + value43;
        value44 = U32(value20 > value22) ? value46 : F64(value20);
        value44 = value46 - (U32(value44 < value45) ? value45 : value44);
        decimal1 = value44;
        if (!U32((decimal0 + (decimal1 * value44)) < 0.0025000000745058065)) goto done71;
    }
    value19 = 1u;
done71:;
    value15 = value15 + 8u;
    if (value15 != value18) goto repeat22;
    value2 = load<U32>(arg2, 24);
    value22 = load<F32>(arg1, 668);
branch21:;
    value7 = U32(load<U8>(arg1, 9));
    decimal0 = F64(U32(load<U8>(arg1, 10))) / 255.0;
    value44 = __builtin_sqrt(decimal0) * 0.8999999985098839;
    value44 = values379(((value44 * value44) * 255.0));
    decimal0 = value44;
    if (U32(decimal0 < 4294967296.0) & U32(value44 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value44);
        goto done73;
    }
    word0 = 0u;
done73:;
    value5 = word0;
    value21 = load<F32>(arg2, 0);
    value20 = load<F32>(arg2, 4);
    value3 = U32(load<U8>(arg1, 8));
    store<U8>(frame, 6, value5);
    word0 = frame;
    value44 = (__builtin_sqrt((F64(value3) / 255.0))) * 0.8999999985098839;
    value44 = values379(((value44 * value44) * 255.0));
    decimal1 = value44;
    if (U32(decimal1 < 4294967296.0) & U32(value44 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value44);
        goto done75;
    }
    word1 = 0u;
done75:;
    store<U8>(word0, 8, word1);
    word0 = frame;
    value44 = (__builtin_sqrt((F64(value7) / 255.0))) * 0.8999999985098839;
    value44 = values379(((value44 * value44) * 255.0));
    decimal1 = value44;
    if (U32(decimal1 < 4294967296.0) & U32(value44 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value44);
        goto done77;
    }
    word1 = 0u;
done77:;
    store<U8>(word0, 9, word1);
    store<U8>(frame, 10, value5);
    store<U16>(frame, 4, U32(load<U16>(frame, 8)));
    setfillcolor(value2, (frame + 4u));
    beginpath(load<U32>(value2, 228));
    applytransform(value2);
    value20 = U32(value20 < value21) ? value20 : value21;
    value21 = value20 * 0.10000000149011612f;
    value22 = value22 * value20;
    value20 = value20 * 0.05000000074505806f;
    arcpath(load<U32>(value2, 228), value21, value22, value20, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(value2, 228));
    store<U8>(frame, 2, U32(load<U8>(arg1, 10)));
    store<U16>(frame, 0, U32(load<U16>(arg1, 8)));
    setfillcolor(value2, frame);
    beginpath(load<U32>(value2, 228));
    applytransform(value2);
    arcpath(load<U32>(value2, 228), value21, value22, (F32((F64(value20) * 0.9))), 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(value2, 228));
    if (!(value17 | value19)) goto done80;
    if (load<U32>(arg1, 648) != 1u) goto done80;
    store<U32>(arg1, 648, 2u);
    goto done79;
done80:;
    decimal0 = F64(load<F32>(arg1, 664));
    word1 = load<U32>(arg1, 660);
    word1 = (word1 + (load<U32>(arg1, 652) << 3)) - 8u;
    if (!U32(decimal0 > ((F64((load<F32>(word1, 0) + 0.10000000149011612f))) + 0.2))) goto done79;
    real0 = load<F32>(5736328u, 0);
    real1 = load<F32>(5736312u, 0);
    real2 = load<F32>(value8, 16);
    real3 = load<F32>(value8, 0);
    value22 = load<F32>(arg2, 4);
    value20 = load<F32>(arg2, 0);
    value20 = U32(value20 > value22) ? value22 : value20;
    value22 = value20 * 0.10000000149011612f;
    real4 = load<F32>(value8, 8);
    value20 = load<F32>(arg1, 668) * value20;
    value21 = real2 + ((real3 * value22) + (real4 * value20));
    real2 = load<F32>(value8, 20);
    real3 = load<F32>(value8, 4) * value22;
    value20 = real2 + (real3 + (value20 * load<F32>(value8, 12)));
    value22 = real0 + ((real1 * value21) + (value20 * load<F32>(5736320u, 0)));
    real0 = load<F32>(5736324u, 0);
    real1 = load<F32>(5736308u, 0) * value21;
    value20 = real0 + (real1 + (load<F32>(5736316u, 0) * value20));
    value5 = 0u;
    do {
        word0 = load<U32>(5736332u, 0) + 48u;
        arg2 = owners628(word0);
        store<F32>(arg2, 0, (value20 + load<F32>(arg2, 0)));
        store<F32>(arg2, 4, (value22 + load<F32>(arg2, 4)));
        store<F32>(arg2, 12, (load<F32>(arg2, 12) + 0.0f));
        store<F32>(arg2, 16, (load<F32>(arg2, 16) + 0.0f));
        store<U16>(arg2, 8, U32(load<U16>(arg1, 8)));
        store<U8>(arg2, 10, U32(load<U8>(arg1, 10)));
        ++value5;
        word0 = value5;
    } while (word0 != 50u);
    indirect1525();
done79:;
    arg1 = copymemory(value8, value16, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 672);
}

// 原函式 5271
void owners5271(U32 input) {
    U32 word0;
    store<U32>(input, 0, 4559292u);
    store<U32>(input, 652, 0u);
    freeblock(load<U32>(input, 660));
    word0 = owners370((input + 16u));
    freeblock(input);
}

#include "functions.hpp"

// 回呼可能修改虛表指標，寫入後要從物件本身取回。
static inline void dispatchslot(U32 slot, U32 table, U32 output) {
    store<U32>(slot, 0, table);
    const U32 methods = load<U32>(slot, 0);
    const U32 invoke = load<U32>(methods, 8);
    reinterpret_cast<void(*)(U32, U32)>(invoke)(slot, output);
}

// 原函式 4046
void dispatch4046(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4484320, frame + 32);
    dispatchslot(frame + 24, 4484340, frame + 16);
    dispatchslot(frame + 8, 4484360, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4052
void dispatch4052(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4484500, frame + 32);
    dispatchslot(frame + 24, 4484520, frame + 16);
    dispatchslot(frame + 8, 4484540, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4056
void dispatch4056(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4484680, frame + 32);
    dispatchslot(frame + 24, 4484700, frame + 16);
    dispatchslot(frame + 8, 4484720, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4060
void dispatch4060(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4484820, frame + 32);
    dispatchslot(frame + 24, 4484840, frame + 16);
    dispatchslot(frame + 8, 4484860, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4068
void dispatch4068(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4485260, frame + 32);
    dispatchslot(frame + 24, 4485280, frame + 16);
    dispatchslot(frame + 8, 4485300, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4074
void dispatch4074(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4485080, frame + 32);
    dispatchslot(frame + 24, 4485160, output);
    dispatchslot(frame + 16, 4485380, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4079
void dispatch4079(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4485480, frame + 32);
    dispatchslot(frame + 24, 4485500, frame + 16);
    dispatchslot(frame + 8, 4485520, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4085
void dispatch4085(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4485640, frame + 32);
    dispatchslot(frame + 24, 4485660, frame + 16);
    dispatchslot(frame + 8, 4485680, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4087
void dispatch4087(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4484460, frame + 32);
    dispatchslot(frame + 24, 4484620, output);
    dispatchslot(frame + 16, 4485600, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4093
void dispatch4093(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4485880, frame + 32);
    dispatchslot(frame + 24, 4485900, frame + 16);
    dispatchslot(frame + 8, 4485920, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4098
void dispatch4098(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4486060, frame + 32);
    dispatchslot(frame + 24, 4486080, frame + 16);
    dispatchslot(frame + 8, 4486100, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4102
void dispatch4102(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4486240, frame + 32);
    dispatchslot(frame + 24, 4486260, frame + 16);
    dispatchslot(frame + 8, 4486280, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4106
void dispatch4106(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4486380, frame + 32);
    dispatchslot(frame + 24, 4486400, frame + 16);
    dispatchslot(frame + 8, 4486420, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4115
void dispatch4115(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4486820, frame + 32);
    dispatchslot(frame + 24, 4486840, frame + 16);
    dispatchslot(frame + 8, 4486860, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4120
void dispatch4120(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4486640, frame + 32);
    dispatchslot(frame + 24, 4486720, output);
    dispatchslot(frame + 16, 4486940, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4126
void dispatch4126(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4487040, frame + 32);
    dispatchslot(frame + 24, 4487060, frame + 16);
    dispatchslot(frame + 8, 4487080, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4131
void dispatch4131(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4487200, frame + 32);
    dispatchslot(frame + 24, 4487220, frame + 16);
    dispatchslot(frame + 8, 4487240, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4133
void dispatch4133(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4486020, frame + 32);
    dispatchslot(frame + 24, 4486180, output);
    dispatchslot(frame + 16, 4487160, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4138
void dispatch4138(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4487420, frame + 32);
    dispatchslot(frame + 24, 4487440, frame + 16);
    dispatchslot(frame + 8, 4487460, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4142
void dispatch4142(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4487600, frame + 32);
    dispatchslot(frame + 24, 4487620, frame + 16);
    dispatchslot(frame + 8, 4487640, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4145
void dispatch4145(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4487740, frame + 32);
    dispatchslot(frame + 24, 4487760, frame + 16);
    dispatchslot(frame + 8, 4487780, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4155
void dispatch4155(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4488180, frame + 32);
    dispatchslot(frame + 24, 4488200, frame + 16);
    dispatchslot(frame + 8, 4488220, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4161
void dispatch4161(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4488000, frame + 32);
    dispatchslot(frame + 24, 4488080, output);
    dispatchslot(frame + 16, 4488300, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4166
void dispatch4166(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4488400, frame + 32);
    dispatchslot(frame + 24, 4488420, frame + 16);
    dispatchslot(frame + 8, 4488440, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4172
void dispatch4172(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4488560, frame + 32);
    dispatchslot(frame + 24, 4488580, frame + 16);
    dispatchslot(frame + 8, 4488600, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4174
void dispatch4174(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4487380, frame + 32);
    dispatchslot(frame + 24, 4487540, output);
    dispatchslot(frame + 16, 4488520, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4177
void dispatch4177(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4488760, frame + 32);
    dispatchslot(frame + 24, 4488780, frame + 16);
    dispatchslot(frame + 8, 4488800, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4182
void dispatch4182(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4488940, frame + 32);
    dispatchslot(frame + 24, 4488960, frame + 16);
    dispatchslot(frame + 8, 4488980, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4185
void dispatch4185(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4489080, frame + 32);
    dispatchslot(frame + 24, 4489100, frame + 16);
    dispatchslot(frame + 8, 4489120, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4194
void dispatch4194(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4489520, frame + 32);
    dispatchslot(frame + 24, 4489540, frame + 16);
    dispatchslot(frame + 8, 4489560, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4199
void dispatch4199(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4489340, frame + 32);
    dispatchslot(frame + 24, 4489420, output);
    dispatchslot(frame + 16, 4489640, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4205
void dispatch4205(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4489740, frame + 32);
    dispatchslot(frame + 24, 4489760, frame + 16);
    dispatchslot(frame + 8, 4489780, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4210
void dispatch4210(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4489900, frame + 32);
    dispatchslot(frame + 24, 4489920, frame + 16);
    dispatchslot(frame + 8, 4489940, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4212
void dispatch4212(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4488720, frame + 32);
    dispatchslot(frame + 24, 4488880, output);
    dispatchslot(frame + 16, 4489860, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4216
void dispatch4216(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4490100, frame + 32);
    dispatchslot(frame + 24, 4490120, frame + 16);
    dispatchslot(frame + 8, 4490140, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4219
void dispatch4219(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4490240, frame + 32);
    dispatchslot(frame + 24, 4490260, frame + 16);
    dispatchslot(frame + 8, 4490280, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4228
void dispatch4228(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4490680, frame + 32);
    dispatchslot(frame + 24, 4490700, frame + 16);
    dispatchslot(frame + 8, 4490720, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4233
void dispatch4233(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4490500, frame + 32);
    dispatchslot(frame + 24, 4490580, output);
    dispatchslot(frame + 16, 4490800, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4239
void dispatch4239(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4490900, frame + 32);
    dispatchslot(frame + 24, 4490920, frame + 16);
    dispatchslot(frame + 8, 4490940, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4244
void dispatch4244(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4491100, frame + 32);
    dispatchslot(frame + 24, 4491120, frame + 16);
    dispatchslot(frame + 8, 4491140, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4248
void dispatch4248(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4491240, frame + 32);
    dispatchslot(frame + 24, 4491260, frame + 16);
    dispatchslot(frame + 8, 4491280, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4256
void dispatch4256(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4491680, frame + 32);
    dispatchslot(frame + 24, 4491700, frame + 16);
    dispatchslot(frame + 8, 4491720, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4263
void dispatch4263(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4491500, frame + 32);
    dispatchslot(frame + 24, 4491580, output);
    dispatchslot(frame + 16, 4491800, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4268
void dispatch4268(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4491900, frame + 32);
    dispatchslot(frame + 24, 4491920, frame + 16);
    dispatchslot(frame + 8, 4491940, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4273
void dispatch4273(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4492060, frame + 32);
    dispatchslot(frame + 24, 4492080, frame + 16);
    dispatchslot(frame + 8, 4492100, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4276
void dispatch4276(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4492200, frame + 32);
    dispatchslot(frame + 24, 4492220, frame + 16);
    dispatchslot(frame + 8, 4492240, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4285
void dispatch4285(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4492640, frame + 32);
    dispatchslot(frame + 24, 4492660, frame + 16);
    dispatchslot(frame + 8, 4492680, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4290
void dispatch4290(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4492460, frame + 32);
    dispatchslot(frame + 24, 4492540, output);
    dispatchslot(frame + 16, 4492760, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4296
void dispatch4296(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4492860, frame + 32);
    dispatchslot(frame + 24, 4492880, frame + 16);
    dispatchslot(frame + 8, 4492900, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4306
void dispatch4306(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4493340, frame + 32);
    dispatchslot(frame + 24, 4493360, frame + 16);
    dispatchslot(frame + 8, 4493380, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4311
void dispatch4311(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4493160, frame + 32);
    dispatchslot(frame + 24, 4493240, output);
    dispatchslot(frame + 16, 4493460, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4322
void dispatch4322(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4493880, frame + 32);
    dispatchslot(frame + 24, 4493900, frame + 16);
    dispatchslot(frame + 8, 4493920, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4328
void dispatch4328(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4493700, frame + 32);
    dispatchslot(frame + 24, 4493780, output);
    dispatchslot(frame + 16, 4494000, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4339
void dispatch4339(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4494400, frame + 32);
    dispatchslot(frame + 24, 4494420, frame + 16);
    dispatchslot(frame + 8, 4494440, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4344
void dispatch4344(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4494220, frame + 32);
    dispatchslot(frame + 24, 4494300, output);
    dispatchslot(frame + 16, 4494520, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4352
void dispatch4352(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4494840, frame + 32);
    dispatchslot(frame + 24, 4494860, frame + 16);
    dispatchslot(frame + 8, 4494880, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4357
void dispatch4357(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4494660, frame + 32);
    dispatchslot(frame + 24, 4494740, output);
    dispatchslot(frame + 16, 4494960, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4364
void dispatch4364(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4495240, frame + 32);
    dispatchslot(frame + 24, 4495260, frame + 16);
    dispatchslot(frame + 8, 4495280, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4371
void dispatch4371(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4495060, frame + 32);
    dispatchslot(frame + 24, 4495140, output);
    dispatchslot(frame + 16, 4495360, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4375
void dispatch4375(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4495580, frame + 32);
    dispatchslot(frame + 24, 4495600, frame + 16);
    dispatchslot(frame + 8, 4495620, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4382
void dispatch4382(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4495820, frame + 32);
    dispatchslot(frame + 24, 4495840, frame + 16);
    dispatchslot(frame + 8, 4495860, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4387
void dispatch4387(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4496000, frame + 32);
    dispatchslot(frame + 24, 4496020, frame + 16);
    dispatchslot(frame + 8, 4496040, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4391
void dispatch4391(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4496180, frame + 32);
    dispatchslot(frame + 24, 4496200, frame + 16);
    dispatchslot(frame + 8, 4496220, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4395
void dispatch4395(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4496320, frame + 32);
    dispatchslot(frame + 24, 4496340, frame + 16);
    dispatchslot(frame + 8, 4496360, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4416
void dispatch4416(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4496980, frame + 32);
    dispatchslot(frame + 24, 4497000, frame + 16);
    dispatchslot(frame + 8, 4497020, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4421
void dispatch4421(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4497140, frame + 32);
    dispatchslot(frame + 24, 4497160, frame + 16);
    dispatchslot(frame + 8, 4497180, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4437
void dispatch4437(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4497560, frame + 32);
    dispatchslot(frame + 24, 4497580, frame + 16);
    dispatchslot(frame + 8, 4497600, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4442
void dispatch4442(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4497380, frame + 32);
    dispatchslot(frame + 24, 4497460, output);
    dispatchslot(frame + 16, 4497680, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4452
void dispatch4452(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4498060, frame + 32);
    dispatchslot(frame + 24, 4498080, frame + 16);
    dispatchslot(frame + 8, 4498100, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4458
void dispatch4458(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4497880, frame + 32);
    dispatchslot(frame + 24, 4497960, output);
    dispatchslot(frame + 16, 4498180, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4467
void dispatch4467(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4498300, frame + 32);
    dispatchslot(frame + 24, 4498320, frame + 16);
    dispatchslot(frame + 8, 4498340, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4471
void dispatch4471(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4498440, frame + 32);
    dispatchslot(frame + 24, 4498460, frame + 16);
    dispatchslot(frame + 8, 4498480, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4481
void dispatch4481(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4498880, frame + 32);
    dispatchslot(frame + 24, 4498900, frame + 16);
    dispatchslot(frame + 8, 4498920, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4486
void dispatch4486(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4498700, frame + 32);
    dispatchslot(frame + 24, 4498780, output);
    dispatchslot(frame + 16, 4499000, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4492
void dispatch4492(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4499100, frame + 32);
    dispatchslot(frame + 24, 4499120, frame + 16);
    dispatchslot(frame + 8, 4499140, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4498
void dispatch4498(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4499280, frame + 32);
    dispatchslot(frame + 24, 4499300, frame + 16);
    dispatchslot(frame + 8, 4499320, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4501
void dispatch4501(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4499420, frame + 32);
    dispatchslot(frame + 24, 4499440, frame + 16);
    dispatchslot(frame + 8, 4499460, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4510
void dispatch4510(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4499860, frame + 32);
    dispatchslot(frame + 24, 4499880, frame + 16);
    dispatchslot(frame + 8, 4499900, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4516
void dispatch4516(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4499680, frame + 32);
    dispatchslot(frame + 24, 4499760, output);
    dispatchslot(frame + 16, 4499980, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4521
void dispatch4521(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4500080, frame + 32);
    dispatchslot(frame + 24, 4500100, frame + 16);
    dispatchslot(frame + 8, 4500120, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4531
void dispatch4531(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4500320, frame + 32);
    dispatchslot(frame + 24, 4500340, frame + 16);
    dispatchslot(frame + 8, 4500360, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4537
void dispatch4537(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4500500, frame + 32);
    dispatchslot(frame + 24, 4500520, frame + 16);
    dispatchslot(frame + 8, 4500540, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4541
void dispatch4541(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4500680, frame + 32);
    dispatchslot(frame + 24, 4500700, frame + 16);
    dispatchslot(frame + 8, 4500720, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4544
void dispatch4544(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4500820, frame + 32);
    dispatchslot(frame + 24, 4500840, frame + 16);
    dispatchslot(frame + 8, 4500860, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4553
void dispatch4553(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4501260, frame + 32);
    dispatchslot(frame + 24, 4501280, frame + 16);
    dispatchslot(frame + 8, 4501300, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4559
void dispatch4559(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4501080, frame + 32);
    dispatchslot(frame + 24, 4501160, output);
    dispatchslot(frame + 16, 4501380, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4564
void dispatch4564(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4501480, frame + 32);
    dispatchslot(frame + 24, 4501500, frame + 16);
    dispatchslot(frame + 8, 4501520, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4570
void dispatch4570(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4501640, frame + 32);
    dispatchslot(frame + 24, 4501660, frame + 16);
    dispatchslot(frame + 8, 4501680, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4572
void dispatch4572(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4500460, frame + 32);
    dispatchslot(frame + 24, 4500620, output);
    dispatchslot(frame + 16, 4501600, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4580
void dispatch4580(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4501860, frame + 32);
    dispatchslot(frame + 24, 4501880, frame + 16);
    dispatchslot(frame + 8, 4501900, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4584
void dispatch4584(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4502040, frame + 32);
    dispatchslot(frame + 24, 4502060, frame + 16);
    dispatchslot(frame + 8, 4502080, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4587
void dispatch4587(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4502180, frame + 32);
    dispatchslot(frame + 24, 4502200, frame + 16);
    dispatchslot(frame + 8, 4502220, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4596
void dispatch4596(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4502620, frame + 32);
    dispatchslot(frame + 24, 4502640, frame + 16);
    dispatchslot(frame + 8, 4502660, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4602
void dispatch4602(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4502440, frame + 32);
    dispatchslot(frame + 24, 4502520, output);
    dispatchslot(frame + 16, 4502740, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4607
void dispatch4607(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4502840, frame + 32);
    dispatchslot(frame + 24, 4502860, frame + 16);
    dispatchslot(frame + 8, 4502880, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4613
void dispatch4613(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4503000, frame + 32);
    dispatchslot(frame + 24, 4503020, frame + 16);
    dispatchslot(frame + 8, 4503040, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4615
void dispatch4615(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4501820, frame + 32);
    dispatchslot(frame + 24, 4501980, output);
    dispatchslot(frame + 16, 4502960, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4618
void dispatch4618(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4503200, frame + 32);
    dispatchslot(frame + 24, 4503220, frame + 16);
    dispatchslot(frame + 8, 4503240, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4622
void dispatch4622(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4503380, frame + 32);
    dispatchslot(frame + 24, 4503400, frame + 16);
    dispatchslot(frame + 8, 4503420, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4626
void dispatch4626(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4503520, frame + 32);
    dispatchslot(frame + 24, 4503540, frame + 16);
    dispatchslot(frame + 8, 4503560, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4635
void dispatch4635(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4503960, frame + 32);
    dispatchslot(frame + 24, 4503980, frame + 16);
    dispatchslot(frame + 8, 4504000, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4640
void dispatch4640(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4503780, frame + 32);
    dispatchslot(frame + 24, 4503860, output);
    dispatchslot(frame + 16, 4504080, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4646
void dispatch4646(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4504180, frame + 32);
    dispatchslot(frame + 24, 4504200, frame + 16);
    dispatchslot(frame + 8, 4504220, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4651
void dispatch4651(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4504340, frame + 32);
    dispatchslot(frame + 24, 4504360, frame + 16);
    dispatchslot(frame + 8, 4504380, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4653
void dispatch4653(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4503160, frame + 32);
    dispatchslot(frame + 24, 4503320, output);
    dispatchslot(frame + 16, 4504300, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4657
void dispatch4657(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4504540, frame + 32);
    dispatchslot(frame + 24, 4504560, frame + 16);
    dispatchslot(frame + 8, 4504580, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4660
void dispatch4660(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4504680, frame + 32);
    dispatchslot(frame + 24, 4504700, frame + 16);
    dispatchslot(frame + 8, 4504720, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4669
void dispatch4669(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4505120, frame + 32);
    dispatchslot(frame + 24, 4505140, frame + 16);
    dispatchslot(frame + 8, 4505160, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4674
void dispatch4674(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4504940, frame + 32);
    dispatchslot(frame + 24, 4505020, output);
    dispatchslot(frame + 16, 4505240, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4680
void dispatch4680(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4505340, frame + 32);
    dispatchslot(frame + 24, 4505360, frame + 16);
    dispatchslot(frame + 8, 4505380, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4685
void dispatch4685(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4505540, frame + 32);
    dispatchslot(frame + 24, 4505560, frame + 16);
    dispatchslot(frame + 8, 4505580, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4688
void dispatch4688(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4505680, frame + 32);
    dispatchslot(frame + 24, 4505700, frame + 16);
    dispatchslot(frame + 8, 4505720, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4697
void dispatch4697(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4506120, frame + 32);
    dispatchslot(frame + 24, 4506140, frame + 16);
    dispatchslot(frame + 8, 4506160, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4704
void dispatch4704(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4505940, frame + 32);
    dispatchslot(frame + 24, 4506020, output);
    dispatchslot(frame + 16, 4506240, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4709
void dispatch4709(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4506340, frame + 32);
    dispatchslot(frame + 24, 4506360, frame + 16);
    dispatchslot(frame + 8, 4506380, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4713
void dispatch4713(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4506500, frame + 32);
    dispatchslot(frame + 24, 4506520, frame + 16);
    dispatchslot(frame + 8, 4506540, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4716
void dispatch4716(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4506640, frame + 32);
    dispatchslot(frame + 24, 4506660, frame + 16);
    dispatchslot(frame + 8, 4506680, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4725
void dispatch4725(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4507080, frame + 32);
    dispatchslot(frame + 24, 4507100, frame + 16);
    dispatchslot(frame + 8, 4507120, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4730
void dispatch4730(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4506900, frame + 32);
    dispatchslot(frame + 24, 4506980, output);
    dispatchslot(frame + 16, 4507200, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4736
void dispatch4736(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4507300, frame + 32);
    dispatchslot(frame + 24, 4507320, frame + 16);
    dispatchslot(frame + 8, 4507340, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4745
void dispatch4745(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4507780, frame + 32);
    dispatchslot(frame + 24, 4507800, frame + 16);
    dispatchslot(frame + 8, 4507820, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4750
void dispatch4750(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4507600, frame + 32);
    dispatchslot(frame + 24, 4507680, output);
    dispatchslot(frame + 16, 4507900, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4761
void dispatch4761(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4508320, frame + 32);
    dispatchslot(frame + 24, 4508340, frame + 16);
    dispatchslot(frame + 8, 4508360, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4767
void dispatch4767(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4508140, frame + 32);
    dispatchslot(frame + 24, 4508220, output);
    dispatchslot(frame + 16, 4508440, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4778
void dispatch4778(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4508840, frame + 32);
    dispatchslot(frame + 24, 4508860, frame + 16);
    dispatchslot(frame + 8, 4508880, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4783
void dispatch4783(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4508660, frame + 32);
    dispatchslot(frame + 24, 4508740, output);
    dispatchslot(frame + 16, 4508960, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4791
void dispatch4791(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4509280, frame + 32);
    dispatchslot(frame + 24, 4509300, frame + 16);
    dispatchslot(frame + 8, 4509320, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4796
void dispatch4796(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4509100, frame + 32);
    dispatchslot(frame + 24, 4509180, output);
    dispatchslot(frame + 16, 4509400, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4803
void dispatch4803(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4509680, frame + 32);
    dispatchslot(frame + 24, 4509700, frame + 16);
    dispatchslot(frame + 8, 4509720, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4808
void dispatch4808(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4509500, frame + 32);
    dispatchslot(frame + 24, 4509580, output);
    dispatchslot(frame + 16, 4509800, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4813
void dispatch4813(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4510020, frame + 32);
    dispatchslot(frame + 24, 4510040, frame + 16);
    dispatchslot(frame + 8, 4510060, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4819
void dispatch4819(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4510260, frame + 32);
    dispatchslot(frame + 24, 4510280, frame + 16);
    dispatchslot(frame + 8, 4510300, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4825
void dispatch4825(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4510440, frame + 32);
    dispatchslot(frame + 24, 4510460, frame + 16);
    dispatchslot(frame + 8, 4510480, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4829
void dispatch4829(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4510620, frame + 32);
    dispatchslot(frame + 24, 4510640, frame + 16);
    dispatchslot(frame + 8, 4510660, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4833
void dispatch4833(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4510760, frame + 32);
    dispatchslot(frame + 24, 4510780, frame + 16);
    dispatchslot(frame + 8, 4510800, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4843
void dispatch4843(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4511200, frame + 32);
    dispatchslot(frame + 24, 4511220, frame + 16);
    dispatchslot(frame + 8, 4511240, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4848
void dispatch4848(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4511020, frame + 32);
    dispatchslot(frame + 24, 4511100, output);
    dispatchslot(frame + 16, 4511320, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4854
void dispatch4854(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4511420, frame + 32);
    dispatchslot(frame + 24, 4511440, frame + 16);
    dispatchslot(frame + 8, 4511460, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4859
void dispatch4859(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4511580, frame + 32);
    dispatchslot(frame + 24, 4511600, frame + 16);
    dispatchslot(frame + 8, 4511620, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4861
void dispatch4861(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4510400, frame + 32);
    dispatchslot(frame + 24, 4510560, output);
    dispatchslot(frame + 16, 4511540, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4866
void dispatch4866(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4509080, frame + 32);
    dispatchslot(frame + 24, 4509480, frame + 16);
    dispatchslot(frame + 8, 4509880, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4874
void dispatch4874(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4512000, frame + 32);
    dispatchslot(frame + 24, 4512020, frame + 16);
    dispatchslot(frame + 8, 4512040, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4880
void dispatch4880(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4511820, frame + 32);
    dispatchslot(frame + 24, 4511900, output);
    dispatchslot(frame + 16, 4512120, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4890
void dispatch4890(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4512500, frame + 32);
    dispatchslot(frame + 24, 4512520, frame + 16);
    dispatchslot(frame + 8, 4512540, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4895
void dispatch4895(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4512320, frame + 32);
    dispatchslot(frame + 24, 4512400, output);
    dispatchslot(frame + 16, 4512620, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4898
void dispatch4898(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4509060, output);
    dispatchslot(frame + 32, 4511700, frame + 24);
    dispatchslot(frame + 16, 4512200, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4905
void dispatch4905(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4512740, frame + 32);
    dispatchslot(frame + 24, 4512760, frame + 16);
    dispatchslot(frame + 8, 4512780, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4909
void dispatch4909(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4512880, frame + 32);
    dispatchslot(frame + 24, 4512900, frame + 16);
    dispatchslot(frame + 8, 4512920, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4917
void dispatch4917(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4513320, frame + 32);
    dispatchslot(frame + 24, 4513340, frame + 16);
    dispatchslot(frame + 8, 4513360, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4923
void dispatch4923(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4513140, frame + 32);
    dispatchslot(frame + 24, 4513220, output);
    dispatchslot(frame + 16, 4513440, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4928
void dispatch4928(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4513540, frame + 32);
    dispatchslot(frame + 24, 4513560, frame + 16);
    dispatchslot(frame + 8, 4513580, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4935
void dispatch4935(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4513720, frame + 32);
    dispatchslot(frame + 24, 4513740, frame + 16);
    dispatchslot(frame + 8, 4513760, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4938
void dispatch4938(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4513860, frame + 32);
    dispatchslot(frame + 24, 4513880, frame + 16);
    dispatchslot(frame + 8, 4513900, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4947
void dispatch4947(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4514300, frame + 32);
    dispatchslot(frame + 24, 4514320, frame + 16);
    dispatchslot(frame + 8, 4514340, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4952
void dispatch4952(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4514120, frame + 32);
    dispatchslot(frame + 24, 4514200, output);
    dispatchslot(frame + 16, 4514420, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4957
void dispatch4957(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4514520, frame + 32);
    dispatchslot(frame + 24, 4514540, frame + 16);
    dispatchslot(frame + 8, 4514560, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4960
void dispatch4960(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4504480, frame + 32);
    dispatchslot(frame + 24, 4505460, output);
    dispatchslot(frame + 16, 4513660, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4967
void dispatch4967(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4514760, frame + 32);
    dispatchslot(frame + 24, 4514780, frame + 16);
    dispatchslot(frame + 8, 4514800, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4972
void dispatch4972(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4514940, frame + 32);
    dispatchslot(frame + 24, 4514960, frame + 16);
    dispatchslot(frame + 8, 4514980, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4976
void dispatch4976(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4515120, frame + 32);
    dispatchslot(frame + 24, 4515140, frame + 16);
    dispatchslot(frame + 8, 4515160, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4979
void dispatch4979(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4515260, frame + 32);
    dispatchslot(frame + 24, 4515280, frame + 16);
    dispatchslot(frame + 8, 4515300, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4988
void dispatch4988(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4515700, frame + 32);
    dispatchslot(frame + 24, 4515720, frame + 16);
    dispatchslot(frame + 8, 4515740, output);
    clientmem::popframe(frame, 48);
}

// 原函式 4993
void dispatch4993(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4515520, frame + 32);
    dispatchslot(frame + 24, 4515600, output);
    dispatchslot(frame + 16, 4515820, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 4998
void dispatch4998(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4515920, frame + 32);
    dispatchslot(frame + 24, 4515940, frame + 16);
    dispatchslot(frame + 8, 4515960, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5003
void dispatch5003(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4516080, frame + 32);
    dispatchslot(frame + 24, 4516100, frame + 16);
    dispatchslot(frame + 8, 4516120, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5006
void dispatch5006(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4514900, frame + 32);
    dispatchslot(frame + 24, 4515060, output);
    dispatchslot(frame + 16, 4516040, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 5012
void dispatch5012(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4516320, frame + 32);
    dispatchslot(frame + 24, 4516340, frame + 16);
    dispatchslot(frame + 8, 4516360, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5018
void dispatch5018(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4516560, frame + 32);
    dispatchslot(frame + 24, 4516580, frame + 16);
    dispatchslot(frame + 8, 4516600, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5023
void dispatch5023(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4516740, frame + 32);
    dispatchslot(frame + 24, 4516760, frame + 16);
    dispatchslot(frame + 8, 4516780, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5028
void dispatch5028(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4516920, frame + 32);
    dispatchslot(frame + 24, 4516940, frame + 16);
    dispatchslot(frame + 8, 4516960, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5031
void dispatch5031(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4517060, frame + 32);
    dispatchslot(frame + 24, 4517080, frame + 16);
    dispatchslot(frame + 8, 4517100, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5040
void dispatch5040(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4517500, frame + 32);
    dispatchslot(frame + 24, 4517520, frame + 16);
    dispatchslot(frame + 8, 4517540, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5045
void dispatch5045(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4517320, frame + 32);
    dispatchslot(frame + 24, 4517400, output);
    dispatchslot(frame + 16, 4517620, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 5051
void dispatch5051(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4517720, frame + 32);
    dispatchslot(frame + 24, 4517740, frame + 16);
    dispatchslot(frame + 8, 4517760, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5056
void dispatch5056(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4517880, frame + 32);
    dispatchslot(frame + 24, 4517900, frame + 16);
    dispatchslot(frame + 8, 4517920, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5058
void dispatch5058(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4516700, frame + 32);
    dispatchslot(frame + 24, 4516860, output);
    dispatchslot(frame + 16, 4517840, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 5064
void dispatch5064(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4430504, frame + 32);
    dispatchslot(frame + 24, 4430524, frame + 16);
    dispatchslot(frame + 8, 4430544, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5070
void dispatch5070(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4430684, frame + 32);
    dispatchslot(frame + 24, 4430704, frame + 16);
    dispatchslot(frame + 8, 4430724, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5074
void dispatch5074(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4430864, frame + 32);
    dispatchslot(frame + 24, 4430884, frame + 16);
    dispatchslot(frame + 8, 4430904, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5077
void dispatch5077(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4431004, frame + 32);
    dispatchslot(frame + 24, 4431024, frame + 16);
    dispatchslot(frame + 8, 4431044, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5087
void dispatch5087(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4431444, frame + 32);
    dispatchslot(frame + 24, 4431464, frame + 16);
    dispatchslot(frame + 8, 4431484, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5093
void dispatch5093(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4431264, frame + 32);
    dispatchslot(frame + 24, 4431344, output);
    dispatchslot(frame + 16, 4431564, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 5098
void dispatch5098(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4431664, frame + 32);
    dispatchslot(frame + 24, 4431684, frame + 16);
    dispatchslot(frame + 8, 4431704, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5104
void dispatch5104(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4431824, frame + 32);
    dispatchslot(frame + 24, 4431844, frame + 16);
    dispatchslot(frame + 8, 4431864, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5106
void dispatch5106(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4430644, frame + 32);
    dispatchslot(frame + 24, 4430804, output);
    dispatchslot(frame + 16, 4431784, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 5477
void dispatch5477(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4424436, frame + 32);
    dispatchslot(frame + 24, 4424456, frame + 16);
    dispatchslot(frame + 8, 4424476, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5482
void dispatch5482(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4424256, frame + 32);
    dispatchslot(frame + 24, 4424336, output);
    dispatchslot(frame + 16, 4424556, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 5488
void dispatch5488(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4424836, frame + 32);
    dispatchslot(frame + 24, 4424856, frame + 16);
    dispatchslot(frame + 8, 4424876, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5493
void dispatch5493(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4424656, frame + 32);
    dispatchslot(frame + 24, 4424736, output);
    dispatchslot(frame + 16, 4424956, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 5497
void dispatch5497(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4425176, frame + 32);
    dispatchslot(frame + 24, 4425196, frame + 16);
    dispatchslot(frame + 8, 4425216, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5503
void dispatch5503(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4425416, frame + 32);
    dispatchslot(frame + 24, 4425436, frame + 16);
    dispatchslot(frame + 8, 4425456, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5508
void dispatch5508(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4425596, frame + 32);
    dispatchslot(frame + 24, 4425616, frame + 16);
    dispatchslot(frame + 8, 4425636, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5512
void dispatch5512(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4425776, frame + 32);
    dispatchslot(frame + 24, 4425796, frame + 16);
    dispatchslot(frame + 8, 4425816, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5515
void dispatch5515(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4425916, frame + 32);
    dispatchslot(frame + 24, 4425936, frame + 16);
    dispatchslot(frame + 8, 4425956, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5526
void dispatch5526(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4426356, frame + 32);
    dispatchslot(frame + 24, 4426376, frame + 16);
    dispatchslot(frame + 8, 4426396, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5531
void dispatch5531(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4426176, frame + 32);
    dispatchslot(frame + 24, 4426256, output);
    dispatchslot(frame + 16, 4426476, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 5536
void dispatch5536(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4426576, frame + 32);
    dispatchslot(frame + 24, 4426596, frame + 16);
    dispatchslot(frame + 8, 4426616, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5542
void dispatch5542(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4426736, frame + 32);
    dispatchslot(frame + 24, 4426756, frame + 16);
    dispatchslot(frame + 8, 4426776, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5544
void dispatch5544(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4425556, frame + 32);
    dispatchslot(frame + 24, 4425716, output);
    dispatchslot(frame + 16, 4426696, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 5549
void dispatch5549(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4424236, frame + 32);
    dispatchslot(frame + 24, 4424636, frame + 16);
    dispatchslot(frame + 8, 4425036, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5557
void dispatch5557(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4427156, frame + 32);
    dispatchslot(frame + 24, 4427176, frame + 16);
    dispatchslot(frame + 8, 4427196, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5562
void dispatch5562(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4426976, frame + 32);
    dispatchslot(frame + 24, 4427056, output);
    dispatchslot(frame + 16, 4427276, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 5572
void dispatch5572(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4427656, frame + 32);
    dispatchslot(frame + 24, 4427676, frame + 16);
    dispatchslot(frame + 8, 4427696, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5577
void dispatch5577(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4427476, frame + 32);
    dispatchslot(frame + 24, 4427556, output);
    dispatchslot(frame + 16, 4427776, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 5579
void dispatch5579(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4424216, output);
    dispatchslot(frame + 32, 4426856, frame + 24);
    dispatchslot(frame + 16, 4427356, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 5628
void dispatch5628(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4436260, frame + 32);
    dispatchslot(frame + 24, 4436280, frame + 16);
    dispatchslot(frame + 8, 4436300, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5633
void dispatch5633(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4436440, frame + 32);
    dispatchslot(frame + 24, 4436460, frame + 16);
    dispatchslot(frame + 8, 4436480, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5637
void dispatch5637(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4436620, frame + 32);
    dispatchslot(frame + 24, 4436640, frame + 16);
    dispatchslot(frame + 8, 4436660, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5640
void dispatch5640(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4436760, frame + 32);
    dispatchslot(frame + 24, 4436780, frame + 16);
    dispatchslot(frame + 8, 4436800, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5648
void dispatch5648(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4437200, frame + 32);
    dispatchslot(frame + 24, 4437220, frame + 16);
    dispatchslot(frame + 8, 4437240, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5653
void dispatch5653(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4437020, frame + 32);
    dispatchslot(frame + 24, 4437100, output);
    dispatchslot(frame + 16, 4437320, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 5658
void dispatch5658(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4437420, frame + 32);
    dispatchslot(frame + 24, 4437440, frame + 16);
    dispatchslot(frame + 8, 4437460, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5663
void dispatch5663(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4437580, frame + 32);
    dispatchslot(frame + 24, 4437600, frame + 16);
    dispatchslot(frame + 8, 4437620, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5665
void dispatch5665(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4436400, frame + 32);
    dispatchslot(frame + 24, 4436560, output);
    dispatchslot(frame + 16, 4437540, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 5670
void dispatch5670(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4437820, frame + 32);
    dispatchslot(frame + 24, 4437840, frame + 16);
    dispatchslot(frame + 8, 4437860, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5675
void dispatch5675(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4438000, frame + 32);
    dispatchslot(frame + 24, 4438020, frame + 16);
    dispatchslot(frame + 8, 4438040, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5679
void dispatch5679(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4438180, frame + 32);
    dispatchslot(frame + 24, 4438200, frame + 16);
    dispatchslot(frame + 8, 4438220, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5682
void dispatch5682(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4438320, frame + 32);
    dispatchslot(frame + 24, 4438340, frame + 16);
    dispatchslot(frame + 8, 4438360, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5690
void dispatch5690(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4438760, frame + 32);
    dispatchslot(frame + 24, 4438780, frame + 16);
    dispatchslot(frame + 8, 4438800, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5695
void dispatch5695(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4438580, frame + 32);
    dispatchslot(frame + 24, 4438660, output);
    dispatchslot(frame + 16, 4438880, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 5700
void dispatch5700(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4438980, frame + 32);
    dispatchslot(frame + 24, 4439000, frame + 16);
    dispatchslot(frame + 8, 4439020, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5706
void dispatch5706(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4439140, frame + 32);
    dispatchslot(frame + 24, 4439160, frame + 16);
    dispatchslot(frame + 8, 4439180, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5708
void dispatch5708(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4437960, frame + 32);
    dispatchslot(frame + 24, 4438120, output);
    dispatchslot(frame + 16, 4439100, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 5712
void dispatch5712(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4439360, frame + 32);
    dispatchslot(frame + 24, 4439380, frame + 16);
    dispatchslot(frame + 8, 4439400, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5716
void dispatch5716(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4439540, frame + 32);
    dispatchslot(frame + 24, 4439560, frame + 16);
    dispatchslot(frame + 8, 4439580, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5719
void dispatch5719(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4439680, frame + 32);
    dispatchslot(frame + 24, 4439700, frame + 16);
    dispatchslot(frame + 8, 4439720, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5727
void dispatch5727(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4440120, frame + 32);
    dispatchslot(frame + 24, 4440140, frame + 16);
    dispatchslot(frame + 8, 4440160, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5732
void dispatch5732(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4439940, frame + 32);
    dispatchslot(frame + 24, 4440020, output);
    dispatchslot(frame + 16, 4440240, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 5737
void dispatch5737(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4440340, frame + 32);
    dispatchslot(frame + 24, 4440360, frame + 16);
    dispatchslot(frame + 8, 4440380, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5742
void dispatch5742(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4440500, frame + 32);
    dispatchslot(frame + 24, 4440520, frame + 16);
    dispatchslot(frame + 8, 4440540, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5744
void dispatch5744(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4439320, frame + 32);
    dispatchslot(frame + 24, 4439480, output);
    dispatchslot(frame + 16, 4440460, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 5747
void dispatch5747(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4440700, frame + 32);
    dispatchslot(frame + 24, 4440720, frame + 16);
    dispatchslot(frame + 8, 4440740, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5751
void dispatch5751(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4440880, frame + 32);
    dispatchslot(frame + 24, 4440900, frame + 16);
    dispatchslot(frame + 8, 4440920, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5754
void dispatch5754(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4441020, frame + 32);
    dispatchslot(frame + 24, 4441040, frame + 16);
    dispatchslot(frame + 8, 4441060, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5762
void dispatch5762(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4441460, frame + 32);
    dispatchslot(frame + 24, 4441480, frame + 16);
    dispatchslot(frame + 8, 4441500, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5767
void dispatch5767(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4441280, frame + 32);
    dispatchslot(frame + 24, 4441360, output);
    dispatchslot(frame + 16, 4441580, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 5772
void dispatch5772(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4441680, frame + 32);
    dispatchslot(frame + 24, 4441700, frame + 16);
    dispatchslot(frame + 8, 4441720, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5777
void dispatch5777(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4441840, frame + 32);
    dispatchslot(frame + 24, 4441860, frame + 16);
    dispatchslot(frame + 8, 4441880, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5779
void dispatch5779(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4440660, frame + 32);
    dispatchslot(frame + 24, 4440820, output);
    dispatchslot(frame + 16, 4441800, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 5782
void dispatch5782(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4442040, frame + 32);
    dispatchslot(frame + 24, 4442060, frame + 16);
    dispatchslot(frame + 8, 4442080, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5785
void dispatch5785(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4442180, frame + 32);
    dispatchslot(frame + 24, 4442200, frame + 16);
    dispatchslot(frame + 8, 4442220, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5794
void dispatch5794(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4442620, frame + 32);
    dispatchslot(frame + 24, 4442640, frame + 16);
    dispatchslot(frame + 8, 4442660, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5799
void dispatch5799(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4442440, frame + 32);
    dispatchslot(frame + 24, 4442520, output);
    dispatchslot(frame + 16, 4442740, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 5805
void dispatch5805(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4442840, frame + 32);
    dispatchslot(frame + 24, 4442860, frame + 16);
    dispatchslot(frame + 8, 4442880, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5810
void dispatch5810(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4443040, frame + 32);
    dispatchslot(frame + 24, 4443060, frame + 16);
    dispatchslot(frame + 8, 4443080, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5813
void dispatch5813(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4443180, frame + 32);
    dispatchslot(frame + 24, 4443200, frame + 16);
    dispatchslot(frame + 8, 4443220, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5821
void dispatch5821(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4443620, frame + 32);
    dispatchslot(frame + 24, 4443640, frame + 16);
    dispatchslot(frame + 8, 4443660, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5827
void dispatch5827(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4443440, frame + 32);
    dispatchslot(frame + 24, 4443520, output);
    dispatchslot(frame + 16, 4443740, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 5832
void dispatch5832(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4443840, frame + 32);
    dispatchslot(frame + 24, 4443860, frame + 16);
    dispatchslot(frame + 8, 4443880, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5836
void dispatch5836(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4444000, frame + 32);
    dispatchslot(frame + 24, 4444020, frame + 16);
    dispatchslot(frame + 8, 4444040, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5839
void dispatch5839(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4444140, frame + 32);
    dispatchslot(frame + 24, 4444160, frame + 16);
    dispatchslot(frame + 8, 4444180, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5848
void dispatch5848(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4444580, frame + 32);
    dispatchslot(frame + 24, 4444600, frame + 16);
    dispatchslot(frame + 8, 4444620, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5853
void dispatch5853(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4444400, frame + 32);
    dispatchslot(frame + 24, 4444480, output);
    dispatchslot(frame + 16, 4444700, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 5858
void dispatch5858(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4444800, frame + 32);
    dispatchslot(frame + 24, 4444820, frame + 16);
    dispatchslot(frame + 8, 4444840, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5867
void dispatch5867(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4445280, frame + 32);
    dispatchslot(frame + 24, 4445300, frame + 16);
    dispatchslot(frame + 8, 4445320, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5872
void dispatch5872(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4445100, frame + 32);
    dispatchslot(frame + 24, 4445180, output);
    dispatchslot(frame + 16, 4445400, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 5883
void dispatch5883(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4445820, frame + 32);
    dispatchslot(frame + 24, 4445840, frame + 16);
    dispatchslot(frame + 8, 4445860, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5889
void dispatch5889(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4445640, frame + 32);
    dispatchslot(frame + 24, 4445720, output);
    dispatchslot(frame + 16, 4445940, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 5899
void dispatch5899(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4446340, frame + 32);
    dispatchslot(frame + 24, 4446360, frame + 16);
    dispatchslot(frame + 8, 4446380, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5904
void dispatch5904(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4446160, frame + 32);
    dispatchslot(frame + 24, 4446240, output);
    dispatchslot(frame + 16, 4446460, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 5912
void dispatch5912(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4446780, frame + 32);
    dispatchslot(frame + 24, 4446800, frame + 16);
    dispatchslot(frame + 8, 4446820, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5917
void dispatch5917(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4446600, frame + 32);
    dispatchslot(frame + 24, 4446680, output);
    dispatchslot(frame + 16, 4446900, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 5923
void dispatch5923(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4447180, frame + 32);
    dispatchslot(frame + 24, 4447200, frame + 16);
    dispatchslot(frame + 8, 4447220, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5928
void dispatch5928(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4447000, frame + 32);
    dispatchslot(frame + 24, 4447080, output);
    dispatchslot(frame + 16, 4447300, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 5932
void dispatch5932(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4447520, frame + 32);
    dispatchslot(frame + 24, 4447540, frame + 16);
    dispatchslot(frame + 8, 4447560, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5938
void dispatch5938(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4447760, frame + 32);
    dispatchslot(frame + 24, 4447780, frame + 16);
    dispatchslot(frame + 8, 4447800, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5943
void dispatch5943(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4447940, frame + 32);
    dispatchslot(frame + 24, 4447960, frame + 16);
    dispatchslot(frame + 8, 4447980, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5947
void dispatch5947(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4448120, frame + 32);
    dispatchslot(frame + 24, 4448140, frame + 16);
    dispatchslot(frame + 8, 4448160, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5950
void dispatch5950(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4448260, frame + 32);
    dispatchslot(frame + 24, 4448280, frame + 16);
    dispatchslot(frame + 8, 4448300, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5969
void dispatch5969(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4448920, frame + 32);
    dispatchslot(frame + 24, 4448940, frame + 16);
    dispatchslot(frame + 8, 4448960, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5974
void dispatch5974(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4449080, frame + 32);
    dispatchslot(frame + 24, 4449100, frame + 16);
    dispatchslot(frame + 8, 4449120, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5988
void dispatch5988(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4449500, frame + 32);
    dispatchslot(frame + 24, 4449520, frame + 16);
    dispatchslot(frame + 8, 4449540, output);
    clientmem::popframe(frame, 48);
}

// 原函式 5993
void dispatch5993(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4449320, frame + 32);
    dispatchslot(frame + 24, 4449400, output);
    dispatchslot(frame + 16, 4449620, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6002
void dispatch6002(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4450000, frame + 32);
    dispatchslot(frame + 24, 4450020, frame + 16);
    dispatchslot(frame + 8, 4450040, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6007
void dispatch6007(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4449820, frame + 32);
    dispatchslot(frame + 24, 4449900, output);
    dispatchslot(frame + 16, 4450120, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6016
void dispatch6016(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4450240, frame + 32);
    dispatchslot(frame + 24, 4450260, frame + 16);
    dispatchslot(frame + 8, 4450280, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6020
void dispatch6020(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4450380, frame + 32);
    dispatchslot(frame + 24, 4450400, frame + 16);
    dispatchslot(frame + 8, 4450420, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6028
void dispatch6028(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4450820, frame + 32);
    dispatchslot(frame + 24, 4450840, frame + 16);
    dispatchslot(frame + 8, 4450860, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6033
void dispatch6033(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4450640, frame + 32);
    dispatchslot(frame + 24, 4450720, output);
    dispatchslot(frame + 16, 4450940, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6038
void dispatch6038(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4451040, frame + 32);
    dispatchslot(frame + 24, 4451060, frame + 16);
    dispatchslot(frame + 8, 4451080, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6045
void dispatch6045(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4451220, frame + 32);
    dispatchslot(frame + 24, 4451240, frame + 16);
    dispatchslot(frame + 8, 4451260, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6048
void dispatch6048(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4451360, frame + 32);
    dispatchslot(frame + 24, 4451380, frame + 16);
    dispatchslot(frame + 8, 4451400, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6056
void dispatch6056(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4451800, frame + 32);
    dispatchslot(frame + 24, 4451820, frame + 16);
    dispatchslot(frame + 8, 4451840, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6061
void dispatch6061(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4451620, frame + 32);
    dispatchslot(frame + 24, 4451700, output);
    dispatchslot(frame + 16, 4451920, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6066
void dispatch6066(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4452020, frame + 32);
    dispatchslot(frame + 24, 4452040, frame + 16);
    dispatchslot(frame + 8, 4452060, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6076
void dispatch6076(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4452260, frame + 32);
    dispatchslot(frame + 24, 4452280, frame + 16);
    dispatchslot(frame + 8, 4452300, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6081
void dispatch6081(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4452440, frame + 32);
    dispatchslot(frame + 24, 4452460, frame + 16);
    dispatchslot(frame + 8, 4452480, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6085
void dispatch6085(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4452620, frame + 32);
    dispatchslot(frame + 24, 4452640, frame + 16);
    dispatchslot(frame + 8, 4452660, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6088
void dispatch6088(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4452760, frame + 32);
    dispatchslot(frame + 24, 4452780, frame + 16);
    dispatchslot(frame + 8, 4452800, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6096
void dispatch6096(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4453200, frame + 32);
    dispatchslot(frame + 24, 4453220, frame + 16);
    dispatchslot(frame + 8, 4453240, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6101
void dispatch6101(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4453020, frame + 32);
    dispatchslot(frame + 24, 4453100, output);
    dispatchslot(frame + 16, 4453320, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6106
void dispatch6106(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4453420, frame + 32);
    dispatchslot(frame + 24, 4453440, frame + 16);
    dispatchslot(frame + 8, 4453460, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6111
void dispatch6111(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4453580, frame + 32);
    dispatchslot(frame + 24, 4453600, frame + 16);
    dispatchslot(frame + 8, 4453620, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6113
void dispatch6113(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4452400, frame + 32);
    dispatchslot(frame + 24, 4452560, output);
    dispatchslot(frame + 16, 4453540, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6120
void dispatch6120(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4453860, frame + 32);
    dispatchslot(frame + 24, 4453880, frame + 16);
    dispatchslot(frame + 8, 4453900, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6125
void dispatch6125(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4454040, frame + 32);
    dispatchslot(frame + 24, 4454060, frame + 16);
    dispatchslot(frame + 8, 4454080, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6129
void dispatch6129(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4454220, frame + 32);
    dispatchslot(frame + 24, 4454240, frame + 16);
    dispatchslot(frame + 8, 4454260, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6132
void dispatch6132(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4454360, frame + 32);
    dispatchslot(frame + 24, 4454380, frame + 16);
    dispatchslot(frame + 8, 4454400, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6140
void dispatch6140(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4454800, frame + 32);
    dispatchslot(frame + 24, 4454820, frame + 16);
    dispatchslot(frame + 8, 4454840, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6145
void dispatch6145(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4454620, frame + 32);
    dispatchslot(frame + 24, 4454700, output);
    dispatchslot(frame + 16, 4454920, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6150
void dispatch6150(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4455020, frame + 32);
    dispatchslot(frame + 24, 4455040, frame + 16);
    dispatchslot(frame + 8, 4455060, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6155
void dispatch6155(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4455180, frame + 32);
    dispatchslot(frame + 24, 4455200, frame + 16);
    dispatchslot(frame + 8, 4455220, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6157
void dispatch6157(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4454000, frame + 32);
    dispatchslot(frame + 24, 4454160, output);
    dispatchslot(frame + 16, 4455140, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6162
void dispatch6162(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4455420, frame + 32);
    dispatchslot(frame + 24, 4455440, frame + 16);
    dispatchslot(frame + 8, 4455460, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6167
void dispatch6167(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4455600, frame + 32);
    dispatchslot(frame + 24, 4455620, frame + 16);
    dispatchslot(frame + 8, 4455640, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6171
void dispatch6171(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4455780, frame + 32);
    dispatchslot(frame + 24, 4455800, frame + 16);
    dispatchslot(frame + 8, 4455820, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6174
void dispatch6174(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4455920, frame + 32);
    dispatchslot(frame + 24, 4455940, frame + 16);
    dispatchslot(frame + 8, 4455960, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6182
void dispatch6182(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4456360, frame + 32);
    dispatchslot(frame + 24, 4456380, frame + 16);
    dispatchslot(frame + 8, 4456400, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6187
void dispatch6187(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4456180, frame + 32);
    dispatchslot(frame + 24, 4456260, output);
    dispatchslot(frame + 16, 4456480, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6192
void dispatch6192(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4456580, frame + 32);
    dispatchslot(frame + 24, 4456600, frame + 16);
    dispatchslot(frame + 8, 4456620, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6197
void dispatch6197(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4456740, frame + 32);
    dispatchslot(frame + 24, 4456760, frame + 16);
    dispatchslot(frame + 8, 4456780, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6199
void dispatch6199(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4455560, frame + 32);
    dispatchslot(frame + 24, 4455720, output);
    dispatchslot(frame + 16, 4456700, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6203
void dispatch6203(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4456960, frame + 32);
    dispatchslot(frame + 24, 4456980, frame + 16);
    dispatchslot(frame + 8, 4457000, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6207
void dispatch6207(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4457140, frame + 32);
    dispatchslot(frame + 24, 4457160, frame + 16);
    dispatchslot(frame + 8, 4457180, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6210
void dispatch6210(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4457280, frame + 32);
    dispatchslot(frame + 24, 4457300, frame + 16);
    dispatchslot(frame + 8, 4457320, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6218
void dispatch6218(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4457720, frame + 32);
    dispatchslot(frame + 24, 4457740, frame + 16);
    dispatchslot(frame + 8, 4457760, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6223
void dispatch6223(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4457540, frame + 32);
    dispatchslot(frame + 24, 4457620, output);
    dispatchslot(frame + 16, 4457840, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6228
void dispatch6228(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4457940, frame + 32);
    dispatchslot(frame + 24, 4457960, frame + 16);
    dispatchslot(frame + 8, 4457980, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6234
void dispatch6234(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4458100, frame + 32);
    dispatchslot(frame + 24, 4458120, frame + 16);
    dispatchslot(frame + 8, 4458140, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6236
void dispatch6236(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4456920, frame + 32);
    dispatchslot(frame + 24, 4457080, output);
    dispatchslot(frame + 16, 4458060, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6239
void dispatch6239(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4458300, frame + 32);
    dispatchslot(frame + 24, 4458320, frame + 16);
    dispatchslot(frame + 8, 4458340, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6244
void dispatch6244(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4458480, frame + 32);
    dispatchslot(frame + 24, 4458500, frame + 16);
    dispatchslot(frame + 8, 4458520, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6247
void dispatch6247(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4458620, frame + 32);
    dispatchslot(frame + 24, 4458640, frame + 16);
    dispatchslot(frame + 8, 4458660, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6256
void dispatch6256(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4459060, frame + 32);
    dispatchslot(frame + 24, 4459080, frame + 16);
    dispatchslot(frame + 8, 4459100, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6261
void dispatch6261(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4458880, frame + 32);
    dispatchslot(frame + 24, 4458960, output);
    dispatchslot(frame + 16, 4459180, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6267
void dispatch6267(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4459280, frame + 32);
    dispatchslot(frame + 24, 4459300, frame + 16);
    dispatchslot(frame + 8, 4459320, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6272
void dispatch6272(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4459440, frame + 32);
    dispatchslot(frame + 24, 4459460, frame + 16);
    dispatchslot(frame + 8, 4459480, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6274
void dispatch6274(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4458260, frame + 32);
    dispatchslot(frame + 24, 4458420, output);
    dispatchslot(frame + 16, 4459400, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6278
void dispatch6278(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4459640, frame + 32);
    dispatchslot(frame + 24, 4459660, frame + 16);
    dispatchslot(frame + 8, 4459680, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6281
void dispatch6281(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4459780, frame + 32);
    dispatchslot(frame + 24, 4459800, frame + 16);
    dispatchslot(frame + 8, 4459820, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6290
void dispatch6290(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4460220, frame + 32);
    dispatchslot(frame + 24, 4460240, frame + 16);
    dispatchslot(frame + 8, 4460260, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6295
void dispatch6295(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4460040, frame + 32);
    dispatchslot(frame + 24, 4460120, output);
    dispatchslot(frame + 16, 4460340, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6300
void dispatch6300(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4460440, frame + 32);
    dispatchslot(frame + 24, 4460460, frame + 16);
    dispatchslot(frame + 8, 4460480, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6305
void dispatch6305(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4460640, frame + 32);
    dispatchslot(frame + 24, 4460660, frame + 16);
    dispatchslot(frame + 8, 4460680, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6308
void dispatch6308(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4460780, frame + 32);
    dispatchslot(frame + 24, 4460800, frame + 16);
    dispatchslot(frame + 8, 4460820, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6316
void dispatch6316(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4461220, frame + 32);
    dispatchslot(frame + 24, 4461240, frame + 16);
    dispatchslot(frame + 8, 4461260, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6322
void dispatch6322(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4461040, frame + 32);
    dispatchslot(frame + 24, 4461120, output);
    dispatchslot(frame + 16, 4461340, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6327
void dispatch6327(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4461440, frame + 32);
    dispatchslot(frame + 24, 4461460, frame + 16);
    dispatchslot(frame + 8, 4461480, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6331
void dispatch6331(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4461600, frame + 32);
    dispatchslot(frame + 24, 4461620, frame + 16);
    dispatchslot(frame + 8, 4461640, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6334
void dispatch6334(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4461740, frame + 32);
    dispatchslot(frame + 24, 4461760, frame + 16);
    dispatchslot(frame + 8, 4461780, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6343
void dispatch6343(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4462180, frame + 32);
    dispatchslot(frame + 24, 4462200, frame + 16);
    dispatchslot(frame + 8, 4462220, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6348
void dispatch6348(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4462000, frame + 32);
    dispatchslot(frame + 24, 4462080, output);
    dispatchslot(frame + 16, 4462300, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6353
void dispatch6353(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4462400, frame + 32);
    dispatchslot(frame + 24, 4462420, frame + 16);
    dispatchslot(frame + 8, 4462440, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6363
void dispatch6363(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4462880, frame + 32);
    dispatchslot(frame + 24, 4462900, frame + 16);
    dispatchslot(frame + 8, 4462920, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6368
void dispatch6368(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4462700, frame + 32);
    dispatchslot(frame + 24, 4462780, output);
    dispatchslot(frame + 16, 4463000, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6378
void dispatch6378(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4463420, frame + 32);
    dispatchslot(frame + 24, 4463440, frame + 16);
    dispatchslot(frame + 8, 4463460, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6384
void dispatch6384(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4463240, frame + 32);
    dispatchslot(frame + 24, 4463320, output);
    dispatchslot(frame + 16, 4463540, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6394
void dispatch6394(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4463940, frame + 32);
    dispatchslot(frame + 24, 4463960, frame + 16);
    dispatchslot(frame + 8, 4463980, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6399
void dispatch6399(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4463760, frame + 32);
    dispatchslot(frame + 24, 4463840, output);
    dispatchslot(frame + 16, 4464060, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6406
void dispatch6406(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4464380, frame + 32);
    dispatchslot(frame + 24, 4464400, frame + 16);
    dispatchslot(frame + 8, 4464420, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6411
void dispatch6411(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4464200, frame + 32);
    dispatchslot(frame + 24, 4464280, output);
    dispatchslot(frame + 16, 4464500, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6417
void dispatch6417(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4464780, frame + 32);
    dispatchslot(frame + 24, 4464800, frame + 16);
    dispatchslot(frame + 8, 4464820, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6423
void dispatch6423(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4464600, frame + 32);
    dispatchslot(frame + 24, 4464680, output);
    dispatchslot(frame + 16, 4464900, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6427
void dispatch6427(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4465120, frame + 32);
    dispatchslot(frame + 24, 4465140, frame + 16);
    dispatchslot(frame + 8, 4465160, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6433
void dispatch6433(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4465360, frame + 32);
    dispatchslot(frame + 24, 4465380, frame + 16);
    dispatchslot(frame + 8, 4465400, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6438
void dispatch6438(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4465540, frame + 32);
    dispatchslot(frame + 24, 4465560, frame + 16);
    dispatchslot(frame + 8, 4465580, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6442
void dispatch6442(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4465720, frame + 32);
    dispatchslot(frame + 24, 4465740, frame + 16);
    dispatchslot(frame + 8, 4465760, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6445
void dispatch6445(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4465860, frame + 32);
    dispatchslot(frame + 24, 4465880, frame + 16);
    dispatchslot(frame + 8, 4465900, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6454
void dispatch6454(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4466300, frame + 32);
    dispatchslot(frame + 24, 4466320, frame + 16);
    dispatchslot(frame + 8, 4466340, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6459
void dispatch6459(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4466120, frame + 32);
    dispatchslot(frame + 24, 4466200, output);
    dispatchslot(frame + 16, 4466420, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6464
void dispatch6464(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4466520, frame + 32);
    dispatchslot(frame + 24, 4466540, frame + 16);
    dispatchslot(frame + 8, 4466560, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6469
void dispatch6469(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4466680, frame + 32);
    dispatchslot(frame + 24, 4466700, frame + 16);
    dispatchslot(frame + 8, 4466720, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6471
void dispatch6471(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4465500, frame + 32);
    dispatchslot(frame + 24, 4465660, output);
    dispatchslot(frame + 16, 4466640, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6475
void dispatch6475(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4464180, frame + 32);
    dispatchslot(frame + 24, 4464580, frame + 16);
    dispatchslot(frame + 8, 4464980, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6484
void dispatch6484(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4467100, frame + 32);
    dispatchslot(frame + 24, 4467120, frame + 16);
    dispatchslot(frame + 8, 4467140, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6489
void dispatch6489(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4466920, frame + 32);
    dispatchslot(frame + 24, 4467000, output);
    dispatchslot(frame + 16, 4467220, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6498
void dispatch6498(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4467600, frame + 32);
    dispatchslot(frame + 24, 4467620, frame + 16);
    dispatchslot(frame + 8, 4467640, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6503
void dispatch6503(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4467420, frame + 32);
    dispatchslot(frame + 24, 4467500, output);
    dispatchslot(frame + 16, 4467720, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6506
void dispatch6506(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4464160, output);
    dispatchslot(frame + 32, 4466800, frame + 24);
    dispatchslot(frame + 16, 4467300, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6513
void dispatch6513(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4467840, frame + 32);
    dispatchslot(frame + 24, 4467860, frame + 16);
    dispatchslot(frame + 8, 4467880, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6516
void dispatch6516(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4467980, frame + 32);
    dispatchslot(frame + 24, 4468000, frame + 16);
    dispatchslot(frame + 8, 4468020, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6524
void dispatch6524(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4468420, frame + 32);
    dispatchslot(frame + 24, 4468440, frame + 16);
    dispatchslot(frame + 8, 4468460, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6529
void dispatch6529(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4468240, frame + 32);
    dispatchslot(frame + 24, 4468320, output);
    dispatchslot(frame + 16, 4468540, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6534
void dispatch6534(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4468640, frame + 32);
    dispatchslot(frame + 24, 4468660, frame + 16);
    dispatchslot(frame + 8, 4468680, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6541
void dispatch6541(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4468820, frame + 32);
    dispatchslot(frame + 24, 4468840, frame + 16);
    dispatchslot(frame + 8, 4468860, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6544
void dispatch6544(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4468960, frame + 32);
    dispatchslot(frame + 24, 4468980, frame + 16);
    dispatchslot(frame + 8, 4469000, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6552
void dispatch6552(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4469400, frame + 32);
    dispatchslot(frame + 24, 4469420, frame + 16);
    dispatchslot(frame + 8, 4469440, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6558
void dispatch6558(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4469220, frame + 32);
    dispatchslot(frame + 24, 4469300, output);
    dispatchslot(frame + 16, 4469520, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6563
void dispatch6563(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4469620, frame + 32);
    dispatchslot(frame + 24, 4469640, frame + 16);
    dispatchslot(frame + 8, 4469660, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6566
void dispatch6566(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4459580, frame + 32);
    dispatchslot(frame + 24, 4460560, output);
    dispatchslot(frame + 16, 4468760, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6572
void dispatch6572(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4469860, frame + 32);
    dispatchslot(frame + 24, 4469880, frame + 16);
    dispatchslot(frame + 8, 4469900, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6577
void dispatch6577(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4470040, frame + 32);
    dispatchslot(frame + 24, 4470060, frame + 16);
    dispatchslot(frame + 8, 4470080, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6581
void dispatch6581(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4470220, frame + 32);
    dispatchslot(frame + 24, 4470240, frame + 16);
    dispatchslot(frame + 8, 4470260, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6584
void dispatch6584(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4470360, frame + 32);
    dispatchslot(frame + 24, 4470380, frame + 16);
    dispatchslot(frame + 8, 4470400, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6592
void dispatch6592(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4470800, frame + 32);
    dispatchslot(frame + 24, 4470820, frame + 16);
    dispatchslot(frame + 8, 4470840, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6597
void dispatch6597(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4470620, frame + 32);
    dispatchslot(frame + 24, 4470700, output);
    dispatchslot(frame + 16, 4470920, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6602
void dispatch6602(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4471020, frame + 32);
    dispatchslot(frame + 24, 4471040, frame + 16);
    dispatchslot(frame + 8, 4471060, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6607
void dispatch6607(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4471180, frame + 32);
    dispatchslot(frame + 24, 4471200, frame + 16);
    dispatchslot(frame + 8, 4471220, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6609
void dispatch6609(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4470000, frame + 32);
    dispatchslot(frame + 24, 4470160, output);
    dispatchslot(frame + 16, 4471140, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6612
void dispatch6612(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4453740, frame + 32);
    dispatchslot(frame + 24, 4455300, frame + 16);
    dispatchslot(frame + 8, 4456860, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6616
void dispatch6616(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4471380, frame + 32);
    dispatchslot(frame + 24, 4471400, frame + 16);
    dispatchslot(frame + 8, 4471420, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6620
void dispatch6620(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4471560, frame + 32);
    dispatchslot(frame + 24, 4471580, frame + 16);
    dispatchslot(frame + 8, 4471600, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6623
void dispatch6623(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4471700, frame + 32);
    dispatchslot(frame + 24, 4471720, frame + 16);
    dispatchslot(frame + 8, 4471740, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6631
void dispatch6631(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4472140, frame + 32);
    dispatchslot(frame + 24, 4472160, frame + 16);
    dispatchslot(frame + 8, 4472180, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6636
void dispatch6636(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4471960, frame + 32);
    dispatchslot(frame + 24, 4472040, output);
    dispatchslot(frame + 16, 4472260, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6641
void dispatch6641(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4472360, frame + 32);
    dispatchslot(frame + 24, 4472380, frame + 16);
    dispatchslot(frame + 8, 4472400, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6646
void dispatch6646(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4472520, frame + 32);
    dispatchslot(frame + 24, 4472540, frame + 16);
    dispatchslot(frame + 8, 4472560, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6648
void dispatch6648(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4471340, frame + 32);
    dispatchslot(frame + 24, 4471500, output);
    dispatchslot(frame + 16, 4472480, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6651
void dispatch6651(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4472720, frame + 32);
    dispatchslot(frame + 24, 4472740, frame + 16);
    dispatchslot(frame + 8, 4472760, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6655
void dispatch6655(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4472900, frame + 32);
    dispatchslot(frame + 24, 4472920, frame + 16);
    dispatchslot(frame + 8, 4472940, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6658
void dispatch6658(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4473040, frame + 32);
    dispatchslot(frame + 24, 4473060, frame + 16);
    dispatchslot(frame + 8, 4473080, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6666
void dispatch6666(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4473480, frame + 32);
    dispatchslot(frame + 24, 4473500, frame + 16);
    dispatchslot(frame + 8, 4473520, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6672
void dispatch6672(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4473300, frame + 32);
    dispatchslot(frame + 24, 4473380, output);
    dispatchslot(frame + 16, 4473600, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6677
void dispatch6677(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4473700, frame + 32);
    dispatchslot(frame + 24, 4473720, frame + 16);
    dispatchslot(frame + 8, 4473740, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6682
void dispatch6682(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4473860, frame + 32);
    dispatchslot(frame + 24, 4473880, frame + 16);
    dispatchslot(frame + 8, 4473900, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6684
void dispatch6684(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4472680, frame + 32);
    dispatchslot(frame + 24, 4472840, output);
    dispatchslot(frame + 16, 4473820, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6687
void dispatch6687(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4474060, frame + 32);
    dispatchslot(frame + 24, 4474080, frame + 16);
    dispatchslot(frame + 8, 4474100, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6691
void dispatch6691(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4474200, frame + 32);
    dispatchslot(frame + 24, 4474220, frame + 16);
    dispatchslot(frame + 8, 4474240, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6699
void dispatch6699(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4474640, frame + 32);
    dispatchslot(frame + 24, 4474660, frame + 16);
    dispatchslot(frame + 8, 4474680, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6704
void dispatch6704(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4474460, frame + 32);
    dispatchslot(frame + 24, 4474540, output);
    dispatchslot(frame + 16, 4474760, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6709
void dispatch6709(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4474860, frame + 32);
    dispatchslot(frame + 24, 4474880, frame + 16);
    dispatchslot(frame + 8, 4474900, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6714
void dispatch6714(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4475060, frame + 32);
    dispatchslot(frame + 24, 4475080, frame + 16);
    dispatchslot(frame + 8, 4475100, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6717
void dispatch6717(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4475200, frame + 32);
    dispatchslot(frame + 24, 4475220, frame + 16);
    dispatchslot(frame + 8, 4475240, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6725
void dispatch6725(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4475640, frame + 32);
    dispatchslot(frame + 24, 4475660, frame + 16);
    dispatchslot(frame + 8, 4475680, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6730
void dispatch6730(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4475460, frame + 32);
    dispatchslot(frame + 24, 4475540, output);
    dispatchslot(frame + 16, 4475760, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6735
void dispatch6735(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4475860, frame + 32);
    dispatchslot(frame + 24, 4475880, frame + 16);
    dispatchslot(frame + 8, 4475900, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6740
void dispatch6740(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4476020, frame + 32);
    dispatchslot(frame + 24, 4476040, frame + 16);
    dispatchslot(frame + 8, 4476060, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6743
void dispatch6743(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4476160, frame + 32);
    dispatchslot(frame + 24, 4476180, frame + 16);
    dispatchslot(frame + 8, 4476200, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6751
void dispatch6751(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4476600, frame + 32);
    dispatchslot(frame + 24, 4476620, frame + 16);
    dispatchslot(frame + 8, 4476640, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6756
void dispatch6756(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4476420, frame + 32);
    dispatchslot(frame + 24, 4476500, output);
    dispatchslot(frame + 16, 4476720, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6761
void dispatch6761(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4476820, frame + 32);
    dispatchslot(frame + 24, 4476840, frame + 16);
    dispatchslot(frame + 8, 4476860, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6771
void dispatch6771(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4477300, frame + 32);
    dispatchslot(frame + 24, 4477320, frame + 16);
    dispatchslot(frame + 8, 4477340, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6776
void dispatch6776(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4477120, frame + 32);
    dispatchslot(frame + 24, 4477200, output);
    dispatchslot(frame + 16, 4477420, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6786
void dispatch6786(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4477840, frame + 32);
    dispatchslot(frame + 24, 4477860, frame + 16);
    dispatchslot(frame + 8, 4477880, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6791
void dispatch6791(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4477660, frame + 32);
    dispatchslot(frame + 24, 4477740, output);
    dispatchslot(frame + 16, 4477960, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6801
void dispatch6801(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4478360, frame + 32);
    dispatchslot(frame + 24, 4478380, frame + 16);
    dispatchslot(frame + 8, 4478400, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6806
void dispatch6806(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4478180, frame + 32);
    dispatchslot(frame + 24, 4478260, output);
    dispatchslot(frame + 16, 4478480, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6813
void dispatch6813(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4478800, frame + 32);
    dispatchslot(frame + 24, 4478820, frame + 16);
    dispatchslot(frame + 8, 4478840, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6818
void dispatch6818(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4478620, frame + 32);
    dispatchslot(frame + 24, 4478700, output);
    dispatchslot(frame + 16, 4478920, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6824
void dispatch6824(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4479200, frame + 32);
    dispatchslot(frame + 24, 4479220, frame + 16);
    dispatchslot(frame + 8, 4479240, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6829
void dispatch6829(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4479020, frame + 32);
    dispatchslot(frame + 24, 4479100, output);
    dispatchslot(frame + 16, 4479320, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6833
void dispatch6833(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4479540, frame + 32);
    dispatchslot(frame + 24, 4479560, frame + 16);
    dispatchslot(frame + 8, 4479580, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6839
void dispatch6839(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4479780, frame + 32);
    dispatchslot(frame + 24, 4479800, frame + 16);
    dispatchslot(frame + 8, 4479820, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6844
void dispatch6844(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4479960, frame + 32);
    dispatchslot(frame + 24, 4479980, frame + 16);
    dispatchslot(frame + 8, 4480000, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6848
void dispatch6848(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4480140, frame + 32);
    dispatchslot(frame + 24, 4480160, frame + 16);
    dispatchslot(frame + 8, 4480180, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6851
void dispatch6851(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4480280, frame + 32);
    dispatchslot(frame + 24, 4480300, frame + 16);
    dispatchslot(frame + 8, 4480320, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6859
void dispatch6859(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4480720, frame + 32);
    dispatchslot(frame + 24, 4480740, frame + 16);
    dispatchslot(frame + 8, 4480760, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6864
void dispatch6864(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4480540, frame + 32);
    dispatchslot(frame + 24, 4480620, output);
    dispatchslot(frame + 16, 4480840, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6869
void dispatch6869(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4480940, frame + 32);
    dispatchslot(frame + 24, 4480960, frame + 16);
    dispatchslot(frame + 8, 4480980, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6875
void dispatch6875(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4481100, frame + 32);
    dispatchslot(frame + 24, 4481120, frame + 16);
    dispatchslot(frame + 8, 4481140, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6877
void dispatch6877(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4479920, frame + 32);
    dispatchslot(frame + 24, 4480080, output);
    dispatchslot(frame + 16, 4481060, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6881
void dispatch6881(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4478600, frame + 32);
    dispatchslot(frame + 24, 4479000, frame + 16);
    dispatchslot(frame + 8, 4479400, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6889
void dispatch6889(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4481520, frame + 32);
    dispatchslot(frame + 24, 4481540, frame + 16);
    dispatchslot(frame + 8, 4481560, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6894
void dispatch6894(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4481340, frame + 32);
    dispatchslot(frame + 24, 4481420, output);
    dispatchslot(frame + 16, 4481640, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6904
void dispatch6904(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4482020, frame + 32);
    dispatchslot(frame + 24, 4482040, frame + 16);
    dispatchslot(frame + 8, 4482060, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6909
void dispatch6909(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4481840, frame + 32);
    dispatchslot(frame + 24, 4481920, output);
    dispatchslot(frame + 16, 4482140, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6911
void dispatch6911(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4478580, output);
    dispatchslot(frame + 32, 4481220, frame + 24);
    dispatchslot(frame + 16, 4481720, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6918
void dispatch6918(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4482260, frame + 32);
    dispatchslot(frame + 24, 4482280, frame + 16);
    dispatchslot(frame + 8, 4482300, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6921
void dispatch6921(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4482400, frame + 32);
    dispatchslot(frame + 24, 4482420, frame + 16);
    dispatchslot(frame + 8, 4482440, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6929
void dispatch6929(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4482840, frame + 32);
    dispatchslot(frame + 24, 4482860, frame + 16);
    dispatchslot(frame + 8, 4482880, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6934
void dispatch6934(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4482660, frame + 32);
    dispatchslot(frame + 24, 4482740, output);
    dispatchslot(frame + 16, 4482960, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6939
void dispatch6939(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4483060, frame + 32);
    dispatchslot(frame + 24, 4483080, frame + 16);
    dispatchslot(frame + 8, 4483100, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6945
void dispatch6945(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4483240, frame + 32);
    dispatchslot(frame + 24, 4483260, frame + 16);
    dispatchslot(frame + 8, 4483280, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6948
void dispatch6948(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4483380, frame + 32);
    dispatchslot(frame + 24, 4483400, frame + 16);
    dispatchslot(frame + 8, 4483420, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6956
void dispatch6956(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4483820, frame + 32);
    dispatchslot(frame + 24, 4483840, frame + 16);
    dispatchslot(frame + 8, 4483860, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6961
void dispatch6961(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4483640, frame + 32);
    dispatchslot(frame + 24, 4483720, output);
    dispatchslot(frame + 16, 4483940, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 6966
void dispatch6966(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4484040, frame + 32);
    dispatchslot(frame + 24, 4484060, frame + 16);
    dispatchslot(frame + 8, 4484080, output);
    clientmem::popframe(frame, 48);
}

// 原函式 6969
void dispatch6969(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4474000, frame + 32);
    dispatchslot(frame + 24, 4474980, output);
    dispatchslot(frame + 16, 4483180, frame + 8);
    clientmem::popframe(frame, 48);
}

// 原函式 7685
void dispatch7685(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4519868, frame + 32);
    dispatchslot(frame + 24, 4519888, frame + 16);
    dispatchslot(frame + 8, 4519908, output);
    clientmem::popframe(frame, 48);
}

// 原函式 7691
void dispatch7691(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4520048, frame + 32);
    dispatchslot(frame + 24, 4520068, frame + 16);
    dispatchslot(frame + 8, 4520088, output);
    clientmem::popframe(frame, 48);
}

// 原函式 7695
void dispatch7695(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4520228, frame + 32);
    dispatchslot(frame + 24, 4520248, frame + 16);
    dispatchslot(frame + 8, 4520268, output);
    clientmem::popframe(frame, 48);
}

// 原函式 7698
void dispatch7698(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4520368, frame + 32);
    dispatchslot(frame + 24, 4520388, frame + 16);
    dispatchslot(frame + 8, 4520408, output);
    clientmem::popframe(frame, 48);
}

// 原函式 7719
void dispatch7719(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4521028, frame + 32);
    dispatchslot(frame + 24, 4521048, frame + 16);
    dispatchslot(frame + 8, 4521068, output);
    clientmem::popframe(frame, 48);
}

// 原函式 7725
void dispatch7725(U32, U32 output) {
    const U32 frame = clientmem::pushframe(48);
    dispatchslot(frame + 40, 4521188, frame + 32);
    dispatchslot(frame + 24, 4521208, frame + 16);
    dispatchslot(frame + 8, 4521228, output);
    clientmem::popframe(frame, 48);
}

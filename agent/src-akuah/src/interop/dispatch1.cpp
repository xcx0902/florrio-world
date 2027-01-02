#include "functions.hpp"

// 回呼可能修改虛表指標，寫入後要從物件本身取回。
static inline void dispatchslot(U32 slot, U32 table, U32 output) {
    store<U32>(slot, 0, table);
    const U32 methods = load<U32>(slot, 0);
    const U32 invoke = load<U32>(methods, 8);
    reinterpret_cast<void(*)(U32, U32)>(invoke)(slot, output);
}

// 原函式 4031
void dispatch4031(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4556988, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4043
void dispatch4043(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4484260, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4044
void dispatch4044(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4484400, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4047
void dispatch4047(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4484300, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4050
void dispatch4050(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4484580, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4053
void dispatch4053(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4484480, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4054
void dispatch4054(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4484760, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4057
void dispatch4057(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4484900, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4061
void dispatch4061(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4485020, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4063
void dispatch4063(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4485120, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4065
void dispatch4065(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4485200, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4066
void dispatch4066(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4485340, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4069
void dispatch4069(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4485240, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4072
void dispatch4072(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4485420, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4076
void dispatch4076(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4484960, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4077
void dispatch4077(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4485560, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4082
void dispatch4082(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4484640, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4083
void dispatch4083(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4485720, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4086
void dispatch4086(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4485620, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4089
void dispatch4089(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4485820, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4090
void dispatch4090(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4485960, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4094
void dispatch4094(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4485860, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4096
void dispatch4096(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4486140, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4099
void dispatch4099(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4486040, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4100
void dispatch4100(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4486320, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4104
void dispatch4104(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4486460, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4107
void dispatch4107(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4486580, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4109
void dispatch4109(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4486680, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4111
void dispatch4111(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4486760, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4112
void dispatch4112(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4486900, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4116
void dispatch4116(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4486800, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4118
void dispatch4118(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4486980, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4122
void dispatch4122(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4486520, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4123
void dispatch4123(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4487120, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4128
void dispatch4128(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4486200, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4129
void dispatch4129(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4487280, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4132
void dispatch4132(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4487180, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4135
void dispatch4135(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4487500, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4139
void dispatch4139(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4487400, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4140
void dispatch4140(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4487680, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4143
void dispatch4143(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4487820, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4146
void dispatch4146(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4487940, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4150
void dispatch4150(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4488040, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4152
void dispatch4152(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4488120, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4153
void dispatch4153(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4488260, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4156
void dispatch4156(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4488160, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4158
void dispatch4158(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4488340, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4163
void dispatch4163(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4487880, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4164
void dispatch4164(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4488480, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4168
void dispatch4168(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4487560, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4169
void dispatch4169(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4488640, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4173
void dispatch4173(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4488540, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4175
void dispatch4175(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4488840, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4178
void dispatch4178(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4488740, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4179
void dispatch4179(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4489020, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4183
void dispatch4183(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4489160, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4186
void dispatch4186(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4489280, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4188
void dispatch4188(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4489380, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4190
void dispatch4190(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4489460, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4191
void dispatch4191(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4489600, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4195
void dispatch4195(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4489500, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4197
void dispatch4197(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4489680, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4201
void dispatch4201(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4489220, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4202
void dispatch4202(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4489820, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4207
void dispatch4207(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4488900, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4208
void dispatch4208(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4489980, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4211
void dispatch4211(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4489880, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4213
void dispatch4213(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4490180, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4217
void dispatch4217(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4490320, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4220
void dispatch4220(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4490440, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4222
void dispatch4222(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4490540, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4224
void dispatch4224(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4490620, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4226
void dispatch4226(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4490760, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4229
void dispatch4229(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4490660, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4231
void dispatch4231(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4490840, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4235
void dispatch4235(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4490380, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4237
void dispatch4237(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4490980, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4241
void dispatch4241(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4490060, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4242
void dispatch4242(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4491180, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4245
void dispatch4245(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4491320, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4249
void dispatch4249(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4491440, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4251
void dispatch4251(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4491540, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4253
void dispatch4253(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4491620, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4254
void dispatch4254(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4491760, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4257
void dispatch4257(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4491660, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4261
void dispatch4261(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4491840, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4265
void dispatch4265(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4491380, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4266
void dispatch4266(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4491980, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4271
void dispatch4271(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4492140, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4274
void dispatch4274(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4492280, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4277
void dispatch4277(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4492400, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4279
void dispatch4279(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4492500, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4282
void dispatch4282(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4492580, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4283
void dispatch4283(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4492720, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4286
void dispatch4286(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4492620, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4288
void dispatch4288(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4492800, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4293
void dispatch4293(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4492340, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4294
void dispatch4294(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4492940, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4298
void dispatch4298(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4493100, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4300
void dispatch4300(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4493200, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4302
void dispatch4302(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4493280, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4304
void dispatch4304(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4493420, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4307
void dispatch4307(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4493320, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4309
void dispatch4309(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4493500, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4313
void dispatch4313(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4493040, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4315
void dispatch4315(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4493640, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4317
void dispatch4317(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4493740, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4319
void dispatch4319(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4493820, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4320
void dispatch4320(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4493960, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4323
void dispatch4323(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4493860, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4326
void dispatch4326(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4494040, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4330
void dispatch4330(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4493580, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4331
void dispatch4331(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4494160, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4333
void dispatch4333(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4494260, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4335
void dispatch4335(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4494340, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4337
void dispatch4337(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4494480, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4340
void dispatch4340(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4494380, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4342
void dispatch4342(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4494560, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4346
void dispatch4346(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4494700, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4349
void dispatch4349(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4494780, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4350
void dispatch4350(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4494920, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4353
void dispatch4353(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4494820, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4355
void dispatch4355(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4495000, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4359
void dispatch4359(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4495100, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4361
void dispatch4361(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4495180, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4362
void dispatch4362(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4495320, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4365
void dispatch4365(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4495220, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4367
void dispatch4367(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4495400, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4372
void dispatch4372(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4495520, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4373
void dispatch4373(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4495660, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4376
void dispatch4376(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4495560, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4378
void dispatch4378(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4495760, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4379
void dispatch4379(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4495900, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4383
void dispatch4383(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4495800, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4385
void dispatch4385(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4496080, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4388
void dispatch4388(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4495980, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4389
void dispatch4389(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4496260, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4393
void dispatch4393(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4496400, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4396
void dispatch4396(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4496520, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4398
void dispatch4398(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4496620, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4400
void dispatch4400(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4496700, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4408
void dispatch4408(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4496920, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4414
void dispatch4414(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4497060, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4419
void dispatch4419(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4497220, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4422
void dispatch4422(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4497120, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4429
void dispatch4429(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4497320, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4431
void dispatch4431(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4497420, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4433
void dispatch4433(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4497500, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4434
void dispatch4434(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4497640, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4438
void dispatch4438(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4497540, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4440
void dispatch4440(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4497720, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4444
void dispatch4444(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4497820, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4447
void dispatch4447(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4497920, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4449
void dispatch4449(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4498000, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4450
void dispatch4450(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4498140, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4453
void dispatch4453(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4498040, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4455
void dispatch4455(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4498220, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4465
void dispatch4465(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4498380, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4469
void dispatch4469(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4498520, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4472
void dispatch4472(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4498640, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4474
void dispatch4474(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4498740, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4476
void dispatch4476(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4498820, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4477
void dispatch4477(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4498960, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4482
void dispatch4482(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4498860, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4484
void dispatch4484(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4499040, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4488
void dispatch4488(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4498580, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4489
void dispatch4489(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4499180, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4496
void dispatch4496(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4499360, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4499
void dispatch4499(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4499500, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4503
void dispatch4503(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4499620, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4505
void dispatch4505(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4499720, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4507
void dispatch4507(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4499800, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4508
void dispatch4508(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4499940, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4511
void dispatch4511(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4499840, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4514
void dispatch4514(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4500020, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4518
void dispatch4518(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4499560, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4519
void dispatch4519(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4500160, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4523
void dispatch4523(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4499240, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4528
void dispatch4528(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4500260, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4529
void dispatch4529(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4500400, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4532
void dispatch4532(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4500300, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4534
void dispatch4534(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4500580, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4538
void dispatch4538(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4500480, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4539
void dispatch4539(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4500760, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4542
void dispatch4542(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4500900, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4545
void dispatch4545(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4501020, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4548
void dispatch4548(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4501120, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4550
void dispatch4550(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4501200, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4551
void dispatch4551(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4501340, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4554
void dispatch4554(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4501240, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4556
void dispatch4556(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4501420, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4561
void dispatch4561(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4500960, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4562
void dispatch4562(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4501560, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4566
void dispatch4566(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4500640, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4567
void dispatch4567(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4501720, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4571
void dispatch4571(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4501620, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4577
void dispatch4577(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4501940, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4581
void dispatch4581(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4501840, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4582
void dispatch4582(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4502120, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4585
void dispatch4585(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4502260, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4588
void dispatch4588(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4502380, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4591
void dispatch4591(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4502480, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4593
void dispatch4593(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4502560, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4594
void dispatch4594(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4502700, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4597
void dispatch4597(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4502600, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4599
void dispatch4599(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4502780, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4604
void dispatch4604(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4502320, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4605
void dispatch4605(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4502920, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4609
void dispatch4609(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4502000, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4610
void dispatch4610(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4503080, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4614
void dispatch4614(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4502980, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4616
void dispatch4616(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4503280, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4619
void dispatch4619(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4503180, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4620
void dispatch4620(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4503460, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4624
void dispatch4624(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4503600, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4627
void dispatch4627(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4503720, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4629
void dispatch4629(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4503820, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4631
void dispatch4631(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4503900, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4632
void dispatch4632(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4504040, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4636
void dispatch4636(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4503940, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4638
void dispatch4638(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4504120, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4642
void dispatch4642(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4503660, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4643
void dispatch4643(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4504260, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4648
void dispatch4648(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4503340, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4649
void dispatch4649(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4504420, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4652
void dispatch4652(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4504320, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4654
void dispatch4654(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4504620, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4658
void dispatch4658(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4504760, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4661
void dispatch4661(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4504880, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4663
void dispatch4663(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4504980, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4665
void dispatch4665(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4505060, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4666
void dispatch4666(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4505200, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4670
void dispatch4670(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4505100, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4672
void dispatch4672(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4505280, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4676
void dispatch4676(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4504820, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4677
void dispatch4677(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4505420, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4682
void dispatch4682(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4504500, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4683
void dispatch4683(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4505620, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4686
void dispatch4686(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4505760, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4690
void dispatch4690(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4505880, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4692
void dispatch4692(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4505980, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4694
void dispatch4694(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4506060, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4695
void dispatch4695(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4506200, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4698
void dispatch4698(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4506100, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4702
void dispatch4702(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4506280, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4706
void dispatch4706(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4505820, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4707
void dispatch4707(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4506420, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4711
void dispatch4711(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4506580, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4714
void dispatch4714(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4506720, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4717
void dispatch4717(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4506840, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4719
void dispatch4719(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4506940, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4721
void dispatch4721(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4507020, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4723
void dispatch4723(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4507160, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4726
void dispatch4726(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4507060, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4728
void dispatch4728(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4507240, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4732
void dispatch4732(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4506780, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4734
void dispatch4734(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4507380, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4738
void dispatch4738(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4507540, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4740
void dispatch4740(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4507640, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4742
void dispatch4742(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4507720, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4743
void dispatch4743(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4507860, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4746
void dispatch4746(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4507760, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4748
void dispatch4748(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4507940, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4752
void dispatch4752(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4507480, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4753
void dispatch4753(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4508080, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4756
void dispatch4756(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4508180, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4758
void dispatch4758(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4508260, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4759
void dispatch4759(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4508400, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4762
void dispatch4762(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4508300, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4764
void dispatch4764(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4508480, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4769
void dispatch4769(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4508020, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4770
void dispatch4770(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4508600, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4772
void dispatch4772(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4508700, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4774
void dispatch4774(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4508780, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4775
void dispatch4775(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4508920, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4779
void dispatch4779(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4508820, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4781
void dispatch4781(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4509000, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4785
void dispatch4785(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4509140, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4788
void dispatch4788(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4509220, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4789
void dispatch4789(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4509360, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4792
void dispatch4792(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4509260, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4794
void dispatch4794(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4509440, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4797
void dispatch4797(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4509540, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4800
void dispatch4800(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4509620, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4801
void dispatch4801(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4509760, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4804
void dispatch4804(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4509660, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4806
void dispatch4806(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4509840, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4810
void dispatch4810(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4509960, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4811
void dispatch4811(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4510100, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4814
void dispatch4814(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4510000, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4816
void dispatch4816(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4510200, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4817
void dispatch4817(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4510340, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4821
void dispatch4821(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4510240, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4823
void dispatch4823(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4510520, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4826
void dispatch4826(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4510420, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4827
void dispatch4827(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4510700, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4830
void dispatch4830(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4510840, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4834
void dispatch4834(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4510960, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4836
void dispatch4836(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4511060, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4838
void dispatch4838(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4511140, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4840
void dispatch4840(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4511280, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4844
void dispatch4844(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4511180, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4846
void dispatch4846(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4511360, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4850
void dispatch4850(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4510900, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4851
void dispatch4851(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4511500, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4856
void dispatch4856(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4510580, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4857
void dispatch4857(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4511660, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4860
void dispatch4860(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4511560, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4865
void dispatch4865(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4509900, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4867
void dispatch4867(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4511760, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4869
void dispatch4869(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4511860, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4871
void dispatch4871(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4511940, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4872
void dispatch4872(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4512080, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4876
void dispatch4876(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4511980, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4878
void dispatch4878(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4512160, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4882
void dispatch4882(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4512260, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4884
void dispatch4884(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4512360, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4887
void dispatch4887(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4512440, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4888
void dispatch4888(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4512580, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4891
void dispatch4891(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4512480, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4893
void dispatch4893(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4512660, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4902
void dispatch4902(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4507440, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4903
void dispatch4903(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4512820, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4906
void dispatch4906(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4512960, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4910
void dispatch4910(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4513080, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4912
void dispatch4912(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4513180, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4914
void dispatch4914(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4513260, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4915
void dispatch4915(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4513400, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4918
void dispatch4918(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4513300, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4921
void dispatch4921(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4513480, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4925
void dispatch4925(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4513020, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4926
void dispatch4926(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4513620, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4932
void dispatch4932(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4505480, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4933
void dispatch4933(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4513800, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4936
void dispatch4936(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4513940, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4939
void dispatch4939(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4514060, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4942
void dispatch4942(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4514160, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4944
void dispatch4944(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4514240, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4945
void dispatch4945(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4514380, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4948
void dispatch4948(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4514280, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4950
void dispatch4950(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4514460, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4954
void dispatch4954(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4514000, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4955
void dispatch4955(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4514600, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4959
void dispatch4959(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4513680, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4964
void dispatch4964(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4514700, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4965
void dispatch4965(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4514840, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4968
void dispatch4968(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4514740, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4970
void dispatch4970(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4515020, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4973
void dispatch4973(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4514920, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4974
void dispatch4974(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4515200, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4977
void dispatch4977(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4515340, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4980
void dispatch4980(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4515460, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4982
void dispatch4982(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4515560, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4985
void dispatch4985(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4515640, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4986
void dispatch4986(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4515780, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4989
void dispatch4989(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4515680, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4991
void dispatch4991(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4515860, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4995
void dispatch4995(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4515400, output);
    clientmem::popframe(frame, 16);
}

// 原函式 4996
void dispatch4996(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4516000, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5000
void dispatch5000(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4515080, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5001
void dispatch5001(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4516160, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5005
void dispatch5005(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4516060, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5009
void dispatch5009(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4516260, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5010
void dispatch5010(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4516400, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5013
void dispatch5013(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4516300, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5015
void dispatch5015(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4516500, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5016
void dispatch5016(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4516640, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5019
void dispatch5019(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4516540, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5021
void dispatch5021(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4516820, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5024
void dispatch5024(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4516720, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5026
void dispatch5026(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4517000, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5029
void dispatch5029(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4517140, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5032
void dispatch5032(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4517260, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5034
void dispatch5034(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4517360, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5037
void dispatch5037(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4517440, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5038
void dispatch5038(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4517580, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5041
void dispatch5041(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4517480, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5043
void dispatch5043(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4517660, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5048
void dispatch5048(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4517200, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5049
void dispatch5049(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4517800, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5053
void dispatch5053(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4516880, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5054
void dispatch5054(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4517960, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5057
void dispatch5057(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4517860, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5061
void dispatch5061(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4430444, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5062
void dispatch5062(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4430584, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5065
void dispatch5065(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4430484, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5067
void dispatch5067(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4430764, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5071
void dispatch5071(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4430664, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5072
void dispatch5072(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4430944, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5075
void dispatch5075(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4431084, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5078
void dispatch5078(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4431204, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5081
void dispatch5081(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4431304, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5083
void dispatch5083(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4431384, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5085
void dispatch5085(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4431524, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5088
void dispatch5088(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4431424, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5091
void dispatch5091(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4431604, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5095
void dispatch5095(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4431144, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5096
void dispatch5096(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4431744, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5100
void dispatch5100(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4430824, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5102
void dispatch5102(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4431904, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5105
void dispatch5105(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4431804, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5472
void dispatch5472(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4424296, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5474
void dispatch5474(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4424376, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5475
void dispatch5475(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4424516, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5478
void dispatch5478(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4424416, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5480
void dispatch5480(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4424596, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5483
void dispatch5483(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4424696, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5485
void dispatch5485(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4424776, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5486
void dispatch5486(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4424916, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5489
void dispatch5489(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4424816, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5491
void dispatch5491(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4424996, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5494
void dispatch5494(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4425116, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5495
void dispatch5495(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4425256, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5498
void dispatch5498(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4425156, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5500
void dispatch5500(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4425356, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5501
void dispatch5501(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4425496, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5504
void dispatch5504(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4425396, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5506
void dispatch5506(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4425676, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5509
void dispatch5509(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4425576, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5510
void dispatch5510(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4425856, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5513
void dispatch5513(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4425996, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5516
void dispatch5516(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4426116, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5518
void dispatch5518(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4426216, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5520
void dispatch5520(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4426296, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5524
void dispatch5524(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4426436, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5527
void dispatch5527(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4426336, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5529
void dispatch5529(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4426516, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5533
void dispatch5533(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4426056, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5534
void dispatch5534(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4426656, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5539
void dispatch5539(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4425736, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5540
void dispatch5540(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4426816, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5543
void dispatch5543(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4426716, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5547
void dispatch5547(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4425056, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5550
void dispatch5550(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4426916, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5552
void dispatch5552(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4427016, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5554
void dispatch5554(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4427096, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5555
void dispatch5555(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4427236, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5558
void dispatch5558(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4427136, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5560
void dispatch5560(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4427316, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5564
void dispatch5564(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4427416, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5566
void dispatch5566(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4427516, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5568
void dispatch5568(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4427596, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5570
void dispatch5570(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4427736, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5573
void dispatch5573(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4427636, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5575
void dispatch5575(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4427816, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5625
void dispatch5625(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4436200, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5626
void dispatch5626(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4436340, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5629
void dispatch5629(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4436240, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5631
void dispatch5631(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4436520, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5634
void dispatch5634(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4436420, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5635
void dispatch5635(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4436700, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5638
void dispatch5638(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4436840, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5641
void dispatch5641(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4436960, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5643
void dispatch5643(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4437060, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5645
void dispatch5645(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4437140, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5646
void dispatch5646(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4437280, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5649
void dispatch5649(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4437180, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5651
void dispatch5651(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4437360, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5655
void dispatch5655(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4436900, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5656
void dispatch5656(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4437500, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5660
void dispatch5660(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4436580, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5661
void dispatch5661(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4437660, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5664
void dispatch5664(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4437560, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5667
void dispatch5667(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4437760, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5668
void dispatch5668(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4437900, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5671
void dispatch5671(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4437800, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5673
void dispatch5673(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4438080, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5676
void dispatch5676(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4437980, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5677
void dispatch5677(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4438260, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5680
void dispatch5680(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4438400, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5683
void dispatch5683(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4438520, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5685
void dispatch5685(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4438620, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5687
void dispatch5687(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4438700, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5688
void dispatch5688(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4438840, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5691
void dispatch5691(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4438740, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5693
void dispatch5693(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4438920, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5697
void dispatch5697(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4438460, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5698
void dispatch5698(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4439060, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5703
void dispatch5703(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4438140, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5704
void dispatch5704(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4439220, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5707
void dispatch5707(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4439120, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5710
void dispatch5710(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4439440, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5713
void dispatch5713(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4439340, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5714
void dispatch5714(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4439620, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5717
void dispatch5717(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4439760, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5720
void dispatch5720(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4439880, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5722
void dispatch5722(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4439980, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5724
void dispatch5724(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4440060, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5725
void dispatch5725(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4440200, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5728
void dispatch5728(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4440100, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5730
void dispatch5730(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4440280, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5734
void dispatch5734(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4439820, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5735
void dispatch5735(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4440420, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5739
void dispatch5739(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4439500, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5740
void dispatch5740(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4440580, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5743
void dispatch5743(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4440480, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5745
void dispatch5745(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4440780, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5748
void dispatch5748(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4440680, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5749
void dispatch5749(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4440960, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5752
void dispatch5752(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4441100, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5755
void dispatch5755(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4441220, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5757
void dispatch5757(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4441320, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5759
void dispatch5759(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4441400, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5760
void dispatch5760(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4441540, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5763
void dispatch5763(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4441440, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5765
void dispatch5765(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4441620, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5769
void dispatch5769(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4441160, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5770
void dispatch5770(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4441760, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5774
void dispatch5774(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4440840, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5775
void dispatch5775(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4441920, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5778
void dispatch5778(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4441820, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5780
void dispatch5780(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4442120, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5783
void dispatch5783(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4442260, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5786
void dispatch5786(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4442380, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5788
void dispatch5788(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4442480, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5790
void dispatch5790(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4442560, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5791
void dispatch5791(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4442700, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5795
void dispatch5795(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4442600, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5797
void dispatch5797(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4442780, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5801
void dispatch5801(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4442320, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5802
void dispatch5802(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4442920, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5807
void dispatch5807(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4442000, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5808
void dispatch5808(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4443120, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5811
void dispatch5811(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4443260, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5814
void dispatch5814(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4443380, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5816
void dispatch5816(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4443480, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5818
void dispatch5818(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4443560, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5819
void dispatch5819(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4443700, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5822
void dispatch5822(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4443600, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5825
void dispatch5825(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4443780, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5829
void dispatch5829(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4443320, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5830
void dispatch5830(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4443920, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5834
void dispatch5834(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4444080, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5837
void dispatch5837(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4444220, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5840
void dispatch5840(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4444340, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5842
void dispatch5842(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4444440, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5844
void dispatch5844(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4444520, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5846
void dispatch5846(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4444660, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5849
void dispatch5849(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4444560, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5851
void dispatch5851(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4444740, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5855
void dispatch5855(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4444280, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5856
void dispatch5856(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4444880, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5860
void dispatch5860(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4445040, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5862
void dispatch5862(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4445140, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5864
void dispatch5864(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4445220, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5865
void dispatch5865(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4445360, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5868
void dispatch5868(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4445260, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5870
void dispatch5870(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4445440, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5874
void dispatch5874(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4444980, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5875
void dispatch5875(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4445580, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5878
void dispatch5878(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4445680, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5880
void dispatch5880(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4445760, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5881
void dispatch5881(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4445900, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5884
void dispatch5884(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4445800, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5886
void dispatch5886(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4445980, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5891
void dispatch5891(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4445520, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5892
void dispatch5892(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4446100, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5894
void dispatch5894(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4446200, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5896
void dispatch5896(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4446280, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5897
void dispatch5897(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4446420, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5900
void dispatch5900(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4446320, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5902
void dispatch5902(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4446500, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5906
void dispatch5906(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4446640, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5909
void dispatch5909(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4446720, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5910
void dispatch5910(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4446860, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5913
void dispatch5913(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4446760, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5915
void dispatch5915(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4446940, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5918
void dispatch5918(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4447040, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5920
void dispatch5920(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4447120, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5921
void dispatch5921(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4447260, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5924
void dispatch5924(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4447160, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5926
void dispatch5926(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4447340, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5929
void dispatch5929(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4447460, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5930
void dispatch5930(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4447600, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5933
void dispatch5933(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4447500, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5935
void dispatch5935(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4447700, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5936
void dispatch5936(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4447840, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5939
void dispatch5939(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4447740, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5941
void dispatch5941(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4448020, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5944
void dispatch5944(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4447920, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5945
void dispatch5945(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4448200, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5948
void dispatch5948(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4448340, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5951
void dispatch5951(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4448460, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5953
void dispatch5953(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4448560, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5955
void dispatch5955(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4448640, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5962
void dispatch5962(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4448860, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5967
void dispatch5967(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4449000, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5972
void dispatch5972(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4449160, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5975
void dispatch5975(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4449060, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5981
void dispatch5981(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4449260, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5983
void dispatch5983(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4449360, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5985
void dispatch5985(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4449440, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5986
void dispatch5986(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4449580, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5989
void dispatch5989(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4449480, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5991
void dispatch5991(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4449660, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5995
void dispatch5995(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4449760, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5997
void dispatch5997(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4449860, output);
    clientmem::popframe(frame, 16);
}

// 原函式 5999
void dispatch5999(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4449940, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6000
void dispatch6000(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4450080, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6003
void dispatch6003(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4449980, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6005
void dispatch6005(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4450160, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6014
void dispatch6014(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4450320, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6017
void dispatch6017(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4450460, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6021
void dispatch6021(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4450580, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6023
void dispatch6023(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4450680, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6025
void dispatch6025(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4450760, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6026
void dispatch6026(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4450900, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6029
void dispatch6029(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4450800, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6031
void dispatch6031(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4450980, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6035
void dispatch6035(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4450520, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6036
void dispatch6036(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4451120, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6043
void dispatch6043(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4451300, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6046
void dispatch6046(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4451440, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6049
void dispatch6049(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4451560, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6051
void dispatch6051(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4451660, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6053
void dispatch6053(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4451740, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6054
void dispatch6054(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4451880, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6057
void dispatch6057(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4451780, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6059
void dispatch6059(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4451960, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6063
void dispatch6063(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4451500, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6064
void dispatch6064(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4452100, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6068
void dispatch6068(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4451180, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6073
void dispatch6073(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4452200, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6074
void dispatch6074(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4452340, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6077
void dispatch6077(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4452240, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6079
void dispatch6079(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4452520, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6082
void dispatch6082(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4452420, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6083
void dispatch6083(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4452700, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6086
void dispatch6086(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4452840, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6089
void dispatch6089(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4452960, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6091
void dispatch6091(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4453060, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6093
void dispatch6093(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4453140, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6094
void dispatch6094(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4453280, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6097
void dispatch6097(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4453180, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6099
void dispatch6099(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4453360, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6103
void dispatch6103(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4452900, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6104
void dispatch6104(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4453500, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6108
void dispatch6108(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4452580, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6109
void dispatch6109(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4453660, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6112
void dispatch6112(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4453560, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6117
void dispatch6117(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4453800, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6118
void dispatch6118(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4453940, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6121
void dispatch6121(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4453840, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6123
void dispatch6123(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4454120, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6126
void dispatch6126(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4454020, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6127
void dispatch6127(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4454300, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6130
void dispatch6130(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4454440, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6133
void dispatch6133(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4454560, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6135
void dispatch6135(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4454660, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6137
void dispatch6137(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4454740, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6138
void dispatch6138(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4454880, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6141
void dispatch6141(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4454780, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6143
void dispatch6143(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4454960, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6147
void dispatch6147(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4454500, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6148
void dispatch6148(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4455100, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6152
void dispatch6152(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4454180, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6153
void dispatch6153(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4455260, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6156
void dispatch6156(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4455160, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6159
void dispatch6159(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4455360, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6160
void dispatch6160(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4455500, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6163
void dispatch6163(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4455400, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6165
void dispatch6165(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4455680, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6168
void dispatch6168(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4455580, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6169
void dispatch6169(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4455860, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6172
void dispatch6172(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4456000, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6175
void dispatch6175(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4456120, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6177
void dispatch6177(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4456220, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6179
void dispatch6179(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4456300, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6180
void dispatch6180(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4456440, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6183
void dispatch6183(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4456340, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6185
void dispatch6185(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4456520, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6189
void dispatch6189(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4456060, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6190
void dispatch6190(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4456660, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6194
void dispatch6194(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4455740, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6195
void dispatch6195(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4456820, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6198
void dispatch6198(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4456720, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6201
void dispatch6201(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4457040, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6204
void dispatch6204(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4456940, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6205
void dispatch6205(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4457220, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6208
void dispatch6208(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4457360, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6211
void dispatch6211(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4457480, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6213
void dispatch6213(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4457580, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6215
void dispatch6215(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4457660, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6216
void dispatch6216(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4457800, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6219
void dispatch6219(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4457700, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6221
void dispatch6221(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4457880, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6225
void dispatch6225(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4457420, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6226
void dispatch6226(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4458020, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6230
void dispatch6230(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4457100, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6231
void dispatch6231(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4458180, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6235
void dispatch6235(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4458080, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6237
void dispatch6237(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4458380, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6240
void dispatch6240(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4458280, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6241
void dispatch6241(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4458560, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6245
void dispatch6245(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4458700, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6248
void dispatch6248(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4458820, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6250
void dispatch6250(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4458920, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6252
void dispatch6252(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4459000, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6253
void dispatch6253(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4459140, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6257
void dispatch6257(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4459040, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6259
void dispatch6259(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4459220, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6263
void dispatch6263(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4458760, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6264
void dispatch6264(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4459360, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6269
void dispatch6269(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4458440, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6270
void dispatch6270(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4459520, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6273
void dispatch6273(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4459420, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6275
void dispatch6275(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4459720, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6279
void dispatch6279(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4459860, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6282
void dispatch6282(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4459980, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6284
void dispatch6284(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4460080, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6286
void dispatch6286(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4460160, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6288
void dispatch6288(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4460300, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6291
void dispatch6291(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4460200, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6293
void dispatch6293(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4460380, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6297
void dispatch6297(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4459920, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6298
void dispatch6298(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4460520, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6302
void dispatch6302(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4459600, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6303
void dispatch6303(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4460720, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6306
void dispatch6306(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4460860, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6309
void dispatch6309(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4460980, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6311
void dispatch6311(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4461080, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6313
void dispatch6313(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4461160, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6314
void dispatch6314(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4461300, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6317
void dispatch6317(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4461200, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6320
void dispatch6320(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4461380, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6324
void dispatch6324(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4460920, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6325
void dispatch6325(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4461520, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6329
void dispatch6329(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4461680, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6332
void dispatch6332(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4461820, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6335
void dispatch6335(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4461940, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6337
void dispatch6337(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4462040, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6340
void dispatch6340(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4462120, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6341
void dispatch6341(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4462260, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6344
void dispatch6344(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4462160, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6346
void dispatch6346(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4462340, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6350
void dispatch6350(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4461880, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6351
void dispatch6351(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4462480, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6355
void dispatch6355(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4462640, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6357
void dispatch6357(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4462740, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6359
void dispatch6359(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4462820, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6361
void dispatch6361(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4462960, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6364
void dispatch6364(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4462860, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6366
void dispatch6366(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4463040, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6370
void dispatch6370(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4462580, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6371
void dispatch6371(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4463180, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6373
void dispatch6373(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4463280, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6375
void dispatch6375(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4463360, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6376
void dispatch6376(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4463500, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6379
void dispatch6379(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4463400, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6382
void dispatch6382(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4463580, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6386
void dispatch6386(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4463120, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6387
void dispatch6387(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4463700, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6389
void dispatch6389(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4463800, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6391
void dispatch6391(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4463880, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6392
void dispatch6392(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4464020, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6395
void dispatch6395(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4463920, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6397
void dispatch6397(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4464100, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6401
void dispatch6401(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4464240, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6403
void dispatch6403(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4464320, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6404
void dispatch6404(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4464460, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6407
void dispatch6407(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4464360, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6409
void dispatch6409(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4464540, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6412
void dispatch6412(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4464640, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6414
void dispatch6414(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4464720, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6415
void dispatch6415(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4464860, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6418
void dispatch6418(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4464760, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6420
void dispatch6420(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4464940, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6424
void dispatch6424(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4465060, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6425
void dispatch6425(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4465200, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6428
void dispatch6428(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4465100, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6430
void dispatch6430(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4465300, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6431
void dispatch6431(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4465440, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6434
void dispatch6434(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4465340, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6436
void dispatch6436(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4465620, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6439
void dispatch6439(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4465520, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6440
void dispatch6440(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4465800, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6443
void dispatch6443(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4465940, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6446
void dispatch6446(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4466060, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6448
void dispatch6448(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4466160, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6450
void dispatch6450(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4466240, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6452
void dispatch6452(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4466380, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6455
void dispatch6455(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4466280, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6457
void dispatch6457(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4466460, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6461
void dispatch6461(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4466000, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6462
void dispatch6462(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4466600, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6466
void dispatch6466(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4465680, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6467
void dispatch6467(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4466760, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6470
void dispatch6470(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4466660, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6474
void dispatch6474(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4465000, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6476
void dispatch6476(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4466860, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6478
void dispatch6478(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4466960, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6480
void dispatch6480(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4467040, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6481
void dispatch6481(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4467180, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6485
void dispatch6485(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4467080, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6487
void dispatch6487(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4467260, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6491
void dispatch6491(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4467360, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6493
void dispatch6493(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4467460, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6495
void dispatch6495(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4467540, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6496
void dispatch6496(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4467680, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6499
void dispatch6499(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4467580, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6501
void dispatch6501(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4467760, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6510
void dispatch6510(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4462540, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6511
void dispatch6511(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4467920, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6514
void dispatch6514(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4468060, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6517
void dispatch6517(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4468180, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6519
void dispatch6519(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4468280, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6521
void dispatch6521(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4468360, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6522
void dispatch6522(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4468500, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6525
void dispatch6525(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4468400, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6527
void dispatch6527(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4468580, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6531
void dispatch6531(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4468120, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6532
void dispatch6532(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4468720, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6538
void dispatch6538(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4460580, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6539
void dispatch6539(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4468900, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6542
void dispatch6542(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4469040, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6545
void dispatch6545(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4469160, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6547
void dispatch6547(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4469260, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6549
void dispatch6549(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4469340, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6550
void dispatch6550(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4469480, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6553
void dispatch6553(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4469380, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6555
void dispatch6555(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4469560, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6560
void dispatch6560(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4469100, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6561
void dispatch6561(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4469700, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6565
void dispatch6565(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4468780, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6569
void dispatch6569(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4469800, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6570
void dispatch6570(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4469940, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6573
void dispatch6573(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4469840, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6575
void dispatch6575(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4470120, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6578
void dispatch6578(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4470020, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6579
void dispatch6579(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4470300, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6582
void dispatch6582(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4470440, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6585
void dispatch6585(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4470560, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6587
void dispatch6587(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4470660, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6589
void dispatch6589(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4470740, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6590
void dispatch6590(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4470880, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6593
void dispatch6593(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4470780, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6595
void dispatch6595(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4470960, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6599
void dispatch6599(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4470500, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6600
void dispatch6600(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4471100, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6604
void dispatch6604(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4470180, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6605
void dispatch6605(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4471260, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6608
void dispatch6608(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4471160, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6613
void dispatch6613(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4453720, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6614
void dispatch6614(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4471460, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6617
void dispatch6617(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4471360, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6618
void dispatch6618(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4471640, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6621
void dispatch6621(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4471780, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6624
void dispatch6624(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4471900, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6626
void dispatch6626(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4472000, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6628
void dispatch6628(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4472080, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6629
void dispatch6629(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4472220, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6632
void dispatch6632(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4472120, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6634
void dispatch6634(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4472300, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6638
void dispatch6638(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4471840, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6639
void dispatch6639(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4472440, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6643
void dispatch6643(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4471520, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6644
void dispatch6644(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4472600, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6647
void dispatch6647(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4472500, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6649
void dispatch6649(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4472800, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6652
void dispatch6652(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4472700, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6653
void dispatch6653(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4472980, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6656
void dispatch6656(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4473120, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6659
void dispatch6659(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4473240, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6661
void dispatch6661(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4473340, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6663
void dispatch6663(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4473420, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6664
void dispatch6664(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4473560, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6668
void dispatch6668(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4473460, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6670
void dispatch6670(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4473640, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6674
void dispatch6674(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4473180, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6675
void dispatch6675(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4473780, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6679
void dispatch6679(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4472860, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6680
void dispatch6680(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4473940, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6683
void dispatch6683(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4473840, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6685
void dispatch6685(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4474140, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6689
void dispatch6689(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4474280, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6692
void dispatch6692(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4474400, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6694
void dispatch6694(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4474500, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6696
void dispatch6696(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4474580, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6697
void dispatch6697(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4474720, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6700
void dispatch6700(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4474620, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6702
void dispatch6702(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4474800, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6706
void dispatch6706(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4474340, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6707
void dispatch6707(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4474940, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6711
void dispatch6711(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4474020, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6712
void dispatch6712(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4475140, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6715
void dispatch6715(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4475280, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6718
void dispatch6718(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4475400, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6720
void dispatch6720(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4475500, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6722
void dispatch6722(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4475580, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6723
void dispatch6723(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4475720, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6726
void dispatch6726(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4475620, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6728
void dispatch6728(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4475800, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6732
void dispatch6732(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4475340, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6733
void dispatch6733(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4475940, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6737
void dispatch6737(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4476100, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6741
void dispatch6741(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4476240, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6744
void dispatch6744(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4476360, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6746
void dispatch6746(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4476460, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6748
void dispatch6748(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4476540, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6749
void dispatch6749(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4476680, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6752
void dispatch6752(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4476580, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6754
void dispatch6754(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4476760, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6758
void dispatch6758(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4476300, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6759
void dispatch6759(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4476900, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6763
void dispatch6763(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4477060, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6765
void dispatch6765(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4477160, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6767
void dispatch6767(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4477240, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6768
void dispatch6768(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4477380, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6772
void dispatch6772(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4477280, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6774
void dispatch6774(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4477460, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6778
void dispatch6778(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4477000, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6779
void dispatch6779(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4477600, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6781
void dispatch6781(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4477700, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6783
void dispatch6783(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4477780, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6784
void dispatch6784(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4477920, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6787
void dispatch6787(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4477820, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6789
void dispatch6789(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4478000, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6793
void dispatch6793(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4477540, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6794
void dispatch6794(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4478120, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6796
void dispatch6796(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4478220, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6798
void dispatch6798(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4478300, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6799
void dispatch6799(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4478440, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6802
void dispatch6802(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4478340, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6804
void dispatch6804(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4478520, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6808
void dispatch6808(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4478660, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6810
void dispatch6810(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4478740, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6811
void dispatch6811(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4478880, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6814
void dispatch6814(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4478780, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6816
void dispatch6816(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4478960, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6819
void dispatch6819(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4479060, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6821
void dispatch6821(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4479140, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6822
void dispatch6822(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4479280, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6825
void dispatch6825(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4479180, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6827
void dispatch6827(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4479360, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6830
void dispatch6830(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4479480, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6831
void dispatch6831(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4479620, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6834
void dispatch6834(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4479520, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6836
void dispatch6836(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4479720, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6837
void dispatch6837(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4479860, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6840
void dispatch6840(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4479760, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6842
void dispatch6842(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4480040, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6845
void dispatch6845(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4479940, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6846
void dispatch6846(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4480220, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6849
void dispatch6849(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4480360, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6852
void dispatch6852(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4480480, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6854
void dispatch6854(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4480580, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6856
void dispatch6856(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4480660, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6857
void dispatch6857(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4480800, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6860
void dispatch6860(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4480700, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6862
void dispatch6862(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4480880, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6866
void dispatch6866(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4480420, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6867
void dispatch6867(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4481020, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6872
void dispatch6872(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4480100, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6873
void dispatch6873(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4481180, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6876
void dispatch6876(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4481080, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6880
void dispatch6880(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4479420, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6882
void dispatch6882(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4481280, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6884
void dispatch6884(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4481380, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6886
void dispatch6886(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4481460, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6887
void dispatch6887(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4481600, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6890
void dispatch6890(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4481500, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6892
void dispatch6892(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4481680, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6896
void dispatch6896(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4481780, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6898
void dispatch6898(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4481880, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6900
void dispatch6900(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4481960, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6902
void dispatch6902(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4482100, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6905
void dispatch6905(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4482000, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6907
void dispatch6907(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4482180, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6915
void dispatch6915(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4476960, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6916
void dispatch6916(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4482340, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6919
void dispatch6919(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4482480, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6922
void dispatch6922(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4482600, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6924
void dispatch6924(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4482700, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6926
void dispatch6926(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4482780, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6927
void dispatch6927(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4482920, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6930
void dispatch6930(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4482820, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6932
void dispatch6932(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4483000, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6936
void dispatch6936(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4482540, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6937
void dispatch6937(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4483140, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6942
void dispatch6942(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4475000, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6943
void dispatch6943(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4483320, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6946
void dispatch6946(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4483460, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6949
void dispatch6949(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4483580, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6951
void dispatch6951(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4483680, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6953
void dispatch6953(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4483760, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6954
void dispatch6954(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4483900, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6957
void dispatch6957(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4483800, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6959
void dispatch6959(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4483980, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6963
void dispatch6963(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4483520, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6964
void dispatch6964(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4484120, output);
    clientmem::popframe(frame, 16);
}

// 原函式 6968
void dispatch6968(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4483200, output);
    clientmem::popframe(frame, 16);
}

// 原函式 7682
void dispatch7682(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4519808, output);
    clientmem::popframe(frame, 16);
}

// 原函式 7683
void dispatch7683(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4519948, output);
    clientmem::popframe(frame, 16);
}

// 原函式 7686
void dispatch7686(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4519848, output);
    clientmem::popframe(frame, 16);
}

// 原函式 7688
void dispatch7688(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4520128, output);
    clientmem::popframe(frame, 16);
}

// 原函式 7692
void dispatch7692(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4520028, output);
    clientmem::popframe(frame, 16);
}

// 原函式 7693
void dispatch7693(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4520308, output);
    clientmem::popframe(frame, 16);
}

// 原函式 7696
void dispatch7696(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4520448, output);
    clientmem::popframe(frame, 16);
}

// 原函式 7699
void dispatch7699(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4520568, output);
    clientmem::popframe(frame, 16);
}

// 原函式 7702
void dispatch7702(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4520668, output);
    clientmem::popframe(frame, 16);
}

// 原函式 7704
void dispatch7704(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4520748, output);
    clientmem::popframe(frame, 16);
}

// 原函式 7712
void dispatch7712(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4520968, output);
    clientmem::popframe(frame, 16);
}

// 原函式 7717
void dispatch7717(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4521108, output);
    clientmem::popframe(frame, 16);
}

// 原函式 7723
void dispatch7723(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4521268, output);
    clientmem::popframe(frame, 16);
}

// 原函式 7726
void dispatch7726(U32, U32 output) {
    const U32 frame = clientmem::pushframe(16);
    dispatchslot(frame + 8, 4521168, output);
    clientmem::popframe(frame, 16);
}

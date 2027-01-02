#include "functions.hpp"

// 回呼可能修改虛表指標，寫入後要從物件本身取回。
static inline void dispatchslot(U32 slot, U32 table, U32 output) {
    store<U32>(slot, 0, table);
    const U32 methods = load<U32>(slot, 0);
    const U32 invoke = load<U32>(methods, 8);
    reinterpret_cast<void(*)(U32, U32)>(invoke)(slot, output);
}

// 原函式 4032
void dispatch4032(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4556968, output);
    dispatchslot(frame + 16, 4557008, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4045
void dispatch4045(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4484380, output);
    dispatchslot(frame + 16, 4484420, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4049
void dispatch4049(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4484240, frame + 16);
    dispatchslot(frame + 8, 4484280, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4051
void dispatch4051(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4484560, output);
    dispatchslot(frame + 16, 4484600, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4055
void dispatch4055(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4484740, output);
    dispatchslot(frame + 16, 4484780, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4058
void dispatch4058(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4484880, output);
    dispatchslot(frame + 16, 4484920, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4062
void dispatch4062(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4485000, output);
    dispatchslot(frame + 16, 4485040, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4064
void dispatch4064(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4485100, output);
    dispatchslot(frame + 16, 4485140, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4067
void dispatch4067(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4485320, output);
    dispatchslot(frame + 16, 4485360, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4071
void dispatch4071(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4485180, frame + 16);
    dispatchslot(frame + 8, 4485220, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4073
void dispatch4073(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4485400, output);
    dispatchslot(frame + 16, 4485440, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4075
void dispatch4075(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4484980, frame + 16);
    dispatchslot(frame + 8, 4485060, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4078
void dispatch4078(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4485540, output);
    dispatchslot(frame + 16, 4485580, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4084
void dispatch4084(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4485700, output);
    dispatchslot(frame + 16, 4485740, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4088
void dispatch4088(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4484220, frame + 16);
    dispatchslot(frame + 8, 4484440, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4091
void dispatch4091(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4485940, output);
    dispatchslot(frame + 16, 4485980, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4095
void dispatch4095(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4485800, frame + 16);
    dispatchslot(frame + 8, 4485840, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4097
void dispatch4097(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4486120, output);
    dispatchslot(frame + 16, 4486160, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4101
void dispatch4101(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4486300, output);
    dispatchslot(frame + 16, 4486340, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4105
void dispatch4105(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4486440, output);
    dispatchslot(frame + 16, 4486480, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4108
void dispatch4108(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4486560, output);
    dispatchslot(frame + 16, 4486600, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4110
void dispatch4110(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4486660, output);
    dispatchslot(frame + 16, 4486700, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4113
void dispatch4113(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4486880, output);
    dispatchslot(frame + 16, 4486920, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4117
void dispatch4117(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4486740, frame + 16);
    dispatchslot(frame + 8, 4486780, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4119
void dispatch4119(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4486960, output);
    dispatchslot(frame + 16, 4487000, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4121
void dispatch4121(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4486540, frame + 16);
    dispatchslot(frame + 8, 4486620, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4124
void dispatch4124(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4487100, output);
    dispatchslot(frame + 16, 4487140, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4130
void dispatch4130(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4487260, output);
    dispatchslot(frame + 16, 4487300, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4134
void dispatch4134(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4485780, frame + 16);
    dispatchslot(frame + 8, 4486000, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4137
void dispatch4137(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4487480, output);
    dispatchslot(frame + 16, 4487520, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4141
void dispatch4141(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4487660, output);
    dispatchslot(frame + 16, 4487700, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4144
void dispatch4144(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4487800, output);
    dispatchslot(frame + 16, 4487840, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4149
void dispatch4149(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4487920, output);
    dispatchslot(frame + 16, 4487960, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4151
void dispatch4151(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4488020, output);
    dispatchslot(frame + 16, 4488060, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4154
void dispatch4154(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4488240, output);
    dispatchslot(frame + 16, 4488280, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4157
void dispatch4157(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4488100, frame + 16);
    dispatchslot(frame + 8, 4488140, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4160
void dispatch4160(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4488320, output);
    dispatchslot(frame + 16, 4488360, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4162
void dispatch4162(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4487900, frame + 16);
    dispatchslot(frame + 8, 4487980, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4165
void dispatch4165(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4488460, output);
    dispatchslot(frame + 16, 4488500, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4171
void dispatch4171(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4488620, output);
    dispatchslot(frame + 16, 4488660, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4176
void dispatch4176(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4488820, output);
    dispatchslot(frame + 16, 4488860, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4180
void dispatch4180(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4489000, output);
    dispatchslot(frame + 16, 4489040, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4184
void dispatch4184(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4489140, output);
    dispatchslot(frame + 16, 4489180, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4187
void dispatch4187(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4489260, output);
    dispatchslot(frame + 16, 4489300, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4189
void dispatch4189(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4489360, output);
    dispatchslot(frame + 16, 4489400, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4193
void dispatch4193(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4489580, output);
    dispatchslot(frame + 16, 4489620, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4196
void dispatch4196(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4489440, frame + 16);
    dispatchslot(frame + 8, 4489480, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4198
void dispatch4198(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4489660, output);
    dispatchslot(frame + 16, 4489700, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4200
void dispatch4200(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4489240, frame + 16);
    dispatchslot(frame + 8, 4489320, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4204
void dispatch4204(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4489800, output);
    dispatchslot(frame + 16, 4489840, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4209
void dispatch4209(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4489960, output);
    dispatchslot(frame + 16, 4490000, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4215
void dispatch4215(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4490160, output);
    dispatchslot(frame + 16, 4490200, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4218
void dispatch4218(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4490300, output);
    dispatchslot(frame + 16, 4490340, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4221
void dispatch4221(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4490420, output);
    dispatchslot(frame + 16, 4490460, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4223
void dispatch4223(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4490520, output);
    dispatchslot(frame + 16, 4490560, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4227
void dispatch4227(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4490740, output);
    dispatchslot(frame + 16, 4490780, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4230
void dispatch4230(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4490600, frame + 16);
    dispatchslot(frame + 8, 4490640, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4232
void dispatch4232(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4490820, output);
    dispatchslot(frame + 16, 4490860, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4234
void dispatch4234(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4490400, frame + 16);
    dispatchslot(frame + 8, 4490480, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4238
void dispatch4238(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4490960, output);
    dispatchslot(frame + 16, 4491000, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4243
void dispatch4243(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4491160, output);
    dispatchslot(frame + 16, 4491200, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4246
void dispatch4246(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4491300, output);
    dispatchslot(frame + 16, 4491340, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4250
void dispatch4250(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4491420, output);
    dispatchslot(frame + 16, 4491460, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4252
void dispatch4252(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4491520, output);
    dispatchslot(frame + 16, 4491560, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4255
void dispatch4255(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4491740, output);
    dispatchslot(frame + 16, 4491780, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4260
void dispatch4260(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4491600, frame + 16);
    dispatchslot(frame + 8, 4491640, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4262
void dispatch4262(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4491820, output);
    dispatchslot(frame + 16, 4491860, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4264
void dispatch4264(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4491400, frame + 16);
    dispatchslot(frame + 8, 4491480, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4267
void dispatch4267(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4491960, output);
    dispatchslot(frame + 16, 4492000, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4272
void dispatch4272(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4492120, output);
    dispatchslot(frame + 16, 4492160, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4275
void dispatch4275(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4492260, output);
    dispatchslot(frame + 16, 4492300, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4278
void dispatch4278(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4492380, output);
    dispatchslot(frame + 16, 4492420, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4280
void dispatch4280(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4492480, output);
    dispatchslot(frame + 16, 4492520, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4284
void dispatch4284(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4492700, output);
    dispatchslot(frame + 16, 4492740, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4287
void dispatch4287(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4492560, frame + 16);
    dispatchslot(frame + 8, 4492600, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4289
void dispatch4289(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4492780, output);
    dispatchslot(frame + 16, 4492820, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4291
void dispatch4291(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4492360, frame + 16);
    dispatchslot(frame + 8, 4492440, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4295
void dispatch4295(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4492920, output);
    dispatchslot(frame + 16, 4492960, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4299
void dispatch4299(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4493080, output);
    dispatchslot(frame + 16, 4493120, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4301
void dispatch4301(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4493180, output);
    dispatchslot(frame + 16, 4493220, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4305
void dispatch4305(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4493400, output);
    dispatchslot(frame + 16, 4493440, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4308
void dispatch4308(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4493260, frame + 16);
    dispatchslot(frame + 8, 4493300, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4310
void dispatch4310(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4493480, output);
    dispatchslot(frame + 16, 4493520, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4312
void dispatch4312(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4493060, frame + 16);
    dispatchslot(frame + 8, 4493140, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4316
void dispatch4316(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4493620, output);
    dispatchslot(frame + 16, 4493660, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4318
void dispatch4318(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4493720, output);
    dispatchslot(frame + 16, 4493760, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4321
void dispatch4321(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4493940, output);
    dispatchslot(frame + 16, 4493980, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4324
void dispatch4324(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4493800, frame + 16);
    dispatchslot(frame + 8, 4493840, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4327
void dispatch4327(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4494020, output);
    dispatchslot(frame + 16, 4494060, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4329
void dispatch4329(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4493600, frame + 16);
    dispatchslot(frame + 8, 4493680, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4332
void dispatch4332(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4494140, output);
    dispatchslot(frame + 16, 4494180, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4334
void dispatch4334(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4494240, output);
    dispatchslot(frame + 16, 4494280, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4338
void dispatch4338(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4494460, output);
    dispatchslot(frame + 16, 4494500, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4341
void dispatch4341(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4494320, frame + 16);
    dispatchslot(frame + 8, 4494360, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4343
void dispatch4343(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4494540, output);
    dispatchslot(frame + 16, 4494580, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4345
void dispatch4345(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4494120, frame + 16);
    dispatchslot(frame + 8, 4494200, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4348
void dispatch4348(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4494680, output);
    dispatchslot(frame + 16, 4494720, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4351
void dispatch4351(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4494900, output);
    dispatchslot(frame + 16, 4494940, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4354
void dispatch4354(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4494760, frame + 16);
    dispatchslot(frame + 8, 4494800, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4356
void dispatch4356(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4494980, output);
    dispatchslot(frame + 16, 4495020, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4360
void dispatch4360(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4495080, output);
    dispatchslot(frame + 16, 4495120, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4363
void dispatch4363(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4495300, output);
    dispatchslot(frame + 16, 4495340, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4366
void dispatch4366(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4495160, frame + 16);
    dispatchslot(frame + 8, 4495200, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4368
void dispatch4368(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4495380, output);
    dispatchslot(frame + 16, 4495420, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4374
void dispatch4374(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4495640, output);
    dispatchslot(frame + 16, 4495680, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4377
void dispatch4377(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4495500, frame + 16);
    dispatchslot(frame + 8, 4495540, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4380
void dispatch4380(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4495880, output);
    dispatchslot(frame + 16, 4495920, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4384
void dispatch4384(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4495740, frame + 16);
    dispatchslot(frame + 8, 4495780, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4386
void dispatch4386(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4496060, output);
    dispatchslot(frame + 16, 4496100, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4390
void dispatch4390(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4496240, output);
    dispatchslot(frame + 16, 4496280, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4394
void dispatch4394(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4496380, output);
    dispatchslot(frame + 16, 4496420, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4397
void dispatch4397(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4496500, output);
    dispatchslot(frame + 16, 4496540, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4399
void dispatch4399(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4496600, output);
    dispatchslot(frame + 16, 4496640, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4409
void dispatch4409(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4496900, output);
    dispatchslot(frame + 16, 4496940, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4415
void dispatch4415(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4497040, output);
    dispatchslot(frame + 16, 4497080, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4420
void dispatch4420(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4497200, output);
    dispatchslot(frame + 16, 4497240, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4430
void dispatch4430(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4497300, output);
    dispatchslot(frame + 16, 4497340, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4432
void dispatch4432(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4497400, output);
    dispatchslot(frame + 16, 4497440, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4436
void dispatch4436(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4497620, output);
    dispatchslot(frame + 16, 4497660, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4439
void dispatch4439(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4497480, frame + 16);
    dispatchslot(frame + 8, 4497520, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4441
void dispatch4441(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4497700, output);
    dispatchslot(frame + 16, 4497740, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4443
void dispatch4443(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4497280, frame + 16);
    dispatchslot(frame + 8, 4497360, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4445
void dispatch4445(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4497800, output);
    dispatchslot(frame + 16, 4497840, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4448
void dispatch4448(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4497900, output);
    dispatchslot(frame + 16, 4497940, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4451
void dispatch4451(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4498120, output);
    dispatchslot(frame + 16, 4498160, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4454
void dispatch4454(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4497980, frame + 16);
    dispatchslot(frame + 8, 4498020, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4456
void dispatch4456(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4498200, output);
    dispatchslot(frame + 16, 4498240, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4459
void dispatch4459(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4497780, frame + 16);
    dispatchslot(frame + 8, 4497860, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4466
void dispatch4466(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4498360, output);
    dispatchslot(frame + 16, 4498400, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4470
void dispatch4470(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4498500, output);
    dispatchslot(frame + 16, 4498540, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4473
void dispatch4473(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4498620, output);
    dispatchslot(frame + 16, 4498660, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4475
void dispatch4475(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4498720, output);
    dispatchslot(frame + 16, 4498760, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4478
void dispatch4478(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4498940, output);
    dispatchslot(frame + 16, 4498980, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4483
void dispatch4483(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4498800, frame + 16);
    dispatchslot(frame + 8, 4498840, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4485
void dispatch4485(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4499020, output);
    dispatchslot(frame + 16, 4499060, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4487
void dispatch4487(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4498600, frame + 16);
    dispatchslot(frame + 8, 4498680, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4490
void dispatch4490(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4499160, output);
    dispatchslot(frame + 16, 4499200, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4497
void dispatch4497(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4499340, output);
    dispatchslot(frame + 16, 4499380, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4500
void dispatch4500(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4499480, output);
    dispatchslot(frame + 16, 4499520, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4504
void dispatch4504(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4499600, output);
    dispatchslot(frame + 16, 4499640, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4506
void dispatch4506(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4499700, output);
    dispatchslot(frame + 16, 4499740, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4509
void dispatch4509(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4499920, output);
    dispatchslot(frame + 16, 4499960, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4512
void dispatch4512(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4499780, frame + 16);
    dispatchslot(frame + 8, 4499820, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4515
void dispatch4515(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4500000, output);
    dispatchslot(frame + 16, 4500040, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4517
void dispatch4517(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4499580, frame + 16);
    dispatchslot(frame + 8, 4499660, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4520
void dispatch4520(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4500140, output);
    dispatchslot(frame + 16, 4500180, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4530
void dispatch4530(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4500380, output);
    dispatchslot(frame + 16, 4500420, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4533
void dispatch4533(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4500240, frame + 16);
    dispatchslot(frame + 8, 4500280, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4536
void dispatch4536(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4500560, output);
    dispatchslot(frame + 16, 4500600, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4540
void dispatch4540(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4500740, output);
    dispatchslot(frame + 16, 4500780, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4543
void dispatch4543(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4500880, output);
    dispatchslot(frame + 16, 4500920, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4547
void dispatch4547(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4501000, output);
    dispatchslot(frame + 16, 4501040, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4549
void dispatch4549(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4501100, output);
    dispatchslot(frame + 16, 4501140, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4552
void dispatch4552(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4501320, output);
    dispatchslot(frame + 16, 4501360, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4555
void dispatch4555(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4501180, frame + 16);
    dispatchslot(frame + 8, 4501220, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4558
void dispatch4558(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4501400, output);
    dispatchslot(frame + 16, 4501440, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4560
void dispatch4560(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4500980, frame + 16);
    dispatchslot(frame + 8, 4501060, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4563
void dispatch4563(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4501540, output);
    dispatchslot(frame + 16, 4501580, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4569
void dispatch4569(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4501700, output);
    dispatchslot(frame + 16, 4501740, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4573
void dispatch4573(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4500220, frame + 16);
    dispatchslot(frame + 8, 4500440, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4578
void dispatch4578(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4501920, output);
    dispatchslot(frame + 16, 4501960, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4583
void dispatch4583(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4502100, output);
    dispatchslot(frame + 16, 4502140, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4586
void dispatch4586(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4502240, output);
    dispatchslot(frame + 16, 4502280, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4589
void dispatch4589(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4502360, output);
    dispatchslot(frame + 16, 4502400, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4592
void dispatch4592(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4502460, output);
    dispatchslot(frame + 16, 4502500, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4595
void dispatch4595(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4502680, output);
    dispatchslot(frame + 16, 4502720, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4598
void dispatch4598(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4502540, frame + 16);
    dispatchslot(frame + 8, 4502580, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4600
void dispatch4600(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4502760, output);
    dispatchslot(frame + 16, 4502800, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4603
void dispatch4603(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4502340, frame + 16);
    dispatchslot(frame + 8, 4502420, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4606
void dispatch4606(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4502900, output);
    dispatchslot(frame + 16, 4502940, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4611
void dispatch4611(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4503060, output);
    dispatchslot(frame + 16, 4503100, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4617
void dispatch4617(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4503260, output);
    dispatchslot(frame + 16, 4503300, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4621
void dispatch4621(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4503440, output);
    dispatchslot(frame + 16, 4503480, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4625
void dispatch4625(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4503580, output);
    dispatchslot(frame + 16, 4503620, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4628
void dispatch4628(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4503700, output);
    dispatchslot(frame + 16, 4503740, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4630
void dispatch4630(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4503800, output);
    dispatchslot(frame + 16, 4503840, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4633
void dispatch4633(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4504020, output);
    dispatchslot(frame + 16, 4504060, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4637
void dispatch4637(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4503880, frame + 16);
    dispatchslot(frame + 8, 4503920, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4639
void dispatch4639(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4504100, output);
    dispatchslot(frame + 16, 4504140, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4641
void dispatch4641(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4503680, frame + 16);
    dispatchslot(frame + 8, 4503760, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4644
void dispatch4644(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4504240, output);
    dispatchslot(frame + 16, 4504280, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4650
void dispatch4650(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4504400, output);
    dispatchslot(frame + 16, 4504440, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4655
void dispatch4655(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4504600, output);
    dispatchslot(frame + 16, 4504640, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4659
void dispatch4659(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4504740, output);
    dispatchslot(frame + 16, 4504780, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4662
void dispatch4662(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4504860, output);
    dispatchslot(frame + 16, 4504900, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4664
void dispatch4664(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4504960, output);
    dispatchslot(frame + 16, 4505000, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4668
void dispatch4668(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4505180, output);
    dispatchslot(frame + 16, 4505220, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4671
void dispatch4671(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4505040, frame + 16);
    dispatchslot(frame + 8, 4505080, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4673
void dispatch4673(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4505260, output);
    dispatchslot(frame + 16, 4505300, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4675
void dispatch4675(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4504840, frame + 16);
    dispatchslot(frame + 8, 4504920, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4679
void dispatch4679(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4505400, output);
    dispatchslot(frame + 16, 4505440, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4684
void dispatch4684(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4505600, output);
    dispatchslot(frame + 16, 4505640, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4687
void dispatch4687(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4505740, output);
    dispatchslot(frame + 16, 4505780, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4691
void dispatch4691(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4505860, output);
    dispatchslot(frame + 16, 4505900, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4693
void dispatch4693(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4505960, output);
    dispatchslot(frame + 16, 4506000, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4696
void dispatch4696(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4506180, output);
    dispatchslot(frame + 16, 4506220, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4699
void dispatch4699(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4506040, frame + 16);
    dispatchslot(frame + 8, 4506080, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4703
void dispatch4703(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4506260, output);
    dispatchslot(frame + 16, 4506300, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4705
void dispatch4705(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4505840, frame + 16);
    dispatchslot(frame + 8, 4505920, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4708
void dispatch4708(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4506400, output);
    dispatchslot(frame + 16, 4506440, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4712
void dispatch4712(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4506560, output);
    dispatchslot(frame + 16, 4506600, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4715
void dispatch4715(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4506700, output);
    dispatchslot(frame + 16, 4506740, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4718
void dispatch4718(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4506820, output);
    dispatchslot(frame + 16, 4506860, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4720
void dispatch4720(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4506920, output);
    dispatchslot(frame + 16, 4506960, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4724
void dispatch4724(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4507140, output);
    dispatchslot(frame + 16, 4507180, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4727
void dispatch4727(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4507000, frame + 16);
    dispatchslot(frame + 8, 4507040, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4729
void dispatch4729(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4507220, output);
    dispatchslot(frame + 16, 4507260, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4731
void dispatch4731(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4506800, frame + 16);
    dispatchslot(frame + 8, 4506880, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4735
void dispatch4735(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4507360, output);
    dispatchslot(frame + 16, 4507400, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4739
void dispatch4739(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4507520, output);
    dispatchslot(frame + 16, 4507560, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4741
void dispatch4741(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4507620, output);
    dispatchslot(frame + 16, 4507660, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4744
void dispatch4744(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4507840, output);
    dispatchslot(frame + 16, 4507880, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4747
void dispatch4747(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4507700, frame + 16);
    dispatchslot(frame + 8, 4507740, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4749
void dispatch4749(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4507920, output);
    dispatchslot(frame + 16, 4507960, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4751
void dispatch4751(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4507500, frame + 16);
    dispatchslot(frame + 8, 4507580, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4755
void dispatch4755(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4508060, output);
    dispatchslot(frame + 16, 4508100, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4757
void dispatch4757(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4508160, output);
    dispatchslot(frame + 16, 4508200, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4760
void dispatch4760(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4508380, output);
    dispatchslot(frame + 16, 4508420, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4763
void dispatch4763(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4508240, frame + 16);
    dispatchslot(frame + 8, 4508280, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4766
void dispatch4766(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4508460, output);
    dispatchslot(frame + 16, 4508500, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4768
void dispatch4768(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4508040, frame + 16);
    dispatchslot(frame + 8, 4508120, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4771
void dispatch4771(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4508580, output);
    dispatchslot(frame + 16, 4508620, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4773
void dispatch4773(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4508680, output);
    dispatchslot(frame + 16, 4508720, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4777
void dispatch4777(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4508900, output);
    dispatchslot(frame + 16, 4508940, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4780
void dispatch4780(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4508760, frame + 16);
    dispatchslot(frame + 8, 4508800, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4782
void dispatch4782(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4508980, output);
    dispatchslot(frame + 16, 4509020, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4784
void dispatch4784(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4508560, frame + 16);
    dispatchslot(frame + 8, 4508640, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4786
void dispatch4786(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4509120, output);
    dispatchslot(frame + 16, 4509160, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4790
void dispatch4790(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4509340, output);
    dispatchslot(frame + 16, 4509380, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4793
void dispatch4793(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4509200, frame + 16);
    dispatchslot(frame + 8, 4509240, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4795
void dispatch4795(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4509420, output);
    dispatchslot(frame + 16, 4509460, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4799
void dispatch4799(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4509520, output);
    dispatchslot(frame + 16, 4509560, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4802
void dispatch4802(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4509740, output);
    dispatchslot(frame + 16, 4509780, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4805
void dispatch4805(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4509600, frame + 16);
    dispatchslot(frame + 8, 4509640, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4807
void dispatch4807(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4509820, output);
    dispatchslot(frame + 16, 4509860, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4812
void dispatch4812(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4510080, output);
    dispatchslot(frame + 16, 4510120, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4815
void dispatch4815(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4509940, frame + 16);
    dispatchslot(frame + 8, 4509980, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4818
void dispatch4818(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4510320, output);
    dispatchslot(frame + 16, 4510360, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4822
void dispatch4822(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4510180, frame + 16);
    dispatchslot(frame + 8, 4510220, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4824
void dispatch4824(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4510500, output);
    dispatchslot(frame + 16, 4510540, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4828
void dispatch4828(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4510680, output);
    dispatchslot(frame + 16, 4510720, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4832
void dispatch4832(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4510820, output);
    dispatchslot(frame + 16, 4510860, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4835
void dispatch4835(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4510940, output);
    dispatchslot(frame + 16, 4510980, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4837
void dispatch4837(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4511040, output);
    dispatchslot(frame + 16, 4511080, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4841
void dispatch4841(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4511260, output);
    dispatchslot(frame + 16, 4511300, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4845
void dispatch4845(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4511120, frame + 16);
    dispatchslot(frame + 8, 4511160, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4847
void dispatch4847(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4511340, output);
    dispatchslot(frame + 16, 4511380, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4849
void dispatch4849(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4510920, frame + 16);
    dispatchslot(frame + 8, 4511000, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4852
void dispatch4852(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4511480, output);
    dispatchslot(frame + 16, 4511520, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4858
void dispatch4858(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4511640, output);
    dispatchslot(frame + 16, 4511680, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4862
void dispatch4862(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4510160, frame + 16);
    dispatchslot(frame + 8, 4510380, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4863
void dispatch4863(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4509920, frame + 16);
    dispatchslot(frame + 8, 4510140, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4868
void dispatch4868(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4511740, output);
    dispatchslot(frame + 16, 4511780, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4870
void dispatch4870(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4511840, output);
    dispatchslot(frame + 16, 4511880, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4873
void dispatch4873(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4512060, output);
    dispatchslot(frame + 16, 4512100, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4877
void dispatch4877(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4511920, frame + 16);
    dispatchslot(frame + 8, 4511960, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4879
void dispatch4879(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4512140, output);
    dispatchslot(frame + 16, 4512180, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4881
void dispatch4881(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4511720, frame + 16);
    dispatchslot(frame + 8, 4511800, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4883
void dispatch4883(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4512240, output);
    dispatchslot(frame + 16, 4512280, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4885
void dispatch4885(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4512340, output);
    dispatchslot(frame + 16, 4512380, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4889
void dispatch4889(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4512560, output);
    dispatchslot(frame + 16, 4512600, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4892
void dispatch4892(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4512420, frame + 16);
    dispatchslot(frame + 8, 4512460, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4894
void dispatch4894(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4512640, output);
    dispatchslot(frame + 16, 4512680, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4896
void dispatch4896(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4512220, frame + 16);
    dispatchslot(frame + 8, 4512300, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4899
void dispatch4899(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4508540, frame + 16);
    dispatchslot(frame + 8, 4509040, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4900
void dispatch4900(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4508000, frame + 16);
    dispatchslot(frame + 8, 4508520, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4901
void dispatch4901(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4507460, frame + 16);
    dispatchslot(frame + 8, 4507980, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4904
void dispatch4904(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4512800, output);
    dispatchslot(frame + 16, 4512840, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4907
void dispatch4907(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4512940, output);
    dispatchslot(frame + 16, 4512980, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4911
void dispatch4911(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4513060, output);
    dispatchslot(frame + 16, 4513100, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4913
void dispatch4913(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4513160, output);
    dispatchslot(frame + 16, 4513200, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4916
void dispatch4916(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4513380, output);
    dispatchslot(frame + 16, 4513420, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4920
void dispatch4920(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4513240, frame + 16);
    dispatchslot(frame + 8, 4513280, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4922
void dispatch4922(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4513460, output);
    dispatchslot(frame + 16, 4513500, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4924
void dispatch4924(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4513040, frame + 16);
    dispatchslot(frame + 8, 4513120, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4927
void dispatch4927(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4513600, output);
    dispatchslot(frame + 16, 4513640, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4934
void dispatch4934(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4513780, output);
    dispatchslot(frame + 16, 4513820, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4937
void dispatch4937(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4513920, output);
    dispatchslot(frame + 16, 4513960, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4940
void dispatch4940(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4514040, output);
    dispatchslot(frame + 16, 4514080, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4943
void dispatch4943(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4514140, output);
    dispatchslot(frame + 16, 4514180, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4946
void dispatch4946(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4514360, output);
    dispatchslot(frame + 16, 4514400, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4949
void dispatch4949(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4514220, frame + 16);
    dispatchslot(frame + 8, 4514260, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4951
void dispatch4951(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4514440, output);
    dispatchslot(frame + 16, 4514480, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4953
void dispatch4953(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4514020, frame + 16);
    dispatchslot(frame + 8, 4514100, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4956
void dispatch4956(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4514580, output);
    dispatchslot(frame + 16, 4514620, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4961
void dispatch4961(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4503140, frame + 16);
    dispatchslot(frame + 8, 4504460, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4963
void dispatch4963(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4501800, frame + 16);
    dispatchslot(frame + 8, 4503120, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4966
void dispatch4966(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4514820, output);
    dispatchslot(frame + 16, 4514860, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4969
void dispatch4969(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4514680, frame + 16);
    dispatchslot(frame + 8, 4514720, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4971
void dispatch4971(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4515000, output);
    dispatchslot(frame + 16, 4515040, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4975
void dispatch4975(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4515180, output);
    dispatchslot(frame + 16, 4515220, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4978
void dispatch4978(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4515320, output);
    dispatchslot(frame + 16, 4515360, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4981
void dispatch4981(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4515440, output);
    dispatchslot(frame + 16, 4515480, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4984
void dispatch4984(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4515540, output);
    dispatchslot(frame + 16, 4515580, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4987
void dispatch4987(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4515760, output);
    dispatchslot(frame + 16, 4515800, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4990
void dispatch4990(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4515620, frame + 16);
    dispatchslot(frame + 8, 4515660, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4992
void dispatch4992(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4515840, output);
    dispatchslot(frame + 16, 4515880, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 4994
void dispatch4994(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4515420, frame + 16);
    dispatchslot(frame + 8, 4515500, output);
    clientmem::popframe(frame, 32);
}

// 原函式 4997
void dispatch4997(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4515980, output);
    dispatchslot(frame + 16, 4516020, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5002
void dispatch5002(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4516140, output);
    dispatchslot(frame + 16, 4516180, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5007
void dispatch5007(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4514660, frame + 16);
    dispatchslot(frame + 8, 4514880, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5008
void dispatch5008(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4501780, output);
    dispatchslot(frame + 16, 4514640, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5011
void dispatch5011(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4516380, output);
    dispatchslot(frame + 16, 4516420, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5014
void dispatch5014(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4516240, frame + 16);
    dispatchslot(frame + 8, 4516280, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5017
void dispatch5017(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4516620, output);
    dispatchslot(frame + 16, 4516660, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5020
void dispatch5020(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4516480, frame + 16);
    dispatchslot(frame + 8, 4516520, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5022
void dispatch5022(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4516800, output);
    dispatchslot(frame + 16, 4516840, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5027
void dispatch5027(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4516980, output);
    dispatchslot(frame + 16, 4517020, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5030
void dispatch5030(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4517120, output);
    dispatchslot(frame + 16, 4517160, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5033
void dispatch5033(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4517240, output);
    dispatchslot(frame + 16, 4517280, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5035
void dispatch5035(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4517340, output);
    dispatchslot(frame + 16, 4517380, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5039
void dispatch5039(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4517560, output);
    dispatchslot(frame + 16, 4517600, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5042
void dispatch5042(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4517420, frame + 16);
    dispatchslot(frame + 8, 4517460, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5044
void dispatch5044(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4517640, output);
    dispatchslot(frame + 16, 4517680, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5046
void dispatch5046(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4517220, frame + 16);
    dispatchslot(frame + 8, 4517300, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5050
void dispatch5050(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4517780, output);
    dispatchslot(frame + 16, 4517820, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5055
void dispatch5055(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4517940, output);
    dispatchslot(frame + 16, 4517980, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5059
void dispatch5059(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4516460, frame + 16);
    dispatchslot(frame + 8, 4516680, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5060
void dispatch5060(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4516220, frame + 16);
    dispatchslot(frame + 8, 4516440, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5063
void dispatch5063(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4430564, output);
    dispatchslot(frame + 16, 4430604, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5066
void dispatch5066(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4430424, frame + 16);
    dispatchslot(frame + 8, 4430464, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5069
void dispatch5069(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4430744, output);
    dispatchslot(frame + 16, 4430784, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5073
void dispatch5073(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4430924, output);
    dispatchslot(frame + 16, 4430964, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5076
void dispatch5076(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4431064, output);
    dispatchslot(frame + 16, 4431104, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5080
void dispatch5080(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4431184, output);
    dispatchslot(frame + 16, 4431224, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5082
void dispatch5082(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4431284, output);
    dispatchslot(frame + 16, 4431324, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5086
void dispatch5086(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4431504, output);
    dispatchslot(frame + 16, 4431544, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5089
void dispatch5089(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4431364, frame + 16);
    dispatchslot(frame + 8, 4431404, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5092
void dispatch5092(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4431584, output);
    dispatchslot(frame + 16, 4431624, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5094
void dispatch5094(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4431164, frame + 16);
    dispatchslot(frame + 8, 4431244, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5097
void dispatch5097(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4431724, output);
    dispatchslot(frame + 16, 4431764, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5103
void dispatch5103(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4431884, output);
    dispatchslot(frame + 16, 4431924, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5107
void dispatch5107(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4430404, frame + 16);
    dispatchslot(frame + 8, 4430624, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5473
void dispatch5473(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4424276, output);
    dispatchslot(frame + 16, 4424316, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5476
void dispatch5476(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4424496, output);
    dispatchslot(frame + 16, 4424536, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5479
void dispatch5479(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4424356, frame + 16);
    dispatchslot(frame + 8, 4424396, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5481
void dispatch5481(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4424576, output);
    dispatchslot(frame + 16, 4424616, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5484
void dispatch5484(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4424676, output);
    dispatchslot(frame + 16, 4424716, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5487
void dispatch5487(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4424896, output);
    dispatchslot(frame + 16, 4424936, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5490
void dispatch5490(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4424756, frame + 16);
    dispatchslot(frame + 8, 4424796, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5492
void dispatch5492(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4424976, output);
    dispatchslot(frame + 16, 4425016, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5496
void dispatch5496(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4425236, output);
    dispatchslot(frame + 16, 4425276, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5499
void dispatch5499(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4425096, frame + 16);
    dispatchslot(frame + 8, 4425136, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5502
void dispatch5502(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4425476, output);
    dispatchslot(frame + 16, 4425516, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5505
void dispatch5505(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4425336, frame + 16);
    dispatchslot(frame + 8, 4425376, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5507
void dispatch5507(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4425656, output);
    dispatchslot(frame + 16, 4425696, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5511
void dispatch5511(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4425836, output);
    dispatchslot(frame + 16, 4425876, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5514
void dispatch5514(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4425976, output);
    dispatchslot(frame + 16, 4426016, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5517
void dispatch5517(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4426096, output);
    dispatchslot(frame + 16, 4426136, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5519
void dispatch5519(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4426196, output);
    dispatchslot(frame + 16, 4426236, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5525
void dispatch5525(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4426416, output);
    dispatchslot(frame + 16, 4426456, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5528
void dispatch5528(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4426276, frame + 16);
    dispatchslot(frame + 8, 4426316, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5530
void dispatch5530(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4426496, output);
    dispatchslot(frame + 16, 4426536, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5532
void dispatch5532(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4426076, frame + 16);
    dispatchslot(frame + 8, 4426156, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5535
void dispatch5535(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4426636, output);
    dispatchslot(frame + 16, 4426676, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5541
void dispatch5541(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4426796, output);
    dispatchslot(frame + 16, 4426836, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5545
void dispatch5545(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4425316, frame + 16);
    dispatchslot(frame + 8, 4425536, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5546
void dispatch5546(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4425076, frame + 16);
    dispatchslot(frame + 8, 4425296, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5551
void dispatch5551(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4426896, output);
    dispatchslot(frame + 16, 4426936, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5553
void dispatch5553(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4426996, output);
    dispatchslot(frame + 16, 4427036, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5556
void dispatch5556(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4427216, output);
    dispatchslot(frame + 16, 4427256, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5559
void dispatch5559(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4427076, frame + 16);
    dispatchslot(frame + 8, 4427116, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5561
void dispatch5561(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4427296, output);
    dispatchslot(frame + 16, 4427336, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5563
void dispatch5563(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4426876, frame + 16);
    dispatchslot(frame + 8, 4426956, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5565
void dispatch5565(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4427396, output);
    dispatchslot(frame + 16, 4427436, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5567
void dispatch5567(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4427496, output);
    dispatchslot(frame + 16, 4427536, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5571
void dispatch5571(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4427716, output);
    dispatchslot(frame + 16, 4427756, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5574
void dispatch5574(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4427576, frame + 16);
    dispatchslot(frame + 8, 4427616, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5576
void dispatch5576(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4427796, output);
    dispatchslot(frame + 16, 4427836, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5578
void dispatch5578(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4427376, frame + 16);
    dispatchslot(frame + 8, 4427456, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5627
void dispatch5627(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4436320, output);
    dispatchslot(frame + 16, 4436360, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5630
void dispatch5630(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4436180, frame + 16);
    dispatchslot(frame + 8, 4436220, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5632
void dispatch5632(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4436500, output);
    dispatchslot(frame + 16, 4436540, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5636
void dispatch5636(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4436680, output);
    dispatchslot(frame + 16, 4436720, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5639
void dispatch5639(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4436820, output);
    dispatchslot(frame + 16, 4436860, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5642
void dispatch5642(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4436940, output);
    dispatchslot(frame + 16, 4436980, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5644
void dispatch5644(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4437040, output);
    dispatchslot(frame + 16, 4437080, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5647
void dispatch5647(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4437260, output);
    dispatchslot(frame + 16, 4437300, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5650
void dispatch5650(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4437120, frame + 16);
    dispatchslot(frame + 8, 4437160, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5652
void dispatch5652(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4437340, output);
    dispatchslot(frame + 16, 4437380, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5654
void dispatch5654(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4436920, frame + 16);
    dispatchslot(frame + 8, 4437000, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5657
void dispatch5657(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4437480, output);
    dispatchslot(frame + 16, 4437520, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5662
void dispatch5662(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4437640, output);
    dispatchslot(frame + 16, 4437680, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5666
void dispatch5666(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4436160, frame + 16);
    dispatchslot(frame + 8, 4436380, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5669
void dispatch5669(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4437880, output);
    dispatchslot(frame + 16, 4437920, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5672
void dispatch5672(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4437740, frame + 16);
    dispatchslot(frame + 8, 4437780, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5674
void dispatch5674(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4438060, output);
    dispatchslot(frame + 16, 4438100, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5678
void dispatch5678(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4438240, output);
    dispatchslot(frame + 16, 4438280, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5681
void dispatch5681(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4438380, output);
    dispatchslot(frame + 16, 4438420, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5684
void dispatch5684(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4438500, output);
    dispatchslot(frame + 16, 4438540, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5686
void dispatch5686(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4438600, output);
    dispatchslot(frame + 16, 4438640, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5689
void dispatch5689(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4438820, output);
    dispatchslot(frame + 16, 4438860, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5692
void dispatch5692(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4438680, frame + 16);
    dispatchslot(frame + 8, 4438720, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5694
void dispatch5694(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4438900, output);
    dispatchslot(frame + 16, 4438940, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5696
void dispatch5696(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4438480, frame + 16);
    dispatchslot(frame + 8, 4438560, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5699
void dispatch5699(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4439040, output);
    dispatchslot(frame + 16, 4439080, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5705
void dispatch5705(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4439200, output);
    dispatchslot(frame + 16, 4439240, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5709
void dispatch5709(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4437720, frame + 16);
    dispatchslot(frame + 8, 4437940, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5711
void dispatch5711(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4439420, output);
    dispatchslot(frame + 16, 4439460, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5715
void dispatch5715(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4439600, output);
    dispatchslot(frame + 16, 4439640, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5718
void dispatch5718(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4439740, output);
    dispatchslot(frame + 16, 4439780, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5721
void dispatch5721(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4439860, output);
    dispatchslot(frame + 16, 4439900, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5723
void dispatch5723(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4439960, output);
    dispatchslot(frame + 16, 4440000, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5726
void dispatch5726(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4440180, output);
    dispatchslot(frame + 16, 4440220, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5729
void dispatch5729(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4440040, frame + 16);
    dispatchslot(frame + 8, 4440080, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5731
void dispatch5731(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4440260, output);
    dispatchslot(frame + 16, 4440300, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5733
void dispatch5733(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4439840, frame + 16);
    dispatchslot(frame + 8, 4439920, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5736
void dispatch5736(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4440400, output);
    dispatchslot(frame + 16, 4440440, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5741
void dispatch5741(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4440560, output);
    dispatchslot(frame + 16, 4440600, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5746
void dispatch5746(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4440760, output);
    dispatchslot(frame + 16, 4440800, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5750
void dispatch5750(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4440940, output);
    dispatchslot(frame + 16, 4440980, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5753
void dispatch5753(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4441080, output);
    dispatchslot(frame + 16, 4441120, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5756
void dispatch5756(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4441200, output);
    dispatchslot(frame + 16, 4441240, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5758
void dispatch5758(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4441300, output);
    dispatchslot(frame + 16, 4441340, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5761
void dispatch5761(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4441520, output);
    dispatchslot(frame + 16, 4441560, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5764
void dispatch5764(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4441380, frame + 16);
    dispatchslot(frame + 8, 4441420, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5766
void dispatch5766(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4441600, output);
    dispatchslot(frame + 16, 4441640, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5768
void dispatch5768(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4441180, frame + 16);
    dispatchslot(frame + 8, 4441260, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5771
void dispatch5771(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4441740, output);
    dispatchslot(frame + 16, 4441780, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5776
void dispatch5776(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4441900, output);
    dispatchslot(frame + 16, 4441940, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5781
void dispatch5781(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4442100, output);
    dispatchslot(frame + 16, 4442140, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5784
void dispatch5784(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4442240, output);
    dispatchslot(frame + 16, 4442280, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5787
void dispatch5787(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4442360, output);
    dispatchslot(frame + 16, 4442400, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5789
void dispatch5789(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4442460, output);
    dispatchslot(frame + 16, 4442500, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5793
void dispatch5793(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4442680, output);
    dispatchslot(frame + 16, 4442720, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5796
void dispatch5796(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4442540, frame + 16);
    dispatchslot(frame + 8, 4442580, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5798
void dispatch5798(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4442760, output);
    dispatchslot(frame + 16, 4442800, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5800
void dispatch5800(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4442340, frame + 16);
    dispatchslot(frame + 8, 4442420, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5804
void dispatch5804(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4442900, output);
    dispatchslot(frame + 16, 4442940, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5809
void dispatch5809(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4443100, output);
    dispatchslot(frame + 16, 4443140, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5812
void dispatch5812(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4443240, output);
    dispatchslot(frame + 16, 4443280, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5815
void dispatch5815(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4443360, output);
    dispatchslot(frame + 16, 4443400, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5817
void dispatch5817(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4443460, output);
    dispatchslot(frame + 16, 4443500, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5820
void dispatch5820(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4443680, output);
    dispatchslot(frame + 16, 4443720, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5823
void dispatch5823(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4443540, frame + 16);
    dispatchslot(frame + 8, 4443580, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5826
void dispatch5826(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4443760, output);
    dispatchslot(frame + 16, 4443800, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5828
void dispatch5828(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4443340, frame + 16);
    dispatchslot(frame + 8, 4443420, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5831
void dispatch5831(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4443900, output);
    dispatchslot(frame + 16, 4443940, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5835
void dispatch5835(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4444060, output);
    dispatchslot(frame + 16, 4444100, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5838
void dispatch5838(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4444200, output);
    dispatchslot(frame + 16, 4444240, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5841
void dispatch5841(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4444320, output);
    dispatchslot(frame + 16, 4444360, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5843
void dispatch5843(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4444420, output);
    dispatchslot(frame + 16, 4444460, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5847
void dispatch5847(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4444640, output);
    dispatchslot(frame + 16, 4444680, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5850
void dispatch5850(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4444500, frame + 16);
    dispatchslot(frame + 8, 4444540, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5852
void dispatch5852(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4444720, output);
    dispatchslot(frame + 16, 4444760, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5854
void dispatch5854(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4444300, frame + 16);
    dispatchslot(frame + 8, 4444380, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5857
void dispatch5857(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4444860, output);
    dispatchslot(frame + 16, 4444900, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5861
void dispatch5861(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4445020, output);
    dispatchslot(frame + 16, 4445060, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5863
void dispatch5863(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4445120, output);
    dispatchslot(frame + 16, 4445160, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5866
void dispatch5866(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4445340, output);
    dispatchslot(frame + 16, 4445380, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5869
void dispatch5869(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4445200, frame + 16);
    dispatchslot(frame + 8, 4445240, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5871
void dispatch5871(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4445420, output);
    dispatchslot(frame + 16, 4445460, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5873
void dispatch5873(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4445000, frame + 16);
    dispatchslot(frame + 8, 4445080, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5877
void dispatch5877(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4445560, output);
    dispatchslot(frame + 16, 4445600, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5879
void dispatch5879(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4445660, output);
    dispatchslot(frame + 16, 4445700, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5882
void dispatch5882(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4445880, output);
    dispatchslot(frame + 16, 4445920, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5885
void dispatch5885(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4445740, frame + 16);
    dispatchslot(frame + 8, 4445780, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5888
void dispatch5888(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4445960, output);
    dispatchslot(frame + 16, 4446000, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5890
void dispatch5890(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4445540, frame + 16);
    dispatchslot(frame + 8, 4445620, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5893
void dispatch5893(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4446080, output);
    dispatchslot(frame + 16, 4446120, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5895
void dispatch5895(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4446180, output);
    dispatchslot(frame + 16, 4446220, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5898
void dispatch5898(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4446400, output);
    dispatchslot(frame + 16, 4446440, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5901
void dispatch5901(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4446260, frame + 16);
    dispatchslot(frame + 8, 4446300, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5903
void dispatch5903(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4446480, output);
    dispatchslot(frame + 16, 4446520, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5905
void dispatch5905(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4446060, frame + 16);
    dispatchslot(frame + 8, 4446140, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5907
void dispatch5907(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4446620, output);
    dispatchslot(frame + 16, 4446660, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5911
void dispatch5911(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4446840, output);
    dispatchslot(frame + 16, 4446880, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5914
void dispatch5914(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4446700, frame + 16);
    dispatchslot(frame + 8, 4446740, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5916
void dispatch5916(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4446920, output);
    dispatchslot(frame + 16, 4446960, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5919
void dispatch5919(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4447020, output);
    dispatchslot(frame + 16, 4447060, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5922
void dispatch5922(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4447240, output);
    dispatchslot(frame + 16, 4447280, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5925
void dispatch5925(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4447100, frame + 16);
    dispatchslot(frame + 8, 4447140, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5927
void dispatch5927(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4447320, output);
    dispatchslot(frame + 16, 4447360, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5931
void dispatch5931(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4447580, output);
    dispatchslot(frame + 16, 4447620, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5934
void dispatch5934(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4447440, frame + 16);
    dispatchslot(frame + 8, 4447480, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5937
void dispatch5937(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4447820, output);
    dispatchslot(frame + 16, 4447860, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5940
void dispatch5940(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4447680, frame + 16);
    dispatchslot(frame + 8, 4447720, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5942
void dispatch5942(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4448000, output);
    dispatchslot(frame + 16, 4448040, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5946
void dispatch5946(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4448180, output);
    dispatchslot(frame + 16, 4448220, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5949
void dispatch5949(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4448320, output);
    dispatchslot(frame + 16, 4448360, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5952
void dispatch5952(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4448440, output);
    dispatchslot(frame + 16, 4448480, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5954
void dispatch5954(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4448540, output);
    dispatchslot(frame + 16, 4448580, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5963
void dispatch5963(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4448840, output);
    dispatchslot(frame + 16, 4448880, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5968
void dispatch5968(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4448980, output);
    dispatchslot(frame + 16, 4449020, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5973
void dispatch5973(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4449140, output);
    dispatchslot(frame + 16, 4449180, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5982
void dispatch5982(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4449240, output);
    dispatchslot(frame + 16, 4449280, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5984
void dispatch5984(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4449340, output);
    dispatchslot(frame + 16, 4449380, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5987
void dispatch5987(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4449560, output);
    dispatchslot(frame + 16, 4449600, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5990
void dispatch5990(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4449420, frame + 16);
    dispatchslot(frame + 8, 4449460, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5992
void dispatch5992(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4449640, output);
    dispatchslot(frame + 16, 4449680, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5994
void dispatch5994(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4449220, frame + 16);
    dispatchslot(frame + 8, 4449300, output);
    clientmem::popframe(frame, 32);
}

// 原函式 5996
void dispatch5996(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4449740, output);
    dispatchslot(frame + 16, 4449780, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 5998
void dispatch5998(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4449840, output);
    dispatchslot(frame + 16, 4449880, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6001
void dispatch6001(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4450060, output);
    dispatchslot(frame + 16, 4450100, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6004
void dispatch6004(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4449920, frame + 16);
    dispatchslot(frame + 8, 4449960, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6006
void dispatch6006(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4450140, output);
    dispatchslot(frame + 16, 4450180, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6008
void dispatch6008(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4449720, frame + 16);
    dispatchslot(frame + 8, 4449800, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6015
void dispatch6015(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4450300, output);
    dispatchslot(frame + 16, 4450340, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6018
void dispatch6018(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4450440, output);
    dispatchslot(frame + 16, 4450480, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6022
void dispatch6022(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4450560, output);
    dispatchslot(frame + 16, 4450600, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6024
void dispatch6024(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4450660, output);
    dispatchslot(frame + 16, 4450700, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6027
void dispatch6027(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4450880, output);
    dispatchslot(frame + 16, 4450920, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6030
void dispatch6030(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4450740, frame + 16);
    dispatchslot(frame + 8, 4450780, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6032
void dispatch6032(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4450960, output);
    dispatchslot(frame + 16, 4451000, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6034
void dispatch6034(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4450540, frame + 16);
    dispatchslot(frame + 8, 4450620, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6037
void dispatch6037(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4451100, output);
    dispatchslot(frame + 16, 4451140, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6044
void dispatch6044(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4451280, output);
    dispatchslot(frame + 16, 4451320, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6047
void dispatch6047(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4451420, output);
    dispatchslot(frame + 16, 4451460, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6050
void dispatch6050(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4451540, output);
    dispatchslot(frame + 16, 4451580, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6052
void dispatch6052(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4451640, output);
    dispatchslot(frame + 16, 4451680, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6055
void dispatch6055(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4451860, output);
    dispatchslot(frame + 16, 4451900, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6058
void dispatch6058(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4451720, frame + 16);
    dispatchslot(frame + 8, 4451760, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6060
void dispatch6060(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4451940, output);
    dispatchslot(frame + 16, 4451980, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6062
void dispatch6062(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4451520, frame + 16);
    dispatchslot(frame + 8, 4451600, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6065
void dispatch6065(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4452080, output);
    dispatchslot(frame + 16, 4452120, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6075
void dispatch6075(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4452320, output);
    dispatchslot(frame + 16, 4452360, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6078
void dispatch6078(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4452180, frame + 16);
    dispatchslot(frame + 8, 4452220, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6080
void dispatch6080(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4452500, output);
    dispatchslot(frame + 16, 4452540, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6084
void dispatch6084(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4452680, output);
    dispatchslot(frame + 16, 4452720, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6087
void dispatch6087(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4452820, output);
    dispatchslot(frame + 16, 4452860, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6090
void dispatch6090(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4452940, output);
    dispatchslot(frame + 16, 4452980, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6092
void dispatch6092(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4453040, output);
    dispatchslot(frame + 16, 4453080, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6095
void dispatch6095(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4453260, output);
    dispatchslot(frame + 16, 4453300, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6098
void dispatch6098(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4453120, frame + 16);
    dispatchslot(frame + 8, 4453160, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6100
void dispatch6100(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4453340, output);
    dispatchslot(frame + 16, 4453380, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6102
void dispatch6102(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4452920, frame + 16);
    dispatchslot(frame + 8, 4453000, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6105
void dispatch6105(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4453480, output);
    dispatchslot(frame + 16, 4453520, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6110
void dispatch6110(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4453640, output);
    dispatchslot(frame + 16, 4453680, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6114
void dispatch6114(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4452160, frame + 16);
    dispatchslot(frame + 8, 4452380, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6119
void dispatch6119(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4453920, output);
    dispatchslot(frame + 16, 4453960, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6122
void dispatch6122(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4453780, frame + 16);
    dispatchslot(frame + 8, 4453820, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6124
void dispatch6124(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4454100, output);
    dispatchslot(frame + 16, 4454140, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6128
void dispatch6128(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4454280, output);
    dispatchslot(frame + 16, 4454320, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6131
void dispatch6131(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4454420, output);
    dispatchslot(frame + 16, 4454460, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6134
void dispatch6134(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4454540, output);
    dispatchslot(frame + 16, 4454580, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6136
void dispatch6136(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4454640, output);
    dispatchslot(frame + 16, 4454680, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6139
void dispatch6139(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4454860, output);
    dispatchslot(frame + 16, 4454900, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6142
void dispatch6142(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4454720, frame + 16);
    dispatchslot(frame + 8, 4454760, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6144
void dispatch6144(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4454940, output);
    dispatchslot(frame + 16, 4454980, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6146
void dispatch6146(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4454520, frame + 16);
    dispatchslot(frame + 8, 4454600, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6149
void dispatch6149(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4455080, output);
    dispatchslot(frame + 16, 4455120, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6154
void dispatch6154(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4455240, output);
    dispatchslot(frame + 16, 4455280, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6158
void dispatch6158(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4453760, frame + 16);
    dispatchslot(frame + 8, 4453980, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6161
void dispatch6161(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4455480, output);
    dispatchslot(frame + 16, 4455520, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6164
void dispatch6164(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4455340, frame + 16);
    dispatchslot(frame + 8, 4455380, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6166
void dispatch6166(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4455660, output);
    dispatchslot(frame + 16, 4455700, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6170
void dispatch6170(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4455840, output);
    dispatchslot(frame + 16, 4455880, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6173
void dispatch6173(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4455980, output);
    dispatchslot(frame + 16, 4456020, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6176
void dispatch6176(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4456100, output);
    dispatchslot(frame + 16, 4456140, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6178
void dispatch6178(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4456200, output);
    dispatchslot(frame + 16, 4456240, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6181
void dispatch6181(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4456420, output);
    dispatchslot(frame + 16, 4456460, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6184
void dispatch6184(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4456280, frame + 16);
    dispatchslot(frame + 8, 4456320, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6186
void dispatch6186(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4456500, output);
    dispatchslot(frame + 16, 4456540, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6188
void dispatch6188(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4456080, frame + 16);
    dispatchslot(frame + 8, 4456160, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6191
void dispatch6191(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4456640, output);
    dispatchslot(frame + 16, 4456680, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6196
void dispatch6196(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4456800, output);
    dispatchslot(frame + 16, 4456840, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6200
void dispatch6200(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4455320, frame + 16);
    dispatchslot(frame + 8, 4455540, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6202
void dispatch6202(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4457020, output);
    dispatchslot(frame + 16, 4457060, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6206
void dispatch6206(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4457200, output);
    dispatchslot(frame + 16, 4457240, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6209
void dispatch6209(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4457340, output);
    dispatchslot(frame + 16, 4457380, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6212
void dispatch6212(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4457460, output);
    dispatchslot(frame + 16, 4457500, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6214
void dispatch6214(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4457560, output);
    dispatchslot(frame + 16, 4457600, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6217
void dispatch6217(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4457780, output);
    dispatchslot(frame + 16, 4457820, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6220
void dispatch6220(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4457640, frame + 16);
    dispatchslot(frame + 8, 4457680, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6222
void dispatch6222(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4457860, output);
    dispatchslot(frame + 16, 4457900, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6224
void dispatch6224(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4457440, frame + 16);
    dispatchslot(frame + 8, 4457520, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6227
void dispatch6227(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4458000, output);
    dispatchslot(frame + 16, 4458040, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6233
void dispatch6233(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4458160, output);
    dispatchslot(frame + 16, 4458200, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6238
void dispatch6238(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4458360, output);
    dispatchslot(frame + 16, 4458400, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6242
void dispatch6242(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4458540, output);
    dispatchslot(frame + 16, 4458580, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6246
void dispatch6246(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4458680, output);
    dispatchslot(frame + 16, 4458720, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6249
void dispatch6249(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4458800, output);
    dispatchslot(frame + 16, 4458840, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6251
void dispatch6251(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4458900, output);
    dispatchslot(frame + 16, 4458940, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6255
void dispatch6255(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4459120, output);
    dispatchslot(frame + 16, 4459160, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6258
void dispatch6258(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4458980, frame + 16);
    dispatchslot(frame + 8, 4459020, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6260
void dispatch6260(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4459200, output);
    dispatchslot(frame + 16, 4459240, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6262
void dispatch6262(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4458780, frame + 16);
    dispatchslot(frame + 8, 4458860, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6266
void dispatch6266(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4459340, output);
    dispatchslot(frame + 16, 4459380, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6271
void dispatch6271(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4459500, output);
    dispatchslot(frame + 16, 4459540, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6277
void dispatch6277(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4459700, output);
    dispatchslot(frame + 16, 4459740, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6280
void dispatch6280(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4459840, output);
    dispatchslot(frame + 16, 4459880, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6283
void dispatch6283(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4459960, output);
    dispatchslot(frame + 16, 4460000, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6285
void dispatch6285(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4460060, output);
    dispatchslot(frame + 16, 4460100, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6289
void dispatch6289(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4460280, output);
    dispatchslot(frame + 16, 4460320, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6292
void dispatch6292(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4460140, frame + 16);
    dispatchslot(frame + 8, 4460180, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6294
void dispatch6294(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4460360, output);
    dispatchslot(frame + 16, 4460400, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6296
void dispatch6296(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4459940, frame + 16);
    dispatchslot(frame + 8, 4460020, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6299
void dispatch6299(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4460500, output);
    dispatchslot(frame + 16, 4460540, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6304
void dispatch6304(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4460700, output);
    dispatchslot(frame + 16, 4460740, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6307
void dispatch6307(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4460840, output);
    dispatchslot(frame + 16, 4460880, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6310
void dispatch6310(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4460960, output);
    dispatchslot(frame + 16, 4461000, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6312
void dispatch6312(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4461060, output);
    dispatchslot(frame + 16, 4461100, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6315
void dispatch6315(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4461280, output);
    dispatchslot(frame + 16, 4461320, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6319
void dispatch6319(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4461140, frame + 16);
    dispatchslot(frame + 8, 4461180, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6321
void dispatch6321(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4461360, output);
    dispatchslot(frame + 16, 4461400, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6323
void dispatch6323(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4460940, frame + 16);
    dispatchslot(frame + 8, 4461020, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6326
void dispatch6326(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4461500, output);
    dispatchslot(frame + 16, 4461540, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6330
void dispatch6330(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4461660, output);
    dispatchslot(frame + 16, 4461700, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6333
void dispatch6333(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4461800, output);
    dispatchslot(frame + 16, 4461840, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6336
void dispatch6336(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4461920, output);
    dispatchslot(frame + 16, 4461960, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6338
void dispatch6338(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4462020, output);
    dispatchslot(frame + 16, 4462060, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6342
void dispatch6342(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4462240, output);
    dispatchslot(frame + 16, 4462280, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6345
void dispatch6345(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4462100, frame + 16);
    dispatchslot(frame + 8, 4462140, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6347
void dispatch6347(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4462320, output);
    dispatchslot(frame + 16, 4462360, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6349
void dispatch6349(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4461900, frame + 16);
    dispatchslot(frame + 8, 4461980, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6352
void dispatch6352(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4462460, output);
    dispatchslot(frame + 16, 4462500, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6356
void dispatch6356(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4462620, output);
    dispatchslot(frame + 16, 4462660, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6358
void dispatch6358(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4462720, output);
    dispatchslot(frame + 16, 4462760, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6362
void dispatch6362(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4462940, output);
    dispatchslot(frame + 16, 4462980, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6365
void dispatch6365(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4462800, frame + 16);
    dispatchslot(frame + 8, 4462840, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6367
void dispatch6367(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4463020, output);
    dispatchslot(frame + 16, 4463060, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6369
void dispatch6369(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4462600, frame + 16);
    dispatchslot(frame + 8, 4462680, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6372
void dispatch6372(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4463160, output);
    dispatchslot(frame + 16, 4463200, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6374
void dispatch6374(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4463260, output);
    dispatchslot(frame + 16, 4463300, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6377
void dispatch6377(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4463480, output);
    dispatchslot(frame + 16, 4463520, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6380
void dispatch6380(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4463340, frame + 16);
    dispatchslot(frame + 8, 4463380, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6383
void dispatch6383(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4463560, output);
    dispatchslot(frame + 16, 4463600, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6385
void dispatch6385(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4463140, frame + 16);
    dispatchslot(frame + 8, 4463220, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6388
void dispatch6388(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4463680, output);
    dispatchslot(frame + 16, 4463720, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6390
void dispatch6390(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4463780, output);
    dispatchslot(frame + 16, 4463820, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6393
void dispatch6393(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4464000, output);
    dispatchslot(frame + 16, 4464040, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6396
void dispatch6396(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4463860, frame + 16);
    dispatchslot(frame + 8, 4463900, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6398
void dispatch6398(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4464080, output);
    dispatchslot(frame + 16, 4464120, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6400
void dispatch6400(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4463660, frame + 16);
    dispatchslot(frame + 8, 4463740, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6402
void dispatch6402(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4464220, output);
    dispatchslot(frame + 16, 4464260, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6405
void dispatch6405(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4464440, output);
    dispatchslot(frame + 16, 4464480, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6408
void dispatch6408(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4464300, frame + 16);
    dispatchslot(frame + 8, 4464340, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6410
void dispatch6410(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4464520, output);
    dispatchslot(frame + 16, 4464560, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6413
void dispatch6413(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4464620, output);
    dispatchslot(frame + 16, 4464660, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6416
void dispatch6416(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4464840, output);
    dispatchslot(frame + 16, 4464880, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6419
void dispatch6419(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4464700, frame + 16);
    dispatchslot(frame + 8, 4464740, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6421
void dispatch6421(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4464920, output);
    dispatchslot(frame + 16, 4464960, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6426
void dispatch6426(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4465180, output);
    dispatchslot(frame + 16, 4465220, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6429
void dispatch6429(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4465040, frame + 16);
    dispatchslot(frame + 8, 4465080, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6432
void dispatch6432(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4465420, output);
    dispatchslot(frame + 16, 4465460, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6435
void dispatch6435(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4465280, frame + 16);
    dispatchslot(frame + 8, 4465320, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6437
void dispatch6437(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4465600, output);
    dispatchslot(frame + 16, 4465640, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6441
void dispatch6441(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4465780, output);
    dispatchslot(frame + 16, 4465820, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6444
void dispatch6444(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4465920, output);
    dispatchslot(frame + 16, 4465960, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6447
void dispatch6447(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4466040, output);
    dispatchslot(frame + 16, 4466080, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6449
void dispatch6449(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4466140, output);
    dispatchslot(frame + 16, 4466180, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6453
void dispatch6453(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4466360, output);
    dispatchslot(frame + 16, 4466400, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6456
void dispatch6456(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4466220, frame + 16);
    dispatchslot(frame + 8, 4466260, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6458
void dispatch6458(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4466440, output);
    dispatchslot(frame + 16, 4466480, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6460
void dispatch6460(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4466020, frame + 16);
    dispatchslot(frame + 8, 4466100, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6463
void dispatch6463(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4466580, output);
    dispatchslot(frame + 16, 4466620, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6468
void dispatch6468(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4466740, output);
    dispatchslot(frame + 16, 4466780, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6472
void dispatch6472(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4465260, frame + 16);
    dispatchslot(frame + 8, 4465480, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6473
void dispatch6473(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4465020, frame + 16);
    dispatchslot(frame + 8, 4465240, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6477
void dispatch6477(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4466840, output);
    dispatchslot(frame + 16, 4466880, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6479
void dispatch6479(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4466940, output);
    dispatchslot(frame + 16, 4466980, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6482
void dispatch6482(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4467160, output);
    dispatchslot(frame + 16, 4467200, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6486
void dispatch6486(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4467020, frame + 16);
    dispatchslot(frame + 8, 4467060, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6488
void dispatch6488(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4467240, output);
    dispatchslot(frame + 16, 4467280, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6490
void dispatch6490(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4466820, frame + 16);
    dispatchslot(frame + 8, 4466900, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6492
void dispatch6492(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4467340, output);
    dispatchslot(frame + 16, 4467380, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6494
void dispatch6494(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4467440, output);
    dispatchslot(frame + 16, 4467480, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6497
void dispatch6497(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4467660, output);
    dispatchslot(frame + 16, 4467700, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6500
void dispatch6500(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4467520, frame + 16);
    dispatchslot(frame + 8, 4467560, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6502
void dispatch6502(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4467740, output);
    dispatchslot(frame + 16, 4467780, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6505
void dispatch6505(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4467320, frame + 16);
    dispatchslot(frame + 8, 4467400, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6507
void dispatch6507(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4463640, frame + 16);
    dispatchslot(frame + 8, 4464140, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6508
void dispatch6508(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4463100, frame + 16);
    dispatchslot(frame + 8, 4463620, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6509
void dispatch6509(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4462560, frame + 16);
    dispatchslot(frame + 8, 4463080, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6512
void dispatch6512(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4467900, output);
    dispatchslot(frame + 16, 4467940, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6515
void dispatch6515(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4468040, output);
    dispatchslot(frame + 16, 4468080, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6518
void dispatch6518(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4468160, output);
    dispatchslot(frame + 16, 4468200, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6520
void dispatch6520(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4468260, output);
    dispatchslot(frame + 16, 4468300, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6523
void dispatch6523(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4468480, output);
    dispatchslot(frame + 16, 4468520, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6526
void dispatch6526(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4468340, frame + 16);
    dispatchslot(frame + 8, 4468380, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6528
void dispatch6528(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4468560, output);
    dispatchslot(frame + 16, 4468600, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6530
void dispatch6530(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4468140, frame + 16);
    dispatchslot(frame + 8, 4468220, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6533
void dispatch6533(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4468700, output);
    dispatchslot(frame + 16, 4468740, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6540
void dispatch6540(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4468880, output);
    dispatchslot(frame + 16, 4468920, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6543
void dispatch6543(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4469020, output);
    dispatchslot(frame + 16, 4469060, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6546
void dispatch6546(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4469140, output);
    dispatchslot(frame + 16, 4469180, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6548
void dispatch6548(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4469240, output);
    dispatchslot(frame + 16, 4469280, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6551
void dispatch6551(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4469460, output);
    dispatchslot(frame + 16, 4469500, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6554
void dispatch6554(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4469320, frame + 16);
    dispatchslot(frame + 8, 4469360, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6557
void dispatch6557(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4469540, output);
    dispatchslot(frame + 16, 4469580, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6559
void dispatch6559(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4469120, frame + 16);
    dispatchslot(frame + 8, 4469200, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6562
void dispatch6562(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4469680, output);
    dispatchslot(frame + 16, 4469720, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6567
void dispatch6567(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4458240, frame + 16);
    dispatchslot(frame + 8, 4459560, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6568
void dispatch6568(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4456900, frame + 16);
    dispatchslot(frame + 8, 4458220, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6571
void dispatch6571(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4469920, output);
    dispatchslot(frame + 16, 4469960, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6574
void dispatch6574(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4469780, frame + 16);
    dispatchslot(frame + 8, 4469820, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6576
void dispatch6576(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4470100, output);
    dispatchslot(frame + 16, 4470140, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6580
void dispatch6580(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4470280, output);
    dispatchslot(frame + 16, 4470320, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6583
void dispatch6583(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4470420, output);
    dispatchslot(frame + 16, 4470460, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6586
void dispatch6586(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4470540, output);
    dispatchslot(frame + 16, 4470580, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6588
void dispatch6588(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4470640, output);
    dispatchslot(frame + 16, 4470680, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6591
void dispatch6591(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4470860, output);
    dispatchslot(frame + 16, 4470900, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6594
void dispatch6594(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4470720, frame + 16);
    dispatchslot(frame + 8, 4470760, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6596
void dispatch6596(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4470940, output);
    dispatchslot(frame + 16, 4470980, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6598
void dispatch6598(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4470520, frame + 16);
    dispatchslot(frame + 8, 4470600, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6601
void dispatch6601(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4471080, output);
    dispatchslot(frame + 16, 4471120, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6606
void dispatch6606(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4471240, output);
    dispatchslot(frame + 16, 4471280, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6610
void dispatch6610(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4469760, frame + 16);
    dispatchslot(frame + 8, 4469980, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6611
void dispatch6611(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4456880, output);
    dispatchslot(frame + 16, 4469740, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6615
void dispatch6615(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4471440, output);
    dispatchslot(frame + 16, 4471480, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6619
void dispatch6619(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4471620, output);
    dispatchslot(frame + 16, 4471660, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6622
void dispatch6622(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4471760, output);
    dispatchslot(frame + 16, 4471800, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6625
void dispatch6625(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4471880, output);
    dispatchslot(frame + 16, 4471920, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6627
void dispatch6627(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4471980, output);
    dispatchslot(frame + 16, 4472020, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6630
void dispatch6630(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4472200, output);
    dispatchslot(frame + 16, 4472240, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6633
void dispatch6633(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4472060, frame + 16);
    dispatchslot(frame + 8, 4472100, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6635
void dispatch6635(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4472280, output);
    dispatchslot(frame + 16, 4472320, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6637
void dispatch6637(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4471860, frame + 16);
    dispatchslot(frame + 8, 4471940, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6640
void dispatch6640(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4472420, output);
    dispatchslot(frame + 16, 4472460, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6645
void dispatch6645(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4472580, output);
    dispatchslot(frame + 16, 4472620, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6650
void dispatch6650(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4472780, output);
    dispatchslot(frame + 16, 4472820, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6654
void dispatch6654(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4472960, output);
    dispatchslot(frame + 16, 4473000, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6657
void dispatch6657(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4473100, output);
    dispatchslot(frame + 16, 4473140, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6660
void dispatch6660(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4473220, output);
    dispatchslot(frame + 16, 4473260, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6662
void dispatch6662(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4473320, output);
    dispatchslot(frame + 16, 4473360, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6665
void dispatch6665(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4473540, output);
    dispatchslot(frame + 16, 4473580, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6669
void dispatch6669(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4473400, frame + 16);
    dispatchslot(frame + 8, 4473440, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6671
void dispatch6671(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4473620, output);
    dispatchslot(frame + 16, 4473660, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6673
void dispatch6673(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4473200, frame + 16);
    dispatchslot(frame + 8, 4473280, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6676
void dispatch6676(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4473760, output);
    dispatchslot(frame + 16, 4473800, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6681
void dispatch6681(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4473920, output);
    dispatchslot(frame + 16, 4473960, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6686
void dispatch6686(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4474120, output);
    dispatchslot(frame + 16, 4474160, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6690
void dispatch6690(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4474260, output);
    dispatchslot(frame + 16, 4474300, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6693
void dispatch6693(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4474380, output);
    dispatchslot(frame + 16, 4474420, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6695
void dispatch6695(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4474480, output);
    dispatchslot(frame + 16, 4474520, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6698
void dispatch6698(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4474700, output);
    dispatchslot(frame + 16, 4474740, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6701
void dispatch6701(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4474560, frame + 16);
    dispatchslot(frame + 8, 4474600, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6703
void dispatch6703(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4474780, output);
    dispatchslot(frame + 16, 4474820, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6705
void dispatch6705(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4474360, frame + 16);
    dispatchslot(frame + 8, 4474440, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6708
void dispatch6708(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4474920, output);
    dispatchslot(frame + 16, 4474960, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6713
void dispatch6713(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4475120, output);
    dispatchslot(frame + 16, 4475160, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6716
void dispatch6716(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4475260, output);
    dispatchslot(frame + 16, 4475300, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6719
void dispatch6719(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4475380, output);
    dispatchslot(frame + 16, 4475420, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6721
void dispatch6721(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4475480, output);
    dispatchslot(frame + 16, 4475520, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6724
void dispatch6724(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4475700, output);
    dispatchslot(frame + 16, 4475740, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6727
void dispatch6727(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4475560, frame + 16);
    dispatchslot(frame + 8, 4475600, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6729
void dispatch6729(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4475780, output);
    dispatchslot(frame + 16, 4475820, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6731
void dispatch6731(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4475360, frame + 16);
    dispatchslot(frame + 8, 4475440, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6734
void dispatch6734(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4475920, output);
    dispatchslot(frame + 16, 4475960, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6738
void dispatch6738(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4476080, output);
    dispatchslot(frame + 16, 4476120, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6742
void dispatch6742(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4476220, output);
    dispatchslot(frame + 16, 4476260, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6745
void dispatch6745(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4476340, output);
    dispatchslot(frame + 16, 4476380, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6747
void dispatch6747(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4476440, output);
    dispatchslot(frame + 16, 4476480, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6750
void dispatch6750(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4476660, output);
    dispatchslot(frame + 16, 4476700, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6753
void dispatch6753(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4476520, frame + 16);
    dispatchslot(frame + 8, 4476560, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6755
void dispatch6755(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4476740, output);
    dispatchslot(frame + 16, 4476780, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6757
void dispatch6757(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4476320, frame + 16);
    dispatchslot(frame + 8, 4476400, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6760
void dispatch6760(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4476880, output);
    dispatchslot(frame + 16, 4476920, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6764
void dispatch6764(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4477040, output);
    dispatchslot(frame + 16, 4477080, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6766
void dispatch6766(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4477140, output);
    dispatchslot(frame + 16, 4477180, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6769
void dispatch6769(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4477360, output);
    dispatchslot(frame + 16, 4477400, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6773
void dispatch6773(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4477220, frame + 16);
    dispatchslot(frame + 8, 4477260, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6775
void dispatch6775(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4477440, output);
    dispatchslot(frame + 16, 4477480, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6777
void dispatch6777(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4477020, frame + 16);
    dispatchslot(frame + 8, 4477100, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6780
void dispatch6780(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4477580, output);
    dispatchslot(frame + 16, 4477620, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6782
void dispatch6782(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4477680, output);
    dispatchslot(frame + 16, 4477720, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6785
void dispatch6785(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4477900, output);
    dispatchslot(frame + 16, 4477940, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6788
void dispatch6788(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4477760, frame + 16);
    dispatchslot(frame + 8, 4477800, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6790
void dispatch6790(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4477980, output);
    dispatchslot(frame + 16, 4478020, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6792
void dispatch6792(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4477560, frame + 16);
    dispatchslot(frame + 8, 4477640, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6795
void dispatch6795(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4478100, output);
    dispatchslot(frame + 16, 4478140, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6797
void dispatch6797(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4478200, output);
    dispatchslot(frame + 16, 4478240, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6800
void dispatch6800(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4478420, output);
    dispatchslot(frame + 16, 4478460, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6803
void dispatch6803(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4478280, frame + 16);
    dispatchslot(frame + 8, 4478320, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6805
void dispatch6805(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4478500, output);
    dispatchslot(frame + 16, 4478540, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6807
void dispatch6807(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4478080, frame + 16);
    dispatchslot(frame + 8, 4478160, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6809
void dispatch6809(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4478640, output);
    dispatchslot(frame + 16, 4478680, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6812
void dispatch6812(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4478860, output);
    dispatchslot(frame + 16, 4478900, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6815
void dispatch6815(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4478720, frame + 16);
    dispatchslot(frame + 8, 4478760, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6817
void dispatch6817(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4478940, output);
    dispatchslot(frame + 16, 4478980, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6820
void dispatch6820(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4479040, output);
    dispatchslot(frame + 16, 4479080, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6823
void dispatch6823(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4479260, output);
    dispatchslot(frame + 16, 4479300, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6826
void dispatch6826(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4479120, frame + 16);
    dispatchslot(frame + 8, 4479160, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6828
void dispatch6828(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4479340, output);
    dispatchslot(frame + 16, 4479380, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6832
void dispatch6832(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4479600, output);
    dispatchslot(frame + 16, 4479640, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6835
void dispatch6835(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4479460, frame + 16);
    dispatchslot(frame + 8, 4479500, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6838
void dispatch6838(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4479840, output);
    dispatchslot(frame + 16, 4479880, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6841
void dispatch6841(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4479700, frame + 16);
    dispatchslot(frame + 8, 4479740, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6843
void dispatch6843(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4480020, output);
    dispatchslot(frame + 16, 4480060, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6847
void dispatch6847(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4480200, output);
    dispatchslot(frame + 16, 4480240, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6850
void dispatch6850(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4480340, output);
    dispatchslot(frame + 16, 4480380, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6853
void dispatch6853(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4480460, output);
    dispatchslot(frame + 16, 4480500, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6855
void dispatch6855(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4480560, output);
    dispatchslot(frame + 16, 4480600, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6858
void dispatch6858(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4480780, output);
    dispatchslot(frame + 16, 4480820, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6861
void dispatch6861(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4480640, frame + 16);
    dispatchslot(frame + 8, 4480680, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6863
void dispatch6863(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4480860, output);
    dispatchslot(frame + 16, 4480900, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6865
void dispatch6865(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4480440, frame + 16);
    dispatchslot(frame + 8, 4480520, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6868
void dispatch6868(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4481000, output);
    dispatchslot(frame + 16, 4481040, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6874
void dispatch6874(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4481160, output);
    dispatchslot(frame + 16, 4481200, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6878
void dispatch6878(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4479680, frame + 16);
    dispatchslot(frame + 8, 4479900, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6879
void dispatch6879(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4479440, frame + 16);
    dispatchslot(frame + 8, 4479660, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6883
void dispatch6883(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4481260, output);
    dispatchslot(frame + 16, 4481300, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6885
void dispatch6885(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4481360, output);
    dispatchslot(frame + 16, 4481400, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6888
void dispatch6888(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4481580, output);
    dispatchslot(frame + 16, 4481620, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6891
void dispatch6891(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4481440, frame + 16);
    dispatchslot(frame + 8, 4481480, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6893
void dispatch6893(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4481660, output);
    dispatchslot(frame + 16, 4481700, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6895
void dispatch6895(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4481240, frame + 16);
    dispatchslot(frame + 8, 4481320, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6897
void dispatch6897(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4481760, output);
    dispatchslot(frame + 16, 4481800, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6899
void dispatch6899(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4481860, output);
    dispatchslot(frame + 16, 4481900, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6903
void dispatch6903(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4482080, output);
    dispatchslot(frame + 16, 4482120, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6906
void dispatch6906(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4481940, frame + 16);
    dispatchslot(frame + 8, 4481980, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6908
void dispatch6908(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4482160, output);
    dispatchslot(frame + 16, 4482200, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6910
void dispatch6910(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4481740, frame + 16);
    dispatchslot(frame + 8, 4481820, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6912
void dispatch6912(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4478060, frame + 16);
    dispatchslot(frame + 8, 4478560, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6913
void dispatch6913(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4477520, frame + 16);
    dispatchslot(frame + 8, 4478040, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6914
void dispatch6914(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4476980, frame + 16);
    dispatchslot(frame + 8, 4477500, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6917
void dispatch6917(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4482320, output);
    dispatchslot(frame + 16, 4482360, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6920
void dispatch6920(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4482460, output);
    dispatchslot(frame + 16, 4482500, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6923
void dispatch6923(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4482580, output);
    dispatchslot(frame + 16, 4482620, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6925
void dispatch6925(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4482680, output);
    dispatchslot(frame + 16, 4482720, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6928
void dispatch6928(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4482900, output);
    dispatchslot(frame + 16, 4482940, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6931
void dispatch6931(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4482760, frame + 16);
    dispatchslot(frame + 8, 4482800, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6933
void dispatch6933(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4482980, output);
    dispatchslot(frame + 16, 4483020, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6935
void dispatch6935(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4482560, frame + 16);
    dispatchslot(frame + 8, 4482640, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6938
void dispatch6938(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4483120, output);
    dispatchslot(frame + 16, 4483160, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6944
void dispatch6944(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4483300, output);
    dispatchslot(frame + 16, 4483340, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6947
void dispatch6947(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4483440, output);
    dispatchslot(frame + 16, 4483480, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6950
void dispatch6950(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4483560, output);
    dispatchslot(frame + 16, 4483600, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6952
void dispatch6952(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4483660, output);
    dispatchslot(frame + 16, 4483700, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6955
void dispatch6955(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4483880, output);
    dispatchslot(frame + 16, 4483920, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6958
void dispatch6958(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4483740, frame + 16);
    dispatchslot(frame + 8, 4483780, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6960
void dispatch6960(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4483960, output);
    dispatchslot(frame + 16, 4484000, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6962
void dispatch6962(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4483540, frame + 16);
    dispatchslot(frame + 8, 4483620, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6965
void dispatch6965(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4484100, output);
    dispatchslot(frame + 16, 4484140, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 6970
void dispatch6970(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4472660, frame + 16);
    dispatchslot(frame + 8, 4473980, output);
    clientmem::popframe(frame, 32);
}

// 原函式 6971
void dispatch6971(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4471320, frame + 16);
    dispatchslot(frame + 8, 4472640, output);
    clientmem::popframe(frame, 32);
}

// 原函式 7684
void dispatch7684(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4519928, output);
    dispatchslot(frame + 16, 4519968, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 7687
void dispatch7687(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4519788, frame + 16);
    dispatchslot(frame + 8, 4519828, output);
    clientmem::popframe(frame, 32);
}

// 原函式 7689
void dispatch7689(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4520108, output);
    dispatchslot(frame + 16, 4520148, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 7694
void dispatch7694(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4520288, output);
    dispatchslot(frame + 16, 4520328, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 7697
void dispatch7697(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4520428, output);
    dispatchslot(frame + 16, 4520468, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 7700
void dispatch7700(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4520548, output);
    dispatchslot(frame + 16, 4520588, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 7703
void dispatch7703(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4520648, output);
    dispatchslot(frame + 16, 4520688, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 7713
void dispatch7713(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4520948, output);
    dispatchslot(frame + 16, 4520988, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 7718
void dispatch7718(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4521088, output);
    dispatchslot(frame + 16, 4521128, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 7724
void dispatch7724(U32, U32 output) {
    const U32 frame = clientmem::pushframe(32);
    dispatchslot(frame + 24, 4521248, output);
    dispatchslot(frame + 16, 4521288, frame + 8);
    clientmem::popframe(frame, 32);
}

# 8446a535 → 4b854d78 协议与运行时布局检查

当前应用仍使用 `8446a53529c8f53465a40f7f69c48cf565c97db0`。本次只归档和检查新原件
`4b854d78ea869acd61008ade02181ecdd4f72866`，没有切换应用或改写服务端协议。
新客户端不能直接替换当前 JS/Wasm：连接 codec、可靠密钥、可靠命令、实体 header、
组件和坐标字段均发生变化。

机器结果为 `../evidence/client-update/protocol-summary.json`；原指令证据为
`protocol-instruction-evidence.json.gz`，其中行号均为**指定 WAT 函数内部的一起始行号**。
WAT 来自原 Wasm，`protocol-new.wat.gz` 解压后 SHA-256 为
`082db3be701226dd5387f9d62efbd035398fc7cc1de9c8b8a182a7fb60a561c7`。
旧 Wasm SHA-256 为 `939a7deaf140663c709800868710cceb4e168a6f8e602c131cbc440097a3fead`；
新 Wasm SHA-256 为 `7d6966e957e9aab1ad1a084cac416002f1ec402a361933017fad4f2c6615203d`。

## 已执行验证：连接 codec

原 Wasm 的函数表 `yg` 中，client/server 包装函数从 f4869/f6428、槽1288/1289，
变为 f3988/f6206、槽1530/1531。定位同时核对 element 表、包装器引用的 vtable 与
实际虚调用目标，结构匹配只用于导航。

| 参数 | 当前应用 | 新版 |
| --- | ---: | ---: |
| multiplier | 80392 | 103612 |
| increment | 497 | 917 |
| modulus | 2147483580 | 2147483520 |
| client TX initial | 4164654662 | 299494786 |
| client RX initial | 3842203973 | 4272011393 |
| client permutation seed | 3197302595 | 3627110015 |
| server permutation seed | 3519753284 | 3949560704 |
| client/server rounds modulus | 7 / 3 | 7 / 3 |
| body key bytes | 5 | 5 |

初态来自 f1204:99 的 `i64.const -98594852335653502`，按小端拆成两个 u32；
f4009:44 对 RX 的单独写入另作交叉核对。LCG 与轮数在 f3337:29–53、
f5602:23–45，排列种子在 f1916:44–77、f5602:110–142；五字节生成器为 f3711。

`protocol-codec-probe.mjs` 使用**未修改的新原 Wasm**、新原分配器与原函数表，
不运行 ctors/main/UI、不连接网络，所有 import 均设为抛错。
500 个输入观察中，476 个符合本地接受策略的样本，输出和连续状态全部与独立 BigInt
模型一致；439 个输出与当前应用的原 Wasm 样本不同。空帧及表外 opcode 作为24个边界
观察保存，不计入476个通过样本。保留 opcode 集合和排列保留顺序沿用旧模型时，全部
接受样本通过。这只证明有界 codec 行为，没有验证应用初始化或实体消费。

## 静态已核对：可靠消息与指纹 framing

新可靠 payload key 位于初始化内存地址443728，原为4411216。f1987:735–758 的
XOR 读取明确引用新地址；256个新字节保存为 `protocol-new-reliable-key.hex`。
新 key SHA-256 为 `d5bf6ddc6eafae6d5bad584060c84914366b5e2a9a98d2e1a34b5a797ca428b9`，
旧为 `3ad99091cc392b92b3735ee5d9fcb1c8f463a27aae809744c8f83cf97442d5e7`。

可靠发送器2361→1987、物理接收1614→1615、包派发4902→4022、profile2594→1720、
gallery2592→1712、XP更新2593→1713，在保留 load/store offset 和所有小常量的比较中
结构相同。归一化只忽略直接 call 编号、类型编号和绝对值≥65536的常量；
因此**不能据此证明所有被指向的数据和间接函数都不变**。

profile version12、inventory1190、progress142 的既有有界 reader 未出现 schema
扩展证据，但尚未执行新版完整 profile golden。指纹发送2356→1996，命令61→44；
875–1339 的465行序列化尾部，在命令号、call/地址、local/label归一化后相同，保留
读取类型、宽度、offset和其他小常量。外层仍是 blob长度与bytes、打包bool、ZigZag
signed16 varuint、f64秒数；opaque指纹blob与官方用途不在本检查范围。

## 客户端命令写入：27项静态核对，1项未解决

下表为原客户端可靠命令的实际 `i32.const N; i32.store8` 写入。语义沿用当前应用
已建立的 writer，使用周边指令与相同序列化路径核对；没有声称已做运行时命令 fixtures。
每项函数、行号和原指令见机器结果的 `clientCommands`。

| 语义 | 当前 | 新版 |
| --- | ---: | ---: |
| renderer_state | 32 | 67 |
| swap_equipment | 0 | 96 |
| craft | 52 | 94 |
| select_loadout | 54 | 41 |
| equip_from_inventory | 33 | 42 |
| assign_secondary | 24 | 60 |
| leave_run | 58 | 85 |
| unequip_to_inventory | 42 | 90 |
| ready | 96 | 73 |
| initialize | 27 | 93 |
| initialize_reply | 4 | 18 |
| buy_talent | 3 | 30 |
| client_environment | 72 | 12 |
| renderer_scale | 94 | 4 |
| select_map | 10 | 79 |
| refund_talent | 95 | 70 |
| settings | 35 | 24 |
| input | 97 | 7 |
| nickname | 65 | 19 |
| exit_status | 88 | 23 |
| fingerprint | 61 | 44 |
| continue_after_death | 98 | 22 |
| chat | 81 | 9 |
| passkey_challenge | 90 | 76 |
| passkey_create | 25 | 47 |
| passkey_get | 93 | 38 |
| world_loaded | 73 | 29 |
| reset_talents | 80 | **未解决** |

reset_talents 的通用无payload写入形状在新客户端出现多次，f2353:93212 的84和
f2353:120848 的26都尚未经过动作消费者核对，不能择一写入正式spec。

## 服务端命令：4项静态复核，其余11项仍为分支候选

新版可靠命令 dispatcher 为f1983，主 br_table 从 subtract5 改为 subtract1。
分支原件与完整匹配分数保存为 `protocol-server-branch-slices.json.gz` 和
`protocol-server-command-candidates.json`。以下候选**不能整体直接生成正式协议**。

| 语义 | 当前 | 新版 | 状态 |
| --- | ---: | ---: | --- |
| identity | 45 | 66 | 候选，匹配较弱，必须跟踪身份字符串消费者 |
| profile | 48 | 39 | 静态复核，调用新profile reader f1720 |
| notice | 31 | 78 | 分支候选 |
| pickup_notice | 64 | 80 | 分支候选 |
| settings | 35 | 24 | 分支候选 |
| initialize | 4 | 18 | 静态复核，同分支f1983:17055显式写reply18 |
| craft_result | 26 | 21 | 候选，匹配较弱，必须跟踪合成结果消费者 |
| warp_start | 13 | 98 | 分支候选 |
| warp_end | 62 | 14 | 静态分支指令相同 |
| lightning_arc | 87 | 49 | 分支候选 |
| hit_flash | 69 | 58 | 分支候选 |
| combat_number | 66 | 36 | 分支候选 |
| passkey_challenge | 18 | 45 | 分支候选 |
| passkey_unknown | 68 | 68 | 分支候选 |
| passkey_failed | 50 | 61 | 静态分支指令相同 |

## 静态已核对：实体 header、最小full与四项sparse

| 项目 | 当前 | 新版 |
| --- | ---: | ---: |
| header XOR byte | 87 | 226 |
| full | 64 | 1 |
| arriving | 8 | 8 |
| skip component list | 128 | 2 |
| component bitmask | 4 | 64 |
| extended | 16 | 32 |
| radius component | 3 | 1 |
| transform component | 5 | 4 |
| radius+transform mask | 20 (`0x14`) | 9 (`0x09`) |
| radius+transform delta tag bytes | `02 03 01` | `00 02 01` |

header证据为 f1437:2496–2499、2784–2829、3795–3805；XOR使用WAT signed i32值
-30，经过 byte mask 对应226。组件installer为f1949:8–180；bit1调用radius getter
f1214、bit8调用transform getter f969。

最小full原来按 `u8 radius_flags, f32 radius, u32 parent, f32 y, u16 angle, f32 x`
消费，新版为 `u8 radius_flags, f32 radius, u32 parent, f32 x, f32 y, u16 angle`。
两版均为19字节，仅检查长度不能识别错读。radius完整读取在 f1437:2831–2998，
transform在4847–5315；分别保存为 `protocol-full-new-transform.wat` 等片段。

| sparse语义 | 当前字段 | 新字段 | 新getter / value offset / 插值cache |
| --- | ---: | ---: | --- |
| radius | 7 | 2 | f1214 / 16 / 24 |
| X | 17 | 20 | f969 / 24 / 160 |
| Y | 15 | 21 | f969 / 28 / 176 |
| angle | 16 | 22 | f969 / 32 / 192 |

这四项以原decoder、getter和原插值cache对应关系核对，见 `entityFields` 中的函数内
行号；没有执行新版完整world decoder golden或端到端渲染验证。其余sparse字段均未
宣称完成：尤其petal owner/attachment、clock、status_labels、slot_petals，必须继续
跟踪消费者。Unix候选字段65，owner内offset64，消费者f1479/f2433/f2604；单调时钟
候选字段63，owner内offset40。二者保留候选状态。

本次最终读入的应用基线有**47个命名字段和7个acceptedMasks**，包括用户并行完善的
`slot_petals`、`status_labels` 及新增full布局。这些旧版支持没有在新版得到等价验证。
**所有compound full masks都需要重新核对，不能复用旧数字或按最小mask外推。**

## 必须修改的源码与未验证边界

1. 新增独立 `protocol/builds/4b854d78.json`；填入已核对codec/key/header/geometry，
   完成未解决命令、全部命令payload边界、其余实体字段和full布局后再选中新版。
   不要覆盖8446或历史录制spec。随后由 `tools/protocol/generate.mjs` 生成C++绑定。
2. `tools/client/adapt.mjs` 需配套新版JS的hash、长度和两处网络桥模式；runtime
   probes必须跟随新原glue绑定。新 `_malloc=Pf`、`_free=Qf` 与当前正好交换；
   memory仍Nf、ctors仍Of、table仍yg。直接套旧Qf分配器会执行free并越界。
3. `tools/client/runtime-layout.mjs` 的函数表槽、getter、entity/component pool offset、
   renderer/vtable/debugger地址均需重定位。已观察radius entity pointer72→64、
   transform X40→24/Y24→28、Unix renderer consumer136→64，以及多种pool重排。
   **完整globals/ECS/vtable布局未审完，旧observer不能直接复用。**
4. `server/wire/entity_record.hpp` 现有参数化full writer可消费新成员顺序；
   `requests.hpp`、reliable reader/writer与Python录制工具仍需按新payload语义检查。
   客户端命令ID、外层transport opcode、实体tag是不同命名空间，不能相互套用。
5. 新原Wasm codec goldens不能代替完整浏览器联调；切版前仍须覆盖游客/Skip、
   初始化/profile、移动、recharge、投射物/蛛网、拾取、合成/天赋、死亡、切图与重连。

## 复现

从仓库根执行：

```sh
python3 reference/4b854d78/evidence/client-update/protocol-diff.py
python3 reference/4b854d78/evidence/client-update/protocol-command-candidates.py
python3 reference/4b854d78/evidence/client-update/protocol-server-candidates.py
node reference/4b854d78/evidence/client-update/protocol-codec-probe.mjs
python3 reference/4b854d78/evidence/client-update/protocol-audit.py
```

这些命令只生成本目录的调查材料。候选脚本的输出包含明确未验证边界，不能将唯一
归一化匹配直接升级为语义结论。本报告的已验证范围是codec运行样本、已列出的静态
写入/读取关系和部分最小实体布局；没有声称已完成新版应用迁移或官方服务端一致性。

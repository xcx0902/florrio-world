# florr.io 客户端更新兼容性检查（2026-12-04）

本次检查以当前项目冻结的原始客户端，与 2026 年 12 月 4 日在线页面实际引用的客户端为比较对象。结论是：**不能只替换 JS/WASM；需要同步迁移传输编码、消息编号、实体投影和 profile schema。** 已核验的目录导出、地图语义和经验等级阈值没有变化，尚无证据要求为本次更新重做玩法数值。

应用已切换到新版原件，并完成服务端协议、原生 UI 对接及诊断工具迁移。本地兼容性验收已通过；Passkey 认证暂不支持。观察日期不等于官方发布日期；新版的正式发布日期未知。

## 1. 版本与证据

| 项目 | 迁移前应用 | 当前应用／在线观察版本 |
|---|---|---|
| Build | `b7216fcfdce20df7d438dec9bec4a7284e66f6f3` | `367f7f58cf1d58cdab9c5375804f83d84adb471f` |
| 快照 | `reference/b7216fcf` | `reference/367f7f58` |
| JS 大小 | 126,021 bytes | 129,015 bytes |
| WASM 大小 | 9,409,820 bytes | 9,835,691 bytes |
| JS SHA-256 | `6c48dd11aeedd5747fc9b90fb3927e2e43c92fb5b5f8eafb021e58274d541415` | `06712fc2a2932173f2da075dd9d3e1a7a4c6ee3ced158b39973a08672d8886bf` |
| WASM SHA-256 | `5bd99d3ef8e20d6ca7fb61dcee4368373d8615cbf5526e541240ebe67e034633` | `0eac9565f03db5cb53bd4efb5eeef9625d5ce96ea39e13d19e122f1ab4d31d10` |

线上 build 由浏览器页面中的 `versionHash`、`baseHref` 和实际 script URL 交叉确认，再直接取得该 build 的公开静态资源。新版原始文件与提取结果已归档至 `reference/367f7f58`，旧快照 `reference/b7216fcf` 保持不变。

证据方法：原始 WASM 反汇编、原始导出执行、原始 codec 函数表调用、内嵌资源逐项比较。没有用兄弟项目或维基推测新版协议。机器可读摘要见 [client-update-2026-12-04.json](/Users/xcx0902/Documents/Github/florrio-world/reports/client-update-2026-12-04.json)。完整证据位于 `reference/367f7f58/evidence/client-update/`；原调查中的 `new/` 提升到快照根目录，其余目录结构保持。大体积 WAT/JSON 无损 gzip，原路径和文件身份见 `evidence/archive-inventory.json`。

## 2. 必须先改：传输 codec 和可靠层密钥

修改 [server/wire/codec.hpp](/Users/xcx0902/Documents/Github/florrio-world/server/wire/codec.hpp:16)。以下参数来自新版原始函数，而非对已有实现的试错。

| 参数 | 旧值 | 新值 |
|---|---:|---:|
| PRNG multiplier | 100129 | 128380 |
| PRNG increment | 854 | 1365 |
| PRNG modulus | 2147483529 | 2147483456 |
| Client TX 初值 | 4281823865 | 3075803586 |
| Client RX 初值 | 3959373176 | 2753352897 |
| C→S permutation seed | 3314471798 | 2108451519 |
| S→C permutation seed | 3636922487 | 2430902208 |
| C→S opcode 置换次数 | `next % 18 + 1` | `next % 11 + 1` |
| S→C opcode 置换次数 | `next % 3 + 1` | 固定 1，仍推进一次 PRNG |
| body XOR key 长度 | 4 | 5 |
| body XOR 索引 | `key[i & 3]` | `key[i % 5]` |

`i` 仍是整帧索引，首个 body byte 的 `i=1`，不能改成从 `key[0]` 开始。非保留帧每次推进 PRNG 六次：一次决定 opcode，再生成五个 key byte。保留 opcode 集合未变：C→S 为 `3,48,64,65,66,67`，S→C 为 `0,4,64`。每条物理 socket 独立状态的规则未变。

可靠层还有另一把独立的 256-byte XOR key，**也必须替换**：位置从旧线性内存 `4264064` 迁至新 `442688`，内容全部以新版提取物为准。新 key 的 SHA-256 为 `9ad57ca5846c83a63096d9b4f33df6a23435e71a00a7f252c0060539bdde9ff4`，完整 hex 已放入证据 JSON。修改点为 [identity.hpp:151](/Users/xcx0902/Documents/Github/florrio-world/server/wire/identity.hpp:151)，以及录制分析工具中相同密钥的使用处。其循环索引仍是 payload offset 0 起的 `i & 255`，与上表五字节传输 key 不同。

可靠层的 epoch/sequence 封装、物理 receipt 的读取，以及 guest hello 的字段布局在已比较路径上未变。Guest hello 仍为 transport 48、build C string、持久访客 token C string、resource build C string；[identity.hpp:16](/Users/xcx0902/Documents/Github/florrio-world/server/wire/identity.hpp:16) 的 build 校验需要同步更新。

验证：独立实现分别与旧、新原始 WASM 对照，**各 476 个合法输入的输出和最终 PRNG 状态全部一致**；其中 440 个新版输出与旧版不同。额外 24 个空帧/非法 opcode 样本仅保留为原函数观察结果，不改变本地拒绝非法输入的策略。证据为 `codec-verification.json`、`old-codec-samples.json`、`new-codec-samples.json`。

## 3. 可靠消息编号

### S→C：当前服务端已经使用的命令

| 用途 | 旧 ID | 新 ID | 当前发送位置 |
|---|---:|---:|---|
| 持久访客 token | 8 | 92 | `identity_command` |
| 完整 profile | 59 | 24 | `profile_command` |
| 系统提示文字与 RGB | 52 | 46 | `notice_command` |
| 获得花瓣通知 | 24 | 79 | `pickup_notice_command` |
| 玩家设置 blob | 62 | 22 | settings writer |
| 初始化消息 | 72 | 70 | `session.cpp` |
| 制作结果 | 34 | 95 | `session.cpp` |
| 传送开始 | 89 | 96 | `warp_transition_command(true)` |
| 传送结束 | 67 | 14 | `warp_transition_command(false)` |
| 闪电连线 | 73 | 75 | `lightning_arc_command` |
| 受击闪烁 | 86 | 58 | `hit_flash_command` |
| 伤害/治疗数字 | 17 | 99 | `combat_number_command` |

主要修改 [identity.hpp](/Users/xcx0902/Documents/Github/florrio-world/server/wire/identity.hpp:42)、[combat_projection.hpp](/Users/xcx0902/Documents/Github/florrio-world/server/wire/combat_projection.hpp:47) 和 [session.cpp](/Users/xcx0902/Documents/Github/florrio-world/server/app/session.cpp)。上述常用分支的读取结构已核对；profile 成功分支额外接入了 Passkey 状态处理。制作结果 `34→95` 的 source descriptor、produced、consumed 等字段顺序保留。需要检查 `session.cpp` 中直接构造的命令，避免只改 helper 而漏掉初始化和制作结果。

这些 ID 属于**可靠命令**命名空间。不要把它们和实体字段 ID、profile extension tag、UI 事件编号混用，也不能对数字做全局替换。

### C→S：请求分派

当前 parser 已识别的 23 项请求，其新版 writer 的实际命令 byte 已逐项定位；迁移需要同时更新入口 [requests.hpp:49](/Users/xcx0902/Documents/Github/florrio-world/server/wire/requests.hpp:49) 和应用分派 [session.cpp:972](/Users/xcx0902/Documents/Github/florrio-world/server/app/session.cpp:972)。

| 用途 | 旧 ID | 新 ID |
|---|---:|---:|
| renderer/client state | 1 | 9 |
| 交换两个装备槽 | 2 | 42 |
| 合成请求 | 7 | 44 |
| 选择保存的 loadout | 10 | 53 |
| inventory → slot | 12 | 32 |
| secondary drag slot assignment | 14 | 27 |
| 离开当前 run | 16 | 43 |
| slot → inventory | 23 | 88 |
| Ready / 开始 | 25 | 45 |
| guest initialization | 26 | 17 |
| 购买 talent | 44 | 8 |
| userAgent/referrer/language telemetry | 51 | 28 |
| renderer scale telemetry | 53 | 37 |
| 选择主地图 | 54 | 25 |
| 退回 talent | 56 | 39 |
| settings blob | 62 | 22 |
| 周期输入 | 65 | 2 |
| 昵称提交 | 68 | 6 |
| exit/ad telemetry | 74 | 41 |
| fingerprint telemetry | 87 | 100 |
| 死亡后的 Continue | 91 | 57 |
| chat | 93 | 74 |
| reset talents | 95 | 13 |

这里新 input command 2 是可靠体内部编号，不能交给 transport opcode 2 的物理 receipt parser。新 fingerprint command 100 也不受外层 opcode permutation 的 `<100` 限制。需根据可靠封装所在层分派。

这次没有发现上述常用请求 payload 边界变化；周期输入 writer `f1937→f1976` 的序列化尾部 522 条指令归一化完全一致。buttons 实为 varuint；常见值时 payload 为 14 bytes，宽值需按 varuint 完整定界，不能直接读取 u8。当前模拟对超出 8 位的 flags 显式拒绝。逐项 writer 位置和 payload 核验范围见证据 JSON。另有客户端自动请求 `61→72`，已按原件单个 C string 边界接入 `world_loaded` 并正常 ACK；未知命令没有通用 length，不能通过扫描猜测下一条命令边界。

## 4. 实体投影

实体 reader 为旧 `f1412` → 新 `f1434`。两版都存在 117 项稀疏分派表，但字段编号发生了重排，数量相同不表示 wire 兼容。

已确认的消息头变化：

| 项目 | 旧版 | 新版 |
|---|---:|---:|
| header XOR | 24 | 68 |
| 普通 sparse header | 24 | 68 |
| full 分支 bit | 1 | 1 |
| 普通 full header | 25 | 69 |
| arriving bit | 32 | 2 |
| full + arriving header | 57 | 71 |
| skip component install bit | 2 | 8 |
| component bitmask mode bit | 64 | 64 |

因此不能只把 `.u8(24)` 替换为 `.u8(68)` 后结束迁移。当前 `full_transform_entity` 的 component 列表由 `{2,4}` 变为 `{2,7}`。radius component 2 仍读取 `u8 flags, f32 radius`，transform 的字段顺序则变为：

```text
旧：u32 parent, f32 y, f32 x, u16 angle
新：f32 x, u32 parent, f32 y, u16 angle
```

当前投影使用的 44 个 sparse 字段映射如下（每行左右按同一顺序对应）：

| 字段含义 | 旧 ID | 新 ID |
|---|---|---|
| flower appearance flags | 1 | 15 |
| gaze | 5 | 14 |
| talent bits | 11 | 25 |
| equipment descriptors | 13 | 22 |
| radius | 15 | 8 |
| slot counter / disabled / health / recharge / index | 16 / 17 / 18 / 19 / 21 | 1 / 2 / 4 / 3 / 5 |
| position y / x / angle | 23 / 24 / 25 | 31 / 29 / 32 |
| petal descriptor / flags | 26 / 27 | 9 / 10 |
| health / shield / health flags | 28 / 29 / 30 | 11 / 12 / 13 |
| render flags / layer | 31 / 32 | 28 / 27 |
| projectile flags / type | 35 / 36 | 33 / 34 |
| name / metadata string | 37 / 38 | 80 / 81 |
| monotonic milliseconds / Unix seconds | 46 / 47 | 85 / 83 |
| mob descriptor / flags | 52 / 53 | 57 / 58 |
| loot descriptor / flags / count | 59 / 60 / 61 | 100 / 101 / 102 |
| portal RGB | 73 | 99 |
| map resource descriptor | 81 | 70 |
| projectile attached source / petal owner | 84 / 85 | 44 / 43 |
| mob state | 86 | 35 |
| death source | 88 | 65 |
| view flags / zoom / followed handle | 89 / 90 / 91 | 63 / 61 / 67 |
| camera y / x | 94 / 95 | 68 / 62 |
| effect flags | 96 | 50 |
| web render flags | 102 | 59 |

主要修改点是 [projection.hpp:64](/Users/xcx0902/Documents/Github/florrio-world/server/wire/projection.hpp:64)、[combat_projection.hpp](/Users/xcx0902/Documents/Github/florrio-world/server/wire/combat_projection.hpp)、[equipment_projection.hpp](/Users/xcx0902/Documents/Github/florrio-world/server/wire/equipment_projection.hpp)。每个 sparse writer 必须根据新 field ID 重新排序并重算 XOR-1 delta，不能保留旧字段顺序仅替换 ID。

例如 `position_delta` 应先写新 29/x、再写新 31/y、最后新 32/angle；`petal_slot_delta` 应先 disabled(2)、再 recharge(3)、health(4)、index(5)；`world_time_delta` 应先 Unix(83)、再 monotonic(85)。health、equipment 等基本字段的 wire 类型保留，不能因为内存结构偏移变了而擅自改变类型。

删除列表、entity handle、tick/input ACK、entity terminator 与 embedded command 的已核验 framing 未发现变化；embedded command 本身仍需使用本报告第 3 节的新命令 ID。新客户端的内部 component 和字段内存布局也重排，因此旧观察器不能靠统一加减一个地址偏移继续使用。完整逐字段函数内行号见证据 JSON。初始同构匹配中八个字段的最终纠正见 `semantic-field-corrections.json`，其优先于原候选 `agent-wire-world-used-tags.json`。

decoded header 的 bit 64 仍表示 component list 使用 raw u32 bitmask（低 30 位为 component 1..30），并非删除/击杀标志；未设时仍使用递增 XOR-1 tags。删除实体继续通过单独的 handle list 表达。

## 5. Profile schema 与原生 Passkey 流程

[profile_command](/Users/xcx0902/Documents/Github/florrio-world/server/wire/identity.hpp:72) 需要做两件事：可靠命令 59→24、blob version **11→12**。新版 `f1720` 严格检查 12，旧 blob 会被拒绝。

1190 个 inventory count 和 142-byte progress 后的 packed boolean 从三位增加为四位。新增第四位是独立的 `hasPasskey`；原第三位没有被复用。当前 writer 的 `body.u8(0)` 已能正确表达四位 false，**不能为了第四个 bool 再插入一个字节**，否则会破坏后续对齐。应更新模型/注释和相应断言。

后续 tagged extension 的整个读取尾部已归一化比对一致：**1/talents、2/gallery、6/visited maps 不改编号或 payload**。账户字段与 world 中人才/装备字段处于不同协议层，不应一并重排。

新版原始 JS 增加 `navigator.credentials.create/get` 及四个相关桥，并有 `_cp6_auth_create_done`、`_cp6_auth_get_done` 回调。原生界面新增“Sign in with Passkey”“Add a Passkey”和关联提示。

在支持 WebAuthn 的浏览器中，等级 **≥50**、尚无 Passkey 的账户可能先进入原生关联提示，Start 按钮也检查该条件。客户端自带 **10 秒倒计时后可用的 Skip**；访客模式可保持 `hasPasskey=false` 并使用这条原生路径。迁移验收必须覆盖此流程，不能伪造已关联状态或增加自绘提示/按钮。

若还要支持真正的 Passkey 登录/关联，则需要服务端挑战、浏览器返回结果验证和凭据持久化。已确认的新路径是 C→S challenge request 3、S→C challenge command 11、unknown credential command 34，以及成功 profile command 24。本次尚未完整恢复创建/登录后凭据回传的 C→S 编号与 payload，因此这些编号不足以直接实现完整认证。只更新 schema 不等于实现了 Passkey。已比较的 WASM 静态 HTTP(S) URL 集合没有增加，观察到的 challenge 走可靠消息。

原始代码证据：`evidence/client-update/new.wat.gz` 中 profile 检查 633802 起、第四 flag 635867、门槛 `f674` 162809 起、Start 检查 `f4578` 1533420 起、Skip `f4536` 1525206 起；完整分析为 `agent-auth-report.md`。

## 6. 已核验可以保留的数据

| 数据 | 核验结果 | 对迁移的意义 |
|---|---|---|
| `_Util_GetPetals` | 118 条，JSONL 与旧版逐字节相同 | 导出的花瓣 ID、数值和描述数据没有更新 |
| `_Util_GetMobs` | 73 条，JSONL 与旧版逐字节相同 | 导出的 mob 数据和掉落数据没有更新 |
| `_Util_GetTalents` | 96 条，JSONL 与旧版逐字节相同 | 导出的 talent 数据没有更新 |
| 地图 | 全部解析后语义相同；29 maps / 41 directed warps 可正常编译 | 无需因本次更新重做地图、碰撞或 warp 布局 |
| 经验等级阈值 | 400 个原函数边界测试全部与旧版一致 | 无需更改现有升级经验表 |
| discovery 元数据 | `m28n.json` 逐字节相同 | 现有 discovery 规则未发现需要改动的依据 |
| 字体、五个图标、Web manifest | SHA-256 全相同 | 更新 build 引用和来源即可 |

目录导出直接运行旧、新原始 WASM 的构造和导出函数：环境 import 使用受限 stub，未执行 main、UI 或联网；先复现归档的旧导出，再比较新版。三个导出的 SHA-256 均相同，详见证据 JSON。这里的 73 是实际导出的 mob 条数，不是应用注册的 83 种 mob；不能因此删掉现有补全条目。

资源层新增 14 个 `i18n/zh_TW/*.txt`；另有 18 个资源字节变化，主要是本地化。`maps/hel.tmj` 和 `maps/br/hel.tmj` 虽然字节变化，解析后的 JSON 完全相同。英文 changelog 没变；英文 UI 新增六个 Passkey 文案 key。旧目录的三个 `.DS_Store` 不属于有效游戏资源，不计作客户端删除。

以上只证明比较范围内的数据一致，不证明服务端不可见的 AI、完整战斗行为或全部绘制实现未改变。本次没有足够新线上 gameplay recording 支持这种扩大结论。

## 7. 资源固定、网络桥和工具需要同步更新

| 文件/区域 | 需要的变更 |
|---|---|
| `reference/client-manifest.json`、新 reference 快照 | 固定新版原始资源及全部 hash/大小/来源；保留旧快照用于旧录像解码 |
| `data/client.json` | build、manifest SHA、快照来源等引用一致更新 |
| `web/index.html` | `window.versionHash` 更新到新版 |
| `tools/client/adapt.mjs` | build、JS SHA/大小、快照路径、audit 路径、WASM SHA；更新下述两个网络桥锚点 |
| `tools/client/discovery.mjs` | 旧快照路径改为新来源；已有 URL 规则仍需回归 |
| `tools/client/inspect_client.py` | 旧 `function Ch(`、旧 asm_const bridge key 等失效，需按新版重新定位 |
| `tools/catalog/generate.py`、catalog 产物 | 更新来源/provenance；现有实际目录值没有需要重平衡的差异 |
| map 产物 | 更新来源/hash，再生成核验；无需手工改地图语义 |
| `codec-probe.mjs` | 新 memory/table export、function table slot、初始状态和新黄金样本 |
| `extract-level-stats.mjs` | 新 hash、函数编号和内存地址；经验表本身无需变 |
| `world-observation.mjs`、`w2-observation.mjs`、`w3-observation.mjs` | 所有旧绝对地址、component 偏移和导出名重新定位 |
| `tools/recording/protocol.py`、`analyze.py`、`entities.py` | 按录制 build 选择 codec、可靠 key 和实体 schema；旧录像继续使用旧 decoder |
| adapter/wire/browser 测试 | 新锚点、新 build、新编号；旧 fixtures 保留版本归属，不直接混用 |

新版 JS 中两个可用锚点均已验证唯一；当前 adapter 的旧锚点在新版出现次数为 0：

```text
HTTP:
old: var n=z(h),q=a+112,u=z(q);
new: var n=x(h),q=a+112,u=x(q);

WebSocket:
old: 4401942:a=>{a=z(a);var b=new WebSocket(a);
new: 4553018:a=>{a=x(a);var b=new WebSocket(a);
```

适配仍只在原始 XHR/WebSocket 构造前重写 URL，不改变 WASM 绘制或在原 client 上增加画面。`web/local.js` 的 discovery/socket 规则需用新 build 回归；当前资源和静态 URL 比较未发现必须增加新 HTTP 路由的证据。

新 codec 原函数表为 `xg`，C→S slot 1524、S→C slot 1525；旧版为 `ug` 的 1523/1524。新版 memory export `Nf`、ctors `Of`、malloc `Qf`、free `Pf`。XP reader `f1705→f1713`，总经验地址 `5429312→5149312`、显示等级 `5440888→5160892`、剩余经验 `5440896→5160896`。这些仅用于诊断工具，不能照搬到服务端协议字段。

## 8. 已完成的适配与验收

1. 固定新原始快照并更新 manifest/adapter，确保仍只做网络桥改写。
2. 更新 codec、可靠密钥和 guest build 检查，先用原 WASM 验证 golden fixtures。
3. 更新双向可靠命令、profile v12 和实体完整/稀疏投影；按新版字段排序生成数据。
4. 更新观察器、录制 decoder 和版本来源，保留旧录像的解析能力。
5. 在真实新客户端验证访客持久化、profile/物品栏、开始游戏、移动/攻击/防御、装备/换装/合成、天赋、死亡、传送、设置保存与刷新恢复。专门验证 ≥50 级访客的原生 Passkey 倒计时/Skip。

适配后的项目检查应包含：

```sh
npm run verify:reference
npm run catalog:check
npm run behaviors:check
npm run test:maps
npm run test:unit
npm run test:wire
npm run test:browser
```

已通过：原始 codec 的 500 个样本（476 个合法样本输出与状态精确一致）、19 项原生测试、21 项 JavaScript 测试、289 个冻结文件校验、地图和目录生成校验，以及 42 个原客户端浏览器场景。独立导出、重新配置编译、19 项测试和生产宿主启动也全部通过，生产二进制未包含开发测试路由。

浏览器结果由一次全量运行的 39 个通过场景，加上修正验证夹具后 Factory、W1-world、W2-G3 的三个独立通过复测组成，未改写原始失败报告。最终索引见 [browser-acceptance.json](/Users/xcx0902/Documents/Github/florrio-world/reference/367f7f58/evidence/client-update/browser-acceptance.json)，夹具与观察契约说明见 [fixture-validation-audit.md](/Users/xcx0902/Documents/Github/florrio-world/reference/367f7f58/evidence/client-update/fixture-validation-audit.md)。经济、昵称、天赋、表情、穿戴、反馈、Worm、世界功能及高等级 Passkey Skip 另有专门的原客户端验证记录，路径列在机器报告中。

迁移同时修正了连接池接入和发布者交接的投影顺序：普通池成员通过 tick0 接入，投影由单一有序连接发布；交接先重放或重建未确认投影，再发送新 tick。对应原生回归和 WASM 消费证据见 [pooled-resume-order-audit.md](/Users/xcx0902/Documents/Github/florrio-world/reference/367f7f58/evidence/client-update/pooled-resume-order-audit.md)。原件 WASM 与绘制逻辑未修改。

本次已把变动的 transport、双向 reliable command、entity field/component/header、profile tag/version 和 codec 参数分入 `server/wire/protocol.hpp` 的具名命名空间；JS 诊断工具使用对应 `tools/client/protocol.mjs`，运行时偏移使用 `runtime-layout.mjs`。数据库装备操作 ID 作为独立内部常量保留原值，以维护历史 `equipment/1` 幂等指纹，wire ID 在应用边界映射。

Passkey 暂不实现：profile 如实发送 hasPasskey=false；空 challenge 请求正常定界、ACK，并通过原生 notice 告知暂不支持，不阻塞同批后续记录。高等级账户沿原客户端自带倒计时和 Skip 继续；已通过实际原生按钮点击验证。

原始调查、后续探针、浏览器报告、截图和测试日志均已归档到 `reference/367f7f58`，保留原相对目录结构；大文本无损 gzip。两个 archive inventory 记录原始身份，快照的 `evidence/integrity-manifest.json` 记录归档文件身份。旧快照和既有录像保持各自版本归属。

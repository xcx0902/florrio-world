# 2026-12-06 客户端变化与适配审计

应用已迁移到 build `8446a53529c8f53465a40f7f69c48cf565c97db0`。原始客户端、资源与分析证据保存在本目录，原 Wasm 未修改。连接编码、可靠命令、实体 wire 布局及诊断绑定均已迁移；协议变化归入共享版本定义和独立 wire 编码层。

本报告保留新旧差异；初始调查状态冻结在 `evidence/client-update/compatibility-report-initial.md`。最终可复核验收索引见仓库 `reports/client-update-2026-12-06.json`。

## 比较对象与方法

| 项目 | 迁移前基准 | 当前应用/新版快照 |
| --- | --- | --- |
| 目录 | `reference/2026-12-04` | `reference/2026-12-06` |
| build | `367f7f58cf1d58cdab9c5375804f83d84adb471f` | `8446a53529c8f53465a40f7f69c48cf565c97db0` |
| JS 字节数 | 129015 | 132767（+3752） |
| WASM 字节数 | 9835691 | 9922009（+86318） |
| Wasm imports | 362 | 362 |
| Wasm exports | 48 | 49 |
| Wasm defined functions | 6839 | 7270 |

新增 431 个 defined functions 是编译产物差异，不能直接解释成 431 个新增玩法函数。
新旧 JS/WASM 的完整 hash 见快照 [README](../README.md)、
[JS 接口差异](../evidence/client-update/js-compatibility.json) 和归档 manifest。

官方首页在 **2026-12-06 13:03:30（Asia/Shanghai）**返回本 build 的 versionHash
和 baseHref，已保留原始 HTML 及响应元数据。官方发布日期未知。比较基准是迁移前选中的 2026-12-04 原版 Wasm/JS 与冻结文档；当前
`reference/client-manifest.json`、`data/client.json` 已切换到 2026-12-06；
没有把其他重建项目或维基当作版本差异的基准。

REA 校验原 Wasm 有效；保存完整 WAT、函数内有界切片、静态 diff 与原 Wasm 探针。
结构近似匹配只用于寻找候选。46 个现有实体字段最终采用 decoder、组件 getter/constructor
和必要的 renderer consumer 交叉核对；时钟、坐标及 owner 字段另有专门证据。

## 可见内容与数值数据

| 内容 | 结果及适配含义 |
| --- | --- |
| 内置资源 | 266→266，无增加或删除；257 个不变，9 个本地化文件变化 |
| 地图与图形 | 29 个 TMJ、2 个 TSJ、135 个 SVG 全部逐字节相同 |
| 服务发现 | `m28n.json` 相同；仍需更新 JS 网络桥接及版本保护 |
| 花瓣/怪物/天赋工具导出 | 118/73/96 条，全部与 2026-12-04 逐字节相同 |
| Assembler | 仍为 `"nah dawg"` 占位字符串，不是合成配方 |
| Changelog | 英文和简中未更新，不能作为本次变更的完整说明 |

七种语言的原生 Passkey 提示新增“不要删除，否则无法登录”的警告。简中把 Passkey
改称“通行密钥”，Skip 倒计时增加“秒”；Compass 改名“罗盘”，两个卵的描述润色。
繁中闪电属性去掉错误的反斜杠。英文 petals/mobs/maps/talents 等玩法文本不变。
完整逐项 diff 和导出 provenance 见
[content-diff.md](../evidence/client-update/content-diff.md)、
[content-diff.json](../evidence/client-update/content-diff.json)、
[exports/provenance.json](../exports/provenance.json)。

这些结果支持保留现有 catalog、天赋和地图内容。它们不证明所有执行逻辑、隐藏规则或
官方服务端行为都未改变。等级/经验公式已通过本版原 Wasm 探针核对，覆盖 56 项基础属性、200 个 XP 阈值和 398 个边界。
本地化候选名称计数也不等于 wire type ID 或工具导出条目数。

## JS 接口与启动流程

JS 新增音频指纹（OfflineAudioContext）、硬件并发/内存、Intl locale 和 WebGL
renderer/扩展/能力/渲染 hash 采集，新增 `_florr_fingerprint_audio_done` 导出。
音频过程有异步完成和 3 秒超时路径。仅凭这些代码无法判断官方如何使用或执行风控。

| 接口 | 旧 | 新 |
| --- | --- | --- |
| WebSocket 构造桥 | 4553018 | 4591276 |
| WebSocket 关闭桥 | 4553771 | 4592029 |
| Wasm 函数表 export | `xg` | `yg` |
| 原工具：mobs/petals/talents/assembler | `bg/cg/dg/fg` | `Tf/Uf/Vf/Xf` |
| memory / constructors / malloc / free | `Nf/Of/Qf/Pf` | 相同 |

43 个已有命名导出重新绑定，另增音频完成导出（共 44 项变更）。旧 `_Util_GetAssemblerMatrix=fg` 的
写法在新版会指向音频回调，不能复用旧混淆名。新 JS 与新 Wasm 必须配套。

`tools/client/adapt.mjs` 已接受本版的精确 build/hash，并拒绝旧版及未知输入。两处
网络替换均只匹配一次，应用审计保存在
[js-compatibility.json](../evidence/client-update/js-compatibility.json)：

- XHR URL 前缀从 `var n=x(h),q=a+112,u=x(q);` 变成 `var n=x(h),q=a+112,t=x(q);`。
- WebSocket 转接必须在新桥 `4591276` 中、原客户端的 URL 主机校验前生效。

两处补丁已应用为派生 JS，原始文件保持不变。原客户端的渲染、弹层和按钮继续使用；
游客/Skip、原生 Passkey 注册、登录、重启、切号与错误重试已执行浏览器验证。

## 连接、可靠消息与命令

完整映射和函数内证据见
[protocol-report.md](../evidence/client-update/protocol-report.md)、
[protocol-summary.json](../evidence/client-update/protocol-summary.json)；
原 Wasm 执行样本见
[protocol-codec-samples.json](../evidence/client-update/protocol-codec-samples.json)。

| codec 项 | 迁移前值 | 当前值 |
| --- | ---: | ---: |
| multiplier | 128380 | 80392 |
| increment | 1365 | 497 |
| modulus | 2147483456 | 2147483580 |
| client TX initial | 3075803586 | 4164654662 |
| client RX initial | 2753352897 | 3842203973 |
| client permutation seed | 2108451519 | 3197302595 |
| server permutation seed | 2430902208 | 3519753284 |
| C→S rounds modulus | 11 | 7 |
| S→C rounds modulus | 1 | 3 |
| body key bytes | 5 | 5 |
| 原函数表 client/server slot | 1524/1525 | 1288/1289 |

保留 opcode 集合及排列保留顺序不变。256 字节 reliable key 已改变，
新 key 原始字节保存在 `protocol-new-reliable-key.hex`，SHA-256 为
`3ad99091cc392b92b3735ee5d9fcb1c8f463a27aae809744c8f83cf97442d5e7`。
原 Wasm 500 个探针样本中，476 个有效样本全部通过独立 BigInt 模型的输出及状态核对；
其中 440 个样本的输出与迁移前版本不同。其余样本是空帧或越界策略观察，不算成功 golden。

当前使用的客户端 reliable commands 和服务端 commands 均已定位。例：
input `2→97`、chat `74→81`、ready `45→96`、craft `44→52`、swap `42→0`、
client initialize `17→27`、fingerprint `100→61`；
server identity `92→45`、profile `24→48`、settings `22→35`、initialize `70→4`、
craft result `95→26`。完整表在机器报告中，不能用少量示例替代整表迁移。

特别注意 **server initialize `70→4`，客户端 initialize_reply 也为 `70→4`**：
新客户端在该默认分支中明确写入回复 4。可靠命令 ID、transport opcode 和实体 tag
是不同命名空间；不能因外层也有 opcode 4 而改写此结果。

Profile reader、gallery reader、reliable sender、physical receive 及 packet dispatcher
在保留全部小常量、load/store offset 和指令结构的归一化比较中一致；函数索引和静态地址变化。
没有发现需要扩展 profile version 12 或当前 inventory/progress/talent/gallery blob schema
的证据。相同指令结构不自动证明其所有间接表内容相同。

指纹请求仍是：opcode、varuint blob 长度及 bytes、打包 bool、ZigZag signed16 varuint、
f64 timestamp。新增采集改变 blob 生成和异步入队时机，没有新增外层字段。
`requests.hpp` 不需要仅因指纹更新而扩展 reader schema；需要更新命令号并核对已有消费边界。
可靠命令没有通用的单条 payload 长度，错误消费会使同批后续命令错位。

## 实体 wire 与运行时布局

[full-audit.md](../evidence/client-update/full-audit.md) 保存完整包与时钟证据，
[sparse-field-audit.json](../evidence/client-update/sparse-field-audit.json) 保存当前
`server/wire/protocol.hpp` 中全部 46 个 sparse 字段对应关系及切片索引。

| header / component | 迁移前值 | 当前值 |
| --- | ---: | ---: |
| header XOR | 68 | 87 |
| arriving | 2 | 8 |
| full | 1 | 64 |
| skip component list | 8 | 128 |
| component bitmask mode | 64 | 4 |
| radius component ID | 2 | 3 |
| transform component ID | 7 | 5 |
| radius+transform mask | 0x42 | 0x14 |
| component tag XOR | 1 | 1 |

最小 radius+transform 完整记录的 component delta tag 从 `03 04 01` 变成 `02 03 01`；
数据部分从：

~~~text
旧：u8 radiusFlags, f32 radius, f32 x, u32 parent, f32 y, u16 angle
新：u8 radiusFlags, f32 radius, u32 parent, f32 y, u16 angle, f32 x
~~~

两者都是 19 字节，因此只检查包长度无法发现错读。必须同步改完整投影及录制解码器。

部分容易混淆的 sparse 映射：

| 语义 | 旧字段 | 新字段 | 交叉证据 |
| --- | ---: | ---: | --- |
| transform X | 29 | 17 | getter、完整消费顺序、插值缓存 |
| transform Y | 31 | 15 | getter、完整消费顺序、插值缓存 |
| angle | 32 | 16 | 原 u16 消费与角度缓存 |
| camera X | 62 | 70 | renderer 首个轴插值；组件 offset 48→40 |
| camera Y | 68 | 75 | renderer 第二个轴插值；组件 offset 144→112 |
| Unix 秒数 | 83 | 53 | 三个独立 consumer；owner offset 7376→136 |
| 单调毫秒 | 85 | 52 | 原 DPS elapsed/1000 consumer；offset 7400→128 |
| petal owner | 43 | 82 | 原变换消费者 f452→f453；owner 指针136→148 |
| attached source | 44 | 81 | 原递归变换父指针148→136，控制相对坐标继承 |

组件顺序及许多内存 offset 也改变，例如 entity 的 style/health/radius/transform/petal/player
指针从 `80/72/64/84/68/76` 变为 `64/68/72/76/80/84`；
transform X/Y 从 `12/28` 变为 `40/24`；petal/mob 的 descriptor 与 flags、
loot 的 descriptor/count、recharge 和 view 内部字段同样重排。
因此不能仅更新协议 ID 或放宽 Wasm hash 后继续沿用 observer。

现有服务端使用的 radius/transform full schema 已验证。运行时 globals、ECS offsets、原生渲染 getter、45 种 Fly 组合及 Passkey UI 绑定也已提取并运行，见 `observer-runtime-layout.json`。
其他 full component schema 不用于服务端输出，录像工具遇到未经验证的完整布局会明确拒绝。

实际联调进一步确认 owner 与 attachment 在两个版本间交换语义。相同 offset 的分支形状曾给出错误候选；直接对照 world-transform f452/f453 后将 owner 定为82、attachment定为81。自由投射物和蛛网的世界坐标断言已通过。

## 已迁移的源码范围

以下范围已经迁移。版本参数统一存放在 `protocol/builds/*.json`；C++ 绑定由生成器产生，JS/Python 直接加载。投影通过 `entity_record.hpp` 自动排序和写 full 布局，可靠 XOR 统一由 `reliable.hpp` 完成。升级流程见 `protocol/README.md`。

| 层次 | 文件/范围 | 本次处理内容 |
| --- | --- | --- |
| 1 | `reference/client-manifest.json`、`data/client.json`、`web/index.html`、`server/app/startup.cpp` | 在协议迁移完成后统一切换目录、build、原文件 hash/长度及启动身份 |
| 1 | `tools/client/adapt.mjs` | 更新 build/hash guard、两处网络转接模式及桥 ID；保持原 Wasm 和原生 UI |
| 2 | `server/wire/protocol.hpp`、`tools/client/protocol.mjs` | 从共享 JSON 读取/生成 C→S/S→C 命令、header、component、46 个实体字段和 codec 参数 |
| 2 | `server/wire/codec.hpp` | 用原 Wasm golden 验证新参数及包装函数行为，覆盖连续状态和保留 opcode |
| 2 | `server/wire/identity.hpp` | 更换 256 字节 reliable key；保留可靠封装语义 |
| 2 | `server/wire/requests.hpp`、`server/app/session.cpp` | 核对全部新命令号、初始化往返和无通用长度的批处理边界；指纹外层 schema 可沿用 |
| 3 | `server/wire/projection.hpp`、`combat_projection.hpp`、`equipment_projection.hpp` | 调用独立 SparseEntity / FullGeometry 编码器；ID 变化不再要求手排差分字段 |
| 3 | `tools/recording/versions.py` 及录制解码 | 增加独立冻结的本 build `BuildSpec`；保留旧版本 keys/schema，不能覆写历史录制格式 |
| 4 | `tools/client/runtime-layout.mjs` | 新建本版 globals、ECS offset、getter/函数 ID、函数表、vtables 和 debugger 定位；保留旧版来源保护 |
| 4 | `tools/client/ocean-jungle-test.mjs`、`fly-render-audit.mjs` 等 | 更新脚本额外写死的 vtable/函数/内存地址，使用原客户端消费验证结果 |
| 5 | `tools/catalog/generate.py`、catalog provenance | 更新快照绑定并重跑生成校验；导出内容相同，无本次更新导致的数值表改动依据 |
| 5 | `tools/maps/compile_world.py` 及 Garden 包 | 更新来源、hash 和生成绑定；地图几何资源相同 |
| 5 | `tools/client/discovery.mjs` | 检查新的 build 绑定；内置 `m28n.json` 内容保持一致 |
| 5 | `tools/client/extract-level-stats.mjs`、`server/core/level_stats.hpp` | 重新定位并执行 XP/等级/基础属性探针，避免仅凭函数候选声明公式不变 |
| 6 | 协议 fixtures、docs、native tests、browser acceptance | 生成新原 Wasm goldens，跑完整客户端联机与录制回归 |

验收应至少包含：游客/Skip、初始化与 profile、地图及出生、移动/输入、花瓣槽位及 recharge、
普通怪物与多段怪物、投射物/蛛网、血量与时钟驱动效果、掉落拾取、合成/天赋、死亡继续、
切图和重连。使用原生界面观察消费结果，不新增覆盖画面。

## 已完成的验证与边界

- 原始 JS/WASM 的长度、SHA-256、官方 build 标识与来源已保存。
- REA/WABT 验证 Wasm 有效；imports/exports/sections 已独立读取。
- 266 个 embedded 资源可由原 Wasm 文件片段重建并逐字节验证。
- 原 Wasm 工具导出重复执行一致，四份结果与旧版逐字节相同。
- codec 476 个有效样本与独立模型一致；命令和 fingerprint framing 有原始指令证据。
- full radius/transform、两坐标和两时钟审计断言通过，46 个 sparse 字段已有静态证据清单。
- 当前应用 `npm run verify:reference` 通过，289 文件均指向 2026-12-06 build。

当前构建已完成服务端/JS/Python 迁移。验证结果与每个浏览器场景的实际报告索引统一记录在 `reports/client-update-2026-12-06.json`，初始失败报告保留，后续通过结果另存并注明来源。

当前仍不把本地联调视作官方服务端全玩法一致性证明。没有新增官方 Dec06 联机录像；历史录像继续使用各自 build 的 codec/opcode/schema。未知命令及未验证 full 布局保留明确的支持边界。

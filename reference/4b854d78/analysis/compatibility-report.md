# 8446a535 → 4b854d78 差异与适配检查

> 后续应用迁移与实际运行验收见[迁移报告](../../../reports/client-migration-4b854d78.md)。本文保留切换前的调查结论与候选状态。

线上采集到的新 build 为 `4b854d78ea869acd61008ade02181ecdd4f72866`，当前应用使用
`8446a53529c8f53465a40f7f69c48cf565c97db0`。新版已按当前目录结构完整归档；
通信协议、实体布局与函数绑定发生变化，后续切换需要同步适配。
本次完成的是原件归档、差异调查和版本命名迁移；应用仍选择 `8446a535`。

采集时间为 **2026-12-06 20:38:26（Asia/Shanghai）**，不代表官方发布日期。
官方首页成功响应、页面中的 build/baseHref 和实际脚本 URL 共同确定版本身份，见
[homepage-response.json](../evidence/client-update/homepage-response.json)、
[browser-observation.json](../evidence/client-update/browser-observation.json)、
[static-responses.json](../evidence/client-update/static-responses.json)。

## 原件、内容与启动

| 项目 | 当前应用 8446a535 | 新版 4b854d78 |
| --- | --- | --- |
| JS bytes | 132767 | 132766 |
| JS SHA-256 | `7a5545a5a0f5cbe56f62d7a4b74a1077a3d5ed2a5c5fc8de3b6cb69984af5018` | `065303d3261732b675886e5c435c662cc2ac10171f18a7e6c2edc358628fe6de` |
| Wasm bytes | 9922009 | 9888250 |
| Wasm SHA-256 | `939a7deaf140663c709800868710cceb4e168a6f8e602c131cbc440097a3fead` | `7d6966e957e9aab1ad1a084cac416002f1ec402a361933017fad4f2c6615203d` |
| Wasm types / defined functions / data segments | 182 / 7270 / 4975 | 183 / 7088 / 4304 |
| imports / exports | 362 / 49 | 362 / 49 |

266 个内置资源全部逐字节相同：29 个 TMJ、2 个 TSJ、135 个 SVG、99 个语言文本和
`m28n.json`。字体、五个 PNG 图标及原 PWA manifest 也相同。
四个原 Wasm 工具导出均重复执行一致，118 条花瓣、73 条怪物、96 条天赋以及 Assembler
占位字符串全部与基准相同。证据见 [artifact-comparison.json](artifact-comparison.json)、
[content-diff.json](../evidence/client-update/content-diff.json)、
[exports/provenance.json](../exports/provenance.json)。

因此，本次没有由资源或工具导出差异支持的地图几何、图鉴、天赋数值表修改项。
执行代码和官方服务端规则仍需独立核对；相同文本和导出结果不能证明全部玩法未变。

新原始 HTML、JS、Wasm 在隔离浏览器中成功初始化，显示原生登录界面，未报告 pageerror。
仅把资源请求用归档字节满足，其余网络请求阻止；没有原服账号或联机游戏。
见 [运行记录](../evidence/client-update/local-original-runtime.json) 和
[截图](../evidence/client-update/local-original-runtime.png)。此项只验证原件启动。

## JavaScript 与 Wasm 接口

| 接口 | 当前应用 | 新版 |
| --- | --- | --- |
| WebSocket construct / close | 4591276 / 4592029 | 4585302 / 4586055 |
| XHR URL 替换模式 | `var n=x(h),q=a+112,t=x(q);` | 相同，仍恰好一处 |
| memory / constructors / table | `Nf / Of / yg` | 相同 |
| malloc / free | `Qf / Pf` | `Pf / Qf` |
| mobs / petals / talents / assembler | `Tf / Uf / Vf / Xf` | `Yf / Zf / _f / ag` |

49 个 JS 直接 Wasm 绑定中，36 个目标改变，没有新增或删除命名绑定。
在相同混淆 import 名称下，93 个函数的实际签名改变，269 个签名和索引相同。
不能混用两版的 JS/Wasm 或原探针中的混淆名字。完整逐项接口见
[interface-comparison.json](interface-comparison.json)，JS 细节见 [js-report.md](js-report.md)。

当前 `tools/client/adapt.mjs` 已实测拒绝新 JS。将来需要更新精确的 build/bytes/SHA/path guard，
重新绑定 WebSocket 桥，并验证两处 URL 转接各匹配一次。原始 hostname 校验、消息队列、
内存分配流程与原生界面消费逻辑应保留。

音频、硬件、Intl 和 WebGL 指纹采集类别在基准版已经存在。
140 个内联桥的受限 AST 形状多重集合一致，其中 122 项唯一、18 项有重复候选；
没有本次新增采集类别的静态证据。此比较隐藏了部分外部回调身份，不能证明整体 JS 行为或
Wasm 调用映射等价，详见 JS 报告的限制。

## 协议和实体

协议调查的指令证据、运行样本及候选边界集中在 [protocol-report.md](protocol-report.md)。
原 Wasm codec 有 500 个探针样本，其中 476 个有效样本全部符合独立 BigInt 模型；
439 个有效样本的输出与基准版不同。空帧或边界观察不计作成功 golden。

| codec / 最小实体布局 | 当前应用 | 新版 |
| --- | ---: | ---: |
| multiplier | 80392 | 103612 |
| increment | 497 | 917 |
| modulus | 2147483580 | 2147483520 |
| client TX initial | 4164654662 | 299494786 |
| client RX initial | 3842203973 | 4272011393 |
| client permutation seed | 3197302595 | 3627110015 |
| server permutation seed | 3519753284 | 3949560704 |
| C→S / S→C round modulus | 7 / 3 | 7 / 3 |
| client / server 原函数表槽 | 1288 / 1289 | 1530 / 1531 |
| header XOR | 87 | 226 |
| arriving / full / skip components | 8 / 64 / 128 | 8 / 1 / 2 |
| component bitmask flag | 4 | 64 |
| extended header flag | 16 | 32 |
| radius / transform component ID | 3 / 5 | 1 / 4 |
| 最小 radius+transform mask | 20 | 9 |
| radius sparse field | 7 | 2 |
| X / Y / angle sparse field | 17 / 15 / 16 | 20 / 21 / 22 |

最小完整几何记录中的 transform 消费顺序从 `parent, Y, angle, X` 改为
`parent, X, Y, angle`。radius 数据顺序仍为 `u8 flags, f32 radius`。
整个几何数据长度仍是 19 字节，检查长度相等不能发现轴顺序错读。
可靠 key、命令编号、sparse 字段和新增/其他完整组件支持范围应以协议报告中的确证表为准；
候选分支不能直接写入生产定义。

新的 256 字节 reliable key 已从原函数使用的静态地址提取，地址由 `4411216` 变为 `443728`，
新 SHA-256 为 `d5bf6ddc6eafae6d5bad584060c84914366b5e2a9a98d2e1a34b5a797ca428b9`，
原始字节见 [protocol-new-reliable-key.hex](../evidence/client-update/protocol-new-reliable-key.hex)。

27 个 C→S 命令已有原写入指令定位，例如 input `97→7`、chat `81→9`、ready `96→73`、
craft `52→94`、initialize `27→93`、initialize_reply `4→18`、fingerprint `61→44`。
`reset_talents` 仍有歧义。S→C 的 profile `48→39`、initialize `4→18`、warp_end `62→14`、
passkey_failed `50→61` 已复核；其余 11 个分支保留候选。完整位置、状态和限制见
[protocol-summary.json](../evidence/client-update/protocol-summary.json)。这些结果尚未通过完整命令运行验收。

Profile version 12、inventory count 1190、progress 142 bytes 的 reader 结构在受限归一化后一致；
指纹序列化尾部未发现外层字段增加，命令变为 44。此处比较忽略重定位地址和部分调用编号，
不能取代引用数据、间接调用、整份 profile 或可靠批处理的运行验证。
其余 sparse 语义字段、slot_petals/status_labels、owner/attachment、两个时钟候选、
全部 compound full masks 及运行时 globals/ECS/vtable 的完整迁移仍需复核。

## 需要修改和验证的位置

| 范围 | 适配工作 |
| --- | --- |
| `protocol/builds/<新build前缀>.json` | 在复核完成后增加独立新定义：codec、reliable key、双向命令、header/components、字段和 fullGeometry。旧 build 保持冻结。 |
| `tools/protocol/generate.mjs` → `server/wire/protocol.hpp` | 从新 spec 生成 C++，运行 `protocol:check`；JS/Python 共用同一版本事实。 |
| `server/wire/codec.hpp`、`identity.hpp`、`reliable.hpp` | 用新原 Wasm golden 检验状态推进、保留 opcode、可靠 XOR 和批处理边界。 |
| `server/wire/requests.hpp`、`server/app/session.cpp` | 核对全部双向命令及各 payload，尤其初始化往返、profile、指纹；可靠命令没有通用单条 payload 长度。 |
| `server/wire/entity_record.hpp` 及各 `*projection.hpp` | 配置新字段/组件和完整几何顺序，验证 sparse 排序、坐标、时钟、归属、附件、掉落及 recharge 的客户端实际消费。 |
| `tools/recording/versions.py`、`entities.py` | 注册新 build 并补全经验证的 full/sparse 读法；当前录制及旧 keys/schema 继续按原 build 解码。 |
| `tools/client/adapt.mjs`、`tests/client-adapter.test.mjs` | 更新严格输入身份、网络桥和 JS 混淆变量绑定；保留原件和原生显示流程。 |
| `tools/client/runtime-layout.mjs`、`native-ui.mjs`、各种 observer/probe | 重新定位 globals、ECS offsets、函数/vtable/函数表槽、allocator 与原生 UI getter。导出名和内存偏移不能复用。 |
| `tools/client/codec-probe.mjs`、`extract-level-stats.mjs` | 更新函数定位与来源，再执行新 Wasm；XP 函数静态结构相同仍需新原件运行验证。 |
| `reference/client-manifest.json`、`data/client.json`、`web/index.html`、启动身份检查 | 仅在协议、运行时和浏览器验收通过后一起切换 build 和原件 hash。 |
| catalog、地图、discovery 的生成绑定及来源 | 资源与导出内容相同，保留内容；将来切换需更新来源/哈希并重新执行一致性检查。 |
| fixtures、docs 和原客户端验收 | 生成新版本样本，覆盖游客/Skip、初始化/profile、移动、装备/recharge、投射物/蛛网、拾取、制作/天赋、死亡、切图与重连。 |

本次调查期间，原工作区还在独立更新 slot petal/full-record 支持。最终应以磁盘上的基准 spec
为准，不能用早期报告的字段或 acceptedMasks 数量覆盖这些改动。尚未完成的新 full 组件和 observer
定位列在协议报告中；本次没有声明新版已完成游戏联调。

## 旧版本目录迁移

| 原目录 | 新目录 | 完整 build |
| --- | --- | --- |
| `reference/2026-11-30` | `reference/b7216fcf` | `b7216fcfdce20df7d438dec9bec4a7284e66f6f3` |
| `reference/2026-12-04` | `reference/367f7f58` | `367f7f58cf1d58cdab9c5375804f83d84adb471f` |
| `reference/2026-12-06` | `reference/8446a535` | `8446a53529c8f53465a40f7f69c48cf565c97db0` |

`protocol/builds/` 同步改用上述 build 前缀；JS/Python 加载器和 C++ 生成器已更新，历史日期别名
绑定完整 hash，避免同一天出现多个 build 时被覆盖。日期继续作为观测元数据保留。
维护中的源码、文档、清单、生成来源和复现脚本已同步路径；原始响应、录制和历史证据内的路径字符串
保留原样，通过 [build-directory-map.json](../../build-directory-map.json) 解析。维护文件迁移前后的 hash
以及重新计算的清单也记录在映射中。

## 验证结果与边界

新版原件由官方公开 build 地址下载，WABT 验证为 valid。REA 完整成功证据 ID 为
`ev_d585dd003a91bf8a712bea0e021c04e82432a166d4482ecbb44757da49aec664`；
对应 gzip 同时保存完整 WAT、接口和工具身份。所有 266 个资源可由原 Wasm 文件片段重建。
新快照的独立清单和全目录 inventory 由 `evidence/client-update/archive.py` 校验。

当前应用的资源检查 289 文件通过；最终 unit 31 项、recording 69 项通过，协议生成检查通过。
catalog/behaviors 校验、29 张地图和 Garden 重编、地图测试及旧归档完整性核对通过。
旧归档的历史 inventory 和验证 inventory 共 1909 项，integrity 清单 1963 项全部核对通过。

完整原生回归已构建成功，24 项中 19 项通过、5 项失败：`world_world_session`、`world_combat`、
`world_recording_combat`、`world_ocean_jungle_behavior`、`world_sewers_behavior`，其中两个发生 SegFault。
见 [workspace-native-regression.json](../evidence/client-update/workspace-native-regression.json)
和同目录日志。执行期间共享工作区存在独立的战斗代码修改；这里保留观测结果，不对失败原因作归因，
也不把该回归计为验收通过。所有这些测试仍使用当前 `8446a535` 应用。

本次没有执行新版与本地服务端的完整联机验收，也没有观察官方服务端玩法。
未验证的协议分支、full 布局、函数/内存地址及运行时行为均是后续切版的明确待办。

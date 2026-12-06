# 00 · 当前版本、证据基线和缺口

## 0.1 当前固定输入

当前应用使用 2026-12-06（Asia/Shanghai）线上观察到的 build `4b854d78ea869acd61008ade02181ecdd4f72866`。观察日期不代表官方发布日期。`b7216fcf`、`367f7f58`、`8446a535` 的历史快照和旧录像保持独立版本。

| 输入 | 可确认事实 | 使用边界 |
| --- | --- | --- |
| [原件清单](../reference/client-manifest.json) | 当前快照 [reference/4b854d78](../reference/4b854d78/README.md)；JS 132,766 bytes，WASM 9,888,250 bytes；289 项应用清单有大小与 SHA-256 | 本次公开首页另存为 index.remote.html；观察时间不代表发布日期 |
| [静态结构](../reference/4b854d78/analysis/wasm-layout.json) | WASM v1，362 imports，7,088 个内部函数；完整 WAT 无损 gzip 归档 | stripped WASM 的函数号和地址只适用于对应哈希；WAT 不是作者源码 |
| [嵌入资源](../reference/4b854d78/analysis/embedded-files.json) | 266 个内嵌文件，包括 29 份地图；与上一版逐字节相同 | 存在不代表线上已启用；历史及占位资源保留 |
| [原件目录导出](../reference/4b854d78/exports/provenance.json) | 118 petals、73 mobs、96 talents，三份 JSONL 与上一版逐字节相同；应用仍登记 83 个非调试 mob ID | 导出不自动证明服务器结算、稀有度继承或合法获取方式 |
| 地图与等级 | 29 份地图、41 条传送引用；56 项基础属性、200 个 XP 阈值和 398 个边界已用本版原件核验 | 不能扩展成所有玩法或隐藏服务端参数没有变化 |
| [版本比较与迁移](../reports/client-migration-4b854d78.md) | codec、可靠 key、双向命令、47 个实体字段与 full 几何顺序已迁移；profile 保持 v12；新增恢复内容在协议登记中分级记录 | 未使用字段和其他 full component schema 保留明确边界 |
| [证据归档索引](../reference/4b854d78/evidence/archive-inventory.json) | 新原件沿用旧快照结构；比较、候选和失败分析保留原相对目录，部分大文件 gzip | 候选表不能覆盖最终消费者核对；字段与组件采用本版消费者映射 |

版本事实唯一入口为 `protocol/builds/*.json`，由 `data/client.json.build` 选择。C++ 使用生成的 `server/wire/protocol.hpp`，浏览器工具与录像工具分别通过 JS/Python facade 加载同一来源；升级步骤见 [协议版本层](../protocol/README.md)。只读诊断的内部地址使用 `tools/client/runtime-layout.mjs`。可靠 command、transport opcode、entity field/component 和 profile tag 属于不同命名空间。

## 0.2 原件对接边界

原版 WASM 和原生 UI 保持不变，运行 JS 仅在已审计的 XHR 和 WebSocket 两处构造桥改写本地 URL。当前 WebSocket 构造桥为 ASM_CONST `4585302`；这是 JS/WASM 桥位置，不是网络 opcode。`localhost` 是原件允许的主机名，直接使用 `127.0.0.1` 不会进入正常游戏入口。

本次 profile 维持 version 12，progress 后四个 packed bool 仍共用一个字节。hasPasskey 反映实际本地凭据状态。原生 Passkey 注册、登录、持久化、重启、切号和错误重试通过本地原 UI 接入，详见 [认证协议](../docs/protocol/passkeys.md)；访客继续使用原件倒计时与 Skip。

本地服务已经实现的玩法范围见 [README](../README.md) 与 [实施记录](08-execution-backlog.md)。本地真实浏览器验证证明当前服务与原件消费者的兼容性，不证明官方服务端算法。当前版本的实际验证状态以 [迁移报告 JSON](../reports/client-migration-4b854d78.json) 为准；该报告只统计本 build 的实际执行结果；历史验收仍归属原 build。

## 0.3 证据优先级和分类

不确定的玩法先查当前原始 WASM 提取物，再查 `reference/wiki/en`，最后查 `reference/wiki/zh`。不使用标为过时或非 florr.io 本体的维基内容；`data/local/recording` 的录制画面及 WebSocket 帧也是权威调查输入。相邻项目只可作为实现参考。

证据分类为 OFFICIAL-LIVE（线上运行时）、CLIENT-STATIC（指定哈希原件）、CLIENT-RUNTIME（隔离本地原件执行）、WIKI-CANDIDATE（社区线索）、HYPOTHESIS（推断）、LOCAL-CHOICE（工程或暂定复刻参数）。分类与置信度分开；tooltip 只能证明客户端显示值，不能单独证明结算。

规则至少记录 build、subject、field、value、unit、evidenceKind、source（路径、偏移／函数／case）、consumer、status、contradictions、verificationCases。缺失值保留 unknown，不填 0；工程 tick、AOI 距离、容差、随机种子不能标为官方常量。有冲突时保留各版本及其时间范围。

## 0.4 后续仍需采集

| 范围 | 下一步最小证据 |
| --- | --- |
| 官方服务器行为 | 独立采集移动、碰撞、战斗、生态与奖励的控制变量记录，校准本地规则 |
| 数据继承和缺省值 | 按 rarity 追踪原件消费者，区别 absent、false、0、{} |
| 经济 | 官方制作概率、损耗、保底和特殊配方；Assembler 导出仍只有占位文本 |
| 地图和生命 | 检查点次数、救援保护、附属实例；Pyramid 无嵌入 TMJ，动态布局未恢复 |
| 多人和特殊系统 | 队伍、NPC、公会、挑战、Hel、Rift 等完整请求与状态边界 |
| 认证 | 本地 Passkey 已实现；官方账户、跨服务迁移和官方认证后端的完整规则仍需独立证据 |

每次采集记录 build、初始档案、操作与相对时间、HTTP/WS 方向及包长、屏幕、原件读取位置、预期副作用和结束条件。官方账户与本地 fixture 隔离，不将真实凭据加入仓库。

原始 2026-11-30 立项调查说明完整保存在 [历史文档](../reference/367f7f58/evidence/client-update/baseline-docs/goals/00-current-version-and-evidence.md)，其中“未恢复握手／不可玩”等表述属于当时状态。维基冲突见 [研究附件](research/wiki-rules-and-gaps.md) 与 [来源登记](../reference/wiki-sources.json)。

本次更新前 `8446a535` 的当前版本说明另存于[迁移基线文档](../reference/4b854d78/evidence/migration/baseline-docs/goals/00-current-version-and-evidence.md)；更早 `367f7f58` 的说明见[12-04 基线文档](../reference/8446a535/evidence/client-update/baseline-docs/goals/00-current-version-and-evidence.md)。

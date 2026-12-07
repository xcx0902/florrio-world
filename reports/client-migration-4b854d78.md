# 8446a535 → 4b854d78 应用迁移

当前应用已迁移到 `4b854d78ea869acd61008ade02181ecdd4f72866`，原件保存在
[`reference/4b854d78`](../reference/4b854d78/README.md)。修复后的原客户端完整浏览器回归
43/43 通过，昵称 HUD、经济、天赋、表情、穿戴与认证专项均通过；
详见[机器可读报告](client-migration-4b854d78.json)。

本次沿用 2026-12-06 20:38:26（Asia/Shanghai）采集的新原件，观察时间不代表官方发布日期。
此前的[差异调查](../reference/4b854d78/analysis/compatibility-report.md)记录的是切换前状态。

## 适配范围

- 更新应用清单、页面 build 和 `data/client.json`，289 个清单文件逐项校验。
- 按新原件更新帧 codec、可靠消息 key、28 个 C→S 命令和 15 个现有 S→C 命令；
  协议定义保存在 [`protocol/builds/4b854d78.json`](../protocol/builds/4b854d78.json)，
  C++ 绑定由该定义生成。
- 更新 47 个实体字段、21 个有名称的组件、实体 header 与 full 几何布局。
  新版 full 几何读取顺序为 flags、radius、parent、x、y、angle，投射物类型改读 varuint。
- 快照实体终止符后的跳过区由 1 字节变为 2 字节，且不计入 blockBytes。
  发送端和录像解码按 build 处理，旧版定义保持原样。
- 更新 JS 构造桥、Wasm 导出和只读运行时诊断布局；游戏显示和输入仍由原客户端执行。
- 内容目录及地图改用所选 build 的原件来源。266 个内嵌资源及花瓣、怪物、天赋导出与上一版一致。

历史目录已按 build 前 8 字符更名：`2026-11-30 → b7216fcf`、`2026-12-04 → 367f7f58`、
`2026-12-06 → 8446a535`，协议版本文件及引用路径同步更新，历史原件和规格字节保持不变。
完整对应关系见 [build-directory-map.json](../reference/build-directory-map.json)。

## 协议补录

本版补齐此前遗漏的 initialize blob 与 craft_result 载荷格式，并以原件执行验证现有
15 个 S→C 消费边界和完整 v12 profile。未实现的 dispatcher 分支与组件以独立清单记录，
区分已确认读取格式和仍不透明的语义。[消费者清单](../protocol/inventory/4b854d78.md)
包含 38 个分支，其中 15 个已实现、15 个读取边界已知、8 个仍不透明；
[组件清单](../docs/protocol/entity-components.json)记录全部 30 个组件，其中 9 个保留数字编号，
`marker` 仅为结构名称。协议执行探针覆盖完整 v12 profile、60 组边界样本、303 条连续命令。

## 运行验证中发现并修复的问题

最初映射把两个同为单字节的消费者混淆。正确的 `mob_state` 为 field36/component9，
`web_flags` 为 field55/component14。错误映射导致普通怪物显示为蛛网，并使附着物渲染
在缺少怪物状态表时循环。修复通过原件调用路径、现场堆栈和 Training Grounds 全流程验证；
见[现场证据](../reference/4b854d78/evidence/migration/runtime-render-hang.json)。
这个依赖在旧 build 中已存在，不能将适配错误描述为官方新增协议。

尾部命令错位的首个异常、原版函数局部变量与新旧读取指令保存在
[snapshot-command-trap.json](../reference/4b854d78/evidence/migration/snapshot-command-trap.json)。
修复后 Garden 全流程、原版闪电效果与传送动画均已通过；经济操作和刷新持久化通过，原客户端错误为空。
单元测试 38/38、录像分析 77/77、地图 11/11、录制器 5/5 已通过。
原生测试合并验收为 25/25：完整运行通过 24 项，随后仅修正 wire 测试中昵称与备用字符串
顺序的 golden，剩余 `world_wire` 专项通过，两次运行间没有生产代码变更。
用户补充的左上角昵称问题同样来自新版消费者变化：旧 HUD 从名字组件 `+12` 读取主名，
新 HUD 改读 `+24`。当前别名已修正为 `name=54`、`name_metadata=53`，不修改原版回退逻辑，
专项验收限定昵称实际绘制在左上角，已验证首次命名与重新打开后进入游戏均显示正确昵称。
修复前后的原版像素与消费指令保存在
[nickname-hud.json](../reference/4b854d78/evidence/migration/nickname-hud.json)，
包括[修复前](../reference/4b854d78/evidence/migration/nickname-hud-before.png)、
[修复后](../reference/4b854d78/evidence/migration/nickname-hud-after.png)及
[重新进入](../reference/4b854d78/evidence/migration/nickname-hud-restored.png)截图。

独立实体审计核验了 47 个命名字段、43 个 getter 绑定、4 个内联字段、8 对读取 helper
和 30 段有界消费者，未发现其他生产映射异常。每项证据明确记录推断依据与覆盖范围，
见 [entity-semantic-audit.json](../reference/4b854d78/evidence/migration/entity-semantic-audit.json)。
flags 的完整业务位、备用字符串的完整意义及 9 个未命名组件仍保留原有未知边界。

## 证据与版本边界

迁移前原生基线为 25/25，见
[`baseline-native.json`](../reference/4b854d78/evidence/migration/baseline-native.json)。
迁移前 `8446a535` 的协议文档、测试元数据和当前版本说明保存在
[`baseline-docs`](../reference/4b854d78/evidence/migration/baseline-docs/preservation.json)。
历史协议定义、原始 JS/Wasm 和录像保留其 build 身份。
三份历史规格与四组原始 JS/Wasm 的 11 项字节身份已复核；
最终日志与紧凑报告保存在 [validation](../reference/4b854d78/evidence/migration/validation/)。
浏览器原始报告内的 release 状态是运行开始时的快照，验收状态以当前协议索引与迁移报告为准。

本地原件验收证明已实现服务与该客户端消费者兼容；未恢复的社交、NPC、特殊模式和
官方服务端数值仍保持原有边界，不能由本次版本迁移推定已经实现。

# 2026-12-06 客户端迁移验收

当前应用已切换至 build `8446a53529c8f53465a40f7f69c48cf565c97db0`，原件按现有目录结构保存在 [reference/2026-12-06](../reference/2026-12-06/README.md)。本次覆盖现有应用功能、原客户端网络适配、服务端 wire、运行时诊断和录像工具。机器验收索引见 [JSON](client-update-2026-12-06.json)，逐项原件比较见 [兼容性报告](../reference/2026-12-06/analysis/compatibility-report.md)。

官方首页观测时间为 2026-12-06 13:03:30（Asia/Shanghai）；官方发布日期未知。上一应用 build 为 `367f7f58cf1d58cdab9c5375804f83d84adb471f`。

## 版本变化与移植结果

| 范围 | 变化及处理 |
| --- | --- |
| 原件与启动 | 新 JS/Wasm 配套切换，应用资源清单 289 项；原文件保持原始字节。派生 JS 仅修改已审计的 XHR/WebSocket 两处本地 URL 转接，保留原 UI 和绘制 |
| JS 桥与导出 | WebSocket 桥变为 `4591276`，函数表变为 `yg`；重新定位工具导出和原生 observer。原 JS 新增硬件、WebGL 和异步音频指纹，可靠消息的外层字段边界保持已核对的形式 |
| 双向通信 | 更新 codec 状态/参数、可靠 XOR key、双向 command、实体 header/component、46 个使用中的 sparse 字段和 full 几何成员顺序；profile 维持 v12 |
| 实体语义 | 新版 owner 为 82，attachment 为 81；由原 world-transform 消费者确认。公共编码器按 ID 排序，投射物和 Web 的语义调用保持稳定 |
| 内容与地图 | 118 petals、73 原件 mobs、96 talents 导出与 12-04 逐字节相同；29 地图、41 条传送引用保持已核对的内容。更新来源绑定，不据此推断所有官方逻辑都不变 |
| 等级与显示 | 使用本版原 Wasm 验证 56 项基础属性、200 个 XP 阈值、398 个边界；迁移 ECS/renderer/face/Passkey 内存布局及原生观察工具 |
| 文本 | 七种语言补充 Passkey 保留提示；简中改称“通行密钥”、调整倒计时与部分说明。逐项差异保存在快照中 |

实际联调还修复了转场时 pending projection 未及时回收的问题：当前 epoch 的合法物理 world receipt 独立于授权 receipt floor 回收窗口，避免 32 帧后阻塞。新增 64 个回执的原生回归覆盖这一场景。

## 独立协议实现

[protocol/builds/](../protocol/builds/) 是所有已确认版本事实的唯一来源，`data/client.json.build` 选择当前应用版本。完整升级流程和调用边界见 [protocol/README.md](../protocol/README.md)。

- C++ 的 `server/wire/protocol.hpp` 由生成器产生；JS 和 Python 从同一 JSON 加载不可变视图。
- `server/wire/entity_record.hpp` 集中处理 sparse 字段排序、差分 tag、header 和 full geometry 顺序；投影 helper 按语义提供字段。
- `server/wire/reliable.hpp` 集中处理双向可靠 XOR；消息 payload reader/writer 留在 wire 层，profile/equipment/talent 固定宽度来自版本定义。
- npm 与 CMake 构建检查生成绑定和选中 build，避免版本定义变化后继续使用旧代码。独立源码导出包含协议目录。

后续编号、密钥、codec 参数和已支持布局的顺序变化只需新增版本定义并生成绑定。出现新的 payload 类型或组件语义时，在协议层补充经过原件验证的实现；上层继续调用语义接口。本次所有确认的协议差异也保存在验收 JSON 的 `protocol.confirmedChanges` 中。

## 录像与审计工具

录像工具按连接的 build 选择 codec、opcode、可靠 key 和实体 schema，注册了 2026-11-30、2026-12-04、2026-12-06 三个版本。缺失握手时须显式指定 build，未知命令保留剩余 opaque tail 后停止；本版 full 解码仅接受已核验的 radius+transform `0x14` 布局。

35 个 audit 脚本已整理至 [tools/recording/audit/](../tools/recording/audit/)，文件名移除 `_audit` 后缀，引用、导入和 CLI 入口均已更新。历史专用审计保留所属 build。迁移清单和前后哈希见 [recording-migration.json](../reference/2026-12-06/evidence/client-update/recording-migration.json)。

## 实际验收

| 检查 | 结果 |
| --- | --- |
| 原件清单 | 289/289，原 JS/Wasm hash 一致 |
| Node 单元测试 | 31/31，含协议共享源/生成绑定/schema 的 10 项测试 |
| 干净源码导出、原生构建及 CTest | 24/24，启动 build 与当前应用一致 |
| 录像分析 | 62/62；三版各 476 个合法原 Wasm codec 样本，共 1428 组逐字节及状态核对 |
| 录制扩展 | 5/5 |
| 地图 | 4 + 7 = 11/11；原浏览器启用静态传送边 21/21 |
| audit 入口 | 35 模块导入、70 个直接/模块 help 入口通过 |
| 历史录制 bounded smoke | Garden / Desert / Sewers 各前 8000 行，解析 1631 / 2009 / 1845 个 world snapshot，均无解码错误 |
| 原浏览器场景 | 42/42 的最新逐场景结果；涵盖启动、输入、战斗、原生效果、掉落、死亡、八图、传送、重连、检查点、救援与 gallery |
| 专用原界面联调 | faces、wearables、经济、天赋、名称、Passkey；另有 Ocean/Jungle 投射物与 45 种 Fly 渲染组合 |
| 生成物 | protocol、catalog、behaviors 检查通过 |

42/42 是完整初测与针对性复测的汇总，**不是一次连续全通过的 suite**。初测 27 通过、15 失败的报告与后续中间失败均保留；索引逐场景指向其最新实际结果。Dandelion、Shovel、中毒、掉落等夹具按实际模拟激活/退场时间推进时钟，长距离转移后等待相机稳定再输入，保留原生 Canvas 和状态断言。

验收原文、失败报告及关键截图共 75 个文件冻结于快照的 [validation/](../reference/2026-12-06/evidence/client-update/validation/)，路径和 SHA-256 均记录在顶层 JSON。五个专用功能工具的原报告格式未含 buildHash，本次已在当前客户端复跑，归属依据如实记录为本次运行上下文，没有补写原报告字段。Passkey 报告本身包含当前 build。

本次未取得官方 12-06 gameplay 录包；本版依据原件静态证据、原 Wasm 执行样本和本地原客户端联调验收。未知命令、其他 full component schema、官方服务端全玩法和外部账户/支付后端不由这些本地测试证明。

## 复查入口

```sh
npm run protocol:check
npm run verify:reference
npm run test:unit
npm run test:recording
npm run test:wire
python3 reference/2026-12-06/evidence/client-update/archive.py
```

原件差异与有界逆向审计的复跑方式见 [快照 README](../reference/2026-12-06/README.md)。`assemble-validation.py` 依据保留的实际报告重建验收索引，`archive.py --write` 在证据更新后刷新归档清单，普通 `archive.py` 只校验。

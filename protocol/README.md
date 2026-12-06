# 客户端协议版本层

`builds/*.json` 是 codec、可靠消息密钥、命令号、实体字段、组件/header、profile 固定宽度及完整几何布局的唯一版本定义。`data/client.json` 的 `build` 选择应用版本；录像解码按每段连接的 build 选择，不跟随应用版本猜测。

| 调用方 | 独立实现 | 版本事实来源 |
| --- | --- | --- |
| C++ 服务端 | `server/wire/` | 由 `tools/protocol/generate.mjs` 生成 `protocol.hpp` |
| JS 适配器与诊断 | `tools/client/protocol.mjs` | `tools/protocol/spec.mjs` 加载并验证 JSON |
| Python 录像解码 | `tools/recording/versions.py` | 同一 JSON 的不可变 `BuildSpec` 视图 |

目前注册 2026-11-30、2026-12-04、2026-12-06 三个 build。服务端仅接受应用选中的 build；旧版本仍用于历史录像。每个物理 WebSocket 都有独立 codec 状态。缺失握手的录像需要显式指定 build，未知命令没有可猜测的通用长度，解码器保留剩余 opaque tail 后停止。

## 业务调用边界

应用通过 `server/wire/` 的语义 helper 生成或读取消息。游戏模拟层不包含协议头文件。

`SparseEntity` 在 `entity_record.hpp` 中统一处理字段排序、差分 tag、头部和终止符。投影 helper 按名称提供字段，不假设 ID 的大小关系。`FullGeometry` 的成员顺序由版本定义驱动。可靠消息的双向 XOR 统一由 `reliable.hpp` 实现，profile/equipment/talent 宽度来自版本定义。

本次的实际例子是 owner 与 attachment：2026-12-04 为 owner43/attachment44，新版为 owner82/attachment81。原 Wasm 的空间继承指针也从 entity+148 变到+136。修正版本定义后，公共编码器自动调整字段顺序，投射物和蛛网的调用处继续使用相同语义 helper。

各消息的专用 payload 逻辑仍位于 `server/wire/`，其边界模式同时记录在版本 JSON 中供录像读取。JSON 无法代替对新 wire 语义的原件验证：如果未来出现新 payload 类型或组件 schema，应在这一层增加有界实现和原件样本，应用与模拟继续调用语义接口。历史复杂 full 读取器保留明确的 build 分支；2026-12-06 只接受已经核对的 radius+transform 完整布局 `0x14`，不会套用旧版其他 full schema。

## 升级步骤

1. 归档新原件，提取 codec、密钥、命令、字段类型、消费者语义、header/components 和 full 顺序。以原 Wasm 执行样本与有界指令证据确认，不按相似内存 offset 猜测。
2. 新增 `builds/YYYY-MM-DD.json`，保留旧文件。更新 `data/client.json` 选择，执行 `npm run protocol:generate`。JS/Python 自动读取新定义，C++ 绑定由生成器更新。
3. 若 payload 或组件语义变化，在 `server/wire/` 和录像的对应有界读取器中实现；保持上层 helper 的语义。原件的 JS 网络桥和运行时 observer 布局分别由 `tools/client/adapt.mjs`、`runtime-layout.mjs` 管理，并按新原件重新确认。
4. 运行 `npm run protocol:check`、`npm run test:unit`、`npm run test:recording`、`npm run test:wire`，再用原客户端做实际浏览器联调。生成文件过期、重复编号、错误组件 mask、非法字段类型或密钥 hash 不符都应使检查失败。

`npm run build` 和直接 CMake 构建都会检查选中版本与生成绑定。没有 Node 的原生构建仍校验选中 build 及源 JSON 的 SHA-256；安装了 Node 时还核对全部 schema 和生成文件的完整内容。独立源码导出包含本目录。

新旧原件样本和逐项协议差异在 `reference/2026-12-06/evidence/client-update/`；本次验收索引见 `reports/client-update-2026-12-06.json`。这些材料中的旧候选匹配不覆盖经过消费者核对的最终版本定义。

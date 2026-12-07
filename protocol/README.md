# 客户端协议版本层

`builds/*.json` 是 codec、可靠消息密钥、命令号、实体字段、组件/header、profile 固定宽度及完整几何布局的唯一版本定义。`data/client.json` 的 `build` 选择应用版本；录像解码按每段连接的 build 选择，不跟随应用版本猜测。

| 调用方 | 独立实现 | 版本事实来源 |
| --- | --- | --- |
| C++ 服务端 | `server/wire/` | 由 `tools/protocol/generate.mjs` 生成 `protocol.hpp` |
| JS 适配器与诊断 | `tools/client/protocol.mjs` | `tools/protocol/spec.mjs` 加载并验证 JSON |
| Python 录像解码 | `tools/recording/versions.py` | 同一 JSON 的不可变 `BuildSpec` 视图 |

版本文件以完整 build hash 的前 8 个小写十六进制字符命名，与 `reference/<build前缀>/` 对应；`snapshotDate` 只记录观测日期，同一天可以有多个 build。当前注册 `b7216fcf`、`367f7f58`、`8446a535`、`4b854d78` 四个 build，应用选择 `4b854d78`。服务端仅接受应用选中的 build；旧版本仍用于历史录像。每个物理 WebSocket 都有独立 codec 状态。缺失握手的录像需要显式指定 build，未知命令没有可猜测的通用长度，解码器保留剩余 opaque tail 后停止。

## 业务调用边界

应用通过 `server/wire/` 的语义 helper 生成或读取消息。游戏模拟层不包含协议头文件。

`SparseEntity` 在 `entity_record.hpp` 中统一处理字段排序、差分 tag、头部和终止符。投影 helper 按名称提供字段，不假设 ID 的大小关系。`FullGeometry` 的成员顺序由版本定义驱动。可靠消息的双向 XOR 统一由 `reliable.hpp` 实现，profile/equipment/talent 宽度来自版本定义。

本次的实际例子是 owner 与 attachment：`8446a535` 为 owner82/attachment81，`4b854d78` 为 owner102/attachment101。原 Wasm 的空间继承指针也从 entity+136 变到+144。修正版本定义后，公共编码器自动调整字段顺序，投射物和蛛网的调用处继续使用相同语义 helper。

字符串槽位也需要按实际消费者映射。旧HUD主名称读取 name组件+12，新 `f2346` 改读+24，因此新版 `name=54`、`name_metadata=53`。仅按相同存储offset匹配会把永久昵称送到备用槽位，使左上角落入 `Player #2` 空名回退。原件对照与HUD显示验证见 `reference/4b854d78/evidence/migration/nickname-hud.json`。

快照实体终止符后的跳过长度由 `transport.snapshot_trailer_bytes` 控制。新 `4b854d78` 为2字节，历史三个版本缺省为1字节；缺省只在规格加载和绑定生成时补充，不重写历史 JSON。这些字节位于 `blockBytes` 之外，必须在读取嵌入命令前跳过。原 `f1554` 的 `reader.offset = local1 + 1` 已变为 `f1437` 的 `local1 + 2`，精确指令和实机错位证据见 `reference/4b854d78/evidence/migration/snapshot-command-trap.json`。

各消息的专用 payload 逻辑仍位于 `server/wire/`，其边界模式同时记录在版本 JSON 中供录像读取。JSON 无法代替对新 wire 语义的原件验证：如果未来出现新 payload 类型或组件 schema，应在这一层增加有界实现和原件样本，应用与模拟继续调用语义接口。历史复杂 full 读取器保留明确的 build 分支；`4b854d78` 使用 radius1/transform4 的基础完整布局 `0x9`（radius、parent、x、y、angle），录像读取另接受当前版本定义中经过原件核对的七个完整 mask，不会套用旧版 full schema。

## 升级步骤

1. 归档新原件，提取 codec、密钥、命令、字段类型、消费者语义、header/components 和 full 顺序。以原 Wasm 执行样本与有界指令证据确认，不按相似内存 offset 猜测。
2. 新增 `builds/<build前8字符>.json`，保留旧文件。完成适配后更新 `data/client.json` 选择，执行 `npm run protocol:generate`。JS/Python 自动读取新定义，C++ 绑定由生成器更新。
3. 若 payload 或组件语义变化，在 `server/wire/` 和录像的对应有界读取器中实现；保持上层 helper 的语义。原件的 JS 网络桥和运行时 observer 布局分别由 `tools/client/adapt.mjs`、`runtime-layout.mjs` 管理，并按新原件重新确认。
4. 运行 `npm run protocol:check`、`npm run test:unit`、`npm run test:recording`、`npm run test:wire`，再用原客户端做实际浏览器联调。生成文件过期、重复编号、错误组件 mask、非法字段类型或密钥 hash 不符都应使检查失败。

`npm run build` 和直接 CMake 构建都会检查选中版本与生成绑定。没有 Node 的原生构建仍校验选中 build 及源 JSON 的 SHA-256；安装了 Node 时还核对全部 schema 和生成文件的完整内容。独立源码导出包含本目录。

新旧原件的初始比较在 `reference/4b854d78/evidence/client-update/`，实际迁移的逐条结论、精确指令和原函数执行样本在 `reference/4b854d78/evidence/migration/`；本次验收索引见 `reports/client-migration-4b854d78.json`。旧版文档原样保存在该 migration 目录的 `baseline-docs/`。

`inventory/4b854d78.json` 覆盖原件服务端命令消费者 f1983 的全部38个有效分支：15个 `implemented`、15个 `known-boundary`、8个 `opaque`。后两类不加入当前 `serverPayloads`，因此不会让解码器越过不支持的命令。默认分支与旧command99存在有界静态/运行对照，但不能把探针使用的0当作已证明的业务命令ID；所有未解决对应关系和无效 `unreachable` aliases 都明确列出。

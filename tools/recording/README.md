# 录像 WebSocket 分析工具

Python 3 标准库实现，输入为 `tools/recorder-extension` 导出的目录或 `events.ndjson`。
录像解码在离线运行。`versions.py` 从共享的 `protocol/builds/*.json` 读取归档规格，每条物理连接
根据握手中的 build 选择外层 codec、可靠消息 XOR key、命令和实体字段。

| 客户端 | build |
| --- | --- |
| 2026-11-30 历史录像 | `b7216fcfdce20df7d438dec9bec4a7284e66f6f3` |
| 2026-12-04 更新 | `367f7f58cf1d58cdab9c5375804f83d84adb471f` |
| 2026-12-06 更新 | `8446a53529c8f53465a40f7f69c48cf565c97db0` |
| 2026-12-06 历史更新 | `4b854d78ea869acd61008ade02181ecdd4f72866` |
| 2026-12-07 较早更新 | `c9b02d71bd011d0b9e33907249e177901f06351b` |
| 2026-12-07 历史更新 | `8dc46ade67d906996cddb2913fa0dda2966e98be` |
| 2026-12-07 服务端选用版本 | `52618caec8c835bda88ce34c17aa6214ef3f7f84` |

默认按每条物理连接 guest hello 中的协议、资源两个 build hash 选择版本；两者必须一致。
只有 resume hello 或缺少 guest hello 的录像需要显式指定 `--build` 或 `--spec`。

## 从原始 Wasm 识别协议

在仓库根目录运行。识别器需要 Python 3.10+ 和 WABT 的 `wasm2wat`，已验证 WABT 1.0.42。

```sh
python3 -m tools.protocol.recognize /path/to/client.wasm \
  --strict --output /tmp/florr-protocol.json

python3 -m tools.protocol.recognize /path/to/client.wasm \
  --recording /path/to/recording --trace /tmp/florr-trace.ndjson \
  --output /tmp/florr-protocol-learned.json

python3 -m tools.recording.analyze frames /path/to/recording \
  --spec /tmp/florr-protocol.json --output /tmp/florr-frames.ndjson

python3 -m tools.recording.analyze entities /path/to/recording \
  --spec /tmp/florr-protocol.json --walk --output /tmp/florr-entities.ndjson

python3 -m tools.recording.analyze behavior /path/to/recording \
  --spec /tmp/florr-protocol-learned.json --output /tmp/florr-behavior.ndjson
```

`recognize` 静态读取原始 Wasm，输入只需 `client.wasm`。它从当前原件定位 codec、传输帧、命令、
实体组件与字段、最小 full 几何及 profile 读取参数。已有语义通过读取和写入位置、下游消费者、
归一化指令样本和候选歧义检查对应到当前分支。识别过程无需 `client.js`、`runtimeLayout`、录像、
运行客户端或读取归档 JSON。归一化样本来自六份较早的审阅归档，可以运行
`python3 -m tools.protocol.recognizer.build_catalog` 重建。

关键外层格式缺失时，命令以非零状态退出。`--strict` 另要求识别样本库中的已知语义项。
省略时，部分规格的 `recognition.unresolved` 会列出未识别的命名项。新分支、未审阅的 full 组合
与可选 payload 仍可能停读，即使严格识别通过。`--snapshot-date YYYY-MM-DD` 可记录采集日期。
生成的 JSON 直接交给 `--spec`，并在 `evidence` 中记录原件 SHA-256 与关键读取函数。
`fullGeometry` 记录最小几何，`fullComponentReaders` 按原件读序记录可组合的组件。
七个归档版本中的 31 个 `acceptedMasks` 均可由对应的组件布局表示。

`--recording` 会在匹配 guest hello 后重放录像中的世界帧和双向可靠消息。
它使用原 Wasm 的命令 dispatcher 做受控动态读取，只有在录像边界和 Wasm 读取游标同时一致时才会
写入匿名客户端或服务端 payload、sparse 字段和 full 组件布局。`--trace` 只写读取类型和相对字节位置，
不写帧正文。没有实体布局时可使用 `--target frames` 生成只包含传输和命令的规格。
`behavior` 输出按时间顺序合并命令、实体变更、删除和停点诊断。
仓库中的 `tools/recording/results/` 保存了一份 `52618cae` 无录像规格、`Crafting` 录像学习规格和对应的动态读取 trace。

`frames` 输出可靠消息和世界帧内嵌命令的 `records`。每条记录带偏移和已解出的值，
命令区的 `complete` 表示是否读到它的边界。`entities --walk` 从实体块起点顺序读取，
遇到未知字段或组件时保留停点及未读字节数。省略 `--walk` 时使用下面的候选扫描模式。

`52618cae` 原件用于留出验证。识别结果覆盖归档中的 28 个客户端命令、15 个服务端命令、
47 个命名 sparse 字段及 11 项 profile 参数。原件安装器初始化两个引用节点时设置
`entity+60` 的 `0x04` 标志，归档和生成规格的 `attachment` 均为 27。此前两个版本的 `projectile_type`
按原件的 varuint 宽度读取，包括 `367f7f58` 的字段 34 和 `8446a535` 的字段 80。
`b7216fcf` 的 `input` 首字段也按原写入器的 varuint 宽度读取。该版服务端 opcode
置换的固定项次序在两份规格中写法不同，原件样本验证了完整置换的等效性。

| `52618cae` 实录 | 游戏二进制帧 | 完整实体块 | 完整可靠命令区 | 完整世界命令区 |
| --- | ---: | ---: | ---: | ---: |
| Crafting | 11,180 | 4,265 / 4,550 | 1,925 / 1,938 | 4,481 / 4,550 |
| Hel | 23,905 | 8,048 / 8,378 | 6,964 / 7,072 | 8,250 / 8,378 |

两份录像的外层解码均无错误，14 个 v12 profile 均读到 blob 末尾。实体块停点主要来自
未覆盖的复合组件。命令停点包含少数尚无已验证正文边界的命令 ID。

## 从录像推断字段

`tools.recording.inference` 生成供 `analyze --spec` 使用的离线规格，不写入 `protocol/builds`。
输入必须包含与规格相符的 guest hello。`--wasm` 用 WABT 静态读取传输层，不运行客户端；
已有传输规格时可改用 `--spec`，无需 Wasm 或 WABT。两条路径都丢弃目标版本的命令、字段、
组件和 profile 表。命令候选来自其他版本的载荷形状，不沿用其编号。

```sh
rec=data/local/recording/florrio-2026-12-23T12-17-24.945Z-a4b504ae
base=data/local/build-spec/8533198001c58f5497f2fed99542ffc5766d249b

python3 -m tools.recording.inference "$rec" --wasm "$base.wasm" \
  --output "$base.inferred.json" --report /tmp/inference.json
python3 -m tools.recording.analyze behavior "$rec" --spec "$base.inferred.json" \
  --output /tmp/behavior.ndjson

# 去掉静态实体头提示，按到达顺序留出最后 20% 的应用帧。
python3 -m tools.protocol.recognize "$base.wasm" --target frames --output /tmp/frames.json
python3 -m tools.recording.inference "$rec" --spec /tmp/frames.json --holdout .2 \
  --output "$base.holdout.json" --report /tmp/holdout.json
```

索引差分格式的实体头由删除列表、记录边界和标志位差异推断。若有静态头则交叉核对，
冲突时报错。对无法从录像确定头部的旧格式，可回退到输入规格或 Wasm 提供的 `entityHeader`
和 `tags`。两者都没有时只生成帧和命令规格。`framingSource` 记录来源。

`fullMaskReaders` 只描述已验证的掩码、扩展位和字节跨度；没有证据的偏移不命名。
`position_0/1` 表示坐标存在但轴序不确定。增量记录的 `entityIndex` 不等于完整 `handle`；
只有同连接、同 epoch 的 full 记录能补全身份。删除或停读会使对应映射失效，无法关联时
输出 `handle: null`。即使指定 `--sequence` 或时间窗口，也先从头恢复状态。

| `85331980` 录像 | 完整实体块 | 完整世界命令区 | C→S 可靠区 | S→C 可靠区 |
| --- | ---: | ---: | ---: | ---: |
| [全量推断和回放](results/inference-85331980.json) | 2,597 / 2,628 | 2,595 / 2,628 | 3,280 / 3,301 | 8 / 8 |
| [只在末段计分](results/inference-holdout-85331980.json) | 550 / 550 | 549 / 550 | 636 / 637 | 1 / 1 |

全量得到 5 种 full 布局、32 个 sparse 字段布局（其中 11 个命名）。仅用前 4,749 个应用帧
推断时，`slot_recharge` 和 `slot_petals` 证据不足，剩余 9 个命名字段和 6 个命名命令不变。
留出集为同一录像的后 1,188 个应用帧，开发时检查过整段录像，不能替代另一份独立录像。

`coverage` 为全录像回放，`heldOutCoverage` 只统计留出部分。实体和命令明细仅计入完整读到
边界的区块；命令计数包含物理重传，不等于动作次数。`behavior` 会保留停点前的记录并按连接、
方向、epoch、回执及可靠序号去重。`anonymous` 仅表示观测到一致的读取方式，例如单字节样本
未必能区分 `B` 与 `varuint`。聚合报告不含消息正文；规格和行为明细请保存在本地。

## 使用归档版本

在仓库根目录运行。

```sh
# 每条物理连接的方向、opcode、字节数、tick 范围和错误
npm run analyze:recording -- summary data/local/recording/Target-Dummy

# 导出帧；从头维护 codec 状态，然后才应用时间/连接/方向筛选
python3 tools/recording/analyze.py frames data/local/recording/Target-Dummy \
  --from-ms 34000 --to-ms 35000 --direction server-to-client \
  --hex --output /tmp/dummy-frames.ndjson

# 独立核对实际 WebSocket.send 提交的出站数据（包括 Blob）
python3 tools/recording/analyze.py summary data/local/recording/Target-Dummy --source api

# 缺少 guest hello 时显式选择历史版本；也可使用上表的新 build
python3 tools/recording/analyze.py summary data/local/recording/Target-Dummy \
  --build b7216fcfdce20df7d438dec9bec4a7284e66f6f3

# 查找已知 full 几何/mob 前缀；输出均明确标记 scan-candidate
python3 tools/recording/analyze.py entities data/local/recording/Target-Dummy \
  --order tick --output /tmp/dummy-entities.ndjson

# 指定完整 handle 时，额外读取该实体的 sparse 字段
python3 tools/recording/analyze.py entities data/local/recording/Target-Dummy \
  --handle 0x18e7c167 --order tick --output /tmp/dummy-timeline.ndjson

# 按 mob 类型、稀有度聚合半径；57 为 Target Dummy
python3 tools/recording/analyze.py radii data/local/recording/Target-Dummy \
  --build b7216fcfdce20df7d438dec9bec4a7284e66f6f3 \
  --mob-type 57 --output /tmp/target-dummy-radii.json

npm run test:recording
```

`frames`、`entities` 输出 NDJSON；`summary`、`radii` 输出 JSON。`--connection` 可重复；
`--sequence` 定位某条原始事件，`--from-ms`/`--to-ms` 使用录制的 `relativeMs`。
所有筛选发生在顺序解码之后，不会因截取片段而重置状态。`--hex` 显式输出原始/逻辑字节和
可靠消息的不透明正文，可能包含账号凭据；默认帧输出省略这些字节。
录制 gap 和解码错误也会进入实体输出的 `diagnostic` 记录及半径报告的 `diagnostics`。
也可通过 `python3 -m tools.recording.analyze` 运行，或从 `tools.recording` 导入各模块。

## 分层与可复用接口

- `protocol.py`：有边界检查的 little-endian / u32 varuint / UTF-8 reader、双向外层
  codec、带输出大小限制的 raw LZ4、可靠消息 XOR。Python 整数计算避免 PRNG 溢出。
  七个原件的提取规格均与各自的 476 组原 Wasm 样本逐字节、逐状态对照，共 3332 组。
- `versions.py`：共享版本定义的不可变视图；旧版四字节与新版五字节 body key 分开选择。
  `Codec(build=...)`、实体 reader 的 `build=...` 接受完整 hash 或注册的 `BuildSpec`；
  所有低层接口都要求显式 `build`，省略或未知 build 立即失败；事件分析接口从握手或
  `--build` 或 `--spec` 确定版本。`NOV30`、`DEC04`、`DEC06` 保留历史身份。外层 opcode、
  可靠命令 ID、sparse field ID 与 full component mask 由各自字段指定。
- `commands.py`：按每帧 build、方向选用可靠命令 ID 和已验证的 payload 边界；
  输出 `commandName`、每条已读 record 的偏移及长度。未知命令或未确认 payload 长度时
  保存完整不透明 tail 并停止。生成规格还可以按已核实类型读取无名服务端命令。v12 profile 的
  已知字段、背包和扩展随 profile 命令导出，账号标识与支持 PIN 从默认输出中省略。
- `analyze.py`：逐行读事件；保留 `target:requestId` 物理连接身份，为每条连接独立维护
  TX/RX。握手的 wallTime/timestamp 对将 CDP 单调时钟转换为 epoch 毫秒；
  原始 `sequence`、接收时间和相对时间都保留。
- `api_frames`：按 target、executionContextId、apiSocketId、sendOrdinal 重组分片，
  再按 sendOrdinal 排序，兼容 Blob 转换完成顺序不同于发送顺序。缺片、重复片、序号缺口
  明确报告；缓存限制为 64 MiB。API 与 CDP 证据分开读取，不重复推进同一次发送的 codec。
- `entities.py`：读取 snapshot 头、已知 full 几何/mob 前缀及指定 handle 的 sparse 字段。
  `--field-types /path/types.json` 可扩展已确认的 sparse 类型，例如 `{"16":"B"}`。
  支持类型：`B/H/I/f/d`、`varuint`、`string`、`descriptor`（type+可选 rarity）、
  `pair`（两个 varuint）、`rgb`、`bytes14`、`equipment`、`death_source` 和
  `loot_descriptor`、`status_labels`、`indexed_bytes`、`indexed_u32`、`indexed_varuint`
  和 `indexed_string`。`52618cae` 的生成规格识别 47 个命名 sparse 字段。typed `I` 读后
  ROTR17，原始 component mask 保持线上的位序。生成规格的 `fullComponentReaders`
  根据原件中的组件条件和读取顺序覆盖常见的复合 full 实体。
  未知字段、未知 variant 保留已读前缀、错误和停止位置，不猜测后续边界。

## 证据边界

外层帧解码、解压和实体识别是不同层。Discord 等非游戏连接及文本/control frame 只导出
原始元数据，不送入游戏 codec。某方向遇到缺失或无效 payload 后，后续状态标记不可用，
另一方向继续分析；解压失败不会回退已经消费的外层 codec 状态。
握手 build 不一致、未知或不符合显式指定值时，两方向均停止。迟到的握手不会恢复此前
已经丢失的 codec 状态。每帧保留 `buildHash`；汇总的 `buildHashes` 可包含三个版本，
此时顶层 `buildHash` 为 null，不把混合结果标成同一版本。

世界协议中的实体记录没有统一长度。候选扫描在 snapshot 头之后搜索已知结构，输出
`scan-candidate`。`--walk` 输出 `entity-block-cursor` 和顺序解出的字段。两种入口都按已知
payload 边界前进，未知长度后的正文保留为不透明数据。

| 日期 | header XOR | full / arriving / skip / bitmask | 最小几何组件 | payload 顺序 |
| --- | --- | --- | --- | --- |
| 11-30 | 24 | 1 / 32 / 2 / 64 | `[2,4]` / `0x0a` | flags, radius, parent, y, x, angle |
| 12-04 | 68 | 1 / 2 / 8 / 64 | `[2,7]` / `0x42` | flags, radius, x, parent, y, angle |
| 12-06 | 87 | 64 / 8 / 128 / 4 | `[3,5]` / `0x14` | flags, radius, parent, y, angle, x |

12-04 的归档读者还支持已验证的 petal、mob、projectile 和 segment full 布局。
12-06 的归档读者还支持已验证的 slot、petal、mob 和 Web full 布局。两者均检查下一记录边界。

35 个专用审计脚本统一放在 `tools/recording/audit/`，文件名去掉 `_audit` 后缀，例如：

```sh
python3 tools/recording/audit/sewers_wire.py --help
python3 -m tools.recording.audit.sewers_wire --help
```

这些脚本重现指定日期的历史证据；其 `--help` 写明支持的日期，握手中出现其他 build 时
直接拒绝。`scene`、`native_visual`、`petal_motion`、`worm` 对应 11-30；其他专用审计对应
12-04，`ecology` 明确支持这两个日期。新录像的通用分析使用上面的 `analyze.py`。
共享的 `world_commands(frame)` / `sparse_for_handles(frame, ...)` 根据帧的 `buildHash` 选择
已确认的映射；`sparse_with_extra(..., build=...)` 只在 12-04 加入该版专用额外字段。
专用 full 边界恢复会拒绝其他 build，不会输出貌似通用的空审计报告。

历史版固定 full mask 的位序与 sparse 文档的组件命名不能混用：`f2095` 的 mask bit 15
安装 `f1234`，即 sparse field 52 使用的 mob 组件。录像中的木桩 full mask 为
`0x024080ea`，工具读取已确认的几何、外观和 mob descriptor，保留后续 10 字节为
`opaqueSuffixHex`，并检查下一记录的边界。`radii` 只纳入通过这一布局与边界检查的候选，
保留完整 handle、事件号、tick、记录偏移、半径字节偏移和 f32 原始字节。

snapshot 头的长度字段按 `blockBytes` 原样记录，不能把它直接用作删除区 seek 长度：
本录像 seq52 的该值是 1645，但删除数为 0、删除区仅 2 字节。
逻辑轨迹应按 epoch/tick 分析；同一会话的并行 socket 可能晚到。
`--order tick` 仅排序输出候选，跨独立录制、会话和 epoch 的实体状态仍须由调用者区分，
工具不按 URL 自动合并会话，也不把按 tick 排序等同于原客户端实际应用顺序。
Target Dummy 录像部分连接只有 resume hello，重现全部 48 条观测时须显式指定历史 build；
自动选择只分析带有可核对 guest hello 的连接，其余连接输出缺少版本的诊断。

`audit/spider_web.py` 单独支持当前 `4b854d78` build 的 Spider-Web 录像，
用服务器坐标、时钟和已确认输入校准敌方普通蜘蛛网的 30% 速度比例。
复现方法及录像定位见 [spider-web.md](../../docs/recording/spider-web.md)。

## Target Dummy 半径

来源：历史 build 的 `data/local/recording/Target-Dummy/events.ndjson`，48 条匹配记录，
8 个不同木桩 handle。原始事件 SHA-256 和所有定位信息保存在
[`target-dummy-radii.json`](../../docs/protocol/evidence/target-dummy-radii.json)。
不含账号凭据的八条真实记录片段作为独立回归夹具保存在
`tests/fixtures/target-dummy-records.json`，测试不依赖本地录像存在。

| 稀有度 | 原始 f32 半径 | 使用倍率 |
| --- | --- | --- |
| Common | 25 | 1 |
| Unusual | 30.000001907348633 | 1.2 |
| Rare | 37.5 | 1.5 |
| Epic | 47.5 | 1.9 |
| Legendary | 75 | 3 |
| Mythic | 125 | 5 |
| Ultra | 200 | 8 |
| Super | 325 | 13 |

服务端 `rarity_radius.hpp` 使用上述八档倍率，同时作用于普通 mob 的显示/碰撞和出生空间
校验；木桩的 Common 基础半径为录像测得的 25。倍率应用到其他物种是本地规则，录像
没有证明所有物种都采用同一倍率，也没有提供它们的 Common 基础半径。
Unusual 的约 0.000002 差异是保留在证据中的 f32 值；本地使用十进制倍率 1.2。
Eternal/Unique 未录到，普通 mob 保留原先线性本地值，木桩保留原先的 25，不外推为实测值。

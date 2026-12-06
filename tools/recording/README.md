# 录像 WebSocket 分析工具

Python 3 标准库实现，输入为 `tools/recorder-extension` 导出的目录或 `events.ndjson`。
不需要浏览器、录像视频、第三方 Python 包或网络连接。`versions.py` 从共享的 `protocol/builds/*.json` 读取四个 build 的
外层 codec、可靠消息 XOR key、命令映射及实体 schema。每段连接按自身 build 选择，
不从当前 build 推测历史格式：

| 客户端 | build |
| --- | --- |
| 2026-11-30 历史录像 | `b7216fcfdce20df7d438dec9bec4a7284e66f6f3` |
| 2026-12-04 更新 | `367f7f58cf1d58cdab9c5375804f83d84adb471f` |
| 2026-12-06 更新 | `8446a53529c8f53465a40f7f69c48cf565c97db0` |
| 2026-12-06 当前应用 | `4b854d78ea869acd61008ade02181ecdd4f72866` |

默认按每条物理连接 guest hello 中的协议、资源两个 build hash 选择版本；两者必须一致。
只有 resume hello、缺少 guest hello 的录像须用 `--build` 明确指定，未知版本不会猜测。

在仓库根目录运行：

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
  四个 codec 各与 476 组原 Wasm golden samples 逐字节、逐状态对照，共 1904 组。
  历史 golden 路径固定在 reference 中，不随服务端的当前 fixture 改变。
- `versions.py`：共享版本定义的不可变视图；旧版四字节与新版五字节 body key 分开选择。
  `Codec(build=...)`、实体 reader 的 `build=...` 接受完整 hash 或注册的 `BuildSpec`；
  所有低层接口都要求显式 `build`，省略或未知 build 立即失败；事件分析接口从握手或
  `--build` 确定版本。`NOV30`、`DEC04`、`DEC06` 保留历史身份；`CURRENT` 现在指向 `4b854d78`，
  不参与隐式选择。外层 opcode、可靠命令 ID、sparse field ID、full component mask 分开维护。
- `commands.py`：按每帧 build、方向选用可靠命令 ID 和已验证的 payload 边界；
  输出 `commandName`、每条已读 record 的偏移及长度。未知命令或未确认 payload 长度时
  保存完整不透明 tail 并停止，不扫描伪造的下一条命令。11-30 的 25/12 个 C→S/S→C 映射
  与之后三个 build 的各 28/15 个映射独立冻结；11-30 原客户端没有之后的 Passkey JS 桥。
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
  `loot_descriptor`、`status_labels`。12-04 覆盖 44 个基础 sparse 字段（相机 X=62、Y=68）；
  `8446a535` 的定义保留其历史身份。当前 `4b854d78` 覆盖 47 个字段，相机 X=43、Y=40，
  位置 X=20、Y=21，health=17、shield=18、slot_health=27、slot_index=25；
  `projectile_type=56` 改为 varuint，复杂 full 采用本 build 独立读取器。
  未知字段、未知 variant 保留已读前缀、错误和停止位置，不猜测后续边界。

## 证据边界

外层帧解码、解压和实体识别是不同层。Discord 等非游戏连接及文本/control frame 只导出
原始元数据，不送入游戏 codec。某方向遇到缺失或无效 payload 后，后续状态标记不可用，
另一方向继续分析；解压失败不会回退已经消费的外层 codec 状态。
握手 build 不一致、未知或不符合显式指定值时，两方向均停止。迟到的握手不会恢复此前
已经丢失的 codec 状态。每帧保留 `buildHash`；汇总的 `buildHashes` 可包含三个版本，
此时顶层 `buildHash` 为 null，不把混合结果标成同一版本。

世界协议没有通用的实体记录长度，目前也未恢复所有 full 组件和可靠命令的长度。
`entities` 在 snapshot 头之后搜索已知结构，其结果是候选记录，不是完整世界状态重放，
不能据此声称没有出现某实体。未知 full 布局不会被当作空字段跳过；可靠命令只沿
已验证的 payload 边界前进，未知长度后的正文保留为不透明数据。

| 日期 | header XOR | full / arriving / skip / bitmask | 最小几何组件 | payload 顺序 |
| --- | --- | --- | --- | --- |
| 11-30 | 24 | 1 / 32 / 2 / 64 | `[2,4]` / `0x0a` | flags, radius, parent, y, x, angle |
| 12-04 | 68 | 1 / 2 / 8 / 64 | `[2,7]` / `0x42` | flags, radius, x, parent, y, angle |
| 12-06 | 87 | 64 / 8 / 128 / 4 | `[3,5]` / `0x14` | flags, radius, parent, y, angle, x |

12-04 还支持已验证的 petal/mob/projectile/segment full schema，并检查下一记录边界。
12-06 目前只支持已验证完整的 radius + transform 最小 full body；其他 mask 明确拒绝，
不把 12-04 的多个组件 payload 顺序、mask 或 header 位套用到新版本。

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

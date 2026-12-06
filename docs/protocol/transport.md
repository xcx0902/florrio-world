# 当前构建的连接与消息契约

本文适用于 2026-12-06 观测的 build `8446a53529c8f53465a40f7f69c48cf565c97db0`。版本定义集中在 `protocol/builds/*.json`，C++ 绑定生成为 `server/wire/protocol.hpp`，调用边界和升级步骤见 [协议版本层](../../protocol/README.md)。逐条消息在 [messages.json](messages.json)，外层变换在 [codec.md](codec.md)，世界实体在 [projection.md](projection.md)。旧版本文档保存在 `reference/2026-12-06/evidence/client-update/baseline-docs/`。历史浏览器通过记录不能自动证明新构建通过。

## 物理连接与逻辑会话

一个 WebSocket binary message 承载一帧，每条物理 socket 独立持有 codec TX/RX 状态。编码会推进状态，所以服务端必须按实际发送顺序调用 `encode_server`；先编码 snapshot 再把后来编码的 profile 插到发送队首，会令客户端从第一条消息起错位。恢复共享逻辑会话也必须使用新 socket 的初始 codec 状态。

| 方向 | 外层 opcode | 字段及作用 |
| --- | ---: | --- |
| C→S | 48 | 两个 build C string 之间夹账号 token C string；新访客 token 为空 |
| C→S | 49 | 连接 token；恢复 group，和账号 token 不同 |
| S→C | 3 | 连接 token C string |
| S→C | 5 | epoch varuint，随后是静态 XOR 的可靠命令流 |
| C→S | 1 | epoch varuint，随后是同一静态 XOR 的可靠请求流 |
| S→C | 1 | epoch、tick、请求 ACK、投影 blockBytes 和世界正文 |
| S→C | 2 | u32le 解压长度及 LZ4 风格块；`f1614` 解压后再次分发 |
| S→C | 0 | varuint 断开原因；本地协议错误使用 reason4 |

本地 guest hello 要求两个 build 都精确匹配当前 build，并拒绝尾随字段。空账号 token 创建随机本地 token；已知 token 恢复同一 SQLite 账号；未知外来 token 不直接成为本地账号身份。连接 token 单独索引共享的 epoch、请求 ACK、世界状态和可靠命令序号。原件 group 最多可持有五条物理连接，每条的外层 codec 仍独立。

本地恢复策略保留未确认投影的原始 tick，并按提交顺序一帧一条重播。已确认世界不能无条件重发 full：重复安装 region/view 会破坏原件的组件集合。完全没有确认 tick 时，本地先发送可能持有的 handle 删除，再重装 baseline。转场中合法物理回执会回收已读投影的队列额度，目标基线的授权下限独立维护，避免32帧队列阻塞转场。确认与重播策略是本项目实现，不能据此声称已恢复官方服务器的重试策略。

## 内层可靠命令

可靠消息的 epoch 后，sequence、command 和字段组成的整个正文与原 Wasm 线性内存 `4411216` 的 256 字节静态 key 循环 XOR，下标从正文 0 开始。完整 key 在 `server/wire/identity.hpp`。新 key 开头为 `44 61 f2 68 1b 3f 11 f1`，与旧构建不同。先完成这一层，再执行外层 codec。

每条记录是 `sequence:varuint + command:varuint + command-specific payload`，没有通用记录长度。未知 command 不能跳过后继续扫描。当前原件命令消费者为 `f2357`，应用分发为 `f4902`；世界帧内嵌命令也使用同一消费者。

| S→C 命令 | ID | 当前写入的 payload |
| --- | ---: | --- |
| identity | 45 | 账号 token C string，原件保存到 `cp6_player_id` |
| profile | 48 | varuint 长度及 version12 账户 blob |
| notice | 31 | C string 文本及三个 RGB u8 |
| pickup_notice | 64 | 原生拾取通知参数，见 `combat_projection.hpp` |
| settings | 35 | varuint 长度及累计差分 XOR-1 设置字段 |
| initialize | 4 | varuint 长度的原生设置初始化 blob；本地识别时发长度 0，采用客户端默认设置 |
| craft_result | 26 | 成功 bool、来源 descriptor、产出和消耗量 |
| warp_start / warp_end | 13 / 62 | 无 payload |
| lightning_arc | 87 | 四个 f32 坐标 |
| hit_flash | 69 | u32le handle 及归一化强度 u8 |
| combat_number | 66 | u32le handle、kind u8、绝对数量 f32 |
| passkey_challenge | 18 | varuint 长度及挑战 bytes |
| passkey_unknown | 68 | varuint 长度及 credential ID；本地不发送 |
| passkey_failed | 50 | 无 payload，重置原生登录状态 |

原件仍会解析重复可靠序号的 payload，只抑制部分运行时副作用；服务端不能假设所有非幂等命令都会被客户端去重。当前 code 所用命令边界已与新原件各分支复核，函数体大小变化本身不表示 wire 增加字段。

## C→S 请求与回执

当前主要请求 ID：Ready96、input97、initialize27、nickname655、renderer_state32、renderer_scale94、chat81、world_loaded73；装备与天赋等完整列表在 `protocol::client_command`。这些可靠命令 ID 与外层 opcode、entity field、profile extension tag 分属不同编号空间。

input97 的原件字段是按钮 varuint、方向 f32、距离 f32、控制字节和 zoom f32。方向与距离仍为相对极坐标；移动消费者新 `f2355` 与旧版的计算一致。当前正常按钮位使用一个字节；不能把常见的一字节取值当作任意 varuint 的完整边界证明。未知请求时，本地保留已解出的前缀与 opaque tail 后停止，不能猜测下一条记录位置。

世界帧携带的是客户端可靠请求的累计 ACK。服务端只确认已连续、完整解析并处理的请求；瞬时 sequence0 不推进 ACK。客户端在 `f2361` 中重试未确认请求。物理回执另为：

| 收到的 S→C 帧 | C→S 回执 | 含义 |
| --- | --- | --- |
| world1 | opcode2、epoch varuint、tick varuint | 物理层已读到世界帧头 |
| reliable5 | opcode4、epoch varuint、opaque varuint | 仍未解除静态 XOR 的可靠正文首个 varuint |

第二种回执不是明文可靠序号。例如新 key 下，明文 sequence1 的首字节1 XOR `0x44` 得 `0x45`，回执中的 opaque 值是69。宿主将其命名为 `opaque_header_value`，不能据此删除“序号69以前”的命令。世界回执同样不单独证明实体正文与画面正确。

## version12 档案与 Passkey 边界

profile48 的长度边界由 `f2357` 消费，账户 blob 由 `f2594` 读取。其版本必须为12；依次包含账号 token、关联账号显示名、永久昵称、打包标志、两个 ZigZag 有符号64位 varint、1190个库存 varuint、142字节进度、打包布尔组和扩展字段。第二个有符号 varint 是累计 Exp。第一条字符串是公开账户 handle，第二条为本地未实现的 support PIN（保持为空），第三条是永久昵称。访问凭据由独立 identity45 传递，不能放入公开 handle。

进度后的布尔组保留四位，第四位为 hasPasskey。四个 false 仍只占同一个零字节；随后读对齐的有符号 varint，不能额外插入一字节。扩展 tags 保留：talents1、Mob Gallery2、visited_maps6，累计差分 XOR1，raw1结束。Gallery blob 由 `f2592` 读取，85个物种的八稀有度掩码之后按置位项写绝对击杀数。

Passkey 已接入现有服务端校验与 SQLite 持久化；新版迁移保留 profile v12 和已有凭据语义。请求挑战90、注册25、登录93，服务端挑战18、失败50。原件支持 PublicKeyCredential、显示等级>=50且未设置 Passkey 时会显示原生提示，新版本增加凭据保管警告；Skip 在客户端10000ms倒计时后可用。完整使用说明与限制见 [passkeys.md](passkeys.md)，原始桥及载荷依据见 [passkey-evidence.md](passkey-evidence.md)。

永久用户名继续由原生对话框提交 nickname65，本地持久化并通过 profile48 与实体名称同步。格式、唯一性与永久性是已有本地实现，不以这次 opcode 迁移重新定义规则。

## 验证与来源

当前验证结果和浏览器场景索引见 [迁移报告](../../reports/client-update-2026-12-06.json)。原件 codec500个样本中476个合法样本核对输出和状态；历史录制按各自 build 解码。原 socket、内存及 Canvas 观察不修改原件世界或 UI 状态。

原 Wasm SHA-256 `939a7deaf140663c709800868710cceb4e168a6f8e602c131cbc440097a3fead`；WAT SHA-256 `f8e11369f751a36fdee12f112538dc5b76b83f237c8749d314213d495537964b`；REA `ev_950471efe516a24ba4b679d292c754e297be0e492f585cda14f7f6fa045c96d6`。静态命令、可靠 key、profile 与指纹边界见 `reference/2026-12-06/evidence/client-update/protocol-summary.json`。2026-12-04 及更早的通过报告保留其历史意义，不能替代本版验收。

# 01 · 原版客户端启动、连接适配与当前协议恢复

本章交付 W1，并为所有后续玩法提供唯一 wire 层。当前客户端协议尚未恢复，本章出现的消息名称是内部语义名，**没有为未确认的消息分配官方 opcode**。

## N0 · 固定原件与启动壳

前置：当前 [清单](../reference/client-manifest.json) 可校验。

1. 执行现有 `npm run verify:reference`、`npm run inspect:client`；把清单哈希、构建哈希和报告时间写入每份后续测试报告。
2. 执行 `npm run preview:client`，打开 `http://localhost:8490/`。确认原版登录画面、字体、Canvas 实际像素和错误事件。预览壳在 `web/index.html`，原件从快照目录白名单提供；不复制进另一份可随手修改的 client 文件。
3. 保留必要 DOM：`canvas`、`status-container/loading/unsupported/errorDialog`、`textInputContainer`、可选广告/支付容器。移动端的安全边距、横屏旋转、文本输入与右键行为按当前原页面核对。
4. 把 `Module.locateFile`、原件加载失败和 Wasm MIME 纳入启动验收。页面和 JS 都同源；Wasm 为 `application/wasm`，字体独立提供。
5. 当前预览 CSP 限制连接在本地。真正连接开发服时只放行已配置的本地后端；禁止静态预览偷偷依赖官方世界服、OAuth、支付或广告来完成游戏流程。

产物：`web/` 启动壳、资源白名单、启动报告与最终画面截图。退出条件：空浏览器 context 能稳定看到原登录 UI，原 JS/Wasm 的哈希保持一致；缺件/错哈希必须失败。127.0.0.1 主机名失败已有记录，不以改写原件跳过检查修复它。

## N1 · 可重放的本地原件探针

前置：N0。

1. 新增 `tools/client/probe.mjs` 与浏览器依赖锁定；复用 wave 浏览器工具的生命周期范式，不复制历史函数号。
2. 在隔离本地页初始化原件，记录 exports/imports、`calledRun`、heap 类型和工具版本；按 [exports/provenance.json](../reference/b7216fcf/exports/provenance.json) 重放三个目录函数导出，逐字节比较 JSONL。
3. 明确函数签名再调用：`_Util_GetPetals/_Util_GetMobs/_Util_GetTalents` 本次已返回 NUL 结束的 UTF-8；对返回地址/长度设置上限。`_Util_CalculateDropChance` 的参数、返回类型和 rarity 索引需先从 WAT/消费者恢复，不能盲传参数。Assembler 仍是占位结果。
4. 建立只用于研究的 JS 桥/消息 tap，采集方向、相对时间、长度、连接序号、缓冲区完整字节副本和当前屏幕。同步复制 `HEAPU8.subarray`，防止 Wasm 后续复用内存污染记录。
5. 探针不得伪造 Ready/库存/怪物/绘制。它只观察原件；生成模拟状态的是后续权威服务端。

产物：`reports/client/<build>/` 导出身份与探针报告。退出条件：相同快照重复提取一致；失败/超时保留具体阶段，不能得到空文件仍报成功。

## N2 · 恢复服务发现及本地 URL 构造

已观察到 `florrio-map-0-green/findEach/`。嵌入配置只有 `florrio-map-0` 等基础名；因此必须追踪 endpoint suffix、map/region 选择、邀请服务器 ID 与最终 socket URL 的整个构造链。

步骤：

1. 从 `embedded/m28n.json` 导出 matrix 路由表；解析 tags 的逗号分组，保留 source field。先仅实现本地 map-0 路由，再覆盖其他组。
2. 以 Wasm 字符串 `https://api.n.m28.io/endpoint/`、`/findEach/`、`https://api.n.m28.io/server/`、`.s.m28n.net`、`ws://`、`wss://` 为入口，追调用者、字符串拼接与 HTTP 成功/失败消费者。记录 green 等版本/部署后缀的来源。
3. 对实际发现样本建立 schema：根 `servers`，region 到 `{id,ipv4,ipv6}`。逐字段通过本地受控样本验证缺字段、空 region、无匹配服务器、无效邀请、发现超时的原版显示和重试；不要把线上 IP/ID 固定在本地代码。
4. 确认客户端选择区域是否还发送 ping/probe、服务器详情查询或备用传输。保留 `/server/<id>` 等未完成请求为待恢复，不能仅有 findEach 200 就判定发现已全通。
5. 为本地宿主定义路由，如 `/world/discovery/...`、`/world/socket/<route>`。这是本项目路径，由适配器对接当前原版发现契约；不能误记为官方路径。
6. 使用一个本地进程提供所有逻辑路由，验证地图按钮、邀请和重连指向同一个本地存档服务。多进程路由留 W3/W9，先避免把部署复杂性混入协议问题。

产物：`docs/protocol/discovery.md`、成功/失败发现 fixture、路由转换表。退出条件：原版正常选择本地世界，不再访问官方发现/世界端点，且无法连接时显示明确失败状态。

## N3 · 选择最小的连接兼容方式

当前构造桥会比较 `new URL(a).hostname` 与 `new URL(socket.url).hostname`。**只把全局 WebSocket 构造函数改成转连 localhost，会令这个比较失败。** 不能照搬一个通用 constructor wrapper 就宣称可用。

按以下优先级实证选择：

1. 先找当前客户端公开配置/发现响应是否能正常产生本地 URL；核对 `cp6.forceServerID` 只改变 ID 还是可改变 transport，并验证 TLS/端口/路径的构造。
2. 若原件的 HTTP 桥/发现配置已经足够，保持 JS/Wasm 执行字节不变，用本地宿主满足它。
3. 若固定 origin/URL 仍阻塞，新增严格限定当前 build 的运行副本适配器，在**构造 WebSocket 前**把 URI 转成本地 URI，再执行原桥现有比较和事件逻辑。HTTP 桥同样限定到已恢复的端点，不做全局任意 URL 重写。
4. 精确记录原始哈希、命中子串/函数、预期命中次数、变换前后字节与派生哈希；任一前置不符就停止。归档原件不覆盖，Wasm 不得套用旧 Wave 渲染/AFK/notice 补丁。
5. 把“网络兼容适配”与“玩法偏差”分开报告；不得通过更改掉落/伤害 UI、吞错误包或伪造客户端已识别字段来隐藏服务器不兼容。

产物：`web/local.js` 或等价构建期适配、`docs/client-adaptations.json`。退出条件：真实原件能双向收发本地字节，原件身份与运行副本身份都可审计，升级错版必须拒绝启动。

## N4 · 从现有桥定位当前 codec

本 build 的桥事实：

| 桥位置 | 已读出的行为 | 下一步 |
| --- | --- | --- |
| `4401942` | `binaryType=arraybuffer`；收消息分配 Wasm 缓冲并入队；open/error/close 也入队 | 找消费队列的 Wasm 函数及连接状态机 |
| `4403102` | 依次返回队列类型与数据指针/长度 | 向上追帧分类/解包；消息=1/open=2/error=3/close=4 是桥事件枚举 |
| `4402965` | readyState==OPEN 时发送 Wasm 内存子区 | 向上追 header、请求序号、正文 writer、长度和变换 |
| `4402695` | 清监听/释放队列并关闭 socket | 确认重连时 codec 状态和 baseline 的清理 |
| HTTP `new XMLHttpRequest` | arraybuffer 回应，通过 Wasm 结构写 status/length 等 | 分离发现、档案、可选业务 API 的结构 |

恢复顺序：

1. 将三条 send/receive 调用链写成带函数号、表槽、内存字段和 source offset 的图；动态分发表要枚举表项，不只搜索 call 指令。
2. 首先恢复帧边界：是否一 WS message 一逻辑帧、是否多命令批次、压缩/校验/字节变换在哪层，header 多长，初始化值来自哪里。原始数据不足时每一项留 unknown。
3. 提取整数/varint/浮点/字符串/blob reader/writer。确认端序、符号、overflow、NUL vs 长度前缀、UTF-8 非法序列、NaN/Inf 处理和 reader 失败时游标。
4. 分开恢复握手帧与正常世界帧；nonce/build/session/auth/capability 字段有无、谁先发、什么时候 reset 都以当前消费者为准。旧版 XOR seed、置换、opcode、epoch 常量完全不进入新文件。
5. 恢复可靠请求号、输入序号、tick/ACK、baseline epoch、重传/去重窗口的实际契约；若某字段不存在，就不强行把内部概念编码为一个假字段。
6. 为每个 opcode/variant 建立 `docs/protocol/messages.json`：方向、前置状态、字段顺序/类型/范围、分支条件、来源、writer/reader 函数、未知字段、fixture 和 UI/世界消费者。

产物：`server/wire/{reader,writer,codec,protocol}`、`docs/protocol/transport.md`、原始 fixture。退出条件：捕获帧逐字节可重放；编码结果由原件真实读取；畸形/截断/重复帧有明确结果。encode→decode 自洽只作补充，不能当唯一证明。

## N5 · 按 UI/玩法依赖恢复消息，不随意填号

| 优先组 | C→S 语义 | S→C 必需状态 | 原版验收 |
| --- | --- | --- | --- |
| P0 连接/身份 | 首次识别、已有本地凭证、必要确认/keepalive | build/拒绝、身份/档案、基础目录、路由 | 新档不循环刷新，已有档恢复正确身份 |
| P1 入局/输入 | 进入、退出、移动/朝向、攻击/防御、输入模式 | 地图、控制实体、相机、玩家、花瓣、第一份 full baseline | 原 UI 能进场，四方向及两种动作正确 |
| P2 世界/生命 | ACK、死亡后的继续/重生请求、恢复 | 增量/删除、health、受击、花瓣回充、死亡、检查点/复活 | 真实画面变化、旧生命输入被拒绝 |
| P3 经济/进度 | 装备、切换、制作、吸收、天赋、教程/成就 | 库存/装备/结果、XP/TP、图鉴、解锁、错误 | UI 操作有权威副作用且重连后保留 |
| P4 世界迁移 | 传送/场景选择、邀请/跟随 | 目的地/路由、过渡、清场、新 baseline、检查点 | 同一次操作只存在一个活体/所有者 |
| P5 社交/NPC | 小队、公会、聊天、NPC/商店/挑战交互 | roster、通知、消息、交易结果、模式状态 | 多客户端看到同一业务状态 |
| P6 特殊模式 | Hel、Rift/BR、动态地牢、重排/结算 | 危险区、资格、实例拓扑、奖励、结束状态 | 各模式按独立用例消费完整流程 |

逐组先写最小合法回复并让原件消费，再接权威业务；不要一次填全世界快照来掩盖哪一个字段失败。

## N6 · 实体与事件投影

1. 从原件解码器恢复实体 header、handle/generation、component mask、各字段顺序以及新增/变化/删除的分支。记录 wire handle 和内部 EntityId 的映射，不能直接发 C++ 结构体内存。
2. 建立字段字典：mask/bit → 字节类型 → 目标内存字段 → 最终读者（世界/相机/碰撞显示/tooltip/UI）。未知字段先保留原始数据和具体消费者，不用名字猜语义。
3. 特别恢复：位置/角度/半径、health/maxHealth/护甲、物种与 rarity、owner/team、花瓣数量/轨道/回充、分节引用、掉落状态、地图/检查点、名称/等级/天赋、NPC/传送/特殊模式。
4. 每连接维护“已发送且已确认”与“仅已排队”的 baseline；处理丢 ACK、过期 ACK、删除后重用 handle、地图切换、reconnect。不能让一个客户端的可见集污染另一个。
5. 受击/闪电/声音/拾取/死亡等短时事件用单调事件游标；模拟多 tick、发布一帧时不能只读最后 tick 而漏事件。保留边界与饱和策略要公开测试。
6. 原件的插值、出场/淡出/拾取动画优先通过正确消息触发；显示用保留实体与权威碰撞实体分开。当前版是否需要保留以及时长由实测确定，不复制 Wave 的 400/700ms。

产物：`world_projection`、字段字典、双客户端与代际/切图 fixture。退出条件：原件最终画面、客户端读取值与服务端日志能一一关联；测试覆盖组合 mask，而不仅逐个字段孤立通过。

## N7 · W1 最小放行包

新增未来入口 `npm run test:wire` 和 `npm run test:browser -- --case W1-*`。至少验证：首次/已有档连接；发现失败；错 build；正常关闭/重连；一次合法世界 full；一次增量；一次删除与 handle 重用；当前未支持请求明确记录并返回可理解状态。记录文件/连接数量，不能通过自动 reload 掩盖解析失败。

W1 放行报告同时列出“已恢复消息”“只读出但语义待证”“尚未接入 UI”。服务端第一份可消费世界快照成立后进入 W2，后续 W4–W7 持续扩展这同一协议层。

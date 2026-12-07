# 03 · 地图、持续世界、生态、检查点与迁移

本章交付 W3，特殊地图生成/规则继续由 W7 完成。以当前嵌入资源作为地图输入，以服务端权威实体和状态运行世界；不把 wiki 图片或旧版房间边界手工放大作为当前地图。

2026-12-02：本章 M0–M5 对应的 W3.1–W3.6 已实现，实际验证与边界见 [执行记录](08-execution-backlog.md)、[全量地图](../docs/world-maps.md)、[持续世界契约](../docs/world-continuity.md) 和 [地图投影消费者](../docs/protocol/world-transfers.md)。M6/M7 对应 W3.7/W3.8，仍保留为后续独立任务；未证实的官方概率不计入同版一致率。

## M0 · 建立地图资源目录与启用状态

前置：[embedded-files.json](../reference/b7216fcf/analysis/embedded-files.json) 及 `embedded/maps/tiles/` 可校验。

1. 新增 `tools/maps/import.py`，输入 snapshot 与输出目录；每份产物带原件哈希、原文件名、Tiled 版本、地图/tileset hash 和转换器版本。原始 tmj/tsj/svg 不改。
2. 为 29 份 `.tmj` 登记 `present/route-configured/client-name-present/live-observed/implemented` 五个独立状态。a/b、pvp1..3、battle_royale 等先保留为未启用资源，不通过名称猜当前模式。
3. m28n 路由组和地图实例分开：一个 endpoint 能承载多个地图/实例，不能让 `map-0` 等于 Garden 的唯一 WorldInstanceId。配置里的训练场、Garden、Crystal Room 同组是当前静态事实。
4. `pyramid` 有路由标签而没有嵌入 tmj：建立显式 `dynamic-map-unresolved` 条目，继续追地图消息/生成输入；构建系统不得悄悄拿另一个地下城顶替。
5. 输出 `data/maps/index.json`、地图资源依赖清单、候选 warp graph 与错误报告。所有缺目标/不明属性都可定位到 map/layer/object id。

退出条件：同一原件重复转换二进制/JSON摘要相同；缺少 tsj/svg、未知必需字段或无效编码使构建失败；未启用历史资源不进入公开选图。

## M1 · 完整恢复 Tiled 几何及渲染/物理区别

1. 支持实际出现的 tilelayer、objectgroup、imagelayer 与嵌套 group；递归保留 visibility、offset、opacity 和 layer properties。`*entities` 这类虚拟层按原件消费方式解释，不按缺图片一律处理。
2. 解析 layer 的 base64+gzip/zlib 等实际编码；按 little-endian u32 还原 GID，分离 horizontal/vertical/diagonal flip bits 与 tile ID，再按 firstgid 选择 tileset。
3. 使用 tsj 的 tile objectgroup/collision shape；支持矩形、多边形、折线、旋转和确实出现的形状。tile object 的锚点/底边坐标与普通对象不同，必须和原画面叠加核对。
4. 地图 tile512 是资源坐标单位；模拟与 wire 换算由 G1 恢复。避免把 SVG imagewidth256、tilewidth512、模拟半径混为一种单位。
5. 区分装饰、实体遮挡、真实碰撞与 minimap 碰撞。Garden shortcut 图层显式 `collisions=false/force_minimap_collisions=false`，对象层另有 `shortcut`；必须追消费者，不把整张 shortcut tile 当 solid。
6. 参数有 string/float/int/bool 混用：Garden 的 density/difficulty 可为 string，Ant Hell 有 float。定义严格且可追踪的 coercion，不把字符串 `-5.0` 解析成非法后默认为 0。
7. 生成碰撞网格/凸多边形、静态空间索引和 debug overlay。overlay 只在开发工具使用；正式游戏仍由原客户端渲染。

产物：`compiled_map`、tile collision、地图转换报告。验收：墙/角落/桥/水/隐藏通道/边界等坐标抽样叠加；随机移动与线段查询和朴素几何比较，无漏碰撞；高速度/击退/大体型不能穿越窄墙。地图外空白和 repeat_border 的含义独立确认。

## M2 · 解析地图语义与原版对象

至少登记以下真实出现的 object types，不认识的 type 必须出现在报告：

| 类型/属性 | 提取内容 | 后续消费者 |
| --- | --- | --- |
| `spawn_mobs` | 位置、范围、mobs、density、difficulty、force/max rarity、team、extra_spawn_delay | 生态生成；名称如 garden 是种群包还是单种需恢复 |
| `checkpoint` | 触发区域、level、所属地图及稳定 id | 复活候选、回退与持久进度 |
| `warp` | name、map、warp_point、触发形状/点 | 有向传送边与目的地命名点 |
| `warp_destination` | name、坐标、保护区域 | 实例/跨地图落点 |
| `respawn_area` | 形状、合法落点分布 | 出生/复活 |
| `shortcut` | 区域、遮挡/可见行为 | 路径、玩家显示与怪物导航限制 |
| `disable_petals` | 触发形状、进入/离开 | 当前版花瓣禁用/交互区域，具体规则待证 |
| `rift_location` | 固定点/区域、所属世界 | Rift 入口生命周期 |
| `ghosts/instanced/force_player_collisions/repeat_border` | 地图级属性原值 | 生态、实例、敌友碰撞、边界解释 |

例：Garden 的 `to_desert` 指向 Desert 的 `to_garden`，`from_training_grounds` 是落点名；Crystal Room 的 `from_garden` 必须在目标图中解析。不以“地图相邻”或“存在反向同名字符串”推定可双向通行。

产物：typed map object schema、对象覆盖表、未识别字段列表。验收：所有当前启用地图的对象数与原输入一致，无静默丢弃；warp 引用能解析或被明确标为动态目的地。

## M3 · 持续生态与刷怪

前置：G4 和地图语义已可测试。

1. 以地图上的 spawn 点/种群/难度生成 zone 数据；同位置多个 spawn 对象不能去重。例如 Ant Hell 存在同位置不同难度条目，可能有实际权重含义。
2. 恢复 `difficulty → rarity distribution`、density 的面积/数量单位、种群别名、加权 `sid:weight;`、冷却、max/force rarity 的合成顺序。数据可直接读取，转换公式不能凭变量名猜。
3. 区分自然生成、NPC、召唤、Egg/洞穴子体、脚本首领和活动生成；每类有独立上限、所有者、复活/消失规则。Garden 外的 mecha spawn `extra_spawn_delay=60/team=2` 是输入值，时钟单位与敌友含义要验证。
4. 维护 per-zone population、待生队列、被阻塞生成次数、位置可达性和 rare-spawn 事件；不存在玩家的区域是否休眠/降频、重新进入是否补生，先实测再优化。
5. 单体死亡、玩家离开 AOI、服务器重启、地图重排分别处理。AOI 删除只影响发送，不应杀死世界实体或重掷掉落。
6. 长期世界内首领/高稀有实体的通知、生命持久化、自然消失和共享贡献单独定义；不能复用清波后全部删除的 Wave 流程。

产物：`world/ecology`、种群数据、spawn 规则证据与计量日志。验收：固定种子序列可重放；密度/稀有度用充分样本分布比较；无人区重入/多观察者不会改变同一怪物身份；未证实概率不计入官方一致率。

## M4 · 检查点、出生、阵亡与救援

1. 从原地图恢复 checkpoint 触发形状与 level，追客户端/服务端消息的检查点身份。建立 `lastTouched/eligible/checkpointTier/remainingAttempts` 等内部字段，最终字段依实际规则精简。
2. 采集同一检查点反复接触、同级不同点、前进/回退、跨地图、重连、连续死亡、队友救援以及传送中死亡。wiki 的“两次”只作候选，不写死为默认。
3. 为死亡路径列清：继续/重生按钮、救援等待、Yggdrasil/Second Chance、Hel 特殊状态、教程未完成、实例宿主死亡；每类确定旧身体、花瓣、召唤和掉落处理。
4. 复活落点要满足区域、碰撞和保护规则；若区域失效或动态地图换代，按明确 fallback 回安全出生点。不得把新生命放进墙或旧地图实例。
5. 持久化只保存已确认需要恢复的检查点/教程/warp 进度；当前生命临时状态不随随意客户端缓存覆盖服务器档案。

产物：复活规则表、checkpoint 状态机与持久字段。验收：逐场景重复两轮，前台显示、服务器状态和重连结果一致；特殊复活不重复掉落/发奖；旧输入不控制新生命。

## M5 · 先做单进程的完整传送事务

内部状态建议：`ActiveSource → TransferRequested → DestinationReserved → SourceDetached → DestinationActive → Completed`；失败可返回 source 或安全出生点。状态名是本地设计，不代表 wire opcode。

1. 以操作 ID 处理触发去抖、资格、目的地可用性、地图/实例创建与安全落点预留；拒绝同一生命同时有两个 active transfer。
2. 目的地准备成功后，冻结旧世界控制，处理召唤/弹体/贡献/可见事件；从源区移出一次，写入目的地所有权。
3. 按当前协议发过渡/新地图/路由/控制更新。先清理旧 baseline、旧 handles、旧 ACK 授权，再给新 full baseline；不同地图不能共享一个未清空投影。
4. 等原件确实呈现新地图并可操作再关闭迁移记录；网络断线、目标拒绝、源/目标关闭、重复确认均有稳定重试结果。
5. 重连时服务器按 operation 状态恢复唯一目的地，不能依靠客户端 hash 重新创建一份实例。

产物：`app/world_router`、`world/transfer`、迁移事件/操作表。验收：每条已启用静态边 A→B→A；进入时断线、两次触发、目标失败、旧包晚到各重复；始终仅一个可控制生命、一个库存所有者，不丢档。

## M6 · 附属实例与特殊拓扑的接入

1. Termite Mound 1..5 资源尺寸分别不同；关联外部实体的 id/rarity、实例 seed、成员集和返回位置，不能合并为四档或一个固定房间。
2. Worm 外部实体/分节和 `worm` 内部世界建立父子关系；外部死亡、内部门关闭、玩家断线、多个进入者/小队分离分别验收。
3. Crystal Room 根据原件的 instance/player collision 属性研究实例边界、资格、交互与结算；不要因为它小就当普通 Garden 子区域。
4. Pyramid 在 W7 恢复动态布局：seed/图结构、布局版本、重新生成时钟、玩家/首领迁移和碰撞更新；确定原客户端从哪里拿到布局后才接入。
5. Rift 的主场、子场、Hel/胜利区不能由旧 pvp*.tmj 文件名推定替代。特殊状态/奖励通过 S 任务逐项闭环。

退出条件：实例不会在最后一人离开后无限泄漏；有明确空实例 TTL/父实体死亡策略，过期重连有合法回退；暂定 TTL 标为工程参数，不误称官方值。

## M7 · AOI 与跨进程演进

先单进程拥有一个地图实例的全部模拟。每连接独立兴趣集合，按空间索引选实体、按原件消费者扩展必要 owner/segment/target 引用，避免远程部件被裁掉导致崩溃。

1. AOI 的加入/离开、视野/天赋、地图遮挡、远程弹体、首领公告/全图标记分别研究。可见性与可碰撞/可受奖励不是同一个条件。
2. 缓慢连接有独立有界发送队列；允许合并可替代状态，但可靠业务结果/必要删除和事件需有明确策略。不能排队未发出的 baseline 当已收到。
3. 开始多进程前建立 `AccountLease/WorldOwner/TransferOperation`；一次操作只有一个写者。目标先预留，源交接，数据库状态或有界租约控制故障恢复；不要让两个进程同时发奖。
4. 原件的 route/WS 重连契约决定跨宿主迁移：若需要新 socket，恢复身份、序号、投影及地图必须完整；若原件支持同 socket 转地图，可先由 gateway 保持连接。

产物：AOI 参考实现与多连接测试；W9 再做分片。验收：AOI 与全量模拟对照无漏引用/漏伤害；地图切换、连接替换和进程崩溃不会复制实体或经济操作。

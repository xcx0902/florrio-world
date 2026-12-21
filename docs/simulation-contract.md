# 模拟契约：单位、时间、身份与随机性

本文件规定 `server/core` 与 `server/sim` 的公共契约。这是**本地工程契约**，并非对官方服务器行为的推断。规则包的数值带证据状态；`UNKNOWN` 表示代码必须显式处理缺值，而不是填 0。

状态词：

| 标记 | 含义 | 代码表现 |
| --- | --- | --- |
| `MEASURED` | 由原件消费者或线上采集实际测得 | 必须附 `evidence`，缺失即加载失败 |
| `LOCAL-CHOICE` | 工程默认值，用于让本地闭环可运行 | 必须附 `note` 说明理由，报告不计为同版校准 |
| `UNKNOWN` | 当前证据不足 | `value` 必须为 `null`；转换函数返回“无值” |

规则包 `data/rules/rules.json` 提供这些参数的默认值；宿主启动时加载并在 `startup` 记录里回显 `id/version/sha256` 与每个参数的 `value/unit/status`。
模拟与发布间隔允许通过本次启动的 `--tick-ms`、`--publish-ms` 独立覆盖；
`startup.simulation.stepMs/publishMs` 回显实际生效值，规则包文件及其身份保持不变。

## 1. 身份

| 类型 | 头文件 | 说明 |
| --- | --- | --- |
| `MapId` | `core/id.hpp` | 地图目录身份，不等于 TMJ 文件名 |
| `WorldInstanceId` | `core/id.hpp` | 长期世界实例；**取代**旧项目的 wave/Match 序号作为实体所有权 |
| `AccountId` | `core/id.hpp` | 持久账号/访客身份 |
| `ConnectionId` | `core/id.hpp` | 一条物理连接；与账号、生命分离 |
| `LifeId` | `core/id.hpp` | 一次生命；重生必须分配新值 |
| `EntityId` | `core/id.hpp` | `{WorldInstanceId, slot, generation}`，内部身份 |
| `WireHandle` | `core/id.hpp` | 客户端可见句柄，`(generation << 15) | slot`，零为终止符 |

约定：

1. 零值表示“未设置”，分配器从不返回零；耗尽时抛错而不是回绕（回绕会让旧身份复活）。
2. 内部代际与 wire 代际**分离**：`EntityId.generation` 只在服务器内比较；`WireHandle` 的代际属于某次投影，同一身体在重建后可能换号。
3. 实体身份跨连接存活；连接只持有“当前生命/身体”的票据。
4. slot 0 保留。`WireHandle` 的 slot 上限为 `2^15-1`、代际上限为 `2^17-1`，与原客户端句柄布局一致（32769→slot 1 gen 1，65537→slot 1 gen 2）；更大范围未经证实。
5. 长期世界不以“第几波”决定所有权；实例注册表 `world/instances` 只按 `WorldInstanceId` 分配与恢复。

## 2. 坐标空间

四个空间刻意分开，禁止隐式换算：

| 空间 | 表示 | 来源 |
| --- | --- | --- |
| tile | `TilePosition` | 原件 TMJ 的 tile 坐标 |
| simulation | `Vec2`（binary64） | 权威模拟 |
| wire | f32 | 组件 4/25 的 transform 值 |
| screen | 客户端相机 + 视口 | 只属于渲染，服务器不建模 |

`core/coordinates.hpp` 的 `Scale` 只在状态为 `MEASURED` 或 `LOCAL-CHOICE` 且有正值时才返回数值；`UNKNOWN` 时 `tile_to_sim()`、`sim_to_tile()`、`sim_to_wire()` 全部返回空值，调用方必须显式处理，不能当 0 用。

当前规则包 `data/rules/rules.json` 登记两个比例：

- `coordinates.tileToSimulationUnits = 512`，`MEASURED`。当前 Garden TMJ 的 `tileWidth=512`，`respawn_area` 的中心为 `(20736,24320)`。完整的 121×121 编译资产见 [Garden 地图](garden-map.md)。
- `coordinates.simulationToWireUnits = 1`，`MEASURED`。原版消费的实体位置与相机位置使用同一世界单位；移动录像与实测见 [花朵移动校准](protocol/evidence/flower-movement-calibration.json)。

**禁止**：从旧项目乘 5、从 512 像素 tile 猜游戏半径、或用自绘截图拟合出的比例冒充官方值。没有独立证据的其余换算仍保持 `UNKNOWN`。

## 3. 时间

两套时钟严格分离：

- `core::MonotonicClock`（生产实现为 `steady_clock`）驱动模拟与投影调度。测试用 `ManualMonotonicClock` 得到可重放的调度结果。AI 在世界步进中执行，存储提交遵循各自的事务契约。
- `core::WallClock`（`system_clock`，毫秒 Unix 时间）只用于到期类语义：日挑战、商店轮换、凭证过期。暂停或挂起不会让过去的时间被无限补做。

`core::FixedScheduler` 的契约：

1. 首次 `advance()` 只建立基线，不产生 step。
2. 模拟步长 `simulation_step` 与发布间隔 `publish` 独立配置。
3. `max_catch_up_steps` 限制单次追赶步数；超出部分计入 `discarded_steps` 并产生一次 `resyncs`，绝不补做。
4. 时钟回退只做重新基线并计入 `backward_jumps`，不重放该区间。
5. 整型溢出用饱和加法（`core/numeric.hpp` 的 `saturating_add`），不静默回绕；tick 用 `uint64`。
6. 长暂停后 `WallTimer` 至多触发一次，然后从“现在”重新计period，避免积压。

开发默认值（均为 `LOCAL-CHOICE`，见规则包）：

| 参数 | 值 | 说明 |
| --- | --- | --- |
| `simulation.stepMs` | 30 | 本地固定步长，启动时可用 `--tick-ms` 覆盖 |
| `publish.intervalMs` | 30 | 独立配置，启动时可用 `--publish-ms` 覆盖 |
| `simulation.maxCatchUpSteps` | 8 | 单次最多追赶 8 步 |

30/30 ms 是当前默认模拟/发布配置，不是恢复出的原服常数。启动参数只对本次运行生效，
要求正整数毫秒，并在监听前验证调度器的追赶窗口上限。发布在模拟步结束时检查，
实际频率不会高于模拟频率；间隔不是步长整数倍时沿用累计余量调度。
非线性花瓣弹簧每个模拟步执行一次，
改变步长会改变固定步长轨迹；录像回归仍采用捕获的原生 dt。
此前 Desert 校准文档中的 30/30 ms 启动证据，以及性能修复记录中的 60/60 ms，
都描述当时配置。此前 30/60 ms 与编译选项实测见
[30 ms 性能记录](../reports/world-30ms-compiler-performance-2026-12-10.md)。

## 4. 数值

1. 权威状态是 binary64（`Vec2`）。没有证据表明官方用 f32 还是 f64；混用 f32/f64 做权威判定属于禁止项。
2. 出到 wire 必须经 `core::wire_f32()`：非有限值、超出 f32 范围一律拒绝，不产生 `inf`。
3. 角度为弧度，规范化到 `[-π, π)`；`normalize_angle()` 对 NaN/Inf 返回空值。
4. 取整只在 `quantize(value, scale)` 中发生，供摘要与整数 wire 字段使用；溢出与 NaN 返回空值。
5. 钳位 `clamp()` 把 NaN 映射到下界（唯一允许的“吸收”行为，且仅用于展示/边界，不用于判定）。
6. `tiny_speed = 1e-6` 是**本地**“视为静止”的阈值（`LOCAL-CHOICE`）。原件输入的实际停止阈值未恢复，见 §7。
7. 碰撞用 `overlaps()`（严格小于半径和）与 `Aabb::intersects()`（闭区间）；形状与半径分别保存，不与 UI 绘制尺寸共用。

## 5. 随机性

`core::RngStreams` 是可分离的 SplitMix64 流：`ecology`、`combat`、`effects`、`economy`。种子相同则逐位可重放；**某个流抽样的次数不会改变另一个流的下一个值**，因此“附近怪物数量变化”不会改变同一笔已提交交易的经济抽样。

- 世界实例拥有自己的种子；实例内不同用途用不同流。
- 凭证与会话令牌的熵来自 `core::EntropySource`（生产为 `std::random_device`），与任何玩法流无共享接口、无共享种子。
- 已知限制：SplitMix64 的流派生是本地工程选择，不是官方实现；官方 PRNG 未恢复。

## 6. 控制权限与生命

`sim::LifeAuthority` 管理控制票据，`PlayerRegistry` 在其上管理玩家生命周期：

1. 一条连接同时只持有一张票据（`AccountId + LifeId + EntityId`）；换生命即吊销旧票据。
2. 一个生命同时只被一条连接控制；被占用时 `activate` 返回 `life_owned`。
3. 输入必须同时匹配连接票据与 `LifeId`：旧生命输入返回 `stale_life`，被 `kill` 后返回 `dead`，断线释放后返回 `unauthorized_connection`。
4. 输入的距离上限 `max_input_distance` 可注入；超出返回 `invalid_distance`，且**不移动**身体。
5. 零方向是显式 `stopped`，不会通过归一化产生 NaN。
6. 死亡撤销输入和所属花瓣、弹体，保留零血尸体供原客户端消费；离场或重生清除尸体。权威生命状态与投影分开，详见[玩家生命](player-life.md)。

## 7. 单位与输入的未知项

当前证据：

- 当前 `input` 命令的字段边界、相对极坐标语义（`angle`、`distance`）及原客户端左右键位，见[玩家输入](player-life.md#2-输入命令)。
- Garden 出生点 `(20736,24320)`、可移动区域样本与 3345 个碰撞多边形；见 `docs/garden-map.md`。

仍未恢复：

- 官方 movement speed/acceleration、真正的停止阈值与连按语义；
- 相机缩放与世界→屏幕的精确换算（当前只消费原件已算好的输入目标）；
- 官方 tick 率与投影节奏。

## 8. 重放与状态摘要

`sim::ReplayLog` + `sim::run_replay()` 是确定性夹具：

- 输入是固定 JSON（`tests/fixtures/authority-replay.json`），包含种子、生命列表与按文件顺序应用的运动命令；
- 输出 `StateDigest`：规范文本（`world.state-digest/1`）+ SHA-256，身体按 `EntityId` 排序、票据按 `ConnectionId` 排序，坐标按 IEEE-754 位模式输出；
- `tests/fixtures/authority-replay.expected.json` 固定了期望摘要；只有伴随本文件的显式契约变更才可重新生成；
- `world_simulation` 验证同一日志重复运行得到相同摘要、移动改变摘要，及这组不包含随机事件的运动命令不受种子影响。

摘要用于同一可执行文件内的一致性比较，不宣称跨编译器/跨浮点收缩设置逐位相等。

## 9. 世界与地图

- 地图：宿主从 `data/maps/index.json` 读取当前编译地图；Garden 与其他地图共用加载器和编译器。碰撞由原资源的 tile 和碰撞对象生成。生成方式见[世界地图](world-maps.md)。
- 世界：`florr::world::WorldInstance` 拥有 `EntityStore`、`LifeAuthority`、`PlayerRegistry`、实体 profile、掉落容器、事件日志和有界队列。网络层只调用 `enqueue_join/leave/input/kill/respawn`；`step(dt)` 是唯一改变权威状态的入口。
- 生命：`PlayerRegistry` 实现 `alive → dead → alive(new LifeId)`、`disconnected` 保留、`voluntary/expired` 删除；重复账号连接重绑控制票据而不是创建第二身体。详见 `docs/player-life.md`。

## 10. 契约回归

| 契约 | 证据 |
| --- | --- |
| 固定输入重放一致 | `tests/native/simulation_test.cpp` 重复运行 + 已提交期望摘要 |
| 官方未知参数显式登记 | `data/rules/rules.json` 的 `status: UNKNOWN` 项，加载器拒绝“有值但标 UNKNOWN”与“标 MEASURED 无证据” |
| 无效/旧生命输入不能移动另一个活体 | `LifeAuthority` 的 `stale_life` / `dead` / `unauthorized_connection` 用例 |
| 单位/时钟/身份/RNG 有明确契约 | 本文件 + `server/core` 各头文件 + `world_core` 契约测试 |

## 11. 残余未知

1. 官方 tick 率、投影节奏、AI 节奏与保存节奏均未采集。
2. 官方精确速度、加速度和停止阈值仍未知；移动速度使用录像拟合值，不从客户端绘制速度推导服务端常数。
3. 官方 PRNG 与种子派生未知；当前仅保证本地流分离与可重放。
4. 官方对同时连接、旧 epoch、权限票据的具体策略未采集；当前实现采用“一生命一控制者”规则。
5. 浮点收缩/FMA 与跨平台逐位一致性未验证。

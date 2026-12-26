# World 性能基准

`world_benchmark` 使用当前 `data/maps/index.json` 中启用的真实地图、目录和规则，
直接运行正式 `WorldInstance`、`WorldRouter` 和 `Session`。默认不构建，不加入 CTest。

## 构建与运行

```sh
cmake -S . -B build/performance -DCMAKE_BUILD_TYPE=Release \
  '-DCMAKE_CXX_FLAGS_RELEASE=-O3 -g -DNDEBUG' -DWORLD_BUILD_BENCHMARKS=ON
cmake --build build/performance --target world_benchmark --parallel 4

# 分别测量每张启用地图；固定种子，预热 200 tick，测量 1000 tick。
build/performance/world_benchmark --map all --players 0

# 玩家使用真实会话、初始配装、可靠输入、服务端投影及发布后的累计确认。
build/performance/world_benchmark --map garden --players 32
build/performance/world_benchmark --map garden --players 32 --moving

# 200 人同图，使用出生区附近的重入点，观察 publishedProjection。
build/performance/world_benchmark --map garden --players 200 --clustered \
  --random-moving --loadout mixed --warmup 100 --ticks 300

# 激活全部启用地图，经过正式 router.step 逐图推进，玩家进入指定主地图。
build/performance/world_benchmark --map garden --all-worlds --players 0
build/performance/world_benchmark --map garden --all-worlds --players 32

# 玩家均匀分配到全部启用地图，五个槽位均装备，使用独立固定种子随机转向。
build/performance/world_benchmark --map garden --all-worlds --distribute \
  --players 64 --random-moving --loadout mixed

# 同一二进制、相同场景对照串行与并行；0 为自动，1 为串行。
build/performance/world_benchmark --map garden --all-worlds --players 32 --world-threads 1
build/performance/world_benchmark --map garden --all-worlds --players 32 --world-threads 4

# 300 人均匀分图并分散落点；对照串行、冻结串行、冻结后跨轮重叠。
build/performance/world_benchmark --map garden --all-worlds --distribute --spread \
  --players 300 --random-moving --loadout mixed --step-ms 50 \
  --world-threads 10 --warmup 100 --ticks 300 --pipeline overlap

# 高密度私有掉落：用 frozen 隔离发布，再用 overlap 观察与下一步模拟的竞争。
build/performance/world_benchmark --map garden --all-worlds --distribute --spread \
  --players 760 --drops-per-player 80 --loadout mixed --step-ms 60 --publish-ms 120 \
  --world-threads 10 --warmup 60 --ticks 84 --pipeline frozen

# 交替顺序重复三轮，保存原始分布、命令、二进制 hash、峰值 RSS 和进程 CPU。
python3 tools/performance/pipeline_compare.py --world-threads 10 \
  --output /tmp/pipeline-throughput
python3 tools/performance/pipeline_compare.py --world-threads 10 --paced \
  --output /tmp/pipeline-paced
```

每个场景输出一行 JSON，可重定向为 `.jsonl`。`--seed` 控制主地图的随机种子；
`--all-worlds` 中其他地图沿用正式 router 的种子 1。`--ticks`、`--warmup` 可调整采样量；
`--min-seconds 20` 使测量同时满足 tick 数和至少 20 秒墙钟时长，适合外部采样。
默认采用当前规则中的模拟和发布间隔；`--step-ms 60` 仅为基准覆盖模拟步长。
`--publish-ms 100` 可覆盖发布间隔，模拟步长和发布节奏应分别与线上配置对齐。
发布采用规则中的独立间隔，与正式 host 一致，每次发布后处理客户端累计确认。
JSON 的 `budgetMs` 为实际测试步长，`publishMs` 和 `publishes` 记录发布间隔和计时内发布次数，
同时记录规则版本和 hash。
比较相同模拟时长时，60 ms 场景的预热和计时 tick 数应取 30 ms 场景的一半。
`--world-threads 0..64` 控制地图模拟和发布共用的线程池上限。JSON 的 `worldThreads` 是解析后的上限，
`workerThreads` 是实际常驻 worker 数（串行时为 0）。线程随激活地图数、最大单图实体数和投影任务数逐步创建。
模拟优先分配地图，空闲线程协助执行同图花瓣及碰撞分块。地图任务自己也处理分块，最后按原顺序结算。
外部处理器仍在会话所属线程按地图顺序执行。转图、锻造结算、档案读取与输入准备
在模拟边界完成；流水线冻结本轮发布数据后，允许下一轮模拟与本轮投影重叠。
`worldDigests` 在计时外输出各图最终状态的 SHA-256；串行模式下无玩家、相同步长/种子/tick 数时
可直接对比。玩家身份由普通访客流程随机生成，有玩家场景不能据此要求跨进程 digest 一致。

## 测量口径

- `simulation` 覆盖 `Sessions::prepare_squads` 和 `WorldRouter::step`。单图和多图均经过正式调度器。
- `projection` 记录 `Sessions::publish` 的墙钟耗时，包括批量读取、按地图和观察者分批投影、快照编码和社交更新。
  基准使用内存 SQLite，网络发送由正式 host 计时。未发布的 tick 仅含计时开销。
- `receive`：服务端处理输入和确认的 `Session::receive` 累计耗时。
- `total`：整轮墙钟耗时，另外包含基准客户端的编码、响应解码和管理开销。
- 各分布包含平均值、P50/P95/P99、最大值和超过规则中模拟间隔的 tick 数。
- `firstStepMs`：导航预先准备好后的第一次模拟，包含首次生态填充；不包含地图加载与导航构建。
- `slowestTicks`：最慢五个 tick 的模拟、投影、进程 CPU 耗时及同 tick 世界事件计数；
  摘要整理在计时区间外。`begin/end/maxEntities` 用于识别生态规模变化。
  多线程时进程 CPU 为各线程累计，可能大于该 tick 的墙钟耗时。
- `aliveFraction` 和 `respawns` 校验玩家负载。死亡后通过普通重生队列继续，
  不增加生命值或修改战斗规则；默认原地攻击，`--moving` 改为连续转向移动。
- `publishedProjection` 单独统计实际发布的 tick；`cpu` 为各线程累计进程 CPU 时间。
- `publishedControl`、`profileRead`、`freeze`、`controlAndFreeze`、`worldProjection` 也只采样实际发布。
  `controlAndFreeze` 是同一轮控制和冻结之和，结束后可调度下一步模拟。批量资料读取和各图视野索引
  准备可并行，`profileRead` 已计入控制时间。`control` 仍按所有模拟 tick 摊销。
- 管理接口 `world/admin/performance` 中，`publishProfileRead` 记录档案版本、公会与邀请的批量读取，
  `worldProjection` 记录地图投影到全部工作线程完成的墙钟耗时，`delivery` 记录入队与启动异步写的耗时。
  `databaseCallbacks` 仅覆盖模拟期的数据库回调。`aoi` 和 `snapshotEncoding` 累计各线程的工作耗时，
  并行时可能超过 `publish` 墙钟耗时。
- `simulationCpu` / `projectionCpu` 分别记录模拟与投影阶段的累计进程 CPU 分布。
  用阶段 CPU 均值除以同阶段墙钟均值，可估算有效用核；例如比值约 1 表示平均占用一个核，
  不是整机 CPU 的 100%。不要用整机平均 CPU 较低推断单 tick 有余量。
- `worldLoads` 输出每图初始/结束人数、最少存活数、存活比例、装备槽位数、
  全部花瓣与玩家花瓣实体数、实际移动人数和累计移动距离。距离按玩家结束所在地图汇总，
  不包含重生或转图跳跃。
- `admissionRetries` 记录出生区拥挤后在预热阶段通过普通离场、Ready 流程重试的次数；
  `movedClients` 为计时内实际移动人数。计时内缺少已入图玩家、初次采样配装不足五槽，
  或移动场景测量至少 10 tick 后仍有玩家没有移动，基准会报错退出。

默认玩家在主图普通出生区聚集。`--clustered` 在出生点附近按 70 单位间隔设置重入点，
仍执行安全落点和全员入图校验。`--distribute` 配合 `--all-worlds` 按公共地图名顺序轮流分配，
使用正式访客入场流程。新会话只能从存档恢复主图，基准在 Ready 前通过 WorldRouter
将其余访客分配到指定地图。每图内部仍从出生区开始，保留自然怪物和传送门。
`--random-moving` 每 10..49 tick 随机改变方向和鼠标距离，沿途持续攻击；
每个玩家的移动随机流独立于世界模拟。`--loadout starter` 使用初始配装，
`mixed` 使用 Common Basic、Light、Missile、Pollen、Rose，经过正式库存与装备接口写入临时存档。
`--drops-per-player 0..80` 默认关闭，启用时至少预热 5 步，在预热最后 4 步前一次性放置
玩家专属的 Basic 掉落，间距 165。之后仍按普通规则拾取、过期和死亡结算，不持续补足。
这是放大快照的合成负载，不是对线上实体构成的推断。对比时同时检查 `frozenEntitiesMean`、
`snapshotBytesMean`、发布次数及玩家存活比例，不要只按入场人数换算。
死亡和重生按会话当前所在地图处理。每个逻辑玩家使用一个物理会话并及时确认，
避免未确认投影积压触发背压，误把负载降低当成性能改善。
若报 `Incomplete benchmark admission`，应增加预热或减少人数；
该场景不能作为请求人数下的有效性能结果。

`--spread` 按固定候选顺序在各图范围内设置重入点，仍走正式安全落点判定，
适合 300 人分散场景；它与 `--clustered` 互斥。只使用 `--distribute` 时，
各图内部仍在出生区聚集，狭小出生区可能无法完成全员入场。

## Tick / Publish 流水线

正式 host 默认启用，使用 `--tick-publish-pipeline off` 回到串行。
Node 启动器支持同名 CLI 参数及 `tickPublishPipeline: 'on' | 'off'` 选项。
手动开发时钟保持同步推进。线程池仍受 `--world-threads` 限制，另有一个模拟协调线程；
会话所属线程可协助投影，不会新建第二个同等大小的线程池。

基准 `--pipeline serial|frozen|overlap` 默认为 `serial`：`frozen` 隔离冻结成本，
`overlap` 在冻结完成后启动下一轮模拟。每张地图共享一份只读快照，保存本轮 AOI、
远处队友花朵与保留动画的引用闭包，不复制视野外的渲染数据或重建全图空间索引。
慢客户端没有投影额度时不冻结其旧事件区间；恢复投影后再按它的游标补齐。

默认基准尽快推进，用 `total.meanMs` 比较稳态吞吐，不能把它解释为单个快照延迟。
`--paced` 保留配置节拍，适合检查低负载下的额外 CPU、尾部等待与内存成本。
流水线在冻结后启动的是下一 tick，因此结束时比串行多完成一次模拟，不能直接要求
两种模式的最终摘要相同；原生并发测试另外以相同步数比较世界摘要和回调顺序。
`--step-ms 50` 且规则发布间隔为 30 ms 时，每模拟步最多发布一次，实际为 50 ms 一次。
`publishMs` 仍表示规则间隔，实际次数看 `publishes`。

新增测量字段：

- `freeze` 包含 AOI 选择、共享快照构建与存储估算；其中一部分替代原先投影阶段的读取工作。
- `snapshotRelease` 为发布完成后释放快照的墙钟耗时，已经计入 `projection`。
- `control` 为转图、锻造、档案与输入等串行准备，已经计入 `projection`。
- `callbackWait` 为协调线程等待会话线程执行模拟回调的时间，含回调本身，已经计入 `simulation`。
- `joinWait` 为发布结束后等待下一模拟完成的时间；`overlap` 为模拟与冻结后发布实际重叠的区间。
- `snapshotAge` 从被发布模拟的开始计到投影完成，反映端到端时长；它可以在吞吐改善时变大。
- `overlap` 的 `dispatchInterval` 记录相邻两次模拟的实际启动间隔，`dispatchHz` 用间隔数除以总秒数。
  用 `--paced --step-ms 50` 检查 20 Hz 时，结合间隔的 P95、P99 和最大值判断抖动。此时 `total` 包含定时等待。
- `snapshotBytesMean/Max` 估算快照自有存储，不含共享地图与分配器头，峰值 RSS 由外部比较脚本记录。
- `frozenEntitiesMean` / `frozenViewsMean` 为实际保留的实体/渲染视图数。
- 重叠模式下 `simulationCpu` / `projectionCpu` 输出 `null`，阶段进程 CPU 无法分摊；`cpu` 仍有效。

`pipeline_compare.py --before /path/to/saved/world_benchmark` 可加入修改前二进制。
先保存采用相同场景参数、编译配置且支持 300 人及 `--spread` 的基准；比较脚本不会替你构建。
保存的修改前版本不支持 `--paced`，固定节拍对照使用同一新二进制的三个模式。
`summary.json` 的 `meanMs` 为各次运行均值的平均，`medianRunP99Ms` 是各次 P99 的中位数，
并非把所有原始 tick 合并后计算的 P99。每次结果均保留在对应 `.jsonl` 中。

管理接口新增 `publishControl`、`snapshotFreeze`、`snapshotRelease`、`simulationCallbackWait`、
`boundaryRequestWait`，以及 `pipeline` 的有效模式、快照存储估算与请求队列峰值。
HTTP、游戏请求、回执与断线的权威状态变更在模拟边界应用，网络异步写和延迟探针继续运行。
`boundaryRequestWait` 可检查这类请求的实际等待；它也可能包含尚未到达下次 deadline 的等待。
流水线下 `cycle` 是本轮模拟开始到本轮发布结束的端到端耗时，可能与相邻轮次重叠；
稳定频率应看 `tickInterval` 和 tick rate，不应把 `tick + publish` 当作相邻 tick 间隔。

基准使用独立的内存 SQLite，正式拾取、击杀、检查点等处理器仍然接入；
它不测磁盘提交延迟、HTTP/WebSocket 传输、慢客户端或原客户端渲染。
所有场景应串行运行，采样器附加期间的结果应与无采样计时分开。

300 人分散移动的修改前后对照、冻结与内存开销，以及并发验证结果见
[Tick / Publish 流水线实测](../../reports/tick-publish-pipeline-2026-12-19.md)。
500 人集中与分散场景对照见 [2026-12-25 扩容复测](../../reports/world-performance-scaling-2026-12-25.md)。

## 历史转图与高频确认

`world_transfer_benchmark` 隔离测量正式 `WorldRouter::confirm_projection`，检查普通世界确认
是否随历史转图数量变慢。夹具通过正式接口生成 0、1,024、7,713、16,384 条已拒绝记录，
分别覆盖同一账号与其他账号的历史；没有活动转图，不运行模拟、网络或数据库。
每组预热 256 次、测量 4,096 次，检查确认没有改变历史条数，每组输出一行 JSON。

```sh
cmake --build build/performance --target world_transfer_benchmark --parallel 4
build/performance/world_transfer_benchmark > transfer-confirmations.jsonl
```

`confirmMeanUs` 为单次确认的平均微秒数。比较相同机器、编译配置下的历史数量趋势；
该结果不代表线上 tick rate 或定时器 P99，活动转图完成、重试与私有地图回收由原生测试覆盖。
线上定点采样与修复前后对照见 [历史转图确认性能报告](../../reports/server-tick-dispatch-2026-12-19.md)。

## macOS 调用栈

```sh
dsymutil build/performance/world_benchmark
build/performance/world_benchmark --map sewers --min-seconds 30 > sewers.jsonl &
benchmark_pid=$!
```

看到标准错误输出 `measuring ...` 后，在进程退出前采样：

```sh
sample "$benchmark_pid" 10 1 -fullPaths -file sewers.sample.txt
wait "$benchmark_pid"
node tools/performance/sample-summary.mjs sewers.sample.txt --root 'WorldInstance::step'
node tools/performance/sample-summary.mjs sewers.sample.txt --root 'WorldInstance::mob_summon'
node tools/performance/sample-summary.mjs sewers.sample.txt --root 'WorldInstance::step' --json
```

汇总器默认只取第一个线程，`--root` 可限定调用子树；同一函数在递归栈中的 inclusive
计数只计算一次，并校验所有 self 计数之和。inclusive 占比包含子调用，不能相加。

首次完整实测见 [2026-12-10 报告](../../reports/world-performance-2026-12-10.md)。
修复与 60 ms 复测见 [性能修复记录](../../reports/world-performance-fixes-2026-12-10.md)。
地图线程池的串行、4 线程与自动模式对照见 [并行模拟实测](../../reports/world-parallel-performance-2026-12-10.md)。
同图分块调度在十个实例、集中与分布负载下的对照见 [单实例并行实测](../../reports/world-instance-parallel-performance-2026-12-18.md)。
恢复 30 ms 与 `-O3` / `-ffast-math` / `-Ofast` 对照见 [30 ms 性能记录](../../reports/world-30ms-compiler-performance-2026-12-10.md)。
容量扫描修复、八图装备随机移动及逐图实测见 [2026-12-12 报告](../../reports/world-performance-2026-12-12.md)。

## 特定 Mob / Petal 路径

同一个 `WORLD_BUILD_BENCHMARKS` 选项还提供 `world_ability_benchmark`：

```sh
cmake --build build/performance --target world_ability_benchmark --parallel 4
build/performance/world_ability_benchmark --scenario homing \
  --background 4000 --sources 64 --warmup 50 --ticks 300
```

这是隔离路径的夹具，不代表真实地图容量。它使用正式目录和 `WorldInstance::step`，
固定 30 ms，空地图，无自然生成、网络、投影和数据库。
背景通常是远离技能来源的静止 Rock；Honey 对照使用同样数量、未受 Shock 的静止 Baby Ant，
确保实际进入 Honey 判定。伤害、移动、死亡和弹体寿命在夹具中受到控制，
用于比较同一分支的成本。每个计时样本校验实体数，开启的 Barrel 和 Crab 激光另有状态检查。

| `--scenario` | `--sources` 含义 / 对照 |
| --- | --- |
| `projectile` / `homing` | 非制导 / 制导弹体数，无附近目标 |
| `expire` | 每 tick 同时到期的弹体数；在计时区间外补充下一批 |
| `mecha-search` / `mecha-retained` | 找不到附近目标 / 已有附近目标的 Common Mecha Flower 数 |
| `barrel-closed` / `barrel-open` | 未受伤 / 经正式接触伤害开启毒圈的 Barrel 数 |
| `crab-idle` / `crab-active` | 无目标 / 持续向附近友方夹具目标发射激光的 Mecha Crab 数 |
| `summon-search` | 无附近敌人的友方 Ant Baby 数，覆盖通用召唤物搜敌分支 |
| `petal-basic` / `petal-laser` / `petal-clay` / `petal-cog` | 玩家数，每人五槽对应 Common 花瓣 |
| `petal-powder` | 玩家数，每人装备五槽，正式非叠加规则只保留一份有效 Powder |
| `petal-compass` / `petal-compass-super` | 玩家数，每人五槽 Ultra / Super Compass |
| `petal-missile` | 玩家数，每人五槽 Common Missile，同时装备并按住攻击，测同步齐射 |
| `petal-stick` | 玩家数，每人同步装备五槽 Common Stick，测同一 tick 内反复寻找召唤落点 |
| `petal-eye-idle` / `petal-eye-search` / `petal-eye-chain` | 玩家数；每人一 Eye、一 Magic Leaf、三 Basic。不攻击 / 攻击但无目标 / 每人七个不会死亡的近处目标 |
| `honey-idle` / `honey-search` | 同数量惰性地面 Basic / 真实放置 Honey 数，背景 Baby Ant 均在其范围外 |
| `silverfish-carried` / `silverfish-search` | 持有 Garbage / 移除 Garbage 后搜寻的 Silverfish 数，均保留有效战斗目标 |
| `burrow-shocked` / `burrow-idle` | Shock 跳过 AI / 正常未触发的 Fire Ant Burrow 数，均无附近友方目标 |
| `web-sparse` / `web-dense` | 地面 Electric Web 数，彼此分散 / 完全重叠，周围无有效目标 |
| `mound-evacuate-blocked` | 出口被半径 720 的 mob 阻挡时，待撤离的 Common Termite Baby 数 |
| `mound-populate` | 在实际巢穴资源上测初次建群；`--rarity 0..7`，`--ticks` 为独立世界次数 |

普通场景 `--sources` 上限 512，花瓣场景上限 64 人；背景上限 16,000。
`--min-seconds 8` 可延长采样，但不适用于 `mound-populate`；
blocked 场景建议 `--warmup 0 --ticks 3 --sources 1`，每个样本只计
`evacuate_termite_mound`，对应 Router 主线程的同步撤离操作，不包含地图 step。
建群场景复用已加载地图，计时 `populate_termite_mound`，不计地图或目录加载。
JSON 的 `operation` 区分 `step` 与 `evacuate`，CPU 是进程时间；
样本数足够后再比较百分位，不应把三次样本的 P99 当作可靠尾延迟。

Eye / Missile 建议 `--warmup 100 --ticks 200`，确保初次换装重装完成。
Stick 使用 `--background 4000 --sources 8 --warmup 50 --ticks 350`，
检查 `summons` 和 `maxActionsPerTick`，并用 `actionMaxMs` 观察低频召唤尖峰。
计时期间至少要有一次全员五槽同时召唤成功。
Eye 遵守非叠加规则并通过 Magic Leaf 提供真实法力；基准检查有效 Eye 数、剩余法力和放电事件。
Silverfish 两臂必须保持战斗目标，否则不会进入寻袋路径；
`silverfish-carried` 必须满足 `warmup + ticks < 330` 且不能使用 `--min-seconds`，
避免 Garbage 十秒后开始生成 Fly 而破坏静态对照，建议同样使用 100 / 200。
Shock 对照同时跳过 Burrow 的普通 AI，不能把两臂差值完全归于单个函数。

新增 JSON 字段 `minEntities` / `maxEntities` 记录实体数量范围；Missile 发射与到期允许数量变化。
`activeEyes`、`carriedGarbage`、`placedHoney` 是结束时的行为状态计数。
`lightningArcs` / `launches` / `actionTicks` / `maxActionsPerTick` 统计测量期的放电与发射，
`actionMeanMs` / `actionCpuMeanMs` / `actionMaxMs` 单独统计这些触发 tick 的整步耗时。
事件汇总在计时区间外；触发 tick 的均值可以暴露被全体均值或 P95 隐藏的同步尖峰，
它不等于技能函数的独立耗时，也不代表线上触发概率。

场景必须串行运行；采样器附加运行与正式计时分开。
逐路径结果、最近提交关联、生产修复与相同负载复测见
[Mob / Petal 性能审计与修复](../../reports/world-ability-performance-2026-12-12.md)。

## 回调等待与 CPU 利用率

`world_callback_benchmark` 用正式 `WorldRouter` 在八张独立夹具地图运行相同计算负载，
对比无 squad 处理器与返回空列表的 squad 处理器。两者游戏判定相同，后者经过正式同步回调派发。
每图两只不同主人召唤物在昂贵 Honey 判定之前验证已有目标，每 tick 恰好触发四次 squad 查询。
回调没有数据库或 I/O，便于识别按地图顺序等待造成的并行损失。

```sh
cmake --build build/performance --target world_callback_benchmark --parallel 4

# 这四条命令串行执行，并重复三轮；不要同时运行其他基准。
build/performance/world_callback_benchmark --threads 1 --callbacks 0
build/performance/world_callback_benchmark --threads 1 --callbacks 1
build/performance/world_callback_benchmark --threads 8 --callbacks 0
build/performance/world_callback_benchmark --threads 8 --callbacks 1
```

默认每图 2,000 个 Baby Ant、32 个远处 Honey，预热 10、测量 100 tick。
`--worlds 1..8`、`--background 0..4000`、`--honey 1..128` 可改变负载；
`--threads 0..64` 与正式 Router 口径一致。基准逐 tick 校验实体数，并检查总回调次数。
JSON 输出 `meanMs`、`cpuMeanMs`、`effectiveCores`、`p95Ms`、`maxMs` 和最终 `worldDigests`；
相同步数的四种配置应该具有完全相同的各图摘要。
`effectiveCores = 进程 CPU 总时间 / 模拟墙钟总时间`，包含 worker 和调用线程。
它是单进程有效用核估计，受调度、核性能与屏障影响，不等于系统 CPU 使用率。

剩余技能热点、密集 Web、回调等待和真实地图的分阶段 CPU 实测见
[Tick 热点与 CPU 利用率审计](../../reports/world-tick-hotpaths-audit-2026-12-12.md)。

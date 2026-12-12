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

# 激活全部启用地图，经过正式 router.step 逐图推进，玩家进入指定主地图。
build/performance/world_benchmark --map garden --all-worlds --players 0
build/performance/world_benchmark --map garden --all-worlds --players 32

# 玩家均匀分配到全部启用地图，五个槽位均装备，使用独立固定种子随机转向。
build/performance/world_benchmark --map garden --all-worlds --distribute \
  --players 64 --random-moving --loadout mixed

# 同一二进制、相同场景对照串行与并行；0 为自动，1 为串行。
build/performance/world_benchmark --map garden --all-worlds --players 32 --world-threads 1
build/performance/world_benchmark --map garden --all-worlds --players 32 --world-threads 4
```

每个场景输出一行 JSON，可重定向为 `.jsonl`。`--seed` 控制主地图的随机种子；
`--all-worlds` 中其他地图沿用正式 router 的种子 1。`--ticks`、`--warmup` 可调整采样量；
`--min-seconds 20` 使测量同时满足 tick 数和至少 20 秒墙钟时长，适合外部采样。
默认采用当前规则中的模拟和发布间隔；`--step-ms 60` 仅为基准覆盖模拟步长。
发布采用规则中的独立间隔，与正式 host 一致，每次发布后处理客户端累计确认。
JSON 的 `budgetMs` 为实际测试步长，`publishMs` 和 `publishes` 记录发布间隔和计时内发布次数，
同时记录规则版本和 hash。
比较相同模拟时长时，60 ms 场景的预热和计时 tick 数应取 30 ms 场景的一半。
`--world-threads 0..64` 控制地图模拟工作线程上限；JSON 的 `worldThreads` 是解析后的上限，
`workerThreads` 是实际常驻 worker 数（单地图或串行时为 0）。线程按激活地图数逐步创建，
不逐 tick 创建。外部处理器仍在调用线程按地图顺序执行，转图与投影在所有地图完成后执行。
`worldDigests` 在计时外输出各图最终状态的 SHA-256；无玩家、相同步长/种子/tick 数时
可直接对比。玩家身份由普通访客流程随机生成，有玩家场景不能据此要求跨进程 digest 一致。

## 测量口径

- `simulation`：单地图 `WorldInstance::step` 或全部激活地图的 `WorldRouter::step`。
- `projection`：发布时所有玩家的 `Session::tick`，包含服务端快照编码；不发布的 tick 仅含计时开销。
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
- `worldLoads` 输出每图初始/结束人数、最少存活数、存活比例、装备槽位数、
  全部花瓣与玩家花瓣实体数、实际移动人数和累计移动距离。距离按玩家结束所在地图汇总，
  不包含重生或转图跳跃。
- `admissionRetries` 记录出生区拥挤后在预热阶段通过普通离场、Ready 流程重试的次数；
  `movedClients` 为计时内实际移动人数。计时内缺少已入图玩家、初次采样配装不足五槽，
  或移动场景测量至少 10 tick 后仍有玩家没有移动，基准会报错退出。

默认玩家在主图普通出生区聚集；`--distribute` 配合 `--all-worlds` 按地图名顺序轮流分配，
使用正式存档恢复地图与访客入场流程。每图内部仍从出生区开始，保留自然怪物和传送门。
`--random-moving` 每 10..49 tick 随机改变方向和鼠标距离，沿途持续攻击；
每个玩家的移动随机流独立于世界模拟。`--loadout starter` 使用初始配装，
`mixed` 使用 Common Basic、Light、Missile、Pollen、Rose，经过正式库存与装备接口写入临时存档。
死亡和重生按会话当前所在地图处理。每个逻辑玩家使用一个物理会话并及时确认，
避免未确认投影积压触发背压，误把负载降低当成性能改善。
若报 `Incomplete benchmark admission`，应增加预热或减少人数；
该场景不能作为请求人数下的有效性能结果。

基准使用独立的内存 SQLite，正式拾取、击杀、检查点等处理器仍然接入；
它不测磁盘提交延迟、HTTP/WebSocket 传输、慢客户端或原客户端渲染。
所有场景应串行运行，采样器附加期间的结果应与无采样计时分开。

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
背景是远离技能来源的静止 Rock；伤害、移动、死亡和弹体寿命在夹具中受到控制，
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
| `mound-evacuate-blocked` | 出口被半径 720 的 mob 阻挡时，待撤离的 Common Termite Baby 数 |
| `mound-populate` | 在实际巢穴资源上测初次建群；`--rarity 0..7`，`--ticks` 为独立世界次数 |

普通场景 `--sources` 上限 512，花瓣场景上限 64 人；背景上限 16,000。
`--min-seconds 8` 可延长采样，但不适用于 `mound-populate`；
blocked 场景建议 `--warmup 0 --ticks 3 --sources 1`，每个样本只计
`evacuate_termite_mound`，对应 Router 主线程的同步撤离操作，不包含地图 step。
建群场景复用已加载地图，计时 `populate_termite_mound`，不计地图或目录加载。
JSON 的 `operation` 区分 `step` 与 `evacuate`，CPU 是进程时间；
样本数足够后再比较百分位，不应把三次样本的 P99 当作可靠尾延迟。

场景必须串行运行；采样器附加运行与正式计时分开。
逐路径结果、最近提交关联、生产修复与相同负载复测见
[Mob / Petal 性能审计与修复](../../reports/world-ability-performance-2026-12-12.md)。

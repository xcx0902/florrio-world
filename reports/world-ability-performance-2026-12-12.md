# 特定 Mob / Petal 的 Tick 性能审计

审计基线 `a753113`，2026-12-12，本地 Release `-O3 -g -DNDEBUG`。
确认了白蚁巢撤离失败、持续制导、Ultra Compass、Factory 毒圈/激光和空目标搜敌的高开销路径。
已修复这些生产路径，并新增可重复的隔离基准和行为回归；原客户端未改动。
下方先列修复与复测结果，后续审计章节保留修复前的发现和测量。

## 修复与复测

### 实现

- `EntityQuery` 按需在一个 Petal / Mob / Projectile 阶段建立一次空间索引。
  范围查询按实体槽位排序，精确距离、目标半径、阵营、地下状态及等距优先级仍由原判定处理。
  实体生成、删除、移动、附着变换和半径变化同步更新对应项；
  延迟作用域清理按当前槽位处理，避免旧实体的清理误删同槽位的新一代实体。
- 制导弹、Ultra Compass 的 Magnet 干扰、Powder、Mecha Crab 光束、Barrel 毒圈、
  Mecha Flower 及友方召唤物搜敌改用附近候选。
  野生 Mob 搜敌保留原来的玩家、召唤物、非机甲目标分组顺序和阶段开始时的分组成员；
  友方召唤物仍能看到同阶段新生成的目标。
  毒圈和激光仍逐 tick 造成伤害，Magnet 仍立即响应。
- Mecha Antennae 每阶段只收集一次各玩家的有效最高阶；Magic Stick 召唤数量按生命分组统计一次，
  同阶段每次成功召唤立即增加计数。
- 白蚁巢整批撤离共用目的地图的放置索引，成功放置的 mob 立即加入，
  后续 mob 和掉落使用同一索引。失败时仍保留原对象并按原节奏重试。
  最终阻挡夹具下，单只撤离失败的均值为 1.32 ms，无需通过降低重试频率改变行为。
  无论是否成功转移，下一次视野查询都会重建完整索引，避免碰撞子集影响同帧投影。
- 删除实体时直接沿 `MobBrain::carrying` 解绑 Garbage，仅删除实际 Drop 才扫描掉落向量。
  死亡结算按需一次收集共享生命子体和跟随者，批量死亡不再逐只重扫全图。
- 四叉树保留地图外实体的查询能力；地图外项存于根节点，查询不能提前按根边界丢弃它们。

### 相同负载对照

4,000 个背景实体；普通来源 64 个，花瓣场景为 32 人、每人五槽。
修复前后均预热 50 tick、测量 300 tick、串行三轮，各分布取三轮摘要中位数。
这些是隔离技能路径的夹具结果，不是线上容量结论。

| 场景 | 修复前均值 ms | 修复后均值 ms | 修复后 CPU 均值 ms | 修复后 P95 ms |
| --- | ---: | ---: | ---: | ---: |
| 制导弹 | 20.498 | 2.718 | 2.708 | 3.305 |
| 同时到期弹 | 4.255 | 2.203 | 2.160 | 2.671 |
| Mecha Flower 无目标 | 11.972 | 3.185 | 3.162 | 3.881 |
| Barrel 开启 | 11.405 | 2.792 | 2.774 | 3.503 |
| Mecha Crab 持续激光 | 11.088 | 2.883 | 2.863 | 3.677 |
| 友方召唤物无目标 | 11.784 | 3.043 | 2.894 | 4.106 |
| Powder | 8.501 | 3.748 | 3.637 | 4.459 |
| Ultra Compass | 29.095 | 4.073 | 4.056 | 5.223 |

对照也完整保留：非制导弹为 **2.197 → 2.189 ms**，Basic **3.293 → 3.219 ms**，
Laser **3.919 → 3.967 ms**，Clay **3.203 → 3.198 ms**，Cog **3.611 → 3.431 ms**。
已有目标 Mecha Flower **2.489 → 2.933 ms**、关闭 Barrel **2.116 → 2.404 ms**、
Super Compass **3.699 → 4.952 ms**，没有显示改善。
Super Compass 的三轮均值为 5.025 / 3.567 / 4.952 ms，说明这组墙钟测量存在较大波动。
本次修复不据此声称所有普通 tick 都会加速。

仍有零星超过 30 ms 的墙钟样本：三轮普通场景共 15,300 tick 中有 19 个，
分布于召唤物、Basic、Powder、Compass 和 Clay；最高 118.060 ms。
因此不能把较低的均值或 P95 解读为消除了所有尾延迟。

### 放大场景与撤离

放大场景修复前为单轮 150 tick，修复后为三轮 150 tick 摘要的中位数。
撤离每轮只执行三次，修复后重复三轮；样本少，不用其 P95/P99 推断线上尾延迟。

| 场景 | 修复前均值 ms | 修复后均值 ms | 修复后 CPU 均值 ms |
| --- | ---: | ---: | ---: |
| 4,000 背景、128 制导弹 | 38.140 | 2.872 | 2.836 |
| 8,000 背景、64 制导弹 | 47.245 | 7.518 | 7.376 |
| 4,000 背景、512 弹同时到期 | 19.252 | 2.695 | 2.620 |
| 出口堵塞、1 只待撤离 mob | 547.809 | 1.319 | 0.980 |
| 出口堵塞、64 只待撤离 mob | 未测 | 13.962 | 13.446 |

128 枚制导弹从修复前 150/150 tick 超时降至修复后三轮均无超时；
8,000 背景场景从 150/150 降至三轮共 3/450，最高 45.935 ms。
64 只堵塞撤离的九次操作全部小于 16.656 ms，失败对象仍完整保留。
实际巢穴 Common–Super 各 20 次建群也重新验证，共 160/160 成功，最大 1.176 ms。

### 验证

- `cmake --build build/performance --parallel 4` 成功。
- 完整 `ctest --test-dir build/performance --output-on-failure --parallel 1`：
  **37/37 通过，104.22 秒**，包含最后补充的撤离后同帧视野回归。
- 新增回归覆盖地图外查询、精确范围边界、槽位回收后的等距优先级、地下目标过滤、
  同 tick 弹体移动与附着、Mob 移动和新生成目标、Magnet 即时响应、
  Powder 的目标边缘判定、光束端点与切线、批量共享生命清理与连续身体晋升、
  堵塞撤离的保留、恢复、去重、批次内互不重叠及失败后的非碰撞实体投影。
- 八张真实地图使用种子 1，预热 200、测量 1,000 tick，30 ms 步长、自动线程：
  最终八个 `worldDigests` 全部与已有
  `reports/local/world-performance-2026-12-12/final-empty.jsonl` 一致；
  实体总数仍为 25,152 → 27,823。
  本轮模拟均值 **16.276 → 11.266 ms**，P95 **25.837 → 14.309 ms**，
  超时 **33 → 2 / 1,000 tick**；这是单次无玩家回放对照，不代表多人投影成本。

复测原始数据在同一本地证据目录：
`after-repeats.jsonl`、`after-scaling.jsonl`、`after-populate.jsonl`、`after-empty.jsonl`；
撤离数据采用投影索引修正后的 `after-evacuation-final.jsonl`，
最终完整测试日志为 `ctest-final.log`。
`after-smoke.jsonl` 为较早的快速检查，不用于以上正式结果；
`after-scaling.jsonl` 中早期撤离数据也保留供核对。

## 修复前发现与优先级

### P1：白蚁巢撤离失败会在主线程反复执行高成本落点搜索

新增于 `021341d`。`WorldRouter::update_termite_mounds` 同步调用
[`evacuate_termite_mound`](../server/world/world_instance.cpp#L2191)，逐只调用不带位置索引的
`destination.spawn_mob_near`；失败后保留原 mob，下一 tick 再试。
[`free_near`](../server/world/spatial_constraints.cpp#L70) 最多检查约 2,178 个落点，
每次 [`position_available`](../server/world/spatial_constraints.cpp#L46) 都遍历目的地图全部 Body。
多只待撤离 mob 会再乘上待撤离数量。

复现条件：目的地有 4,000 个远处静止背景实体，出口中心被半径 720 的 Overmind 夹具占据；
仅撤离一只 Common Termite Baby。其搜索最大半径是 `16 * max(25,17.5) = 400`，
无法避开这个阻挡体，每次重试均失败。三次操作耗时 **均值 547.81 ms，P50 548.61 ms，最大 556.60 ms**，
CPU 均值 **541.24 ms**。1,000 个背景实体时 CPU 均值仍为 120.92 ms。
这里测的是 Router 中同步操作的成本，未加上该 tick 其他地图的模拟。
这是可复现的阻挡条件，不表示普通撤离必然出现，也未测其线上发生频率。

采样中 `free_near` 占撤离根子树 100%，`position_available` 98.85%，profile 查询 88.74%。
应优先给整批撤离共用目的地图位置索引，并在成功放置后更新索引；
对持续失败的撤离设置工作预算或重试节奏，防止同一失败状态每 tick 重做全部搜索。
单纯增加地图 worker 无法消除这段主线程阻塞。

### P1：制导弹体每 tick 对全图复制、搜敌并重复查树

[`update_projectiles`](../server/world/combat.cpp#L630) 每枚制导弹执行 `store_.snapshot()`，
对全部实体查 profile、地下状态，再检查阵营和距离；成本随“制导弹数 × 全图实体数”增长，
其中 profile / brain 的 `std::map` 查找还带有树查询成本。
玩家 Mecha Missile 还在此之前逐弹体扫描全图 `petal_slots_`，判断 Mecha Antennae 是否生效。

全图制导扫描是既有路径；`a7eb371` 增加了玩家机甲天线判断，`807a8fd` 将近期 Factory
Mecha Wasp 与机甲弹体行为接入这些路径。默认 Super Wasp 特殊攻击可产生 `3 * 24` 枚导弹，
因此几十枚同时制导具有实际关联。普通 Missile 的发射时自动瞄准也会扫描，但不是持续制导。

4,000 个背景实体、64 枚弹体：非制导 **2.197 ms/tick**，制导 **20.498 ms/tick**。
128 枚制导弹为 **38.140 ms**，150/150 tick 超过 30 ms；
8,000 背景、64 枚制导弹为 **47.245 ms**，同样 150/150 超时。
采样中 `update_projectiles` 占 step 的 87.37%，快照复制本身仅 3.71%；
把 `snapshot` 改成 `for_each` 只能消除复制，仍保留主要的全量查询成本。

### P1：Ultra Compass 的磁铁检查绕过了三秒计时器

[`petal_abilities.cpp:1292`](../server/world/petal_abilities.cpp#L1292) 的 Ultra 分支每个活跃 Compass
每 tick 都执行一次全图快照和 profile 查询，寻找 400 单位内的 Magnet。
后面的激活时间 / `ability_timer` 检查只限制寻找高阶 mob 的分支，没有限制磁铁扫描。
即使地图中完全没有 Magnet，这个成本也持续存在；这不是本次 Factory 修正新加的路径。

同为 32 名玩家、每人五槽、4,000 背景实体：
Ultra Compass **29.095 ms/tick**，Super Compass **3.699 ms/tick**。
Ultra 的三次运行均值为 28.201..29.602 ms，三轮共 137/900 tick 超过 30 ms；
其 P95 中位数 37.185 ms。Super 不执行该磁铁分支，P95 中位数 4.693 ms。
采样中 Ultra 的 `update_petals` 占 step 的 89.45%，profile 查询占 78.10%。
应建立 Magnet 子集或附近查询；不能仅把这个检查移到三秒计时器后而改变响应时机。

### P1：近期 Factory Barrel / Mecha Crab 的持续技能执行全图扫描

`807a8fd` 的两条特殊分支都避开普通技能冷却：

- [`Barrel 毒圈`](../server/world/mob_ai.cpp#L1110)：首次受伤锁存 `aura_open` 后，
  每 tick 复制并扫描全部 Body。没有附近友方目标也照常执行。
  64 个 Barrel 未开启 / 开启时为 **2.116 / 11.405 ms/tick**。
  采样中 `update_mob_attack` 占 step 的 75.83%，profile 查询 69.41%。
- [`Mecha Crab 激光`](../server/world/mob_ai.cpp#L941)：持有目标就每 tick 全图扫描，
  再做光束精确碰撞判定。64 只无目标 / 持续发射时为 **2.208 / 11.088 ms/tick**。
  夹具校验最后一个 tick 的 64 条 `mob-laser` 事件，避免把未开火当成低成本。

应保留持续伤害语义，把全图查找替换为范围 / 光束候选查询。
原 `interval` 字段在这里不代表扫描每 0.5 / 2.4 秒才执行一次。

### P2：Mecha Flower 和友方召唤物在没有目标时反复全图搜敌

`807a8fd` 新增 [`non_mecha_targets`](../server/world/mob_ai.cpp#L1372)；
没有目标的每只 Mecha Flower 都遍历全部非机甲目标，再按距离筛选。
64 只找不到附近目标 / 已持有附近目标的 Mecha Flower，分别为 **11.972 / 2.489 ms/tick**。
后者反而多了 64 个目标，说明热点在反复搜敌，不是五到十个 Cog 的弹簧积分本身。

[`友方召唤物搜敌`](../server/world/mob_ai.cpp#L1706) 是既有的逐召唤物全图 `for_each`。
64 个无附近敌人的友方 Ant Baby，测得 **11.784 ms/tick**。
Egg / Stick / Magic Stick 等增加召唤数量时会放大这条共同路径。
此外 Magic Stick 到达上限时仍会重复遍历全图统计召唤物，属于代码确认、未独立计时的次级风险。

### P2：批量到期 / 清理存在逐实体全图遍历

[`erase_entity`](../server/world/world_instance.cpp#L2475) 对任何实体的删除都会扫描所有 profile，
只为解绑 Silverfish 携带的 Garbage，随后还对全部 drops 做 `erase_if`。
因此 Mecha Wasp 弹幕、多个落地效果同时到期、Cog 连带清理、长身体 mob 死亡均可能放大成本。
该扫描来自既有 Sewers 修正，近期特殊实体数量增加会放大它。

4,000 背景实体，64 枚同时到期为 **4.255 ms/tick**，未到期对照 2.197 ms；
单轮数量扫描中 256 / 512 枚同时到期为 **10.862 / 19.252 ms**，
P50 分别为 10.218 / 18.914 ms。弹体补充放在计时区间外。
应只处理可能持有附着子实体的父对象，并维护附着 / 掉落引用；
`settle_deaths` 中每只死亡 mob 查共享身体 / 继任者的全表扫描也需要随批量死亡一起检查。

## 未发现同量级放大的近期路径

- Common Laser 花瓣已经共用一次空间索引。32 人五槽 Laser 为 **3.919 ms**，
  Basic 为 3.293 ms；不能将其与逐蟹全图扫描的激光混为一谈。
- Clay 的新增移动累计、半径计算为逐花瓣常量工作；同规模 **3.203 ms**。
  Cog 花瓣为 **3.611 ms**。本轮空场景未发现它们造成全图乘积扫描。
- Mecha Spider 的 Web / Electric Web 走已有范围索引与有限生命周期。
  代码检查没有发现新增的逐网整图复制；本轮没有独立压测高密度电网伤害 / 清理。
- 白蚁巢初始建群复用位置索引。实际 `ant_hole1..5` 资源上，每个 Common..Super
  稀有度各 20 个独立种子，共 160 次全部成功，最大 **1.497 ms**。
  该样本范围未复现格点回退的慢路径，不能排除其他种子 / 密度的最坏情况。
- 最近 Queen Ant / Worm 仇恨半径修改没有新增扫描结构；
  半径扩大仍可能使更多 mob 同时进入战斗，不等同于零成本。
- 轨道布局、`petal_enabled`、玩家属性重算仍多次扫描全图槽位，人数增长时有共同放大成本；
  此次不把它们认定为以上特殊技能差异的主要原因。

## 测量口径与结果

工具：[ability_benchmark.cpp](../tools/performance/ability_benchmark.cpp)，默认不构建、不加入 CTest。
背景为远离来源的静止 Rock，来源 / 目标保持不动；夹具关闭伤害死亡或延长弹体寿命，
维持指定负载。正式 AI / 伤害 / 接触 / 技能代码照常调用。
这用于隔离分支，不代表真实地图容量，也不测网络、AOI、数据库或客户端。

主表每项预热 50 tick、测量 300 tick，串行重复三次；
各列取三次摘要的中位数，没有把三轮原始 tick 合并计算百分位。
规模扫描为额外单轮 150 tick，需同时看 P50 和 CPU，避免把调度噪声解释为算法变化。
来源数是 mob / 弹体数，花瓣场景则是玩家数，每人五槽。
Powder 按正式非叠加规则只保留每人一个有效实体。

| 场景 | 来源 | 实体数 | 均值 ms | CPU 均值 ms | P95 ms |
| --- | ---: | ---: | ---: | ---: | ---: |
| 非制导弹 | 64 | 4065 | 2.197 | 2.175 | 2.821 |
| 制导弹 | 64 | 4065 | 20.498 | 20.150 | 21.360 |
| 同时到期弹 | 64 | 4001 | 4.255 | 4.198 | 5.139 |
| Mecha Flower 无目标 | 64 | 4385 | 11.972 | 11.804 | 12.824 |
| Mecha Flower 已有目标 | 64 | 4449 | 2.489 | 2.482 | 3.013 |
| Barrel 关闭 | 64 | 4065 | 2.116 | 2.111 | 2.587 |
| Barrel 开启 | 64 | 4065 | 11.405 | 11.263 | 12.487 |
| Mecha Crab 无目标 | 64 | 4065 | 2.208 | 2.181 | 2.619 |
| Mecha Crab 持续激光 | 64 | 4129 | 11.088 | 11.048 | 11.798 |
| 友方召唤物无目标 | 64 | 4065 | 11.784 | 11.751 | 12.483 |
| Basic | 32 人 | 4193 | 3.293 | 3.211 | 4.074 |
| Laser | 32 人 | 4193 | 3.919 | 3.909 | 4.491 |
| Powder | 32 人 | 4065 | 8.501 | 8.025 | 11.649 |
| Ultra Compass | 32 人 | 4193 | 29.095 | 27.445 | 37.185 |
| Super Compass | 32 人 | 4193 | 3.699 | 3.642 | 4.693 |
| Clay | 32 人 | 4193 | 3.203 | 3.175 | 3.846 |
| Cog | 32 人 | 4193 | 3.611 | 3.277 | 4.114 |

另一个既有花瓣热点是 Powder 的每 tick 逐个快照检测：
[`petal_abilities.cpp:477`](../server/world/petal_abilities.cpp#L477)。
Common 背景不会触发其碎裂，因而本轮明确测到了持续检测的成本。

4 个独立采样场景各采样 3 秒，采样运行不进入上表；
采样根分别有 2479 / 2511 / 2521 / 2523 个样本。
inclusive 比例有嵌套，不能相加；快照只占较小部分，多数成本来自重复全量查询。

## 复现与验证

```sh
cmake --build build/performance --target world_ability_benchmark --parallel 4
build/performance/world_ability_benchmark --scenario homing \
  --background 4000 --sources 64 --warmup 50 --ticks 300
build/performance/world_ability_benchmark --scenario petal-compass \
  --background 4000 --sources 32 --warmup 50 --ticks 300
build/performance/world_ability_benchmark --scenario mound-evacuate-blocked \
  --background 4000 --sources 1 --warmup 0 --ticks 3
build/performance/world_ability_benchmark --scenario mound-populate \
  --rarity 6 --warmup 0 --ticks 20
```

共 51 次重复场景、15,300 个计时 tick；另有 16 次规模扫描、
6 次阻挡撤离操作及 160 次初始建群。每个样本检查实体总数，
Barrel 检查开启标记，Crab 检查实际激光事件；所有场景均成功完成这些检查。

本地证据：[reports/local/world-ability-performance-2026-12-12/](local/world-ability-performance-2026-12-12/)：
`repeats.jsonl`、`compass-super.jsonl`、`scaling-summary.jsonl`、
`mound-evacuate.jsonl`、`mound-populate.jsonl`，以及四份调用栈和根子树汇总。
`scaling-summary.jsonl` 是规模扫描命令输出的精简字段摘录；
`profile-*` 是附加采样的独立运行，不作为正式延迟结论。

优化需保持实体遍历的确定性、等距优先级、本 tick 顺序移动 / 增删和持续伤害时机；
不能只交换容器或降低扫描频率就假定玩法保持一致。

# 野怪删除路径审计

日期：2026-12-11，Asia/Shanghai。

## 结论与证据边界

当前源码中，`erase_entity` 有 25 个直接调用点。另查了绕过它的实体存储删除、profile 清理、世界实例生命周期和客户端投影删除。

除此前已修复的“地形修正找不到空位时删除活怪”外，本次没有确认第二条能从正常输入稳定触发的批量误删路径。不能据此认定公网集体消失已经解释或解决。

最值得关注的批量入口是 `remove_owned_entities(life)`：野怪的 `owner_life` 默认为 0，而该函数本身没有拒绝 0。如果将 0 传给它，会匹配未归属玩家的野怪。但是，逐一追踪当前七个调用入口后，尚未找到正常流程传入 0 的调用链；新增的生命周期测试也没有触发野怪删除。这是一个尚未落实触发条件的风险，不能当作已证实根因。

本次只新增审计记录和测试，没有修改这些清理路径的生产行为，也没有部署公网。

## 用于对照的线上现象

使用此前 2026-12-11 19:26:53 至 19:41:53 的 Ant Hell 观测；本次没有重新连接公网或操作其他玩家。

- 17 次事件，每次约 325–389 个怪物在同一投影 tick 被归零并淡出，约占当时观测数量的 93%–94%。
- 观测者坐标固定，未出现重连、地图切换或解码错误。这些数量来自观测范围，不能表述为全服务器实体总数。
- 例如 tick 12460：353 个怪物中有 329 个归零，剩余 24 个。被删除对象此前坐标范围约为 x=14570–36880、y=9625–32795。
- 保留对象多为西南区域的 Fire Ant Egg，源码名为 `fire_ant_burrow`。这不代表该类型完全不受影响：最后一条详细事件也涉及 11 个该类型对象。
- 补充怪物出现于约 134–135 个投影 tick 后，对应约 4 秒模拟时间。
- 多次事件伴随其他玩家出现或重生；但至少一条详细事件前后的玩家 handle 集合相同，因此不能把“新玩家出现”视为必要条件。
- 公网报告 revision 为 `75bf4fecb867`，同时 `dirty=true`。无法证明部署内容与本地同 revision 的源码完全一致。

后续 20:14:57 的逐文件哈希比对已确认：公网 `sourceSha256` 共 101 项，94 项与最后提交一致，7 项不一致，涉及 `entity_store.cpp`、`combat.cpp`、`combat_math.hpp`、`mob_ai.cpp`、`petal_abilities.cpp`、`world_instance.cpp` 和 `world_instance.hpp`。因此，下文对这些文件的调用条件及测试结论仅针对本地源码，不能直接用于排除公网差异实现。详细证据见同目录 `public-health-source-comparison-2026-12-11.md` 和 `.json`。

两点会影响根因判断：

1. 最后收到的血量字节为 255，不证明下一 tick 没有真实伤害。`world_delta_records` 对已经从世界消失的实体也会补发血量 0 和淡出标志。
2. 约 4 秒补刷是自然怪物经 `erase_entity` 删除后的共同表现，不是地形修正误删的独有特征。

## 能删除野怪的入口

| 路径 | 条件及删除范围 | 与集体消失的关系 |
| --- | --- | --- |
| 旧版 `resolve_body_collisions`，`server/world/spatial_constraints.cpp:155` | 地形不可达且 `free_near` 没找到同时满足地形与身体避让的位置，就直接删除该怪物 | 已稳定复现活怪误删并修复。未复现它一次删除数百只、跨越大范围的线上形态，关联仍未证实 |
| `remove_owned_entities`，`server/world/world_instance.cpp:523` | 删除匹配 `owner_life` 的非玩家、非掉落实体 | 具备批量删除能力。有效玩家 life 不匹配野怪默认值 0；传入 0 则有危险，但当前入口尚无可达证据 |
| `settle_deaths`，`server/world/combat.cpp:2121` | 只结算 `health <= 0` 的存活实体；普通野怪记录 `death`，随后删除、计算奖励 | 可以结算同 tick 的多目标死亡，不能仅凭客户端淡出排除。尚无该次线上 tick 的服务端伤害事件，不能最终排除真实伤害或伤害逻辑异常 |
| 共享生命段清理，`server/world/combat.cpp:2252` | 删除 `health_owner == 死亡实体 ID` 的身体段；Leech 使用共享生命，普通 Centipede 段死亡会调整 leader | 能解释单个连体生物的多个段一起消失，不能单独解释不同类型蚂蚁和蚁后一起消失 |
| `hatch_ant_egg`，`server/world/mob_ai.cpp:558` | 仅限 Queen 产下的 `ant_egg`；先成功创建 Soldier，再删除原卵 | 不符合多物种整体减少；普通火蚁巢也不走此孵化入口 |
| `update_mobs` 召唤物过期，`server/world/mob_ai.cpp:1188` | 必须同时满足 `kind == mob`、`owner.valid()`、正 lifetime 已到期 | 野怪 owner 为空，不满足条件。测试还给野怪设置已到期 lifetime，确认不会被当作召唤物清除 |
| `remove_petal_summons`，`server/world/world_instance.cpp:1157` | 仅删除当前花瓣 slot 的 summons 列表；列表记录生成的玩家召唤物完整 EntityId | 换装、禁用、天赋变化、灵能攻击等可触发。未发现把自然野怪批量写入该列表的路径 |
| `apply_fixture`，`server/world/world_instance.cpp:2332` | 非 default 开发场景删除所有非玩家实体，清空花瓣与伤害记录，并设置 `fixture_spawned_` | 的确可以全清。但之后 `update_spawn_areas` 因 fixture 标志停止自然刷怪，还会重置存活玩家位置；与线上多次清空后继续补刷的形态不符 |
| Fire Ant Burrow 自毁，`server/world/mob_ai.cpp:366` | 仅当该巢自己的有限蚁群释放完毕且已无活 Soldier 时，将该巢血量设为 0 | 是局部死亡入口，不会遍历并删除其他普通蚂蚁或蚁后。可以解释部分火蚁巢自身消失，不能解释整个批次 |

范围伤害也已核对：接触伤害经过扫掠碰撞判断；地面效果有距离检查；Uranium 有半径和衰减检查；闪电有逐跳距离、已命中集合和跳数限制。未找到无条件向所有野怪下发伤害的普通玩法分支。上述静态检查不等于排除所有装备、位置及伤害组合；线上单次消失前的伤害来源仍需要服务端事件佐证。

## 归属清理的七个调用入口

| 调用入口 | life 从何而来及有效性 | 本次验证 |
| --- | --- | --- |
| `expire_account:197` | 调用 `players_.expire` 前复制旧 life；只有 `life.valid()` 才清归属 | 账户过期、重复过期、过期不存在账户均不删除野怪 |
| `detach_transfer:374` | 先匹配存活玩家、expected life、有效 controller，再按值传递旧 life | 转出确实删除该玩家召唤物，保留野怪和另一玩家召唤物 |
| `remove_orphans:539` | 从 PetalSlot 的 owner life 收集；各 slot 创建入口使用玩家 life；公开花瓣创建接口拒绝无效 owner | 直接移除玩家 registry 记录后，下一步清理其孤儿花瓣及召唤物，野怪不受影响。没有生成 owner life 为 0 的正常 slot 路径 |
| `apply_leave:552` | `players_.leave` 会清空记录的 life，但 WorldInstance 在调用前已经复制旧值 | 主动离开、重复离开保留野怪；断线不会马上删除该玩家召唤物 |
| `apply_death:566` | 只有 `players_.kill(life)` 成功才执行归属清理；kill 要求有效生命记录 | 玩家死亡清理其召唤物，野怪不受影响；旧 life 的后续重复操作也不影响野怪 |
| `apply_respawn:672` | 验证 connection、旧 life 及 dead 阶段；重生后清理的是队列中的旧 life | 重生确实产生新 life，原自然怪身份、健康及人口保持 |
| `rescue_player:718` | 验证存活救援者、死亡目标、有效 controller 和距离；按值传递旧 target life | 救援确实产生新 life，原自然怪及其他归属实体保持 |

`IdSequence::next` 不会返回 0，耗尽时抛异常。`spawn_entity` 为野怪的 Body 分配有效 life，但其 EntityProfile.owner_life 仍为 0；这两个字段不能混为一谈。

## 25 个直接删除调用点逐项清单

行号对应本次审计时的生产源码。下表覆盖全部 `server/world/*.cpp` 中的调用，不包括函数声明和定义。

| 文件及行号 | 发起者及目标 | 判断 |
| --- | --- | --- |
| `world_instance.cpp:532` | 归属清理收集的实体 | 已在上文重点分析；0 life 风险尚未找到触发链 |
| `world_instance.cpp:963` | Mimic 重配时旧 slot 的实体和 placed anchor | 指向花瓣槽记录，未发现自然野怪来源 |
| `world_instance.cpp:1159` | 当前 slot 的召唤物列表 | 能删玩家召唤物，未发现自然野怪来源 |
| `world_instance.cpp:1236` | `break_petal` 传入的原花瓣实体 | 删除原壳/原花瓣；调用处传入 slot、飞行网或伤害已耗尽的花瓣 |
| `world_instance.cpp:1361` | 已合并的掉落实体 | 来自 drops 容器，不枚举野怪 |
| `world_instance.cpp:1408` | 拾取成功或过期的掉落实体 | 来自 drops 容器，不枚举野怪 |
| `world_instance.cpp:1627` | 天赋调整后移除的花瓣 copy | 仅收集对应 slot 实体；其召唤物单独清理 |
| `world_instance.cpp:1701` | 换装时旧 slot 实体 | 非原生飞行网走 break，其余删除 slot 指定实体 |
| `world_instance.cpp:2345` | 开发 fixture 中所有非玩家实体 | 能全清，但后续停止自然刷怪，形态不符 |
| `world_instance.cpp:2537` | 开发 fixture 中刚创建的 Lightning source | 单一临时效果 |
| `combat.cpp:682` | projectile 过期或挂载源失效 | 入队前要求 `kind == projectile` |
| `combat.cpp:984` | 地面花瓣过期 | 入队前要求 `kind == petal && !orbit` |
| `combat.cpp:1350` | 命中后耗尽的投射物 | 仅 projectile 分支加入 spent 列表 |
| `combat.cpp:2146` | 死亡的非玩家、非花瓣、非怪物实体 | 显式排除怪物 |
| `combat.cpp:2152` | 死亡地图目标 | `map_object != none`；不能解释多类型普通蚂蚁 |
| `combat.cpp:2156` | 已死亡的共享生命段 | 仅指定 health owner 的段 |
| `combat.cpp:2252` | 死亡实体所拥有的共享生命段 | 仅完整 EntityId 匹配，不按类型或空值批量匹配 |
| `combat.cpp:2279` | 血量已耗尽的玩家拥有怪物 | 已过死亡过滤，且 owner 有效 |
| `combat.cpp:2334` | 血量已耗尽的普通野怪 | 正常死亡出口；是否发生于线上事件仍缺服务端日志 |
| `mob_ai.cpp:592` | 成功孵化的 Queen 蚁卵 | 仅原卵，先创建新 Soldier |
| `mob_ai.cpp:1137` | 灵能效果命中的玩家花瓣壳 | 来自该玩家 slot；召唤物另按 slot 清理 |
| `mob_ai.cpp:1204` | lifetime 到期的玩家召唤物 | owner 必须有效，不匹配普通野怪 |
| `petal_abilities.cpp:129` | 被禁用的 slot 花瓣 | 只删该槽原实体及其召唤物 |
| `petal_abilities.cpp:849` | 已生成、但扣魔力失败的新召唤物 | 仅本次刚创建的 ID，没有遍历其他怪物 |
| `petal_abilities.cpp:894` | Ankh 放置后原环绕花瓣 | 先创建 anchor，再删该槽旧花瓣 |

## 绕过常规删除入口的检查

- `PlayerRegistry::respawn/leave/expire` 在 `server/sim/player_session.cpp:184,205,225` 直接 `store_.erase(record->body)`。它们只操作玩家记录中的 Body，EntityStore 同时验证 world、slot 和 generation，旧 ID 不能删掉复用槽位中的新怪物。
- `profiles_.erase(previous_body/old_body)` 只收尾重生和救援的旧玩家 profile。`remove_orphans` 的 `erase_if(profiles_)` 只移除已经没有 Body 的 profile，自身不会调用实体存储删除。
- `EntityStore::clear` 在服务端没有调用点。WorldRouter 按地图保留 `owned_` 与 `worlds_`，没有玩家离开后销毁该世界再重建的正常分支；没有观测者也继续推进生态。
- AOI 离开：如果实体仍存在，`world_delta_records` 直接删客户端 handle，不发死亡归零淡出。既有事件的归零淡出与普通 AOI 裁剪不符。
- 真正删除或缺少 profile：`world_delta_records` 在 `!world->view(id)` 时补发血量 0、render flag 1，并保留约 0.4 秒后删除。因此客户端形态支持“实体视图已不存在”，但不能反推出是哪一个删除调用点。
- 换图/会话重建会清投影缓存和旧 handle，但既有观测中没有相应地图或连接切换。这些操作也不负责清空源世界的野怪。
- `erase_entity` 本身不会递归删除所有野怪；它解除被删载体的 Garbage 挂载、移除该实体脑状态和 profile，并仅减少该实体所属 spawn area 的人口、安排约 4 秒后的补刷。

## 验证

新增 `tests/native/world_continuity_test.cpp` 中的 `player_cleanup_preserves_wild_mobs`，覆盖死亡、重生、主动离开、账户过期、转出、救援、孤儿清理和断线八类情形，并在之后追加重复/失效请求。

每类测试同时检查：

- 自然刷出的原怪物保持相同 EntityId、健康、人口及累计出生次数。
- 普通蚂蚁、火蚁、火蚁巢、蜈蚣、蚁后和 Rock 等未归属玩家的怪物保持存活。
- 野怪即使带有已到期 lifetime，也不会进入玩家召唤物过期删除分支。
- 对应玩家的召唤物按生命周期规则处理，另一玩家的召唤物保留。
- 重生/救援实际产生新 life，避免只验证请求被拒绝而未触发目标分支。

新增测试已通过。完整构建成功，`ctest --test-dir build/world/native --output-on-failure --parallel 4` 为 35/35 通过，耗时 25.94 秒；`git diff --check` 通过。

此前长时间 Ant Hell 对照：修复前 20,000 tick、修复后 30,000 tick 的观察者模拟均未出现无法由死亡/孵化解释的批量删除；另有玩家加入、死亡、重生和离开循环的 20,000 tick 探测未复现该批次形态。这些是有限条件的模拟结果，不等于排除公网特定状态。

最终关联仍缺消失 tick 的服务端删除发起点、删除前 owner/owner_life/health/spawn_area，以及同 tick 的 health-change/death 事件。当前中央删除入口没有统一记录调用原因，已有客户端数据不足以补出这一证据。

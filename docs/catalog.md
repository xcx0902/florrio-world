# 当前版本花瓣 / 怪物内容目录

数据文件：[`data/catalog/catalog.json`](../data/catalog/catalog.json)；生成器：[`tools/catalog/generate.py`](../tools/catalog/generate.py)；枚举注册表：[`server/world/catalog_registry.hpp`](../server/world/catalog_registry.hpp)。

```sh
python3 tools/catalog/generate.py            # 重新生成
python3 tools/catalog/generate.py --check    # 校验提交物是否与导出源一致
python3 tools/catalog/generate.py --self-test
npm run catalog:check
```

生成器同时生成 JSON 和 C++ 枚举注册表，`--check` 同时校验两份产物。注册表随源码提交，正常 C++ 构建无需运行 Python。

导出来源由 `data/client.json.build` 选择对应的 `reference/<build前8字符>/`。升级客户端后重新生成，目录身份及每条证据路径随所选 build 更新；历史导出保留在原快照。

## 运行时枚举

运行时通过 `florr::world::Petal`、`Mob`、`Rarity` 管理内容身份；`PetalEffect`、`MobAI`、`MobRole`、`CatalogStatus` 管理行为族和分类。Catalog 查询、起始装备、生态、生成接口、掉落与花瓣重生状态均使用枚举，不接受显示名、字符串 sid 或裸 ID。

```cpp
using namespace florr::world;
const auto& rose = catalog.petal(Petal::rose);
const auto& common = rose.rarities[Rarity::common];
instance.spawn_mob_from_catalog(Mob::rock, Rarity::epic, position);
instance.spawn_drop(Petal::basic, Rarity::unusual, position);
```

`RarityTable` 仅接受 `Rarity` 索引；空槽仍为 `std::nullopt`。枚举区分显示名相同的内容，例如 `Petal::leaf` / `Petal::magic_leaf`、`Mob::centipede` / `Mob::centipede_body`，不会按显示名合并。

JSON 加载时用 `petal_from_client` / `mob_from_client` / `rarity_from_client` 和 `*_from_sid` 转换，并校验 ID 与 sid 的对应关系、身份唯一性、稀有度声明和掉落引用。排除的怪物 ID 57 不属于 `Mob` 注册表。仅协议、持久化及诊断输出通过 `client_petal` / `client_mob` / `client_rarity` 转回数值；客户端现有 ID、JSON 格式与存储格式保持兼容。

## 分母与身份

| 类别 | 数值 ID | 目录条目 | 导出记录 | 缺口 |
| --- | --- | --- | --- | --- |
| 花瓣 | `1..118`，连续 | 118 | 118 | 0 |
| 怪物 | `1..84` 去掉调试用的 57 | 83 | 73 | 10 个仅名称条目（含 Crystal） |

- 花瓣 118 条与 `_Util_GetPetals` 的 118 行逐行对应；没有按列表下标重新编号，也没有把 `catalog-candidates.json` 的 120 个名称键（额外是 `mjolnir/default`、`mjolnir/unique` 显示变体）当成 120 个花瓣。
- 怪物 83 条覆盖数值 ID `1..84` 去掉 `57`。`_Util_GetMobs` 只导出 73 行；缺号 `13,15,17,35,60,62,64,66,69` 与 `84/crystal` 已按客户端文本池中的 `Mobs/<key>/Name` 与分节/ NPC /对象角色登记，保留为 `status:"name-only"`，不从旧 Wave 补数值或重编号。
- `57/dummy` 是 Target Dummy 调试对象，不作为可玩怪物计入；它只出现在 `coverage.mobs.excludedNameKeys`，不单独成条目；Crystal 作为普通 `name-only` 条目计入 83 条。
- 所有条目保留 `id`、`sid`、`name` 与证据位置；显示名来自 `analysis/catalog-candidates.json`，数值来自导出 JSONL。

## 稀疏稀有度

每个花瓣/怪物都有固定 10 个稀有度槽（`0..9`：Common、Unusual、Rare、Epic、Legendary、Mythic、Ultra、Super、Eternal、Unique）。槽状态为：

- `exported`：导出返回了该稀有度对象；`raw` 保留原始 JSON 的字段顺序与缺省形态。
- `empty`：导出明确返回 `{}`；不等于“数值为 0”或“该档一定不可获得”。
- `missing`：仅存在于名称缺口的怪物条目，导出没有该对象。

`raw` 中的缺失字段保持缺失；`false`、`0`、空数组与 `{}` 分别保留。`derived` 只是为本地模拟读取而做的机械投影：

- 花瓣：`health`、`damage`、`heal`、`healPerSecond`、`durationSeconds`、`radius`、`reloadMs`、`activationMs`、`numCopies`、`spawnManaCost` 和完整 `attributes` 映射。
- 怪物：`health`、`healthMin`/`healthMax`（`HealthRange` 取显示区间中点，并记录 `healthPolicy`）、`damage`、`armor`、`exp` 和完整 `attributes` 映射。

`HealthRange` 的中点仅用于本地模拟的单一生命值，不是官方服务器取值；原始区间仍在 `derived.healthMin|healthMax` 与 `raw.tooltip` 中。

`reloadTime` 是按稀有度变化写出的稀疏字段。运行时加载花瓣目录时，缺省的 `reload_seconds` 继承同一花瓣此前最近一次明确给出的值，明确的 `0` 也会覆盖旧值；`empty` 槽不生成运行时稀有度。JSON 中的 `raw`、`derived` 保留导出原貌。Basic 和 Sawblade 的 Common–Eternal 基础回充均为 2.5 秒。全部 118 种花瓣的回充核对结果见 [petal-recharge.md](petal-recharge.md)。

## 本地模拟字段

`localSimulation` 明确标为 `LOCAL-CHOICE`：

- `startingPetals`：五个 `basic` 活动槽。账号首次登录获得 5 Common Basic 和 1 Common Rose；库存数量包含装备中的副本，Rose 保留在库存。赠送规则是本项目的明确产品选择，取代旧的 Basic/Rose/Missile 占位。
- `petalEffect` / `mobAi`：W3 的占位分类，只服务旧显示与旧生成路径。W4 起真实机理由
  `data/behaviors/behaviors.json` 驱动（见 [behaviors.md](behaviors.md)），这两个字段不再决定行为。
- 每个条目的 `simulation.radius` 是 Common 碰撞/显示基础半径，不是 tooltip 导出字段。Ant-Hell 录制（含前段 Garden）的 4,252 条通过布局与下一记录边界检查的 full 记录覆盖 17 种 Mob，现按实测修正 Bee 25、Baby Ant 17.5、Worker/Soldier Ant 20、Queen Ant/Ant Hole 40、Centipede 及身体 35、Spider 17、Ant Egg 30；Ladybug、Hornet、Bumble Bee、Dandelion、Worm 的 30 与录制一致。
- Rock 在同稀有度下有不同半径；`simulation.radiusMin/Max` 的 Common 范围 25–50 与均匀抽样是录制分布支持的本地拟合，未声称官方精确端点。每次出生只消耗一次种子 RNG，空间预检与最终碰撞/显示使用同一半径。
- 录制中的 Ultra 友军 Soldier Ant 半径 40、Beetle 半径 80，均带 mob flag 1。召唤这两个物种使用野生半径的 0.25；Beetle 的 Common 40 由这一策略反推，录制未直接测到野生 Beetle。其他召唤物不外推此比例。Common–Super 使用 Target Dummy 的 `1/1.2/1.5/1.9/3/5/8/13` 倍率；未录到的物种/档位仍属本地规则，Eternal/Unique 保留原规则。完整原始值、偏移、handle、事件号和推断边界见 [Ant-Hell 半径证据](protocol/evidence/ant-hell-radii.json)。

这些字段让 118/83 个条目都能被目录驱动地创建、查询和投影。W4 已把 118/118 花瓣、
83/83 怪物的机理记录进 `data/behaviors/behaviors.json`，由 `mob_ai.cpp`、`petal_abilities.cpp`
与 `combat.cpp` 执行；尚未还原的部分（法力循环、Relic 分摊、Transform、Moon 锚点、区域规则）
逐条列在 [behaviors.md](behaviors.md) §6，不能把"能生成实体"当成"行为已同版"。

## 运行时接入

- `server/app/startup.cpp` 在启动时加载目录，并把文件 SHA-256、版本、`118/83/73` 覆盖计数写入 startup/health 记录；哈希不符或计数不符会启动失败。
- `server/world/world_catalog.*` 解析目录，校验完整枚举注册表、每个 10 档、ID/sid 对应关系和身份唯一性，以及本地分类枚举值。
- `WorldInstance` 的 `spawn_petal`、`spawn_petal_from_catalog`、`spawn_mob`、`spawn_mob_from_catalog`、`spawn_drop` 接受枚举，从目录取显示名、生命/伤害/回充/激活值；所选稀有度会保留到投影、花瓣重生和投射物。
- `drops` 保留每项 `baseChance`。加载时按冻结客户端的默认情境计算每档概率，使用花瓣导出的 `droppable` 状态变化、怪物稀有度权重和掉落档位阈值。各掉落项独立抽取，剩余概率代表未掉落。

## 证据边界

`_Util_GetPetals` / `_Util_GetMobs` 是未修改原件在本地的运行时返回值，证明客户端目录和显示数值；不证明官方服务器 AI、碰撞、掉率、稀有度继承或技能结算。`catalog-candidates.json` 的文本键包含模板、分节、别名和调试对象，不能直接当可玩实体数。所有未恢复项仍是 UNKNOWN，不用 0 或旧 Wave 同名记录填补。

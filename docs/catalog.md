# 当前版本花瓣 / 怪物内容目录

数据文件：[`data/catalog/catalog.json`](../data/catalog/catalog.json)；生成器：[`tools/catalog/generate.py`](../tools/catalog/generate.py)；枚举注册表：[`server/world/catalog_registry.hpp`](../server/world/catalog_registry.hpp)。

```sh
python3 tools/catalog/generate.py            # 重新生成
python3 tools/catalog/generate.py --check    # 校验提交物是否与导出源一致
python3 tools/catalog/generate.py --self-test
npm run catalog:check
```

生成器同时生成主世界的 `catalog.json`、`summon-buff.json`、`balance.json` 和 C++ 枚举注册表，`--check` 同时校验四份产物。注册表随源码提交，正常 C++ 构建无需运行 Python。

主世界默认使用原始 `catalog.json`。选择可选的召唤物强化目录：

```sh
npm start -- --catalog data/catalog/summon-buff.json
# 直接运行原生服务端：
build/world/native/world_host --catalog data/catalog/summon-buff.json
```

`summon-buff.json` 是完整的主世界目录，仅将 Stick、Magic Stick、Beetle Egg、Ant Egg 各稀有度的 `derived.attributes.mob_health`、`mob_damage` 乘以 1.3；Unique 沿用现有 Eternal 继承规则。原始 `raw` 证据、花瓣本体属性、其他召唤来源和野生怪物数值保持原值，调整在 `localSimulation.summonBuff` 中标为本地配置。召唤物直接读取所选目录的数值，生命值继续叠加 Summoner 天赋。

独立的平衡目录 `balance.json` 包含 Stick / Magic Stick 召唤物生命、伤害 2 倍，Beetle Egg / Ant Egg 召唤物生命、伤害 1.3 倍，Jelly 回充 5 秒、击退 3 倍，以及全稀有度 Dark Mark 禁足 300 秒。该目录直接从原始目录复制后调整 `derived`，保留所有 `raw` 证据；不会叠乘 `summon-buff.json`，也不改变现有两个目录或默认选择。

```sh
npm run start:balance
# 或通过环境变量（设置后可直接运行 npm start，--rift 会自动忽略）：
WORLD_CATALOG=balance npm start
# 也可显式传入路径或内置简写（default / catalog / balance / summon-buff）：
npm start -- --catalog data/catalog/balance.json
```

`GET /world/accounts/policy` 的 `catalog` 字段返回服务端启动时实际加载并验证的完整 JSON 对象，包括所有花瓣、怪物、稀有度、原始证据及本地配置；Rift 返回自己的完整目录。响应直接复用加载时保留的 JSON，不在请求中重新读盘或解析。管理设置只改变同一响应中的账号策略，不会替换所选目录。

客户端启动前保存完整 policy，通用显示适配器 [`web/catalog.js`](../web/catalog.js) 按实体 ID 和稀有度读取 `derived`。它沿 `_Util_GetPetals` / `_Util_GetMobs` 的调用结构动态定位工厂、虚函数和属性格式化入口，将规则接入原生面板；不再使用特定花瓣的常量字节窗口或绝对堆地址。默认、summon-buff、balance 和 Rift 共用这一流程。后续修改已有原生属性、回充、激活、数量和召唤 Mana 消耗无需新增花瓣专用代码或 policy 字段。支持复合参数、实体引用和原生属性行的增删；原始 `raw` 仍作为证据保留。原理、字段优先级和覆盖边界见 [catalog-display-hooks.md](protocol/catalog-display-hooks.md)。

`npm run test:catalog-tooltips` 分别使用四个现有目录和一个自定义逐稀有度目录启动真实原客户端，通过原生 `_Util_GetPetals` / `_Util_GetMobs` 检查全部可导出实体的属性及 getter 值，并核对目录与 policy；报告位于 `reports/local/catalog-tooltips/`。`tests/catalog-adapter.test.mjs` 另外直接调用原生面板虚函数，验证本地化文本和内存增长后的行为，默认目录的原生导出须与存档逐字节一致。

`--catalog` 的相对路径基于启动时的工作目录。启动记录包含所选文件路径，启动及 health 记录均包含所选目录的 SHA-256。此选项只用于主世界，不能与 `--rift` 同用；Rift 仍固定加载现有的 `rift.json`，生成器的 `--rift` 行为不变。

导出来源由 `data/client.json.build` 选择对应的 `reference/<build前8字符>/`。升级客户端后重新生成，目录身份及每条证据路径随所选 build 更新；历史导出保留在原快照。

## 运行时枚举

运行时通过 `florr::world::Petal`、`Mob`、`Rarity` 管理内容身份，使用 `MobRole`、`CatalogStatus` 管理目录分类，行为由 `MobBehavior`、`PetalBehavior` 描述。Catalog 查询、装备、生态、生成接口、掉落与花瓣重生状态均使用枚举，不接受显示名、字符串 sid 或裸 ID。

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

`reloadTime` 是按稀有度变化写出的稀疏字段。运行时加载花瓣目录时，缺省的 `reload_seconds` 继承同一花瓣此前最近一次明确给出的值，明确的 `0` 也会覆盖旧值。Unique 缺失的花瓣规则继承同种 Eternal；Unique 怪物缺失的生命、生命区间、伤害、护甲、经验及属性逐字段继承同种 Eternal，显式 Unique 数值优先。其他 `empty` 槽不生成运行时稀有度。JSON 中的 `raw`、`derived` 保留导出原貌。Basic 和 Sawblade 的 Common–Eternal 基础回充均为 2.5 秒。全部 118 种花瓣的回充核对结果见 [petal-recharge.md](petal-recharge.md)。

## 本地模拟字段

`localSimulation` 明确标为 `LOCAL-CHOICE`：

- 初始赠送及装备由 SQLite 账号存档和管理员配置决定，与内容目录分离。
- 所有怪物和花瓣的机理由 `data/behaviors/behaviors.json` 驱动（见 [behaviors.md](behaviors.md)）；缺少行为记录时拒绝加载。
- 每个条目的 `simulation.radius` 是 Common 碰撞/显示基础半径，不是 tooltip 导出字段。Ant-Hell 录制（含前段 Garden）的 4,252 条通过布局与下一记录边界检查的 full 记录覆盖 17 种 Mob，现按实测修正 Bee 25、Baby Ant 17.5、Worker/Soldier Ant 20、Queen Ant/Ant Hole 40、Centipede 及身体 35、Spider 17、Ant Egg 30；Ladybug、Hornet、Bumble Bee、Dandelion、Worm 的 30 与录制一致。
- Rock 在同稀有度下有不同半径；`simulation.radiusMin/Max` 的 Common 范围 25–50 与均匀抽样是录制分布支持的本地拟合，未声称官方精确端点。每次出生只消耗一次种子 RNG，空间预检与最终碰撞/显示使用同一半径。
- Common–Super 普通野生实体使用 `1/1.2/1.5/1.9/3/5/8/13` 尺寸倍率。2026-12-11 全录像校准后，玩家 Soldier Ant、Beetle、Sandstorm 改为 Common 基础半径乘该倍率的立方根，中间倍率按 float32 舍入；Square 和野生子代保留完整倍率。Desert 野生 Beetle Common40..Ultra320 提供独立基础半径对照，原来的固定0.25召唤缩放只匹配Ultra。固定尺寸75个记录精确匹配，沙暴216个记录符合随机范围；未观察档位仍为外推，Eternal/Unique 保留已有野生回退倍率。见[全录像尺寸证据](recording/summon-sizes.md)及原 [Ant-Hell 半径证据](protocol/evidence/ant-hell-radii.json)。

这些字段让 118/83 个条目都能被目录驱动地创建、查询和投影。118/118 花瓣、
83/83 怪物的机理记录在 `data/behaviors/behaviors.json`，由 `server/world/mobs/`、`server/world/petals/`
与战斗模块执行；具体实现及尚存近似见 [behaviors.md](behaviors.md)，本次修正见 [玩法修复记录](protocol/gameplay-fixes-52618cae.md)。尚未还原的部分（Transform、部分区域规则）
逐条列在 [behaviors.md](behaviors.md) §6，不能把"能生成实体"当成"行为已同版"。

## 运行时接入

- `server/app/startup.cpp` 在启动时加载目录，并把文件 SHA-256、版本、`118/83/73` 覆盖计数写入 startup/health 记录；哈希不符或计数不符会启动失败。
- `server/world/world_catalog.*` 解析目录，校验完整枚举注册表、每个 10 档、ID/sid 对应关系和身份唯一性，以及本地分类枚举值。
- `WorldInstance` 的 `spawn_petal`、`spawn_petal_from_catalog`、`spawn_mob`、`spawn_mob_from_catalog`、`spawn_drop` 接受枚举，从目录取显示名、生命/伤害/回充/激活值；所选稀有度会保留到投影、花瓣重生和投射物。
- `drops` 保留每项 `baseChance`。加载时按冻结客户端的默认情境计算每档概率，使用花瓣导出的 `droppable` 状态变化、怪物稀有度权重和掉落档位阈值。各掉落项独立抽取，剩余概率代表未掉落。
- Orb 情境另按领取者主槽最高 Orb 品质构建普通/魔法混合分布；魔法版本使用自己的最低与最高掉落档位，备用槽不参与。规则及证据边界见 [magic-mimic.md](magic-mimic.md)。

## 证据边界

`_Util_GetPetals` / `_Util_GetMobs` 是未修改原件在本地的运行时返回值，证明客户端目录和显示数值；不证明官方服务器 AI、碰撞、掉率、稀有度继承或技能结算。`catalog-candidates.json` 的文本键包含模板、分节、别名和调试对象，不能直接当可玩实体数。所有未恢复项仍是 UNKNOWN，不用 0 或旧 Wave 同名记录填补。

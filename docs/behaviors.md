# 怪物 AI 与花瓣机理层

本文描述当前的**行为数据层**与**运行时行为引擎**：它把 wiki 与录像中记录的怪物 AI 与花瓣机理，
变成服务器可加载、可验证、可复现的数据，并驱动 `WorldInstance` 的移动、攻击与花瓣能力。

## 1. 分层

```
reference/wiki/{en,zh}           证据（人工阅读，不做运行时依赖）
        │
        ├── data/behaviors/raw/{mobs,petals}.json  逐条证据（保留 unknown/evidence）
        │
        └── tools/behaviors/merge.py       机械合并 + 引擎词表映射
                    │
                    └── data/behaviors/behaviors.json   运行时唯一数据源
                                │
                                ├── server/world/world_catalog.cpp   解析与校验
                                ├── server/world/behavior_types.*    枚举与记录
                                ├── server/world/mob_ai.cpp          怪物移动/攻击/召唤
                                └── server/world/petal_abilities.cpp 花瓣能力
```

* **raw 数据**是证据载体：每条记录都带 `page`/`evidence`/`unknowns`，冲突时保留 `unknowns` 说明。
* **behaviors.json** 是运行时输入：按 sid 索引，只允许引擎词表中的枚举值；未知键、未知 sid、非法枚举
  都会让 `WorldCatalog::load` 直接失败，而不是静默降级。
* **merge.py** 是可重放的工具：`python3 tools/behaviors/merge.py` 重建，`--check` 校验提交文件是否最新。
  它同时断言 83 个怪物 sid、118 个花瓣 sid 全部有记录，缺一即失败。

## 2. 覆盖

| 维度 | 数量 |
| --- | --- |
| 怪物记录 | 83 / 83（73 个有数值导出的 + 10 个仅名字条目） |
| 花瓣记录 | 118 / 118 |
| 怪物仇恨族 | aggressive 35、neutral 23、passive 15、object 6、ally 2、npc 2 |
| 怪物追击族 | direct 33、none 24、strafe 7、segment 6、sine 4、burrow 2、phase/dash/strafe_dash/attach/speed_from_health/flee/teleport 各 1 |
| 怪物技能 | summon 31、lightning_contact 3、lightning_chain 2、lifesteal 2、pea 2、psionic 2、web_trail 2、poison_contact 2、其余 missile/curved/homing/shotgun/poison missile、pollen、pearl、dandelion、laser、aura、swallow、undead_revive 等各 1 |
| 花瓣能力 | contact 24、buff 18、summon 8、absorb 6、heal_aura 5、knockback 5、lightning 5、passive 5、projectile 4、transform 4、armor 4、block 4、debuff_aura 4、heal_burst 3、poison 3、multi_projectile 3、teleport 2、web 2、mana 2、explode_on_break 2、bouncing/radiation/reflect/revive/undead 各 1 |
| 花瓣触发 | always 46、passive 28、attack_or_defend 11、on_hit 10、attack 9、on_break 6、defend 4、on_death 4 |

## 3. 数据格式（`world.behaviors/1`）

```jsonc
{
  "schema": "world.behaviors/1",
  "version": "2026-12-19-hel-recording",
  "mobs": {
    "bee": {
      "aggro": "neutral",            // aggressive | neutral | passive | ally | npc | object
      "aggroMinRarity": "rare",      // 低于该稀有度按 passive 处理
      "idle": "curve_wander",        // stationary | wander | curve_wander | drift
      "pursuit": "sine",             // none | direct | sine | strafe | strafe_dash | dash |
                                     // burrow | attach | segment | phase | teleport | flee | speed_from_health
      "speedClass": "moderately_fast",
      "abilities": [ { "kind": "missile", "interval": 1.6, "minRarity": "super" } ],
      "defenses": ["evasion"],       // evasion | immune_poison | immune_lightning | immune_web |
                                     // invisible | damage_mitigation | speed_from_health | phase_through
      "mechanics": { "standoff": 120 },
      "segments": { "bodySid": "centipede_body", "count": 10 }
    }
  },
  "petals": {
    "missile": {
      "ability": "projectile",       // 见 §2 花瓣能力
      "activation": "attack",        // always | passive | attack | defend | attack_or_defend |
                                     // on_hit | on_break | on_death
      "params": { "count": 1, "speed": 520, "lifetime": 1.8, "aimRange": 340 },
      "buff": { "sizeDelta": 8 }     // 仅 buff 类花瓣
    }
  }
}
```

* 数值（Health / Damage / Armor / XP）不重复存进行为表，运行时从
  `data/catalog/catalog.json` 的 `derived.attributes` 读取，避免两份真值。
* 行为表存**机理定义**：状态机、触发方式、wiki 数字，以及带证据路径的录制校准参数。
* `unknowns` 里保留 wiki 未给出、或用引擎词表无法精确表达的条目；`notes` 保留原文摘要。

## 4. 运行时映射

### 4.1 怪物

* **仇恨**：`MobAggro` + `aggroMinRarity` 门槛；neutral 需要先被激怒（伤害、Uranium、Light Bulb），
  并在记忆窗口（6 s）内保持；passive 只有被激怒才会反击；ally 只攻击敌对怪物。
* **移动**：`MobPursuit` 直接驱动 `mob_ai.cpp` 的状态机；有录制校准时使用独立的
  `chaseSpeed`／`summonChaseSpeed`／`idleSpeed`，其余由 `MobSpeedClass` × `speed_class_multiplier`
  决定。`speed_from_health` 按当前血量比例缩放，状态效果（减速、麻痹）在其上叠乘。
  Ant-Hell 录制校准覆盖范围、时基方法及本地拟合边界见 [校准报告](protocol/ant-hell-calibration.md)。
* **攻击**：`MobAbilityKind` 逐项实现：直线/曲线/追踪/霰弹/毒导弹、豌豆（护甲削减）、花粉与珍珠
  （地面滞留物）、蒲公英（治疗削减 20% / 30 s）、闪电链与闪电接触、激光、毒/辐射光环、
  蛛网与电蛛网拖尾、吸血、吞噬、灵能（禁用花瓣槽）、召唤、亡灵复生、死亡爆炸。
* **分节**：`segments` 让百足虫/水蛭在生成时创建身体节，节体用 `leader` 跟随；头节死亡时
  后继节自动晋升为新的头（`mob-promoted`）。
* **防御**：`evasion`（Fly 90% 闪避）、`immune_poison` / `immune_lightning`（Bubble）、
  `immune_web`（Spider/Shell 等）、`invisible`（Ghost，只有携带 Goggles 的花瓣使用者才能造成伤害）、
  `damage_mitigation`（Nazar Beetle 98% 减伤 + 充能）。

### 4.2 花瓣

* **常驻**：`contact` / `armor` / `absorb` / `reflect` / `buff` / `passive` 在装备期间生效；
  `recompute_player_stats` 把 catalog 属性折算成玩家派生属性（最大生命、治疗、闪避、视野、半径、
  装填、护盾、法力、拾取等）。
* **触发**：`attack` / `defend` / `attack_or_defend` 读取玩家输入位，并遵守 catalog 的
  `activation_seconds`（A+B 中的 B）；`on_hit` / `on_break` / `on_death` 由对应事件驱动。
* **弹道**：`projectile` / `multi_projectile` / `bouncing_projectile` 生成真实的 `projectile` 实体，
  继承伤害、穿透、弹跳、链电、毒、追踪与击退载荷；`web` 在飞行结束处生成地面蛛网。
* **接触伤害**：普通花瓣与怪物每 tick 最多交换 10 次伤害，每次按双方当前血量折算；Wax、Jelly
  每 tick 只交换 1 次。Hel 中玩家本体与另一玩家花瓣（含飞行花瓣）的接触每 tick 只交换 1 次，
  双方接触伤害均乘以 0.2；花瓣之间仍使用原有伤害规则。
* **治疗**：`heal_burst`（Rose/Dahlia）等待 catalog 激活时间，再寻向可接受治疗的花朵并在接触时治疗，优先使用者；
  `heal_aura`（Leaf/Starfish/Monstera/Totem/Yucca）按秒治疗半径内可接受治疗的花。
  活跃 Amulet 可将满血后的治疗转换为护盾；死亡或 Undead 花朵不接受治疗与护盾。
* **召唤**：Ant Egg / Beetle Egg / Stick / Pharaoh's Crown 等生成带 `owner` 的友方怪物，
  每个装备槽的每颗花瓣分别记录自己的召唤物。两种 Egg 每次破壳生成一只；召唤物存活时占住原蛋的位置，
  不开始装填，也不补出新蛋；死亡后才按当前 Reload 倍率开始该颗蛋的完整装填。
  Egg 原生槽位血量取蛋壳或对应召唤物的血量比例，多颗蛋按颗数平均血量与装填进度。
  Stick 每 5 s 生成一只 Sandstorm，Magic Stick 每 0.5 s 尝试一次并逐只耗蓝；每只独立存活 20 s。
  Pharaoh's Crown 生成缩小的 Mythic Mummy Beetle，出生即为 1 HP、持续 6 s 的 Undead，
  使用普通召唤物的碰撞规则：与不同小队的召唤物碰撞，与其他同队玩家的召唤物互相穿过。
  禁用（含 psionic）、撤下、Mimic 改变复制对象或天赋移除花瓣实例时，删除对应实例的召唤物。
  召唤物死亡保留死亡事件，但不结算野生怪物的掉落和击杀奖励。
* **位移**：Bubble 在防御时把花朝花瓣朝向的反方向弹开；Shovel 在防御时钻地 2 s（无敌）。
  钻地只抑制普通花瓣；原客户端标记 `isPassive` 的装饰性花瓣保持就绪、外观和功能，
  包括 Corruption、Bandage。地图禁用区域和怪物 Disable 仍按各自规则生效。
* **死亡交互**：`explode_on_break`（Broccoli/Coral）碎裂成子弹；`revive`（Yggdrasil）装填完成后飞向同图可复活尸体，
  贴住后开始激活计时，随后满血复活并给予 5 s 保护和对应 rarity 的禁止复活时长；
  `undead`（Bandage）在 Second Chance 之后处理致命伤，使花朵保持 1 HP、可行动且不再受伤，
  期间无法治疗或加盾，造成的身体伤害减少 75%，伤害不增加掉落贡献，到期死亡并禁止复活 30 s；
  两者使用原客户端状态图标，字段和录像依据见 [Pyramid](recording/pyramid-revival.md)；
  `teleport`（Ankh）把花瓣放在地面，销毁时把花传送回锚点。

## 5. LOCAL-CHOICE 参数

以下数字 wiki 未给出（或只给"几秒/一小段"），由引擎选定并在本表登记；调整它们不需要改代码：

| 参数 | 位置 | 取值 |
| --- | --- | --- |
| 攻速/施法间隔 | 各 ability `interval` | 0.5–6 s（按族区分，见 merge.py `ABILITY_INTERVAL`） |
| 弹道速度/寿命 | 花瓣/怪物 `speed`、`lifetime` | 花瓣 380–520 px/s、1.2–2.0 s；怪物 320 px/s、3 s |
| 索敌半径 | `aimRange` / `aggroRadiusScale` | 花瓣 320–420；怪物沿用 550 × 系数 |
| 走位距离 | `standoff` | 110–130 px × 体型系数 |
| 冲刺/钻地/传送节奏 | `dash*`、`burrow*`、`teleportInterval` | 0.35–3.5 s |
| 蛛网减速 | `web_slow_factor` | 同级 1.0，低 1 级 0.65、2 级 0.50、3 级 0.35、4 级 0.20、≥5 级 0.10 |
| 闪电链衰减 | `spawn_lightning` | 每跳 ×0.85 |
| 治疗起手 | catalog `activation_seconds` | Rose / Dahlia 使用导出的 1.5 秒激活等待 |
| 魔法花瓣耗蓝 | `mana_cost` / `spend_mana` | 使用 catalog 导出的生成成本；无成本字段不扣蓝，Magic Stick 按单只召唤成本结算 |
| Orb 单次回蓝 | `mana` 属性 | 8.25（Common，按 catalog） |
| Nazar 充能间隔 | `recompute_player_stats` | 60 s（catalog 未给逐级值） |
| Silverfish 携带半径/转速 | `update_mobs` | 半径 +14、1.1 rad/s |
| Mecha Flower 齿轮 | `merge.py` | 95 半径 / 0.7 s |
| 花瓣击退 | `knockback` | Jelly 300（按 wiki 数值） |
| 节体属性 | `spawn_mob_from_catalog` | 头节 50% 生命、60% 伤害（catalog 无节体数值） |

## 6. 已知近似（记录在 `unknowns`）

* **法系**：生成时耗蓝、Orb / Magic Leaf 回蓝、Magic Cotton 吸伤、Magic Eye 闪电、
  Magic Stick 连续召唤和原客户端法力条已接线。已知证据边界及中英文冲突见
  [magic-mimic.md](magic-mimic.md)；基础容量的多来源合并及召唤上限归属仍有本地解释。
* **Relic**：2000 半径内 100% 伤害分摊已实现（`relic-split`）；Termite Overmind 的连接仍只做禁槽近似。
* **Mimic**：仅复制直接左邻槽，最左回绕到最后一个已解锁主槽；保留 Mimic 的库存身份和自身品质，
  复制完整属性、能力、成本与 Duplicator 数量。空槽、其他 Mimic 和 Corruption 不可复制。
  不可叠加花瓣同品质时实体优先，更高品质 Mimic 则禁用实体。
* **Yin-Yang**：偶数顺时针、奇数逆时针的轨道方向已接线；层数与列数（1 + floor(count/2)）未做布局。
* **Moon**：其他非穿戴花瓣绕 Moon 旋转；Moon 使用随品质增大的实体半径，参与敌方实体及地图碰撞，
  所有友方实体均可穿入。Bubble / Magic Bubble 在存在 Moon 时只推动 Moon。
* **Card**：初始黑桃，死亡后随机选择黑桃、梅花、红心或方块；生命和伤害读取原件的 `Health4` / `Damage4`，通过原生实体句柄选择对应花色。重新装备重置为黑桃。
* **Glass**：在场上不掉血（`damage-blocked/glass`），只按回充消失。
* **Sacrifice**：死亡时消耗花瓣，从当前区域刷怪池按权重召唤一只与花瓣同稀有度的怪（`sacrifice` 事件），
  池缺失时安全跳过；区域难度封禁（≤20）与"排除列表中怪物"未接线。
* **Disc / Lentil / Wax**：碰撞减伤（`disc`）、花瓣吸附、Wax 按 catalog `radius` 放大均已接线。
  玩家可持续推动自己或其他玩家的 Wax；推块受到地图约束，贴墙时剩余重叠由玩家退让。
  [Petal-Attraction 录像](protocol/petal-attraction.md)支持按正常轨道目标点到怪物边缘判断吸附范围，
  朝怪物中心施力，保留惯性，并将重叠端点沿径向推出；花瓣可以翻到远侧。
  三颗 Mythic Lentil 的有效阈值约 171；当前采用 `27 + Lentil 属性之和`，其中基础值 27 是 LOCAL-FIT，
  尚无无 Lentil 对照。逐 tick 重选及当前花瓣到怪物边缘最近的排序仍是本地策略；
  两条离开范围时仍受力的样本、完整锁定释放规则与多目标优先级尚未恢复。
* **Champion's Crown**：每 60 s 给 320 半径内最多 25 朵花发放 Super Basic；因库存属于 session 层，
  世界层以"地面掉落拾取"实现授予（`champion-grant`），不占用接收者槽位。
* **Soul Splitter（阻塞项）**：wiki 要求把一朵花拆成 2–3 个**各自独立控制、各自配装与天赋、
  可互相复活、受最大分离距离约束**的身体（Super 2 个、Eternal/Unique 3 个）。当前
  `sim::PlayerRegistry`/`LifeAuthority`/会话协议是"一个连接 = 一个 life = 一个 body"，无法表达
  多身体切换；客户端切换半身的协议也没有证据。因此在拿到该协议证据或改造生命周期之前，该项保持
  未实现，不用近似实现冒充同版。
* **Mecha Flower**：以"本体周围 95 半径、每 0.7 s 结算一次"的光环近似 5–10 个环绕 Cogwheel
  （`mob-cogwheel`）；环绕实体本身与随稀有度增加的数量未单独建模。
* **Silverfish**：已实现"出生携带同稀有度 Garbage（`carry-acquired`）→ Garbage 被毁后逃跑 4 s
  （`carry-lost`）→ 在 320 半径内寻找并重新拾取 Garbage"。携带物按 1.1 rad/s 绕携带者旋转，
  期间不独立行动；携带物跟随/旋转的具体半径与速度为 LOCAL-CHOICE。
* **魔法花瓣掉落**：按每名领取者已装备 Orb 的最高品质，替换可转换且不高于该品质的掉落；
  使用魔法版本自己的 `droppable` 档位，包含低档 Golden Leafbug / Mecha Wasp / Diver Ant。
  备用槽不参与，Orb 回充期间仍参与；Magic Firefly 直接掉 Orb。
* **环境交互**：Digger/Shovel 的"仅 Worm/Desert Centipede 可命中"、Fire Ant Burrow 的钻地细节、
  Hel 区域限制等区域规则未接线。
* **原客户端投影**：field 53（component 14 的 `flags & 3`）在原版里由服务端置零；分节/钻地/冲刺的
  视觉状态位尚未通过原件验证，因此当前不发这些位，避免在没有原件绘制逻辑时"新增画面"。
* **en/zh 冲突**：Ant Egg 孵化率（en 30% / zh 10%）、Centipede 中立门槛（Rare / Epic）、
  Termite Mound 间隔（10 / 5 min）、Tomb 木乃伊稀有度差，一律取 en，并在 `unknowns` 标注。

## 7. 验证

```bash
python3 tools/behaviors/merge.py --check   # 行为表与 raw 数据一致
npm run build                              # world_core 重新编译
ctest --test-dir build/world/native -R world_behavior --output-on-failure
ctest --test-dir build/world/native -R world_magic_mimic --output-on-failure
ctest --test-dir build/world/native --output-on-failure
```

`world_behavior` 覆盖：83/118 全量覆盖断言、可发射花瓣、蛛网地面、怪物导弹、召唤、分节、
冲刺、钻地、花瓣属性折算、怪物防御、法力循环、Mimic 复制、Moon 锚点、Nazar 充能、Sacrifice 死亡召唤、
Mecha Flower 齿轮光环、Silverfish 携带/逃跑/重拾。`world_combat` / `world_world` 继续覆盖伤害结算、
死亡、拾取与生态生成。
`world_magic_mimic` 另覆盖生成/重生耗蓝、逐颗 Blueberries 的连续命中与耐久交换、法力来源和容量、Magic Cotton 吸伤顺序、
Magic Eye 冷却与连锁、Magic Stick 上限/寿命、Magic Bubble、私有魔法掉落及 Mimic 换装、回绕和自身品质。
同一专项还覆盖 Pollen 的独立轨道、攻防落地及 5 秒寿命，移动中 Rose / Dahlia 的吸收，
三种 Missile 的径向发射、起射辅助瞄准、耐久交换和 Mecha Antennae 门控。
`world_petal_recording` 覆盖 Egg 孵化后的占槽、死亡后独立装填、同类花瓣按槽清理、禁用与 Mimic/天赋清理，
以及召唤物无死亡掉落；`world_world_session` 验证 Egg 召唤物血量和死亡装填通过原生槽位协议同步。
`magic-petals` 用原客户端验证原生 mana 条、Pollen 地面生命周期和三种 Missile 的投影。

## 8. 证据索引

* 逐条 wiki 出处：`data/behaviors/raw/*.json` 的 `evidence` 字段（en 优先，zh 仅作补充并标注）。
* 数值来源：`data/catalog/catalog.json` 的 `derived.attributes`（由 `tools/catalog` 从客户端提取物生成）。
* 客户端显示约束：`docs/protocol/combat-projection.md`（field 96 效果染色、field 53 怪物状态位）。
* Ant-Hell 录制：`docs/protocol/ant-hell-calibration.md`，半径与 AI 原始测量在相邻 `evidence/ant-hell-*.json`。
* 内容目录说明：`docs/catalog.md`。

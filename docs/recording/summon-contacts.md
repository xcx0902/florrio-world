# 全录像召唤物碰撞审计与 Egg 轨道修复

2026-12-11。逐一扫描 `data/local/recording` 下全部 **30** 份录像，解出
**71,873** 个世界快照。工具为
[`summon_contacts.py`](../../tools/recording/audit/summon_contacts.py)，完整清单、原始
events SHA-256、连接、build、epoch、tick、sequence、实体偏移和接触端点见
[`summon-contacts.json`](evidence/summon-contacts.json)。

这里的“扫描全部录像”不等于每个包都成功解释。缺失 hello、丢失 codec 状态以及尚未
识别的实体布局均保留在逐录像 diagnostics 中；清单为空不能证明录像中没有该实体。
本审计使用录像内原服务器 WebSocket 坐标，不以客户端绘图重叠代替实体碰撞。
各稀有度召唤物半径另见[全录像尺寸校准](summon-sizes.md)；
碰撞审计始终使用原录像半径，不依赖本地拟合公式。

## 权威规则与本次改动

优先采用当前原客户端内嵌的
[`en_US/changelog.txt`](../../reference/52618cae/embedded/i18n/en_US/changelog.txt)：

- 2025-02-06：Egg 只在破壳时生成怪物；Sandstorm 穿过非花朵实体，照常造成伤害。
- 2023-01-01：召唤物不与其他小队成员的召唤物碰撞；可以对非小队友方怪物造成碰撞伤害。

第二条并不排除**同一主人自己的普通召唤物互撞**。Garden-3、Ant-Hell 的持续相切
轨迹直接区分了这两种关系。英文 wiki Sandstorm 页中“仍与其他 Sandstorm 碰撞”的
文字和旧图片说明与当前客户端日志、Desert 同主人深度重叠轨迹相冲突，故不采用。

2026-12-11 用户校正：Beetle Egg、Ant Egg 在 recharge 期间应占用轨道间隔，
包括召唤物死亡后的充能与换装充能；只有已孵化且召唤物仍存活时释放间隔。
此前采用英文 wiki 2026-12-01 归档
[`Beetle Egg`](../../reference/wiki/en/petals/Beetle_Egg.md#trivia) 的冷却不占位描述，
该描述未由原客户端提取物或录像独立验证，现按用户校正更新。
友方召唤物也应穿过所有普通花朵，Corrupted 花朵除外。
这些校正由原生回归验证实现，不作为录像对原版机制的独立证明。

本次实现：

- Beetle Egg、Ant Egg 的蛋壳与充能均占旋转位置；每个 Ant Egg 副本独立计数。
  破壳并生成召唤物后释放间隔，召唤物死亡、进入充能后重新占位，并保留已有花瓣相位；
  覆盖 Mimic、Yin Yang、换装和天赋刷新。普通破碎花瓣和 Square 冷却仍保留原间隔。
  每次旋转更新在处理完冷却、破壳和返壳后，按蛋壳与召唤物状态重算间隔；
  随后的碰撞阶段若有蛋壳破裂或召唤物死亡，则在下一次旋转更新时调整布局。
- 普通同主人召唤物恢复实体推挤；不同主人且同小队的召唤物互相穿透。
- 所有友方召唤物穿过普通花朵，不区分主人、小队或其他玩家；对其他玩家的
  Corrupted 花朵保留物理碰撞，Corruption 的装备身份不受槽位禁用影响。
  Sandstorm 另对所有非花朵实体穿透，包括另一只 Sandstorm。实体穿透与伤害判定分开。
- 非同主人、非同小队召唤物可以互相索敌、造成双方碰撞伤害。每对实体每 tick 只
  交换一次伤害，双方分别保留自己的主人与生命归属；召唤物的原生投射物也使用该关系。

普通世界中的接触矩阵如下。Corruption、Hel 的特殊伤害规则不由本表重新定义。

| 关系 | 普通召唤物物理碰撞 | Sandstorm 物理碰撞 | 本次伤害规则 |
| --- | --- | --- | --- |
| 同一主人的两个召唤物 | 有 | 无 | 不互伤 |
| 不同主人、同小队的召唤物 | 无 | 无 | 不互伤 |
| 非同小队的两个玩家召唤物 | 有 | 无 | 双方伤害，各计一次 |
| 自己的花朵、花瓣 | 无 | 无 | 不伤害主人 |
| 其他普通花朵 | 无 | 无 | 保留既有普通世界保护 |
| 其他 Corrupted 花朵 | 有 | 有 | 保留既有伤害判定 |
| 野生敌对怪物 | 有，保留已有特殊实体规则 | 无 | 正常交换伤害 |
| 非敌对 NPC/友方野生怪物 | 保留原实体规则 | 无 | 不作为普通召唤物攻击目标 |

## 全部录像清单

玩家召唤物以原生 `mobFlags & 1` 判定，类型 ID 为 Soldier Ant=7、Beetle=10、
Square=18、Sandstorm=25。数量为录像内去重的 `(shard, epoch, handle)` 数，
不是同时存活数；不同录像之间不能直接相加。稀有度采用原生英文名。
“—”表示未恢复出该类玩家召唤物，不表示确认不存在。

| 录像 | 世界快照 | 玩家召唤物 | 其他已确认来源链接 |
| --- | ---: | --- | --- |
| Activate-Talent | 261 | — | — |
| Ant-Hell | 2,695 | Ultra Soldier Ant 12、Beetle 4 | 蚁穴、蚁后、蚁蛋；蜈蚣分节 |
| Ant-Hell-2 | 1,717 | Rare Soldier Ant 2、Epic Soldier Ant 9 | 蚁后、蚁蛋 |
| Bubble | 577 | — | Evil Centipede 分节 |
| Craft-All | 475 | — | Evil Centipede 分节 |
| Crafting | 1,279 | — | 蚁穴；普通/Hel 蜈蚣分节 |
| Desert | 9,381 | Legendary Sandstorm 199 | Fire Ant Burrow；Desert Centipede 分节 |
| From-Training-Ground-To-Garden | 1,182 | Rare Soldier Ant 4 | 蜈蚣分节 |
| Garden | 1,384 | — | 蚁穴；蜈蚣分节 |
| Garden-2 | 3,606 | — | 蚁穴；蜈蚣分节 |
| Garden-3 | 3,513 | Rare Soldier Ant 8 | 蚁穴、蚁后、蚁蛋；蜈蚣分节 |
| Garden-AntHole | 890 | — | 蚁穴、蚁后、蚁蛋；蜈蚣分节 |
| Garden-Shortcut | 799 | — | 蜈蚣分节 |
| Garden-SuperHornet | 4,055 | — | 蚁穴、蚁后、蚁蛋；蜈蚣分节 |
| Hel | 1,845 | — | Hel Centipede 分节 |
| Jungle | 2,009 | — | Termite Mound；Evil Centipede 分节 |
| Missile-And-Carrot | 580 | — | 未恢复出完整实体 |
| Ocean | 1,439 | — | 蜈蚣分节 |
| Ocean-2 | 2,416 | — | Leech 分节 |
| Petal-Attraction | 1,138 | — | Evil Centipede 分节 |
| Petal-Attraction-2 | 1,439 | Mythic Soldier Ant 24、Beetle 5、Sandstorm 7；Ultra Beetle 2 | — |
| Sewers | 19,907 | — | 蚁穴、Garbage→Fly、Silverfish 搬运/关联；蜈蚣分节 |
| Sewers-Battery | 2,791 | Epic Soldier Ant 4、Beetle 1 | Garbage→Fly、Silverfish 搬运；蜈蚣分节 |
| Spider-Web | 3,156 | Epic Sandstorm 10 | 蚁穴；蜈蚣分节 |
| Super-Wasp | 658 | — | Super Wasp→Ultra Wasp；Evil Centipede 分节 |
| SwitchMap-MoveAlongBorder-PetalRoot-SaveLoadout | 754 | — | 蜈蚣分节 |
| Talent-Operations | 485 | — | Evil Centipede 分节 |
| Target-Dummy | 555 | — | Evil Centipede 分节 |
| Unstackable | 465 | — | — |
| Unstackable-DifferentRarity | 422 | Common Square 4 | 蜈蚣分节 |

完整的野生子代关系为 Ant Hole→Baby/Worker/Soldier/Queen Ant，
Queen Ant→Ant Egg/Soldier Ant，Ant Egg→Soldier Ant，Fire Ant Burrow→Soldier Fire Ant，
Termite Mound→Baby/Worker/Soldier Termite/Termite Overmind，
Super Wasp→Ultra Wasp，以及 Garbage→Fly。

`petalOwner` 并不始终表示“召唤者”。普通野生实体也会链接世界管理器32795/32806；
必须在同一 shard、epoch 独立观察到来源实体为 mob，才纳入来源清单。蜈蚣/Leech
分节与 Silverfish 搬运的 Garbage 单独标记，不当作召唤物。Silverfish→Fly 记录为
`carrier-linked-offspring`，只表示原生关联，不据此声称 Silverfish 直接生出 Fly。

## 几何证据

只统计同一个已解码包里双方 **x、y 均显式更新** 的活实体。排除 health=0、
renderFlags 死亡位和已知附着于其他实体的局部坐标；已恢复的世界 parent 允许0和32779。
花朵前缀尚未恢复 parent 时，其 sparse 坐标按普通花朵的世界坐标解释，见证中将
parent 保留为 null；该部分带有此坐标假设，不冒充完整 transform 的独立恢复。
同 shard/epoch/tick/pair 跨 socket 去重，不拼接不同时间的端点。

定义 `ratio = 中心距 / 双方半径和`。近接触为 ratio≤1.15，相切区间为0.97–1.03，
深度重叠为 ratio<0.7。连续相切按连接内连续世界快照序号计数，不误用 tick+1
（一些录像每5 tick 才下发一次快照）。单次重叠不能证明穿透，单次相切也不能证明碰撞。

| 录像 / 实体关系 | 近接触样本 | 相切样本 | 深度重叠 | 最长连续相切快照 |
| --- | ---: | ---: | ---: | ---: |
| Garden-3，同主人 Soldier Ant | 1,118 | 726 | 0 | 33 |
| Ant-Hell，同主人 Soldier Ant | 57 | 37 | 0 | 2 |
| Ant-Hell，同主人 Soldier Ant / Beetle | 29 | 25 | 0 | 2 |
| Ant-Hell，同主人 Beetle | 3 | 2 | 0 | 1 |
| Petal-Attraction-2，同主人 Soldier Ant | 253 | 134 | 1 | 11 |
| Petal-Attraction-2，同主人 Soldier Ant / Beetle | 113 | 48 | 2 | 7 |
| Desert，同主人 Sandstorm | 1,545 | 10 | 1,442 | 2 |
| Desert，Sandstorm / 主人花朵 | 2,289 | 62 | 1,788 | 2 |
| Sewers，同来源 Fly / Fly | 3,990 | 2,083 | 81 | 30 |
| Sewers，Fly / 自己来源 Garbage | 1,630 | 98 | 823 | 8 |
| Desert，同来源 Soldier Fire Ant | 23,451 | 14,701 | 1,053 | 57 |

Garden-3 同主人 Soldier Ant 的最小 ratio≈0.865，持续停在表面的轨迹支持普通兄弟
实体互撞；Desert 同主人 Sandstorm 最小 ratio≈0.0008，绝大部分近接触都深度重叠。
Petal-Attraction-2 的少量普通召唤物深度重叠保留在结果中；出生、瞬间推挤以及包间
运动都可能产生重叠，未将这些点删掉后再声称“始终不重叠”。

补读已知花朵 handle 的可信 full 前缀后，Garden-3 取得3个主人花朵近接触样本，
其中2个深度重叠；Desert 的主人花朵重叠也明确支持自己的召唤物可穿过主人。
其他花朵样本很少：Desert 仅8个，Sewers-Battery 仅1个，不能凭它们拟合精确反冲。
Dec04 花朵 component5 位于 transform 之前，故只读已证明的半径/健康前缀，
与有界 sparse 位置联用；未知后缀从不作为后续实体的边界锚点。

野生子代也不能统一按“同来源不碰撞”处理：

- Sewers 的 Fly 兄弟持续相切；自己的母体 Garbage 可被深入穿过。与其他 Garbage、
  花朵和花瓣的既有独立分析见 [Sewers 碰撞](sewers-collision.md)、
  [反冲校准](sewers-knockback.md)。
- 蚁穴出生点允许子代与洞体重叠；兄弟蚂蚁仍有大量持续相切。保留已有蚁穴与野生
  怪物之间的穿透、花朵/敌对玩家召唤物与洞缘之间的接触规则。
- Queen Ant 的蛋与母体重叠，已孵化 Soldier Ant 在母体附近则有连续相切样本。
  英文 wiki 提到远离蚁后时返回途中忽略怪物/花朵；本次尚未取得可独立判定该
  “返回阶段”的完整接触轨迹，不据这些附近相切样本覆盖返回特例。
- Super-Wasp 只有4个母子近接触样本，Jungle 的 Termite Mound 子代也没有足够的
  严格同包接触轨迹。它们纳入清单，保留普通实体规则，未另拟合专属质量或反冲常数。

没有恢复出可用于校准的不同玩家召唤物互撞对照；小队保护和非小队互伤来自当前原客户
端日志与英文 wiki，另用回归验证实现。Square 只恢复出4个 Common 实体，接触轨迹不足；
其冷却间隔采用明确的当前 wiki 规则，普通 mob 碰撞规则不伪称为录像独立恢复。

## 覆盖限制与复现

71,873 是成功解释世界头的快照数，不是整个目录中所有服务器帧的数量。部分连接
缺失可用 hello 或先前 codec 帧，后续状态不可恢复；逐录像计数
保留在 JSON。例如 Hel 有18,685个“先前缺失帧后 codec 状态不可用”的帧；
Missile-And-Carrot 虽有580个世界快照，当前有界解析没有恢复出实体记录。
尚未识别的 full/sparse 布局也不应被用于否定召唤物存在。

位置测量能够校准物理接触的有无，不能单靠重叠比例恢复伤害倍率、精确质量公式、
所有 AI 阶段或各地图特殊保护。半径平方响应等已有参数不因本次分类统计重新拟合。
JSON 的每个接触见证均包含双方端点、半径及其来源位置；缓存和报告不包含名字、聊天、
鉴权、原始包体或 socket URL 路径。

首次复现先提取需要的较新 full 组件 schema，再执行审计；历史版本使用已有冻结读取器：

```sh
python3 -m tools.protocol.recognize reference/52618cae/client.wasm --strict --output build/analysis/summon-52618cae-spec.json
python3 -m tools.protocol.recognize reference/4b854d78/client.wasm --strict --output build/analysis/summon-4b854d78-spec.json
python3 tools/recording/audit/summon_contacts.py --spec build/analysis/summon-52618cae-spec.json --spec build/analysis/summon-4b854d78-spec.json
```

已有缓存可运行 `python3 tools/recording/audit/summon_contacts.py --reuse-cache`。
缓存校验 schema 和 events SHA-256；旧缓存补读花朵前缀可加 `--enrich-flowers`。
这不会让缺失的网络帧重新出现。

验证：完整原生构建成功，CTest **35/35** 通过；录像 Python 测试 **109/110** 通过，
本次新增的5项审计回归全部通过。唯一失败为未改动的
`recognizer_test.RecognitionTests.test_held_out_original_recovers_wire_facts_and_codec`：
归档 `clientCommands` 含 `activate_bonus=11`，结构识别器当前结果缺少此映射，
与本次轨道/碰撞改动无关。`git diff --check` 通过。

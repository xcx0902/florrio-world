# Jungle / Jungle-2 / Ant-Hell-3：Ant、召唤物与 Worm

本轮校准区分原 client 字段、录像观测、维基规则和本地拟合。录像只能约束实际出现的物种、稀有度和状态，不能由几个警戒边界反推出全部服务端常量。装备 Relic、Pearl、Glass 的详细证据另见 [jungle-petals.md](../recording/jungle-petals.md)，Wasp、Mantis 见 [jungle-shooters-calibration.md](jungle-shooters-calibration.md)。

## 录像身份和测量方法

Jungle-2、Ant-Hell-3 使用 build `ecbdece7e3bb3115707365a1ca941ac2111d620c`。其原 Wasm 的 SHA256 为 `2cc055c4c3ce885a810af595129909a4ad9bd1194ceef73f829b3ae53d79fb3e`；提取的协议定义保存在 [recording spec](evidence/jungle-ecbdece7-recording-spec.json)。其中游戏时钟为 field 49，owner 为 63，mob state 为 51；不能套用当前选中的旧 client 协议。此次没有更换运行客户端。

`jungle_dec12.py` 复用完整记录与稀疏记录的边界检查，导出经过裁剪的坐标、状态和来源位置。运动统计以完整 generation handle、物理 connection、epoch 分组，使用游戏内单调时钟计算速度，保留 sequence、offset、tick 和 relativeMs。多条连接重复看到一个生物不算独立样本；首次可见也不算出生。状态 0 同时可能包括主人跟随，不能一律当作闲游。

主要结果：

- [Jungle-2 ant motion](evidence/jungle-2-ant-motion.json)
- [Ant-Hell-3 motion](evidence/ant-hell-3-motion.json)
- [逐点闲游窗口](evidence/jungle-ant-windows.json)
- [自然警戒候选边界](evidence/jungle-aggro-edges.json)
- [Ant-Hell-3 召唤物](evidence/ant-hell-3-summons.json)、[Jungle-2 召唤物](evidence/jungle-2-summons.json)

## Fire Ant 与 Termite

| 参数 | 本轮运行值 | 证据及限制 |
| --- | --- | --- |
| Fire Soldier / Worker / Queen 追击 | 300 units/s | 录像中的稳定主动移动支持 300；不同稀有度共用速度 |
| Termite Worker / Soldier 追击 | 300 units/s | Jungle-2、Ant-Hell-3 稳定窗口支持；Baby 的主动数值沿用同族模型 |
| Overmind 追击 | 50 units/s | Unusual 46 个稳定窗口中位数 49.974，Epic 7 个窗口为 50.087 |
| Fire / Termite 普通闲游 | 峰值驱动力 125，响应 8/s | 实际速度是加减速脉冲，峰值约 119–122，不能解释为恒定 125 |
| Overmind 闲游 | 驱动力峰值 50，响应 8/s | 选中窗口最高 50.387；本轮将其接入同族脉冲模型，但其完整波形未单独识别 |
| 闲游周期 | 每实体随机 2.8–3.6 秒 | 属于本地重建；录像支持约 3 秒且实体间不同，未恢复原随机数算法 |
| Fire Soldier 警戒 | `800 + 25 × bodyRadius`，中心距离 | Epic / Legendary 清洁边界约 1750 / 2300；其他稀有度为外推 |
| Soldier Termite 警戒 | Legendary 800、Mythic 1150 | 对应半径 60、100 的录像边界；其余稀有度保留 550 回退值 |
| Fire Worker / Termite Worker | 中立，伤害后追击 | 不能用旁边受到分摊伤害后的状态变化推算自然视野 |
| Baby Termite | 中立，可被连接伤害激怒 | 兼顾中文正文的中立描述和连接后反击；不是完全不反击的被动体 |
| Fire Baby | 自然个体被动 | 孵化个体继续使用既有主动标记；主动速度为同族重建值 |
| Fire Queen 警戒与产卵计时 | 保留原实现 | 三段录像尚未提供足以独立识别自然视野、产卵周期和最大蛋数的清洁样本 |

闲游采用 `drive = 125 × ((1 + cos(2πt/P))/2)^2`。Ant-Hell-3 的 Fire Worker `22361248`，connection `page:37641.76`，tick 806771–806926 的逐点速度包括 1.48、8.71、23.94、49.37、80.81、108.20、119.36、113.41、89.16、63.00、37.73、17.15、4.97、0.98、0.24。固定响应 8/s 后拟合得到峰值 124.9866、周期 2.98174 秒、速度 RMS 残差 0.50568。波形、响应、随机相位和转向法则是拟合假设，不是 Wasm 中提取的服务端 AI。

长窗口中，Fire Worker `5524009` 的峰间隔中位数约 2.913 秒，Fire Soldier `10635540` 为 3.179 秒，Termite Worker `26519170` 为 3.376 秒。实现允许实体使用不同周期，并去掉 Overmind 原有的持续转圈假设。

Fire Soldier 的边界审计排除了可见满血的巢穴后代，并要求转为主动前有至少四次被动发布。Epic `29036799` 在 tick 808401 / 808406 的候选目标距离为 1800.953 / 1748.955；Legendary `27428402` 在 808586 / 808591 为 2360.674 / 2317.401。Epic `31491834` 还存在 1795.716 → 1767.314 → 1700.066 的转向延迟。上述距离不是精确阈值夹逼，因为 AI 更新相位和发布相位不同。Mythic 有约 3100–3250 的状态变化，也有明显更近的变化，因此 3300 只属于该线性模型的工作值。

Soldier Termite 的 Legendary 样本集中在约 800，例如 804.36 → 791.43、806.15 → 799.74；Mythic 有 1151.63 → 1137.84、1176.45 → 1166.24。Unusual / Rare 在更远距离同时激怒的样本可能来自连接，未据此扩大自然视野。

## Psionic Connection 与 Relic

规则依据当前英文 [Psyonic Connection](../../reference/wiki/en/mobs/Psyonic_Connection.md)、[Mysterious Relic](../../reference/wiki/en/petals/Mysterious_Relic.md) 和 [Soldier Termite](../../reference/wiki/en/mobs/Soldier_Termite.md) 正文：

1. Baby、Worker、Soldier、Overmind 具有连接；Termite Egg 和 Mound 不进入伤害分母。
2. 对被击者中心 2000 范围内同阵营的连接实体平分原伤害，然后各自进入护甲、Sponge 等吸收流程。
3. 标记分摊伤害，防止再次分摊；Sponge 偿还、Sponge 销毁结算和 Salt 反射不分摊。状态效果和连锁攻击不随分摊复制。
4. 野生 Termite 与野生同族连接，友方 Soldier Termite 与 Relic 玩家、友方同族连接。野生与玩家阵营不会互相分担。
5. 普通地图中的未腐化玩家可以连接；Hel、Rift 或 Corruption 涉及的跨 owner 连接要求同队。队伍查询在一次伤害结算中缓存。
6. Eternal / Unique Relic 在 2000 内赋予普通花朵连接；该赋予不会通过普通花朵继续扩散。
7. 受到分摊伤害的 Termite 也会对原攻击者反击；攻击 Termite Egg 会激怒附近同族，但蛋本身承受完整伤害。

旧的固定减伤和任意附近玩家分摊逻辑已替换。2000 和均分规则来自维基；这些录像尚不足以独立确定整个连接边界。伤害邻居通过空间查询取得，空伤害帧不再扫描 Relic 装备。

Relic 在其他生命加成完成后乘上 `1 + flower_health_perc`。Ant Egg 换种后仍采用蛋的 `mob_health` / `mob_damage`，Summoner 仅增加血量、不改变伤害；原召唤尺寸和槽位生命周期保留，不能改用野生 Termite 的属性。

## 召唤物、Digger 与 Worm

Ant-Hell-3 可见的友方 Soldier Ant 在 native state 0 下也会以约 300 的速度朝主人移动。例如 `4475499` 在 `page:37641.76`，tick 801351 距主人约 389.9、速度约 305；801371 距离约 226.2、速度约 282.7，随后减速、转向并再次跟随。此样本支持跟随机制，但不直接证明精确的 220 阈值。

Egg 召唤物在没有敌人且远离主人时跟随，在跟随范围内恢复闲游。追击目标优先级为主动敌人、中立敌人、被动敌人，同级选最近目标。Beetle 跟随也使用既有的 1.4 rad/s 转向与余弦减速；不会在失去目标的一帧内瞬间反向。220 是现有本地跟随阈值，Beetle 的 350 和 Ant 的 300 沿用各自运动证据。

Stick 生成的 Sandstorm 在 Ant-Hell-3 / Jungle-2 中始终为 state 0，记录到的主人距离超过 2000。所有权不能绕过 `neverLeavesPassive`。保留随机移动，不为它新增缺乏录像支持的 Egg 式紧跟阈值。

三个录像的解码结果没有 type 32 Digger 观测，因此友方、低血逃离、约三分钟耗血和掉落规则采用当前英文 [Digger](../../reference/wiki/en/mobs/Digger.md) 正文。实现将无 owner 的 Digger 纳入友方目标，允许它撞击野怪、被野怪攻击，屏蔽正常玩家伤害。生命低于 5% 时逃离附近敌人，无敌人时停住；生命按最大值 / 180 秒衰减。追击 300、闲游 100、逃跑 300 为明确的本地数值选择。

Digger 死亡仍走目录中的 Cutter / Uranium 掉落和经验流程。其贡献继承父巢穴或 mound；父对象先死亡也会向现存 Digger 保留贡献。Digger 击败其他怪物时按这些贡献分配战利品资格。Mound 清空判定不再被友方 Digger 阻塞。腐化转换及其属性变化不由本轮录像确定。

Worm 以前要求进入花朵中心附近才能出地，而更大的 Worm 在墙角无法进入花朵可达的区域。现在若墙体滑动已到达受约束的最近端点，且剩余距离符合双方半径差导致的墙角间隙，就进入正常出地准备。它仍遵守体积与墙的间距，并保留原有准备时间，不会穿墙传送到玩家中心。

## 复核与测试

以下命令使用已有的裁剪导出和缓存；这些临时大文件不入库。从原录像重新导出时，将 recording 参数指向 `data/local/recording` 下对应目录。

```sh
python3 -m tools.recording.audit.jungle_dec12 RECORDING_DIR \
  --spec docs/protocol/evidence/jungle-ecbdece7-recording-spec.json \
  --prefix /tmp/florr-jungle-Ant-Hell-3
python3 -m tools.recording.audit.jungle_ant_motion \
  --entities /tmp/florr-jungle-Ant-Hell-3-entities.ndjson \
  --cache /tmp/florr-jungle-Ant-Hell-3-ant.pickle \
  --output docs/protocol/evidence/ant-hell-3-motion.json
python3 -m tools.recording.audit.jungle_ant_windows \
  --cache-prefix /tmp/florr-jungle- \
  --output docs/protocol/evidence/jungle-ant-windows.json
python3 -m tools.recording.audit.jungle_aggro_edges \
  --cache /tmp/florr-jungle-Ant-Hell-3-ant.pickle \
  --output docs/protocol/evidence/jungle-aggro-edges.json
python3 -m tools.recording.audit.jungle_summons \
  --cache /tmp/florr-jungle-Ant-Hell-3-ant.pickle \
  --entities /tmp/florr-jungle-Ant-Hell-3-entities.ndjson \
  --output docs/protocol/evidence/ant-hell-3-summons.json
ctest --test-dir build/world/native --output-on-failure \
  -R 'world_(jungle_|behavior|combat|termite_mound)'
```

`jungle_calibration_test.cpp` 覆盖五组已采用的警戒阈值、连接阵营与距离、Relic 同队和 Eternal 范围、蛋的激怒、20 组 Worm 墙角与墙边尺寸组合、Digger 友军免伤和死亡奖励、Egg 召唤物的闲游、主人跟随、目标优先级及 Sandstorm 被动状态。`jungle_petal_test.cpp` 覆盖蛋的换种和属性继承、Relic 血量、Pearl 和 Glass。

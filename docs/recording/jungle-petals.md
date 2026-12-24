# Jungle 召唤物与 Pearl、Glass 校准

此次核对使用原始录像的 WebSocket 坐标、原 client 导出和未标记过时的英文维基。Jungle-2、Ant-Hell-3 对应 client build `ecbdece7e3bb3115707365a1ca941ac2111d620c`，不能用仓库旧 build 的字段编号直接解码。新包中的 `monotonic_milliseconds` 为 field 49，`petal_owner` 为 field 63；持久协议定义见 [recording spec](../protocol/evidence/jungle-ecbdece7-recording-spec.json)。

## Relic 与 Ant Egg

依据 `reference/wiki/en/petals/Mysterious_Relic.md` 的 Function，装备 Relic 的 Ant Egg 应孵化 Soldier Termite。友军 Soldier Termite 的血量和伤害继承 Ant Egg 的 `mob_health`、`mob_damage`，Summoner仅增加血量、不改变伤害；不能套用野生 Soldier Termite 的数值。原导出中的 Rare Ant Egg 为 2250 血量、54 伤害，野生 Common Soldier Termite 的 100/10 不参与这个换种过程。

`break_petal` 现在在孵化时检查同一生命的启用 Relic，将物种改为 `termite_soldier`，其余 Egg 所有权、槽位占用、死亡充能及无野怪掉落规则保留。Soldier Termite 沿用同源 Soldier Ant 的召唤半径：Rare 在原生 f32 中为 `22.894285202026367`，而不是野生 Rare 的 30。

Relic 的 `flower_health_perc` 是其他生命加成计算完成后的百分比。它增加玩家血量，不能解释为给 Termite 使用野生血量，也不能转换成固定加血。Psionic 的共同分摊范围为 2000，适用于友方 Psionic 实体；不能递归分摊，Sponge 偿还和 Salt 反射除外。该规则在通用伤害管线处理，召唤物无需单独复制一套伤害逻辑。

## Pearl

原生 Pearl 是 petal type 32。Jungle-2 中 `handle=19807627`、`owner=12534196` 在攻击期间继续使用同一个 petal handle，取消攻击后回到原轨道。此前将它转换为有寿命的普通 projectile 会导致定时消失、重新装填，且无法收回。

[jungle-pearl-leash.json](../../tests/recording/fixtures/jungle-pearl-leash.json) 保存逐帧原始坐标、owner 坐标、sequence、tick、捕获时刻和游戏内时钟。以游戏内时钟计算间隔，不能用多条 connection 的乱序接收时刻计算速度。

| 段落 | 原始 tick | 观测及模型 |
| --- | --- | --- |
| 放下后离开近端 | 987865–987875 | 距离 85.953、126.997、190.377 时增加径向向外速度，超过近端阈值后只阻尼滑行 |
| 远端跟随 | 988944–988955 | 距离超过约 1000 后向旋转轨道目标加速，回到阈值内后保留速度并阻尼 |

近端三个独立脉冲的范数分别为 `1.4000093`、`1.4000228`、`1.3999771` 单位/ms。记录间隔为 32.517、27.372、25.106ms，说明它是每原生步的 1.4 脉冲。积分与已有轨道弹簧一致：`damping=.992^dtMs`，`position += velocity * 125 * (1-damping)`，随后 `velocity *= damping`。

远端使用另一种力：多次跨越 1000 的样本均符合 `|Δv|=.035*dtMs`。它朝向旋转轨道目标，而不是直接朝玩家中心。对第一组五次远端事件线性反解，目标半径为 `215.002`、角速度 `2.500rad/s`、方向残差 `0.0147` 单位；另一组四次得到 `214.996`、残差 `0.0083`。使用上一个玩家位置和本步更新后的轨道 phase 才能达到此精度。

实现采用近端 200、远端 1000 作为整数工作阈值。远端目标解释为中立轨道加 Reach/攻击距离加成；录像只约束该玩家的总目标半径 215，没有直接暴露其天赋分配，因此这项参数映射属于数值重建。近端阈值的跨越位置及远端旋转方向均由 fixture 锁定，不能把近端固定 1.4 脉冲用于远端。

为保留录像脉冲并避免不同 host tick 改变力的强弱，15–45ms 间隔使用一次原生步；更小或更大的调用以约 30ms 分步，并将近端脉冲按 `seconds/.03` 缩放。这是不同时间步的数值重建，不声称是原服务端内部实现。

取消攻击使用普通轨道弹簧收回；攻击期间没有 projectile TTL，保持真实 petal 血量和接触伤害。英文维基另提到完全阻断路径后 Pearl 会消失并充能；本轮录像未给出足够可复核的阻断时机样本，本次不为该行为编造超时值。

## Glass

依据 `reference/wiki/en/petals/Glass.md` 的 Function，Glass 穿过敌人、没有血量及物理推挤，每个敌人最多每秒承受一次伤害。此前伤害管线虽然已有独立的每目标 1 秒计时，但通用物体碰撞仍把 Glass 当成轨道 petal，从怪物中心投影到接触圆外，使画面表现为不能穿透。

现在 Glass 不进入通用物理推挤索引，仍进入真实移动路径的伤害检测。每目标计时保留到实际过期，即使 Glass 离开后再次进入同一怪物，也不能提前攻击；不同怪物各有独立计时。伤害管线保留单次攻击、无接触反伤、无推挤和无血量损耗。

后续使用 `Glass` 录像单独校准了吸附：命中后的每目标 1 秒冷却也使该怪物暂时退出 Glass 的吸附候选及 0.2 秒目标保持逻辑。Glass 因而回到旋转轨道，冷却结束后才可再次飞向该怪物；Lentil 增加可吸附距离，但不绕过这个冷却。此前只限制伤害、继续向怪物中心施力，会导致 Glass 留在怪物内部。带三个 Mythic Lentil 与不带 Lentil 的原始坐标、build 解码及回归结果见 [Glass 运动校准](glass-motion.md)。

## 验证

`tests/native/jungle_petal_test.cpp` 通过真实世界步进验证 Relic 的 Cactus 后百分比血量、Ant Egg 换种与继承、Pearl 两段逐帧坐标、长时间放下、过远跟随、同 handle 收回，以及 Glass 穿身、每目标攻击时钟和两种配装的逐点吸附/返回运动。另验证 Glass 冷却期间仍能选择其他怪物，以及过期冷却在同一移动步立即恢复吸附资格。召唤物的转向、闲游、追击及主人跟随在共享 mob AI 校准中处理；此处只确定换种、继承和显示尺寸。

# Desert-2 Beetle 校准

本次针对 `data/local/recording/Desert-2`，使用用户指定的
`212d14f1de18e2c7d78b5debf568416cfb14e2d0` 通讯协议及具名组件记录。
录像 `events.ndjson` SHA-256 为
`9cd14f49b78e0ff2a7752403422a7f9fac0bb5b29b8fed93dcca0d3007e17eea`。
本文只更新 Beetle；旧 [Desert 报告](desert-mobs-calibration.md) 的其他物种结论不变。

依据按优先级为原客户端已解析的几何、状态及原生时钟记录，以及当前有效的英文
[Beetle 正文](../../reference/wiki/en/mobs/Beetle.md)。wiki 确认全稀有度主动、
仅身体接触攻击、缓慢转向、转弯减速；不采用其历史直线追击描述。

## 运动

导出识别到 65 个 Beetle handle。运动计量只采用同一 full 之间连续三个 tick 的
显式坐标、满血记录及原生 world 时钟，不用网络到达间隔。主花为 `17894063`。
录像相对 345--365 秒、目标中心距小于 450、转速绝对值 1.1--1.5 rad/s 的
525 个样本，转速中位数为 **1.399917 rad/s**。

当前实现保留追击速度 **350**、巡游速度 **120**、最大转速 **1.4 rad/s**，
以及本地拟合的 `350 * abs(cos(heading - targetDirection))` 驱动。
不能改成只允许正 cosine：Unusual `21768378` 在 tick `1103613..1103616`
背对目标约 166--158 度时仍沿头朝向前进，反演前向驱动约 341--325。

新录像区分了此前的指数速度插值与逐 tick 冲量。以相邻区间平均速度反演
`.992^(1000*dt)` 衰减后，523 个前向驱动大于 80 的清洁转弯样本中，
驱动方向相对**当前朝向**的中位误差仅 **0.007959 度**。
顺时针/逆时针分别为 0.018610/0.005406 度；不是上一段速度方向。
因此 Beetle 采用已有 Starfish/Sandstorm 同类的积分顺序：

```text
v += heading * drive * 8 * dt
position += v * 0.125 * (1 - .992^(1000*dt))
v *= .992^(1000*dt)
```

`8` 和 absolute-cosine 的幅度仍是重建拟合；相邻区间平均速度反演不等于原服
源码恢复，目标在 tick 内的采样顺序也有限制。零驱动时保留已计算的转头结果，
避免在近垂直转弯中被残余速度方向覆盖。攻击仍只使用原客户端已有状态/朝向显示。

## 索敌

只取健康、相邻显式坐标间的 `state0 -> state1` 见证，不把首次进屏就追击的距离
当作阈值。清洁的 Wax/Sponge 片段没有 Uranium 或 Light Bulb 主动刺激。
以下保留切换前后主花中心距，而不是把其中一个数声称为精确原服边界：

| 稀有度/半径 | handle | tick / sequence / offset | 切换前/后中心距 |
|---|---:|---|---:|
| Common / 40 | 18820048 | 1103126 / 43624 / 134 | 647.403 / 640.406 |
| Unusual / 48 | 21768378 | 1103612 / 46103 / 85 | 784.726 / 777.055 |
| Unusual / 48 | 11812567 | 1103659 / 46346 / 163 | 786.258 / 775.598 |
| Rare / 60 | 21991885 | 1104468 / 50470 / 115 | 954.047 / 947.366 |
| Epic / 76 | 18194819 | 1107474 / 65816 / 49 | 1213.732 / 1205.857 |

此前统一 **550** 明显不足。当前采用 **16 倍 Beetle 身体半径**的本地拟合，
对应 C/U/R/E 为 640/768/960/1216。状态计算、目标移动与坐标发布的时序可相差
一个 tick，这些区间并不能唯一识别精确阈值、目标半径 padding 或丢失仇恨范围。
高阶稀有度沿用尺寸外推，不宣称已由 Desert-2 实测。

此项只修改 Beetle 配置，不扩大其他 mob 的索敌，也不增加逐实体全地图扫描。
友方 Beetle 继续使用已有阵营过滤，不会攻击主人。

## 复算与回归

结构化计量见 [desert2-beetle.json](evidence/desert2-beetle.json)。它保留原生时钟、
tick、sequence、offset、坐标及推导量，不保存认证或玩家名称。
输入是已有 `factory_wire.py` 导出的实体 NDJSON；需具备对应 plain component
readers，未知记录不会被解释为“某事件没有发生”。

```sh
node tools/recording/audit/desert2_beetle.mjs \
  /tmp/florr-desert2-beetle-full-entities.ndjson \
  docs/protocol/evidence/desert2-beetle.json
python3 tools/behaviors/merge.py --check
cmake --build build/world/native --target world_behavior_test --parallel 4
build/world/native/world_behavior_test
```

回归覆盖 C/U/R/E 范围内外首次索敌、350/1.4/cosine 的逐 tick 冲量积分、
背对目标仍向前驱动、零驱动继续转向，以及确实锁定 1000 距离目标后的转角上限。
原 Epic 转速测试此前未锁定超出 550 的目标，属于空覆盖；现先等待首次低频 AI
更新并确认已追击后测转速。新回归在修复前出现 26 项预期失败。

# Factory 录像：主角花瓣校对

本文只记录 Factory 录像中实际由主角装备并使用的花瓣。录像中的
`21` 种花瓣形成 `22` 个类型/稀有度组合；完整句柄、稀有度、半径和
时钟见 [factory-petal-audit.json](evidence/factory-petal-audit.json)。
所有伤害数值和新版伤害倍率都刻意省略。

## 证据边界

主角的实际使用以可靠装备命令的 active slots 0--9 为准，库存中只出现过
但没有装备的花瓣不计入。完整实体必须同时满足花瓣 descriptor、owner、
parent 和几何边界检查；本次 `geometryConflicts` 为 0。半径来自原生
full entity，不把伤害或伤害倍率反推为行为参数。
表中 reload、activation、复制数、持续时间和 tooltip 属性来自项目冻结的
原客户端导出；半径、运动和下面注明的时间边界来自录像，二者不混作同一种测量。

原生客户端静态证据来自
`data/local/protocol-recognizer/cf6185d2/client.wasm`（build
`cf6185d2`）。Laser 的 type 101 dispatch 在 `f430`，构造函数最终使用
`f2748`；该 renderer 以花瓣朝向画出从 emitter 向外 600 world units
的 beam，外层 stroke 为 5 units。这个 stroke 是视觉几何，不能单独证明
服务器碰撞宽度。完整静态链见
[factory-laser-renderer.json](evidence/factory-laser-renderer.json)。

## 逐种校对

| type / sid | 录像中的组合 | 行为与已核对参数 |
| --- | --- | --- |
| 1 `basic` | Mythic | 普通环绕接触花瓣；full radius 10。 |
| 2 `light` | Mythic、Ultra | 每个槽位复制 5 个小花瓣并保持 Light 的扇形/聚拢布局；full radius 7。 |
| 9 `missile` | Mythic | 触发后脱离轨道，保留发射惯性且朝向固定；reload 1.5 s、activation 0.5 s。巡航速度 600 units/s，惯性每 ms 保留 0.992，存续 1.5 s。自动瞄准只在发射瞬间生效，范围和角锥仍是本地参数。 |
| 13 `bubble` | Mythic | 触发时给主角和花瓣施加后坐移动；本项目已有 Bubble 约 1400 units/s 的录像拟合。 |
| 17 `antennae` | Ultra | 被动视觉范围 wearable；extra vision 属性约 1.857143，不占物理花瓣 full entity。 |
| 19 `yin_yang` | Mythic | 反转花瓣公转方向；一枚 Yin Yang 使共享 orbit rotation 取反。 |
| 20 `web` | Mythic | 发射后落地成为减速/持续效果；radius 150、duration 10 s、reload 3 s、activation 0.5 s。 |
| 22 `leaf` | Ultra | 持续治疗持有者，不依赖攻击/防御姿态，不治疗友方 mob；本体参加接触。full radius 10，reload 1.8 s。 |
| 26 `sand` | Ultra | 一个槽位聚集 4 个独立接触、独立受击的小花瓣；full radius 5。 |
| 28 `yucca` | Ultra | 防御姿态的持续治疗花瓣；full radius 10，reload 2.5 s。 |
| 31 `starfish` | Ultra | 主角生命低于触发阈值时持续治疗；full radius 15，reload 1.5 s。 |
| 45 `stick` | Legendary | 每 5 s 顺序召唤一个 Sandstorm，召唤物存活 20 s；reload 4 s，full radius 25。 |
| 47 `powder` | Mythic | 被动移动速度增益；靠近超出门槛的 mob 时损坏。导出属性为 movement speed 1.5、最高 mob rarity index 3；接近判定距离仍未校准。 |
| 58 `bone` | Ultra | 被动护甲花瓣；full radius 14。 |
| 69 `battery` | Legendary | 受击时消耗 charge 触发 lightning chain；3 charges、6 bounces，首次搜索范围 600、后续链范围 300。full radius 10。 |
| 79 `glass` | Ultra | 不可被普通接触损坏；同一目标的接触间隔为 1 s，full radius 13。 |
| 95 `mecha_missile` | Mythic | 同实体发射并保留惯性；装备同稀有度或更高的 Mecha Antennae 后启用制导。直飞推力为 0.004 units/ms²、阻尼 0.992/ms，固定步长的平均巡航速度 500 units/s，存续 3 s。homing range 520 和目标选择仍保留本地规则。 |
| 100 `mecha_antennae` | Mythic | 被动 wearable，控制同稀有度门槛的 Mecha Missile，extra vision 属性约 0.7；无独立物理 full entity。 |
| 101 `laser` | Ultra | 花瓣本体仍参加普通接触；沿上一 tick 的径向持续产生贯穿目标的 lightning beam。原生路径从花瓣前方 12.5 开始，长 600、外描边宽 5。服务端碰撞半宽暂取 2.5，明确是本地选择；full radius 15，reload 5 s。 |
| 107 `electric_web` | Mythic | 发射后落地，持续减速并产生 lightning；radius 150、duration 10 s、reload 3 s、activation 0.5 s。 |
| 110 `clay` | Ultra | 半径随主角移动累计增长，公式为 `min(30, 5 + 0.025 * 累计的前一段主角移动距离)`；从 base radius 5 到 cap 30 需要 1000 world units。当前录像没有校准伤害增长曲线。 |

## Clay 细节

Clay 的增长不是取同一 tick 的花瓣轨迹，也不是取花瓣到主角的 orbit
距离。用主角相邻 endpoint 的前一段移动距离计算，388 个未封顶区间的
系数中位数为 `0.0249999999`，p05--p95 为
`0.0249999240--0.0250000834`；用当前段计算则明显更分散。达到 cap
后仍保持 radius 30，重生/重新 materialize 从 radius 5 开始。

实现同时更新实体 collision radius 和 native `display_radius`，因此原版
显示和碰撞使用同一增长结果。Clay 的 damage growth 以及它和半径的精确
关系没有被本次录像校准。

## Missile 与 Laser 备注

普通 Missile 的固定角度、正生命值长片段拟合
`position = a + cruise * t + b * 0.992^(1000*t)`。555 条通过残差筛选的
轨迹，巡航速度中位数 `599.999605`，p05--p95 为
`599.991786--600.006528`，空间 RMSE 中位数 `0.001234` world units。
因此发射初段不是恒定 600 的直线平移：它同时保留逐渐衰减的原花瓣惯性。
运行时固定导弹朝向，单独积分这部分惯性。

Mecha Missile 的模型不同。用三个连续端点反演，26877 个直飞 interval
的沿向加速度中位数为 `0.003999992` units/ms²，p05--p95 为
`0.003997889--0.004001864`。每次更新使用
`v += heading * 0.004 * dtMs`，
`position += v * 125 * (1 - 0.992^dtMs)`，
`v *= 0.992^dtMs`。固定步长下平均巡航速度为 500；步长变化时瞬时位移
速度会波动，不能把每个 interval 强制改成恒定 500。制导改变推力方向，
保留现有速度向量；目标选择、搜索范围和制导时的精确推力方向仍未独立校准。

TTL 使用真正的正生命值到零生命值边界，不使用 full sighting 充当出生或
死亡。普通 Missile 的一组上界见证从 release tick 421493 开始，最后存活
位于 `1.499726 s`，首次零生命值位于 `1.552073 s`；Mecha 的 release
tick 440038 对应 `2.995839 s` 和 `3.047914 s`。多组完整路径分别夹住
1.5 s 和 3 s，碰撞提前结束的路径不用于延长 TTL。完整见证和筛选条件在
`missilePhysics.ttl`。发射瞬间的普通 2000、Mecha 1000 units/s impulse
仍是取整拟合值，精确的发射力更新顺序未恢复。未在录像使用的 Magic
Missile 保留原来的 520 units/s、1.8 s 模型。

Laser 的角度满足
`angle[t] = atan2(petal[t-1] - flower[t-1])`。11489 个存活相邻样本的
角误差中位数为 `0.00009567 rad`，p95 为 `0.00016117 rad`；与本 tick
径向相比，中位误差为 `0.07237 rad`，支持明确的一 tick 延迟。
服务端直接投影这一原生朝向，原客户端负责显示光束。

Laser 的 600-unit 路径、12.5-unit emitter offset 和 5-unit outer stroke
是原生 renderer 事实；描边宽度只描述画面中的线宽。运行时使用连续
lightning damage 事件和冻结 catalog 的每秒速率，穿过线段上的全部敌方
目标，保留本体的普通接触判定。碰撞半宽暂取视觉外描边的一半 2.5，这是
本地选择，原服务端的碰撞宽度和 lightning tick interval 仍未从录像校准。

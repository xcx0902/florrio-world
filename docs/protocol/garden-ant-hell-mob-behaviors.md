# Garden / Ant-Hell：录制 Mob 行为覆盖

2026-12-04 更新：Garden-2 / Garden-AntHole 的原生时钟调查见
[本次校准总报告](garden2-calibration.md)及其三份专项报告。下表已同步新的已实现行为；
后文明确标注旧构建的协议取证仍只适用于对应构建，当前字段映射见新报告。

范围为两份录制中可确认的 17 种 Mob；Garden 单独录制没有增加新物种。
录制清单见 [Garden / Ant-Hell inventory](evidence/garden-recording-audit.json)，
原有半径、移动和警戒取证见 [Ant-Hell 校准](ant-hell-calibration.md)。
优先级为本次原始客户端及录制、当前英文 wiki、中文 wiki；不引用 wiki 的历史/非本体章节。
此表区分直接测量、wiki 机制和 LOCAL 数值，不能把完整行为覆盖理解为每个官方状态常数已恢复。

2026-12-11 [Ant-Hell 警戒专项](../recording/ant-hell-aggro.md)已补充 Queen Ant
`150+7.5×自身半径`、Worm `425+9.25×自身半径` 的中心距离拟合，
分别通过 Common / Legendary 的满血起警区间；其它稀有度仍未独立实测。

## 17 种覆盖表

速度为 world units/s。Common 半径为野生基准；稀有度倍率为
`1 / 1.2 / 1.5 / 1.9 / 3 / 5 / 8 / 13`（Common–Super）。

| ID / Mob | 尺寸与运动 | wiki 对照及当前行为 | 未测定的数值边界 |
| --- | --- | --- | --- |
| 1 Rock | Common 随机半径约 25–50；静止 | 所有稀有度保持被动；Super 受伤弹出 Mythic/Ultra Rock，Unique 弹出 Ultra；子 Rock 是有碰撞/伤害的真实 mob | Common 随机分布形状、每击数量/节奏、弹出速度 400 和 Super 两种稀有度等概率仍为 LOCAL |
| 3 Ladybug | Common 30；巡游约 120 | Common/Unusual 普通受伤仍被动；Rare+ 受伤反击；Uranium/Light Bulb 可激怒；当前英文页没有 Rare/Epic 随机逃跑的依据 | 未测定独立追击上限、脱战迟滞；不新增 wiki 未确认的逃跑状态 |
| 4 Bee | Common25；巡游约125，存活追击最大观测482，驱动500为LOCAL | Common/U普通受击被动、Rare+中立；慢曲线和停顿，激怒后正弦追击直至目标死亡 | 精确振幅、频率及加速度未唯一恢复；见[专项](garden-hornet-bee-evidence.md) |
| 5 Baby Ant | Common17.5；巡游约125；洞生回巢约300 | 普通受击不反击；洞生个体边缘距洞超过500后保持state0回巢；当前英文Uranium页确认不再使其追玩家 | 回巢停止点、转向/停顿节奏为LOCAL；不把300当永久闲逛速度 |
| 6 Worker Ant | Common20；巡游约125、追击/回巢约300 | 中立受伤反击直到目标死亡；洞受伤只唤醒自己的Worker；洞生个体另有表面距离500回巢 | 精确回巢停止点和响应为LOCAL |
| 7 Soldier Ant | Common 20；巡游约 125、追击约 300 | 主动索敌；警戒拟合 `300 + 8×自身半径 + 目标半径`；Queen 孵出的 Soldier 绑定该母体，过远先返回；母体受伤唤醒自己的 Soldier | 警戒公式是录制拟合，Ultra+ 未实测；母体跟随距离 220 为 LOCAL |
| 8 Queen Ant | Common40；追击约300；巡游90为LOCAL | 约1.5s开始产蛋，先停约0.3s，停顿结束时在尾部出蛋；蛋低一级，约1s后同坐标孵成Soldier；每母体上限20 | 产蛋抖动、洞生Queen回巢1100和未覆盖稀有度公式仍未独立恢复；原接收时间350拟合被原生时钟替代 |
| 9 Ant Hole | Common40；静止、洞体无重叠分离/碰撞冲量 | 初始3/2/1，终生5/8/26及Queen1独立预算；同中心重叠出生，非Queen可低一级；洞生Baby/Worker回巢；死亡可出Digger | 本片兵蚁合计可确认25，与英文26冲突，暂保留26；HP线性曲线、降级50%为LOCAL，Digger2%仅中文wiki概率 |
| 10 Beetle | 仅直接观察 Ultra 友军半径 80、速度约 350；野生 Common 40 是间接推断 | 友军选敌对 mob、忽略主人/NPC；无目标跟随当前 life 的主人；接触伤害归属主人；宠物半径缩放仅用于已证实的 Egg/Soldier Egg 路径 | 不将宠物速度 350 外推到所有野生 Beetle；跟随距离 220 为 LOCAL |
| 11 Hornet | Common30；巡游90、追击300；导弹巡航600 | 真实原生type2尾弹，同handle脱离、约0.55s重装；约0.3s锁定前摇、Epic+预测；完整周期拟合E/L/M/U=1.75/1.55/1.25/1.25s | 预测速度800、发射2200/响应8、警戒500+12r+目标r、边缘射程1200均为LOCAL拟合；悬停/后坐/Super参数未恢复 |
| 12 Centipede | Common 35；巡游约 25 | 10 节；Rare+ 中立；受伤后头部追击，身体跟随真实前节；切断后后半段成为新头 | 头部追击上限未测定；跟随追赶余量 10 为 LOCAL |
| 13 Centipede Body | 与头同尺寸、HP、接触伤害和 armour | 无独立目标时仍跟随；跟随速度能跟上实际前节，不再把独立 body 的 35 当完整链速度；切断晋升为新头 | 节间路径插值/转弯速度尚未完整恢复 |
| 21 Spider | Common17；追击Epic及以下288、Legendary起360；闲逛120 | Legendary+警戒当tick首网，随后约0.6s，闲逛不织；网半径本体×0.7、寿命10s；免疫网、接触中毒 | 警戒900×1.3^rarityId为LOCAL外推；完全被阻挡是否生网及Super巨网参数未隔离 |
| 27 Bumble Bee | Common 30；飞行约 400；Pollen Common 7，按上述倍率增长 | 持续产生有 HP 的真实 Pollen；HP/damage 读 catalog；Pollen 继承源 mob 阵营；不会被 Honey/Light Bulb 吸引；Uranium 的激怒规则保留；同 Legendary owner 48 颗 Pollen 支持约 0.32s 间隔 | 0.32s 是录制拟合；Pollen 存在 5s 沿用 Pollen petal wiki，未直接测定 mob TTL；Uranium 后的具体追法仍未测定 |
| 36 Dandelion | Common30；静止；10枚独立种子，半径本体×0.36，环距×1.8，巡航600 | 本体受伤后下tick从local slot0开始，约0.2s一发，自动有限螺旋；跳过被毁槽，死亡齐射；同handle脱离，当前attachment字段44 | 初速300/响应8及减疗逐次独立到期为LOCAL；旧构建84/85字段见下文，不能套到当前构建 |
| 40 Ant Egg | Common30；静止 | 自然蛋击破概率产Baby；Queen蛋在产卵停顿结束时创建，约1s后同坐标孵成低一级Soldier | 自然蛋与Queen蛋路径分开，不从本片Queen蛋外推自然蛋概率 |
| 68 Worm | Common 30；地下追击约 750；闲逛 100 为 LOCAL | 地下快速接近目标，到位后固定位置等待，再出土约 1.5s；钻回地下后重复。地下与地面实体不推挤、不接触伤害、不吸引 petal，地下 Worm 仍互相分离；Super 吞噬机制保留 | Ant-Hell-2 拟合地下最短 2s、到位等待约 1s；12 单位触发距离是 LOCAL。Worm Guts 独立区域未由录像恢复 |

## 原生弹体与地面效果

只向原客户端已有 reader/render 字段提供状态，不增加客户端绘图。
Hornet/Dandelion/Bumble Pollen 使用 component 10 的原生类型 2/1/5，并保留真实 source link；
被视野过滤的 source 不生成虚假 handle。其 simulation petal kind 继续用于效果结算。
Spider 普通网和巨网使用原生 Web 的 sparse field 102（类型 0）、render flags 8 与 layer 2，
并关联真实 Spider source；不把 mob 网画成装备栏的 Web petal。

Garden 中 Bumble Pollen 的直接半径样本：Common 7、Unusual 8.40000057、Rare 10.5、
Epic 13.30000019、Legendary 21。Spider 普通网：Legendary 35.70000076、Ultra 95.19999695。
Pollen 和 Web 都由 owner link 与原 mob descriptor 关联，不能把两者仅按外观近似互换。

蜂蜜落地后是有真实 HP 的优先攻击目标，按其导出 `max_mob_rarity_index` 限制可吸引稀有度；
不再错误地给主人加嘲讽。Hornet、Bumble Bee、Sandstorm、Bubble、静止障碍及友军/NPC 不受影响。
Honey 按每个 mob 的累计受吸引时间建立免疫；达到 6s 后该生命内不再接受 Honey 目标。
6s 是命名的 LOCAL 常数，wiki 只确认逐渐免疫，没有给出阈值或恢复规则。
未设置retainTargetUntilDeath的mob离开警戒范围后经过6s记忆窗才脱战；该迟滞时间是LOCAL。
Bee/Worker等wiki明确追至原目标死亡的物种保持目标，不使用这项超时。

## Dandelion 附着种子与脱离协议（2026-12-03）

冻结客户端 `b7216fcfdce20df7d438dec9bec4a7284e66f6f3` 的 Dandelion 主体不在实时绘制中自行补齐种子头。
`f487` 6296–6309 将 mob ID 36 注册到间接表 438，即 `f6325`；其 vtable 地址 4292484 的 `+32`
指向主体绘制 `f6064`。`f6064` 883–1070 仅在 entity 参数为空的图鉴/icon 路径绘制 10 枚种子头，
实时 entity 路径没有这段绘制，也没有读取 sparse 86 来选择剩余数量。
录制中的种子是独立、带 HP 的 native projectile 实体；component 10 字节为 `[0,1]`，
由 `f1430` 618–727 的分发及 vtable 4335152 选择原生绘制 `f4471`。

[可再生原始审计](evidence/native-visual-recording-audit.json) 的 `dandelion` 部分保留完整 seed record、
脱离 sparse record 的十六进制、sequence、tick、offset 和 endOffset，并检查后继 record 边界。
Garden 的 8 个已确认 Dandelion owner 各对应 10 个独立附着 handle，共 80 枚；
角槽固定为 `0°,36°,…,324°`。Ant-Hell 的 8 个 owner 共观察到 78 枚，
其中 7 个 owner 各有完整 10 槽，另一个只观察到 8 槽，不能把视野边界导致的缺样当作初始数量。
两份录制的局部环绕距离均约为 `1.8 × owner radius`，seed radius 约为 `0.36 × owner radius`。
已观察的 Unusual/Rare/Epic/Legendary 附着几何使用各自主体半径，不额外叠加另一套稀有度缩放。

| 生命周期状态 | 已确认的编码及原生路径 |
| --- | --- |
| 附着 | full mask `0x0040026a`；transform parent（field 22）仍为 region handle 32779，xy 为以 Dandelion 为原点的局部偏移；field 84 和 85 均为 Dandelion handle；style `[0,14]`；component 10 `[0,1]` |
| 跟随 | `f1412` 28011–28023 确认 field 84 的引用节点起点为 `entity+136`，field 85 为 `entity+148`；field 84 分支 50663–50969 通过 `f613` 解析引用。`f450` 13–105 读取 `entity+136` 的父 transform，递归取得父位置和角度，旋转局部 xy 后加父位置，写 transform `+360/+368/+376` 世界缓存。field 84 的附着关系独立于 field 22 的 region parent |
| 发射/脱离 | 复用同一 seed handle；同一 sparse record 发送 field 23（y）、24（x）、25（angle）的世界值，并以 u32le 将 field 84 改为 0。该更新没有 field 85，按增量协议保留其原值；不重新创建一个从中心瞬发的替代 seed |
| 后续 source 变化 | Garden 有已脱离 seed 的 field 85 后续变为 32802 的完整 sparse 样本。这一值的语义及其和 source 生命周期/视野过滤的关系尚未恢复；不能据此生成虚假 source handle，也不能断言 field 85 永久保持初始 owner |

一组可逐字节核对的 Rare 样本：owner `519411835`，seed `518300332`。
附着 full record 位于 Garden sequence **4737**、tick **51941359**、offset **520–563**，
radius `16.1999988556`，local x/y 为 `25.030374527 / 77.035575867`，angle `13107`，
field 84/85 都是 `519411835`。同 handle 的首次完整脱离样本位于 sequence **4959**、
tick **51941410**、offset **522–546**，field 23/24 为 `37389.33203125 / 23680.2265625`，
field 25 为 `54848`，field 84 为 `0`。Garden 共确认 37 个不同已附着 handle 的脱离，
其中 owner `506177788` 的 10 枚在 tick **51945374** 的 sequence **25120** 同时脱离。
这些样本确认了种子数、显示几何和同实体脱离，不单凭 tick 间隔恢复发射计时或弹速。

冻结英文提示 [en-petals.txt](../../reference/b7216fcf/analysis/en-petals.txt) 明确写出减疗 20% 且
“Stacks with itself”；[petal 导出](../../reference/b7216fcf/exports/petals.jsonl) 和
[mob 导出](../../reference/b7216fcf/exports/mobs.jsonl) 确认持续 30s。
服务端修复原先只取最强一次减疗的问题，改为命中叠加并将总比例钳制在 0–100%。
每次命中独立到期是 LOCAL 计时模型；导出未给出刷新/逐层消退算法，wiki 的五/六次边界也不能
仅由现有证据消除。field96 bit2 没有已确认的命中因果样本，因此未据此添加视觉标志。

再生方式：

```sh
python3 tools/recording/audit/native_visual.py data/local/recording/Ant-Hell data/local/recording/Garden --output docs/protocol/evidence/native-visual-recording-audit.json
```

## Worm 循环与原生显示（2026-12-03）

以下函数号与偏移只适用于冻结客户端 `b7216fcfdce20df7d438dec9bec4a7284e66f6f3`。
静态 WAT 与 Ant-Hell-2 WebSocket 帧共同确认了独立的地下状态字段；
通用 mob 状态、生命值和渲染描述中的同名偏移不能互换。

| 可证实的路径 | 结论 |
| --- | --- |
| `f1412` 的累计 sparse ID 分发表（WAT 28611–28617）；sparse 86 分支（51279–51324）调用 `f1477` 并写组件 `+12` 的 u8 | field 86 是 component 24 的通用 mob 状态字节。`f1477` 从 `world+1028/1032/1040` 的哈希表取得该组件，不能与 `entity+80` 混同 |
| sparse 28 分支（`f1412` 33195–33240）调用 `f1068` 并写 `+12`；sparse 29/30 分别写 `+13/+14` | `f1068` 分配的是 344 字节生命值组件，并在该函数 284–289 行缓存到 `entity+80`；sparse 28 是 HP 字节，不是地下状态 |
| `f487` 11472–11485 将 mob ID 68 注册到间接表 470，即 `f6313`；其 vtable 地址为 4293276，`+32/+36` 分别指向 `f6133/f6132` | Worm 主体和轨迹使用两个原生绘制入口 |
| `f1430` 在普通主体绘制前检查 `entity+108` 的 effect 组件 `+12` bit 8；未埋地时取得 `entity+96` 的 mob renderer，调用 vtable `+32` → `f6133` | sparse **96** 是 u16 effect flags，bit 8 控制地下状态。field 86 仅保持警戒语义，不能代替该字段 |
| `f1967` 对 Worm 调用 vtable `+36` → `f6132`；`f6132` 开头读取 effect bit 8 或 layer 5，每帧重置 renderer `+16` 的时间与 `+24` 的 mouth 状态 | 地下阶段维护原生身体动画的起点；`f6133` 使用距最后地下绘制的时间和 **1050ms** 阈值平滑嘴部。必须投影完整的地下/地面转换，不能只提供 HP 和 descriptor 后期待永久张嘴 |
| `f6132` 读取 HP、每约 100ms 保存插值位置，最多保留 9 个位置；随后绘制原生地下轨迹 | 轨迹由客户端按位置与时间生成；服务端不创建替代身体或轨迹实体 |

[Worm 原始审计](evidence/worm-cycle.json) 覆盖 Ant-Hell-2 的 7739 个 world snapshots、
13 个 Worm handle、70 个 full observations 和 2602 个完整 sparse records。
记录保留 sequence、epoch/tick、socket、offset、完整 record hex，并校验后继记录边界。
跨 socket 的同状态重复帧按 epoch/tick 合并；遇到 full 重现就重置观察，避免把离开视野算作长周期。
时长以附近 ±150 tick 的帧到达时间局部拟合；网络抖动和位置平滑使其只能作为近似值。

| 有效区间 | 样本数 | 最短 / 中位 / 最长 |
| --- | --- | --- |
| 地面 | 13 | 1.384 / 1.554 / 1.697s |
| 地下 | 20 | 1.883 / 2.118 / 3.902s |

实现采用地面 **1.5s**、地下最短 **2s**、到位后固定位置等待至少 **1s**；
这是一组录像拟合值，并非直接提取的官方计时常量。地下时间包含追击与等待，不能将 2s
全部当作到位后的额外等待。motionWindows 中 `0x1d10d9d2` 的 tick 45674715–45674761
及 `0x38d75441` 的 45680341–45680423，保留快速追击后逐渐停下、继续埋地再出土的坐标样本。
12 单位到位阈值仍为 LOCAL；等待期间目标离开或隐藏不会改变已锁定的出土点。

出生 baseline 即投影地下 bit 8；每个后续循环清除并重新设置该位，使原生身体与轨迹动画
持续工作。`tools/client/worm-test.mjs` 用原始客户端验证两次出土的 mouth 状态、钻回地下、
正常身体截图及普通 disable 的零 recharge / 无红叉状态，观察器只读取内存和画布。

再生方式：

```sh
python3 tools/recording/audit/worm.py data/local/recording/Ant-Hell-2 --output docs/protocol/evidence/worm-cycle.json
node tools/client/worm-test.mjs
```

## 回归验证范围

`tests/native/behavior_test.cpp` 覆盖双 Hole 独立预算/回血不补充、双 Queen 与 Super Hornet 独立上限、
Queen 低级蛋自动 Soldier 孵化、Hornet 预测/反向朝向/后坐/导弹 HP、Dandelion 有限螺旋/死亡爆发、
Super Hornet/Spider 特殊攻击、Centipede 完整 HP/伤害/追击跟随、Rock 分裂弹出、
Bumble Pollen 实测尺寸/节奏/导出属性/原生 source、Spider 实测网尺寸、Shovel 地下目标过滤、
Honey 稀有度/物种例外/累计免疫及视野丢失后的脱战。
最终构建与全量测试结果以本次提交的执行记录为准，不沿用先前校准文档中的历史通过数。

## 批量召唤性能

Ant Hole 的一批子实体复用按当前实体建立的空间索引；所有放置候选仍使用同一精确重叠判定，
新生成实体立即加入索引，召唤预算和放置顺序保持一致。
2026-12-03 的本机 Release（`-O3`）诊断先预热地图导航，再以 seed 1、每步 0.05s、无花运行三步：
Garden 第一帧 0.0470s / 4930 实体，第二帧 0.2635s / 6646 实体，第三帧 0.0146s / 6646 实体。
第二帧包括 286 个 Ant Hole 的 1716 只初始蚂蚁；修复前同场景该帧约 6.862s，实体总量相同。
该测量仅用于本机性能回归。路由测试在转场动画开始前完成两步生态预热，保留原有 ACK 授权断言。

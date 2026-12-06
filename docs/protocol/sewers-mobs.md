# Sewers 录像：mob 行为与重建校准

2026-12-05。原始数据为 `data/local/recording/Sewers`，客户端 build
`367f7f58cf1d58cdab9c5375804f83d84adb471f`。数值证据见
[`evidence/sewers-mob-audit.json`](evidence/sewers-mob-audit.json)，复现工具为
[`tools/recording/audit/sewers_mob.py`](../../tools/recording/audit/sewers_mob.py)。

本文将「原客户端已恢复字段」「录像测量」「英文 wiki 机制」「重建拟合/本地选择」分别标明。
服务器 AI 不在客户端 wasm 中；画面和帧能约束它，却不能把所有相关变量唯一确定。
没有把不可观测的服务器常量写成已恢复参数。

## 取样与误差

录像长约54分钟，共445498个事件、267406个WebSocket帧。前约135秒仍在Garden，
连接 `.32` 至 `.36`；进入Sewers后使用 `.38` 至 `.42`。这是两个shard；即使epoch、tick
相同也不能混合。每个shard的五路连接分担连续tick，单独使用 `.38` 会漏掉HP、状态和
装备变化。工具显式使用CURRENT build，避免resume连接没有hello而被错误当成无法解码。

Sewers共96361个world快照、6136个独立mob handle、1488893个mob更新点，以及96354个
field85服务器时钟。速度用世界坐标除以field85时间差，单位为世界单位/秒；转速用
u16朝向转为弧度。正常稳速样本要求连续8个相邻tick、HP为正、每tick间隔5–100ms、
速度大于5且8个速度的最大/最小比小于1.02；跨full重发和视野断点不算速度。

field54效果数字的嵌套表已按原wasm恢复。仍有少量未知字段：91共114次、103共15次、
78共5次，以及death-source variant2共9次。Roach严格拟合额外要求full之后不超过300tick、
HP/state在8tick内不变、从full以来没有遇到未知记录。未解码区间不能靠forward-fill冒充
连续观测。即便如此，稳定碰撞、墙面滑动或减速也能产生稳定低速，因此报告保留全部残差。

## 全部Sewers物种、尺寸与图层

这里的数字是可验证的完整mob记录；不是凭视频像素推算。C/U/R/E/L/M/Ult分别为
Common/Unusual/Rare/Epic/Legendary/Mythic/Ultra。没有观察到Super及更高稀有度，也没有
观察到Ghost或Square，不能据此推断它们不在地图生态中。

| mob / 原生ID | C/U/R/E/L/M/Ult handle数 | 对应半径 | 原生layer |
| --- | --- | --- | --- |
| Spider /21 | 35/47/103/224/222/58/1 | 17/20.4/25.5/32.3/51/85/136 | 12 |
| Fly /42 | 98/149/399/772/811/195/15 | 14/16.8/21/26.6/42/70/112 | 12 |
| Roach /52 | 38/50/157/219/375/79/2 | 30/36/45/57/90/150/240 | 12 |
| Moth /53 | 83/69/180/237/357/80/未见 | 15/18/22.5/28.5/45/75/未见 | 12 |
| Silverfish /80 | 3/12/47/91/124/35/8 | 30/36/45/57/90/150/240 | 12 |
| Garbage /81 | 41/47/116/214/262/72/9 | 40/48/60/76/120/200/320 | 9 |

float32的20.4000015等按十分位显示。layer直接取原生full记录的styleBytes；renderFlags
另行控制消失，不能把死亡的flags1误当成不同物种layer。Garbage在Silverfish下层；原生
父链接又会让垃圾随载体朝向改变位置，因此视觉上是身体持包甩动。

Fly曾因catalog缺少映射而错误回退半径30，已校准为14；Moth同样30→15，Garbage30→40。
原Fly完整绘制链、翅膀/描边与物理圈区别、母子穿透、死亡/新生及尚未解释的多体重叠，见
[原生尺寸与mob重叠分类](../recording/sewers-overlap.md)。

血量、伤害、护甲继续以 `reference/367f7f58/exports/mobs.jsonl` 的原客户端tooltip为准。
例如Common的HP/体伤依次是Spider60/15、Fly5/10、Roach50/20、Moth15/10、
Silverfish50/30、Garbage250/3。所有物种的Rare/Epic/Legendary/Mythic/Ultra护甲为
7/22/65/194/583。英文Roach页表格中的Unusual225/Rare810与其概要及原客户端
187.5/675矛盾，保留原客户端数据；Moth英文正文47305也不能覆盖原客户端Mythic47385。

## 攻击、移动和警戒

| mob | 录像支持的移动结果 | 独特攻击/状态机制 | 警戒、追逐与当前参数边界 |
| --- | --- | --- | --- |
| Spider | C–E追击约288；L+约360；闲逛约120 | 接触体伤+毒，L+警戒后织网，免疫Web/Electric Web | 既有Garden拟合为`60×自身半径+目标半径`，再乘玩家仇恨修正；本录像未独立重新识别视距 |
| Fly | 闲逛稳速中位298.2；警戒稳速p10/中位/p90为526.2/543.7/556.1 | 正弦追击、90%物理闪避，毒/闪电绕过；母Garbage存活时有家园牵引 | 新生Fly记录owner链可指向Garbage；视距精确值未识别。当前初始警戒550、本地家园中心距离1200/返回停止600 |
| Roach | 满血自由追击约750；残血明显降速，详见下节；闲逛约120 | 中立，受伤/诱导后直线冲撞，保持追逐直到目标失效 | 受伤直接锁定伤害者，当前持续追逐不再受6秒出视野超时；初始/诱导距离仍为未校准默认550 |
| Moth | 闲逛稳速中位121.3；受惊逃跑p10/中位/p90为469.8/483.0/494.2 | 首次真实受伤就沿正弦方向远离；Honey/Light Bulb可吸引未受伤Moth接近 | 目标死亡/失去视线后恢复被动；当前视距550、失去视线宽限6秒为本地默认 |
| Silverfish | 携带稳速p10/中位/p90为209.62/212.10/213.69；另有约300的无包移动簇；闲逛约120 | 出生自带同稀有度Garbage，以包的独立体伤碰撞；丢包逃跑、寻找并拾取替代包 | 初始警戒550未校准；携带限转2rad/s有明确平台；搜索距离320和无替代时逃跑4秒为本地值 |
| Garbage | 不主动移动；未携带时的位移可来自碰撞，不能当成闲逛速度 | 自身接触伤害、定时孵Fly；被携带时独立HP/伤害但无独立位移冲量 | 没有主动警戒/追逐；孵化不要求玩家被锁定 |

速度分布按上述稳速筛选；数值不是原服drive速度。Fly/Moth身体朝向、正弦驱动、运动惯性、
碰撞与实际位移并不相同，不能将中位543.7直接冒充Fly内部驱动常量。当前为使重建进入
实测速度带，采用Fly drive565、Moth drive500、response8/s、正弦幅度1rad及频率3.2rad/s。
这些是公开标明的本地拟合；原服波形和response尚未被唯一识别。

这五种非Spider的550警戒值继承当前重建默认，不是这段录像校准出的常量。多个其他花朵、
友军和诱导花瓣都可触发警戒；只测主角到mob的距离会把“看到别的目标”错当成看到了主角。
缺少明确目标身份的边界事件时，不能把一次0→1状态变化当作精确警戒距离。Spider已有
Garden独立边界拟合的证据和限制见 `garden3-calibration.md`。

### Spider的毒与网

原tooltip给出Common毒总量40、每秒15；故持续时间为40/15=8/3秒，其余已导出的稀有度
同样为8/3秒。毒和体伤分开处理，不能把总毒量作为每秒伤害。L+织网沿用已有录制校准：
警戒转换开始织、约每0.6秒一张、半径0.7×Spider半径、寿命约10秒；静止或移动的被动
Spider不能只因时间到就织网。本次Sewers的C–E追击中位287.2–287.5、L+358.7–359.3
与288/360一致，因此没有更换这些已校准参数。Super巨网旋转本录像无样本。

### Roach血量速度曲线

旧实现以速度class×`0.25+1.35f`处理，满血速度也只有旧class量级。合并帧后可观测到的
主导关系为：

```
v(f) ≈ 250 + 500√f，f = 当前HP / 最大HP
```

这是重建拟合。对应满血750、半血约603.6、四分之一血500、趋近零血时趋近250；
不能把英文wiki“proportional”一词当成数学上严格零截距直线。

| HP byte（/255） | 严格稳速样本数 | 中位速度 | 拟合预测 | 残差 |
| --- | --- | --- | --- | --- |
| 1 | 92 | 286.18 | 281.31 | +4.87 |
| 8 | 62 | 342.32 | 338.56 | +3.76 |
| 21 | 189 | 394.94 | 393.49 | +1.45 |
| 38 | 11 | 443.03 | 443.02 | +0.02 |
| 113 | 49 | 583.71 | 582.84 | +0.87 |
| 201 | 18 | 691.83 | 693.91 | −2.09 |
| 255 | 4281 | 747.30 | 750.00 | −2.70 |

所有66个满足至少5样本的健康cohort都保留在JSON，没有按模型误差删除样本。对cohort
等权的Theil–Sen结果是`252.94+493.25√f`；预设250/500模型的cohort中位绝对残差为
2.31，50/66不超过5、55/66不超过10单位/秒。全部cohort的RMSE仍有44.04，p90绝对
残差44.03、最大219.80；未筛OLS为259.15+464.84√f。这些离群cohort说明稳速条件无法
排除碰撞、墙滑和减速。HP byte量化在极低血量也影响较大。该公式拟合自由移动的主导趋势，
并非声称每一帧都只由血量决定。

### Silverfish持包、甩动与拾取

原客户端f1434/f1968的mob组件带field44父handle，x/y变为相对载体的局部坐标。
例如seq64143、tick3691390、`.38`、录像513.818秒，Garbage43465623的更新是
`x=210,y=0,parent=48538869`，210恰为Legendary Garbage半径120与Silverfish半径90之和。
Rare/Epic/Mythic/Ultra同样为105/133/350/560；对应原生layer为9/12。

因此修复为 `carrier.position + carrier.facing × (两个半径之和)`，并发送原生field44。
旧实现每秒自主加1.1rad绕载体转圈是错误的；现在垃圾只随Silverfish转头甩动。
其world碰撞位置在本tick所有载体移动后再同步，避免map遍历顺序造成一tick延迟。
垃圾可以伸进墙中；不能再用独立map-move裁剪其局部偏移。

连续转向段在2rad/s形成明确平台：9797个落在1.98–2.02区间的角速度，p10/中位/p90为
1.99826/1.99997/2.00176。该条件用于描述平台量化误差，不是完整转速无偏分布。
携带追击设212.132（约300/√2）为录制拟合，不将这一数学形式当成已恢复原服公式。

17个相邻tick且Silverfish位置同tick可见的拾取例全为同稀有度，拾取前世界距离/半径和
为0.9864–1.0896。当前用1.1×半径和作为拾取接触带。注意17例以Garbage上一tick位置和
Silverfish本tick位置计算；不能声称0.1容差已唯一识别。搜索采用两者表面距离320的
本地默认。新实现先选未被其他Silverfish持有、活着且同稀有度的垃圾，走近后才建立链接；
旧实现在搜索到320范围内垃圾后直接远程吸到身上，且没有稀有度检查。

丢包后若附近存在合适垃圾，优先走去捡；无替代时短时逃跑，然后恢复无包攻击。
4秒逃跑、320搜索范围、移动response8/s仍缺充分录制识别，在raw behavior的unknowns中保留。
被携带Garbage继续拥有独立HP和接触伤害，但跟随位置不受自身Pincer/Web或反冲改变。

### Garbage孵化与Fly家园

英文Garbage与Fly页共同给出C–Ult规则：约10秒一只同稀有度Fly，同时最多3只，单个
Garbage一生最多6只。并发数与累计数必须分开；杀死现有Fly只释放并发位置，不补回已使用
的终生预算。每个Garbage有自己的预算。当前修复也让Silverfish新附带的Garbage从10秒
计时开始，避免手工建立AI状态而绕过首次孵化计时。

10秒、3只并发、6只总量来自英文专页，并非本录像独立恢复的数值。录像中的出生和owner
链支持Garbage产生Fly，但视野中断、首次看见母体时可能已有子代、真实出生tick不完整，
尚不能逐个母体完整计数并恢复周期、终生预算和死亡概率。

普通Garbage死亡“有概率”额外出一只Fly；本地英文Garbage专页未给概率。2026-12-05
检索官方wiki时，Garbage和Mobs页面的搜索缓存摘要却写“最多12只、每10秒”和“死亡20%概率”，
与本地专页的3只并发/6只总量矛盾。这些搜索结果标记为约5个月前抓取，不能把搜索缓存
当作比本地2026-12-01快照更新的现行页面；本地Garbage专页的
last_edited为2026-11-05。当前采用专页3/6规则，死亡概率0.5仍明确为本地默认，20%与
0.5的差异保留为待完整出生/死亡统计核对项。死亡额外Fly在当前实现中独立于3/6预算；
本录像尚不足以独立量化该预算例外。

Super+规则来自当前英文Fly页而非本录像：每跨过1%累计最低HP阈值出一只Ultra Fly，
总共100只，不设3只并发限制；回血后再次掉到旧血线不能重复取预算。死亡必出一只与
Garbage同稀有度的Fly。没有把Garbage页模糊的“更快”解释为另一个无证据秒数。

Fly不自然出生，只从Garbage产生。full记录中owner链能关联其母体；活母体Fly越过家园
范围会停止攻击并回向母体，母体被毁后牵引永久解除，包括死亡额外孵出的Fly。当前家园
1200、返回停止600是本地中心距离，不能与警戒550混为一个参数。

Fly的原tooltip `evasion=0.8999999761581421`与wiki90%一致；它针对玩家/花瓣/友军物理
伤害，Poison与Lightning跳过。闪避不应通过漏发命中反馈实现：原客户端有专用Miss/Evade
数字种类，具体字段和花瓣联动见本次显示/花瓣审计。Fly体伤本身不因它闪避而取消。

### Moth受惊与诱导

Moth不是“血量低于一半才逃”。首次来自玩家/友军的有效伤害就记录伤害者，锁存逃跑；
Honey/Light Bulb的无伤诱导让它接近，但不能把已被该伤害者惊吓的逃跑状态改成冲向诱饵。
旧combat路径排除全部passive，导致Moth受伤后甚至没有target；本次放行Moth并记录fled。
AI的flee分支改为看受惊锁存，逃跑叠加正弦方向；伤害者失效或真正脱战时清锁存。
回血也不应仅因越过50%阈值就倒转为攻击。

## 录像开场Garden实体：避免遗漏或归错地图

开场独立1526个world快照中还有以下类别。它们的行为已经有Garden系列录制校准，当前
Sewers录像不足以重新识别所有参数；这里列出完整census及现行参数来源，避免把它们
误写成Sewers自然生成物种。handle数只计本开场shard。

| 原生ID / mob | 已见稀有度、handle数 | 特殊攻击/现行移动参数 | layer |
| --- | --- | --- | --- |
| 1 Rock | C–R，20 | 静止体伤，半径25–50再乘稀有度缩放；本段未见Super碎裂 | 9 |
| 3 Ladybug | C–E，47 | 中立体伤；现行追击300/闲逛120，response10/s | 12 |
| 4 Bee | C–E，32 | C/U被动、高稀有度受激正弦追击；drive500/闲逛125，1.3rad、3.2rad/s、response10/s | 12 |
| 5 Baby Ant | C–R，26 | 被动体伤；闲逛125，母Ant Hole附近活动 | 12 |
| 6 Worker Ant | C–R，31 | 中立，母洞受伤会动员本洞Worker；追击300/闲逛125 | 12 |
| 7 Soldier Ant | C–E，51 | 警戒直追体伤；300/125，警戒拟合16×半径+目标半径 | 12 |
| 8 Queen Ant | U，1 | 本段只见消失记录；现行0.3s产卵停顿、约1s孵化为Soldier、存活上限20；300/90 | 12 |
| 9 Ant Hole | U/R，3 | 静止、各自有出生及按失血阶段释放预算；不因杀死子蚁无限补蚁 | 4 |
| 11 Hornet | C–E，18 | 预瞄导弹/后座，原生附着导弹；移动300/90、response10；C/U约2s、R1.9s、E1.7s一发 | 12 |
| 12 Centipede头 | C–R，7 | 头/身体独立原生链；驱动300/闲逛25，慢正弦游走 | 12 |
| 13 Centipede身体 | C–R，77 | 跟随前一段，切断后的晋升/分链按既有Garden证据；不是77个独立头 | 12 |
| 21 Spider | U/R，4 | 同上；毒+高警戒，所见稀有度还未达到织网门槛 | 12 |
| 27 Bumble Bee | C–R，7 | 闲逛drive400、约0.6rad/3rad/s摇摆，留下Pollen；现行间隔0.32s | 12 |
| 36 Dandelion | C/R，7 | 静止；受伤触发自带10枚原生导弹的有限旋转释放，不是无限周期炮台 | 9 |

以上现行参数并非都从这135秒重新拟合，详细出处和限制分别在
`garden2-calibration.md`、`garden3-calibration.md`、`garden-superhornet-calibration.md`、
`garden-spider-dandelion-evidence.md`。Queen只见死亡动画，不能据此宣称在本片段测得产卵。

## 修复范围、验证与复现

实现位于 `server/world/mob_ai.cpp`，参数在 `data/behaviors/raw/mobs-g3.json`、
`mobs-g4.json`，由 `tools/behaviors/merge.py`生成runtime数据。跨模块补充为原生
field44附件投影、携带实体碰撞固定、Moth真实受伤仇恨分支。

`world_sewers_behavior_test`覆盖：持包无自主公转、原生局部偏移、2rad/s限转、碰撞体无
一tick落后、同稀有度/未占用/近身拾取、载体删除后释放、Moth半血以上受一小击立即逃、
孵化10秒/并发3/累计6、Super损血阈值与死亡同稀有度Fly、Fly母死解除牵引，以及Roach
满血750/四分之一血500和远目标保留。测试使用空地图隔离墙、其他mob及花瓣干扰。

```sh
python3 tools/recording/audit/sewers_mob.py
cmake --build build/world/native --target world_sewers_behavior_test --parallel 4
ctest --test-dir build/world/native -R '^world_sewers_behavior$' --output-on-failure
```

若已有可信的本地冻结解码world缓存，可传`--world-cache /tmp/sewers-all-world-frames.pkl`；
`--track-cache`可保存私有compact轨迹以便后续研究。脚本输出只保留坐标、健康byte、状态、
图层和原事件定位，不提交原始WebSocket包体或鉴权信息。原录像SHA256在JSON中。

## 依据

- 原客户端：`reference/367f7f58/client.wasm`的f1434/f1968和已导出的mob tooltip。
- 录像与WebSocket帧：`data/local/recording/Sewers`，每个代表事件的sequence、socket、
  tick、relativeMs、记录offset均保存在JSON。
- 当前英文wiki：`reference/wiki/en/mobs/{Spider,Fly,Roach,Moth,Garbage}.md`及
  `Silverfish~2.md`。查阅的是当前Stats/Behavior/Spawning；历史章节的旧机制不作为现行实现。
- 地图总览的“Epic+ Spider”措辞与独立Spider页及既有录像L+速度分界矛盾，保留优先级
  更高的实测及Spider专页，未据地图概述把Epic改为360。

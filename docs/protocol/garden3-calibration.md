# Garden-3：mob 攻击、运动与 petal 机制校准

日期：2026-12-05。对象是 `data/local/recording/Garden-3/` 的录像和对应 websocket，原客户端构建为
`367f7f58cf1d58cdab9c5375804f83d84adb471f`。原始 `events.ndjson` SHA-256：
`3b680d430464b9b41d371cb71ae6bc73aa23a76168bc26456d81cac05b2a8b8c`。

本次修复了 Hornet 的后坐时机/强度、尾弹出现和射击阶段、Ant Hole 的阵营碰撞，以及 Web 的同实体弹射、落地、换装释放与减速通道。
Soldier Ant、Spider 的警戒距离采用跨四档样本支持的本地拟合；蚁穴 Digger 概率按英文现行 wiki 从 2% 校准为 10%。
客户端画面继续使用原生 petal、projectile、web 组件；没有新增客户端绘图。

## 证据与复现

| 内容 | 可读报告 | 原始定位与测量 |
| --- | --- | --- |
| Hornet 后坐、尾弹、完整射击阶段 | [Hornet 专项](garden3-hornet-evidence.md) | [Hornet JSON](evidence/garden3-hornet-audit.json) |
| 全部 mob、蚁穴接触、警戒、Queen 产卵 | [mob 专项](garden3-mob-evidence.md) | [mob JSON](evidence/garden3-mob-audit.json) |
| Web 飞行、换装请求、地面效果 | [Web 专项](garden3-web-evidence.md) | [Web JSON](evidence/garden3-web-audit.json)、[五条原帧轨迹](../../tests/recording/fixtures/garden3-web-flight-records.json) |
| 全部 petal 的原生类型、rarity、owner、静态属性 | 本文后两节 | [petal JSON](evidence/garden3-petal-audit.json) |

四个审计工具均可从录像直接重跑，不依赖临时缓存：

```sh
python3 tools/recording/audit/garden3_hornet.py
python3 tools/recording/audit/garden3_mob.py
python3 tools/recording/audit/garden3_web.py
python3 tools/recording/audit/garden3_petal.py
```

五条物理连接 `.72/.73/.74/.75/.76` 分别提供 3513/3421/3321/3242/3150 帧，共 16647 帧。
实际游戏 epoch1 为 16344 个不同 tick，范围 3711329–3727678，仅缺六个 tick；303 个 epoch0 帧属于前期场景。
各连接独立维护 codec，四条 resume-only 连接也必须显式使用冻结的 current build。解码后按 `(epoch,tick)` 合并，不能按接收次序或把五条连接当五次实验。

速度单位为世界单位/秒，距离单位为原始世界坐标；时间取 clock handle32776 的 field85 毫秒钟。
不用视频帧率、接收时间或假定 20/30/36Hz 换算速度。花朵52303023是主要跟随对象；其它玩家的花瓣保留各自 owner，不能并入其装备。
resume 上的相机跟随和花朵坐标可能陈旧，警戒候选还须核对直接坐标、朝向及状态边沿。

完整记录只接受已知布局和后继边界；稀疏记录还排除已确认 full/sparse 的内部字节范围。
owner、attachment、segmentLeader 中的 handle 值可能伪装成另一个记录，即使“后继 header 合法”也不足以接受。
加固后的 Hornet 提取中同帧几何冲突为零。初入视野不是出生，消失不是死亡；health byte 是归一化值，不能据此直接反算绝对 HP、伤害或 DPS。

以下标记区分证据强度：**帧测量**是可定位的状态、坐标或时序；**导出**是原 client.wasm 的静态属性；
**wiki**是当前行为正文；**本地拟合**是目前最贴近证据的实现参数，仍可能由新样本修正。
使用 `reference/2026-12-04/exports/` 和 2026-12-01 抓取的英文 wiki；中文只补缺或记录冲突。
未使用旧版可进入蚁穴、Legacy History、标为过时的图例或 Waves 等非本体玩法。

## 录像中的全部 16 类 mob

数量是去重可见 handle/身体段数，不代表地图总人口。C/U/R/E/L/M 为 Common/Unusual/Rare/Epic/Legendary/Mythic；
下表 drive 是目标驱动速度，转弯、惯性、Web、受击和接触会改变实际位移速度。
详细分 rarity 的半径、状态转变和速度分布见 mob JSON；稳定窗口互相重叠，不当作独立实验数量。

| mob / 原生 type | 可见数量、档位 | 攻击与运动机制 | 速度、警戒及核验结果 |
| --- | --- | --- | --- |
| Rock / 1 | 29，C–L | 固定身体接触伤害；半径随机 | 静止；C 半径实见26.93–47.54，不能统一尺寸。少量约6的外力位移不是巡游。 |
| Ladybug / 3 | 96，C–L | C/U被动；R+受伤反击，身体接触 | 巡游 drive120，稳定位移约120–123；本片没有存活 state1 平台，300追击沿用此前证据。 |
| Bee / 4 | 76，C–L | C/U被动、R+中立，受伤后追逐并接触，高身体伤害 | 巡游125，实见约121–123；500追击与正弦模型来自既有 Garden-SuperHornet，本片不独立重新证明。 |
| Baby Ant / 5 | 67，C–E | 被动身体接触；洞生个体受家园约束 | 巡游125；state0也会有300回巢，不能把回巢算成主动警戒。 |
| Worker Ant / 6 | 95，C–L | 中立；受伤或所属洞被攻击后追击 | 巡游125、追击/回巢300。洞被打只激怒属于该洞的 Worker，不应波及无关野生 Worker。 |
| Soldier Ant / 7 | 252，C–L | 主动发现花朵/友方单位并直追、接触伤害 | 巡游125、追击300；警戒本地拟合 `16R+targetR`。含8只友方R召唤物，半径22.8943，不能混作野生R半径30。 |
| Queen Ant / 8 | 6，C–R | 身体追击；产低一级蛋，停顿结束才出现蛋 | 追击300；警戒产卵间隔约1.5s、停顿0.3s、蛋约1s孵化。另直接录到未警戒产卵，周期未恢复。 |
| Ant Hole / 9 | 9，C–E | 固定接触体，失血释放蚂蚁 | 速度0，C/U/R/E半径40/48/60/76；挡敌对花朵，同侧野怪穿过。详见下节。 |
| Hornet / 11 | 49，C–M | 接近/悬停、锁定后转身尾射，导弹可独立受伤 | 闲游drive90、曲线位移可约85；慢移50、追近300。后坐不能并入AI速度。射击参数见专项。 |
| Garden Centipede 头 / 12 | 16，C–E | 头部曲线巡游，身体依次跟随 | 本片 state0 长平台约25；没有存活 state1 平台，300追击沿用既有证据。 |
| Garden Centipede 身体 / 13 | 146，C–E | 以 segmentLeader 链接前段，身体接触伤害 | 常见约23–25跟随位移；各段不是独立随机寻路个体。 |
| Spider / 21 | 58，C–L | 主动追击，身体伤害及毒，L+警戒时留网；自身免网 | 巡游120，C–E追击288，L+360；警戒本地拟合 `60R+targetR`，本片重复支持速度分档。 |
| Bumble Bee / 27 | 15，C–E | 被动、连续快速巡游并留下有伤害 Pollen | drive400；稳定位移中位约394.5–394.9，含转弯/惯性。不应套普通35%停顿。 |
| Digger / 32 | 1，R | 友方撞击野怪，低血转防御逃跑 | state1/state3位移均约298，支持300 drive；<5%逃跑和约3分钟自耗来自wiki，单只录像不能测生成概率。 |
| Dandelion / 36 | 15，C–E | 固定本体；被打后有限螺旋放种子，死亡释放剩余种子 | 本体0；种子是独立原生type1。短暂约10/40位移含接触，不改为巡游。 |
| Ant Egg / 40 | 5，全部U | R Queen的低一级蛋，孵成U Soldier | 不巡游；同位置匹配样本孵化1.0028–1.0207s，支持1s门槛加tick量化。 |

Common 基础战斗属性直接采用当前原客户端导出，**不是本片伤害实验**：

| mob | HP | 身体伤害 | 护甲 | 额外原客户端属性 |
| --- | ---: | ---: | ---: | --- |
| Rock | 50–100 | 10 | 1 | HP/半径存在个体变化 |
| Ladybug | 60 | 10 | 1 | — |
| Bee | 35 | 50 | 1 | — |
| Baby Ant | 25 | 10 | 1 | — |
| Worker Ant | 60 | 10 | 1 | — |
| Soldier Ant | 100 | 10 | 1 | — |
| Queen Ant | 250 | 10 | 1 | — |
| Ant Hole | 750 | 15 | 1 | — |
| Hornet | 60 | 50 | 1 | 导弹HP5、伤害10 |
| Centipede头 | 25 | 10 | 1 | type13身体段无独立 tooltip 行，不由health byte另造数值 |
| Spider | 60 | 15 | 1 | 毒总量40、15/s |
| Bumble Bee | 25 | 20 | 1 | Pollen HP5、伤害10 |
| Digger | 350 | 30 | 1 | 英文wiki部分表仍写375；遵循导出优先，不以wiki旧表覆盖350 |
| Dandelion | 25 | 15 | 1 | 种子HP2.5、伤害15；治疗抑制持续30s |
| Ant Egg | 150 | 3 | 1 | — |

其它 rarity 按 `mobs.jsonl` 各自完整行取值，不能把全部HP简单乘同一个固定倍率。

## 警戒距离：修改有依据，精确公式仍是拟合

候选只收普通野生、未掉血的0→1状态转变，并要求新朝向和上一tick指向主花朵的射线误差<0.02°。
用上一tick中心距比“看起来开始追了”更可复核，但仍有AI检查、发布相位、Poo和Light Bulb等混杂。

| 类型 | C/U/R/E前一tick距离 | 新拟合预测，主花朵R25 | 旧公式 |
| --- | --- | --- | --- |
| Soldier | 341.180 / 408.013 / 504.661 / 626.739 | 345 / 409 / 505 / 633，`16R+25` | `300+8R+25`，C会达到485 |
| Spider | 1034.577 / 1243.760 / 1549.540 / 1951.666 | 1045 / 1249 / 1555 / 1963，`60R+25` | `900×1.3^rarity` |

新预测与这些四档代表边沿的误差均不超过1.12%。旧值没有查到更强的独立边界测量，因此本次校准默认参数，
保留LOCAL拟合标记并添加跨档内外距离回归。这个选择不等于把采样边沿认定为官方精确阈值。
其它mob的裸装警戒距离、Hornet精确悬停界线、统一脱战时间，本片没有隔离实验，继续保留已有标记。

## Hornet：身体后坐与尾端导弹必须分开处理

末段大型黑色三角形是独立原生 type2 导弹，有自己的HP、变换、受击和死亡；不是额外mob或身体绘图开关。
本次取得328个明确“先挂载、后44清零”的发射边沿、394个导弹handle、314个短位置装填、311个连续再装填样本。

### 出现与挂载

| 参数 | 校准值和机制 |
| --- | --- |
| 原生组件 | mask0x4ea、type2、flags0、layer14；43/source与44/attachment均指向Hornet |
| 半径 | 从出生即为 `11R/30`，无零半径长大过程 |
| 新装填首tick | 局部位置 `(-2R/3,0)`，从身体内侧开始 |
| 下一tick | 同一handle伸到 `(-47R/30,0)`；原客户端父级变换/插值负责画面 |
| 局部角 | u16=32767，背向身体正面 |
| 发射 | 同一handle清44，坐标/角度改世界空间，43仍是源Hornet |
| 再装填 | 发射后0.5s门槛生成新handle；旧弹继续独立飞行 |

例如 L Hornet54142708 的尾弹55871137：tick3727462/localX−60、R33，下一tick3727463/localX−141、R33。
下一条可能是另一socket的full，不一定是sparse29；不能为“伸出”新增客户端动画。

### 完整射击阶段与后坐

从前摇开始锁射线、转身180°并停AI驱动；0.3s门槛后发射；**从前摇开始累计0.5s**才恢复普通朝向和驱动。
不能从已经量化到tick的发射时刻再机械加0.2s。前摇实见约0.300–0.335s，整个后向阶段约0.500–0.530s。

后坐方向是锁定射线的反方向，叠加在残留惯性上。C/U/R有效样本9/32/87，脉冲中位分别400.022/400.010/399.996，
因此旧140明显过小，应校准为400。E/L/M分别有136/12/3个干净样本，存在约400–480变化；其选择规则未恢复，不能凭分布假设均匀随机。
当前实现取400保守基线，Epic+不宣称精确复现。

后坐在**发射当tick已产生位移**。例如54142708在tick3726722→3726723/发射时，y从58764.9765625到58754.8359375，
26.501ms内后移10.140625；此前间隔仅+0.01953125。下一段独立反推同样给出约423.8的脉冲。
实现中一般击退积分早于mob攻击，因此新增后坐必须当步积分，不能等下一tick才移动。

```text
r = .992 ^ dtMilliseconds
displacement = velocity × .125 × (1-r)
velocityNext = velocity × r
```

后坐不是定速退后，也不是持续因目标靠近而倒退。普通移动惯性与射击前制动的精确全局响应尚未由此一并恢复；
本次没有把所有mob的移动响应统一改成该核函数。前摇首tick的正常运动与撤驱动积分顺序尚未隔离，当前保持先运动后进入前摇的阶段安排。

### 自由导弹

224个干净区间支持初速2000、巡航600、额外初速1400，使用同一个阻尼积分：

```text
travel = 600×dtSeconds + excessSpeed×.125×(1-.992^dtMilliseconds)
excessSpeedNext = excessSpeed×.992^dtMilliseconds
```

飞行方向在发射时锁定，不再主动追踪。当前wiki支持穿墙及穿同侧野怪；导弹自身可被花瓣击毁，不能把伤弹扣到源Hornet的HP。
62个明确发射→health0长寿样本聚集于3.000151–3.046925s，支持**从观测发射开始**计3s TTL。
发射当步可以推进位置，但不应先扣掉一tick寿命。

| rarity | C | U | R | E | L | M |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 完整发射周期门槛/s | 2 | 2 | 1.9 | 1.7 | 1.5 | 1.2 |
| 导弹HP（导出） | 5 | 25 | 125 | 625 | 3125 | 15625 |
| 导弹伤害（导出） | 10 | 30 | 90 | 270 | 810 | 2430 |

周期包含前摇，下一前摇可按“本次发射+周期−0.3s”安排；实测通常比门槛长约0.03s，是多次tick量化。
M只有两个干净周期，Ultra+和Super特殊攻击本片没有充分样本。尾弹提前受损后的重装时序也仍待恢复。

为便于继续校准，下列是**仍保留的实现拟合参数**，不能与上面的高精度帧测量混为一谈：

| Hornet参数 | 当前实现 | 证据边界 |
| --- | --- | --- |
| 普通警戒中心距 | `500+12×bodyR+targetR` | 本片未做裸装隔离，保留此前LOCAL拟合 |
| 普通射击距离 | `1200+bodyR+targetR` | 射击门槛本地拟合，不等于已恢复的警戒半径 |
| Epic+预测 | 按目标速度外推，参考弹速800 | wiki支持预测机制，800是此前LOCAL值；不拿它覆盖本片导弹实际2000→600的运动 |
| 前摇残速制动 | 响应8/s | 近似处理；精确首tick积分次序尚未隔离 |
| 普通移动响应 | 10/s | 既有本地模型，本片没有全局改为8.03217/s |
| 主动横移/径向退后比例 | 0 / 0 | 观测后坐以脉冲处理，避免额外持续倒退 |

## Ant Hole：友方野怪穿过，敌方花朵受阻

本片三个不同半径洞体把主花朵中心限制在“洞R+花朵R25”：

| 洞handle / rarity | 洞R | 实测最小中心距 | tick / sequence |
| --- | ---: | ---: | --- |
| 59476826 / U | 48 | 73.0005788 | 3716831 / 26752 |
| 53351945 / R | 60 | 85.0000307 | 3721943 / 50412 |
| 54987795 / E | 76 | 100.9998649 | 3726629 / 69789 |

洞的位置不动，花朵被固定圆边界分离。此前整个排除Ant Hole碰撞，会允许走到洞中央，应修复为固定接触体。
同时，非洞生的野生R Hornet53477583与U洞中心距64.82588<半径和93；E Spider36484559与R洞中心距32.19089<92.3；
Centipede身体54958169与另一R洞中心距37.49212<102。这不是只豁免自己的孩子：野生同阵营都能覆盖/穿过洞。

实现按阵营筛选；敌对花朵与玩家召唤物遇到野生洞时以固定体响应，同侧野怪不接受洞的分离/冲量。
**玩家召唤物与活洞的直接接触没有本片孤立样本**，该部分是阵营规则的推广；精确petal弹性也未由三次花朵接触重新测得。
洞生蚂蚁仍在精确洞中心出生，再由蚂蚁彼此及敌方接触散开。

有效英文正文给出初始3 Baby/2 Worker/1 Soldier，总预算5/8/26/1 Queen；洞被打激怒所属Worker。
按剩余HP释放的曲线、低一级概率仍沿用既有录像LOCAL拟合，不把本片不完整视野重新当全量预算。
当前英文 `Digger#Spawning` 明确蚁穴10%，中文蚁穴页给2%；遵循英文优先，将实现改为10%，保留来源冲突。
单只R Digger只证明能出现，不能支持2%或10%的频率统计。

Queen另有一项已观测而未完整恢复：38581086在tick3718209以state2未警戒产卵，0.313905s后产U蛋53714216，花朵当时约3000外。
之后约8s没有重复被动产卵；所以不能简单删除target条件，让所有闲逛Queen也每1.5s产一次。
本次保留警戒产卵实现，并将被动周期作为明确缺口；0.3s停顿、1.5s警戒节奏、1s孵化已有多例支持。

## Web：同一花瓣弹射，落地才进入reload

主花朵的Ultra Web由导出提供HP/伤害各3645、地面R200、duration10s、reload3s、activation0.5s。
五条完整飞行及四次换装释放都能回到原始帧字节；五次落地tick为3712667/3712871/3713149/3713252/3713448。

```mermaid
stateDiagram-v2
    [*] --> Orbit: 原生type20花瓣
    Orbit --> Flight: 攻击或防御触发，原handle径向弹射
    Flight --> Ground: 落地，花瓣死亡并生成新handle原生Web
    Orbit --> Ground: 摧毁或换装移除
    Ground --> Reload: 花瓣槽从此时计reload
    Reload --> Orbit: reload与activation按各自阶段处理
```

图中Ground代表该次地面释放；地面实体的10s寿命与花瓣槽的reload独立，不必等地面网消失才装填。
飞行期间保持type20、同一handle、HP和接触伤害，不能起飞时造一个无伤害projectile并立即reload。
攻击和防御都能触发，初始方向沿“花心→花瓣”的径向，并保留环绕速度；鼠标射线不是飞行方向。
两次明确输入与飞行角相差2.124605和0.861152rad，足以排除鼠标直瞄。

五条坐标轨迹独立求得阻尼率8.032009–8.032215/s，和 `−1000 ln(.992)=8.032171697/s` 吻合。
采用上面的 `.992/ms + .125s位移核`，二维RMS误差仅0.000844–0.001224；用 `exp(-8t)` 则约0.145–0.184。
约2200径向冲量加残留环绕速度是本地拟合，起飞当tick的正常积分与主人速度继承尚未唯一拆开。

飞行0.6795–0.7024s后落地，地面中心**严格等于原花瓣前一tick坐标**。
落地采用独立原生mask0x846a、style[2,8]、owner为花朵、attachment0、web flag1；Spider网flag0、Electric Web flag3。
当前用衰减速度<=10近似落地，但第四条在前一tick的推算速度已9.897仍存活，故精确条件/相位未恢复，不能写成已证明阈值。
六个完整地面生命期为9.9769–10.0125s，支持10s加一tick相位差。
落地后约0.6s就出现下一片是玩家reload加成下的观测，不把基础3s改为0.6s。

四次没有高速飞行的释放均能对上移除请求：三次command42把slot1 Web移到空slot11，另一次command53切到全空loadout17。
其中一片完整出现后约80ms就被移除，未满activation0.5s；换装释放不应受弹射arming拦截。
这四例证明换装路径，不应称为“四次碰撞击碎”。普通战斗摧毁仍能留网由英文现行Web正文确认，实现也统一覆盖。

### 减速强度、叠加与退出

旧分段表在稀有度差>=5封顶10%速度，无法解释Ultra Web对C Soldier约5.14的速度平台。
本片直接支持差值4/5/6的经验曲线：

```text
webFactor = .7 ^ (1.5 ^ (webRarity-targetRarity))
movementFactor = strongestContactWebFactor × otherTimedSlowFactor
```

| Ultra Web目标 | 清洁区间速度中位 | 曲线在300 drive下预测 |
| --- | ---: | ---: |
| C Soldier56102042，差6 | 5.142 | 5.160 |
| U Worker54991858，差5 | 19.754 | 19.991 |
| U Soldier56238336，差5 | 19.835 | 19.991 |
| R Hornet14728623，差4 | 49.045 | 49.309 |

其余rarity差是外推；wiki的70%/65%/50%/20%/10%明确是approximate，不当作精确分段常数。
同一种/不同rarity的Web及Electric Web共享通道，只取更强效果；再与Pincer等其它减速乘算。
Electric Web自己的因子和飞行等价部分仍依wiki/本地外推，本片五次主花朵发射均为普通Web。
普通Web曲线应用于Spider生成的同类原生地面网也是家族规则推广，未用本片另做裸装敌对花朵实验。

网37565393在tick3713236死亡，C Soldier当步约5.184；下一tick已61.147，随后109.906→144.934→177.391→200.845。
这排除额外0.5s同强度linger。实现每步移动前重算接触减速，寿命到期在移动后结算，因此过期帧保留最后一段减速，下一移动帧撤去该通道。
离开接触范围也在下一步重算时撤去该通道；实际速度继续由普通惯性恢复。
进入时也平滑减速，不能每tick直接硬裁切已有速度。
Spider在网内保持约272–294，直接支持免疫；Hel Spider、Mecha Spider、Shell免疫来自当前wiki。
边缘样本受1–2tick相位影响，尚不能精确反推触发半径，保留完整半径相交近似，不采用“半个mob半径”新规则。

## 主花朵的 19 类 petal

以下静态数值来自当前导出，工作机理对照当前wiki；除Web专项外，本片多为短暂换装/可见性样本，不能宣称逐一独立验证了实际治疗、伤害或buff值。
reload/activation分别列出，不能把A+B都当作“死亡后才开始的同一冷却”；具体arming按原有槽位阶段处理。
多副本数值按每一副本，主花朵累计不同handle数不等于同时装备份数。

| petal / 实见rarity | 工作机理与导出参数 | 基础reload / activation |
| --- | --- | --- |
| Light Ultra | 一个槽5副本，各HP729、伤害1895.4；多副本分占环绕位置 | 0.8s / — |
| Bubble M | 防御触发推动花朵，方向与该Bubble相对花心位置相反；不是鼠标瞄准 | 0.75s / 0.2s |
| Web Ultra | 同实体径向弹射，落地/摧毁/移除留R200、10s原生网；HP/伤害各3645 | 3s / 0.5s |
| Leaf Ultra | 持续自疗420.8883/s；HP8748、伤害11664 | 1.8s / — |
| Rice Ultra | HP729、伤害2916，优势是极短reload；不以wiki“20Hz”字样覆盖本片实际时钟 | 0.05s / — |
| Sand Ultra | 一个槽四颗，各HP911.25、伤害3645；同一簇而非Light式分占位置 | 1.5s / — |
| Yucca Ultra | 仅防御时自疗946.9988/s，wiki说明破损仍工作；HP7290、伤害3645 | 2.5s / — |
| Uranium E | 范围辐射同时伤害敌人和主人；HP2025，导出poison_per_second1350；不要从毒色直接推瞬时DPS | 2.5s / 1.5s |
| Powder M | 存活时movement_speed增量1.5，即单独为×2.5；受伤或靠近超上限怪物会被摧毁，最高允许E；不自叠加 | 4s / — |
| Poo Ultra | 活着时缩小主动警戒；导出减少量0.8665161，即剩余×0.1334839；不自叠加 | 2.5s / — |
| Light Bulb Ultra | R2100诱导中立/主动怪物，不把被动和固定体统一强制追击；HP7290、伤害3645 | 1s / 0.5s |
| Bur M | 命中护甲−364.5，3s；HP/伤害各1215 | 2s / — |
| Root M | 每2s加607.5花朵护甲，最多10层；物理命中掉一层，毒/雷电不按物理层抵扣 | 5s / — |
| Amulet E / L | 将过量治疗20% / 25%转换成护盾；不是额外瞬间治疗 | 2s / — |
| Shovel Ultra | 防御触发潜地2s，不能使用花瓣；动画/碰撞状态接入原客户端潜地逻辑 | 5.25s / 2s |
| Cogwheel Ultra | HP9477、伤害13851，间歇影响整圈转动；准确停顿/步进节奏仍为此前本地拟合 | 2.5s / — |
| Triangle Ultra | HP7290；每片伤害 `3645+2916×其它有效同档Triangle数`，3片各9477；不把副本handle数当叠层数 | 2s / — |
| Dust Ultra | 一个槽3颗，各HP1215、伤害3159；中立/防御聚簇，攻击扇开 | 0.8s / — |
| Lentil M | 每片使petal吸附范围增加48，可按装备累加；HP2916、伤害3159 | 2s / — |

Poo、Bulb、Powder、Bubble、Shovel及其他玩家的效果会改变场景，不能拿一段复杂战斗中的主花朵速度倒推裸装基础参数。
同理Root/Amulet/Yucca等影响承伤、盾和回血，无法只凭归一化HP更新区分所有来源。

## 实现与回归

| 实现位置 | 本次行为变化 |
| --- | --- |
| `server/world/mob_ai.cpp`、行为数据 | Hornet短尾出生、0.5s再装填、从前摇起0.5s锁后向、C–M周期、400后坐并在发射当步积分；Digger10% |
| `server/world/combat.cpp` | Hornet原生阻尼与发射起算3s寿命；原Web花瓣飞行/落地；每步重算独立Web减速通道 |
| `server/world/petal_abilities.cpp` | Web径向发射、保留环绕速度、飞行槽不提前reload |
| `server/world/world_instance.cpp` | Web落地、普通摧毁、换装共用原生地面释放；reload在破损/落地时开始 |
| `server/world/spatial_constraints.cpp` | Ant Hole固定体与阵营筛选；飞行Web保留花瓣接触和自身速度 |
| `server/world/status_effects.hpp` | Web/eWeb取强，再与其它时限减速相乘 |
| `data/behaviors/raw/mobs-g1.json` | Soldier `16R+targetR`、Spider `60R+targetR`，均标记LOCAL拟合 |
| `tools/behaviors/merge.py`、原始/合并行为JSON | 暴露射击周期/hold参数，Web发射/落地拟合参数与来源同步 |

原生编译通过。`ctest --test-dir build/world/native --output-on-failure --parallel 4`：**22/22通过**；
`python3 -m unittest discover -s tests/recording -p '*_test.py'`：**35/35通过**；行为合并校验通过。
回归覆盖多步长的Hornet尾弹、后坐、恢复/飞行，洞体固定和同侧穿过，Web同handle径向弹射、落地/换装/击碎、减速叠加与无linger。
另经真实Session编码/消费路径确认：飞行保持type20/owner/handle，落地另建flag1、layer2、style8、R200原生Web；既有type2导弹、Spider/eWeb投影回归也通过。
这些是服务端及协议回归，未把本轮核验描述为重新用原客户端实机试玩所有57种petal。

仍待定量恢复的部分：Epic+后坐400–480选择规律、尾弹提前击毁重装时序、Ultra+周期、精确裸装警戒/悬停、
Web起飞继承项和落地相位/边界、其它rarity差和Electric Web因子、Queen被动产卵周期，以及只有短暂视野样本的技能参数。
这些都在原始行为数据/专项报告保留未知项，没有用一次可见性消失或wiki近似表伪造精确常数。

## 附录：全部 57 类可识别 petal

下表按原生type排序，包含主花朵以外的玩家。档位来自完整descriptor；机制列为当前wiki/导出对照，
不是“该录像已独立验证每条机制”。逐owner、rarity的HP/伤害/特殊属性、reload/activation及首末完整帧定位均在petal JSON。
主花朵涉及的19类以“主”标出；Amulet两档仍算一种。投射物type2、地面Web和Bumble Pollen不能仅凭外形再计成另一种装备。

| 原生type / sid | 实见档位 | 主花朵 | 机制对照 | 主要正文 |
| --- | --- | --- | --- | --- |
| 2 / light | R, L, M, Ultra | 主 | 快reload、多副本分占环绕位置；Ultra为5份。 | [Light](../../reference/wiki/en/petals/Light.md#Function) |
| 5 / rose | M | — | 受伤时飞入己方花朵吸收并爆发治疗，再reload/arming。 | [Rose](../../reference/wiki/en/petals/Rose.md#Function) |
| 6 / stinger | E, M | — | HP1、高接触伤害、10s reload，高档多颗同槽。 | [Stinger](../../reference/wiki/en/petals/Stinger.md#Function) |
| 7 / iris | M, Ultra | — | 接触附毒；持续毒与身体物理伤害分别结算。 | [Iris](../../reference/wiki/en/petals/Iris.md#Function) |
| 8 / wing | S | — | 攻击时向外往复摆动增加有效接触距离。 | [Wing](../../reference/wiki/en/petals/Wing.md#Function) |
| 9 / missile | U | — | 攻击触发直线弹射，发射时可向附近目标微调，不持续制导。 | [Missile](../../reference/wiki/en/petals/Missile.md#Function) |
| 11 / cactus | Ultra | — | 装备提高最大花朵HP；不同于mob Cactus反伤。 | [Cactus](../../reference/wiki/en/petals/Cactus.md#Function) |
| 13 / bubble | C, L, M, Ultra | 主 | 防御时沿花心到该花瓣的反向推动花朵。 | [Bubble](../../reference/wiki/en/petals/Bubble.md#Function) |
| 14 / pollen | R | — | 攻击或防御时落地，地面持续5s造成接触伤害。 | [Pollen](../../reference/wiki/en/petals/Pollen.md#Function) |
| 16 / beetle_egg | Ultra | — | 长reload后出现低HP蛋，蛋破损孵出友方Beetle。 | [Beetle_Egg](../../reference/wiki/en/petals/Beetle_Egg.md#Function) |
| 19 / yin_yang | L, M, Ultra | — | 奇偶数量改变整圈转向；增加数量还会改变环绕列/层。 | [Yin_Yang](../../reference/wiki/en/petals/Yin_Yang.md#Function) |
| 20 / web | Ultra | 主 | 同一花瓣径向弹射，落地/摧毁/换装留网，落地才reload；详见专项。 | [Web](../../reference/wiki/en/petals/Web.md#Function) |
| 22 / leaf | R, E, L, M, Ultra | 主 | 被动持续自疗；Ultra导出420.8883/s。 | [Leaf](../../reference/wiki/en/petals/Leaf.md#Function) |
| 24 / rice | U, M, Ultra | 主 | 极短0.05s reload的接触花瓣，实际刷新还受模拟tick量化。 | [Rice](../../reference/wiki/en/petals/Rice.md#Function) |
| 25 / corn | L, M, Ultra | — | 高HP、长reload的接触花瓣。 | [Corn](../../reference/wiki/en/petals/Corn.md) |
| 26 / sand | Ultra | 主 | 同一槽内4颗聚簇，耐久和伤害按每颗；Duplicator可增加颗粒。 | [Sand](../../reference/wiki/en/petals/Sand.md) |
| 27 / pincer | M, Ultra | — | 接触附毒并减速0.75s；与Web独立乘算。 | [Pincer](../../reference/wiki/en/petals/Pincer.md) |
| 28 / yucca | L, M, Ultra | 主 | 防御时持续自疗，破损仍有效；Ultra导出946.9988/s。 | [Yucca](../../reference/wiki/en/petals/Yucca.md) |
| 29 / magnet | R, M, Ultra | — | 仅活着时提供拾取范围；多片不简单无限累加。 | [Magnet](../../reference/wiki/en/petals/Magnet.md) |
| 31 / starfish | Ultra | — | 低于75%HP时持续自疗，破损时效果仍可工作。 | [Starfish](../../reference/wiki/en/petals/Starfish.md) |
| 36 / shell | M, Ultra | — | 给己方花朵临时护盾并按现有盾量衰减；盾与HP分开。 | [Shell](../../reference/wiki/en/petals/Shell.md) |
| 38 / dahlia | Ultra | — | 3个小Rose式分次吸收治疗，不能把总槽治疗当每副本。 | [Dahlia](../../reference/wiki/en/petals/Dahlia.md) |
| 39 / uranium | R, E, L, M | 主 | 范围辐射同时伤主人，距离/目标类型影响效果，落地也能持续。 | [Uranium](../../reference/wiki/en/petals/Uranium.md) |
| 40 / sponge | Ultra | — | 减少最大HP，将可吸收伤害变成延期伤害债务；移除时结清余额。 | [Sponge](../../reference/wiki/en/petals/Sponge.md) |
| 41 / soil | Ultra | — | 加花朵HP、半径并减速；受阻时尺寸增大可能延迟生效。 | [Soil](../../reference/wiki/en/petals/Soil.md) |
| 42 / fang | Ultra | — | 按自身造成伤害吸血。 | [Fang](../../reference/wiki/en/petals/Fang.md) |
| 46 / clover | R, L | — | 增加Luck，影响Dice/生成rarity；L另有额外掉落机制。 | [Clover](../../reference/wiki/en/petals/Clover.md) |
| 47 / powder | L, M, Ultra | 主 | 存活时加速；受伤/靠近超档怪被摧毁，不自叠加；M单独×2.5、允许最高E。 | [Mysterious_Powder](../../reference/wiki/en/petals/Mysterious_Powder.md) |
| 49 / basil | M | — | 提高花朵收到的治疗；不把加成值误作固定回血。 | [Basil](../../reference/wiki/en/petals/Basil.md#Function) |
| 52 / poo | Ultra | 主 | 活着时缩短主动警戒，不自叠加；破损可立刻失去隐蔽效果。 | [Poo](../../reference/wiki/en/petals/Poo.md#Function) |
| 54 / lotus | Ultra | — | 按固定每秒额度抵消花朵所受毒伤。 | [Lotus](../../reference/wiki/en/petals/Lotus.md#Function) |
| 55 / bulb | Ultra | 主 | 扩张中立/主动怪物对主人的警戒范围，Ultra半径2100。 | [Light_Bulb](../../reference/wiki/en/petals/Light_Bulb.md#Function) |
| 56 / cotton | M, Ultra | — | 将花朵所受伤害转移到自身耐久，耗尽后reload。 | [Cotton](../../reference/wiki/en/petals/Cotton.md#Function) |
| 57 / carrot | Ultra | — | 攻击弹出，可与墙、怪物及怪物投射物反弹；Ultra HP/伤害各13122。 | [Carrot](../../reference/wiki/en/petals/Carrot.md#Function) |
| 58 / bone | S | — | 高护甲接触花瓣，每次受击损失一半当前护甲。 | [Bone](../../reference/wiki/en/petals/Bone.md#Function) |
| 63 / blood_stinger | L | — | 高伤害、HP1；每次生成扣主人固定生命。 | [Blood_Stinger](../../reference/wiki/en/petals/Blood_Stinger.md#Function) |
| 64 / bur | M, Ultra | 主 | 命中削甲3s；主花朵M削甲364.5。 | [Bur](../../reference/wiki/en/petals/Bur.md#Function) |
| 65 / root | M | 主 | 每2s一层护甲、最多10层，物理受击掉层，取有效Root。 | [Root](../../reference/wiki/en/petals/Root.md#Function) |
| 68 / talisman | Ultra | — | 概率闪避可适用的物理伤害，多份按未闪避概率相乘。 | [Talisman_of_Evasion](../../reference/wiki/en/petals/Talisman_of_Evasion.md#Function) |
| 70 / amulet | E, L | 主 | 过量治疗按比例转护盾，比例随rarity；主花朵E20%/L25%。 | [Amulet](../../reference/wiki/en/petals/Amulet.md#Function) |
| 71 / compass | Ultra | — | 指向最近Super+ mob，按rarity的activation后更新；Ultra activation3s。 | [Compass](../../reference/wiki/en/petals/Compass.md#Function) |
| 73 / shovel | Ultra | 主 | 防御触发潜地2s，禁用花瓣，碰撞/受伤状态随潜地改变。 | [Shovel~2](../../reference/wiki/en/petals/Shovel~2.md) |
| 74 / coin | Ultra, S | — | 普通接触机制，以属性为主，没有Coin投射机制。 | [Coin](../../reference/wiki/en/petals/Coin.md) |
| 78 / privet | Ultra | — | 目标已有毒时，命中追加约0.2s现有毒DPS；自身不创建基础毒。 | [Privet_Berry](../../reference/wiki/en/petals/Privet_Berry.md) |
| 79 / glass | U, E, L, M, Ultra | — | 无普通耐久消耗，可穿体；同一目标每秒最多伤害一次。 | [Glass](../../reference/wiki/en/petals/Glass.md) |
| 81 / orb | M | — | 提供mana/最大mana，消耗时恢复固定mana；M为264、base1848。 | [Mana_Orb](../../reference/wiki/en/petals/Mana_Orb.md) |
| 85 / magic_leaf | M, Ultra | — | 生成mana并提供base_max_mana；不是Leaf治疗。 | [Leaf_-_Magic](../../reference/wiki/en/petals/Leaf_-_Magic.md) |
| 91 / magic_bubble | M | — | 消耗mana，沿当前移动方向推动；与普通Bubble方向规则不同。 | [Bubble_-_Magic](../../reference/wiki/en/petals/Bubble_-_Magic.md) |
| 92 / nazar | L, Ultra | — | 三次伤害大幅减免后进入长恢复；排除伤害种类按当前wiki。 | [Nazar_Amulet](../../reference/wiki/en/petals/Nazar_Amulet.md) |
| 95 / mecha_missile | M | — | 配合同档或更高Mecha Antennae时追踪最近敌人。 | [Missile_-_Mecha](../../reference/wiki/en/petals/Missile_-_Mecha.md) |
| 98 / cog | U, M, Ultra, S | 主 | 接触伤害并周期影响整圈花瓣转动；精确节奏仍是本地拟合。 | [Cogwheel](../../reference/wiki/en/petals/Cogwheel.md#Function) |
| 106 / triangle | Ultra | 主 | 同档装备间按base+bonus×其它有效份数强化；Eternal/Unique有特殊受益档。 | [Triangle](../../reference/wiki/en/mechanics/Triangle.md#Function) |
| 107 / electric_web | Ultra | — | 释放地面网10s，范围雷电伤害和减速；与普通Web取更强减速。 | [Electric_Web](../../reference/wiki/en/petals/Electric_Web.md#Function) |
| 109 / sawblade | Ultra | — | 高接触属性，Reach/Third Eye不额外扩张其攻击距离。 | [Sawblade](../../reference/wiki/en/petals/Sawblade.md#Function) |
| 111 / dust | Ultra | 主 | 3颗粒，中立/防御聚簇，攻击扇开。 | [Dust](../../reference/wiki/en/petals/Dust.md#Function) |
| 112 / broccoli | Ultra | — | 破损后散出3枚均匀分布的独立弹体；Ultra弹体HP2430/伤害3645。 | [Broccoli](../../reference/wiki/en/petals/Broccoli.md#Function) |
| 113 / lentil | M, Ultra | 主 | 增加花瓣吸附/追随目标范围；M每片+48。 | [Lentil](../../reference/wiki/en/petals/Lentil.md#Function) |

# Garden-2 / Garden-AntHole：Mob 行为校准

本次同时检查两份 canvas 录像、原始 WebSocket 帧、当前客户端提取物和本地 wiki，
并据此修正服务端。客户端构建为 `367f7f58cf1d58cdab9c5375804f83d84adb471f`。
此文给出实现结果和所有可确认物种的覆盖；详细事件、模型比较及记录偏移见三个专项报告：

后续[Garden-SuperHornet校准](garden-superhornet-calibration.md)已补充或更正Bee摆幅与朝向、
Ladybug追击300、Garden Centipede的Epic门槛/25与300速度/连续慢曲行、Bumble Bee持续摆动、
蚁穴layer4及Hornet无主动径向后退。下文没有独立恢复的旧结论，以该后续证据为准。

- [Hornet / Bee](garden-hornet-bee-evidence.md)：尾弹、前摇、预测模型、射速、飞行及移动。
- [Spider / Dandelion](garden-spider-dandelion-evidence.md)：织网时机、速度、网寿命、种子与发射。
- [Ant Hole / 蚂蚁](garden-ant-hole-evidence.md)：出生批次、精确坐标、稀有度、HP 曲线、回巢和产蛋。
- [全物种审计 JSON](evidence/garden2-mob-audit.json)：主连接 census、尺寸、存活位移分布、稳定段和状态转换。

## 测量方法与边界

Garden-2 共解码 15,667 个世界快照，Garden-AntHole 共 2,971 个；同一状态可能经多个
物理连接重复投影。全物种摘要各取一条主连接，分别为 `page:89064.58` 的 3,135 帧和
`page:89064.78` 的 890 帧；专项调查按所需事件核对其它连接，并避免重复计数。
因此“full 首见”首先表示进入视野，只有同 tick 的 HP 变化、精确出生坐标及前后状态一起
支持时才将它视为生成事件。不能把 arriving 标志直接当作服务器出生标志。

所有速度单位为世界单位/秒，距离为世界坐标单位。计时采用时间实体 `32776` 的字段 **85**
（单调毫秒），不是 WebSocket 到达时间，也不假定固定 tick Hz。当前构建的坐标为29/31、
角度32、mob 状态35、source43、attachment44；旧构建文档中的23/24、84/85不能直接套用。
mob 状态的掩码1表示警戒，掩码2是 Queen 产卵等活动状态；projectile flags33 是另一字段。

存活移动统计排除 HP0；视野重入、删除、epoch 变化和时钟缺失都会切断差分。
连续四段相近位移用于找速度平台，并不证明官方速度上限。接触冲量、击退、转弯、减速、
产卵和前摇都会让位移与 AI 驱动速度不同。镜头也可能在死亡后停留，友军召唤物和其它玩家
可能成为真实目标；警戒/射程尤其不能只按镜头距离的最大值定常数。

优先使用原客户端确定协议、显示路径、几何和战斗 catalog；wiki 用于核对行为和稀有度门槛。
仅采用本体的现行段落，不使用旧的可进入蚁穴机制、历史行为或非本体条目。
以下把 **实测/机制** 和 **LOCAL 拟合**分开，客户端并不包含可直接恢复的服务端 AI 实现。

## 五项重点的修复结果

| 对象 | 录像及 wiki 确认 | 当前重建与参数边界 |
| --- | --- | --- |
| Hornet 尾弹 | 独立原生 type2；半径=本体×11/30，尾部距离=本体×47/30；43/44指向本体；发射复用同一个 handle、44清0；新 handle 重新装填 | 原先只有 Wasp 挂载，现在 Hornet 也走真实挂载/脱离路径。射击后约0.55s重装；挂载弹被打毁后的同等重装延迟仍是本地选择 |
| Hornet 前摇和预测 | 转身约180°后保持方向约0.3s，再发射；移动逐渐衰减；Epic+预测，Legendary+加快 | 在前摇开始时锁定一次恒速拦截，发射时不重瞄。稳速目标上预测速度800的角误差中位E/L约0.325°/0.407°，明显优于600；800是模型拟合 |
| Hornet普通锁敌朝向 | 接近及后坐退移时头朝当前花朵；例954582径向速度−101.37、头部角误差仅0.349° | 朝向独立于速度，每tick追踪目标；悬停区`strafeSpeedScale=0`，取消主动切向横移。射击前摇与Super旋转分别覆盖普通朝向 |
| Hornet 射速、飞行 | E/L/M/Ultra连发中位间隔1.735/1.535/1.232/1.231s；导弹最终600，初段更快并衰减 | 完整周期拟合1.75/1.55/1.25/1.25s，包含前摇。发射2200→600、响应8/s，刹停响应8/s为连续积分拟合。未录足的Common–Rare暂用1.75s；后坐140、悬停带及Super技能仍未独立测出 |
| Hornet 距离 | E/L满血起警边界约1200/1600；前摇起点大量超过旧620中心距射程 | 警戒拟合 `500+12×本体半径+目标半径`；开火拟合边缘间距1200，即中心距再加双方半径。它们是独立参数，受Poo、扫描延迟和其它目标干扰，不能称为官方公式 |
| Spider 织网 | 高稀有度从0→1警戒同tick出现首网；闲逛移动不产生可信新网；随后约0.6s一张；半径=本体×0.7，寿命约10s | 改为警戒后立即启动，并在失去目标后停止。Legendary+门槛、Web/Electric Web免疫、接触中毒保留；取消严格的移动阈值是实现选择，录像未隔离完全被阻挡时是否仍织网 |
| Spider 运动、警戒 | Rare/Epic稳定追击288，Legendary/Mythic360；闲逛约120；L警戒边沿可到约2570 | 修正全档300、固定1200；警戒用 `900×1.3^rarityId` LOCAL拟合，C=0；U/E/L约1170/1977/2570。其它档外推；Super巨网数值没有本次实测 |
| Bee | 慢曲线游走并停顿；Rare+普通受伤反击，C/U仅特殊激怒；激怒后摆动追击直到目标死亡。Mythic存活追击最大观测482.1，含明显正负侧向分量 | 驱动500的LOCAL拟合、响应10/s、闲逛125；后续Garden-SuperHornet将摆幅0.85修正为1.3rad，角频率仍为3.2rad/s，头朝驱动方向。波形仍未唯一恢复。按wiki保留目标至其死亡 |
| Ant Hole 出生 | 受伤批次及死亡批次在洞中心完全相同的f32坐标出现；非Queen可同级或低一级，Queen同级；同次伤害可释放多只 | 移除外圈出生及空闲位置搜索；新生首帧保持中心重叠，下tick才参与蚂蚁彼此的分离。普通蚁降级概率50%是32个观测的拟合；洞独立维护终生预算，回血不补充 |
| Ant Hole HP分布 | 第一额外Baby约96.5%；HP108/255时额外Baby/Worker/Soldier=2/6/8 | Baby区间100%→93%、Worker95%→60%、Soldier65%→0%是可调整的LOCAL线性拟合。旧Soldier85%起始会在该点生成12只额外兵蚁，明显过多 |
| 洞体碰撞、回巢 | 用户补充：洞体不参与重叠分离或碰撞冲量。录像另确认洞生Baby/Worker边缘离洞超过500时仍为state0，以约300返回 | 洞体退出生成避让及实体碰撞响应，保留受击和接触伤害。回巢为独立模式，不能把300设成永久闲逛速度；返回停止在中心距25是LOCAL选择，洞消失后取消此模式 |
| Dandelion 外圈及射速 | 10个独立原生type1，半径=本体×0.36，环距离=本体×1.8；本体受伤后下tick从local slot0开始，约每0.2s一颗，径向发射；被毁槽位直接跳过 | 修正2.5s旧间隔及朝目标选首槽；发射成为自动有限序列，目标离开/死亡不打断。附着及飞行种子均可被正常命中、掉血和销毁；仅击打种子不激活本体。种子不再生，死亡同tick释放全部存活附着handle，最终巡航600；初速300/响应8/s为加速拟合 |

### 蚁穴预算的资料分歧

英文 wiki 的终生 Baby/Worker/Soldier/Queen 为 **5/8/26/1**，初始3/2/1。
本片 Common 洞可以确认初始1兵蚁加死亡24只，合计25；Unusual同样只录到额外24只。
这是值得继续核对的差异，但当前扫描并非完整世界重放，不能严密排除未投影或未知记录。
实现暂保留英文26，不能写成“录像实测26”，也不能混用中文旧4/7/25总数。
Queen低于40%释放沿用英文资料；本片只有约41.6%→死亡的大跳，无法独立定位40%阈值。

Common死亡批次还同中心出现真实 **Digger（mob32）**；不是Ant Egg（mob40）。
按当前中文页补充死亡时2%出同级Digger，录像只验证生成种类、时机和位置，没有验证2%的概率。

## 其它出现物种与保留项

两片主连接各确认13种，合并共 **16种**，包含独立的Centipede Body和Ant Egg。
以下把没有新改动的物种也列出，避免把五项重点当作全片唯一生物。
半径倍率为Common–Super：1/1.2/1.5/1.9/3/5/8/13；本片并未覆盖每种的所有档。
HP、护甲、身体伤害、弹体伤害/生命继续由原客户端catalog提供，不从压缩HP字节重新猜值。

| ID / Mob | 本片观察与wiki机制 | 校准/保留 |
| --- | --- | --- |
| 1 Rock | 静止、被动；Common可见随机半径25.40–43.12，另片27.53–32.63 | 保留现有随机尺寸；不从少量样本推断分布。录像没有Super分裂过程，相关wiki机制及LOCAL弹出参数保持 |
| 3 Ladybug | Common半径30；闲逛位移p95约118–119，支持120驱动；有Mythic警戒位移约294 | Rare+普通受击反击、C/U普通受击被动；后续Garden-SuperHornet的Rare/Ultra平台确认追击300、每tick直接朝目标。脱战距离仍未独立恢复 |
| 4 Bee | Common半径25；曲线、停顿、摆动接近 | 上表所述500追击拟合、125闲逛、目标保留；尾刺不作为可发射missile |
| 5 Baby Ant | Common17.5；普通游走约125、被动；洞生另有300回巢 | 增加洞生home状态；保留当前英文Uranium页不再使Baby追玩家的规则。自然Ant Egg的击破概率沿用现有资料，不能从Queen蛋外推 |
| 6 Worker Ant | Common20；闲逛约125、追击300；洞受伤会唤醒所属Worker | 保留来源绑定；补回巢和wiki的追至目标死亡；野生/其它洞的Worker不联动 |
| 7 Soldier Ant | Common20；直接追击平台约300；最小警戒的wiki定性一致 | 保留此前 `300+8×本体半径+目标半径` 警戒拟合及Queen士兵绑定；本片群体击退可使瞬时位移远超300，不能当主动速度 |
| 8 Queen Ant | Common40/U48；native clock稳定约300；约1.5s开始一次产卵，停约0.3s后出蛋；蛋低一级 | 修正旧350/1.7s/先出蛋再停；使用原生mob活动位，先停后出蛋；每母体独立上限保留，洞死后Queen及其蚂蚁继续存在 |
| 9 Ant Hole | Common40/U48；静止；精确中心释放 | 见上；洞体无重叠响应，预算、HP和来源归属分开处理 |
| 11 Hornet | Common基准30，U36/R45/E57/L90/M150/Ultra240 | 原生挂载、锁定前摇、预测、分档射速与飞行动力学见上；没有本片Super行为证据 |
| 12 Centipede | Common35；闲逛稳定25；头部9个Body构成10节 | 后续Garden-SuperHornet更正本地英文快照的Rare门槛为Epic；低级断链后仍被动，高级继任追击300。闲逛为0.6rad/0.1rad每秒摆动叠加±0.006rad每秒慢转 |
| 13 Centipede Body | 半径同头，跟随前节；独立索敌或被推移的位移不能当作整链巡游速度 | 保留真实leader关联与切断晋升，不把body瞬时131等平台覆盖头部25 |
| 21 Spider | Common基准17；Legendary51/Mythic85 | 288/360分档、警戒与网见上；毒伤/免疫读取既有机制 |
| 27 Bumble Bee | Common30；各档飞行p95约399、稳定段395–399 | 既有400驱动吻合；保留约0.32s原生type5 Pollen、catalog HP/damage和阵营。Pollen寿命和Uranium后追法没有本次独立测定 |
| 32 Digger | Common半径50；Common洞死亡时出现 | 接入同中心死亡生成；其它移动/互动行为没有受控样本，保留NPC实现，不据受击位移256猜追击速度 |
| 36 Dandelion | Common30/U36，静止；独立外圈子实体 | 有限螺旋、0.2s、死亡齐射和600巡航见上；命中减疗20%持续30s，30s不是弹体寿命 |
| 40 Ant Egg | Queen的Common蛋半径30；五次1.003–1.033s后同坐标出现Soldier | 保留约1s孵化与第一帧坐标，改为Queen停顿结束时才创建蛋；自然蛋的生成与击破路径单独保留 |

## 实现位置及复现

行为源文件为 `data/behaviors/raw/mobs-g1.json`、`mobs-g2.json`，由
`tools/behaviors/merge.py` 生成运行时表；新增数值均有证据说明或LOCAL标注。
主逻辑在 `server/world/mob_ai.cpp`，弹体积分和受伤启动在 `combat.cpp`，
洞体重叠/冲量排除在 `spatial_constraints.cpp`。没有添加客户端画面。
尾弹、种子和Web均使用当前原客户端已有的真实实体/attachment/render路径。

```sh
python3 tools/recording/audit/garden_mob.py
python3 tools/recording/audit/hornet_bee.py
python3 tools/recording/audit/spider_dandelion.py
python3 tools/recording/audit/ant_hole.py
python3 tools/behaviors/merge.py --check
python3 -m unittest discover -s tests/recording -p '*_test.py'
cmake --build build/world/native --parallel 4
ctest --test-dir build/world/native --output-on-failure
```

新增回归以原世界的生产路径验证挂载handle、锁定预测/前摇、尾弹重装与减速、
固定槽位和自动有限螺旋、警戒首网/间隔/寿命、Spider分档速度、蚁穴首帧精确出生、
HP108/255批次、Baby/Worker回巢、洞体无分离/无冲量但可受伤，以及Bee摆动和远距目标保留。
Queen既有测试同步改成先停后产蛋和300速度，并保留同坐标孵化检查。

2026-12-04最终验证：原生构建成功；完整CTest **22/22通过**；录像解码单元测试
**35/35通过**；行为表`merge.py --check`通过；四个审计脚本的Python语法检查通过。
全物种审计JSON已按排除死亡区间的最终脚本重新生成；三个专项报告保留可复核事件和偏移。
`git diff --check`通过。

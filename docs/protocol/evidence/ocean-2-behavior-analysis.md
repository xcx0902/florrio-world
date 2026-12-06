# Ocean-2：mob 攻击方式、移动参数与 petal 机制证据

本文只分析 `data/local/recording/Ocean-2`。结论按 **原 client 导出 / websocket 实测 / 当前英文 wiki / 待确认** 分层；没有把同级重建项目当作原版依据。这里的 tick 是服务器快照里的计数，坐标和半径是 wire 中的世界单位，均不是视频像素。

配套材料：

- [完整测量、来源序号与原始属性](ocean2-only-behavior-measurements.json)：包含分稀有度半径、状态速度分布、逐帧轨迹、装备归属、Poo 存活界限和关键状态切换。
- [Leech / Pearl 原生 full record 最小样本](ocean2-only-native-fixtures.json)：只保留实体和相邻实体头，不包含认证消息。
- [运动与恢复曲线](ocean2-motion-measurements.svg)：Shell 脉冲、Crab 持续冲刺、Starfish 回血、Shell 残血回盾。

![Ocean-2 selected native wire measurements](ocean2-motion-measurements.svg)

## 1. 记录范围与可复核方法

`events.ndjson` 的 SHA-256 是 `8549b4988ba5cdb41d48b5c709812fcfcbfe7e3915bbc065c25857e80ed56188`。显式指定 client build `367f7f58cf1d58cdab9c5375804f83d84adb471f` 后，共解出 **33,275 个 game frame、10,717 个 world snapshot，codec error 为 0**。录制开始时已有恢复连接，部分 socket 没有新的 guest hello；自动依赖握手选择版本会把大量可解数据误判为缺 codec，不能据此缩短样本。

全记录里包含选服/预览世界。实际 Ocean 轨迹只使用 `page:36285.65` 到 `.69`、`epoch=1`，共 **10,272** 个快照；主分析连接 `.65` 有 2,111 个，范围是 `seq1621 / tick520080 / 27.893s` 到 `seq57261 / tick530350 / 446.261s`。不能把预览 socket 的坐标和 tick 接到这个世界中。视频约 446 秒，检查了各非空 canvas 分段合计 43 张时间对齐画面：进入 Ocean、Oracle 菜单、切换战斗套装、海星/螃蟹/水母交战、约 287 秒死亡以及复活后的返回过程都与帧序列吻合。

full record 先限定已确认的 component mask，再检查后续实体边界；sparse record 只在已经由 full record 确立的 handle 上读取已知字段，并限制在实体 block 中。轨迹按 `(connection, epoch, tick)` 分开，字段未更新时保留此前值，遇到未知 sparse payload 的候选直接舍弃。**这些是经过约束的扫描候选，不宣称已经完整顺序回放所有实体。** 关键样本同时保留 sequence、connection、epoch、tick、相对时间与 byte offset，便于回到原帧复核。

速度默认用相邻样本的 `hypot(dx,dy) / deltaTick`，同一连接、同一状态、两端存活且 `0 < deltaTick <= 10`。统计包含碰撞、转弯、目标接近和状态效果，不能直接把最大值或总体中位数当成 AI 配置里的理想速度。

`.65` 每 20 个快照的较长窗口给出的实际吞吐中位数约 **24.5875 ticks/s**；窗口值约 19.11–35.20，存在延迟和批量送达。这个值只用于理解该段录像的本地时间尺度，**没有证明原版 nominal tick rate 是 25 Hz 或 30 Hz**。视频设置的 30 fps 也不能替代服务器 tick rate。本文优先保留单位/tick；若举例换算单位/秒，只是录像实时间近似。

## 2. 出现的 mob 与几何参数

识别到 Bubble、Shell、Starfish、Crab、Jellyfish、Sponge、Leech 头/身和 Oracle。除 Oracle 外，最高 mob 稀有度为 Mythic；**没有 Ultra、Super、Eternal mob 的直接录像证据**。Super 专属机制只作为当前 wiki 校验规则，不伪装成片内观察。

下表的样本数按实际 Ocean 世界去重 handle。C/U/R/E/L/M 分别是 Common/Unusual/Rare/Epic/Legendary/Mythic。倍率 `1 / 1.2 / 1.5 / 1.9 / 3 / 5` 由多种固定半径 mob 同时验证。

| mob | ID | C/U/R/E/L/M 的去重数量 | 片内原生半径与约束 |
| --- | --- | --- | --- |
| Bubble | 26 | 48/64/25/22/71/8 | 同稀有度也不同；除稀有度倍率后的半径落在约 50–75，Common 实测 50.1699–74.8492 |
| Shell | 28 | 15/11/1/3/10/3 | 40/48/60/76/120/200，固定基础半径 40 |
| Starfish | 29 | 2/6/8/16/69/12 | 32/38.4/48/60.8/96/160，固定基础半径 32 |
| Crab | 30 | 4/15/2/6/56/11 | 35/42/52.5/66.5/105/175，固定基础半径 35 |
| Jellyfish | 31 | 2/15/14/16/60/10 | 50/60/75/95/150/250，固定基础半径 50 |
| Sponge | 33 | 11/12/12/8/35/3 | 同稀有度不同；除倍率后约 50–75，Common 实测 50.0250–70.0452 |
| Leech head | 34 | 0/4/1/4/18/3 | U/R/E/L/M 为 12/15/19/30/50；基础半径 10 是由倍率推得，没有 Common 直接样本 |
| Leech body | 35 | 0/40/10/40/180/30 | 与对应 head 半径相等，每个 head 正好 10 个 body |
| Oracle | 64 | 1/0/0/0/0/0 | Common 半径 70 |

Bubble/Sponge 的“50–75”是观察范围，不证明生成分布是均匀分布，也不证明精确端点可取。同一个 handle 的半径保持稳定。不能把这两种 mob 简化成所有个体相同半径，更不能把重建 catalog 里的通用 `simulation.radius=30` 当作原版数据。

### 原 client 的数值底稿

生命、伤害和护甲优先来自 `reference/367f7f58/exports/mobs.jsonl`；这些属性在当前英文 wiki 中基本一致。以下 C / M 对照帮助识别数量级，其余稀有度在配套 JSON 中逐项保存。

| mob | Common：生命 / 接触伤害 / 护甲 | Mythic：生命 / 接触伤害 / 护甲 | 额外属性 |
| --- | --- | --- | --- |
| Bubble | 1 / 5 / 6 | 3,159 / 1,215 / 1,409 | 仅接受 physical；免疫 poison、lightning |
| Shell | 50 / 10 / 1 | 157,950 / 2,430 / 194 | 最大盾=初始最大生命；Pearl 生命 C50、M156,250，伤害 C10、M2,430 |
| Starfish | 50 / 20 / 1 | 157,950 / 4,860 / 194 | wiki 护甲写有未取整小数，见下述差异 |
| Crab | 75 / 25 / 1 | 236,925 / 6,075 / 194 | 接触 physical |
| Jellyfish | 75 / 25 lightning / 1 | 236,925 / 6,075 lightning / 194 | 周期闪电另为 C7/M1,701；bounces C2/M12 |
| Sponge | 100 / 10 / 1 | 315,900 / 2,430 / 194 | 静止被动 |
| Leech | 100 / 10 / 1 | 315,900 / 2,430 / 194 | lifesteal C7/M1,701，每秒一次的规则见 wiki |

Starfish 英文 wiki 的 armor 行为 C0.8/U2.4/R7.2/E21.6/L64.8/M194.4，client 导出显示 C1/U2/R7/E22/L65/M194。后者可能是 tooltip 取整。本片没有隔离单击且消除其他增伤/护甲影响的实验，因此**保留这个差异，不能仅凭 wiki 小数覆盖原 client 导出，也不能声称已测出内部浮点护甲**。读取 wiki 时还应避免采用错位的合并表格单元格，例如 Leech/Shell 的 Super 表格存在空格错位；应与顶部属性和 client tooltip 交叉核对。

## 3. 各 mob 的移动与攻击

### 3.1 Bubble：缓慢漂移、高护甲、死亡推力

原生 state 为 0，Common–Mythic 的中心位移中位数约 **0.49–0.55 单位/tick**，通常上分位接近 0.56。偶见更大的速度来自碰撞或其他推力，不应据此赋予主动追击。当前英文 wiki 明确为始终被动、随机慢漂，Light Bulb/Honey/Uranium 不会把它变成主动追踪 mob。

攻击来自 body contact，生命很低、护甲相对很高，poison/lightning 免疫。死亡时对附近 flower/mob 施加向外推力；Super 被打会快速生成较低稀有度 Bubble 是 wiki 规则，本片没有验证。片内半径随机性意味着死亡推力/碰撞计算不能统一按半径 30。

**仍未测定：** 漂移速度的精确控制函数、死亡推力大小与衰减、作用半径、Super 生成频率。

### 3.2 Shell：受击激活、衰减式脉冲冲刺、Pearl、残血回盾

state0 的未受扰个体基本不位移。wiki 为 neutral：受伤或 Light Bulb/Uranium 激怒后，周期向目标冲刺。片内同一 Mythic Shell `0x56256e`（5645678）在受击前位于 `(31908.926,47182.547)`；`tick528454` 的 shield 已由 255 降为 239，`tick528455` state 变成 1。

其第一段明显冲刺如下，逐 tick 合并 `.65`–`.69` 的同世界更新：

| tick | 相邻一个 tick 的中心位移 |
| --- | --- |
| 528461 | 162.612 |
| 528462 | 111.720 |
| 528463 | 75.138 |
| 528464 | 54.892 |
| 528465 | 38.572 |
| 528466 | 26.984 |
| 528467 | 19.080 |
| 后续 | 13.965、10.187、6.935、4.778…，最终停住 |

这支持“**施加较大瞬时速度，然后速度迅速衰减**”，早段约为每 tick 乘 0.70–0.73。不能写成数秒匀速的 dash。第二次 onset 约为 `528516`，与第一次相隔约 55 ticks / 2.23s；第二次第一 tick 缺失，初次冲刺也受到附近碰撞，因此这只是一个周期对的估计，不能据此声称精确 cooldown=2.23s 或唯一初速=162.612。第二次冲刺中本体在tick528523降至health0，之后仍有惯性位移；配套原始曲线保留了这些帧，但它们不能用于拟合存活AI的持续驱动。

**护盾恢复：** Mythic Shell `5996970 / 0x5b81aa` 的 `tick526145..526165` 中，本体 health byte 始终为 **82/255**，shield byte **2→5→7→10→13**（`seq34668/34697/34741/34798/34801`）。本体没有满血也能回盾，可排除“先回满生命才允许回盾”的实现。局部约为每 tick 增长 0.5 normalized shield-byte，即约 0.2% maxShield/tick；按片内时钟约 5%/s。这个速率受到 tick 时钟和量化影响，尚不是官方精确常量。`tick526141` 左右 state1→0，紧接着盾开始增长，但无法从一个窗口区分“脱战恢复”与“离上次伤害超过某冷却”。

**Pearl：** 在约 432.6s，原生 projectile `4986536 / 0x4c16a8` 的 full mask 为 `0x4ea`、**projType=8**、owner=5996970、attached=0、radius=55；owner 是 Mythic Shell，radius=200。`seq55524 / tick530010` 在 `(45457.3945,48614.2930)`，`seq55939 / tick530085` 在 `(45457.42,48614.36)`，约 3.067s 只移动约 0.08 单位。故这一颗是**放下后基本静止的 Pearl**，不能套用持续飞向玩家的通用导弹。后续有碰撞推移；到 `seq56320 / tick530150 / 438.626s` 仍存在，观察存活下限 **5.970s**，没看到消失，不能设置为“6 秒后必消失”。Pearl radius / owner radius=0.275；按同样 rarity 尺寸倍率反推 Common radius=11 是推断，尚无 Common Pearl 直接样本。

wiki 的 Super Shell 会发射 Pearl 并统一收回，本片无 Super，不能用这颗 Mythic Pearl 推定 Super 的弹速、回收时钟或全局数量上限。只看到一颗独立 Pearl，也无法测准普通 Shell 的放置间隔。wiki 写 Shell 追击致其激怒的玩家/友方单位直到该目标死亡；片内偶见回 state0 不能证明规则错误，因为无完整 target 身份追踪。

### 3.3 Starfish：空闲停住、追击、低血量逃跑回血

同状态、存活、≤10 ticks 的严格速度区间中，state0 完全不位移的计数为：C43/43、U154/154、R138/150、E381/413、L579/687、M61/106。高稀有度的非零残差常伴随推挤/残余速度，因此准确结论是**空闲时无持续自主游走**，不是所有空闲帧都必须钉死坐标。

state1 通常直接接近目标；自由追击段约 **12–13.5 单位/tick**，该录像局部约 295–332 单位/s；贴近目标或受到碰撞/减速后速度更低。state3 与低血量向外移动、快速回血相吻合；不能把 state3 当普通死亡标记。

Mythic `0x538738`：`seq11996 / tick521955` health148 state1，`seq12023 / tick521960` health93 state3。之后受到持续伤害曾降到 15，脱离连续伤害后回到251（522040），满255时重新 state1（522045）。这与英文 wiki “**低于50%时防御逃跑、每秒恢复最大生命40%、恢复后继续攻击**”吻合。

较干净的 Legendary `0x53a292`：`tick523275` 满255 state1；`523280` 进入state3时已经是131（触发后的同 tick 回血可能使采样值重新高于127.5，不能因此把阈值改为51%）；之后每5 ticks为147、164、181、197、214、231、247，`523320`满255变回state1。约17 normalized HP-byte/5ticks，即约1.33% maxHP/tick。按该段延迟后的实时间换算略低于wiki40%/s，不能把网络变慢误认为治疗平衡值变化。

主玩家死亡后，Mythic `0x5220e7` 从 state3 转为 state2仍继续回血，满血后转state0：`tick526400` health146 state3 → `526405`157 state2 → `526445`247 state2 → `526450`255 state0。这说明**失去目标后的治疗不应被直接取消**。

Dandelion 使用后，若干 Starfish 出现 effects byte=6 且恢复斜率变小。例如 `0x538738 / tick522115..522240` 的恢复明显慢于此前无效果段。这个字段的单个值不能直接当作减疗层数。wiki 明确：足量 Dandelion 完全抑制治疗时 Starfish 不再进入防御逃跑；Super+ 对减疗效果更耐受。本片最高 Mythic，没有测出 Super 需要的命中次数。

### 3.4 Crab：绕圈、方向可反转、锁朝向的持续冲刺

空闲随机移动约 **2–3 单位/tick**。激活后正常追近/绕圈区间常见约12单位/tick；高速阶段约 **31–34 单位/tick**，与普通阶段形成两个明显速度层次。当前英文 wiki 为保持一定距离绕目标移动，可改变顺/逆时针，随后朝当前面对方向冲刺，再回到绕圈周期。

Legendary `0x69834d` 的 `tick523230..523260 / 160.169..161.415s` 连续30ticks，六个5tick区间速度为约32.50、34.29、34.35、33.65、33.83、33.63，**angle 始终44821**。Epic `0x4c011d` 另有连续30ticks保持angle39160的高速段。故冲刺期间应保留锁定朝向，不能持续每 tick 对准玩家，也不能套用Shell那种指数衰减的瞬时 impulse。

30ticks / 约1.25s是已观察高速窗口的下限，不是整个冲刺时长。角速度、环绕半径、换向分布、冲刺预备/冷却仍未从本片隔离测准。

### 3.5 Jellyfish：慢速接近并保持距离，接触和连锁均是 lightning

state0 是慢速弯曲漂移，常见0.5–3.8单位/tick；state1 的自由接近区间约 **5–5.3 单位/tick**，该录像局部约123–130单位/s。接近目标后的停顿/小幅调整与 wiki“像Hornet一样保持距离”吻合。只做无条件接触式直追会过度贴身。

原 client 属性明确区分：

- **body/contact：** `damage_lightning`，Common25、Mythic6075。
- **周期连锁攻击：** `lightning`，Common7、Mythic1701；`bounces` Common2、Mythic12。

wiki 说明连锁闪电瞬时命中，附近其他玩家/友方单位可以继续承接剩余bounces；触须会轻微脉动。接触伤害本身也属于lightning，所以Bone/Root的physical armor和Evasion无效，Rubber可以吸收。这里不能只把主动电击设为lightning、接触仍走physical分支。

片中有水母交战，但没有在隔离友方目标条件下成功分离每一次连锁的事件时钟；攻击间隔、锁敌距离、链跳距离和bounce计数是否包含首次命中仍须保留未决。Super+的无伤害禁用花瓣环形冲击波是wiki规则，本片没验证。

### 3.6 Leech：10身共血、极快接近、贴附后吸血

通过原生额外full布局补齐后，共识别 **30个head和300个body**；每头正好10身，没有“把长虫渲染成单个大圆”的依据。head与body同半径。body的owner引用head，末尾额外u32引用上一节body或head，能构成完整链。

布局不是按相似外观猜出的长度：`agent-wire-new-full-installer-f1968.wat` 的bit23分支调用f1429；`new.wat.gz`的f1429把组件指针存入`entity+104`；`agent-wire-new-world-f1434.wat.gz`读取此组件时消费4字节little-endian值，再调用实体引用解析函数。结合实帧引用图，才把末尾字段解释为链节连接。head mask=`0x80556a`，body=`0x80546a`；夹具含完整边界样本。

**共享生命证据：** 同一full快照同时包含head/body的1,990对比较中，normalized health **1,990对完全相等、0对不同**。当前英文wiki进一步明确整条Leech只有一份health pool、任意节受减速时影响head，body与flower碰撞的击退较弱。因此对任一body伤害应结算到同一头的权威生命；不能给10个身体各自一份可杀的生命。

未激活游走的常见自由速度约 **9–11 单位/tick**；state1自由追击的高平台约 **25–26 单位/tick**（局部约615–640单位/s），贴附或受碰撞时会明显变小。按所有激活帧直接取中位数会混入贴附状态，低估追击速度。

wiki为：接近后贴附flower或友方单位，**每秒一次lifesteal**，不是每tick按body damage某比例持续扣血。原client导出lifesteal为C7/U21/R63/E189/L567/M1701，等于单独的catalog属性。贴附时机、距离阈值、离体条件以及吸血第一跳是立即还是满1秒，片内未在完全隔离条件下测准；不应随意编成 `contactDamage × 0.25 × dt`。

### 3.7 Sponge 与 Oracle

Sponge 始终被动且没有主动移动，片内的小位移不能证明它在巡逻：碰撞、初始静止前残余、坐标量化都会留下残差。wiki说明Light Bulb/Honey/Uranium也不使其激活。它仍有body contact damage和armor，且同稀有度radius/color可不同。

Oracle为Common、radius70，片内空闲曲线漂移约0.6–3.8单位/tick，并实际进入原生Oracle菜单。wiki把它归为特殊实体：不可伤害、不可被推、不会伤害任何单位、普通mob状态效果无效，偶尔快速直线迁往出生区另一个点。不能因为它使用mob描述符就给它普通collision damage或被击飞逻辑。本片没有隔离高速迁移的计时参数。

## 4. 警戒距离：能确定的缩放和不能确定的基础范围

原client当前导出Poo的Ultra `MobAggroRange=0.86651611328125` 是**减少比例**，故剩余倍率为 **0.13348388671875**，等于 `0.75^(rarity+1)`（rarity从0计）。这是86.6516%减少，不是把警戒半径乘0.8665。

实际主玩家有两次生命：`0x559ce6`（约29.37–290.14s）和`0x460ba3`（约291.67–444.86s）。Poo均为**Ultra**，不是Mythic。第二次生命的Poo `0x651c9f` 首次观察存活为`seq42538 / tick527610 / 336.220s`，首次health0为`seq46776 / tick528395 / 367.462s`；此段画面显示正在使用旅行套装，附近没有另一个已识别主玩家flower。

这段里，健康Legendary Starfish的state0→1切换中心距为：

| handle | state0样本：tick / 中心距 | state1样本：tick / 中心距 |
| --- | --- | --- |
| 0x5807db | 527845 / 276.355 | 527850 / 307.946 |
| 0x6a90f4 | 527975 / 326.734 | 527980 / 295.014 |
| 0x4d1bcf | 528135 / 316.925 | 528140 / 245.930 |

数据支持Poo活着时能靠得很近才触发，但第一例激活时距离已经变远，正说明5tick采样、AI状态时机、移动或其他激怒事件会破坏“两个样本夹住一个固定半径”的简单估计。这里是**中心距**，含mob radius96与flower本体大小；还不知Poo缩放作用在纯基础范围、包含半径后的距离，还是另一个判定函数上。

更直观的时序是Poo `0x5e0c20`在`tick521890 / 105.877s`首次health0，同一快照里Epic Starfish `0x72073f`仍满血但state0→1；另一个Poo `0x58962b`在`tick527365 / 326.463s`首次health0，接着多只仍满血Starfish激活。wiki亦明确Poo只在活着时有效、不可叠加，被毁后周围本应可警戒的mob会立刻激活。

因此可修复“Poo死后仍减警戒”“把减幅当剩余倍率”“多Poo乘算”等错误，但**不能据这些帧设定所有Ocean mob基础警戒距离=300**。还没有测出独立于rarity/体积/目标类型的绝对范围，也未确定不同mob是否共用常量。需要同种同rarity、固定花瓣和单一花朵，分别活Poo/无Poo慢速往返接近，确认未发生伤害或Light Bulb等挑衅后才能可靠拟合。

## 5. 主玩家 petal 的实际归属、套装与机制

只在画面上看到某个petal不足以认定它属于录制者。这里用petal owner字段匹配flower handle；别人的Rose、Magnet、Yin Yang、Coin、Clay、Bone等不能混进主玩家配装。

主玩家常规full petal实体包含Bubble、Triangle、Dandelion、Faster、Powder、Poo、Cog、Root。Disc(type72)和Antennae(type17)由flower的equipment field22和画面直接确认；它们贴在flower身上，没有普通轨道花瓣的生命/伤害full形态，常规full实体清单缺项不代表没装备。

field22包含**两套共20个描述符**，不能把20个都当同时生效。约110.7s画面当前战斗套装是**9个Ultra Triangle + 1个Mythic Faster**；后期当前战斗套装改为**8个Ultra Triangle + Mythic Dandelion + Mythic Faster**。另一套旅行装为4个Mythic Bubble、Ultra Cog、Mythic Disc、Ultra Antennae、Mythic Root、Ultra Poo、Mythic Powder。344.7s和364.7s画面能直接对上这套旅行装，Root上还可见叠层数字10。当前套装必须结合花朵状态/UI，不能仅看备用栏的描述符。

### 5.1 Bubble：轨道反向推动、可抵消、重装与激活延迟分开

wiki明确定义为进入防御时，使flower朝**Bubble相对flower位置的反方向**获得推力。因此相邻Bubbles方向接近而叠加，正对的Bubbles可能抵消；不能简单永远朝鼠标/玩家移动方向加同一标量速度。Moon Rock是其轨道中心时也接受同样推力。

原client导出的reload/activation分别为：C2.0s+0.7s、U1.75+0.6、R1.5+0.5、E1.25+0.4、L1.0+0.3、M0.75+0.2、Ultra0.5+0.1、Super0.25+0.1，Eternal/Unique0+0.1。片内旅行用Mythic，不能忽略**0.2s activation**或把它直接合并成不可中断的0.95s重装。花瓣/花朵的相对位置动态和Reload talent会进一步影响实测触发节奏。

录像明确有连续Bubble旅行和冲量后的惯性，但当前数据没有隔离四Bubble、Powder、移动输入和阻力的每一贡献；不在本报告凭速度峰值重新指定Bubble推力常量。

### 5.2 Triangle：按同稀有度已装备槽位计数，复制不加成

原client `DamagePlusPerPetal`与wiki一致。Ultra基础3645，每个**其他已装备Ultra Triangle槽位**额外2916；N个时每个为 `3645 + 2916×(N−1)`。因此9个为**26973/个**，8个为**24057/个**，均尚未算其他增伤。不能按9个为全部Triangle总共只有26973，也不能漏掉−1而让单个Triangle自加成。

Duplicator产生的额外实体不增加这个N；装备数量也不应因某个Triangle正在重装而从加成计数里删去。Eternal/Unique Triangle是例外：加成引用Super Triangle数量，而不是同rarity数量。不能仅用一个按同稀有度通用循环覆盖所有rarity。

### 5.3 Dandelion：30秒减疗、多份命中、延长攻击距离

主玩家用Mythic Dandelion，每槽**2份**；Ultra+为3份，Duplicator可增加实体数。单次命中减少healing20%，持续30s，可叠加；攻击姿态比普通petal伸得更远，不能只作为相同半径的基础伤害圆。

片内Starfish的减疗与恢复时长差异提供功能佐证，但没有测出准确命中层数。wiki正文写“需要6次才能完全阻止”，而20%线性加法数学上5层已到100%；Super+又明确抵抗减疗。因此应保留客户端/独立命中实验确认这一边界，**不把未经计数的effects byte=6解释成6层，也不在所有rarity下断言固定5或6次**。实现至少应分别管理每次debuff的30s过期，不能每次命中把所有层一起刷新后永久维持同一强度。

### 5.4 Poo：只在存活且当前装备时有效，取最强不叠加

Ultra减少86.651611328125%的自然警戒范围；Mythic则减少82.2021484375%。各rarity的减少比例来自原client，默认reload为2.5s。当前套装切走、Poo受损归零或还在重装时均不能继续把旧被动缓存到flower。低警戒不等于敌人不能因受伤而被激怒，也不应强迫所有已交战mob立即丢目标。

上述存活区间以health从正数到0为界，只代表观测界限；同handle在死亡后仍收到位置更新是残留表现，不能用“仍有entity位置”推断petal功能仍生效。

### 5.5 Faster 与 Cog：加算角速度和间歇轨道

Mythic Faster `RotationSpeed=1.5 rad/s`；Common起0.5，每rarity加0.2，多个Faster与Petal Rotation talent是**加算**。Faster自身在轨道上有不规则小位移。只改整个轨道的乘法倍率会在组合talent时偏离。

Cog装备时使petal orbit周期短暂停住、再继续；wiki写每次移动1rad（约57.3°）。这不是持续把角速度乘0或每tick重新随机角。片内存在Cog但未在花朵静止、无其他旋转修饰的条件下隔离暂停时长，故没有从视频给出精确占空比。

### 5.6 Root：每2秒一层，physical命中移除一层

当前原client导出：interval=2s、limit=10，Mythic每层armor=607.5、reload5s；wiki与之相符。10层共6075armor。**当前规则没有“必须站着不动”条件**；录像旅行移动时仍有10层显示，也不能沿用旧版的静止增甲印象。多个Root不可叠加，每次收到physical damage去一层，减伤应先使用命中前的层数再扣层。

Jellyfish接触/链闪电不走这份physical armor；不能为了让Root看起来有用而给lightning也减去6075。片内没隔离到每一层增加的server时刻，因此精确2s以原client属性和wiki为准。

### 5.7 Powder：移动增益、强敌/受伤失效和距离未决

主玩家是Mythic Powder，`MovementSpeed=1.5`表示**+150%，总倍率2.5**，`MaxMobRarity=Epic`，reload4s；Ultra是+175%、总倍率2.75、容忍至Legendary。不可叠加。flower受伤或接近高于该上限的mob时，petal被毁，功能随即消失。

这能解释旅行中多次重建Powder实体，但本片移动输入、Bubble推力和高rarity敌人同时变化，不能仅凭一段加速反推额外速度。wiki没有给出“near”的精确距离，本报告也没有成功分离；当前重建中的具体接近距离必须继续标为本地近似，不能声称已经被录制校准。

### 5.8 Disc、Antennae：附着在flower的被动部件

Mythic Disc原client `CollisionDamageResistance=0.43213075399398804`，即降低约43.213%来自mob/flower的碰撞伤害，**不降低敌方petal/projectile碰撞伤害**。不可叠加。它显示为flower轮廓上的黑圈，不是普通旋转实体。

Ultra Antennae `ExtraVision=1.8571429252624512`，即+185.714%，总视野倍率约2.85714；多个不叠加，与Antennae talent取较强值，不相加。它安装在头顶、无普通petal的伤害/生命/reload，也会减少参与轨道分配的实体数量。旅行截图里更远的可见区域不是mob警戒距离变大，不能混用视野和aggression范围。

### 5.9 别的玩家/预览世界的 petals

`0x3620c5`拥有Bubble、Rose、Magnet、Yin Yang、Coin、Clay、Bone、Poo；`0x55a3f9`短暂出现Glass、Bubble、Corn、Magnet；`0x52a25e`也出现Rose/Clay/Bone/Coin等。预览flower还出现Lentil、Golden Leaf、Sawblade、Cactus、Nazar、Wax。它们可用于实体格式/半径检查，不能拿来解释主玩家的伤害、恢复和警戒变化。Clay的半径会随旅行增长，Rose会治疗等机制需要单独的owner、激活时刻与目标匹配；本片没有足以排除其他来源的独立机制测量。

## 6. 对重建实现的约束与未决参数

本报告提供给实现的已确认约束如下；实现代码和最终测试记录由主任务统一汇总，本文不声称仅凭文档写入已完成所有修复。

| 范围 | 应对照/修复的行为 | 证据强度 |
| --- | --- | --- |
| 几何 | Shell40、Starfish32、Crab35、Jellyfish50、Leech10、Oracle70的基础radius；Bubble/Sponge个体尺寸变化 | wire直接值，Leech Common10为比例推断 |
| Starfish | 空闲无主动游走；低血逃跑回血；满血回追；失去目标仍可回血；全减疗时不进入防御 | wire状态轨迹 + 当前wiki |
| Shell | 周期衰减脉冲；残血允许回盾；普通Pearl原生type8且落地静止；盾值独立于body HP | wire直接轨迹；精确时钟/力常量未定 |
| Crab | 环绕和换向；持续冲刺时锁定朝向 | 当前wiki + 连续30ticks朝向不变的wire |
| Jellyfish | 保持距离；contact也属于lightning；周期连锁与contact使用不同属性 | 当前wiki + 原client tooltip属性 |
| Leech | 每头10身、共血、身体状态影响head、catalog lifesteal每秒结算 | 拓扑/1,990对HP + 当前wiki + 原client属性 |
| Poo | Ultra余留倍率0.1334838867、只在活且当前装备时有效、不可叠加 | 原client精确属性 + 录像死亡/激活时序 + wiki |
| Root | 移动不阻止叠甲、2s一层最多10层、physical伤害扣一层 | 原client属性 + 当前wiki + 旅行中10层画面 |
| 装备 | 区分两套field22，补充Disc/Antennae；Triangle计数为装备槽位而非复制实体 | wire装备 + 视频 + 原client属性/wiki |

以下尚不能声称测得精确值：各mob基础警戒/脱战距离、目标选择优先级、Pearl放置间隔和自然寿命、Shell盾回复的触发冷却、Crab完整dash周期/环绕半径、水母放电周期/链跳范围、Leech贴附几何与第一跳时刻、Powder近敌判定距离、Bubble冲量和阻力。保留这些未知比把量化误差、网络拥塞和混合配装拟合成任意常数更有利于继续校准。

## 7. 本地来源

权威顺序使用：

1. `reference/367f7f58/exports/mobs.jsonl`、`petals.jsonl`（原client导出）；`reference/367f7f58/evidence/client-update/agent-wire-new-full-installer-f1968.wat`、`agent-wire-new-world-f1434.wat.gz`及`new.wat.gz`（原生组件读写）。
2. `data/local/recording/Ocean-2/events.ndjson`与`metadata.json`、`canvas/*.webm`；关键来源在配套JSON逐行保留。
3. `reference/wiki/en/mobs/{Bubble_(Mob),Shell_(Mob),Starfish_(Mob),Crab,Jellyfish,Sponge_(Mob),Leech,Oracle}.md`；`reference/wiki/en/petals/{Bubble,Poo,Dandelion,Faster,Mysterious_Powder,Cogwheel,Root,Disc,Antennae}.md`；`reference/wiki/en/mechanics/Triangle.md`。

只采用这些wiki页面当前规则/Function/Behavior段，没有采用历史记录里的旧版平衡值，也没有采用标为非本体的页面。数据底稿中的`catalog.simulation`是本地实现配置，不参与证明原版AI或半径。

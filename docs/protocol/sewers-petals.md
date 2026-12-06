# Sewers：主角花瓣、欠伤、回血与原生反馈校准

本报告对应 `data/local/recording/Sewers` 和当前冻结的原版 client。
所有玩法结论按原版提取物、英文 wiki、中文 wiki 的优先级核对；没有使用标为过时或非 florr.io 本体的内容。

- client build：`367f7f58cf1d58cdab9c5375804f83d84adb471f`。
- `reference/2026-12-04/client.wasm` SHA-256：`0eac9565f03db5cb53bd4efb5eeef9625d5ce96ea39e13d19e122f1ab4d31d10`。
- `events.ndjson` SHA-256：`b31b50f411d719e37f89feaef3bf794ed17fb78b0f9e397352fa9499661a5f0b`。
- 花瓣数值：`reference/2026-12-04/exports/petals.jsonl`；文件行号等于 petal id。导出按 rarity 差分压缩：缺省 tooltip/numCopies/reloadTime 需要继承上一 rarity 的完整值，不能当作零。
- 英文 wiki：`reference/wiki/en/petals/` 和 `reference/wiki/en/talents/Talents_-_Second_Chance.md`，本地快照于 2026-12-01 抓取。
- 可复核数字、物理实体半径和 Bubble 冲量：`evidence/sewers-petal-counters.json`、`evidence/sewers-petal-radii.json`、`evidence/sewers-bubble-impulse.json`。
- 复现程序：`tools/recording/audit/sewers_petal.py`。它只解读已确认布局和指定句柄，不声称是完整世界重放器。

## 覆盖范围与装备证据

不能把画面中所有花瓣都当作主角装备。原生 view-follow、flower owner、装备 field22 的前十个位置，以及 slot field6 到物理实体的链接共同确定主角的装备。主角历次生命的 flower handle 为：

`51941168, 42059073, 49358402, 41587497, 47362475, 43103309, 50300113, 48404891, 46634142`。

录像确认 **23 种花瓣、24 个种类与 rarity 组合**。Sponge 使用过 Mythic 和 Ultra，其余各一种 rarity。下表直接写全 rarity 名称。

装备 field22 是增量数组，一条记录可能只更改一个槽位。下表列出用于查证的更新，不能把每行未出现的槽位理解为卸下。

| sequence / tick | relativeMs | active 槽位更新或完整组合 |
| --- | ---: | --- |
| 12740 / 3680703 | 174567 | 1–3 Mythic Lentil；4 Ultra Dust；5 Ultra Sand；6、9 Ultra Light；7 Mythic Bur；8 Legendary Nazar；10 Ultra Leaf |
| 12818 / 3680724 | 175236 | 1、3、7、9 Mythic Bubble；2 Ultra Cog；4 Mythic Disc；5 Ultra Antennae；6 Mythic Root；8 Ultra Poo；10 Mythic Powder |
| 12931 / 3680740 | 175858 | 1 Ultra Poo；2–5、7–10 Ultra Triangle；6 沿用此前值 |
| 13001 / 3680756 | 176239 | 1 Mythic Disc；2–5 Mythic Battery；6–7 Mythic Totem；8–9 Mythic Basil；10 Ultra Sponge |
| 13344 / 3680838 | 178391 | 完整切回 Triangle 组合：槽1 Ultra Poo；槽6 Mythic Root；其余八槽 Ultra Triangle |
| 14878 / 3681156 | 188332 | 2 Mythic Basil；3 Legendary Rubber；4 Ultra Talisman；5 Ultra Sponge；9 Ultra Bulb；10 Mythic Basil |
| 30101 / 3684379 | 285573 | 槽5改为 Mythic Sponge |
| 30229 / 3684407 | 286191 | 槽5改回 Ultra Sponge |
| 39536 / 3686390 | 344915 | 槽8改为 Mythic Battery |
| 110583 / 3700810 | 834880 | 完整坦克组合：Disc / Basil / Rubber / Talisman / Sponge / Totem / Totem / Basil / Bulb / Basil，rarity 同上 |
| 224910 / 3725083 | 1609745 | 槽2暂改 Ultra Antennae；随后 sequence225105 / tick3725132 改回 Mythic Basil |
| 225287 / 3725141 | 1612356 | flower48404891 的槽3改为 Mythic Basil；sequence226771 的完整字段再次确认该配置 |
| 281446 / 3737375 | 1979115 | 另一生命 flower49358402 的槽3改为 Mythic Basil；sequence281603 / tick3737399 恢复 Legendary Rubber |
| 394268 / 3763104 | 2807669 | 1–9 Ultra Triangle；10 Mythic Faster |

上表 tick 应以帧本身的 connection/epoch 联合解释；不同观察 socket 的邻近 tick 不保证完全同步。视频中能直接辨认实验、旅行、坦克和 Triangle 组合；表中的 id、rarity 和装备关系使用 websocket 字段确认，避免仅凭图标颜色归类。

已出现在 reserve 槽11–20、但本次 active 证据未确认使用的花瓣包括 Mythic/Ultra Yucca、Ultra Magnet、Ultra Ant Egg、Ultra Shovel、Mythic Magic Leaf、Legendary Magic Bubble、Mythic Bandage。它们不能因为出现在下排就被计为使用过。

## 所有 active 花瓣的机制和参数

数值为满血单个物理花瓣、未计 talent/Basil/armor 时的基础值。多颗花瓣分别有碰撞和生命；接触伤害还要乘剩余花瓣 HP 比例。`—` 表示没有该项，不是数值为零。reload 和 activation 单位为秒。

| 花瓣（id）/录像 rarity | 原版导出核心参数 | 工作机理与核对结论 |
| --- | --- | --- |
| Light (2), Ultra | 每颗 HP729、damage1895.400024；5颗；reload0.8 | 各颗沿轨道展开，独立受伤与补充；可受 Duplicator 和 attraction 影响。不能把5颗的总伤害再赋给每颗。 |
| Faster (12), Mythic | HP1215、damage2916；rotation +1.5 rad/s；reload2.5 | 与 Faster、Rotation talent 加算；自身在轨道附近小幅不规则运动。随机偏移幅度/频率尚未隔离。 |
| Bubble (13), Mythic | reload0.75、activation0.2；无 HP/damage | 防御时弹破，给花朵与 Moon 施加相反于该 Bubble 方位的推进；相邻 Bubble 叠加、对侧可抵消。九个干净窗口拟合每泡速度冲量1400单位/秒，按0.992/毫秒衰减，并在pop当tick积分。详见下节。 |
| Antennae (17), Ultra | extraVision +1.857142925 | 穿戴到花朵头部，不参与轨道；不叠加；与 Antennae talent 取较强值。死亡外观应保留，见生命周期校准。 |
| Leaf (22), Ultra | HP8748、damage11664、heal420.888336 HP/s；reload1.8 | 活着时持续给自身回血，按 dt 积分；Basil/Medic 加成。 |
| Sand (26), Ultra | 每颗 HP911.25、damage3645；4颗；reload1.5 | 同一槽位形成紧簇，不发射为投射物；各颗有独立生命和接触。 |
| Sponge (40), Mythic / Ultra | period18 /21；flowerHealth ×0.5；reload2.5；无自身 HP | 完整延期符合条件的命中，逐命中独立摊还；不会用宠物 HP 承伤。详见下节。 |
| Powder (47), Mythic | HP2430；movementSpeed +1.5；最大容忍 mob rarity Epic；reload4 | 活着时移动×2.5；不叠加；花朵实际受伤或附近出现更高 rarity mob 时破碎。检测半径600仍是本地参数，录像尚未孤立边界。 |
| Basil (49), Mythic | healBonus +0.449999988；reload2.5；无 HP/damage | 每颗给自己的各类花瓣回血+45%，与 Basil/Medic 加算；装填、被 Shovel 移除时失效。三颗为基础倍率1+1.35，未含 Medic。 |
| Poo (52), Ultra | HP3645、damage3645；aggroReduction0.866516113；reload2.5 | 活着时普通警戒距离保留13.3483887%；不叠加；破碎后失去减警戒。不会主动 taunt；不能消除 Bulb 的强制引怪。 |
| Bulb (55), Ultra | HP7290、damage3645；effect radius2100；reload1、activation0.5 | 生效半径中心在花瓣位置；把可引怪 mob 引向花朵，不把球形黄色辉光当作距离边界；不叠加。Passive/non-sentient/stationary 的例外见 wiki 与 mob 状态机。旧实现误用固定300，现改为导出2100并等待activation。 |
| Rubber (62), Legendary | HP2430、damage81；receivedKnockback +1.5；reload2.5 | 增加花朵受到的碰撞反冲，叠加且破碎后保留；玩家互撞和 Undead 时不适用。活实体按 HP 吸收 lightning，溢出才伤花朵；可接收 Sponge 分期 lightning。 |
| Bur (64), Mythic | HP1215、damage1215；armorDebuff −364.5、duration3；reload2 | 命中后降低目标护甲，允许负护甲提高后续命中伤害；不同命中保留自身到期时间，只生效最强值，不相加。 |
| Root (65), Mythic | 每层armor607.5；interval2；limit10；reload5 | 每2秒增加一层，最多10层；每次物理命中扣一层；满层6075 armor。slot counter显示层数。 |
| Talisman (68), Ultra | HP7290、damage7290；flowerEvasion0.2099999785；reload2.5 | 每件独立失败概率相乘；破碎装填时花朵闪避仍在。只对可闪避物理命中，Poison/Lightning/Sponge不走闪避。petal id68与talent id68属不同空间，不能把Second Chance图标误认作Talisman。 |
| Battery (69), Mythic | lightning2916、bounces7、charges3；reload2.5；无 HP/damage | 花朵承受 mob/flower 的 body contact 时发一条连锁并消耗一充能，槽健康3/3→2/3→1/3，耗尽后整体回充；无有效目标不耗充能。首击按花朵中心到目标边缘600、后续边缘间距300校准，第一段视觉从花朵中心发出。Sponge吸收初始物理命中仍会触发；投射物、Poison、Lightning、Sponge还款不触发。 |
| Disc (72), Mythic | collisionResistance0.432130754 | 仅减少 mob/flower body contact，实际保留56.7869246%；不减少投射物、花瓣或非碰撞伤害；不可叠加。 |
| Nazar (92), Legendary | reload14.406；当前导出charges3；每次保留2%依据当前wiki | 每个实际 damage instance 消耗一充能，三次后整件进入装填；Poison/Sponge每tick也耗充能。属性重算不能自动回满。Desert复核确认原版导出本rarity明确包含charges3，与wiki三次规则一致。 |
| Cog (98), Ultra | HP9477、damage13851；reload2.5 | 将全套轨道改为离散1 rad步进；不能让每颗 Cog 独立推进整套轨道多次。步进间隔由累计轨道角速度驱动，暂停细节仍需独立隔离。 |
| Totem (105), Mythic | heal243 HP/s/stack；duration10；reload2.5；无 HP/damage | 获得最后一击时每颗活 Totem 叠一层；每层独立持续10秒，无上限；无击杀时不回血；摧毁清空所有层。详见下节。 |
| Triangle (106), Ultra | HP7290；damage=3645+2916×(同 rarity Triangle数−1)；reload2 | 九件时每件基础26973，再乘自身剩余HP比例/talent，减目标armor。混rarity不能互相增加计数；Faster槽不算Triangle。 |
| Dust (111), Ultra | 每颗HP1215、damage3159；3颗；reload0.8 | 中立/防御聚簇，攻击展开为弧；支持Duplicator。首个生命窗口只有3颗，两个下一tick已dead，无法隔离其弧宽和完整弹簧轨迹；弧形几何只能标本地选择，不能称由该窗口测得。 |
| Lentil (113), Mythic | HP2916、damage3159；attractionRange +48；reload2 | 与多颗Lentil加算，作用于整套可吸附花瓣，包括自己；三件+144。它提供距离而非倍率；不可把48再乘8。投射物、穿戴、固定布局以及Poo等不吸附。 |

## Bubble：同 tick 速度冲量与持续衰减

对主角 flower51941168 的九次四泡同步触发，保留每次pop前两个端点与之后十个连续端点，用原生服务器毫秒时钟拟合：

`P(t) = P0 + U × t + V × 0.125 × (1 − 0.992^(1000t))`。

其中t为从pop前一tick端点起的秒数；U是该短窗口的常量输入漂移速度，V是本tick积分前的反冲速度（单位/秒）。再用pop之前一段位移扣除旧冲量的残留，可隔离此次四泡新增速度。方向使用pop前一tick `normalize(flowerPosition − bubblePosition)`，四个方向按向量相加。不能使用已经推进后的花朵位置来重新指向Bubble。

- pop tick：`3679619, 3679639, 3679660, 3679680, 3679700, 3679720, 3679739, 3679759, 3679779`。
- 每泡拟合速度：1399.14–1402.86单位/秒；当前采用1400。首个窗口有轻微输入转向，其余方向cos至少0.999993。
- 速度冲量模型的位置RMSE为0.0197–0.0937单位。允许任意一次位置跳跃、随后匀速的替代模型RMSE为10.23–17.36，无法解释连续减速。
- 独立扫描第三个窗口的衰减率，最小值约0.99198/毫秒，0.992时位置RMSE为0.02293；支持0.992的精度，不能声称从client中恢复到了官方服务端浮点常量。

首跳可直接复核：`tick3679618 →3679619` 的dt为26.128毫秒，四个反向单位向量和为`[-1.1468533105, −2.3137735650]`。乘1400得到新增速度`[-1605.594635, −3239.282991]`；积分系数`0.125×(1−0.992^26.128)=0.02366324738秒`，所以当tick新增位移为`[-37.993583, −76.651955]`，并把速度衰减到`[-1301.645970, −2626.067353]`供下tick继续使用。叠上普通输入与旧残留，预测位移`[-41.948491, −96.610270]`；原始位移`[-41.968750, −96.667969]`，误差0.0612单位。

因此原来的“立刻移动460距离”要改为速度累加，并在触发当tick积分。只把冲量留给下一tick也会错过已观察到的首跳。证据JSON保存了每个Bubble的句柄、前后sequence/offset、花朵连续端点、拟合和首跳拆项。此结论直接测量的是Mythic Bubble；其他rarity及Magic Bubble的沿用须标为外推。

## Sponge：完整欠伤、释放和数字

原版导出与英文 `Sponge.md` 给出的机制是完整延期，不是只吸收30%、也不是替花朵消耗一个可破碎的 Sponge HP 池。对每次符合条件的伤害 `D`，保留 `{remaining=D, perSecond=D/period}`；每 tick 支付 `min(remaining, perSecond×dt)`。不同命中各有支付窗口，新命中不能重启旧欠伤的计时。

Poison、Salt reflected、Relic shared，以及自己的 repayment/destruction 不会重新进入 Sponge。Lightning 保留其伤害种类，分期仍可被 Rubber HP 接收。花朵最大 HP 使用导出 `flower_health_perc_neg=0.5`；切入/切出时当前 HP 的原版精确换算未被本次录像独立确定，当前实现保留既有增长比例/下降钳制规则，并明确保留此限制。

移除、unequip、Shovel、禁用会一次性释放剩余欠伤并清空内部状态。Shovel 的 burrow 通用保护不能吞掉这笔由销毁产生的欠伤；Second Chance 的临时全伤害免疫则可以吞掉它。后者也是英文 Second Chance 页明确给出的 Sponge 换出用法。

**线性与指数的区分证据**：画面中另一名玩家的 slot51944010 通过 field6 关联物理 Sponge43950618（Ultra、owner50530603）。这位玩家不是主角，不能把其欠伤归给主角，但可用来观察同一种机制。

- `.38 / epoch1 / tick3747530 / sequence331270`：field1=170，显示169。
- `tick3747840 / sequence332569`：field1=95，显示94。
- `tick3748150 / sequence333990`：field1=28，显示27。
- 使用原生 singleton32776 field85 毫秒时钟，125个读数跨度17.022145秒。
- 单条直线拟合 RMS 0.7855；指数拟合 RMS 9.7011。原始数字量化和旧命中到期会造成斜率变化，录像支持分段线性偿付，明显不支持直接对剩余总额作同一指数衰减。
- 该窗口看不到原始每笔命中，不能单凭上述拟合反推完整21秒初始窗口；21来自当前 client导出与wiki。

原生数字属于 **loadout slot实体**，不是物理petal实体。slot field1是varuint：0隐藏，正数n显示n−1；slot field6链接当前物理实体。服务端向既有 `petal_slot_counter_delta` 提供剩余欠伤整数，原版 renderer 负责显示。小数的原版取整策略未测定，当前采用四舍五入，不能把这个选择当成已恢复的官方规则。

## Totem：最后一击、独立计时与识别陷阱

杀死 mob 时，以最后有效 damage event 的当前存活owner确定受益花朵，不以最多伤害/掉落归属代替。每颗活 Totem 保存每层的绝对到期时间；回血为 `243 × sum(各层本tick实际存活秒数) × (Medic + Basil加成)`。到期跨过tick中间时只积分剩余的部分。摧毁清空层；没有层时完全不被动回血。超过最大HP的治疗可经Amulet转Shield。

projectile、petal、地图物件、Leech独立段、己方召唤物和 Mummy Beetle 不应提供普通Totem层。当前测试覆盖最后一击、空层不回血、叠层、各层10秒单独到期与摧毁失层。

必须按 **当前field6链接** 识别slot内容：slot7199320 在 `tick3679519` 链接 Root5529695（type65M），之后0→1→2每2秒增长是Root armor，不是Totem。它后来在 `tick3680890 / sequence13601` 链接 Totem49481956（type105M），此时才可把相同slot的数字解释为击杀层数：

| sequence / tick | field1 | 原版显示 | 已核对物理类型 |
| --- | ---: | ---: | --- |
| 13601 / 3680890 | 1 | 0 | Totem105M |
| 13652 / 3680895 | 2 | 1 | 同一链接 |
| 13705 / 3680905 | 3 | 2 | 同一链接 |
| 13751 / 3680920 | 5 | 4 | 同一链接 |
| 13857 / 3680935 | 14 | 13 | 同一链接 |

这些原生counter直接确认数字协议和叠层表现；每层最后一击和十秒到期使用英文wiki规则。由于观察中可能连续击杀，不能把任意数字下降直接当作一个孤立层的精确到期测量。

## Battery、闪避字样和 Second Chance

Battery 的三充能、每条最多7个目标和2916 lightning使用导出值；Sewers-Battery槽原始字节确认每次成功触发只消耗一发，不是三发同时。触发点位于物理 body damage已经通过evasion/Disc、尚未进入Sponge之前。因此闪避的碰撞不触发，进入Sponge的原始身体命中会触发；后续分期不触发。

原生cmd75只给source/target两组f32坐标，原client绘制闪电。`sequence13791 / .38 / tick3680930` 的第一段source为 `[24060.984375,34234.76171875]`，与同tick flower51941168中心精确相同；最近Battery实体49064306距该点20.57。已修第一段视觉起点为花朵；后续段沿上一被击目标连接。Sewers-Battery进一步将首击中心到边缘校准为600，后续边缘间距300，按边缘距离选最近者；详见[正反例与证据限制](../recording/sewers-battery.md)。后续[电击移动核验](../recording/sewers-battery-motion.md)用58例连续存活样本否定了固定0.4秒AI冻结；已取消该本地默认及强制清空惯性，瞬时内部控制量仍未唯一恢复。

Talisman的叠加公式为 `1−∏(1−evasion_i)`。例如Mythic18%与Ultra21%组合约35.22%，不直接相加。伤害事件应保持victim作为目标：

- 原版cmd99：u32 victimHandle、u8 kind、f32 amount。
- kind4是原生 `UI/Damage/Miss`；Sewers已解码样本全部落在Fly，amount0。
- kind5是原生 `UI/Damage/Evade`；样本落在花朵，amount0。
- 不得因为amount为0丢弃，也不得将kind限制在旧的0–3区间。无需新增DOM/canvas文字层。

Second Chance 是独立于普通shield的临时免伤状态。原版`exports/talents.jsonl`第54行是talent id68 `second_chance1`（Legendary，tooltip0.3/60），第70行是id84 `second_chance2`（Mythic，1.5/30）。Legendary防止致死并留1HP、免疫0.3秒、cooldown60秒；Mythic免疫1.5秒、cooldown30秒。spawn保护不应消耗该cooldown（Hel例外）。本次已验证两档免伤时长、期间重复命中、到期但cooldown未结束仍可死亡，以及Sponge的分期触发后在免疫内换出清债。

原生黄色血条由flower field50 bit5控制：Wasm绘制函数读取该位，将正常绿色`RGB(117,221,52)`插值到`RGB(245,255,101)`。录像第一次HP1出现在tick3680877，黄色状态结束tick3680924，服务器时钟跨度1.500702秒；末次黄色标志在3691476出现、3691518结束，跨度1.536486秒，符合网络tick量化下Mythic1.5秒。field54活动图标记录value68，结束后用value84显示冷却；这些数值在此属于talent图标空间，不是petal68的Talisman。现已接入活动/冷却的权威剩余时间与原生进度量化，支持旁观、重连、死亡保留与到期移除，详见[原生反馈校准](sewers-native-feedback.md)。不能用field13代替该血条标志。

## 物理实体半径修正

以下是已确认原生full record的radius，不是Bulb effect radius，也不是图标的像素大小。统计包含可见其他玩家，按(epoch,physicalHandle)去重；跨shard句柄复用与候选扫描使它们不能当作精确出生数量。每组原始record、sequence、offset、hex见`evidence/sewers-petal-radii.json`。

| 种类 | 原半径→录像半径 | 已观察rarity与候选数 |
| --- | --- | --- |
| Sponge | 16→12 | Legendary3、Mythic15、Ultra60 |
| Bulb | 16→5 | Legendary1、Ultra429 |
| Rubber | 16→12 | Legendary460、Mythic1、Ultra1 |
| Bur | 16→9 | Mythic77、Ultra1、Super6 |
| Battery | 16→10 | Epic7、Legendary32、Mythic175、Ultra126、Super7 |
| Nazar | 16→10 | Epic2、Legendary17、Mythic1、Ultra4 |
| Totem | 16→13 | Legendary2、Mythic102、Ultra14、Super3 |
| Dust | 16→7 | Legendary3、Mythic6、Ultra366 |

同种花瓣在已观察rarity内均为同半径；没有发现需要按rarity切换的证据。生成器 `tools/catalog/generate.py::PETAL_RADIUS` 已据此修改，再生成`data/catalog/catalog.json`。把这些常半径继续用于未观察tier属于明确外推，不能写作全rarity已测。

## 实现和验证记录

本次花瓣修正位于`server/world/combat.cpp`、`server/world/petal_abilities.cpp`；slot数值投影与Nazar materialization位于`server/world/world_instance.cpp`。原client显示使用既有slot counter、cmd75 lightning和cmd99 damage feedback；未新增原client画面。

`tests/native/recording_combat_test.cpp` 新增有意义的机制回归：

- Sponge完整物理延期、六秒恒定rate、毒穿透、摧毁清债、Shovel销毁欠伤。
- Battery只触发body contact，Sponge前触发，每次Common两目标、逐发槽健康、三次耗尽回充，首击600/后续300边缘范围与Fly不闪避电伤。
- Totem最后一击/空层/独立十秒/摧毁失层。
- Talisman混rarity概率乘算、装填保持、毒不能闪避。
- Nazar三个98%减伤、耗尽完整reload、重生充能、毒逐tick耗尽。
- Ultra Bulb导出2100距离与0.5秒activation。
- Second Chance两档时长、cooldown与Sponge免疫内换出。

弹簧、吸附、实体碰撞、Bubble推进及mob状态机由对应Sewers运动/生物报告提供测量。此文明确未恢复的量包括Faster jitter、Dust弧宽、Powder检测边界、Battery电击瞬时控制量、Sponge最大存储值/当前HP换算/原生取整，以及Cog暂停细节。Battery600/300是录像边界约束下的校准值，仍不等同于取得原服务端常数。

复现数字和半径证据：

```sh
python3 tools/recording/audit/sewers_petal.py \
  --output docs/protocol/evidence/sewers-petal-counters.json \
  --radii-output docs/protocol/evidence/sewers-petal-radii.json
python3 tools/recording/audit/sewers_bubble.py \
  --output docs/protocol/evidence/sewers-bubble-impulse.json
```

反复分析时可追加`--frames-cache /tmp/sewers-all-world-frames.pkl`复用`decoded_frames(...,build=CURRENT_BUILD)`的临时结果；缓存不是证据输入，原始录像和上述hash才是。

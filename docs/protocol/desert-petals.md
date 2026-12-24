# Desert：主角花瓣、召唤物与防御机制校准

本报告分析 `data/local/recording/Desert` 的画面与对应 websocket 帧。花瓣弹簧、吸附、吸附后持续追踪及释放运动的参数与拟合见 [Desert 运动分析](../recording/desert-physics.md)；mob 攻击与警戒机制见 [Desert 汇总](../recording/desert.md)。本篇负责确认主角实际使用的花瓣、当前客户端参数、Stick 召唤链及 Shovel 防御链。未纳入 Petal-Attraction-2。

## 来源与可复查边界

- client build：`367f7f58cf1d58cdab9c5375804f83d84adb471f`。
- `Desert/events.ndjson` SHA-256：`c67cb37ed0bc005ae23baf99d3cdff3cb978190d663c1d73d86642dfe69629f8`。
- 数值首先使用 `reference/367f7f58/exports/petals.jsonl`。每个 rarity 是增量；恢复完整 tooltip、reloadTime、activationTime、numCopies 时必须继承之前的 rarity，不能把缺项解释为零。
- 玩法说明使用 `reference/wiki/en/petals/` 的当前 Function 段落，必要时再对照中文快照。没有采用标为 outdated 的 PvP/历史规则，也没有采用 Disc 标有“可能过时”的 Strategy 段落。
- 本文新增的直接测量为：Desert 主角花瓣覆盖与换装、天赋状态、Stick 出生/死亡链与半径、Shovel 地下状态。其余通用机制还参考 [Sewers 花瓣分析](sewers-petals.md)，不把其测量伪称为 Desert 的独立实验。
- 可复现审计：`tools/recording/audit/desert_petal.py`；完整安全证据：[`evidence/desert-petal-audit.json`](evidence/desert-petal-audit.json)。证据输出保留 sequence、connection、epoch、tick、offset/endOffset、实体参数和数值，不输出认证信息、连接 URL 或用户名。

审计使用 epoch1 的 44,247 个世界帧。原生 singleton32776 的 field85 是服务器毫秒时钟；`relativeMs` 是浏览器侧记录时间，仅用于定位录像。录像中存在积压与多 socket 的相邻 tick，不能直接用浏览器送达时间计算速度、寿命或技能持续时间。

解析只接受已确认组件布局和后续记录边界。当前诊断仍有 10,053 次不支持或无效边界停止、3 个重叠 sparse 候选拒绝、1 个无后续边界的 full 候选拒绝，以及 field103/91 各5次未知字段。它是明确限定范围的审计，不能当作完整世界重放器。

## 装备身份、覆盖范围和换装

主角 flower handle 为 **37791491**。view-follow field67 指向该花朵，例如 sequence1640 / tick3727165 与 sequence1685 / tick3727164；物理花瓣的 petalOwner 也必须等于该 handle。其他玩家的花瓣不计入主角覆盖范围。

最终确认 **24 种花瓣、25 个种类与 rarity 组合**：21 种有物理实体的花瓣、22 个物理 type-rarity 组合，再加 Disc、Antennae、Third Eye 三种穿戴/被动装备。Yucca 同时使用 Mythic 与 Ultra。rarity 编码4/5/6分别为 Legendary/Mythic/Ultra。

初始坦克组合由约65.207秒的视频画面与各物理实体 full descriptor 联合确认：

![初始 active 槽位，裁自原生画面](evidence/desert-initial-active-slots.png)

槽1到10依次是 **Mythic Disc、Mythic Basil、Legendary Rubber、Ultra Talisman、Ultra Sponge、Mythic Totem、Mythic Totem、Mythic Basil、Ultra Bulb、Mythic Basil**。裁图来自 `canvas/2f113c71-ad1d-44b7-a626-49e583d94d31.webm` 的 +1秒；该段 metadata 起始 relativeMs 为64,207.2。它保留原生槽位图标，不添加游戏显示。初始 flower 的完整装备布局尚未被通用 full reader 解出，因此不把首次 field22 更新误当作该局初始装备。

field22 是增量装备数组。下表省略的槽位保持原值；槽1–10是 active，11–20仅是 reserve。

| sequence / tick | relativeMs | active 装备或变化 |
| --- | ---: | --- |
| 3743 / 3727727 | 76,725 | 1/3/7/9 Mythic Bubble；2 Ultra Cog；4 Mythic Disc；5 Ultra Antennae；6 Mythic Root；8 Ultra Poo；10 Mythic Powder |
| 24344 / 3732258 | 214,384 | 1–3 Mythic Lentil；4 Ultra Dust；5 Ultra Sand；6/9 Ultra Light；7 Mythic Bur；8 Legendary Nazar；10 Ultra Leaf |
| 31661 / 3733788 | 263,108 | 槽4由 Ultra Dust 换为 Legendary Stick |
| 60576 / 3740032 | 449,137 | 防御组合：1–4 Ultra Yucca；5–8 Mythic Basil；9 Ultra Shovel；10 Mythic Yucca |
| 64005 / 3740766 | 469,429 | 恢复上面的 Lentil/Stick 攻击组合 |
| 69669 / 3742003 | 504,170 | 切回完整防御组合 |
| 70079 / 3742079 | 506,605 | 恢复攻击组合 |
| 75780 / 3743338 | 541,206 | 槽1 Lentil 临时换为 Ultra Yucca；其余保持 |
| 75958 / 3743383 | 542,254 | 槽1恢复 Mythic Lentil |
| 125142 / 3755609 | 886,960 | 切回完整防御组合 |
| 129798 / 3756627 | 915,987 | 恢复攻击组合 |
| 154725 / 3762009 | 1,070,219 | 槽1 Lentil 换为 Mythic Third Eye；active Lentil 从三件降为两件 |

Ultra Triangle 与 Mythic Faster 只出现在 reserve，不能计为本次使用。物理 full 记录中一类花瓣的去重 handle 数也不是出生/死亡总数：进出视野、重复观察及 Shovel 销毁/重载都会改变记录数量。

## 使用过的全部花瓣

下表 HP、damage 为单颗满血花瓣的基础值，未计 talent、护甲或当前剩余 HP；reload/activation 单位为秒。多颗复制品分别拥有生命与碰撞，不能把整个槽位的总伤害再赋给每颗。

| 花瓣 / id / 使用 rarity | 当前客户端导出的参数 | 机理、适用边界与本次核对 |
| --- | --- | --- |
| Light /2/ Ultra | HP729；damage1895.400024；5颗；reload0.8 | 五颗独立物理花瓣，独立损伤与补充；属于可吸附的攻击花瓣。Desert轨迹支持攻击姿态额外轨道距离+15，来自运动拟合而非tooltip；其他rarity沿用属于外推。其轨道几何与弹簧参数由运动报告测量，不能只按槽位数量生成一颗。 |
| Bubble /13/ Mythic | 工具载体 Health1；reload0.75；activation0.2 | 防御时 pop，给花朵施加朝 Bubble 反方向的速度冲量。多个 Bubble 按方向向量叠加。Sewers 的九次干净窗口支持每泡1400单位/秒、速度按0.992/毫秒衰减、触发当tick积分；Desert 旅行组合再次确认四泡用途，但未将这四项重新独立拟合。 |
| Antennae /17/ Ultra | extraVision1.857142925 | 穿戴在头部，非轨道攻击实体；不叠加，与 Antennae talent 取较强效果。Shovel 地下仍保留视野用途。不能把 ExtraVision 数值直接当世界坐标距离。 |
| Leaf /22/ Ultra | HP8748；damage11664；heal420.888336/s；reload1.8 | 活花瓣持续按dt给自己回血，受 Basil/Medic 加成。接触仍会受损；损伤中的输出按花瓣剩余 HP 比例缩放。 |
| Sand /26/ Ultra | 每颗 HP911.25；damage3645；4颗；reload1.5 | 同槽紧簇中的四颗独立接触花瓣，非四发投射物。是否吸附、簇内几何与轨道中心必须分别处理。 |
| Yucca /28/ Mythic、Ultra | Mythic HP2430、damage1215、heal546.75/s；Ultra HP7290、damage3645、heal946.998779/s；reload2.5 | 仅防御姿态回血；首次就绪后，普通破碎、Shovel 地下及出土重载期间均保留装备带来的防御回血。Basil 被摧毁时加成会失效，不能给二者共用“必须实体存活”的开关。此处按 Desert-2 修正。 |
| Sponge /40/ Ultra | period21；flowerHealth×0.5；reload2.5 | 符合条件的命中全额延期，每笔D在21秒独立按D/21偿还；不是承伤30%，也不是花瓣HP池。Poison、自己的还款等不再次延期。换出、销毁和Shovel释放欠伤；普通地下免疫不能吞掉由销毁产生的这笔账。 |
| Third Eye /43/ Mythic | attackRange+90 | 与 Reach 加算且不可叠加，仅扩展攻击姿态的攻击花瓣。中立/防御、投射物、防御花瓣、穿戴物与 Sawblade 不因此扩展。Desert末段主动替掉一件Lentil，为“轨道半径变化”和“Lentil件数变化”同时发生的窗口，不能只归因于其中一项。 |
| Stick /45/ Legendary | activation5；reload4；tooltip count4；召唤物HP2430、damage2430；duration20 | 完成装填后，每5秒生成一只己方Sandstorm，Stick继续存在。四只表示无损耗情况下逐渐建立的稳态数量。每只独立20秒寿命；下节给出直接证据。 |
| Powder /47/ Mythic | HP2430；movementSpeed+1.5；maxMobRarity Epic；reload4 | 活着时花朵移动速度×2.5，不叠加；实际受伤或附近出现高于Epic的mob时破碎。现有600邻近检测距离仍是本地值，本次没有隔离精确触发边界。不能把Bubble惯性误算为Powder普通移速。 |
| Basil /49/ Mythic | healBonus+0.449999988；reload2.5 | 自身的各类花瓣回血+45%，与多个Basil和Medic加算，不能乘算，也不提高其他玩家治疗。装填和Shovel销毁时失效。没有其他回血源时Basil自身不回血。 |
| Poo /52/ Ultra | HP3645；damage3645；aggroReduction0.866516113；reload2.5 | 生效时普通警戒距离仅保留13.3483887%，不叠加；破碎后恢复普通警戒。它不负责主动强制引怪，也不能抵消Bulb。作为防御花瓣不参与攻击花瓣吸附。 |
| Bulb /55/ Ultra | HP7290；damage3645；effect radius2100；activation0.5；reload1 | activation完成后，以花瓣位置为中心引怪；目标是花朵。黄色辉光像素范围不是世界距离边界。受mob可引怪类型规则约束，不把Passive、non-sentient、stationary等例外强行当普通追击AI。 |
| Rubber /62/ Legendary | HP2430；damage81；receivedKnockback+1.5；reload2.5 | 增加自己受到的碰撞反冲，可叠加，普通破碎装填时仍生效；玩家互撞及Undead不套此加成。存活实体按HP吸收lightning，溢出才伤花朵；可吸收Sponge保留种类的lightning还款。 |
| Bur /64/ Mythic | HP1215；damage1215；armorDebuff−364.5；duration3；reload2 | 命中减目标护甲，允许负护甲提高后续伤害。不同命中保存独立到期时间，同类采用当前最强值而非无限相加。Desert轨迹支持攻击姿态额外轨道距离+10，来自运动拟合而非tooltip；其他rarity沿用属于外推。 |
| Root /65/ Mythic | armor607.5/层；interval2；limit10；reload5 | 每2秒增加一层，最多10层、共6075护甲，不要求防御姿态；物理伤害消耗一层，Poison/lightning不消耗。原生slot counter显示层数，不能将其0→1→2等读作Totem击杀层。 |
| Talisman /68/ Ultra | HP7290；damage7290；evasion0.2099999785；reload2.5 | 多件闪避用失败概率相乘；普通破碎时效果仍在。Poison、lightning、Sponge还款不走物理闪避。原生Evade反馈应发给受击花朵。petal68与talent68不同命名空间，后者是Second Chance。 |
| Disc /72/ Mythic | collisionResistance0.432130754 | mob/flower身体接触伤害保留56.7869246%，不可叠加。不减投射物、敌方花瓣或非碰撞伤害。 |
| Shovel /73/ Ultra | activationTime2；reload5.25 | 装填后等待防御输入，地下持续约2秒。期间移除/重载花瓣，穿过实体并避开通常伤害，但地下Worm和Desert Centipede仍可命中；移动减速、Magnet失效、Antennae保留，接触仍可捡物。2秒是本次直接确认的持续时间；减速系数未独立测出。 |
| Nazar /92/ Legendary | **charges3**；reload14.406 | 每次实际damage instance减98%、耗一充能，第三次后整件回充；Poison/Sponge逐tick会快速耗完。3充能在当前客户端导出中明确存在，98%来自当前wiki；不是一次吸收总伤害的三分之一。 |
| Cog /98/ Ultra | HP9477；damage13851；reload2.5 | 将整套共享轨道角改为1 rad步进。多个Cog不能每颗各自推进整套轨道一次。步进间隔由共享旋转速度驱动；field19的实时值不能默认恒为2.5。 |
| Totem /105/ Mythic | heal243/s/stack；duration10；reload2.5 | 归属于自己的有效最后一击为每颗活Totem加一层；各层独立10秒、无固定层数上限，无层时无被动回血。销毁清空所有层；召唤物/投射物等非普通mob不提供常规层。 |
| Dust /111/ Ultra | 每颗HP1215；damage3159；3颗；reload0.8 | 中立/防御聚簇，攻击时展开成弧；三颗分别拥有生命。轨迹应从共享orbit与簇内目标生成，不能给每颗直接改世界坐标以跳过弹簧。具体几何和参数以运动报告为准。 |
| Lentil /113/ Mythic | HP2916；damage3159；attractionRange+48；reload2 | 每件给整套可吸附花瓣加48距离，包括Lentil自己；三件为+144、两件为+96。它增加距离，不能将48再乘8，也不能解释成倍率。投射物、穿戴物、防御花瓣和固定布局有例外；对其他flower不吸附。wiki没有明确普通破碎/装填时该加成是否保留，需用录像而不是套用Rubber/Yucca规则决定。 |

表中机制可以复查同名英文wiki的Function段落；有歧义的名称对应 `Mysterious_Stick.md`、`Mysterious_Powder.md`、`Light_Bulb.md`、`Talisman_of_Evasion.md`、`Nazar_Amulet.md`、`Cogwheel.md` 和 `Shovel~2.md`。当前导出与wiki表格有小数舍入或排版冲突时，使用导出值；没有使用Stick页面内部冲突的“eight”字段或历史传闻替代观测。

## Stick：每5秒一只，20秒逐只到期

原来的通用解析器拒绝 extended-effect 的full record，恰好漏掉了本录像的全部己方Sandstorm。只扫描普通mob descriptor会得出“Stick没有召唤”或将野生Sandstorm当召唤物的错误结论。

新增审计严格识别 `mask0x556a`、完整header flags `1|2|64|128`、mob type25、owner37791491、mob descriptor flags1。原版f1434的extended-effect块包含u16 flags、f32、一个按位编码的optional f1432值、对齐的f32及16个按位编码的optional f1967标签；本次样本中optional均为空，因此比普通effect多11字节。这里只补这个有边界证据的窄布局；非空optional仍拒绝，不对两个scalar擅自赋予伤害或寿命含义。

布局依据：`reference/367f7f58/evidence/client-update/agent-wire-new-world-f1434.wat.gz` 的13229–13618行。示例 sequence32828 / connection`.70` / tick3734006 / offset132..190 是58字节完整记录。完整原始记录hex与结构值保存在证据JSON，便于重新校验每个字段的边界。

五个观察socket共得到995次完整观察，去重为199个己方Sandstorm handle。按每只的最早完整观察建立出生链：

| 出生tick | sequence | 原生时钟毫秒 | 与上一只间隔 |
| --- | ---: | ---: | ---: |
| 3734006 | 32828 | 122518268.896 | — |
| 3734166 | 33537 | 122523286.209 | 5.017313秒 |
| 3734325 | 34315 | 122528282.214 | 4.996005秒 |
| 3734483 | 35030 | 122533273.115 | 4.990901秒 |
| 3734642 | 35781 | 122538269.843 | 4.996728秒 |

195个连续正常间隔的中位数为 **5.000142秒**，范围 **4.973307–5.025006秒**，支持5秒周期及tick量化。它没有在5秒后同时生四只，也没有每生一只就销毁Stick并重新等待4秒reload。首次装备tick3733788到第一只的原生间隔为 **6.690493秒**，与本局Reload后的 `4×0.419904 + 5 = 6.679616秒` 相符。这还区分了“reload被talent缩短”和“5秒activation被缩短”两种解释。

六个未观察到中途HP下降、随后直接从满血进入HP0的寿命链为：

| handle | 最早完整出生tick | 首次HP0 tick | 原生时长 |
| --- | ---: | ---: | ---: |
| 39420079 | 3751065 | 3751762 | 20.011113秒 |
| 37921205 | 3751587 | 3752293 | 20.009818秒 |
| 38440420 | 3751761 | 3752475 | 20.024463秒 |
| 36111629 | 3751940 | 3752658 | 20.024814秒 |
| 12404483 | 3760177 | 3760875 | 20.008247秒 |
| 24328904 | 3761407 | 3762118 | 20.007373秒 |

未观察到扣血不能单独证明绝无遗漏伤害；这里还同时符合当前客户端duration20与wiki正文。多条独立出生后约20秒归零的链，支持自然到期按独立寿命处理。HP0后通常还要约1秒才删除；`deleted` 也可能表示离开interest，因此绝不能将删除时刻直接当死亡时刻。

己方Legendary Sandstorm的完整记录半径为 **72.3195–107.7472**。早期将
Common50–75乘Legendary倍率3，再乘召唤比例0.48，得到72–108的近似。
2026-12-11 [全录像校准](../recording/summon-sizes.md)加入Epic/Mythic对照后已替换
固定0.48，采用 `Common随机半径 × float32(cbrt(稀有度倍率))`，
Legendary范围72.11248–108.16872。仅这199个Legendary样本不能区分两个相近范围。
HP2430、damage2430来自Stick导出，而不是借用普通野生Legendary Sandstorm的血量与伤害表。

修复后，Stick保持materialized，每完成5秒activation生成一只，将该只的绝对到期设为20秒后。Summoner仅增加召唤物HP，不改变damage；本录像没有Summoner，生命倍率来自talent规则而非这199只的反推。到期通过已有death事件退场，不走野生mob掉落/经验结算。保留其他召唤花瓣原有的消耗/装填路径，避免由Stick证据误改所有Egg。

尚未恢复的细节包括：召唤物随机运动/姿态控制、精确出生偏移、未录到rarity的尺寸变化，以及装备换出后已存在召唤物的存续。Epic/Mythic尺寸已由后续全录像审计补充。本录像可见的换装边界前，已追踪召唤物已死亡或离开interest，没有可用于严格确认“跨换装仍存活”的完整链。

## Shovel、Yucca、Basil和本局天赋

field50 bit3（值8）是原生地下状态，不能由flower变暗的画面时间近似替代。审计建立了12段完整的“已见地上→地下→地上”链：持续时间中位数 **1.988937秒**、范围 **1.900029–2.035290秒**。较短/较长边界包含socket时间差、tick量化或缺帧，不能把各自差异解释为随机技能时长。

最清楚的第一段从 sequence61011 / tick3740114 / offset300 / field50=8 到 sequence61484 / tick3740187 / offset352 / field50=0，原生时钟相差 **1.996630秒**。浏览器relativeMs则从451741到454726，相差2.985秒；此例直接说明使用送达时间会将2秒技能误判成3秒。

10个同一连续防御窗口中的相邻启动间隔，中位数 **4.205157秒**，范围4.136956–4.286741秒；当前导出Ultra reload5.25，本局Reload乘数0.419904，因此 `2 + 5.25×0.419904 = 4.204496秒`。这与“地下2秒后再走缩短的装填”相符，不支持把2秒地下时间也乘Reload。

本局talent field25使用little-endian bit index，已确认的关键变化为：

| tick / sequence | 新增或已确认talent | 分析影响 |
| --- | --- | --- |
| 3727842 /4205 | Inventory1–5、Health1–4、Reload1、SecondChance1/2、Magnetism | 最早完整可解天赋状态，不推断之前的未解full状态 |
| 3727920 /4565 | Health5 | 最大HP变化需与伤害/回血区分 |
| 3727991 /4785 | Reload2–6 | 完整Reload链乘数0.419904；换装delay为0；不能将重新出现的花瓣误认作未被销毁 |
| 3728076 /5086 | Reach1–3 | 攻击半径+150；不能加到中立/防御或所有工具花瓣 |
| 3728226 /5679 | Medic1 | 自身治疗倍率基础+0.15，与Basil加算 |

该状态没有Rotation、Duplicator或Summoner。field19的实时orbit速度有0.75到2.5等变化，既不能用未装备的Faster解释，也不能在服务端默认总为2.5。field20/21虽然与flower同组传输，当前没有证据将其命名为“attraction参数”；不得把结构定位当玩法语义。

防御组合四件Ultra Yucca加一件Mythic Yucca，未加成时治疗为：

`4×946.998779296875 + 546.75 = 4334.7451171875 HP/s`。

四件Mythic Basil与Medic1的倍率为 `1 + 4×0.44999998807907104 + 0.15 ≈ 2.95`，正常地上、防御、加成生效且无减疗时约 **12787.497889 HP/s**。这是导出参数组合得到的理论值，不能把饱和到最大HP后的净血量变化当作独立测得该速率。按 [Desert-2 修正](../recording/desert2-health-shovel.md)，地下移除期间 Basil 加成失效，但已就绪 Yucca 的防御回血仍保留，出土重载也不中断。

Shovel的其他机制按当前wiki校准：地下Worm/Desert Centipede可命中、普通实体可穿过、Magnet停止、Antennae仍有用、接触可拾取。录像没有隔离地下减速常数、视觉小圆点与Air/Soil的完整半径关系，因此本报告不声称恢复这些参数。

## 对重建的修改和验证

本篇对应的实现变化为：

- `server/world/petal_abilities.cpp`：仅Stick召唤分支改为连续5秒单只生成；使用导出召唤物血量/伤害，Summoner仅增加血量，设置独立20秒寿命。
- `server/world/mob_ai.cpp` 的 `WorldInstance::update_mobs`：到期己方mob通过既有death事件退场，避免普通mob掉落/经验结算。
- `server/world/rarity_radius.hpp`：早期己方Sandstorm使用0.48半径系数，后由全录像审计改为Common随机半径乘稀有度倍率的立方根，Legendary范围72.11248–108.16872。
- `server/world/status_effects.hpp`、`combat.cpp`、`petal_abilities.cpp`：Third Eye读取当前rarity的`attack_range`，通过独立派生属性在攻击姿态与Reach加算；同种选最高tier、不叠加。保持防御花瓣、穿戴物、投射物、Sawblade的现有范围例外，不把Mythic的90硬编码给其他rarity。
- `data/behaviors/raw/petals.json` 及生成后的 `behaviors.json`：记录Stick每5秒一只、20秒独立寿命与四只稳态含义；将未测定的召唤控制/偏移继续列为unknown。
- `data/behaviors/raw/petals.json` 与 `tools/behaviors/merge.py`：保存并导出Light+15、Bur+10的`attackRangeBonus`，来源明确为Desert轨迹拟合；原有wiki描述不被伪装成客户端tooltip参数。运动报告对应实现负责在攻击姿态应用该值。
- `tests/native/petal_recording_test.cpp`：回归测试5秒前不生成、5/10秒各一只、20秒稳态四只、25秒首只到期与新只替补、无掉落、已有death事件、HP/damage2430、Summoner仅增加HP且damage保持2430、Reload不缩短activation。尺寸回归后扩展为Epic/Legendary/Mythic立方根倍率及单次随机抽样。
- `tests/native/desert_physics_test.cpp`：独立生产路径测试默认/Reach/ThirdEye/Light/Bur范围、field3旋转端点与共享Cog进度、不同姿态与mob半径的Lentil吸附正反例、200ms不逐tick续锁、远距追踪和保留惯性、到期释放/重获、死亡和地下目标立即清锁。原始录像逐tick轨迹fixture由运动报告对应测试提供，不在本文件重写弹簧公式。

`world_petal_recording_test` 最新构建及运行通过。测试证明本地实现遵守已采用模型；真实5秒/20秒/尺寸观测由上面的录像证据提供，不能把测试通过当作原游戏内部实现的证明。原client显示继续使用其既有实体和death机制，本篇没有新增画面。

复现审计：

```sh
python3 tools/recording/audit/desert_petal.py
```

反复分析时可用 `--world-cache /tmp/desert-world.pkl` 复用由 `decoded_frames(..., build=CURRENT_BUILD)` 生成的可信私有临时缓存；pickle不是发布证据，也不是可接受的未知来源输入。正式证据来源仍是原录像events文件及其hash。

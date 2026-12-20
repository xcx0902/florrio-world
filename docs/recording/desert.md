# Desert 录像与 WebSocket 校准总览

本轮以 `data/local/recording/Desert` 的原生画面和对应网络帧分析主角、花瓣及 mob，采用当前客户端 build **`367f7f58cf1d58cdab9c5375804f83d84adb471f`**。本篇负责覆盖清单、证据边界和跨机制解释；参数推导、逐帧见证与实现细节分别保存在以下报告中：

| 专项 | 内容与证据 |
| --- | --- |
| [花瓣运动](desert-physics.md) | orbit 弹簧、轨道几何、吸附、持续追踪、释放和拟合误差；[机器证据](evidence/desert-physics.json) |
| [长期吸附](desert-prolonged-attraction.md) | 原 Petal-Attraction 的 Bone 连续接触、绕行、HP0 后漂移与删除 |
| [mob 校准](../protocol/desert-mobs-calibration.md) | 各种 mob 的状态、移动、独特攻击、原生弹体及未识别参数 |
| [全部已用花瓣](../protocol/desert-petals.md) | 24 种花瓣的当前参数、换装、Stick 召唤、Shovel、回血和天赋 |
| [旋转输入与记录边界](desert-input.md) | 原客户端旋转设置、输入字节、世界范围和误匹配修复 |
| [边界审计证据](evidence/desert-boundaries.json) | 被完整记录包围的假 sparse 候选、字段污染和可信提取边界 |

**Petal-Attraction-2 未纳入本轮结论。** 其 codec 尚未研究，不能将其解码结果、画面或推测参数与 Desert 合并。

## 如何理解报告中的“确认”和“校准”

证据按项目规定排序：原 `client.wasm` 的提取物优先，其次为 `reference/wiki/en` 的有效当前正文，最后为 `reference/wiki/zh`。标为过时、历史 PvP 或非本体的内容不作为规则来源。同级重建项目只能辅助定位问题，不能决定本轮参数。

本轮采用四类表述：

| 类别 | 含义 | 例子 |
| --- | --- | --- |
| 直接观测 | 有已校验记录边界、实体身份与时间的网络证据，或可定位的原生画面 | active 槽位、type/rarity、位置、地下 bit、Stick 出生与 HP0 链 |
| 客户端/维基规则 | 有当前客户端导出或有效维基正文，录像不一定独立隔离了每个数值 | 基础 HP/damage、Lentil 每件 +48、Nazar 三充能、Bur 减甲 |
| 运动拟合 | 能解释被筛选的轨迹，给出单位、条件及误差；不声称恢复了原服务器源码 | 攻击基础半径 130、吸附范围模型、弹簧与短暂保持时间 |
| 未识别 | 当前资料不足以分离，继续保留边界 | 无干扰的精确警戒阈值、召唤物控制、部分状态计时与隐藏 full 布局 |

测试只能证明重建遵守已采用模型；测试通过本身不能证明原服务器内部算法与重建逐行一致。没有测定的常数，不因已有实现中存在一个数值就升级为“已校准”。

## 录像完整性与时间基准

录像录制于 **2026-12-05 20:22:37.848–20:44:59.011（UTC+8）**，metadata 墙钟跨度 **22:21.163**。`events.ndjson` 有 195,154 条事件，SHA-256 为：

```text
c67cb37ed0bc005ae23baf99d3cdff3cb978190d663c1d73d86642dfe69629f8
```

metadata 的 `frameCount=118194` 是录制器字段，不能当成已解码的游戏世界帧数或视频帧数。事件分类包含 118,250 条 `websocket` 事件、73,535 条 `websocket-api-send`、3,198 条 `canvas-chunk`、48 次 canvas-start/stop，以及 visibility、连接和收尾事件。

### 实际视频文件

metadata 声明 48 段视频，磁盘上实际存在 **45 段**。45 段的文件大小全部与 metadata 一致，且逐帧解码均成功、没有 decoder error，共解出 **33,136 帧**。以下三段 metadata 的 bytes 为 0，实际文件缺失：

| 文件 | 录像相对区间 | 声明时长 |
| --- | --- | ---: |
| `canvas/3f6269ac-4b44-480f-9f78-e652ce0c8540.webm` | 11:15.439–11:46.065 | 30.626 s |
| `canvas/33827fff-b279-4065-ae6a-50f7a9b5942e.webm` | 14:19.430–14:26.872 | 7.442 s |
| `canvas/ad1b6e37-552a-40e5-92e7-c6c33cb68a27.webm` | 21:34.304–22:05.052 | 30.748 s |

其余 45 段可解码，不等于声明区间内持续存在新画面。首末 PTS 差比对应 metadata 墙钟短超过 1 秒的段落如下；PTS 单位为秒，首帧均为 0：

| 文件 | metadata 墙钟跨度 | 首末 PTS 差 | 解码帧数 |
| --- | ---: | ---: | ---: |
| `76b2fa4f-c39b-45f0-a7b7-0ab8faed1711.webm` | 10.520 | 0.033 | 3 |
| `dca4f6b7-d839-4dbe-92ae-2c2f679b9987.webm` | 30.393 | 26.199 | 787 |
| `4451d9b0-2d55-4562-bbbc-a20113893502.webm` | 30.378 | 25.244 | 758 |
| `b1083050-3669-4098-8944-43cd3e501dc9.webm` | 30.891 | 5.464 | 165 |
| `48eafdd2-a34d-4395-a146-3c8cb372320c.webm` | 30.183 | 22.348 | 668 |
| `69aa108a-cf64-4e12-aa38-d4fb1a14b855.webm` | 30.867 | 2.235 | 68 |
| `126b5ef4-13d6-48b3-a1b7-7bf938d70ef0.webm` | 30.046 | 27.576 | 742 |
| `5d328d13-1f3f-47a7-82fa-203d5051a669.webm` | 30.399 | 13.471 | 405 |
| `e28471ce-6fd1-4f6c-903a-73f3ba5bf7a9.webm` | 30.177 | 27.799 | 835 |
| `2f9f8da1-6d41-42d0-8928-0c75063d3e49.webm` | 30.405 | 25.665 | 765 |

另外，六段存在相邻编码帧 PTS 间隔超过 0.5 秒：

| 文件 | 段内 PTS 跳跃 | 间隔 |
| --- | --- | ---: |
| `23956676-7aca-4088-90d3-cd253be2df8d.webm` | 0.139→3.120 | 2.981 s |
| `d8ce1826-512d-4c4b-a50b-a00ca3d4f6d4.webm` | 4.098→17.644 | 13.546 s |
| `9fdb988d-c5e1-4b73-b1c4-925c14808a3f.webm` | 20.702→29.179 | 8.477 s |
| `126b5ef4-13d6-48b3-a1b7-7bf938d70ef0.webm` | 4.346→7.205 | 2.859 s |
| `8b76fd32-3e70-4f9e-a7ad-e7f461252e3e.webm` | 11.369→18.308 | 6.939 s |
| `55347f39-dc31-4b23-9bff-29c2b541b467.webm` | 7.334→14.152 | 6.818 s |

45 段首末 PTS 差之和是 **1,146.521 秒**；它只是编码时间跨度之和，包含上述内部空隙，不能换算成连续画面覆盖率。也不能仅用 `metadata.start + PTS` 假定缩短部分都发生在片尾。分段之间还有 47 个录制轮换间隔，合计 13.843 秒，中位数 308.600 ms。

唯一的 `gap` 事件位于 sequence195153、relativeMs1341163，内容为“页面已关闭或视频收尾失败；检查 videos 中的 complete 字段。”全部 metadata 项虽然都写着 `complete:true`，仍有上述缺文件和帧时序问题。因此本报告不宣称逐帧看到了全部 22 分钟的行为；缺画面的地方仍可有独立网络证据，但必须如此标明。

解码检查可逐文件复现，例如：

```sh
ffprobe -v error -select_streams v:0 -show_frames -show_streams \
  -show_entries frame=best_effort_timestamp_time:stream=codec_name,width,height \
  -of json data/local/recording/Desert/canvas/2f113c71-ad1d-44b7-a626-49e583d94d31.webm
```

### 世界、主角和服务器时间

本轮主世界固定为 **epoch 1**，物理连接集合为 **`page:28257.69/.70/.71/.72/.74`**。这些连接合计 44,247 个解码世界帧，主世界 tick 范围为 **3727088–3771341**，浏览器记录位置约为 relativeMs56768–1341129。早先连接以及这些连接的 epoch0 均不混入主世界。

主角 flower handle 为 **37791491**，camera/view handle 为 **34024627**。camera field67 的实际跟随见证包括 sequence1640/tick3727165 与 sequence1685/tick3727164；主角物理花瓣还要求 `petalOwner=37791491`。这样可以排除其他玩家的花瓣，也不会把 camera、花朵和召唤物混成同一实体。

世界标识不能只用 `(epoch,tick)`：不同物理连接可能在同 epoch 接收到不同世界的时钟。主世界五路 socket 的相邻 tick 也可能按不同次序送达；去重和累计必须保留连接、epoch、tick、sequence 与记录偏移。

时间测量使用原生 singleton32776 的 **field85 服务器毫秒时钟**。连续 tick 的 dt 中位数约 **28.65 ms**，观测范围约 **24.27–52.318 ms**，不以固定 30 ms 或 33.333 ms 代替。浏览器 `relativeMs` 只用于找视频。Shovel 的一个直接反例是：地下状态在原生时钟持续 1.996630 秒，但两帧送达时间相差 2.985 秒；按送达时间会误判技能时长。

主角 field15 的低两位用于姿态；外观相关的 16/256 位不能作为 attack/defend。field19 是实时旋转速度；相邻 field20/21 尚无证据可命名为吸附常数。

## 实际出现的 mob 范围

主世界的已验证普通 mob descriptor 覆盖 9 个 type，合并 Desert Centipede 的头/身体后为 **8 种 mob**。身体节段、Scorpion 弹体及 Stick 的己方 Sandstorm 分开统计；它们不能各自当成新增野生物种。详细 census 和状态见 [mob 校准报告](../protocol/desert-mobs-calibration.md) 及其 [原始数值证据](../protocol/evidence/desert-mob-audit.json)。

| mob | 协议 type | 观察到的 rarity 范围 | 去重 handle | 身份与统计边界 |
| --- | ---: | --- | ---: | --- |
| Cactus | 2 | Common–Legendary | 209 | 普通实体；实际半径存在个体变化 |
| Beetle | 10 | Common–Ultra | 522 | 包括一个 Ultra；不能将不同 rarity 的速度或转弯样本混合 |
| Desert Centipede | 16，身体17 | Common–Mythic | 头57，身体570 | 头和每节身体有独立 handle；节段连接与阶段传播要沿链分析 |
| Scorpion | 22 | Common–Mythic | 561 | type3 projectile 单独计数；附着态与释放态使用不同坐标语义 |
| Fire Ant Soldier | 23 | Common–Legendary | 1042 | `petalOwner` 可直接指向出生的 Fire Ant Burrow |
| Fire Ant Burrow | 24 | Common–Legendary | 53 | 洞穴与其蚁群分别是实体，不能以附近最近洞穴猜归属 |
| Sandstorm | 25 | Common–Mythic | 215 | 此处为普通野生实体；Stick 的己方 Legendary 另列 |
| Nazar Beetle | 67 | Common、Epic | 2 | 只有两只的记录；不据此推断全部 rarity 或完整技能周期 |

这些是主世界中已观察的实体handle，合计3231，不等于击杀数、出生数或地图总数。头/身体分别计数和重复进入interest都影响覆盖解释；Stick的199个己方Sandstorm来自另一种extended-effect full布局，单独在花瓣报告计数。

警戒距离尤其需要保留限制：录像中的 camera-follow flower 距离不是唯一引怪条件。其他玩家、Stick 召唤物、Bulb、Poo、受击与前一状态都可能影响转向/追击。除有明确当前规则的修正外，本轮没有把某次靠近距离当作所有 mob 的精确警戒阈值。

| mob | 独特攻击/防御和移动结论 |
| --- | --- |
| Cactus | 被动静止、身体接触伤害，无主动弹幕。Common 半径取40–60的局部范围。 |
| Beetle | 身体追击约350单位/s，闲置约120；最大转速约1.4rad/s，转弯伴随减速和过冲。 |
| Desert Centipede | 各节独立生命，断链后后节成头；驱动约500单位/s，地下约3秒，状态约每0.05秒传至下一节。 |
| Scorpion | 原生type3实体尾弹可在附身时被毁；Common–Epic单发后身体冲锋，Legendary+重装射击。弹道后段约1000单位/s，毒按导出的总量/DPS解释。 |
| Fire Ant Soldier | 主动群体身体追击约300单位/s，闲置约120；高警戒范围有wiki描述，精确阈值未测定。 |
| Fire Ant Burrow | 无hitbox且免伤；触发后缩半，约1.44秒释放30只所属Soldier，清空自己的群体才自毁。 |
| Sandstorm | 被动穿行与接触伤害，航向约`0.5*sin(7*t+phase)`；Super牵引未在录像中测定。 |
| Nazar Beetle | 低阶受激追击、Ultra+额外主动；初始3层、Super15层，每层对一次伤害减98%。 |

此表中的速度是平台测量或报告已标记的局部驱动拟合，参数来源、稀有度门控、具体见证与未识别项以 [mob专项](../protocol/desert-mobs-calibration.md) 为准。

## 主角使用的全部花瓣

共同确认 **24 种花瓣、25 个 type-rarity 组合**：21 种物理花瓣、22 个物理组合，加穿戴/被动装备 Disc、Antennae、Third Eye。Yucca 同时使用 Mythic、Ultra。协议 rarity4/5/6 分别为 Legendary/Mythic/Ultra。

**Mythic Faster 与 Ultra Triangle 只在 reserve 槽位，不计为使用。** 若不核对 active/reserve，便会错误地把旋转速度变化归因于 Faster。最初的坦克配装还要联合原生画面：首次可解的 field22 更新是换装增量，不能拿来替代开局状态。

| 阶段/见证 | active 内容或关键变化 |
| --- | --- |
| 约65.207秒原生画面 | Mythic Disc；Mythic Basil×3；Legendary Rubber；Ultra Talisman；Ultra Sponge；Mythic Totem×2；Ultra Bulb |
| sequence3743 / tick3727727 | Mythic Bubble×4、Ultra Cog、Mythic Disc、Ultra Antennae、Mythic Root、Ultra Poo、Mythic Powder |
| sequence24344 / tick3732258 | Mythic Lentil×3、Ultra Dust、Ultra Sand、Ultra Light×2、Mythic Bur、Legendary Nazar、Ultra Leaf |
| sequence31661 / tick3733788 | 攻击组合中的 Ultra Dust 换成 Legendary Stick |
| tick3740032、3742003、3755609等 | 多次切入防御组合：Ultra Yucca×4、Mythic Basil×4、Ultra Shovel、Mythic Yucca |
| tick3743338–3743383 | 一件 Lentil 临时换为 Ultra Yucca，随后恢复 |
| sequence154725 / tick3762009 | 一件 Lentil 换为 Mythic Third Eye；Lentil 从三件降到两件 |

初始 native 槽位截图和完整换装表见 [花瓣专项报告](../protocol/desert-petals.md#装备身份覆盖范围和换装)。它的物理 handle 去重数量是观察覆盖，不是精确出生、死亡或消耗总数。

以下列出全部已用花瓣的工作分工。完整基础 HP/damage/reload、当前导出的原始小数及规则出处见专项报告，避免把理论组合参数冒充每种花瓣在本录像中的独立实验。

| 花瓣 | 使用 rarity | 工作机理与本轮关键校准 |
| --- | --- | --- |
| Light | Ultra | 一槽5颗独立花瓣；每颗有生命和碰撞。攻击轨道额外 +15 来自 Desert 运动拟合。 |
| Bubble | Mythic | 防御 pop 后向 Bubble 的反方向推进花朵，多泡按向量叠加；惯性不能当普通移速。Desert 确认四泡旅行用途；1400单位/秒与衰减参数来自既有 Sewers 测量。 |
| Antennae | Ultra | 穿戴视野效果；与 Antennae talent 取强项，不按普通轨道花瓣生成攻击实体。地下仍有视野用途。 |
| Leaf | Ultra | 花瓣存活时持续给自己回血；按 dt 结算，受 Basil/Medic 加算；有独立接触生命和输出。 |
| Sand | Ultra | 四颗紧簇中的独立接触花瓣；不是四发投射物。簇中心、簇内几何与物理弹簧分别处理。 |
| Yucca | Mythic、Ultra | 防御姿态回血；首次就绪后，普通破碎、Shovel 地下及出土重载期间仍保留。此处按 [Desert-2 修正](desert2-health-shovel.md)。 |
| Sponge | Ultra | 符合条件的命中全额延期，在21秒内分别偿还；换出、销毁和 Shovel 释放欠伤，不能用普通地下免疫吞掉。 |
| Third Eye | Mythic | 攻击半径 +90，与 Reach 加算且同类不叠加；不扩张中立/防御或全部工具。末段同时减少一件 Lentil，两个变量必须分离。 |
| Stick | Legendary | 完成装填后每5秒生成一只己方 Sandstorm，Stick 本体保留；各召唤物独立20秒寿命，四只是无损耗稳态。 |
| Powder | Mythic | 存活时普通移动速度×2.5，不叠加；受伤或附近出现高于 Epic 的 mob 时破碎。现有600触发距离未由本次独立隔离。 |
| Basil | Mythic | 每件增加自己的治疗 +45%，与其他 Basil 和 Medic 加算；普通破碎/装填时失效，不是自身无条件回血。 |
| Poo | Ultra | 生效时普通警戒距离保留约13.3484%，不叠加；不抵消 Bulb，也不作为攻击吸附花瓣。 |
| Bulb | Ultra | 0.5秒 activation 后，以花瓣位置和导出 effect radius2100 引怪，目标为花朵；服从各 mob 的可引怪类型规则。 |
| Rubber | Legendary | 自己受到的碰撞反冲增加 +150%，可叠加；普通破碎时仍有被动，另有存活实体吸收 lightning 的规则。 |
| Bur | Mythic | 命中使目标护甲−364.5，持续3秒；允许负甲。最强同类效果按独立到期维护，攻击轨道额外 +10 来自轨迹。 |
| Root | Mythic | 每2秒叠一层607.5护甲，最多10层；物理命中耗层，Poison/lightning 不耗；不是防御姿态专属。 |
| Talisman | Ultra | 约21%物理闪避，多件按失败概率相乘；普通破碎仍生效，Poison/lightning/Sponge 还款不走物理闪避。 |
| Disc | Mythic | 身体碰撞伤害保留约56.7869%，不可叠加；不减投射物、敌方花瓣或所有其他伤害。 |
| Shovel | Ultra | 防御触发约2秒地下；期间移除/重载花瓣，可穿普通实体，地下 Worm/Desert Centipede 是例外。 |
| Nazar | Legendary | 当前客户端明确三充能，每个实际 damage instance 耗一充能并减伤98%；第三次后整件回充。 |
| Cog | Ultra | 整套共享 orbit 角以1 rad步进；多个 Cog 不能各自推进整套一次，步进节奏受实际旋转速度控制。 |
| Totem | Mythic | 自己有效最后一击为每颗活 Totem 叠一层，每层243HP/s、独立10秒，无固定层数上限；销毁清空。 |
| Dust | Ultra | 一槽三颗；中立/防御聚簇，攻击展开成弧，独立生命。目标轨迹仍须经过弹簧，不直接写世界坐标。 |
| Lentil | Mythic | 每件为整套可吸附花瓣加48距离，包括自身；三件+144、两件+96。普通破碎/装填时是否保留需观测，不能借用其他被动的生命周期。 |

### Stick 与 Shovel 的直接计时证据

Stick 的 extended-effect full 不能用普通 mob full reader 代替。使用已验证的窄布局、owner37791491 和 descriptor flag1，五个 socket 共取得995次完整观察，去重为 **199个己方 Sandstorm handle**。195个正常连续出生间隔的中位数为 **5.000142秒**；六条满血后约20秒直接进入HP0的链为 **20.007373–20.024814秒**。这些证据与客户端 activation5、duration20 相符。

Legendary 召唤物半径观测为 **72.3195–107.7472**。早期用野生半径乘0.48近似；
2026-12-11 [全录像尺寸校准](summon-sizes.md)加入 Epic/Mythic 后，改用 Common
随机半径50–75乘稀有度倍率的立方根，Legendary 模型范围为72.11248–108.16872。
HP2430/damage2430来自 Stick 自身导出，不能借用普通野生 Legendary Sandstorm 表。
未观察的 rarity 仍属外推。精确出生偏移、随机运动/姿态控制、换装后存续仍未恢复。

Shovel 以 field50 bit3 确认地下状态，12条完整地上→地下→地上链的中位数为 **1.988937秒**。相邻启动间隔的中位数 **4.205157秒**，符合本局 `2 + 5.25×0.419904 = 4.204496秒`。Reload 缩短装填，不能顺带缩短2秒地下持续时间。

HP0与删除也须分开：HP0后通常还有约1秒退场过程；删除还可能是离开 interest。不能用删除帧直接推死亡、寿命、战利品或天赋触发。

## 优先校准：吸附与 orbit

### 吸附不能只用一个固定半径

采用的吸附候选范围模型为 **`27 × sqrt(R / 40) + Lentil贡献`**，其中 R 为花瓣当前理想轨道半径。范围如何与目标 mob 的半径、候选距离、当前目标和姿态组合，见 [花瓣运动报告](desert-physics.md)。这属于 Desert 轨迹拟合，不是从 tooltip 恢复的原服公式。Lentil 单件 +48 来自当前导出；三件/两件分别贡献144/96，不再乘8，也不是百分比。

机器证据按轨道半径40、65、280、295、370、385分别保留获取与自由状态边界见证。R=65有一处违反公式的精确自由样本，距拟合边界约0.096单位；全部筛选组中偏差超过0.15单位的反例为0。这个结果支持局部模型，不能升级为“零反例、普适精确公式”；隐藏状态、两tick之间碰撞和未覆盖的资格例外仍可能存在。

吸附过程需要分别解释：正常 orbit 目标、进入吸附、持续跟踪同一 mob、目标/条件失效和恢复 orbit。长时间被一只 mob 吸引时，不应每 tick 重新当成第一次获取目标。旧实现的“200距离保留”改为约 **200 ms 的时间保持**；该时间与释放行为是运动模型的一部分，不能把200的数值保留下来却继续使用距离单位。三条释放链的最后保持/首次自由时刻分别夹住193.179–218.318、183.925–209.385、189.695–217.883 ms；按已采用模型重放最大坐标误差约0.040单位。它们约束200 ms附近的计时，不能唯一恢复原服的tick端点、off-by-one顺序或所有替代计时策略。

吸上与脱离时也不是将花瓣位置硬写成 mob 中心或轨道点。可见运动包含弹簧响应和释放后的速度连续性；移动的花朵与 mob 均改变目标点。只比较“某帧距 mob 多近”无法分离吸附范围、轨道相位、簇内偏移和弹簧滞后。

[长期接触对照](desert-prolonged-attraction.md)中，原Petal-Attraction的一颗活Bone连续809.390ms贴着同一Dummy绕约2.534圈；24步中心弹簧与径向推出回放的最大误差为0.005686单位。200ms不是总吸附寿命上限：正常目标仍合格时可以继续吸附。该花瓣后来先收到HP0和退场标记，随后才漂离，不能把死亡漂移当成活体超时。

末段 Third Eye 窗口同时发生攻击半径 +90 和 Lentil 三件→两件；临时 Yucca 窗口也减少 Lentil。拟合按装备增量和服务器 tick 划窗口，不能把全部变化归为吸附强度变化。投射物、穿戴物、防御花瓣、其他 flower 等例外必须保留。

### orbit 是共享角目标加物理弹簧

攻击姿态基础半径校准为 **130**；Reach1–3再加150，Mythic Third Eye再加90；Light额外+15、Bur额外+10是本次观察 rarity 的运动拟合。其他 rarity 直接沿用 Light/Bur 额外距离属于明确外推。中立、防御和固定布局不能无条件套这套攻击半径。

共享 orbit 角负责产生每槽与每颗复制品的目标，物理花瓣再由弹簧追踪目标。中立/防御→攻击切换、花朵平移、Dust展开、吸附和释放都应经过连续积分；直接把实体摆到理想圆上，会消除录像里可测的滞后和过冲。

当前运动拟合保留的弹簧参数如下；速度单位为世界单位/ms，位置单位为世界单位，dt使用原生毫秒：

| 项目 | 拟合值/顺序 |
| --- | --- |
| acceleration | 0.007 |
| 距离平方除数 | 900 |
| 距离因子夹取 | 0.01–5 |
| 每毫秒阻尼 | 0.992 |
| drag scale | 125 |
| 花朵坐标端点 | 当前tick |
| orbit角端点 | 下一相位 |

完整积分式、目标切换顺序和筛选条件以运动专项为准。这些是服务器轨迹拟合，不能只将某个常数抄入不同单位或更新顺序的实现。348,512个样本可归为自由轨道、8,648个为唯一mob目标；另保留71个free/mob歧义、39个mob歧义和985个unknown。饱和弹簧只确定力方向，不唯一确定目标距离，因此不能把所有贴近共线mob的帧强制判为某一目标。

本局没有 Rotation、Duplicator、Summoner，也没有实际使用 Faster。原客户端 f1976 将0～1旋转设置乘255后写入输入；默认字节为255。结合有效维基与无Cog轨迹，采用：

```text
rotation multiplier = 0.3 + 0.7 × rotationByte / 255
```

字节0仍保留30%正常转速，即约0.75 rad/s；字节255为约2.5 rad/s。已解的28,296条去重完整输入中有135条0、28,133条255，另28条为一次上升过程。214.087秒的换装同时恢复0，218.818–219.800秒逐步升至255；仅凭帧不能确定具体按键或声称观察到聊天命令。

Cog 的1rad离散目标仍须经过物理弹簧。它与旋转设置共同影响轨迹；不能因花瓣忽快忽慢便把差异全拟合成弹簧常数。

实际host还会从规则包覆盖C++默认参数，本轮同步将其中的攻击半径110改为130。模拟/发布节奏从早期50/100ms改为固定30/30ms，作为接近Desert原生28.650ms中位间隔的本地近似，仍标为`LOCAL-CHOICE`。原服可变调度尚未恢复，观测轨迹测试仍逐步采用原生dt。详见 [运行配置说明](desert-physics.md#实际运行配置也必须使用校准值)。

## 其他机制与实现含义

本局关键天赋包括完整 Reload1–6（装填倍率 **0.419904**）、Reach1–3（攻击距离+150）、Medic1（治疗加成+15%），以及 Health、Inventory、Second Chance、Magnetism。天赋状态 field25 按 little-endian bit index 解读，不能把同数字的 petal id 与 talent id 当作同一机制。

防御组合的四件Ultra Yucca与一件Mythic Yucca，理论基础回血 **4334.745117 HP/s**；四件Mythic Basil与Medic1加算至约2.95倍，在正常地上、防御、生效且无减疗时约 **12787.497889 HP/s**。这是当前导出组合的理论值；到达最大HP后的净变化不能独立测出它。按 [Desert-2 修正](desert2-health-shovel.md)，Shovel 销毁 Basil 后其加成失效，但已就绪 Yucca 的防御回血继续；各类装备增益仍需分别处理。

伤害也按来源分流：身体碰撞、投射物、Poison、lightning、Sponge欠伤各有适用规则。Disc只减身体碰撞，Talisman不闪避持续/还款类，Sponge还款不能重新无限延期，Nazar逐实例耗充能。原生计数器、Evade、地下状态、实体及death事件继续通过原client已有显示逻辑，本轮没有新增原client画面。

## 提取器可信边界和仍未完成的识别

原精确handle扫描有98处同tick冲突，全部落在其他完整mob或Scorpion弹体记录内部；涉及20个mob handle，没有已证明的主角或主角花瓣重叠。重新累计后有128个handle/tick状态受影响，其中31个坐标不同。错误会跨tick传播，因此不能只删冲突那一帧。

另有四帧连续位置浮点数被误当成纯geometry full锚点，若直接过滤会漏掉六次有效主角花瓣更新及一次mob更新。修复后先保护全部已校验world-parent mob/petal/projectile full跨度，再校验sparse字段结束、下一header和非重叠关系；纯geometry只能从已建立边界读起。完整例子和真实字节回归见 [旋转输入与记录边界](desert-input.md#轨迹提取的可信边界)。

这仍是有限布局上的观测提取，不是完整世界重放。未知full schema、未支持字段和停止边界还存在；零已证明重叠只说明当前覆盖内未发现，不能保证所有包字节都已正确解释。画面缺口、离开interest、死亡、装填、增量装备与多socket乱序均需分别处理。

以下项目继续保留为未识别或证据有限：

- 各mob在无其他玩家、召唤物、受击、Poo/Bulb干扰时的精确警戒与脱战阈值；本轮不宣称全种类阈值已恢复。
- 未观察rarity或未出现花瓣的运动参数外推，以及Lentil普通破碎/装填时的全部生命周期规则。
- 召唤物完整控制、精确出生偏移、跨换装存续；不能仅由199个出生handle推断所有细节。
- Shovel地下减速常数、Air/Soil视觉小圆点的完整几何关系；当前2秒持续与装填周期有独立证据。
- 所有未知full布局及完整协议重放，以及Petal-Attraction-2的codec。
- 原服可变模拟/发布节奏、负载变化和内部调度；本地固定30ms仅为近似。

## 修改与验证范围

运动模型、mob规则、Stick和输入修复各自在专项报告列出具体实现文件与定向验证。与本总览直接相关的审计入口为：

```sh
python3 tools/recording/audit/desert_input.py
python3 tools/recording/audit/desert_boundary.py
python3 tools/recording/audit/desert_petal.py
python3 tools/recording/audit/desert_mob.py
python3 tools/recording/audit/desert_physics.py
```

审计输出保留sequence、connection、epoch、tick、offset和数值，避免输出认证信息、连接URL或用户名。可选本地pickle缓存只接受本任务从原录像生成的可信文件；正式证据仍是原events及其hash。

本总览已核对视频文件数量/字节、45段实际解码、PTS异常、主世界范围、24种使用花瓣与reserve排除，并交叉检查提取边界。2026-12-06完成本轮最终汇总验证：

| 检查 | 结果 |
| --- | --- |
| `npm run build` | 完整Release构建通过；最后更新的route夹具随后单独重构通过 |
| `ctest --test-dir build/world/native --output-on-failure -j 4` | **24/24通过**，包含Desert物理、既有录像接触、完整会话及跨世界迁移 |
| `npm run test:recording` | **50/50通过** |
| `npm run test:unit` | **21/21通过**；包含原生host的HTTP/WebSocket边界与协议注册表一致性 |
| `npm run test:recorder` | **5/5通过** |
| `npm run catalog:check`、`npm run behaviors:check` | 生成数据与源规则一致；catalog自检通过 |
| 正式`world_host`启动及HTTP health冒烟 | 临时数据库和本机随机端口；确认同一规则hash、攻击半径130、模拟/发布30/30ms，[记录](evidence/desert-host-smoke.json) |
| `git diff --check`及报告本地链接检查 | 通过 |

真实会话回归还检查Scorpion原生type3尾弹的source、附身状态及首次释放：沿用同一尾弹wire handle，发布`attachedSource=0`。这覆盖了允许集遗漏type3会直接中断世界投影的接入问题。Node协议注册表也同步补齐C++已有的`status_labels=54`。

这些检查验证当前代码、规则加载和已采用模型；本轮没有将浏览器实战或完整原服协议重放计作通过项。正式host固定30ms的近似边界，以及各专项列出的未识别机制，仍然适用。

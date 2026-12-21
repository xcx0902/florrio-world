# Ocean / Ocean-2 / Jungle 录像校准与重建修复

2026-12-18 更新：本文保留历史分析；Leech 半径、节距、活体吸附/伤害相位以及 Shell Pearl 碰撞，以后续 [Ocean-3 校准](ocean3-calibration.md) 为准。Jelly Knockback 的换算与证据也见该文。

分析日期：2026-12-04。本文把三份录像、对应 WebSocket 实体记录、原客户端属性/组件和有效英文 wiki 汇合到当前实现。**几何和清晰运动平台可以直接校准；警戒公式、碰撞混入的速度、未出现的 Super 技能不能声称已精确恢复。**

## 取证材料与覆盖范围

三份独立报告保留逐物种、逐花瓣说明；JSON 保存原始 sequence、epoch/tick、完整 handle、关键字节、同帧坐标和测量窗口，可追溯到原记录：

| 录像 | 详细报告 | 测量底稿 | 覆盖 |
| --- | --- | --- | --- |
| Ocean | [Ocean 行为分析](evidence/ocean-behavior-analysis.md) | [原始观察 JSON](evidence/ocean-only-behavior-observations.json) | 6,036 个 world snapshots；全部 10 个视频分段各检查四个时点；含切图前 Garden |
| Ocean-2 | [Ocean-2 行为分析](evidence/ocean-2-behavior-analysis.md) | [完整测量 JSON](evidence/ocean2-only-behavior-measurements.json)、[原生记录夹具](evidence/ocean2-only-native-fixtures.json) | 全记录 10,717 个 world snapshots；实际 Ocean epoch1 / sockets `.65`–`.69` 为 10,272 个；43 张对齐视频画面 |
| Jungle | [Jungle 行为分析](evidence/jungle-behavior-analysis.md) | [完整测量 JSON](evidence/jungle-behavior-analysis.json) | 主连接 1,936 个 snapshots，其中 1,934 个有 field85 单调时钟；检查各视频分段和关键换装/进洞时点 |

Ocean 使用历史 client build `b7216fcfdce20df7d438dec9bec4a7284e66f6f3`；Ocean-2/Jungle 使用 `367f7f58cf1d58cdab9c5375804f83d84adb471f`。恢复连接没有新 hello 时仍须显式选对 build。没有把不同版本、预览世界、连接 epoch 或 handle generation 拼成同一条轨迹。

来源优先级为原 `client.wasm` 提取物、有效英文 wiki、有效中文 wiki，并用录像及实体流校验服务端实际发送的行为。当前属性读取 [mobs.jsonl](../../reference/367f7f58/exports/mobs.jsonl)、[petals.jsonl](../../reference/367f7f58/exports/petals.jsonl)；wiki 使用 `reference/wiki/en` 的当前 Behavior / Function / 数值表，没有采用 history 或非本体条目。未以同级重建项目的常数证明原版行为。

**计时方法：** 新版优先使用快照 field85 的服务器单调毫秒；历史 Ocean 在局部窗口对 tick 与 packet wallTime 拟合，并保留误差。Jungle 有严重接收批处理，录像中约 21 秒的接收间隔可能只对应约 0.423 秒服务器时间。不能把视频时间、CDP 收包时间直接当模拟时间，也没有假定全部录像恒为 25/30 Hz。

**测量口径：** 半径为 wire 世界坐标半径；速度为中心位移/服务器秒。血量 byte 通常归一化到 0–255，不能直接当绝对 HP。entity 首现不等于生成，画面首现不等于进入警戒，状态 byte 不自动证明具体目标身份。已知 full schema 与后续 sparse 能建立局部轨迹；未知布局仍保留为未知，没有宣称完成全部世界重放。

## Mob 几何、速度与攻击

### 尺寸

下列是 Common 基准；部分 Common 数值由多个已见稀有度的尺寸倍率回推。通常倍率为 C/U/R/E/L/M/Ul/S = **1 / 1.2 / 1.5 / 1.9 / 3 / 5 / 8 / 13**，本次未出现的高档不能称为录像实测。

| Mob | Common 半径 | 依据/说明 |
| --- | ---: | --- |
| Shell / Starfish / Crab / Jellyfish / Leech | 40 / 32 / 35 / 50 / 10 | 多稀有度 wire；Leech 头身同半径 |
| Bubble / Sponge | 每个体约 50–75 | 同档存在随机大小；端点、分布和 HP 与大小的关系未完全恢复 |
| Mantis / Wasp / Jungle Ladybug | 40 / 30 / 30 | Jungle wire |
| Leafbug / Golden Leafbug | 50 / 50 | Jungle wire |
| Firefly / Magic Firefly | 25 / 25 | Jungle wire |
| Jungle Centipede 头/身 | 35 / 35 | 正常十节链，每节有独立生命 |
| Baby / Worker / Soldier Termite | 17.5 / 20 / 20 | 洞内 wire |
| Termite Overmind / Mound | 90 / 40 | Overmind 的 Legendary radius270；Mound 是入口 |
| Bush | 已见 C 约 41.07–79.61 | 实现暂用 40–80 区间；不是已恢复的精确分布 |
| Oracle | 70 | Common wire；特殊实体没有普通战斗属性行 |

这些值替换了原先多物种共用的本地半径 30。Bubble/Sponge/Bush 生成时只抽取一次半径，使出生碰撞检查与实际实体一致；均匀抽样仍是本地选择。HP、伤害、护甲继续优先使用原客户端导出，不用血条重猜。

### 运动与攻击状态

| Mob | 记录支持的速度（单位/s） | 当前校准及攻击机制 | 仍未精确确定 |
| --- | --- | --- | --- |
| Bubble | 慢漂约 12.5；Ocean 中位 12.480 | 始终被动；普通身体接触；免疫毒/电、高甲；死亡径向推花/怪，不另造爆炸伤害 | 死亡力半径/强度；Super 生成周期 |
| Sponge | 无持续自主运动 | 始终被动、保持位置；仍有接触伤害/护甲 | 碰撞残差不能用于拟合游走速度 |
| Shell | 脉冲初速约 2,600–3,100，随后快速衰减 | 受伤（包括只损盾）即激怒；追住挑衅者；本地初速3000、约每40ms保留0.72，不再套匀速冲刺 | 旧 Ocean 两次43tick周期约1.8s；新版一个周期约2.23s；版本/环境差异未消除 |
| Starfish mob | 追击约312.5；防御退走约125；空闲无主动游走 | 半血以下防御并锁存至满血；失去目标仍可回血；2026-12-15 按服务器时钟校准为约1/3 maxHP/s，补偿旧客户端的状态旋转 | 精确 Dandelion 层数及 Super+ 抗性；见[后续校准](starfish-calibration.md) |
| Crab | 闲游上包络约87.5；接近/环绕约350；冲刺约825–850 | 环绕/可换向；冲刺锁定当时朝向，约837.5本地速度；不逐帧转向目标 | 完整预备/持续/冷却、环绕半径与换向分布 |
| Jellyfish | 闲游上包络约87.5；追击约125 | 接近后保持距离；身体电伤与主动连锁分开；两者都绕过物理甲/闪避，可由Rubber吸收 | 链周期、搜索半径、理想保持距离、Super禁用波 |
| Leech | 闲游约250；追击约625 | 头+10身，共血共状态；头到达目标表面后用field87连接目标，十身按2r跟随；贴附后每秒结算catalog lifesteal；整链只奖励一次 | 活体触发与脱离规则、第一跳相位 |
| Mantis | 追行约300；pea约600 | 顺序三连：当前点、正向预测、反向预测；约1/3s弹间隔、10/3s首发周期为记录拟合；保持距离 | 精确tick常量、预测时长、保持/开火距离 |
| Wasp | 追行约300；missile约600 | 后置导弹转身释放、后坐力、曲线飞行；Epic起预测；E/L/M周期本地拟合1.4/1.2/1.0s | C/U/R精确周期；弹道幅频/相位、recoil/前摇、保持距离 |
| Leafbug | 自由追行约300 | 中立、高甲，受激怒后追到目标或自己死亡 | 无Poo裸警戒值 |
| Golden Leafbug | 本片仅9对有效位移 | 与普通Leafbug属性相近，但目标离开FoV可脱战，不套永久追踪 | 独立速度/视野阈值 |
| Jungle Ladybug | 本片不足以给干净追击常量 | 中立，受激怒后保持目标至死亡 | 速度与距离函数 |
| Firefly / Magic Firefly | Magic自由行程约361–362；本地362.5暂共用 | 真正身体接触flower/友军才放连锁；C/U普通伤害不激怒，R+可激怒；Uranium/Light Bulb另行挑衅；激怒后保持目标 | 普通版精确速度、正弦幅频、接触放电冷却/链距 |
| Jungle Centipede | head追行约298–300；Common慢行约25 | 正常十节、跟随前节、无毒、分血；杀中段后后链新头追击击杀者 | 精确转弯/追随响应、特殊巨大链概率 |
| Baby / Worker / Soldier Termite | 部分Worker/Soldier有约300平台，洞内多碰撞 | Baby通常被动/破蛋来源可激活，Worker中立、Soldier主动；Psionic按白蚁规则处理 | 共享范围/精确函数、出生来源的目标身份 |
| Termite Overmind | 唯一L样本只能支持“很慢” | 中立、Psionic；不以p95约47直接设官方速度 | 特殊禁用门槛/周期 |
| Bush / Termite Mound | 无自主游走证据 | Bush固定障碍，Super召唤只属wiki；Mound不可伤害，是独立区域入口 | Mound内部完整奖励/超时闭环、Bush召唤精确数量与冷却 |
| Oracle | 可见慢漂，未隔离快速迁移 | 无敌、免疫控制/外部推动、接触无伤害；保持自身漂移 | 慢漂与随机快速迁移的完整计时/速度 |

Ocean 开头的 Rock、Ladybug、Bee、Baby/Worker Ant、Garden Centipede，以及零散 Dandelion，保留独立来源，参见已有 [Garden/Ant Hell 审计](garden-ant-hell-mob-behaviors.md)。不能因为录像名称是 Ocean 而将它们删去，也不从短暂片段重设其全部 AI。

### 警戒距离是有条件的区间

以下为旧 Ocean 同一 tick 的花/怪中心距，前后确有状态切换；它们不是“裸装官方检测半径”：

| Mob | 启动前 → 启动后的中心距 | 当前本地校准 |
| --- | --- | --- |
| U Jellyfish | 801.4 → 791.3 | 800，仅该档拟合 |
| R Jellyfish | 997.4 → 984.7 | 1000，仅该档拟合 |
| U Crab | 780.1 → 742.2；753.4 → 719.3 | 780，宽区间内的暂定值 |
| R Crab | 973.3 → 944.5 | 975，受采样相位影响的暂定近似 |
| U Leech | 1188.7 → 1163.1 | 1200，暂定近似 |
| L Leech | 启动点约1838 / 2082 | 只有启动点，不能构成闭区间 |

Leech暂用警戒拟合为`100 × headRadius`（C/U/R/E/L/M分别1000/1200/1500/1900/3000/5000）；这与U边界及更大稀有度的启动距离相容，但不是闭区间测量，也不是官方全档公式。Super以上无直接边界样本。Leech录像审计见[Ocean-2证据](evidence/leech-ocean2-attachment.json)：有五个socket记录field87指向花朵、中心距为头半径+花朵半径、朝向随目标改变；首次观察到链接时整链同时为死亡状态，所以不能把它当作独立活体吸附时序证据。

Jungle 与 Ocean-2 的旅行装有 **Ultra Poo**：原客户端减少比例 `0.86651611328125`，剩余倍率为 **0.13348388671875**。Poo被毁/重装、攻击花瓣远程挑衅、其他flower/友军、怪体积、索敌扫描相位和高速Bubble旅行都影响启动点。Antennae只改变视野，不能当警戒加成。

本轮只给有证据的物种/档位增加本地参数，未外推统一稀有度公式。自然警戒、受击激怒、保留已选目标、FoV脱战是不同条件；尤其Shell/Leafbug/Jungle Ladybug/R+Firefly不能统一被距离超时截断，Golden Leafbug仍可离开视野脱战。

## 关键攻击、伤害与原生协议修复

### Shell、Starfish、Jellyfish

Shell 的盾从初始最大HP独立建立，损盾也能激怒。Ocean-2 `tick526145..526165` 本体一直为 **82/255**，盾从 **2→13**：因此去掉“本体必须满血才回盾”的条件。这与当前wiki措辞有差异，证据原样保留；约5% maxHP/s为近似率，5s无伤延迟仍本地选择。普通Pearl是原生type8的落地静止实体，单颗连续3.067s仅移约0.08，观察寿命下限5.970s；当前4s放置/12s寿命只是fallback。未实现/未验证Super专用的发射与收回循环。

Starfish 的状态反例很明确：旧Ocean Mythic在HP126后进入防御，下一步已129却仍为state3；直到255才切回state1。修复锁存而非每帧判断`hp<50%`。2026-12-15 的[后续校准](starfish-calibration.md)复核 Ocean-2 同帧 field85：两段无减疗回血均约1/3 maxHP/s，现替代此前暂用的wiki40%。旧录像客户端还会叠加攻击+5、防御-2 rad/s；当前客户端删除了该动画，现由服务端合成朝向。

Jellyfish 原导出为 Common **contact `damage_lightning=25`**、独立链 **`lightning=7` / `bounces=2`**；Mythic分别6075、1701、12。原实现仅看普通damage会漏掉身体电伤。修复接触的电伤类型、独立链属性及Rubber结算：Rubber按自己的剩余HP吸电，超出部分才进flower；电伤不受Root/Bone物理甲或闪避减免。Rubber额外碰撞击退在petal毁坏/重装时仍有效，保留PvP及undead例外。

### Mantis、Wasp 与 Firefly

Jungle Ultra Mantis首发间隔 **3.348 / 3.327 / 3.313s**，组内约 **0.271–0.426s**。修复同tick三向散射为顺序三连，取1/3s间隔、10/3s周期作为拟合。pea读取正确的`mantis_pea_damage/health`，Common分别2/2.5，命中叠加`4×3^r`减甲，每份10s独立过期；负护甲增加后续物理伤害。Bur使用最强不自叠、3s独立规则，避免混成Mantis的可叠层效果。

Wasp按真实原生生命周期生成背部mounted导弹，释放时沿用handle。飞行有曲线与反冲，Epic预测、L/M更快；重新装填约0.55s是本地时序。实测type6/7自由飞行的中位分别 **600.013 / 599.338**。曲线幅频、预测时长和反冲强度继续标本地值，不能因轨迹看起来弯就称精确恢复。

Firefly不再远距离周期放电，也不因普通petal碰撞立即触发身体接触链。仅flower/友方mob身体接触放电；普通C/U受伤、R+受伤、Uranium及Light Bulb分别走正确挑衅门。修复实际radiation路径使用`DamageKind::poison + cause="radiation"`时未被识别的情况。

### Leech 共血、蜈蚣断链与 Oracle

Ocean-2识别30头+300身，完整链每头10身；同快照 **1,990对**头/身血条全部相等。实现将伤害及poison/slow/shock等归一到head，head积分一次后镜像给身体；多段仍可各承接一次闪电，伤害汇入同一血池，不把不同身体命中去重成一击。整链只结算一次死亡/XP/loot。吸血读取独立catalog属性Common7、U21、R63、E189、L567、M1701，每1s一次，第一跳等待1s仍是本地选择。

Jungle Centipede恰好相反：通常头+9身，每段分血。断中段时仅直接后继解除前节引用，并把死亡段的有效击杀flower交给新头；验证击杀者life防止旧生命误指向重生者，后续身体仍串在新头后。新增双玩家回归，旧目标A在旁、远处B击杀中段，新头朝B追击而非A。

Oracle raw中的`invulnerable`先前被merge白名单丢掉。现保留该属性，并给Oracle投射明确的控制免疫、外力不可动和零接触伤害规则。伤害门直接读catalog，不依赖AI是否初始化；Web/Electric Web/Lightning不会给它状态或消耗连锁跳数，碰撞/外部knockback不推移，自主漂移仍继续。原导出没有普通战斗rarity行，不编造一张HP/伤害表来补NPC。

### 原 client 直接显示

| 实体/字段 | 已确认的原生意义 | 接入方式 |
| --- | --- | --- |
| projectile type6 / 7 / 8 | Mantis pea / Wasp missile / Shell Pearl | 使用原生弹体full mask`0x4ea`，当前type单字节时43bytes；不冒充玩家花瓣 |
| field43 / field44 | source(owner) / attachment | Wasp mounted后置`−47/30×mobRadius`，radius`11/30×mobRadius`，朝后；释放清44，保留source与handle |
| mask bit23 / sparse field87 | 前节component，固定u32 little-endian实体引用 | head为0，body指向上一节；可见尾节时补齐前节链；新头及时清引用 |
| mask bit8 / sparse field35 | 动画状态组件的存在也用于识别Leech头部 | 仅head安装；body初始和后续更新均不发该字段，即使值为0也不能发送 |

原Wasm `f1968/f1434/f1429`及Leech draw `f6380`建立field87语义；Leech renderer直接沿前节绘线。浏览器验证未设置Leech owner43仍能完整绘制，不能用owner替代前节链接。

后续头部显示修复：Ocean-2的head/body full mask分别为`0x80556a`/`0x80546a`，相差的`0x100`安装动画状态组件。`f1431`会设置`entity+58`的bit0，`f6380`沿前节链寻找该标记，再由`f1636`绘制头部双颚。此前通用mob投影给每节body也安装了状态组件，导致头部识别错误。现排除body的初始及增量动画字段；原客户端回归增加“仅head带标记”和实际头部位置的双颚绘制断言，修复前复现失败、修复后通过，相关原生`world_wire`/`world_world_session`测试2/2通过。验证产物在`reports/local/leech-head`。

[原客户端回归脚本](../../tools/client/ocean-jungle-test.mjs) 通过guest/Ready及普通WebSocket进入开发fixture，检查Wasm组件、实际Canvas绘图及像素：type6绿色pea、type7 free/mounted两枚黑三角、type8浅色Pearl，Leech内外线各串11节点。没有写Wasm内存、私有handler或新增client绘图；fixture固定实体只验证协议→画面，不证明攻击时序。

## Petal 机制核对

先按owner确认主角，再区分当前与备用两套field22；不能把20个描述符当同时装备。Ocean-2/Jungle旅行为Mythic Bubble/Powder/Root/Disc、Ultra Poo/Cog/Antennae；战斗为9 Ultra Triangle+Mythic Faster，后续8 Triangle+Mythic Dandelion+Faster。Ocean旧录像的Light/Wing/Sand/Leaf等另保留归属，旁人库存不用于解释主角伤害。

| Petal | 校准结论与当前处理 |
| --- | --- |
| Bubble | 防御触发，按petal相对flower位置的反方向推动；邻近可合成、对侧可抵消；M为reload0.75s、activation0.2s，两段分开。精确推力未在混合旅行装中隔离，本轮不重猜。 |
| Poo | Ultra剩余警戒倍率0.13348388671875；只在当前装备且alive时生效，取最强不自叠；受击激怒与保留已有目标独立。审计未发现需额外改动。 |
| Powder | M为+150%即总2.5倍，最高容忍Epic；Ul为+175%/Legendary；受伤或靠近更高档mob破坏，不能自叠。近敌距离仍本地600。 |
| Root | 每2s一层、最多10层，移动不阻止；M每层607.5；物理命中先按现有甲结算，再扣层；不减电伤。修复Reload天赋改变时错误缩放其叠甲时钟。 |
| Triangle | 按已装备同档槽数，重装不减N，Duplicator实体不加N；Ul单颗`3645+2916×(N−1)`，9颗26973/个，8颗24057/个；Eternal/Unique另按Super计。既有实现通过核对。 |
| Faster / Cog | Faster加算轨道rad/s，M+1.5，与talent同算；不增flower移动速度。Cog按累计角进度每次1rad跳动，不能简单全程乘0或按tick乱转。 |
| Disc | M碰撞伤害减幅0.43213075399398804；仅mob/flower身体碰撞，不减敌方petal/projectile；穿戴部件且不自叠。既有实现核对正确。 |
| Antennae | Ul额外视野1.8571429252624512，总约2.85714；与同名talent取更强，不叠；穿戴不占普通轨道实体位置。既有实现核对正确。 |
| Starfish petal | **修复：仅owner HP<75%时治疗，重装中仍治疗。** 按装备槽每份效果结算，避免只遍历活sprite导致停疗，避免与通用heal aura重复。Ul约947/s以导出为准。 |
| Yucca | 防御持续治疗、毁坏重装仍有效；保留既有装备槽处理，与Starfish一起避免通用aura重复。 |
| Dandelion | M每槽2份，Ul起3份；每次20%减疗、30s独立期限。wiki“6次全抑”与线性5层边界及Super耐性未隔离，不以effects byte猜层数。 |
| Bur | M每击减甲364.5，3s；同类取最强不叠，和Mantis可叠10s减甲区分；允许负甲。 |
| Rubber | 电伤由自身剩余HP吸收，溢出进flower；毁坏重装时仍有额外碰撞击退；见上文。 |
| Web / Electric Web | 发射后地面patch、按双方档位减速，不等于贴身aura；普通Web约10s；Shell/Spider类免疫；现在另排除Oracle。 |
| Lightning | 接触触发、自毁、瞬时连锁和停速；Leech不同身体可分别承接链但共血，不能错误按head去重；次数/伤害读导出。 |
| Light / Sand / Dust | 一槽多实体：Light分开轨道、Sand四粒方阵、Dust通常三颗且姿态布局不同；不能按full记录数多算装备槽。 |
| Wing / Orange | Wing攻击周期越过普通轨道后返回，Orange同槽三部分自转且防御无接触；具体摆幅/周期未从本次完全隔离，保留既有带标记近似。 |
| Leaf / Magnet / Yin Yang / Bone / Coin | 按报告对应当前wiki核对：持续治疗、活体拾取增益、奇偶反转与分层、物理承击后剩余甲减半、普通高伤接触。没有因为出现其sprite就给主角补额外能力。 |
| Rice / Lentil | Rice的0.05s reload不可由Reload talent再降；Lentil增加适用petal的吸引距离，不能套到弹体/穿戴/PvP。仅短暂换装，不能称时序实测完成。 |

三份JSON还保存旁人/预览世界的其他petal清单。没有足够隔离命中、owner与激活时刻的对象，只确认出现与schema，不声称每一项特殊效果都已从本次录像独立测量。上述既有机制经过源码/导出/wiki核对；本轮新改动集中于证据能明确否定现状的行为。

## 实现位置与验证

主要改动位于 [mob_ai.cpp](../../server/world/mob_ai.cpp)、[combat.cpp](../../server/world/combat.cpp)、[world_instance.cpp](../../server/world/world_instance.cpp)、[spatial_constraints.cpp](../../server/world/spatial_constraints.cpp)、[status_effects.hpp](../../server/world/status_effects.hpp)、[petal_abilities.cpp](../../server/world/petal_abilities.cpp)。生成源在 [raw behaviors](../../data/behaviors/raw/mobs.json)、[merge.py](../../tools/behaviors/merge.py)、[catalog generator](../../tools/catalog/generate.py)，已同步生成产物。

原生投影在 [combat_projection.hpp](../../server/wire/combat_projection.hpp)、[session.cpp](../../server/app/session.cpp)；录像解码在 [entities.py](../../tools/recording/entities.py)。新增真实字节夹具包括Jungle pea/挂载与释放的Wasp、Ocean-2 Pearl/Leech，不保留认证消息。

Leech修复使用原有field87 predecessor显示组件：头部链接目标时，原客户端的Leech路径仍在花朵之前终止；十个身体按前节各隔两倍半径。开发fixture `recorded-leech` 通过正常WebSocket观察活体追击后的连接和原生双颚/线条，不改写Wasm或添加客户端绘图。

新增/扩展回归：

- [ocean_jungle_behavior_test.cpp](../../tests/native/ocean_jungle_behavior_test.cpp)：Leech共享HP/毒积分/奖励、尾节Web与Lightning、多节链伤害、表面吸附/共血吸血/移动目标跟随、稀有度警戒和Poo触发，Shell盾与Pearl，Starfish防御锁存，Jelly/Rubber电伤，Bur/Mantis减甲，移动目标Mantis两轮顺序三连、Common/Epic Wasp挂载释放与预测、Bubble死亡力、毁坏Rubber碰撞加成。
- [behavior_test.cpp](../../tests/native/behavior_test.cpp)：Oracle真实接触/毒/地面Web/连锁/外推免疫且自主漂移，双玩家蜈蚣断链改追击杀者。
- [petal_recording_test.cpp](../../tests/native/petal_recording_test.cpp)：Starfish75%边界及毁坏重装治疗，Root跨Reload天赋的两秒边界。
- [wire_test.cpp](../../tests/native/wire_test.cpp)、[world_session_test.cpp](../../tests/native/world_session_test.cpp)、[versions_test.py](../../tests/recording/versions_test.py)：原生type6/7/8、attachment44、segment87固定u32及真实记录边界。
- 原客户端浏览器回归如上；输出在本地`reports/local/ocean-jungle/summary.json`与`original-ocean-jungle.png`。

可复核命令：`npm run catalog:check`、`npm run behaviors:check`、`npm run test:recording`、`npm run test:unit`、`cmake --build build/world/native --parallel 4`、`ctest --test-dir build/world/native --output-on-failure`、`node tools/client/ocean-jungle-test.mjs`。

最终验证结果（2026-12-04）：

| 检查 | 结果 |
| --- | --- |
| 完整原生构建 | 通过 |
| 原生 CTest | **21/21 通过**，最终完整运行 38.25s |
| 录像解码及真实字节夹具 | **35/35 通过** |
| JavaScript 单元测试 | **21/21 通过** |
| catalog / behaviors 生成一致性 | 均通过 |
| 原客户端参考文件校验 | **289 个文件通过** |
| 原客户端浏览器回归 | **passed**；`errors=[]`、`external=[]`，包含实际 Canvas 绘制断言 |
| `git diff --check` | 通过 |

蜈蚣断链后会正确追击击杀者，改变拥挤测试场景最终的接触排列；该场景把停止驱动后的碰撞松弛观察窗从1s延至2s，仍保留原有`1e-3`重叠容差。未通过放宽几何容差消除失败。

## 未决项与后续测量边界

1. **通用警戒/脱战公式：部分回答。** 已有条件距离区间与Poo精确缩放，缺同档裸装、唯一目标、慢速跨边界实验。没有将首次出现或带Poo距离当官方范围。
2. **主要移动/攻击类型：已回答；精确动力学：部分回答。** 有清晰速度平台、三连/挂载/脉冲/持续冲刺区别；Crab全周期、Wasp曲线幅频、预测/recoil、mob保持距离仍近似。
3. **Shell：部分回答。** 盾与Pearl实体已有实帧闭环；回盾延迟、Pearl周期/寿命/数量，以及Super发射回收未恢复。旧/新版冲刺周期差异原样保留。
4. **Starfish治疗：状态机已回答，速率差异未解决。** 未用不完整debuff覆盖wiki40%/s，也不强称所有rarity固定5或6颗Dandelion全抑。
5. **Leech：拓扑/共血/表面附着几何/每秒lifesteal已回答；活体录制触发、脱离和首跳相位未解决。** 警戒100×半径是有边界支持的本地跨档拟合；外部身体推力比例仍本地。
6. **白蚁/特殊实体：规则已核对，完整独立区域与Super技能仍部分回答。** Psionic半径/分摊、Overmind禁用、Mound内部清空奖励与超时需要专门片段。Oracle快速迁移和菜单服务不由本轮战斗修复冒充完成。
7. **随机大小与petal细节：部分回答。** 不能证明Bubble/Sponge/Bush的精确抽样分布及HP函数；Bubble冲量、Wing/Orange轨道、Powder近敌阈值、Lightning链距、Cog具体停顿仍带本地标记。

所有这些边界同时保留在细分报告和raw unknowns中。回归通过表示当前实现满足已编码的规则与夹具，不表示上述未知参数已经恢复成官方服务端源码常量。

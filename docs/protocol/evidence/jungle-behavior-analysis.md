# Jungle 录像、原生实体帧与本地 wiki 对照（2026-12-04）

本报告只覆盖 `data/local/recording/Jungle`。实测轨迹、原生弹体与分节引用见同目录的 [机器可读证据](jungle-behavior-analysis.json)，真实脱敏实体片段见 `tests/recording/fixtures/jungle-native-projectile-records.json`。它们不包含完整 WebSocket 消息、登录帧、账号信息或鉴权字段。

## 来源、覆盖与证据等级

- 录像长度 296,518 ms；`events.ndjson` SHA-256：`91ea7d2fc9331c308a36a9f97aeff7ba6cf332d0de710afd0bd57a5f9c2a942c`。
- 资源/guest hello 对应当前 client build `367f7f58cf1d58cdab9c5375804f83d84adb471f`。恢复连接有些没有新的 hello，因此分析显式选择此 build；不把自动版本选择失败解释为该连接没有实体。
- 主游戏连接 `page:36285.36`，1,936 个世界快照。仅沿已验证边界和已知布局恢复 87,183 条记录：6,656 full、80,527 sparse；其中 1,934 个快照带服务器单调时钟 field 85。
- 识别 1,341 个 mob `(epoch, handle)`，767 个原生 mob 弹体 `(epoch, handle)`。这不是所有生成、攻击、死亡事件的完整流水：未知 sparse field 或 full layout 会中断该路径。
- 仍未知 full masks：`0x20147a`、`0x4000062`、`0x846a`。不假定未知 payload 长度为零，也不把失败路径之后的字节盲解为连续轨迹。
- 证据优先级：原 client 提取物确定协议与原生显示入口；录像/帧确定本次实际发生；未标注过时或非本体的本地英文 wiki 确定规则。Wiki 中的策略、历史与带 cleanup 标记的叙述不单独作为数值真值。

本报告把“可复核帧事实”“由轨迹拟合出的近似参数”“仅 wiki 支持的规则”和“未知”分开。尤其，原 client 的 renderer 能证明使用哪种原生显示逻辑，不能证明服务器 AI 的全部数值。

## 时间轴与装备条件

Canvas 由 11 段组成，第一段是登录界面；其余段起点相对于录像开始依次约为 5.09、35.91、66.29、96.79、127.35、157.78、188.31、218.80、249.47、279.93 秒。逐段检查画面，包含如下阶段：

| 录像时间 | 画面/帧交叉确认 |
| --- | --- |
| 21–25 s | 主角初始 Starfish、Leaf、Wing、Web 配装。 |
| 25–98 s | Bubble/Cog/Disc/Antennae/Root/Poo/Powder 旅行配装；约 68 s 可见 Golden Leafbug；紫色 Jungle Centipede 可见。 |
| 约 99–145 s | 九个 Ultra Triangle + Mythic Faster 的战斗配装；约 104 s 进入 Termite Mound，约 145 s 离开。洞内有 Worker/Soldier/Baby Termite 与 Legendary Overmind。 |
| 175–178 s | 短暂换装 Rice、Light、Dust、Sand、Bur、Lentil、Yucca；这些有主角 owner join，不能统一归为旁人。 |
| 约 175–202 s | 又出现 Web、Leaf、Starfish、Wing 的恢复/控制配装。 |
| 后段 | 旅行与 Triangle 配装切换，Leafbug/Mantis/Wasp 等追行；约 288 s 被 Leafbug 击杀，随后镜头/其他实体继续存在。 |

主角 flower handle 为 `6621125`：其坐标更新在 1,040 个快照与 camera 字段 62/68 精确相同，且开局主角 petal owner 指向它。该判断比“离相机最近的玩家”可靠。

主角经 full descriptor 确认的旅行装备是 **Mythic Bubble（13/5）、Ultra Cog（98/6）、Mythic Root（65/5）、Ultra Poo（52/6）、Mythic Powder（47/5）**。Antennae 与 Disc 在录像装备栏可见，但穿戴/光环类不必有普通轨道 petal 的 full 记录。不能把“没在 `0x46e` 扫到”当成未装备。

## 出现的 mob 与几何参数

C/U/R/E/L/M/Ul 分别指 Common/Unusual/Rare/Epic/Legendary/Mythic/Ultra。计数是主连接已恢复且有合法 descriptor 的不同 `(epoch, handle)`，包括离开视野后重新看到的同一实体去重；不是生成概率样本。

| mob（原生 ID） | 已恢复实体 | 实际出现稀有度 | 对应 Common 基准半径 | 攻击/状态关键点 |
| --- | ---: | --- | ---: | --- |
| Jungle Centipede head/body（14/15） | 24 / 218 | C、R、E、L、M、Ul | 35 / 35 | 头追击，身体按前节引用跟随；身体接触伤害，无毒。 |
| Jungle Ladybug（19） | 132 | C–Ul | 30 | 中立，受伤/挑衅后追击。 |
| Leafbug（43） | 173 | C–Ul | 50 | 中立，高护甲；激怒后持续追到目标或自己死亡。 |
| Mantis（44） | 245 | C–Ul | 40 | 接触伤害、顺序三连 pea、叠加减甲。 |
| Baby Termite（45） | 9 | E、L | 17.5 | 通常被动；来自破蛋或特定挑衅时追击；Psionic Connection。 |
| Worker Termite（46） | 17 | R、E、L | 20 | 中立、接触伤害、Psionic Connection。 |
| Soldier Termite（47） | 24 | U、R、E、L | 20 | 主动警戒、接触伤害、Psionic Connection。 |
| Termite Overmind（48） | 1 | L | 90（L 实测 270） | 很慢，中立，接触伤害与 Psionic Connection。 |
| Termite Mound（49） | 13 | U、E、L、M | 40 | 不可伤害的入口，不是有战斗血量的普通 mob。 |
| Bush（51） | 135 | C–Ul | 每实体变化 | 固定型障碍、接触伤害；Super+ 受伤召唤。 |
| Firefly（54） | 97 | C–Ul | 25 | 接触才释放连锁闪电；稀有度决定普通受伤是否激怒。 |
| Wasp（56） | 226 | C–Ul | 30 | 接触伤害、后置挂载导弹、转身发射、后坐力、曲线弹道。 |
| Magic Firefly（65） | 22 | C、U、M | 25 | 与 Firefly 相同战斗属性；本次确实存在蓝色变种。 |
| Golden Leafbug（73） | 3 | R、L、M | 50 | 中立，高护甲；wiki 的脱战条件与普通 Leafbug 不同。 |
| Target Dummy（57） | 2 | L、M | 专用尺寸 | 地图标记/靶，不归入自然 mob 警戒速度统计。 |

已见普通 mob 的半径倍率为 `[1, 1.2, 1.5, 1.9, 3, 5, 8]`。例如 Mantis 为 `[40,48,60,76,120,200,320]`，Wasp 为 `[30,36,45,57,90,150,240]`，Leafbug 为 `[50,60,75,95,150,250,400]`。这是传给原 client 的几何半径，不是视觉贴图包围盒。

Bush C 的样本半径范围约 41.07–79.61；跨稀有度后可见一致的随机尺寸现象。样本不能单独证明随机分布的确切端点或 HP 与半径的函数。Bush 有低速坐标漂移（碰撞/数值更新等），不能据此赋予主动游走速度。

### Wiki 基础战斗数值

以下为合法当前页面中的 Common 行，方便检验 catalog 基础值；不是从压缩生命值 byte 反推出的绝对 HP。生命值 sparse/full 通常是显示归一化值，没有已知最大 HP 就不能倒推 damage。详细倍率与高稀有度应读原表，勿用一条全局倍数覆盖所有 mob。

| mob | Common HP | 接触伤害 | 额外攻击 |
| --- | ---: | ---: | --- |
| Jungle Centipede 每节 | 25 | 10 | 无毒、十节常规链。 |
| Jungle Ladybug | 85 | 10 | 无远程攻击。 |
| Leafbug / Golden Leafbug | 50 | 30 | 额外高护甲（表内 C 11、U 32、R 97、E 292、L 875、M 2624、Ul 7873）。 |
| Mantis | 100 | 20 | Pea HP `2.5 × 5^r`、damage `2 × 3^r`、armor debuff `−4 × 3^r`，10 s。 |
| Baby Termite | 25 | 10 | Psionic Connection。 |
| Worker Termite | 60 | 10 | Psionic Connection。 |
| Soldier Termite | 100 | 10 | Psionic Connection。 |
| Termite Overmind | 500 | 10 | Psionic Connection。 |
| Bush | 25–50 | 10 | Super+ 受伤召唤 Ultra Jungle mobs。 |
| Firefly / Magic Firefly | 40 | 5 | Lightning `13 × 3^r`，bounce count `5+r`（本片 C–Ul 范围）。 |
| Wasp | 60 | 50 | Missile HP `5 × 5^r`、damage `10 × 3^r`。 |
| Termite Mound | 不可伤害 | 无 | 碰到后进入独立区域。 |

普通基础护甲在 Mantis、Baby Termite、Overmind 等细表中可见 `0.8 × 3^r`，页面顶部 infobox 可能显示四舍五入整数；生成器应保留细表的精度。Golden Leafbug 的稀有 XP 与普通版不同，不应因战斗属性相同而复制所有字段。

## 速度实测与不可直接测量的参数

速度计算采用同一快照的 **服务器 field 85 单调毫秒**，世界坐标中心位移除以时间差；仅取相邻坐标更新间隔 60–300 ms。CDP `relativeMs` 仅用于定位录像，不用于除法。本次存在明显客户端接收批处理：如 seq35953 与 seq37587 录像时间相差约 21 s，服务器单调时钟只前进约 0.423 s；使用录像时间会严重低估速度。

下表选择完整数据中较连续的行进平台，不把全程混合中位数当成 chase speed：

| mob | 证据（epoch=1） | 有效位移对 | 平台中位数（单位/s） | 结论 |
| --- | --- | ---: | ---: | --- |
| Mythic Wasp | handle9110411，seq31667–32025 | 11 | 299.297 | 无遮挡追行约 300；较大值可能有碰撞/后坐力。 |
| Mythic Mantis | handle6498861，seq34657–34976 | 16 | 299.266 | 稳定约 300；进入射程后的停留不能当 idle 常量。 |
| Mythic Leafbug | handle5613399，seq34992–35921 | 14 | 298.691 | 追行约 300；全程含停顿/被挡，混合中位数会明显偏低。 |
| Mythic Magic Firefly | handle2963950，seq32782–33232 | 16 | 361.049 | 曲线轨迹的瞬时行程速度约 360；不能据此无证拆成轴向速度和摆动幅频。 |
| Mantis pea（type6） | 排除挂载段，2,414 对 | 2,414 | 600.013 | p25=599.994、p75=602.434，支持弹体约 600。 |
| Wasp missile（type7） | 排除挂载段，2,507 对 | 2,507 | 599.338 | p25=597.789、p75=600.444，支持弹体约 600。 |

Jungle Centipede 某 Mythic head 的长窗口中位数约 297.9，也支持激怒行进约 300；静态或缓行 C 头有约 25 的平台。Overmind 仅 1 个 L 样本、15 对位移，p95 约 47，受墙与停顿影响，只能支持“很慢”，不能精确设成 47。Golden Leafbug 仅 9 对位移，不足以确定 chase speed。Worker/Soldier 短段出现约 300 的移动，但洞内碰撞太多，不据其混合分位数精调。

Mantis 缓行常见约 60–90、Wasp 约 40–100，均混入加速、转向、停留与碰撞，没有足够干净的长窗口来确定唯一 idle 常量。Firefly 普通版也有 360 附近片段，但不能把所有低速片段当被动态、所有高速片段当攻击态。

### 警戒半径与追踪范围

这份录像不能可靠给出裸装绝对警戒半径，原因是可核验的实际装备条件：

1. **Ultra Poo 降低警戒范围 86.7%，只在 alive 时生效且不叠加**。Poo 破坏和重装可在玩家位置变化很小时改变附近 mob 是否锁定，不能把状态突变距离当默认半径。
2. 主角 **Mythic Powder** 增速 150%，最大允许 mob rarity 是 Epic，遇更高稀有度 mob 靠近或受到伤害即毁。不要误套 Ultra Powder 的 +175% / Legendary 阈值。
3. 视野由 Antennae、相机缩放与区域切换影响；“首次进入实体流/画面”是可见性边界，不是警戒边界。
4. 画面和实体流有其他玩家、友军、攻击、Uranium 等挑衅源；某 mob 接近相机不证明其目标是主角。
5. byte `mobState`/sparse field35 已恢复，但尚无足够原 client 源码依据把它直接等同于 aggro/attack 状态 enum。

因此，警戒半径、失去目标距离、持续追踪条件应分字段建模。Wiki 明确支持 Soldier Termite 的警戒半径小于 Beetle，但不给本次可证的绝对单位值。Leafbug/Jungle Ladybug 的受伤追击不应套所有主动怪通用的距离超时；Golden Leafbug 页面又明确允许目标离开其视野后脱战。

## 原生弹体协议、攻击时序与机制

### 原生类型和挂载生命周期

`f1968` 对 mask bit7 (`0x80`) 安装 `f1218`；component 指针在 entity+88。`f1434` 先读取 transform，再读弹体 flags byte 和 varuint type，然后读取 owner/attached 引用。这来自：

- `reference/367f7f58/evidence/client-update/agent-wire-new-full-installer-f1968.wat`；
- `reference/367f7f58/evidence/client-update/agent-wire-new-world-f1434.wat.gz` 函数内约 6983、7028、7035–7304 行；
- 同批原 `new.wat.gz` 的 `f1218`/`f1450`。Renderer 根据该 type 选择原生对象绘制，不需要增加客户端图层。

本片实际 full mask `0x4ea`：

```
u32 handle, u8 header, u32 componentMask,
u8 radiusFlags, f32 radius,
u8[3] health, u8[2] style,
f32 x, u32 parent, f32 y, u16 angle,
u8 projectileFlags, varuint projectileType,
u32 petalOwner, u32 attachedSource
```

本片 type6/type7 的 type varuint 均为 1 byte，完整记录 43 bytes。真实 fixture 还保留下一实体 header，验证结束偏移不会吃进下一实体。

| 实体证据 | 原生 type | owner join | 几何/状态 |
| --- | ---: | --- | --- |
| Mantis pea5249847，seq3436/tick544673/offset350 | 6 | owner9437259 是 Common Mantis44/0 | radius7；世界坐标；attachedSource0。 |
| Wasp missile4960073，seq3213/tick544628/offset1032 | 7 | owner3421595 是 Unusual Wasp56/1 | radius13.2；局部 x−56.4、y0、angle32767；attachedSource=owner。 |
| 同一 Wasp missile，seq3436/tick544673/offset795 | 7，沿用实体 | owner不变 | sparse29/31/32 更新为世界位置/角度，field44=0，未更换 handle。 |

Wasp 挂载导弹的半径约 `0.3666667 × mobRadius`，后置局部 x 约 `−1.5666667 × mobRadius`。本次 Wasp M/R/U 等多稀有度一致；Mantis pea 半径为 `7 × rarityRadiusScale`。这些是原 client 所收几何，优于另造 Missile petal 冒充敌弹。

重扫后独立弹体 type6=241、type7=526，部分 source mob 在可见路径开始前已存在而未恢复 descriptor；只对确有 source descriptor 的记录做语义 join，不能给未知 owner 自动补一个 mob 类型。

### Mantis 三连

[英文 Mantis](../../../reference/wiki/en/mobs/Mantis.md)明确描述依次发射三颗：第一发瞄准当前目标位置、第二发预测目标正向运动、第三发预测反向运动。静止目标三发同向。这是有时间间隔的三连，不能实现为同一 tick 三向扇形。

Ultra Mantis5608457 的 12 个原生 type6 首现时间，按 field85 得到相邻间隔：

```
0.271, 0.407, 2.670,
0.305, 0.306, 2.716,
0.293, 0.423, 2.597,
0.289, 0.426 秒
```

四组三连首发间隔约 3.348、3.327、3.313 秒，支持约 3.33 s 的完整循环与约 0.3–0.4 s 的弹间延迟。它们是快照首次出现的采样值，无法独立证明精确 tick 常量；可以作为拟合标注，不应把 0.407 写成“官方固定延迟”。未可靠反演第二/第三发预测时长，因为目标身份与速度必须同时确定。

Pea 碰到 flower/友军叠加 `4×3^r` 减甲，每次效果 10 s，多个 Mantis 的减甲也可加；这与 Bur 不能自叠的规则不同。必须在 armor 结算中支持负护甲增加后续物理伤害，不能把减甲只当图标。

### Wasp 发射、曲线与稀有度

[英文 Wasp](../../../reference/wiki/en/mobs/Wasp.md)支持：停在一定距离攻击，发射前迅速转身 180°，从身体后方释放挂载导弹，对自身施加后坐力；导弹呈正弦式曲线。Epic+ 会预测移动目标，Legendary+ 明显缩短射击间隔。

真实 detach 序列对该稀有度加速关系提供独立支持：

| source | 稀有度 | 可见邻发间隔（server time） |
| --- | --- | --- |
| 5638170 | Epic | 连续样本约 1.294–1.462 s；2.939 s 表示中间事件未恢复或暂停，不能自动视为基础周期。 |
| 4567772 | Legendary | 连续 7 个间隔约 1.160–1.298 s。 |
| 6136562 | Mythic | 连续邻发约 0.881–1.077 s；另有约 2/4 s 的缺口。 |
| 5906886 | Mythic | 连续邻发约 0.942–1.041 s，较长缺口不可当精确周期。 |

Common 没有可恢复连续 detach，Unusual 仅两个 source 各一发，Rare 没有连续样本。Ultra 只有零散一对约1.046 s、另一对约1.015 s及0.866 s，不能据此给 Ultra 单独精确定周期，也不能从 Epic/Legendary/Mythic 向 C/U/R 外推。

类型、挂载→释放、速度及稀有度关系已有闭环；**曲线的振幅、频率、相位，以及前摇/后坐力强度尚未可靠拟合**。可以保留本地暂定值并明确标记，不能声称仅因“看起来弯曲”就校准了这些参数。

本片没有 Super Wasp 实体。其 wiki 规则仅用于规则核对：带预兆地补足最多 5 只绑定 Ultra Wasp，以及顺时针转圈发射 Ultra missiles；不能把它们列成录像实测。

### 其他 mob 的规则校准

| mob | wiki 当前规则 | 本片能/不能独立确认 |
| --- | --- | --- |
| Leafbug | 中立；伤害、Light Bulb/Honey/Uranium 挑衅；追到目标或自己死亡。 | 可见长追行与约300速度；无法独立得到无 Poo 警戒半径。 |
| Golden Leafbug | 同类战斗属性；**目标死亡或离开其 FoV** 后可恢复。 | 本片 3 实体、9 对位移，不支持与普通版共用永久追踪假设。 |
| Jungle Ladybug | 中立；伤害、Light Bulb/Uranium 挑衅；追到目标或自己死亡。 | 有大量缓行与停留，追击速度样本不足。 |
| Firefly/Magic Firefly | C/U 不因普通接触攻击受伤主动追；R+ 被普通伤害激怒；各稀有度仍可被 Uranium/Light Bulb 挑衅。身体接触 flower/友军时才释放连锁闪电。 | 普通与魔法版本均出现，曲线行进可见；不能从“画面有闪电”推断为周期远程射击。 |
| Jungle Centipede | 常规十节、前节跟随、每节独立伤害；中段死亡后后链的新头追击击杀者；本身无毒。 | 下述完整链证据确认10节和邻节链接。未直接复核完整“中段击杀→新头目标”的闭环。 |
| Bush | 固定，被动；Super+ 受伤召唤 Ultra Firefly/Leafbug/Mantis/Soldier Termite/Wasp。 | 低稀有度尺寸变体与固定位置可见；本片并无 Super Bush full descriptor，即使聊天出现生成广播也不能算近景实测该攻击。 |
| Baby/Worker/Soldier/Overmind Termite | Psionic Connection 分摊附近白蚁伤害；攻击附近 Termite Egg 会激怒周边白蚁。Baby 被动态与破蛋生成的攻击态不同；Worker/Overmind 中立，Soldier 主动。 | 洞内四类出现；本次帧不足以精确反演分享半径、分摊函数、Overmind 特殊禁用的门槛/周期。 |
| Termite Mound | 无HP、无damage，重叠进入独立实例；清空内部白蚁才发奖励；首次进入后10分钟未清则自毁并释放剩余mob。 | 本片确有进洞/出洞，时长不足10分钟；不能把入口当可击杀刷loot的普通mob。 |

来源：`reference/wiki/en/mobs/{Leafbug,Golden_Leafbug,Ladybug_(Jungle),Firefly,Magic_Firefly,Bush,Worker_Termite,Soldier_Termite,Termite_Overmind,Termite_Mound}.md`；Baby Termite 与 Termite Egg 页面位于 `reference/wiki/en/petals/`，**目录名不代表它们是玩家 petal**。不使用 `history/Queen_Termite.md` 替代当前 Overmind 规则。Worker 页面第59行写成 Soldier 是文案瑕疵，Psionic 应交叉核对多页。

### 蜈蚣十节的原生链接证据

`f1968` mask bit23 安装 `f1429`，存 component 到 entity+104。`f1434` 在 mob descriptor 后读取一个 u32 引用并经 `f614` 解析。解码器用 `segmentLeader` 命名该引用；不把它与 owner43 混为同一关系。

seq2221 / epoch1 / tick544443 / t=30.001 s 同帧完整 Common 链：

```
5866797(head) → 2569484 → 4402754 → 4592714 → 3289669
             → 4726880 → 4884124 → 5052978 → 7768769 → 7963397(tail)
```

每节半径35；相邻中心距在 f32 误差内均为70。头的 `segmentLeader=0`，后九节引用前一节，owner43均为头5866797。这直接支持通常10节、初始链接间距约2r。移动/碰撞时不能外推为永远刚性等距。

另有 body 如 seq2221/handle5342632 的 mask=`0x80556a`、含 mobState、owner43为世界root32798而不是某已恢复头；所以不能只靠 type15/mask/owner 推断一条身体现在是否为独立追击头。必须保留原生链接，并在分裂逻辑中明确维护前后关系。

## Petal 机制核对

下列是主角明确出现的18类普通轨道 petal，另加画面上的 Disc/Antennae。清单时间只表示首次/末次恢复到该 descriptor，不能当装备持续时间或完整槽位快照。完整主角/旁人两套库存放在 JSON，旁人共观察到56种 orbital type；短暂出现不代表本片已经测完其特殊机制。

| petal | 主角本片稀有度/定位 | 需正确实现的当前机制 | 录像可确认与局限 |
| --- | --- | --- | --- |
| Bubble | M；25.57–286.64 s 有full | 防御触发，朝 petal 所在方向的反向推花；相邻 Bubble 方向合成、对称可抵消；reload+activation delay 分开。 | 旅行配装与爆发位移可见。不能把每颗泡泡都推向鼠标方向，或跨轨道方向简单加速。 |
| Cog | Ul；26.33 s 起 | 轨道间歇停止/跳动，每次转动1 rad。 | 原生轨道节奏可见；具体停顿长度仍需更密集同步拟合。 |
| Disc | 装备栏可见 | 按比例减免身体碰撞伤害；**不减免敌方弹体或petal碰撞伤害**。 | 原生wearable/光环，不用造普通petal冒充。 |
| Antennae | 装备栏可见 | 提升FoV；不绕花、不占普通轨道位置；不叠加；与同名天赋取较高值。 | 相机远近切换可见；视野不能当aggro radius。 |
| Root | M；22.28–233.43 s 有full | 每2s加一层，最多10层；每次物理受击消耗一层；M每层607.5。 | 主角Root确实是M，不是Ul；绝对叠层计时未由本片血量可靠反演。 |
| Poo | Ul；26.33–286.81 s 有full | 警戒范围−86.7%；仅alive有效；多个不叠加。 | 是本次警戒距离不能裸测的关键混杂项。 |
| Powder | **M**；26.86–287.06 s 有full | +150%移动速度、不自叠；最大mob rarity为Epic；受伤或接近更高mob即毁。 | 频繁full/reload与旅行切换可见；距离阈值尚未拟合。 |
| Triangle | Ul；98.68–288.65 s 有full | 同稀有度装备槽计数：`3645 + 2916×(n−1)`；Duplicator生成的额外三角不增加n。 | 九UlTriangle配装清晰；n=9时每颗26973，不应按当前存活实体数不断掉伤。 |
| Faster | M；98.71–288.74 s 有full | 增加轨道角速度，与天赋及其他Faster加法叠加；不增加花的移动速度。 | 与九Triangle一起出现。 |
| Web | Ul；21.38–202.01 s 有full | 发射后转地面web，持续10s；按双方稀有度减速；Web/ElectricWeb彼此不叠；Spider类/Shell免疫。 | 地面控制形态可见；不能把它实现成持续贴身减速光环。wiki给的减速百分比本身标“approximately”。 |
| Leaf | Ul；21.30–199.17 s 有full | 持续被动治疗，可叠；Ul wiki为420.9/s。 | 恢复配装确认；不以归一化HP跳动猜基础治疗倍率。 |
| Starfish | Ul；21.13–195.20 s 有full | 仅HP低于75%时持续947/s；**reload中仍治疗**。 | 必须按装备与阈值判断，不应只遍历活petal。 |
| Wing | Ul；21.38–200.92 s 有full | 攻击时先越过普通攻击轨道再回到正常attack distance，可与Third Eye拓展范围。 | 原生伸出/收回形态；不是一次性消失的独立子弹。 |
| Rice | Ul；176.50 s | 基础reload0.05s，不能再由Reload天赋降低。 | 仅短暂换装，不足以实测reload。 |
| Light | Ul；176.90 s | Ul五个子petal、快reload；子数量与Duplicator计数分开。 | 5个full支持一槽多实体，不能算5个装备槽。 |
| Dust | Ul；176.90 s | 基础三颗；中立/防御聚拢、攻击展开弧；受Duplicator影响。 | 本片短暂换装；不是三槽。 |
| Sand | Ul；177.69 s | 基础四颗重叠同一轨道位，区别于Light展开。 | 本片四个full；只是子实体数证据。 |
| Bur | M；177.69 s | 每次命中减甲364.5，3s；自效果不叠；允许护甲为负。 | 和Mantis pea的10s可叠减甲应区分来源/持续规则。 |
| Lentil | M；177.69 s | 增加petal吸引mob的距离，可自加；不作用于PvP flower、弹体/穿戴/防御类等不参与attraction的petal。 | 三个full可能含子实体/特殊配置，槽数需槽位数据，不能拿full数量直接推buff。 |
| Yucca | Ul；177.69 s | 防御姿态持续947/s；**petal被毁后仍有效**。 | 本片短暂换装，不足以拟合HP斜率。 |

规则来源为 `reference/wiki/en/petals/` 对应页面（Cog 为 `Cogwheel.md`、Powder 为 `Mysterious_Powder.md`），Triangle 位于 `reference/wiki/en/mechanics/Triangle.md`。Wiki表格的横向空格/rowspan会在Markdown中错位，应按行文和数值列语义读取；例如 Mysterious Powder 的“最大稀有度”列不能误当speed。

Third Eye 不属于本次主角已确认轨道清单；若按其他场景复用，其 +attack range 与Reach加法，只有攻击姿态生效，且不应作用于projectile、Rose类防御petal、Antennae等穿戴或Sawblade等固定布局。

## 对重建实现的校准边界

可直接采用并配回归的项目：原生Mantis6/Wasp7弹体、Wasp挂载同handle释放、两类弹体约600速度、Mantis顺序三连与约3.33s循环的拟合、Wasp Epic预测/Legendary+更快与后坐力、Mantis/Leafbug/Wasp约300追行平台、蜈蚣原生前节引用、Firefly接触闪电门控与C/U普通受伤例外、不同中立mob的追踪保持条件、Poo/Powder/Disc/Root/Starfish/Yucca/Triangle等规则。

仍需保留为暂定或单独实验验证的项目：各裸装警戒半径；Wasp/Mantis理想保持距离；Wasp弹道幅频/前摇/精确recoil；Mantis预测时长；白蚁Psionic半径与分摊函数；Overmind特殊禁用门槛/周期；Cog停顿时长；Powder破坏距离。录像没有覆盖的Super特殊攻击只能标为wiki实现，不能声称实测。

解码器回归覆盖真实Jungle pea、挂载Wasp missile、同实体detach，以及Ocean-2的Pearl8/Leech前节链接。`python3 -m unittest tests.recording.versions_test` 为17项通过；`python3 -m unittest discover -s tests/recording -p '*_test.py'` 为35项通过。这些测试验证协议边界，不代表上述全部AI参数已由集成实机测试确认。

## 原客户端投影和绘制回归

`reference/367f7f58/evidence/client-update/new.wat.gz` 的 `f1450` 根据 projectile component+13 的原生类型分派 renderer：Mantis pea6 为 vtable4489608，Wasp missile7 为4456012，Shell pearl8 为4489628。它们由原生 projectile component 渲染，不应改造成普通玩家 petal。Wasp 导弹保留 source43，mounted 时另有 attachment44，释放时只清 attachment。

`f1434` 的 sparse field87 调用 `f1429` 安装 entity+104 的 segment component，再读取**固定四字节 little-endian** handle，并通过 `f614` 存成 component+12 的实体引用；它与 field43 独立。Leech 的 mob34/35 构造器均为 `f2606`，renderer vtable4456780 的 draw+32 指向 `f6380`。该 draw 在函数内649–652行直接读 entity+104/+12，2070–2074行继续沿前节遍历。缺少原生 segment component 会使身体链无法正确绘制。

新增 [原客户端回归脚本](../../../tools/client/ocean-jungle-test.mjs) 从原生 guest/Ready 页面进入本地开发场景，通过普通 WebSocket 数据注入实体。只读观察 Wasm component 和原始 Canvas 调用；不写 Wasm 内存、不调用私有界面 handler、不新增绘图。`node tools/client/ocean-jungle-test.mjs` 覆盖：

- native6/7/8 的正确 factory、source、半径10.5/16.5/16.5；Wasp 同时存在 free/mounted 两种状态，mounted 保留局部坐标(-70.5,0)并由原生父变换定位。
- Mantis pea 的绿色圆、Wasp free/mounted 的黑色三角、Shell pearl 的淡黄色圆确实由原生 Canvas renderer 画在相应世界投影位置；圆心像素与原生颜色一致。
- Common Leech 头+10身体全部安装原生 renderer 和 segment component；前节链无环且包含11实体；原生内外两条描边各穿过11节点。
- 此场景的 Leech 不设置 field43 owner，仍正确绘制连续身体，证明绘制链依赖 field87，不能用 owner43 代替前节引用。

本地输出为 `reports/local/ocean-jungle/summary.json` 与 `original-ocean-jungle.png`。截图已目视核对，场景继续收到更多快照后原客户端保持绘制，无未捕获错误。该回归验证的是协议到原生画面的完整路径；fixture 中固定的 mob 和弹体不用于验证攻击AI时序或精确伤害。

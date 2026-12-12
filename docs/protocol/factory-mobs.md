# Factory 录像：mob 行为与参数校对

本次覆盖 Factory 中的 6 个 mob 类型，以及开场约 86 秒 Garden 段的
15 个原生类型（含蜈蚣身体实体）。花瓣另见
[factory-petals.md](factory-petals.md)。所有结论均区分录像直接观测、
重建拟合和未确定项；不采用新版具体伤害值或伤害倍率。

## 来源与复现

- 录像：`data/local/recording/Factory`，约 34 分钟。
- events SHA-256：
  `e97b3da6b45f8c85242b7ad2b85c98b7ab37bd144351e86fff906eec6d16e4bd`。
- 录像资源 build：`cf6185d2dc13ee53eb001bc77cf608c2106c6e61`。
- 录像 WASM SHA-256：
  `bdb01c53285ef8b3cf8b70556845f896b289772119faecc5dd513df77a838959`。
- 服务端使用的原客户端和数值目录仍固定为 `52618cae`。
- 传输与实体边界：
  [factory-wire-schema.json](evidence/factory-wire-schema.json)。
- 逐类型/稀有度清单、坐标、时钟、状态和示例帧：
  [factory-mob-audit.json](evidence/factory-mob-audit.json)。
- 原生机械蟹光束、木桶开盖状态：
  [factory-native-renderers.json](evidence/factory-native-renderers.json)。

握手中的 protocol identity 与资源 build 分开处理。分析不导出握手凭据、
角色名或伤害数值。174,592 个二进制帧的外层解码无错误，包含 61,299 个
world frame；本次轨迹缓存有 61,295 个时钟 tick、6,209 个相关实体。
实体结构仍有未恢复部分，因此这不是完整世界重放，也不把出入视野当作出生/死亡。

```sh
python3 -m tools.protocol.recognize \
  data/local/protocol-recognizer/cf6185d2/client.wasm \
  --output /tmp/factory-spec.json
python3 -m tools.recording.audit.factory_wire data/local/recording/Factory \
  --spec /tmp/factory-spec.json \
  --prefix /tmp/factory-v4
python3 -m tools.recording.audit.factory_mob \
  --entities /tmp/factory-v4-entities.ndjson \
  --cache /tmp/factory-mob-v4.pickle
```

五条 socket 仅在同一分组和 epoch 内按 server tick 合并。Garden 与 Factory
分别为 `page:35854:garden`、`page:35854:factory`，均使用 epoch 1。
速度采用 clock entity 32776 的 `monotonic_milliseconds`，不用视频帧率或收包时间。
full 中的 x/y 与 sparse 中的 position_x/position_y 合并为绝对坐标；
attached projectile 的局部坐标不参与世界位移拟合。

## Factory 总表

下表半径为 Common 基准。实际观测的 Common 至 Ultra 野生尺寸倍率为
`1 / 1.2 / 1.5 / 1.9 / 3 / 5 / 8`，不把玩家召唤物套入这条曲线。
速度单位为 world units/s，是重建采用的巡航拟合值。

| 原生 type / sid | 观测稀有度 | 基础半径 | 游荡 / 追击速度 | 行为校对 |
| --- | --- | --- | --- | --- |
| 70 `mecha_flower` | Common--Ultra | 25 | 312 / 312 | 绕目标移动；真实 Cog 花瓣，攻击非机械目标。 |
| 71 `wasp_mecha` | Common--Ultra | 30 | 85 / 300 | 保持距离，挂载并发射跟踪导弹，发射后后坐。 |
| 72 `spider_mecha` | Common--Ultra | 17 | 120 / 288；Legendary+ 为 360 | 主动追击；攻击移动时留下原生电网。 |
| 74 `crab_mecha` | Common--Ultra | 35 | 85 / 336 | 绕目标移动，朝目标持续发射 lightning 光束。 |
| 75 `assembler` | Common--Legendary | 40 | 0 / 0 | 不移动、不可推动、不可受伤，无攻击。 |
| 76 `barrel` | Common--Mythic | 32.6 | 0 / 0 | 不自主移动，允许外力推动；首次受伤后永久开盖并释放毒雾。 |

稳定速度窗口要求连续 8 个 tick、实际间隔 5--100 ms、生命和状态不变、
明确坐标更新、窗口内最大/最小速度小于 1.02，且最近 full 距离不超过
300 ticks。机械蛛低档平台约 286--287，高档约 359；采用 288/360。
机械蟹主要平台约 336.7，但另有 359/375 附近的段，尚未唯一解释，
故 336 是主要群组的拟合，不宣称原服只有一个速度常数。

## 警戒距离

采用中心到中心的距离，不减去双方半径。筛选生命保持 255 的相邻
`mob_state 0 -> 1` 变化，要求被跟随角色在两个 tick 都有位置且正在接近。
完整候选区间及引用保存在 audit 的 `aggro` 中。

| mob | Common | Unusual | Rare | Epic | Legendary | Mythic |
| --- | --- | --- | --- | --- | --- | --- |
| Mecha Flower | 1040 | 1240 | 1540 | 1960 | 未隔离 | 未隔离 |
| Mecha Wasp | 660 | 780 | 975 | 1240 | 1640 | 2320 |
| Mecha Spider | 1040 | 1240 | 1540 | 1960 | 2550 | 未隔离 |
| Mecha Crab | 620 | 770 | 960 | 1230 | 1625 | 2200 |

这些是候选跨界区间支持的取整拟合。例如 Common Wasp 为
665.72 -> 656.01、Rare Wasp 为 976.09 -> 961.36，
Common Spider 为 1041.77 -> 1033.49。不能简单选所有候选的最大值：
机械花会攻击其他 mob，其他玩家和召唤物也可能成为真正目标。
本次没有恢复唯一 target handle 或目标半径依赖。

已测档位通过 `aggroRadiusRarityN` 明确覆盖；没有测出的档位保留
`Common 基准 * 1.3^rarity` 的本地外推，不将其称为原服公式。
脱战距离、目标保持、移动响应和绕行距离同样不是本次精确恢复的参数。

## 机械花

Cog 是原生 type 98、layer 15、radius 13 的花瓣实体，`petal_owner`
指向机械花，花瓣稀有度与主体一致。115 朵机械花关联到 881 个 Cog 句柄。
完整存活圆环的常见数量为 Common 5、Unusual 6、Rare 7、Epic 8、
Legendary 9、Mythic 10。Ultra 只看到不完整圆环；10 枚上限另有英文维基支持。

用完整圆环的质心移除主体平移，再对固定花瓣的相位展开。相邻角速度峰
至少间隔 10 ticks，以免把同一跳动重复计数。Common--Mythic 的周期中位数
分别约 0.7988 / 0.8006 / 0.7976 / 0.8008 / 0.8036 / 0.7971 秒；
每次相位推进约 1 radian。因此采用每 0.8 秒推进 1 radian。

低档近圆环的半径减主体半径中位数为 100.04、99.58、98.87、98.00，
采用目标轨道半径 `主体半径 + 100`。高档弹簧过冲分布更宽，不能由瞬时
最大半径反推目标轨道。当前沿用已有花瓣弹簧积分，这一响应没有独立恢复为
机械花原服公式。花瓣具有自己的生命、接触、重装与清理，不再使用定时范围伤害
模拟整圈 Cog。机械目标排除使用显式种类判断，避免把 family 为 wasp/spider/crab
的机械变体误认为普通 mob。

## 机械蜂

导弹是原生 projectile type 11、layer 14，半径为 `11 * 野生稀有度尺寸倍率`。
挂载时 source/owner 指向机械蜂，Common 稳定局部坐标约 `(-47, 0)`；
解除 attachment 后同一句柄进入飞行。约 500 units/s 的巡航已有轨迹支持，
转向响应、初始推力和后坐强度仍属于本地设置。

本次识别到 443 次解除挂载。连续发射的主要群组支持以下 release-to-release
周期，不把 0.5 秒装填时间再次加到周期上：

| 档位 | 主要连续发射间隔 | 采用值 |
| --- | --- | --- |
| Common--Rare | Unusual/Rare 各仅 2 对，最短约 3.513 / 3.531 s | 3.5 s，弱拟合；Common 共享外推 |
| Epic | 主要群组约 3.129 s | 3.1 s |
| Legendary | 主要群组约 2.733 s | 2.7 s |
| Mythic | 主要群组约 2.133 s | 2.1 s |

解除挂载至新导弹出现约 0.5 秒。新装填到释放的典型段约为
Epic 2.625、Legendary 2.220、Mythic 1.611 秒，与上述拆分相容。
出入视野、推迟攻击和丢失中间挂载状态会污染全量间隔，不能直接用全量最小值。
Ultra/Super 周期未隔离。Super 的召唤 Ultra 机械蜂和环射来自当前英文维基，
录像没有 Super；本次修复机械变体此前被通用 Super 分支漏掉的问题，
但其特殊招式计时仍是原有本地选择。

## 机械蛛

电网使用 native web flags 2、render flags 8、layer 2，并关联蛛体 source/owner。
半径精确符合 `主体半径 * 0.7`：Legendary 35.7、Mythic 59.5、
Ultra 95.2。只将带 arriving 标志的 full 当作出生候选。

Legendary/Mythic/Ultra 连续出生间隔的中位数约 0.6154/0.6155/0.6148 秒，
采用 0.6 秒。347 个出生至生命归零的有效段，中位数 10.0124 秒，
p90 10.0325 秒，采用存活 10 秒；之后的淡出或删除不计入存活期。
894 个出生时刻都有同 tick 的蛛体状态，全部为 state 1。
因此普通游荡不留电网，攻击移动才留电网。

Legendary 起追击加速到 360。Super 的旋转和大电网同样来自英文维基，
不是本录像的实测内容；机械变体已接入原生电网路径，范围和特殊计时仍未校准。
电网伤害继续取冻结目录，不从新版录像反推。

## 机械蟹、组装器与木桶

机械蟹 beam 由原 mob renderer 在 `mob_state & 1` 时绘制，不另造光束实体。
冻结客户端给出的长度为 `350 + 60 * 原生稀有度尺寸倍率`，
等价于 `350 + (12/7) * 主体半径`。持续 lightning 按现有冻结属性和 dt
积分，替代旧的离散发射周期。碰撞半宽仍保留旧的本地值 42，未从录像恢复；
花瓣 Laser 的 600 长度和 5-unit 描边不能套到机械蟹上。

Assembler 的 8 个观察句柄坐标完全不变；保持静止、不可推动、不可受伤，
没有攻击。配方选择、交互菜单以及刷新周期没有通过运动录像重新恢复。

Barrel 有 13 次明确 `mob_flags 0 -> 2`，发生在首次可见受伤后，且标志在
后续恢复生命时仍保持。原 renderer 由 flags bit 2 控制开盖，不是 mob_state。
本次删除重复的 radiation aura 路径，只保留首次伤害开启的持续 poison aura。
毒雾半径没有隔离，仍用旧的本地 fallback 120，不新增无依据的倍率公式。

木桶不自主移动，但坐标并不完全固定：35 个句柄的最大位移中位数约 0.323，
p90 约 13.0，最大约 58.5 units。因此不能由 Stationary 推出禁止击退或推动，
本次保留外力运动。

## Garden 开场清单

该段较短，不能重新恢复每种生物的完整警戒和攻击计时。下表明确列出全部
原生类型；不能隔离的行为继续使用已核对的 Garden 录像和当前英文维基，
不从短暂出场捏造新常数。

| type / mob | 句柄数、观测档位 | 几何与行为核对 |
| --- | --- | --- |
| 1 Rock | 14，Common--Rare | 实例尺寸可变；保留 base 25--50 的已有本地范围，不由样本端点推断精确分布。无 Super 招式样本。 |
| 3 Ladybug | 55，Common--Rare | 新 build 基础半径 33.5，替换旧 30；游荡约 120。Common/Unusual 被动，Rare+ 受激后追击，短段未重新测警戒。 |
| 4 Bee | 42，Common--Epic | 基础半径 25；游荡约 120，保留已核对的中立反击和曲线移动。 |
| 5 Baby Ant | 35，Common--Epic | 基础半径 17.5；包含巢穴归属个体，不能把所有 state 0 的 300 速度都解释为普通游荡。 |
| 6 Worker Ant | 31，Common--Epic | 基础半径 20；巢穴回归/追随继续采用已核对的 owner 行为。 |
| 7 Soldier Ant | 66，Common--Rare | 基础半径 20；包含巢穴归属个体，警戒与巢穴召唤逻辑沿用已核对的 Garden 证据。 |
| 8 Queen Ant | 2，Common | 基础半径 40；仅短暂观察，不能重新测出产卵、召唤或追击周期。 |
| 9 Ant Hole | 3，Common/Unusual | 基础半径 40；固定巢穴及分阶段释放行为沿用专门 Ant-Hole 录像。 |
| 11 Hornet | 14，Common--Epic | 基础半径 30；游荡约 85、追击约 300，并有约 50 的制动平台；保留已核对的挂载导弹/瞄准/后坐。 |
| 12 Centipede 头 | 9，Common--Rare | 新基础半径 38.5，替换旧 35；被动移动约 25，身体跟随链。 |
| 13 Centipede 身体 | 82，Common--Rare | 同样基础半径 38.5；作为链节跟随，不单独套追击 AI。 |
| 21 Spider | 5，Common/Unusual | 基础半径 17；攻击速度与 288 拟合相容；此段没有高档加速和完整网寿命样本。 |
| 25 Sandstorm | 7，Epic，玩家所有 | 召唤物，radius 65.5--92.5；与已有 50--75 基础随机尺寸及召唤尺寸曲线相容，不能按野生 Epic 倍率校正。 |
| 27 Bumble Bee | 5，Common--Rare | 基础半径 30；短段移动约 395.6，与已有 400 拟合相容；花粉计时仍使用专门 Garden 证据。 |
| 36 Dandelion | 8，Unusual/Rare | 新基础半径 31.8，替换旧 30；保留 10 个独立种子实体、受伤顺序释放和死亡齐射。种子仍以基础半径 10.8、挂载距离 54 按稀有度缩放，不随本体尺寸更新而放大。 |

尺寸变化属于录像 build 的非伤害更新。旧 Ant-Hell/Garden full-record fixture
中的 30/35 等原始半径仍保留并独立验证解码；当前目录采用这里较新的尺寸。
蒲公英种子的独立几何见 audit 的 `dandelionSeeds`；Unusual 的种子半径
12.96、挂载距离 64.8，Rare 为 16.2、81，不能继续用新本体半径乘旧比值。
Garden 的行为证据入口：
[Ladybug/Centipede](garden-superhornet-ladybug-centipede-evidence.md)、
[Spider/Dandelion](garden-spider-dandelion-evidence.md)、
[Hornet/Bee](garden-hornet-bee-evidence.md)、
[Ant Hole](garden-ant-hole-evidence.md)。

## 未恢复项与伤害边界

尚未唯一恢复精确警戒公式、全部绕行/脱战/转向参数、机械蜂全稀有度计时、
机械蟹碰撞宽度、木桶毒雾范围和 Super 特殊招式常数。相关字段已在原始行为
记录和证据中标明拟合或本地默认，不将它们包装为录像事实。

冻结目录每档的 `raw` 和 `derived` 不因本次修改而变化，原有 damageMultiplier
保留。允许变化的是行为接线、非伤害几何和计时；不把本录像显示的新版具体
伤害数值或倍率加入实现。所有新增实体和状态均走原客户端原生渲染。

## 回归验证

```sh
python3 tools/catalog/generate.py --check
python3 tools/behaviors/merge.py --check
npm run test:recording
ctest --test-dir build/world/native --output-on-failure \
  -R '^world_(factory_behavior|petal_recording|behavior|wire|combat|recording_combat|world)$'
```

193 项录像与协议测试通过。Factory 专项覆盖 Cog 接触、重装与清理、
机械目标排除、挂载导弹同句柄释放、机械蛛电网和 lightning 接触、
机械蟹连续光束、木桶开盖及外力推动、Assembler 固定与免疫。
花瓣回归直接重放录像中的变步长轨迹，并检查发射惯性、寿命、
Clay 的移动积累与重置，以及 Laser 的延迟朝向和有限贯穿路径。
另以本次改动前的 Git HEAD 对照，确认全部 2010 条目录稀有度记录
和原有 `damageMultiplier` 值保持一致。

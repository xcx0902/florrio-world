# Petal attraction：Petal-Attraction 录像与帧数据

本次重建将吸附改为「以正常轨道目标点判断范围，向怪物中心施力，保留惯性，碰撞后径向推出」。
录像中花瓣会掠过、弹跳甚至翻到 Target Dummy 远侧，不能用固定在近侧接触点并清零速度的模型解释。
以下将原件直接确认、帧数据拟合和本地工程选择分别标明；没有获得官方服务端源码。

2026-12-06补充：[Desert运动校准](../recording/desert-physics.md)加入攻击/Third Eye
轨道，当前采用基础范围`27*sqrt(orbitRadius/40)`与Lentil导出值相加；其中精确边界仍有微小反例，
属于局部拟合。[Sewers无Lentil对照](../recording/sewers-attraction.md)原防御/普通边界继续保留。
旧的约200单位owner-edge释放解释已被约200毫秒目标保持解释取代，未声称恢复唯一原服计时器。
本文下面的171边界和异常是Petal-Attraction这段固定配装的原始证据，继续保留。

[Petal-Attraction-2 校准](../recording/petal-attraction2.md)补充了原生 dt 下的持续接触轨迹：
Corn 会在 Dummy 外缘持续绕行，短暂离面后再接触；保留速度的共享弹簧能连续复现。
该 build 的 Corn 耐久使用 slot field11，不能把实体 field4 的255当作满耐久；接触结算已校准为每tick最多十轮。

## 原始材料与解码边界

| 材料 | 身份 |
| --- | --- |
| 录像及 WebSocket 事件 | `data/local/recording/Petal-Attraction/` |
| `events.ndjson` SHA-256 | `53d6fd2a7cc38fb94571e0c3fce80125bac9c3f12807fe2d9d2f55d0241c21e0` |
| 客户端 build | `367f7f58cf1d58cdab9c5375804f83d84adb471f` |
| [原始 Wasm](../../reference/367f7f58/client.wasm) SHA-256 | `0eac9565f03db5cb53bd4efb5eeef9625d5ce96ea39e13d19e122f1ab4d31d10` |
| [客户端导出属性](../../reference/367f7f58/exports/petals.jsonl) | `_Util_GetPetals`，见同目录 `provenance.json` |
| [机器可读审计](evidence/petal-attraction.json) | 统计、范围界限与未解释样本 |

同一世界的数据轮流出现在 `page:61425.19` 至 `.23` 五条连接上，必须按世界 tick 合并。
epoch 1 共 **4399 个 snapshot**，覆盖 tick **150594–154992**。
此次有界扫描识别 2296 条完整实体记录、44626 条稀疏记录；所跟踪实体没有同 tick 状态冲突。
这不是任意组件的完整世界解析器：只接受已恢复布局，限制在 entity block 内，并检查下一实体头或终止句柄。
提交的 fixture 只保留实体片段或坐标，不包含世界帧尾部、鉴权信息或完整原始帧。

当前 build 的 full record 顺序必须按原 `f1434` 读取：radius → petal descriptor → health → style → transform，
再按 mask 读取 mob state、links、effect、mob descriptor。旧版的 transform 顺序会把花瓣坐标读错。
本次补齐 `0x046e`、`0x546a`、`0x556a`、`0x0800546a`，并保留 geometry `0x42`。
`0x08000000` 是 Dummy 标记组件，无独立 payload。
实体头的 `128` 位也出现在 full/sparse 花瓣记录，不能统称为死亡位；其额外 payload 取决于组件。
带扩展 effect payload 的未知布局仍拒绝解析。

可定位的静态依据是
`reference/367f7f58/evidence/client-update/agent-wire-new-world-f1434.wat.gz`：
下表行号均相对该单函数 WAT。

| 内容 | `f1434` 行号 |
| --- | --- |
| radius / petal | 4063–4230 / 4231–4286 |
| health / flower / style | 4287–4418 / 4419–6418 / 6419–6508 |
| transform / mob state | 6509–6982 / 7306–7470 |
| links / effect | 11694–12075 / 13231–13320 |
| effect 扩展头分支 / mob descriptor | 13321–13613 / 13692–13760 |

Dummy 的无 payload 标记由 `f1968 → f1954` 安装。
`new.wat.gz` 中 `f1450` 先应用 transform，再调用 `f2598`；后者处理 style 的消失、放大与约 150 ms 淡出，
不改写 transform 坐标。`f879` 将 style 对应位映射为花瓣渲染存活状态。
因此分析时联合使用 HP 与 `renderFlags & 1`，排除死亡后的漂移，不能把仍可见的淡出花瓣当作活体锁定。

## 配装、输入与目标

跟踪花朵句柄为 **369005**，区域为 **32779**。
录像与 descriptor 一致：三颗 **Mythic Lentil**，type **113**、rarity **5**；
每颗客户端导出 `PetalAttractionRange = 48`，合计 **144**。
另一个参与轨迹分析的物理花瓣是 **Ultra Bone**，type **58**、rarity **6**，不是 Sawblade。
记录半径分别为 Lentil **10**、Bone **14**。

原输入 `buttons = 2` 表示防御姿态。`f1976` 将 Space/主鼠标映射为 bit 0，Shift/副鼠标映射为 bit 1；
bit 2 来自未完成教程状态，完成教程的账户可以合法发送 `0` 或 `2`。
当前服务端原本已接受这些输入，本次只纠正输入头文件的注释。

| Dummy 句柄 | 稀有度 | 记录半径 | 固定中心 `(x, y)` |
| --- | --- | ---: | --- |
| 34271 | Legendary | 75 | `(18796.099609375, 18032.099609375)` |
| 1022266 | Epic | 47.5 | `(15472.7998046875, 16280.7998046875)` |
| 852058 | Rare | 37.5 | `(15781.2001953125, 14310.7001953125)` |
| 885050 | Unusual | 30.0000019073 | `(15462.7998046875, 12201.2001953125)` |
| 34300 | Super | 325 | `(24418, 14728.599609375)` |

这些 Dummy 的中心在记录期间保持不动。前四种进入本次力分类与回归 fixture；
Super 仅列出几何核对结果，不参与下述 171 范围界限的拟合。

## 运动：中心吸引、惯性与碰撞

时间步使用时钟实体 **32776** 的 sparse field **85**，单位为服务端单调毫秒。
用相邻 tick 的差取得 `dt`，不使用录像帧率或网络到达间隔。
在未发生碰撞、花瓣仍存活的连续坐标中，可以反推出速度与下一步加速度。
下面的离散模型同时解释吸附飞行与大位移回轨，属于**帧数据拟合**：

```text
d = target - position
factor = clamp(dot(d, d) / 900, 0.01, 5)
velocity += unit(d) * dt_ms * 0.007 * factor
damping = 0.992 ^ dt_ms
position += velocity * 125 * (1 - damping)
velocity *= damping
```

吸附期间 `target` 是怪物中心。加速度沿「当前花瓣 → 怪物中心」，不是沿花朵到怪物的方向，
也不是朝预先投影的接触点。饱和加速度中位数为 **0.03499788577 world units/ms²**，
与 `0.007 × 5 = 0.035` 一致。普通回轨也支持上限 **5**，因此本次修正共享 spring 的原上限 2；
这不是 Lentil 专属的额外加速倍率。

积分后，若端点落在碰撞圆内，按该端点相对怪物中心的方向推出：

```text
if length(position - mob.center) < mob.radius + petal.radius:
    position = mob.center + unit(position - mob.center) * (mob.radius + petal.radius)
    # velocity 保留
```

端点可能已越过怪物中心，推出后便在远侧。不能钳在首次接触点，也不能在接触后清空切向或径向速度。
若只是运动线段穿过怪物、端点已在圆外，仍走原有 swept contact 伤害判定，但不将端点拉回圆周。
放弃吸附后的普通回轨也能撞到 Dummy，因此位置修正在 `resolve_contacts` 中执行。
该修正在本轮全部碰撞检测结束后统一应用，避免改变后续候选的扫掠路径或使空间索引失效。
Sandstorm 排除位置推出、保留伤害；这是原客户端
[`changelog.txt`](../../reference/367f7f58/embedded/i18n/en_US/changelog.txt)
在 2025-02-06 明确规定的非花朵实体穿透例外，独立于本次 Dummy 录像。
端点恰为中心的情况没有被录像隔离，本地以单位化的前一相对方向兜底，再退化为 `(1, 0)`。

两个有区分力的原始例子：

* Lentil **1089829** 在 tick **151789** 仍存活，位置
  `(18887.416015625, 18001.34765625)`。下一步自由积分端点约为
  `(18783.0774, 18036.4853)`，已进入 Legendary 的碰撞圆；径向推出预测与收到的
  `(18715.544921875, 18059.228515625)` 相差约 **0.000684**，位于远侧、距中心 **85**。
  下一帧 HP 已为 0，因此只用这个首次死亡端点核对碰撞，不继续拟合其后漂移。
* Epic 场景的 Lentil **1018908** 在 tick **152926** 仍存活，也翻到远侧，距中心 **57.5**；
  单步径向推出预测误差约 **0.000657**。这排除了「远侧位置全部来自死亡动画」的解释。

Rare 场景 Bone **1474695** 的连续弹跳进一步约束了速度保留；不能每帧重新从静止开始吸附。
接触伤害、伤害间隔与怪物击退继续使用现有战斗流程，固定 Dummy 没有提供独立恢复击退公式的证据。

## 范围：正常轨道点到怪物边缘

普通飞行可拟合出本段防御姿态的轨道目标半径 **40**、转速 **2.5 rad/s**。
审计对每个花瓣单独拟合相位，保留 **117** 个可靠相位模型，并分类 **3864** 个无碰撞力样本。
范围判定必须基于该**正常轨道目标点**，不能基于已被甩远的花瓣当前位置。
吸附开始时，花瓣本体到怪物边缘可以已相距约 280，单独对本体距离设同一个上限会漏掉这些轨迹。

在较容易隔离的 Legendary / Epic 样本中：

| 判别边界 | 正常轨道点到怪物边缘的距离 |
| --- | ---: |
| 最大仍吸附 | 170.9566033652492 |
| 最小未吸附 | 171.00102816997708 |

因此这套固定配装的有效阈值约为 **171**。
当前实现使用严格小于比较，并在正常轨道点周围查询怪物碰撞包围盒，
然后以 `distance(orbit_target, mob.center) - mob.radius` 筛选。
不能额外要求当前花瓣本体也在同一范围内。

**基础值 27 是 LOCAL-FIT。** 为保留客户端导出属性直接相加的现有接线，代码采用
`27 + sum(Lentil.PetalAttractionRange)`，使本配装得到 `27 + 144 = 171`。
同一录像没有独立的无 Lentil 对照，也没有隔离其他配装因素；
它只能确定有效阈值，不能单独证明官方基础值必为 27，或证明其他配装仍服从这个完整公式。
后续Sewers防御/普通对照与27/约34.4相容；Desert进一步支持以当前理想轨道半径为输入的
`27*sqrt(R/40)`局部拟合。公式的筛选条件、精确反例和非唯一性见Desert专项。

逐 tick 的 171 gate 对全部样本有五个例外，详见审计 JSON：

* **1181446，tick 154235–154237**：Rare 区域还有移动怪物 **1022835（type 54）**。
  起始反推加速度 `(0.03477796, 0.00392058)` 指向它当时的位置
  `(15756.07617, 14367.92773)`，不能当作对 Rare Dummy 的反例。
* **892144，tick 153749**：轨道点距 Rare 边缘约 **178.3628**，仍有指向 Dummy 的力。
* **1249423，tick 154140**：对应距离约 **173.6741**，同样仍受吸引。

后两条离开范围时的样本尚未解释。锁定释放的时序、是否有迟滞或其他门槛没有被本段完整恢复；
后续Sewers确认首次锁定之外另有目标保持，Desert将旧保持距离解释修正为约200毫秒计时，详见上方补充。
这不等于已解释本段所有异常。多目标优先级也未被隔离，
实现保留原有的「符合范围的目标中，当前花瓣到怪物边缘最近者」排序，并将其标为本地策略。
本次没有声称最近中心、最近轨道点或该本地策略就是官方的完整优先级。

## 实现与回归

* [`petal_abilities.cpp`](../../server/world/petal_abilities.cpp)：正常轨道点查询与范围筛选，
  朝怪物中心推进共享 spring；保留速度，去除旧的固定接触点与清速度逻辑。
* [`combat.cpp`](../../server/world/combat.cpp)：轨道花瓣的重叠端点径向推出，普通回轨也适用。
* [`entities.py`](../../tools/recording/entities.py)：上述当前 build 完整布局、扩展头和 entity block 边界。
* [`petal_attraction.py`](../../tools/recording/audit/petal_attraction.py)：合并连接、重放坐标与时钟，
  复算相位、范围界限及例外，输出带原始 sequence / tick / offset 的运动 fixture。

2026-12-06：[Desert真实端点](../recording/desert-physics.md)分别覆盖45.358ms单步和419.392单位回轨，
因此移除旧实现大于400距离的快速复位及大于45ms的等长子步。旧分支在这两条见证产生约109.409/1.239单位误差，
原样单步弹簧分别小于0.0004/0.0001单位。本文五段旧回归不触发旧分支，仍保留作为独立验证。

[`petal-attraction-motion.json`](../../tests/recording/fixtures/petal-attraction-motion.json)
包含五段 **52 个观测点、47 步**：

| 用例 | 花瓣句柄 | tick 区间 | 主要约束 |
| --- | ---: | --- | --- |
| legendary-contact | 1050514 | 151785–151789 | 进入吸附、Legendary 接触 |
| epic-overshoot | 1018908 | 152922–152929 | 活体远侧翻转 |
| rare-bone-bounces | 1474695 | 153623–153639 | Bone 连续弹跳与惯性 |
| rare-return | 892144 | 153750–153760 | 退出吸附后的共享 spring 与碰撞 |
| unusual-lentil | 467731 | 154709–154719 | 较小 Dummy 的接触运动 |

原生测试通过完整 `WorldInstance::step` 重放。只将场景整体平移到本地地图内，
固定目标并保留花瓣 HP 以隔离运动；初速度由此前自由端点反推，相位从普通飞行拟合，
逐步输入原始服务端时钟差与 `buttons=2`，不逐帧重置花瓣速度或位置。
位置容差为 **0.2 world units**：近中心端点的径向推出会放大拟合参数的小误差。
fixture 是观测轨迹，不是由重建 spring 生成的预期坐标。
另有合成回归检查推出不会给另一目标制造虚假扫掠命中（两种生成顺序），以及 Sandstorm 的穿透伤害。
旧的无轨道槽位伤害 fixture 在每次预期接触前重新制造重叠，保持对生命比例伤害、Bone 护甲、
Glass 冷却与原生伤害反馈的独立验证，不再依赖花瓣永久停在怪物内部。

协议另保留五条完整实体记录及一条扩展头 sparse 记录作为无凭据 fixture。
复算与检查命令（从仓库根目录运行）：

```bash
python3 tools/recording/audit/petal_attraction.py \
  --output docs/protocol/evidence/petal-attraction.json \
  --fixture-output tests/recording/fixtures/petal-attraction-motion.json
npm run test:recording
npm run build
ctest --test-dir build/world/native --output-on-failure
```

2026-12-04 验证结果：构建成功，录像解码测试 **33/33**，原生 CTest **19/19**；
五段轨迹的全部 47 步均满足 0.2 的位置容差。审计与运动 fixture 重跑后与保存结果逐字节一致。

本段仍未独立隔离无 Lentil 基础距离、上述两条释放例外、完整多目标优先级和移动怪物的碰撞/击退响应。
后续无 Lentil 对照见 [Sewers](../recording/sewers-attraction.md)，跨姿态范围与计时见
[Desert](../recording/desert-physics.md)。[长期接触补充](../recording/desert-prolonged-attraction.md)
给出活 Bone 连续809.390ms绕行及HP0后的无受力阻尼漂移；单一死亡样本不证明所有退场都使用相同常数。
这些结论不能从固定 Dummy 的单一配装无条件推广到全部移动目标。

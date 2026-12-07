# Desert：petal orbit、吸附与释放的物理校准

本篇解释 [Desert 总报告](desert.md) 中的运动结论。原始材料为 `data/local/recording/Desert`，build 为 `367f7f58cf1d58cdab9c5375804f83d84adb471f`，`events.ndjson` SHA-256 为 `c67cb37ed0bc005ae23baf99d3cdff3cb978190d663c1d73d86642dfe69629f8`。本篇审计只读取 Desert；Petal-Attraction-2 的独立解码、持续吸附轨迹及弹簧复核见[后续报告](petal-attraction2.md)。无 Lentil 对照来自 [Sewers](sewers-attraction.md)，接触及长期绕行对照来自已解码的原 [Petal-Attraction](../protocol/petal-attraction.md)。

机器结果在 [desert-physics.json](evidence/desert-physics.json)，观测轨迹在 [desert-physics-motion.json](../../tests/recording/fixtures/desert-physics-motion.json)，可复算程序为 [desert_physics.py](../../tools/recording/audit/desert_physics.py)。下面的弹簧、范围和计时是带见证的拟合；客户端导出能确定 Lentil、Third Eye 等属性，但没有给出原服务器运动源码。

## 观测和反推方法

限定主世界 epoch1、`page:28257.69/.70/.71/.72/.74`，主角 handle37791491；只将 owner 对应的物理花瓣纳入轨道分析。时钟取 singleton32776 的 field85。44,239 对相邻 tick 的 dt 中位数为 **28.650 ms**，最小24.270、最大52.318 ms。网络送达时间及视频帧率不替代服务器时钟。

提取先保护已确认 full 记录的字节跨度，再读取 sparse；98 处落在别的 full 内部的假 sparse 已剔除，并重新累计状态。原污染涉及128个实体/tick状态、其中31个位置。当前证明的重叠不涉及主角或其花瓣。静止 mob 没发新坐标仍携带上次状态，直到原生删除或死亡；不能只在花瓣同 tick 有更新的 mob 里找目标。详见 [边界审计](desert-input.md#轨迹提取的可信边界)。这仍是有限布局的观测提取，不是完整协议解释器。

连续三个位置和两个时间步可反推出当前速度及下一次加速度。反推时使用与下节完全一致的阻尼和积分顺序。目标还在非饱和距离时，可以由力大小求目标距离；力饱和后只剩方向，不能据同方向的一只 mob 就宣称唯一锁定。

自由相位锚点要求反推目标距花朵与该时刻轨道半径的残差不超过0.035单位。分类使用附近±20tick内至少4个锚点，拟合2.5或0.75 rad/s，相位最大离散不超过0.0004 rad；**排除待分类tick的±2tick**。最终运动 fixture 更严格：拟合相位时排除整段 `[起点−2,终点+2]`，用段外锚点确定相位，避免用待验证坐标反过来设定预期轨道。

在满足这些条件的358,255个花瓣/step中：

| 力的分类 | 数量 | 含义 |
| --- | ---: | --- |
| 自由 orbit | 348,512 | 自由目标力匹配，未发现同样匹配的 mob 力 |
| 唯一 mob | 8,648 | mob 中心力匹配且与自由力可分离 |
| 自由/mob 均可能 | 71 | 力方向或饱和段重合，保留歧义 |
| 多个 mob 均可能 | 39 | 没有唯一目标身份 |
| 未解释 | 985 | 不强制归类，可包含碰撞、隐藏状态、提取覆盖和模型误差 |

范围边界只使用进一步排除已知接触、换装附近70tick，并要求目标在相邻四tick存活且HP不变的样本。筛选无法排除所有两tick之间的接触，极值只对这些条件成立。

## orbit 的几何、相位与弹簧

### 理想点不是当前花瓣位置

普通花瓣在中立/防御时的理想半径为 **65/40**。攻击基础半径修正为 **130**；本局三层 Reach 加150，Mythic Third Eye 再加90，Light/Bur 攻击半径分别额外加15/10。

| 花瓣与配装 | 攻击理想半径 |
| --- | ---: |
| 普通，未计 Reach/Third Eye | 130 |
| 普通，三层 Reach | 280 |
| Bur，三层 Reach | 290 |
| Light，三层 Reach | 295 |
| 普通，Reach + Mythic Third Eye | 370 |
| Bur，Reach + Mythic Third Eye | 380 |
| Light，Reach + Mythic Third Eye | 385 |

这些是力目标的半径。轨道实体受惯性影响，实际距花朵可以偏离很多；不能用某一帧的实际半径直接测基础 Reach。不同簇内副本还有自己的几何偏移，不能将 Sand、Dust 等每颗都当成单一理想圆。Poo 等不随攻击延展；Sawblade 忽略 Reach/Third Eye 的规则见 [花瓣报告](../protocol/desert-petals.md)。Light/Bur 的额外距离来自本段轨迹，未独立测定的 rarity 外推仍保留限制。

一次 `t → t+1` 更新的普通目标使用 **t端点的花朵位置** 和 **推进到t+1的轨道相位**：

```text
phaseNext = phase + angularSpeed * dtSeconds
orbitTarget = ownerPosition[t] + R * (cos(phaseNext), sin(phaseNext))
```

当前端点作圆心时，非饱和自由锚点的半径残差集中在0附近；改用下一花朵端点会产生数单位乃至数十单位偏差。例如R65组264,303个锚点，当前圆心残差中位数约−0.0000043，下一圆心为+0.0349，极值约−50.20至+61.73。锚点本身经过半径筛选，因此这组统计用来比较端点约定，不能充当无筛选的独立精度证明；独立运动段的误差另列于后。

输入的旋转字节 `field3` 映射为 `0.3 + 0.7 * byte/255`，乘到实际角速度。该局正常旋转2.5rad/s，字节0的慢速窗口为0.75rad/s。Faster只在reserve，不能用它解释这次变化。Cog共享的一弧度步进也使用该旋转倍率。输入的原客户端映射、保持与生命周期见 [desert-input.md](desert-input.md)。

### 每个原生时间步执行一次非线性更新

设P为当前花瓣位置，T为自由轨道点或吸附目标中心，V为保留的速度，dt单位为毫秒：

```text
d = T - P
A = unit(d) * 0.007 * clamp(dot(d,d) / 900, 0.01, 5)
q = 0.992 ^ dt
Vpre = V + A * dt
Pnext = P + Vpre * 125 * (1 - q)
Vnext = Vpre * q
```

位置单位为游戏世界单位，V单位为单位/ms，A单位为单位/ms²。距离约3以内进入最小因子，约67.082以上进入最大因子；最大加速度0.035。阻尼速度在没有新加速时半衰期约86.296ms，但整套不是常系数线性弹簧，不能把它替换成普通 `k*d` 再仅调整一个平滑系数。

积分顺序会影响轨迹：先加速，以加速后、阻尼前的速度移动，再保留阻尼后的速度。吸附和回轨共享同一套更新；吸上、脱离、切姿态都不清速度，也不直接把位置写到新目标。实际轨迹因此会滞后、掠过、回摆。

Desert补充了两个能否定旧工程分支的真实端点：

| 见证 | 原生条件 | 原样单步最大位置误差 | 旧分支误差 |
| --- | --- | ---: | ---: |
| Light36644292，3748460→3748461 | dt45.358ms | 0.0000936 | 拆成两步：1.238994 |
| Light8864484，3766371→3766372 | 当前至自由目标约419.392单位 | 0.000325 | 大于400快速复位：109.409301 |

因此删除大于45ms的子步细分及大于400距离的快速位置复位。非线性力在分步后被重复采样，即使总时间相同，结果也不同。此次保留原生一步的选择有实际数据区分，不是为了减少计算量。

### 实际运行配置也必须使用校准值

`Host`启动时从 [rules.json](../../data/rules/rules.json) 覆盖`CombatRules`，因此同时把规则包中的攻击半径110改为130；只改C++默认值会让正式host继续使用旧距离。

规则包的模拟/发布间隔也从早期的50/100ms改为**30/30ms**。这是接近本段28.650ms中位间隔的固定步长近似，保留`LOCAL-CHOICE`标记；没有将30ms冒充原服固定常数。非线性弹簧对步长敏感，即使同样经过一秒，50ms与30ms路径也不同，因此实际host的节奏需要与参数一起说明。每个本地step仍只执行一次弹簧更新；真实录像回归则始终输入各自原生dt，不用固定30ms替换。原服可变调度、负载响应和发布策略仍未恢复。

最终Release构建后，用临时数据库启动正式`world_host`并请求其HTTP health，确认启动及health的规则hash与磁盘一致，攻击半径130、模拟/发布30/30ms均已加载；见[启动冒烟记录](evidence/desert-host-smoke.json)。这项检查验证运行配置，不冒充浏览器实战观测。完整CTest **24/24通过**，其中包括本篇真实录像轨迹和合成模型检查。

## 吸附：获取、持续跟随和脱离

### 范围以正常理想轨道点判断

当前采用：

```text
L = sum(equipped Lentil attraction export)
range = 27 * sqrt(R / 40) + L
eligible when distance(normalOrbitTarget, mobCenter) - mobRadius < range
attractedTarget = mobCenter
```

即“是否能获取”比较**正常轨道点到mob边缘**，实际施力朝**mob中心**；不把当前花瓣位置、花朵中心或mob接触圆上的最近点混为一谈。边缘距离只减mob半径，没有再减petal半径。Lentil每件Mythic +48，三件144、两件96；这是当前客户端导出的距离，不再乘8，也不是百分比。

筛选样本的以下边界均已减L，只列基础项。获取列是最大的已确认获取距离，自由列是最小的自由候选距离；自由候选数按花瓣/step/mob计，一个step可贡献多个候选。

| R | 拟合基础范围 | 最大获取 | 最小自由 | 获取数 | 自由候选数 |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 40 | 27.000000 | 26.976615 | 27.425857 | 47 | 24,655 |
| 65 | 34.418382 | 34.416265 | **34.322417** | 340 | 380,140 |
| 280 | 71.435285 | 71.190362 | 71.658521 | 61 | 22,002 |
| 295 | 73.323768 | 73.036450 | 73.428083 | 134 | 54,647 |
| 370 | 82.117294 | 79.900027 | 83.003723 | 28 | 7,923 |
| 385 | 83.765297 | 83.598604 | 84.808708 | 91 | 25,458 |

**R65的获取/自由极值没有形成严格不交叠的区间。** Light6539283在tick3754624仍走自由力，正常轨道点到Scorpion38410395边缘为178.322417，L=144，基础距离34.322417，比拟合阈值小约0.095964。其自由力残差约0.000000888、mob力残差约0.038860，不能因不符合公式而删掉。机器报告保存sequence、偏移、三帧坐标和相位锚点。

全部筛选组中，精确公式反例1个，偏差超过0.15单位的反例0个。这支持可复用的局部模型，但没有证明普适精确公式。目标资格、时序和未识别状态仍可能造成差异；不能给表格人为添加容差后声称“上下界完全一致”。没有被力方向唯一分离的样本也不用于硬定阈值。

### 约200ms保持时间，不能解释成200单位

三条互相独立的活体Scorpion释放链如下。获取tick和自由tick指该端点开始的施力step；elapsed从首次获取施力step的结束端点计量，与生产更新中`elapsed`推进的约定对应。

| 花瓣 | 获取tick | 首次自由tick | 最后保持elapsed | 首次自由elapsed |
| --- | ---: | ---: | ---: | ---: |
| Light38276177 | 3758992 | 3759000 | 193.179ms | 218.318ms |
| Light39005371 | 3764810 | 3764818 | 183.925ms | 209.385ms |
| Light32094235 | 3764974 | 3764982 | 189.695ms | 217.883ms |

它们与约200ms计时相容，离散端点共同夹出约193.179–209.385ms的范围；没有唯一识别内部计时器的端点和更新先后。首段包含攻击收回，仍在owner-edge大于550时短暂继续追踪，因此旧“花朵到mob边缘小于200”的规则无法解释；Sewers在owner-edge约79及204的释放提供无Lentil对照。

本次采用的生产状态更新为：

1. 每tick计算合格候选；新目标或保持已到期且再次获取时，设定`attraction_until = elapsed + 0.2s`。
2. 同一目标持续合格时继续施力，**不会每tick无条件把计时续满**。条件持续满足可跨多个计时窗口继续获取，200ms不是总吸附时长上限。
3. 暂时没有新候选而旧目标仍存活、在地上且计时未到时，继续朝旧目标当前中心施力。
4. 条件失效且计时到期后恢复正常轨道目标；目标HP0、删除、地下等立即结束保持，保留花瓣已有速度。

计时从获取开始，不保证离开范围之后还能再保持完整200ms。多目标时目前在合格集合内按“当前花瓣到mob边缘最近”排序；这项仍是本地策略，录像没有隔离原服优先级，不能称为已恢复。资格排除也仅对已覆盖的花瓣类别采用，不能据此推广至全部特殊花瓣。

### 长时间贴住的花瓣仍在运动

原Petal-Attraction的Ultra Bone731021在Unusual Dummy885050周围提供连续活体对照：154717–154737的21个端点持续约809.390ms，HP255、死亡bit0，贴在半径和约44的接触圆上，期间绕过约2.534圈。用同一中心弹簧、端点径向推出并保留速度，可以连续复现接触轨迹；它不是停在固定接触点，也没有0.2秒自动弹开。

详见 [长期吸附与接触分析](desert-prolonged-attraction.md)，其中分列活体、首次HP0与随后删除。154738首次HP0后仍可见的缓慢离开属于退场阶段，不能拿来拟合活体吸附解除。原client的消失/放大/fade规则也必须与物理transform分开。

接触位置处理保留既有录制校准：自由积分端点落入`mobRadius+petalRadius`时，沿该端点径向推出到圆周，速度保留；端点已翻过中心时会出现在远侧。扫掠穿过但端点在外的情况仍可产生伤害，不把端点拉回首次接触点。Sandstorm对非花朵实体的穿透例外沿用原client当前规则。

## 实现、观测回归与复算

本轮更新 [petal_abilities.cpp](../../server/world/petal_abilities.cpp) 的共享单步弹簧、轨道目标、范围和计时；[world_instance.hpp](../../server/world/world_instance.hpp) 的默认攻击半径与目标到期状态；[combat.cpp](../../server/world/combat.cpp) 的Third Eye派生属性；[rules.json](../../data/rules/rules.json)同步正式host配置；输入旋转见专项报告。未给原client增加画面。

新增六段Desert fixture，共46个观测点、40步：

| 场景 | tick范围 | 独立外部相位回放最大位置误差 |
| --- | --- | ---: |
| attack-retract-held-release | 3758990–3759001 | 0.039243 |
| third-eye-held-release-a | 3764808–3764821 | 0.014389 |
| third-eye-held-release-b | 3764972–3764985 | 0.032104 |
| native-step-over-45ms | 3748460–3748461 | 0.0000936 |
| stretched-orbit-return | 3766371–3766372 | 0.000325 |
| slow-orbit-control | 3732312–3732313 | 0.0000157 |

Python回放使用独立相位和反推初速度。C++ [petal_recording_test.cpp](../../tests/native/petal_recording_test.cpp)再经真实`WorldInstance::step`连续重放：只提供花朵和mob每步开始时的原始端点、输入及dt，**不逐步重置花瓣位置或速度**，逐步坐标容差0.05。移动mob替身冻结其本步起点来隔离AI，首段止于3759001；继续到3759002后冻结替身会制造原场景没有的接触，不能将该人工误差当成弹簧误差或据此放宽容差。

[desert_physics_test.cpp](../../tests/native/desert_physics_test.cpp)另覆盖半径组合、输入/Cog、六组获取边界、保持到期、同目标不逐tick续满、脱离惯性，以及死亡/地下清锁。这些合成检查验证采用模型的实现，观测fixture负责检验模型与真实端点的一致性。既有Petal-Attraction和Sewers接触/回轨fixture继续运行。

从仓库根目录复算（默认从原录像重建；可信本地pickle仅为加速选项）：

```sh
python3 tools/recording/audit/desert_petal.py
python3 tools/recording/audit/desert_physics.py
# 可选：使用本任务生成的已校验缓存
python3 tools/recording/audit/desert_physics.py \
  --world-cache /tmp/desert-world.pkl \
  --history-cache /tmp/desert-physics-checked.pkl
cmake --build build/world/native --target world_petal_recording_test world_desert_physics_test -j 4
ctest --test-dir build/world/native -R '^(world_petal_recording|world_desert_physics)$' --output-on-failure
```

审计会将Desert来源hash与装备证据比对；可选pickle本身没有独立来源认证，只能使用本任务从同一录像生成的可信缓存，不能换用旧提取缓存或其他build。当前未恢复的内容包括精确原服范围公式、所有目标资格例外、多目标优先级、计时器唯一内部顺序、全部移动目标接触响应和死亡漂移常数；这些限制与机器证据一同保留。

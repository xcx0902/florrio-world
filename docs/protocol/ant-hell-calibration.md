# Ant-Hell 录制：Mob 半径与 AI 校准

依据 `data/local/recording/Ant-Hell` 的 WebSocket 数据和 canvas 录像。
本次录制前约 114 秒仍在 Garden，因此范围包含前段 Garden 与后段 Ant Hell 中出现的全部 17 类 Mob。
原始事件 SHA-256 为 `61452f3ae9689989d0c4feac6adee0595a5a1b2775b94c75c248fde4c22835d8`，
客户端 build 为 `b7216fcfdce20df7d438dec9bec4a7284e66f6f3`。

2026-12-11 [Worm / Queen Ant 警戒专项](../recording/ant-hell-aggro.md)补充了
Common / Legendary 的相邻 tick 起警边界：Queen 中心距离拟合 `150+7.5r`，
Worm 为 `425+9.25r`。其它稀有度仍是本地外推，下文早期未测定项以专项为准。

## 取证方法

- 解码 11,718 个 world snapshot；只有布局已确认且下一记录边界检查通过的 full 记录进入半径统计，
  共 4,252 条、58 个物种／稀有度／阵营组合。保存原始半径浮点字节，不按截图估算碰撞半径。
- full 组件按照原 `client.wasm` 提取的 reader 对齐：health 三字节、style 两字节、
  component 8 为零载荷 marker、component 15 的 linked entity 位于 Mob descriptor 之前。
  未确认的尾部只保留原始字节，不赋予玩法含义。
- 移动轨迹合并同一 world epoch 的交错连接，以同 handle 的坐标连续变化计算。
  速度使用邻近约 300 tick 的 tick→CDP wall clock 回归；Garden 约 25 Hz，Ant Hell 随时间变化，
  不能把每 tick 位移直接乘固定 30 或 60，也不能把网络批量到达误判为加速或稀有度倍率。
- 主玩家位置同时由 player body 和 camera 跟随坐标交叉校验；两者 8,554 个同 tick 样本一致。
  camera handle 不能当作玩家身体 handle。
- 30 tick 窗用于稳态追击；闲逛含加减速及停顿，长窗均值会低估巡游目标速度，因此另看
  10／15 tick 窗并排除邻近高速追击转场。两种统计均保留，不能将长窗均值当作瞬时速度上限。
- canvas 的 118–120、161–163 秒验证接近后的追击；201–205 秒验证野怪与小型友军共存及交战；
  334–336 秒验证 Worm 的钻地移动与出土停止。视频分段文件及段内时间写入 AI 证据文件。

## 校准结果

速度单位为 world units/s。表中的数值为录制支持的近似目标值；未测定项目保留现有行为分类。

| ID / Mob | Common 半径 | 移动与索敌处理 |
| --- | ---: | --- |
| 1 Rock | 25–50，本地范围拟合 | 保持静止；同稀有度大小随机，每次出生只抽样一次 |
| 3 Ladybug | 30 | 巡游约 120；保留稀有度门槛与受击反击 |
| 4 Bee | 25 | 巡游约 125；保留曲线巡游、正弦追击与稀有度门槛 |
| 5 Baby Ant | 17.5 | 巡游约 125，普通受击不改变其被动属性 |
| 6 Worker Ant | 20 | 巡游约 125、受击追击约 300；不主动追附近玩家 |
| 7 Soldier Ant | 20 | 巡游约 125、追击约 300；警戒范围随实测半径增长 |
| 8 Queen Ant | 40 | 慢速巡游本地拟合 90；野生追击上限未测定 |
| 9 Ant Hole | 40 | 保持静止及现有召唤机制 |
| 10 Beetle | 40，后由 Desert 野生记录独立确认 | 本录像仅录到 Ultra 友军：半径 80、移动约 350；不作为野生速度证据 |
| 11 Hornet | 30 | 巡游约 90、追击约 300；保留导弹攻击 |
| 12 Centipede | 35 | 已观察巡游约 25；追击上限未测定 |
| 13 Centipede Body | 35 | 无战斗目标时也跟随真实前节；35 为本地追赶余量 |
| 21 Spider | 17 | 追击约 300；警戒约 1,200 为单次起动样本支持的本地近似 |
| 27 Bumble Bee | 30 | 持续飞行约 400，保留曲线移动及原有激怒规则 |
| 36 Dandelion | 30 | 保持静止及现有受击反击机制 |
| 40 Ant Egg | 30 | 保持静止及现有孵化机制 |
| 68 Worm | 30 | 钻地追击约 750，出土清空运动速度；闲逛 100 仍为本地选择 |

野生半径使用已验证的 Common–Super 倍率 `1 / 1.2 / 1.5 / 1.9 / 3 / 5 / 8 / 13`。
录制中的 Ultra 友方 Soldier Ant 半径 40、Beetle 半径 80，带 Mob flag 1；
最初仅据 Ultra 使用野生半径的0.25；2026-12-11
[全录像尺寸校准](../recording/summon-sizes.md)已以 Rare/Epic/Mythic/Ultra 对照推翻
固定比例，改用 Common 基础半径乘稀有度倍率的立方根。Beetle Common40 也由
Desert 野生 Common40..Ultra320 独立确认；本录像仍不构成野生 Beetle 的直接测量。

兵蚁警戒采用连续本地拟合：

```text
中心距离 < 300 + 8 × Mob 碰撞半径 + 目标碰撞半径
```

Common／Epic／Legendary／Mythic 在目标半径 25 时分别约为 485／629／805／1,125。
相应移动起动样本约为 479／609／791–816／1,126；起动包含转向与积分延迟，
误差约 30 单位。该公式是对录制的近似，不是恢复出的官方服务端公式，亦未测定 Ultra+ 的野生警戒。

## 运行时修复

- 允许按物种分别配置 `chaseSpeed`、`summonChaseSpeed`、`idleSpeed`，并在实际运动中只应用一次减速状态。
- `aggroRadius`、`aggroRadiusPerRadius`、`aggroIncludesTargetRadius` 提供上述警戒拟合；
  `aggroRadiusScale` 只应用一次，避免出生与索敌两个阶段重复缩放。
- `movementResponse` 用指数速度响应及其解析位移积分实现起步、减速与转向，避免结果依赖模拟步长。
  10 s⁻¹、Beetle 6 s⁻¹ 为本地平滑参数，录像没有给出官方精确加速度定律。
- 友方召唤物索敌野怪，忽略玩家及友军 NPC；无敌对目标时跟随当前 life 的主人。
  跟随停靠距离 220 为本地选择。野生 Mob 可以索敌友方召唤物。
- 召唤物身体与敌对 Mob 双向结算接触伤害，命中、击杀及贡献归属召唤者的 life，排除玩家和友军伤害。
- 花瓣／已消耗弹体造成伤害时，Mob 反击当前仍存活、同一 life 的主人；旧 life、死亡、离开世界的主人
  不成为新仇恨目标。存活召唤物直接命中时则反击该召唤物本体。目标死亡或失效后清除旧状态，召唤物恢复跟随。
- 百足虫节体跟随优先于无目标巡游；Worm 出土时清空缓存速度。

## 证据与验证

- [半径证据](evidence/ant-hell-radii.json)：物种、稀有度、原始浮点字节、事件号、handle、记录偏移与推断范围。
- [AI 证据](evidence/ant-hell-ai.json)：坐标端点、tick、CDP 时间、局部时基、速度分布、起动距离与 canvas 定位。
- `tests/fixtures/ant-hell-mob-records.json` 保存 81 条去除身份／认证数据的 Mob 原始记录片段；
  `tests/recording/ant_hell_radii_test.py` 验证 full 解码边界及覆盖的物种／稀有度组合。
- native 回归覆盖实际目录生成的显示／碰撞半径、Rock 种子复现、真实花瓣孵化尺寸、
  多体型兵蚁索敌、不同模拟步长的追击、召唤物敌我选择／跟随／接触伤害、击杀归属及旧 life 隔离。

2026-12-03 验证通过：全量 native 构建、`ctest` 17/17（含八张地图与迁移检查）、
recording unittest 17/17、catalog／behaviors 生成一致性检查及 `git diff --check`。

原始完整服务端状态机不在录制里。警戒迟滞、脱战计时、未出现的稀有度、Queen 追击上限、
部分技能的精确节奏仍未被本次证据确定；保留的 wiki 或本地参数不能冒充录制直接测量。

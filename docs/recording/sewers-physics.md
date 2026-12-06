# Sewers：花瓣轨道弹簧、移动中心与 Bubble 推进

2026-12-05。本文将已知弹簧模型与 Sewers 原始 websocket 坐标交叉核对，
说明本次改动的数值、执行顺序和不能由录像确定的部分。
吸附状态机另见 [sewers-attraction.md](sewers-attraction.md)，实体碰撞与 Rubber
另见 [sewers-collision.md](sewers-collision.md)。

## 输入与测量口径

- 原录像：`data/local/recording/Sewers/events.ndjson`。
- events SHA-256：`b31b50f411d719e37f89feaef3bf794ed17fb78b0f9e397352fa9499661a5f0b`。
- client build：`367f7f58cf1d58cdab9c5375804f83d84adb471f`。
- 范围：主角 flower51941168 的首条生命，tick `[3679411,3691610)`，只取 Sewers
  `.38`–`.42` 五路连接，共12270个world snapshot。开场Garden不参与合并。
- 时间：singleton32776的field85服务器毫秒时钟。`relativeMs`保留作事件定位，
  不用作跨socket的运动时间轴。
- 工具：[sewers_physics.py](../../tools/recording/audit/sewers_physics.py)。
  完整数值、12组移动中心见证及原记录偏移在
  [sewers-physics.json](evidence/sewers-physics.json)。

实体提取接受当前build的已知full/sparse布局，并检查记录结束后的实体边界。
本窗口识别14509个full、468123个sparse，另有1个不完整sparse候选。
静止实体可能不发坐标；未知布局不猜长度。这是有界轨迹分析，不能视为全部世界状态重放。
主角花瓣共94661组连续三个存活端点；不跨死亡、装填或缺tick的间断计算加速度。

## 使用的离散弹簧

令`p`为花瓣位置、`T`为目标、`v`为速度，时间`h`以毫秒计，`v`以世界单位/毫秒计。
与此前独立 [Petal-Attraction录像](../protocol/petal-attraction.md) 一致的模型为：

```text
d = |T-p|
a = unit(T-p) * 0.007 * clamp(d²/900, 0.01, 5)
q = 0.992^h
v_pre = v + a*h
p_next = p + v_pre * 125*(1-q)
v_next = v_pre*q
```

这不是每帧把位置线性插值到轨道，也不是锁定敌人后重新清零速度。
目标变化后原速度保留，因此会越过目标、绕回，或撞到目标远侧。
上述0.007、900和上下限是录制运动模型的参数；不能把它们称为从client恢复的服务端源码。
原client收到的是端点，服务端AI与物理积分并不在client.wasm中。

在未触及上下限的区间，用相邻三点`a,b,c`及时间差`h0,h1`反推：

```text
vb = (pb-pa) * 0.992^h0 / (125*(1-0.992^h0))
ab = ((pc-pb)/(125*(1-0.992^h1)) - vb)/h1
T  = pb + unit(ab)*sqrt(|ab|*900/0.007)
```

反推工具仅对`0.0001 < |ab| < 0.007*4.98`求目标，以避开饱和区和近零方向噪声。
碰撞也会改变位置，所以反推结果必须再用轨道结构或精确mob中心校验。
这里检验的是模型能否解释实际目标结构，并非任意三点总能拟合出一个“官方目标”。

## 轨道半径、角速度与取样阶段

对Light/Sponge/Basil/Bulb/Rubber/Talisman/Battery/Totem的可分类自由运动，
要求反推目标到花朵的距离落在40或65的±0.04内，得到77250组样本：

| 量 | 结果 | 解释 |
| --- | ---: | --- |
| 普通轨道半径65的样本 | 58335 | 指目标轨道，实际花瓣会因惯性偏离 |
| 防御轨道半径40的样本 | 18915 | 将重建默认35修正为40 |
| 半径绝对残差中位数 / p90 | 0.002646 / 0.009053 | 条件分类后的残差，不是全部94661组三点的误差 |
| 同姿态相邻目标角速度样本 | 72312 | 仅连续tick，剔除不在1–4 rad/s内的跳变 |
| 角速度p10 / 中位数 / p90 | 2.493779 / 2.499994 / 2.506156 rad/s | 将基础角速度2修正为2.5 |

非自由运动、接触、装填和未知记录不在上述77250组中；不能将未分类样本都算成模型失败，
也不能把已筛选残差当作全录像的无偏误差分布。攻击伸展、Faster jitter、Cog步进、
Dust弧宽等需要另行处理，不从这两个半径外推。

关键的执行顺序证据来自移动中的花朵。计算`b→c`这一步时：

```text
T = flower_position(b) + radius * [cos(phase_at_c), sin(phase_at_c)]
```

使用`flower(b)`时半径残差中位0.002646；误用已推进的`flower(c)`时为6.648648。
当前服务端先推进花朵控制/反冲，后更新花瓣，因此花瓣轨道中心应读
`owner_profile.previous_position`。Moon中心继续使用自己的独立锚点。
这也影响吸附开始时的正常轨道点，不应只修画面相位。

## 真实端点回归及边界

[sewers-moving-orbit.json](../../tests/recording/fixtures/sewers-moving-orbit.json)
保存Sponge、Basil、Battery三段移动中自由轨迹，每段9次更新；初速度来自前一真实间隔，
相位截距在本段观测中拟合。测试不逐帧重置花瓣位置，用生产弹簧连续积分，位置误差要求小于0.05。
因此它同时约束速度单位、阻尼、相位推进和移动中心；相位已拟合，不能将它称为从出生时刻
预测整条轨道的独立检验。

[sewers-attraction-motion.json](../../tests/recording/fixtures/sewers-attraction-motion.json)
另有防御首次吸附、普通首次吸附和持有目标后释放三段。纯运动反算最大端点误差分别为
0.003093、0.005208、0.001529。原版mob在下一端点也会移动；生产回归为隔离吸附，
逐tick提供已录的当前owner/mob位置，但该替身mob在步内固定。若固定替身导致额外径向
接触投影，则校验弹簧积分后的速度而非受人工接触影响的位置；其余步骤同时校验位置和速度。
目标句柄的锁定/释放每步都校验。该测试不能替代两边都自由运动的完整碰撞重放。

2026-12-06补充：[Desert单步与伸展回轨](desert-physics.md)已否定旧实现大于400距离的快速复位、
大于45ms的等长子步，两处分支均已移除。Sewers本节样本不触发旧保护，不能单靠本节判断它们。
圆形接触后的径向推出是独立碰撞阶段，不应混入弹簧系数拟合。

## Bubble是同tick速度冲量

九次Mythic四泡同步pop发生在tick3679619、3679639、3679660、3679680、3679700、
3679720、3679739、3679759、3679779。以pop前一tick为时间原点，拟合：

```text
P(t) = P0 + U*t + V*0.125*(1-0.992^(1000*t))
```

此处`t`以秒计，`U,V`以单位/秒计。扣除旧反冲残留后，每泡新增速度拟合为
1399.140–1402.863，中位1400.771，采用1400。方向为pop前一端点的
`unit(flower-bubble)`，所有pop向量相加；对侧Bubble可抵消。
新冲量必须在pop当tick积分，再保存衰减后的速度；只留给下一tick会漏掉首跳。

冲量模型位置RMSE为0.0197–0.0937；允许任意瞬移后匀速的替代模型为10.23–17.36。
第三个窗口独立扫描保留率，最优约0.99198/毫秒；0.992与数据精度相容。
这支持取消旧的460单位瞬移，改为与普通反冲共享的衰减速度。Moon获得同样新增位移和速度。
Mythic Bubble是直接测量对象，Magic Bubble沿用1400仅为本地外推，其按aim方向推进规则另由wiki提供。

每个pop的花瓣方向、首跳拆项和原始sequence/offset见
[sewers-bubble-impulse.json](../protocol/evidence/sewers-bubble-impulse.json)，
完整首跳算例见 [花瓣报告](../protocol/sewers-petals.md#bubble同-tick-速度冲量与持续衰减)。
对普通碰撞，0.992衰减有独立尾迹支持，但碰撞初始冲量与积分尺度仍有耦合；不能仅据Bubble
轨迹顺便断言所有实体碰撞的质量和200额外冲量已被精确恢复。

## 复现

```sh
python3 tools/recording/audit/sewers_physics.py \
  --output docs/recording/evidence/sewers-physics.json \
  --fixture-output tests/recording/fixtures/sewers-moving-orbit.json
python3 tools/recording/audit/sewers_bubble.py \
  --output docs/protocol/evidence/sewers-bubble-impulse.json
ctest --test-dir build/world/native -R '^world_petal_recording$' --output-on-failure
```

可选`--decoded-cache /tmp/sewers-all-world-frames.pkl`缩短重新解码时间。
缓存只用于本机加速；复现依据仍为原录像、build和SHA-256，提交的fixture不包含认证数据。

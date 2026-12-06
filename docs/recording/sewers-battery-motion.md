# Battery 电击后的移动：取消未经核验的固定冻结

2026-12-06。核对 `Sewers`、`Sewers-Battery` 原录像、cmd75 电弧、实体位置/HP 和
field85 服务器时钟后，**不支持“所有被电怪物立即停止约0.5秒”**。
原实现使用0.4秒，该值此前已标注为本地默认，未经过独立测量。

## 原实现造成停顿的原因

`combat.cpp::apply_petal_on_hit` 原来传入 `shockSeconds` 默认0.4；
`spawn_lightning` 同时设置 `shock_until`、清空 `knockback` 和 `velocity`。
随后 `update_mobs` 在计时器到期前直接跳过该怪物的 AI，并清空其运动惯性状态。
这会制造定时冻结，且中断寻路、转向和攻击；它并非从录像恢复出的机制。

当前客户端 Battery 导出只有伤害、跳数、三充能和2500ms回充等属性，没有眩晕时长。
英文 wiki `reference/wiki/en/petals/Battery.md#Function` 将其电击与 Lightning 类比，
而 `reference/wiki/en/petals/Lightning.md#Function` 的描述是：命中时瞬间重置速度，
实体仍受惯性驱动。正文没有给出0.4或0.5秒的停顿常数，不能将“briefly paralyzed”
扩写成整段 AI 停止。

## 取样方法与范围

可复算数据保存在 [证据JSON](evidence/sewers-battery-motion.json)，脚本为
[`sewers_battery_motion_audit.py`](../../tools/recording/sewers_battery_motion_audit.py)。

- `Sewers` 只审计主角51941168的第一条生命，连接 `.38`–`.42`，
  tick `[3679411,3691610)`，12270个快照；没有宣称覆盖整段54分钟录像。
- `Sewers-Battery` 使用主角50503564的连接 `.58/.59/.61/.62/.63`，
  tick `[3954140,3962105)`，8055个快照。两个shard分别测量，不按同编号tick混合。
- 电弧目标必须与该tick已解码的mob坐标相差小于0.01。相同目标的同tick多段电弧合为
  一次受击观察，沿完整电弧图追溯花朵起点，排除其他花朵的放电。
- 观察窗为电击前250ms、后800ms；要求相邻tick连续、服务器时差10–100ms、HP始终为正、
  没有死亡标志，且电击前净移动速度大于30。排除前后1.5秒内还有其他已解码电击的样本。
- 速度来自世界坐标差除以field85时间差，不能用跨socket包的到达间隔。
  同一服务器tick的多路接收延迟可相差数百毫秒，视频和网络的精确显示相位也有延迟。

最终留下 `Sewers` 54例、`Sewers-Battery` 4例，合计58例：Spider14、Fly14、Roach7、
Moth10、Silverfish13。它们在电击后的首个更新仍移动，前500ms没有完整静止的位移区间。
Garbage原本无主动移动；死亡实体、低血量降速和碰撞不作为眩晕样本。
脚本保留全部58例的摘要，另保存7例的原始电弧、实体记录、时钟字节和完整轨迹，供独立复核。

## 有区分力的实例

速度单位均为世界单位/秒。前速是观察窗内位移速度的中位数；“后速”是命中之后的第一个
完整更新区间；最后一列列出前500ms各更新区间的范围。

| 录像 / tick | mob / handle | 命中前后HP byte | 前速 → 后速 | 首次后续更新 | 前500ms速度范围 |
| --- | --- | --- | ---: | ---: | ---: |
| Sewers /3690552 | L Spider48567468 | 255→216 | 358.10→358.74 | 34.01ms | 357.76–359.73 |
| Sewers /3690495 | M Fly6642942 | 207→160 | 544.76→541.05 | 34.68ms | 382.94–545.88 |
| Sewers /3690900 | L Silverfish46869942 | 255→209 | 212.48→212.55 | 39.06ms | 210.98–213.32 |
| Sewers-Battery /3959099 | E Spider34525950 | 255→25 | 347.82→310.68 | 27.73ms | 287.28–310.68 |
| Sewers-Battery /3959282 | L Moth50340802 | 255→102 | 88.36→131.31 | 25.44ms | 131.31–459.61 |
| Sewers-Battery /3960499 | L Roach35311210 | 255→209 | 103.42→199.57 | 24.81ms | 199.57–682.66 |
| Sewers-Battery /3960499 | L Roach51225988 | 255→209 | 110.98→153.48 | 24.81ms | 153.48–685.54 |

Spider与持包Silverfish的稳速样本尤其能排除固定停顿。Moth和Roach则在受伤后马上转向、
加速，不能把这段正常的受惊/激怒过程解释为“停0.5秒后恢复”。

放大逐帧检查使用以下原始视频，截取电击包到达附近的−0.10、+0.08、+0.18、+0.30、
+0.50、+0.70秒；画面中的电弧、受击变色和相对地砖的持续移动与上述轨迹一致。

| 录像文件（均在对应录制的canvas目录内） | 事件相对该视频起点 |
| --- | ---: |
| Sewers / `9feb1832-b00e-4e4c-a2a6-0e3027b47d0c.webm`，Fly | 9.010885s |
| 同文件，Spider | 10.979814s |
| 同文件，Silverfish | 23.762466s |
| Sewers-Battery / `97cef433-b8d9-4789-9297-61b3d94e1f2c.webm`，Roach51225988 | 8.684632s |

本地放大拼图：`reports/local/sewers-battery-motion/recording-motion-zoom.png`。
拼图时间标记以包到达为零点，不能将其误当作原客户端收到包后恰好同一帧就开始绘制。

## 修复、验证与仍未确定的部分

Battery现在不再请求定时 `shock_until`，也不清空目标已有的碰撞反冲或速度。
`spawn_lightning` 仅在调用者实际请求正时长时执行原有冻结操作。
传入0表示撤销未经证实的本地冻结机制，**不是声称已恢复原服“眩晕时长=0”的隐藏常数**。

轨迹并不能唯一恢复内部控制输入、电击瞬时重置的具体变量或所有碰撞作用力。
因此本次修复不额外猜测一个新时长、减速百分比或阻尼值。其他电击来源仍需各自独立证据。

新增原生回归通过真实身体碰撞触发已装备Battery，对已经追击且带反冲的存活Spider放电；
与未放电对照组比较后续510ms的每tick位置，并检查其反冲保留。这个回归在修复前失败，
修复后通过。录像回归独立重解7例的cmd75、位置/HP和field85原始字节，再复算移动速度。

```sh
python3 tools/recording/sewers_battery_motion_audit.py \
  --output docs/recording/evidence/sewers-battery-motion.json
python3 -m unittest tests.recording.sewers_battery_motion_test
ctest --test-dir build/world/native --output-on-failure
```

# Sewers：远距离弹飞的根因与撞击反冲校准

本轮修复了碰撞速度的反馈放大、Rubber 的量纲、近墙小型 mob 的位置修复误判，
以及 Silverfish 建立 Garbage 附件时把位置跳变当成撞击速度的问题。
所有变化在服务端物理中完成，显示继续使用原客户端实体位置和原生反馈。

证据：[sewers-knockback.json](evidence/sewers-knockback.json)；
复现工具：[sewers_knockback.py](../../tools/recording/audit/sewers_knockback.py)。
数据为 `data/local/recording/Sewers/events.ndjson`，build
`367f7f58cf1d58cdab9c5375804f83d84adb471f`，SHA-256
`b31b50f411d719e37f89feaef3bf794ed17fb78b0f9e397352fa9499661a5f0b`。
本报告进一步校准了[此前碰撞审计](sewers-collision.md)保留的初始冲量问题；
此前的几何候选、异常样本和限制仍保留。

## 远距离弹飞的三个来源

1. 旧公式对仍重叠但已分离的 pair 再次反射速度，再把整个速度变化乘以 Rubber 系数。
   密集接触中，刚由前一个 pair 产生的速度会进入后一个 pair 的计算，造成反馈放大。
   在 18 个静止、初始重叠的普通动态身体组成的测试中，一枚 Legendary Rubber 可令
   首 tick 反冲速度达到约 `2.05×10⁷`，两枚达到约 `1.81×10¹²` 世界单位/秒，下一 tick
   即横跨数千单位。没有输入或 Bubble 为这部分能量提供来源。
   现在只对相互接近的法向速度交换冲量；分离中的残余重叠只作位置纠正。
   此项是程序稳定性修复，不宣称从录像唯一恢复了原服全部接触过滤和阶段顺序。
2. `reachable()` 曾至少按花朵半径 25 检查所有 mob。Common Fly 的真实半径为 14，
   即使实际身体未碰墙，中心距墙 14–25 时仍可能被判非法。随后 `free_near()` 搜索另一个
   空位，表现为跳位置。现在实体端点用实际半径检查，并按较小半径连到已有导航网格；
   搜索邻格的范围也补上 25 与实际半径之间的距离。墙内、越界和封闭区域仍需修复。
3. Silverfish 出生或拾取 Garbage 时立即建立父变换，Garbage 从旧世界位置跳到载体前方。
   旧代码以该跳变除以 tick 时长，向附近身体传递了虚假的大速度。现在将建立附件的跳变
   计入非物理位移；之后正常的跟随和转向仍参与接触，附件位置和原生 field44 不变。

## 时间、速度与撞击参数

时间取 singleton32776 的 field85 服务器毫秒时钟；不跨 socket 使用浏览器接收间隔求速度。
沿用独立 Bubble 和自由反冲尾迹支持的参数：`q=.992^dtMs`，位移核为 `G=.125*(1-q)` 秒。
位置给出的是区间平均速度，撞击交换的是衰减后的速度。对已扣除本 tick 反冲位移的
控制位移 `Dcontrol`，使用：

```text
v_contact = Dcontrol * q/G + K_retained
```

对恒定控制漂移 `U`，等价于 `v_contact = U*dtSeconds*q/G + K_retained`。
这解释了此前直接以平均位移速度反射时约一成的系统偏差，无须引入额外的恢复系数来补偿。
这是由轨迹拟合支持的状态换算，原服内部变量名和完整调度顺序仍未知。

保留半径平方质量权重和弹性法向交换，基础花朵冲量采用 **200 世界单位/秒**。
Rubber 导出值按加法进入额外冲量，拟合单位换算为 **1000**：

```text
Jflower = 2 * closingNormalVelocity * mobRadius²/(flowerRadius²+mobRadius²)
          + 200 + 1000 * sum(activeRubber.flower_knockback)
```

静止固定体使用既有固定体分支的质量约定。已有 Leech 接收缩放单独保留。
普通无 Rubber 接触的基础项为 200；一枚 Legendary 的 `+1.5` 将基础项变为 1700；
两枚为 3200。Rubber 不再乘在速度反射项上。冷却期间保留、PvP/Undead 例外继续使用
原 tooltip 与[本地英文 wiki](../../reference/wiki/en/petals/Rubber.md)的现行规则。
两枚的叠加是规则外推和程序回归，本录像没有受控的双 Rubber 对照。

## 21 次接触的校准和分段验证

复用此前几何筛选，接触点表面间隙绝对值不超过 .03，接触前 5 个端点的拟合
坐标 RMSE 不超过 .2，切向位置残差不超过 1。进一步要求花朵接触后 6 点的
坐标 RMSE ≤ .03、切向速度变化 ≤ 5、拟合控制漂移变化 ≤ 15，且反事实预测表明接近。
**筛选不使用任何冲量公式的误差**；所有被拒候选及原因也保留在 JSON。

共得到 1 次无 Rubber、20 次 Legendary Rubber 接触。无 Rubber 的 tick3680035
反推基础冲量 **198.674**，取整为 200。前十次 Rubber 接触拟合的导出值单位换算为
**1003.303**，取整为 1000；后十次用于分段验证。分组是事后划分的，模型结构提出时
已查看完整候选，因此这组结果不作为盲测或独立数据集的证明。

| 同一组 21 次接触的预测 | 速度变化 RMS 误差 / 单位每秒 | 最大绝对误差 |
| --- | ---: | ---: |
| 旧版平均速度、Rubber 乘整个响应 | 550.841 | 1147.164 |
| 改为加法，但仍用平均控制速度 | 85.454 | 157.857 |
| 加法且换算为衰减后速度 | 14.880 | 35.638 |
| 后十次分段样本，采用取整后的 200/1000 | 14.566 | 28.284 |

21 次反推基础冲量的中位数为 **199.927**。误差包含短窗口外推、Fly 正弦驱动、
未完整解析的其他实体和 mob 受到的花瓣接触，不能只用 float32 量化误差解释。
JSON 保留每次周围观察到的重叠，不把这些样本冒充完全隔离的双体实验。
半径平方速度权重与这组数据相容，但质量指数和所有固定附件响应尚未被唯一识别。

原生 field22 是“改变的装备槽”更新，不能用单包未出现 Rubber 判断它已经卸下。
工具逐次合并槽位变化，并排除 11–20 的 reserve。tick3681156 的 active3 明确为
`type62/rarity4`，后续装备更新保留它。原始 WS 再解码核验了这条装备记录，
以及样本引用的 **225 个 world 包、330 条实体记录、658 个显式坐标**。
这不证明所有未知记录已被解码。

本轮也直接从原始 events 重新解码并完整重建首生命的提取，结果与缓存路径的
21 次接触、全部筛选和拟合结果完全相同。

视频检查包括：

| canvas 文件 | 检查时间 / 秒 | 可见内容 |
| --- | --- | --- |
| `358d207c-021e-4425-962a-ae14ce3859d9.webm` | 22.8–23.7 | 十个 active 槽均可见，没有 Rubber；Bubble 配装下的接触与回退 |
| `9eb7197a-7204-43ad-ade2-025845c8bce7.webm` | 22.5–23.4 | active3 Legendary Rubber，受击后连续回退，附近仍有其他接触 |
| `372bc525-c144-43a1-8b54-d73fc7569ed5.webm` | 3.9 | active3 为单 Rubber，其余九个槽可见 |
| `5de5fcbf-44a4-46a4-8c90-39df22fe85e3.webm` | 24.0 | 怪群接触、单 Rubber 配装 |
| `79ad896d-7a81-454b-ac03-ca17b67acc2d.webm` | 24.3 | 后期仍为单 Rubber，active8 已换 Battery |

视频用于装备和视觉行为交叉检查；媒体帧与网络端点不保证严格同步，不用上述秒数
替代 field85 的物理时间轴。

## 回归与复现

生产回归将拟合的接触前速度输入实际双体接触，再以录像拟合的速度跃迁作比较，
容差为 45 单位/秒；这验证物理代码与测量的一致性，不是完整官方 AI 重放。
21 条自由尾迹另外逐 tick 使用生产反冲积分器推进，扣除拟合恒定控制漂移后，
每个真实端点误差要求小于 .15 世界单位。
稳定性回归覆盖 0/1/2 枚 Rubber、静止怪群、分离中的接触、三种 tick 时长的控制速度、
Fly 近墙位置、封闭位置修复和附件建立时的邻居反冲。
完整构建、25项原生CTest、79项录像Python测试及behavior生成一致性检查均通过。

```sh
python3 tools/recording/audit/sewers_knockback.py --verify-raw
cmake --build build/world/native --parallel 4
ctest --test-dir build/world/native --output-on-failure --parallel 4
python3 -m unittest discover -s tests/recording -p '*_test.py'
```

可以加 `--history-cache /tmp/sewers-physics-life1.pkl` 加速拟合；`--verify-raw` 仍独立
读取原始 events、维护 codec 状态并核对每条引用。输出只含物理数据和事件出处。

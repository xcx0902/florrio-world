# Petal-Attraction-2：持续吸附轨迹与 orbit 弹簧校准

本次以录像确认可见行为，以对应 WebSocket 中的世界坐标和服务端时钟做定量回放。
**持续吸附的 Corn 会沿 Dummy 外缘高速绕行，还会短暂离面再接触。** 现有共享弹簧、保留速度、
Dummy 接触时仅修正重叠位置的组合可以连续复现这些轨迹，无需增加专门的匀速绕行力或吸附衰弱计时器。
运动参数因此保留，并新增原始坐标驱动的服务端回归；实际修正的是接触伤害由每 tick 一次改为最多十轮逐击结算。

## 材料与提取范围

| 材料 | 身份或范围 |
| --- | --- |
| 录像、事件 | `data/local/recording/Petal-Attraction-2/`，10 段 canvas WebM |
| `events.ndjson` SHA-256 | `a635e65c481dbdbb2bff56ee598b4a0084474ccb4713cf078ff8c170d182ee0f` |
| build | `8446a53529c8f53465a40f7f69c48cf565c97db0` |
| [原 client.wasm](../../reference/8446a535/client.wasm) SHA-256 | `939a7deaf140663c709800868710cceb4e168a6f8e602c131cbc440097a3fead` |
| 原件分析 | `ev_950471efe516a24ba4b679d292c754e297be0e492f585cda14f7f6fa045c96d6`，存于 [REA 原件报告](../../reference/8446a535/evidence/client-update/rea-new-complete.json.gz) |
| [机器证据](evidence/petal-attraction2.json) | 时钟、输入变化、拟合统计、吸附状态转换、slot 耐久与记录定位 |

本段全部 **16,667** 帧通过指定 build 的传输解码，无错误；其中 5,974 个 world 帧，选取同一世界 epoch 1 的
5,683 帧。实体有界提取接受 1,786 条 full 和 48,896 条 sparse 记录，合并出 5,682 个服务端时钟端点，
无同 tick 状态冲突。另行提取 slot full 20 条、sparse 14,671 条，无冲突。

此处没有把未知实体布局猜成坐标：full 使用已恢复布局及后继边界，sparse 仅搜索已知完整句柄，
排除与 full 相交的区间，并验证下一实体头或终止边界。多个 socket 按世界 tick、sequence、offset 合并；
owner 的装备数组使用增量合并。没有宣称完整解码任意实体组件。

主要连接为 `page:13390.74` 至 `.78`。接收先后明显不同于模拟先后，例如 tick 165759 的记录在
`relativeMs=100944` 到达，而更晚的 tick 165766 在 `100494` 已到达。因此使用实体 32776 的 field 52
服务端时钟积分，不能用接收间隔或视频帧间隔替代 dt。

玩家为 owner **1223863**；以下 Corn 吸附窗口配装为 4 枚 Ultra Corn、2 枚 Mythic Lentil。
本局防御/中立/攻击理想半径为 **40 / 65 / 280**，攻击包含 Reach 的 150 延伸。
录像约 99–102 秒可查看首轮持续接触，约 148–151 秒可查看攻击姿态的吸附及回轨；这些仅是检索范围，
精确运动依据后述 tick 和原始记录定位。视频存在客户端插值、采样和连接到达差异，不用于恢复亚 tick 轨迹。

## 持续吸附时的运动

Dummy **34165** 的中心为 `(18796.099609375, 18032.099609375)`，半径 75；Corn 半径 17，
所以接触时花瓣中心至 Dummy 中心为 **92**。

实测后段端点如下。角度在屏幕坐标中计算，正负代表相反方向，不表示固定的绕行方向规则。

| Corn handle | 后段 tick | 七个间隔的累计转角 | 首次接触后的最大离面距离 |
| --- | --- | ---: | ---: |
| 1618928 | 165759–165766 | +291.496° | 32.320 |
| 1192001 | 165752–165759 | −295.418° | 32.645 |
| 1322961 | 165787–165794 | +296.011° | 30.509 |

这些后段样本都贴着半径 92 的圆面，径向差仅约 0.001 单位，但相邻 tick 仍常转动约 **42°**。
首次接触附近则可能一个端点跳到对侧，再离面约 30–33 单位、重新落回接触面。
这是一组离散端点的观察，不能据连线断言中间每一点如何运动。

![持续吸附、离面及吸附解除的端点回放](evidence/petal-attraction2-trajectories.png)

模型按以下顺序运行：获取目标时继续使用原速度；把弹簧的力目标改为 mob **中心**；完成一次原生 dt 的弹簧更新；
若与 Dummy 重叠，把位置沿当前中心连线推出到半径和，**保留弹簧速度**。下一 tick 继续用该速度。
接触位置修正与速度更新的组合自然产生上述绕行、跨面和再接触；绕行角速度及方向随状态和 dt 变化，不能固定为 42°/tick。
释放时只把力目标切回正在推进的自由 orbit 点，仍保留速度，因此会掠出、回摆，而不会立即回到理想圆。

这项位置修正结论由训练 Dummy 隔离；其他移动 mob 还包含质量、击退和碰撞速度响应，不能照搬为全部 mob 无反射。

### 连续回放及反例

每段只在起点以相邻捕获坐标推导初始速度。后续仅输入测得的花朵位置、姿态及原生 dt，
不重置花瓣位置或速度。相位由**测试区间以外**的自由轨迹锚点测得，排除整个区间及两侧各 2 tick，
避免用待测轨迹设定目标。

| 案例 | 连续 tick | 最大位置误差 |
| --- | --- | ---: |
| Corn1192001 长期接触 | 165728–165759 | 0.297576 |
| Corn1618928 长期接触 | 165735–165766 | 0.078602 |
| Corn3253918 释放及再次吸附 | 165725–165792 | 0.041454 |
| Corn1322961 长期接触 | 165760–165794 | 0.046748 |
| Corn3843690 后续生命获取目标 | 166690–166729 | 0.012924 |
| Corn1323518 攻击姿态释放 | 166960–167000 | 0.055121 |
| Corn2331056 攻击姿态释放 | 167000–167041 | 0.027940 |

7 段共 **283 步**，已通过真实 `WorldInstance` 回放。1192001 的瞬态对相位及坐标量化较敏感，
误差因此高于其他段；没有将其剔除。对同样的输入，在吸附/释放时清零速度使最大偏差升至约 100–184 单位，
接触时清零速度升至约 214–221 单位，见机器证据中的两个对照。

运动 fixture 只到最后存活端点；耐久与死亡另用 slot 数据检查，避免死亡淡出端点混入活体吸附模型。

## 吸附范围与保持计时

本段支持沿用 [Desert](desert-physics.md) 的局部模型：

```text
phaseNext = phase + 2.5 * dtSeconds
orbitTarget = ownerPosition[t] + R * (cos(phaseNext), sin(phaseNext))
eligible = distance(orbitTarget, mobCentre) - mobRadius
           < 27 * sqrt(R / 40) + sum(equipped Lentil attraction)
```

本次两枚 Mythic Lentil 各 48，合计 **96**；防御门槛为 123，攻击门槛约 167.435。
资格依据自由 orbit 目标点至 mob 边缘的距离，而不是当前花瓣位置至 mob 的距离。

新获取目标设定 **200ms** 保持期。同一目标保持到期且再次符合范围才续期；没有每 tick 把截止时间向后推。
范围外、旧目标仍有效时，仅在当前保持期内继续朝其中心施力；到期后恢复自由目标。
因此范围外的剩余保持时间通常短于完整 200ms，也不会因长期吸住同一目标自动衰弱。

例如 3253918 在 tick **165735** 获取，**165752** 释放，**165784** 再次获取；
攻击姿态的 1323518 在 **166975** 获取、**166991** 释放，2331056 在 **167018** 获取、**167028** 释放。
这些是该模型的转换点，并由跨转换的连续位置回放验证，网络没有直接发送“吸附状态”字段。

本段的单 Dummy 窗口不能唯一恢复范围公式、计时器内部实现及多 mob 优先级。
现有合格目标中按花瓣到 mob 边缘的距离排序仍为本地选择，不能视为本次已测定结果。

## orbit 弹簧参数复核

自由 orbit、吸附和回轨共用以下非线性弹簧；`h` 单位为毫秒：

```text
d = target - position
a = unit(d) * 0.007 * clamp(dot(d,d) / 900, 0.009999999776482582, 5)
vPre = velocity + h * a
q = 0.992 ^ h
positionNext = position + vPre * 125 * (1 - q)
velocityNext = vPre * q
```

位置更新使用加速后、阻尼前的速度。一个原生 dt 执行一次更新。
目标圆心取前一端点的 owner 位置，相位则推进到下一端点；改用下一 owner 位置会显著恶化运动匹配。

| 复核项 | 结果 |
| --- | ---: |
| 段外相位一致的自由样本 | 16,971 |
| 现有参数位置误差中位数 / p99 | 0.000876 / 0.001848 |
| 改用下一 owner 端点的误差中位数 / p99 | 1.263771 / 11.935692 |
| 独立相位联合拟合 | 5,008 样本、20 个相位 |
| 拟合阻尼 / 毫秒 | 0.9920000342483292 |
| 拟合 `125 × acceleration` | 0.874999151013403 |
| 固定 dragScale125 时拟合 acceleration | 0.006999993208107224 |
| 拟合角速度 | 2.499999974660349 rad/s |

上述结果支持保留 `.992 / 125 / .007 / 900` 及 `2.5 rad/s`。仅凭位置，125 与 .007 的个体数值
会随内部速度单位变化而等价，主要约束是乘积；自由样本距离在 3.634–66.892 之间，
没有独立触及上下 clamp，不能据此声称重新测定两个 clamp 常数。
自由样本分类仍条件化于基线反演及外部相位检查；联合拟合允许所有 20 个相位一起调整。

另有 handle2886184、tick169278 的 **46.837ms** 原生步长见证：一次更新误差 **0.000723**，
相同目标下拆成两个半步误差 **0.942272**。不能通过子步细分改变此弹簧。
6 段共 **61 步**自由 orbit 的连续服务端回归最大偏差约 **0.002577**。
正式 host 的 30ms 固定调度仍是原有工程近似，录像回归始终使用捕获 dt；本轮没有唯一恢复原服调度策略。

## 耐久与逐击结算

本 build 的 Corn 实体 field 4 在接触阶段保持 255，**不能用它当作 Corn 的剩余耐久**。
原件 `f1554` 的 slot 读取分支确认 field **11** 为 slot health，field **12** 为索引化花瓣句柄数组；
由此把 slot1487227 连到实体1618928。原 WAT 定位为 `world-new-f1554.wat.gz` 的 29918–30560 行，
记录字节片段另冻存在 [解码 fixture](../../tests/recording/fixtures/petal-attraction-2-records.json)。

该 slot 在 tick165747–165768 的 health 字节依次为：

```text
240 226 226 226 212 198 184 170 170 156 142
128 114 100 85 71 57 43 29 15 1 0
```

Ultra Corn 导出耐久 **145800**、伤害 **5832**，Legendary Dummy 伤害 **810**、护甲 **65**。
一次 810 损伤对应约 `255*810/145800=1.4167` 字节；十次对应约 **14.1667**，与多数损失 tick 的
14/15 字节相符。当前 [英文 Multihitting 页面](../../reference/wiki/en/mechanics/Multihitting.md)
也记载 2025-10-22 把每 game tick 上限从 1 提到 10，随后伤害改为按花瓣剩余生命缩放。

服务端因此按“花瓣攻击一次 → mob 反伤一次”最多重复十轮，逐轮应用护甲、闪避等效果，
下一轮读取更新后的花瓣生命缩放伤害。花瓣或 mob 死亡后不再开始后续轮次；已开始的致死交换仍保留该轮反伤。
Glass 的独立冷却、Lightning 特殊分支、飞行投射物及地面效果沿用各自规则。
本次单 Dummy 证据未隔离多目标是否共享每花瓣的命中次数上限；当前实现按每个检测到的花瓣/mob 接触对限制十轮，
这一多目标计数范围仍属于本地选择。

有些 tick 虽然渲染端点靠近表面，却没有 slot 损失；端点位置不能证明整个步长中的伤害接触。
1618928 的死亡 render flag 在 tick165767 首次出现，slot 零值在165768出现；量化末尾还有1字节，
所以这段不用于宣称精确的未量化 HP、恰好180击或唯一的内部同步顺序。
破碎应由接触耐久解释，本次证据不需要固定750ms自毁或吸附疲劳。

## 实现、验证与复现

运动实现位于 [petal_abilities.cpp](../../server/world/petal_abilities.cpp) 和
[spatial_constraints.cpp](../../server/world/spatial_constraints.cpp)；本次保留参数并补充证据说明。
逐击实现位于 [combat.cpp](../../server/world/combat.cpp)，交换信息保存在 `DamageEvent`，
避免按受击实体重排时变成十次满血伤害。

[native 回归](../../tests/native/attraction2_test.cpp) 覆盖 13 段捕获轨迹，以及十轮反伤、逐轮伤害缩放、
低耐久中途破碎、mob 致死后停止后续轮次。运动回归将 Dummy 伤害置零以隔离物理，耐久另用真实属性验证；
没有把人为保活当作死亡过程的复现。原客户端显示逻辑没有新增画面，以上图表为离线分析产物。

本轮完整验证：native CTest **25/25**、录像解码 **69/69**、协议 **10/10**，
`npm run protocol:check`、`npm run build` 及 `git diff --check` 均通过。

```sh
python3 tools/recording/audit/petal_attraction2.py \
  --output docs/recording/evidence/petal-attraction2.json \
  --attraction-fixture-output tests/recording/fixtures/petal-attraction2-attraction.json \
  --orbit-fixture-output tests/recording/fixtures/petal-attraction2-orbit.json \
  --fit-orbit \
  --plot-output docs/recording/evidence/petal-attraction2-trajectories.png
python3 -S tools/recording/audit/attraction2_orbit.py
cmake --build build/world/native --parallel 4
ctest --test-dir build/world/native --output-on-failure
```

仅 `--fit-orbit` 需要 NumPy/SciPy，`--plot-output` 需要 Matplotlib；默认审计及冻结 orbit 回放使用标准库。
审计校验源事件摘要，输出仅含游戏数据及定位，不包含鉴权或完整网络帧。

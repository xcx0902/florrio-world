# Ant-Hell：Worm / Queen Ant 警戒距离

2026-12-11 复核 `Ant-Hell`、`Ant-Hell-2`，以原始 WebSocket 中的警戒位切换、
同 tick 坐标及 canvas 画面校准。两份录像均使用 `b7216fcf` 客户端。
[可再生证据](evidence/ant-hell-aggro.json)保存录像 SHA-256、事件号、完整 handle、
实体偏移、原始记录字节、前后坐标及视频分段定位。

## 实测区间

距离均为**中心距离**。每组用相邻逻辑 tick 的“未警戒 → 已警戒”夹住边界；
两个端点双方的 x/y 都在该 tick 更新，Mob HP 字节保持 255。
四个起警画面均已检查，主玩家存活，装备栏没有 Poo。

| 物种 / 稀有度 | 实测半径 | 起警距离 | 前一 tick 未警戒距离 | 事件号（前 → 后） | 录像位置 |
| --- | ---: | ---: | ---: | --- | --- |
| Queen Ant Common | 40 | 448.787 | 457.506 | 12893 → 12918 | Ant-Hell 118.965s；bd76debb 段内 23.519s |
| Queen Ant Legendary | 120 | 1037.570 | 1057.863 | 37046 → 37086 | Ant-Hell-2 328.966s；f119c727 段内 3.986s |
| Worm Common | 30 | 690.304 | 713.533 | 16572 → 16577 | Ant-Hell 146.054s；ae6e670d 段内 20.076s |
| Worm Legendary | 90 | 1253.747 | 1260.354 | 35213 → 35237 | Ant-Hell-2 313.760s；367660e0 段内 19.348s |

并行 socket 按同一世界 epoch1 的逻辑 tick 合并，接收顺序不作为服务器先后顺序。
例如 Worm Legendary 的满血、未警戒 full 在事件 **35262** / tick **45680176**，
起警帧则为较早收到的事件 **35237** / tick **45680178**。
不能按事件号或 `relativeMs` 排序计算状态差分；后者仅用于定位画面。

Worm 的受伤后重索敌不参与拟合。例如 Ant-Hell-2 事件 4443 的两只 Epic Worm
HP 为 51/167，事件 6441 的同一只 HP 为 119；Ant-Hell 事件 31426 的 Mythic
HP 为 198。Common Worm 后续再次起警及首次进入视野就已警戒的记录也不用于边界。
其它玩家、友军召唤物、死亡后停留的镜头都可能让“距主玩家最远的警戒样本”失真。

## 服务端拟合

此前两物种都沿用通用范围。现在使用已有 `aggroRadius` / `aggroRadiusPerRadius`：

```text
Queen Ant：中心距离 < 150 + 7.5 × 自身碰撞半径
Worm：     中心距离 < 425 + 9.25 × 自身碰撞半径
```

Queen 的 Common / Legendary 为 **450 / 1050**，Worm 为 **702.5 / 1257.5**；
四者均处于上表各自的实测区间内。玩家的既有警戒倍率仍经统一索敌路径应用。
这两个公式是低复杂度的本地半径拟合，**不是恢复出的官方服务端公式**。
仅 Common / Legendary 有独立起警边界，其它档位为插值或外推。
没有不同目标半径的独立边界对照，不能区分目标半径项与常数项，因此不额外添加目标半径。
坐标是积分后的快照，扫描周期、判定与移动顺序仍可能移动边界，不能声称精确恢复阈值。
HP 255 也是量化值，无法排除低于量化分辨率的微小伤害。

## 原生状态字段

对原 `reference/b7216fcf/client.wasm` 使用已安装 REA / WABT 做离线核对：

- Wasm SHA-256：`5bd99d3ef8e20d6ca7fb61dcee4368373d8615cbf5526e541240ebe67e034633`。
- REA Evidence：`ev_5556cc457298582c32e25dc016da723b22da43b2520c24cd81f701cb4c88c951`；
  完整本地输出在 `build/analysis/ant-hell-aggro-wasm-rea.json`。
- 解码 WAT 的 SHA-256 为 `054a6009322a9144f62c7bbd35edc00676ad674c1e7c9e3b782ee3fc3efb61b9`，
  与既有 `build/analysis/client.wat` 相同。函数切片 `f1412.wat` 的 22657–22827 行
  按 `entity+59` 符号位解析状态组件引用，并读取一字节写入该组件 `+12`；
  `f2095` 的 mask bit23 安装 `f1477`，sparse86 写同一状态字节。
- 已确认 full mask `0x02c0806a` / `0x02c0c06a` 的尾部是两条 link、
  一字节状态、两字节 effect flags。状态 bit0（掩码 1）才是警戒；
  Queen 的状态 2 是活动位，Worm 的 effect 掩码 8 表示地下，两者都不等于警戒。

原件只用于确认解码路径；具体警戒距离来自录像。没有修改原客户端或新增画面。

## 复现与回归

```sh
python3 tools/recording/audit/ant_hell_aggro.py
python3 -m unittest discover -s tests/recording -p 'ant_hell_aggro_test.py'
cmake --build build/world/native --parallel 4 --target world_behavior_test
ctest --test-dir build/world/native -R '^world_behavior$' --output-on-failure
npm run behaviors:check
```

Python 回归直接重解证据中的 full/sparse 字节，复核坐标、HP、状态、记录长度和四个距离区间，
无需本地原录像。Native 回归使用真实 catalog、物种尺寸和花朵身体，检查每个区间的两端，
防止通用范围过早或过晚触发；修改前八个检查中四个失败。

本次验证结果：

- 原始字节回归 **2/2 通过**，行为表一致性检查与完整 native 构建通过。
- 全量 native 首轮 **33/35 通过**。Queen 产卵夹具移入新警戒范围后会被初始花瓣
  提前击杀，已清空该夹具的装备，`world_behavior` 重跑通过，合计 **34 项通过**。
  未改动的 `world_social_rewards` 在 `update_drops` 中运行 412 秒后手动终止，
  该项未完成，未声称全量通过。
- 完整录像测试 **114/115 通过**。未改动的
  `recognizer_test.RecognitionTests.test_held_out_original_recovers_wire_facts_and_codec`
  仍因协议识别器漏出 `activate_bonus`（opcode 11）失败，与本次警戒参数无关。

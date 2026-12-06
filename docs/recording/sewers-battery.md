# Sewers / Sewers-Battery：Battery 连锁与逐次充能校准

本次先读取录像和对应 WebSocket 字段，再修复服务端。原生 client 显示逻辑未增加画面。
电伤颜色、Second Chance、花朵数字和毒伤反馈详见
[原生反馈报告](../protocol/sewers-native-feedback.md)；本页集中记录 Battery 的物理规则。

## 来源与解码范围

- 原版 client build：`367f7f58cf1d58cdab9c5375804f83d84adb471f`。
- `data/local/recording/Sewers-Battery/events.ndjson`：主角句柄 `50503564`。
- 只合并同一主角 shard 的连接 `.58/.59/.61/.62/.63`，服务器 tick `[3954140,3962105)`，共8055帧。不能将其他连接的同编号 tick 合并。
- [证据 JSON](../protocol/evidence/sewers-battery.json) 保留 events SHA256、命令 sequence/socket/tick/offset、实体状态与 charge 原始 hex。
- 命令尾有253处未知长度停止，实体边界遍历有529处停止；这些位置不视为完整回放。槽句柄建立后另外精确搜索、校验结束与下一条边界，补得2675条槽记录，避免把未解码的 charge 更新误判为“没有消耗”。
- 共301条可解码 cmd75，按同 tick 和相同端点去重后217条几何线段。不同 Battery 的同端点放电可能重合，去重数不能用作 charge 数。

## 每次触发消耗一个 charge

英文 wiki `reference/wiki/en/petals/Battery.md` 给出 charges=3、reload=2.5s；当前 client 导出还给出 Mythic lightning=2916、bounces=7。
但 wiki 正文“three lightning discharges at once”与本次录像的槽状态不符，以原始帧为准。

主角槽 `50835393` 链接实体 `46253854`，槽 field4 的首次状态变化如下；证据包含其他 socket 重发的相同值。

| tick | sequence / socket | field4 | 意义 |
| --- | --- | ---: | --- |
| 3954591 | 10617 / .61 | 255 | 3/3 |
| 3955650 | 原始记录见JSON | 170 | 2/3 |
| 3955806 | 原始记录见JSON | 85 | 1/3 |
| 3955912 | 16490 / .62 | 0 | 耗尽，field6链接清0，开始回充 |
| 3955948 | 16603 / .62 | 未重发 | field3=65535，链接新实体49392638 |

物理 Battery 实体的 health 仍为255，耗尽时才变0；逐发健康属于 loadout slot，不能降低物理实体HP来模仿。
服务器现在将 Battery/Nazar 的剩余充能按 `charges/maxCharges` 交给既有槽健康字段，第三次耗尽后才进入整体 reload。

`tick3955649` 首次放电只有槽50835393扣一发，其他三个槽保留充能，符合前一条链清空目标后后续 Battery 不空耗的行为。
同一 tick 多次身体接触可使一个槽消耗多发，不能将255→85直接解释成“一次两发”。
回充基础时长使用导出2.5s，现有 Reload talent 乘数仍生效；录像中的约1秒回充不能反写为基础时长。

## 首击与后续跳跃使用不同距离

录像支持以下参数化；600/300是被正反例约束的校准常数，未取得原服务端源码，不能宣称已从原服精确恢复。

- 首击：`中心距(花朵,目标) − 目标碰撞半径 <= 600`，不再额外加花朵半径。
- 后续：`中心距(上一目标,下一目标) − 两者碰撞半径之和 <= 300`。
- 候选顺序按上述表面距离选择最近者。
- 第一段视觉起点为花朵中心，后续连接上一目标；全部交给原生cmd75绘制。

| 样本 | tick / sequence | 几何事实 |
| --- | --- | --- |
| 首击命中 | 3956706 / 20106 | Rare Garbage55051285，半径60，中心距656.199700，花朵中心到边缘596.199700 |
| 首击未继续放电 | 3957606 / 24291 | Epic Fly33509830，半径26.600000，中心到边缘600.829555；后续两个活槽在观察窗口未扣充能 |
| 后续命中 | 3956038 / 17006 | Garbage54533509半径60→Moth47072431半径18，中心距375.996579，边缘间距297.996579 |
| 后续终止 | 3957421 / 23431 | Fly54035179半径16.800001→未命中Moth53448725半径22.5，中心距358.608011，边缘间距319.308010，链未达7目标上限 |

据此，首击阈值在 `[596.199700,600.829555)`，后续阈值在 `[297.996579,319.308010)`；选择600和300可以同时解释这些边界。
反例候选须在放电前已存在、仍活着，并排除本 tick 全部电弧已击中的实体。移动候选还要求两 tick 内有状态更新。
这避免把 Garbage 死亡当 tick 生成的 Fly、死亡动画、其他 Battery 已清理的目标算作有效漏击。

最近者选择也有区分力：`tick3957421` 从Unusual Fly50669965出发，选择 Rare Roach10542577（中心297.796504，表面235.996503），
而中心更近的 Rare Moth52175125（中心285.750877，表面246.450876）未被选择。按中心排序会得到相反结果。

## 修复与验证

`combat.cpp::spawn_lightning` 对 Battery 使用上述两段范围和排序；每次成功放电扣一发，逐条结算健康后让下一件选择尚存目标。
电伤保留 `DamageKind::lightning`，原生蓝字用cmd99 kind2；Fly的物理evasion不会作用于电伤。

`recording_combat_test.cpp` 覆盖首击599.9/600.1、后续299.9/300.1的阈值、Fly evasion=1仍受电伤、三次触发与耗尽回充、无目标不耗电。
`sewers_battery_test.py` 直接重解录像槽hex并核对255→170→85→0，复算几何边界与排序正例。
后续[移动专项核验](sewers-battery-motion.md)已确认：shock的0.4秒是未核验的本地默认，
与两段录像的连续存活轨迹相矛盾；现已取消Battery的定时AI冻结及强制清空惯性。
电击瞬时是否改变隐藏控制输入仍未唯一恢复。

原客户端浏览器回归 `tools/client/sewers-feedback-test.mjs` 也已通过：通过原生鼠标输入接触
一只物理evasion=1的Fly，实际解码出的槽健康依次为255、170、85、0，随后回充至255/65535。
其中初始默认满槽可没有slot实体，原HUD widget健康为1；首次非默认状态后再读取slot组件。
回归同时观察到原Canvas的`#36ffe7`数值绘制和原生闪电实例，确认Fly仍收到电伤，wire半径为14。
仅安排可丢弃账号装备和开发世界fixture，没有写原client内存或添加绘制；报告与截图位于
`reports/local/sewers-feedback/`。耗尽状态显式发健康0配合回充mask，不再回落为默认健康255。

复现：

```sh
python3 tools/recording/audit/sewers_battery.py \
  --output docs/protocol/evidence/sewers-battery.json
python3 -m unittest tests.recording.sewers_battery_test
node tools/client/sewers-feedback-test.mjs
```

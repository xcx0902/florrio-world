# Desert 旋转输入与记录边界

本次只使用 Desert 录像。`Petal-Attraction-2` 的 codec 尚未研究，未用于任何参数结论。

原始输入证据见 [desert-input.json](evidence/desert-input.json)，可执行：

```sh
python3 tools/recording/audit/desert_input.py --output docs/recording/evidence/desert-input.json
```

录像对应原客户端 build `367f7f58cf1d58cdab9c5375804f83d84adb471f`。主世界为 epoch 1、物理连接 `page:28257.69/.70/.71/.72/.74`；camera handle `34024627` 跟随主角 `37791491`。早先连接的 tick 属于其他世界，不能只按 epoch/tick 合并。

## 旋转设置不是未知占位字段

原客户端 f1976 将地址 `5607916` 的 float 设置限制在 0～1，乘 255 后向零截断，再写入移动输入中的单字节。f586 的默认值为 float32(1)，所以正常默认字节为 **255**。f1360 是设置函数；f2389 切换配置时从配置的 offset 920 恢复它，按键调整时每秒增减 1。报告保留了原 WAT 的行号、片段和压缩源 SHA-256。

录像中可完整解出的去重输入有 28,296 条。135 条字节为 0、28,133 条为 255，另外 28 条构成一次连续上升：

|事件序号|录像相对时间|旋转字节|观察|
|---|---:|---:|---|
|1482|57.188 s|255|本次世界最早可解输入|
|24308|214.087 s|0|与 loadout 53 的第二次切换在同一帧|
|25031|218.818 s|7|开始上升|
|25161|219.764 s|248|逐帧上升|
|25163|219.800 s|255|恢复上限|

这与配置恢复及每秒调整一次完整范围的原客户端逻辑一致。仅凭网络帧不能确定具体按键动作，也不能把这次变化解释成已观测到 `/rot-speed` 聊天命令。

英文维基 `reference/wiki/en/mechanics/Chat.md` 的有效 `/rot-speed` 条目明确说明 0 保留 30% 正常转速，1 为正常转速。结合 Desert 中无 Cog 时测出的 0.75 与 2.5 rad/s，服务端使用：

```text
rotation multiplier = 0.3 + 0.7 × rotationByte / 255
```

其中字节编码来自原客户端，服务端倍率来自维基与录像运动校准；不将服务端轨道积分公式宣称为客户端恢复代码。`PlayerInput::field3` 现在默认 255；被接受的输入将倍率保存到 `PlayerRecord::orbit_speed_control`，没有新输入的 tick 持续使用该值。过期序号、旧控制连接、旧生命均不能覆盖它。同连接重复 join 保持设置，更换控制连接和重生恢复默认，等待客户端的新输入。

## 轨迹提取的可信边界

[desert-boundaries.json](evidence/desert-boundaries.json) 逐项记录 permissive reader 的误匹配、包内偏移和包围它的完整记录。它不是完整世界重放。

原来的精确 handle 搜索虽要求完整字段终止和下一个合法 header，仍可能把完整记录内部的 owner/segment handle 当成稀疏记录。98 处同 tick 冲突全部可如此解释：56 处位于 mob full 内，42 处位于 Scorpion type-3 projectile full 内；涉及 20 个 handle，全部是 Desert Centipede body 或 Scorpion。主角本体与其花瓣在这些已证明重叠中均为 0。

不能只删除冲突 tick。错误字段会一直保留到后续真正更新：重算前后有 128 个 `(handle,tick)` 状态不同，其中 31 个坐标不同。例如 Scorpion `35952861` 的错误坐标只持续 `3742002..3742006`，但 health/renderFlags 持续污染至 `3742093`。报告按字段列出完整污染区间。

反过来，纯 geometry full 的任意扫描也可能误匹配连续位置浮点数。Desert 有四帧出现这种情况；如果将其作为锚点，反而会漏掉六个有效花瓣坐标更新和一个 mob 更新。`boundary_rows` 现在只在已经建立的记录边界上读取纯 geometry full。真实录像字节回归保存在 `tests/recording/fixtures/desert-boundary-records.json`。

正式物理分析可复用：

```python
from tools.recording.audit.desert_boundary import extract_checked
history, clocks, report = extract_checked(decoded_world_frames)
```

也可从原录像直接生成，或提供可信的本地 decoded-world cache：

```sh
python3 tools/recording/audit/desert_boundary.py \
  --history-cache /tmp/desert-physics-checked.pkl \
  --output docs/recording/evidence/desert-boundaries.json
```

该函数先用所有 world-parent、带 mob/petal/projectile descriptor 的已验证完整记录保护跨度，再校验每个精确 handle 稀疏候选的字段终止、后续 header 和非重叠关系，最后重新累计状态；不先筛掉其他玩家花瓣或弹体。这样可保留未知完整记录之后仍可独立验证的已知 handle 样本。未知 full schema 仍可能隐藏未解析内容；零已证明重叠只代表当前完整布局覆盖内的检查结果，不构成全量解码保证。

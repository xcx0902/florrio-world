# 当前构建的实体投影

本文适用于 2026-12-06 观测的 build `8446a53529c8f53465a40f7f69c48cf565c97db0`。实现为 `server/wire/projection.hpp`、`combat_projection.hpp`、`equipment_projection.hpp`，版本定义集中在 `protocol/builds/*.json`，`protocol.hpp` 为生成绑定。机器可读字段与原指令范围见 [projection-fields.json](projection-fields.json)。2026-12-04 文档冻结在 `reference/2026-12-06/evidence/client-update/baseline-docs/`；历史字段编号不能用于当前构建。

## 世界帧边界

外层 codec 解开后，S→C world_snapshot1 按以下顺序读取。世界消费者为 `f1554`，应用分发为 `f4902`，内嵌命令消费者为 `f2357`。

| 顺序 | 类型 | 含义 |
| --- | --- | --- |
| 1 | u8=1 | world_snapshot opcode |
| 2 | varuint | epoch |
| 3 | varuint | tick |
| 4 | varuint | 客户端可靠请求累计 ACK |
| 5 | varuint | blockBytes，从删除数量开始到实体 u32 零结束符为止 |
| 6 | 删除区 | varuint 数量，一个 skip u8，每项 u32le 完整 handle |
| 7 | u8 | 第二个 skip，当前发0 |
| 8 | 实体记录 | 下文定义 |
| 9 | u32le=0 | 实体序列结束 |
| 10 | u8 | 第三个 skip，当前发0，不计入 blockBytes |
| 11 | 命令流 | 每项 varuint 应用 tag 及一条 `f2357` 命令；raw0结束 |
| 12 | 两个 u8 | skip，当前发0 |
| 13 | varuint | 原件消费但业务含义未确认，当前发0 |

skip 字节不能仅因本地发0就命名为保留 flag。无删除、无实体时 blockBytes=7。实体零结束符之后仍有五个尾部零字节，不能截断。原件最终按消费游标重新 XOR 缓冲；不完整尾部可能改写相邻排队消息。

实体正文仅对严格较新的 tick 应用；旧 tick 路径按 blockBytes 跳过删除和实体，再消费内嵌命令。内嵌命令 tag 使用 tick+1，使效果只在其投影比旧最大 tick 新时生效。世界回执只证明帧头被读到，完整画面另需原客户端验证。

## 实体头和初始 full

每条记录先写 u32le 完整 handle，再写 u8 header。原件把 header XOR87 后解释：

| 解开后的 bit | 行为 |
| --- | --- |
| 64 | full固定字段顺序 |
| 8 | arriving 原生到达动画 |
| 128 | 跳过组件安装列表 |
| 4 | 安装列表改为固定 u32le component mask |

因此普通 sparse/header87、full23、full+arriving31。非 mask 模式使用递增 component ID：对正差分 XOR1 后写 varuint，raw1结束。mask 模式读固定四字节 u32le 并清除高两位。

当前服务端唯一使用的 full schema 是组件3(radius)和5(transform)，列表编码 `02 03 01`，等效固定 mask 为 `0x14`。其正文严格为19字节：

```text
u8 radiusFlags(0), f32 radius, u32 parentHandle, f32 y, u16 angle, f32 x
```

完整包顺序与旧版不同，字节数相同，不能由 sparse 顺序或包长度推导。角度按 `2π/65535` 转换，坐标用普通世界(x,y)。初始 full 的半径用于建立插值前值；新实体不应仅靠 sparse radius 从0插值。证据见 `reference/2026-12-06/evidence/client-update/full-audit.json`。

首次掉落可用 arriving31 触发原生到达动画，已有实体不重复标记。其他组件的完整 full 正文尚未确认，helper 不猜测写入。

## 当前服务使用的 sparse 字段

sparse 先发 header87 和空组件流 raw1，然后按递增 field ID 写差分 XOR1；raw1 结束字段流。字段会安装所属组件，未出现的字段保留旧值。当前确认范围为服务使用的46项。

| 字段含义 | ID | wire payload |
| --- | --- | --- |
| render_layer/render_flags | 1/2 | 各u8 |
| shield/health/health_flags | 3/4/5 | 各u8 |
| radius | 7 | f32 |
| slot_counter/recharge/index/health/flags | 8/9/10/11/13 | varuint/varuint/u8/u8/u8 |
| position_y/angle/position_x | 15/16/17 | f32/u16/f32 |
| petal_flags/descriptor | 18/19 | u8 / type varuint及非零type的rarity u8 |
| gaze/flower_flags | 20/21 | u8/varuint |
| talents/equipment | 26/27 | 14字节天赋位图 / equipment_projection.hpp |
| web_flags | 33 | u8 |
| name/name_metadata | 48/49 | 各NUL终止字符串 |
| monotonic_milliseconds/unix_seconds | 52/53 | 各f64 |
| segment_leader/map_resource | 60/61 | u32le handle / kind及seed两个varuint |
| loot_count/descriptor/flags | 64/65/66 | varuint / variant及descriptor / u8 |
| mob_flags/descriptor | 67/68 | u8 / type varuint及非零type的rarity u8 |
| camera_x/view_follow/view_zoom | 70/71/72 | f32/u32le handle/f32 |
| death_source/camera_y/view_flags | 73/75/77 | variant / f32 / u8 |
| mob_state/projectile_flags/projectile_type | 78/79/80 | 各u8 |
| petal_owner/attached_source | 82/81 | 各u32le完整handle |
| portal_color/effect_flags/status_labels | 97/98/100 | 三个RGB u8 / u16 / status_labels变体 |

同类型分支必须核对消费者。health4 与 shield3、slot_index10 与 slot_health11 均已独立纠正；早期候选 diff 中存在错误匹配。最终采用 `sparse-field-audit.json`，而非 `field-*-candidate-*.diff`。`status_labels` 的有界载荷实现见 `combat_projection.hpp` 和字段字典。

所属实体 field82 写 entity+148；跟随变换 field81 写 entity+136。旧版两个指针的语义恰好相反，不能按相同内存偏移匹配。原 world-transform 消费者 f452→f453 的递归父指针从+148改为+136。自由投射物保留 owner、清除 attachment，才能直接使用世界坐标；附着投射物使用 attachment 和相对坐标。

## 坐标和相机

transform X 是 field17，写组件+40；Y 是 field15，写+24；angle16 写+32。full 顺序是 parent、Y、angle、X，sparse 顺序是 Y、angle、X。独立消费者、世界缓存与不相等的 X/Y 回归共同核对坐标含义。

相机 X 是 field70，写 view+40；Y 是 field75，写+112。渲染消费者 `f2360` 核对两个轴。`camera_delta(view,x,y)` 按70/X、75/Y排序；follow71 本身不会补相机坐标，spawn、移动、代际复用及恢复均需同时维护相机。zoom72 和 flags77 独立；开始页 flags4/follow0，Ready 后 flags0/follow player，与 player 在同一权威 tick 提交。

## 地图、handle 和验证

region 实体建立原点 transform，用 map_resource61 提供嵌入资源 kind 与 seed；player 的 parent 指向 region，view 的 follow 指向 player。地图 kind 仍为 training_grounds0、garden1、desert2、ocean3、jungle4、ant_hell7、sewers17、factory19。地图 kind 与 field ID 是不同编号空间。地图几何来自 `reference/2026-12-06/embedded/maps/`。

本地 handle 低15位为slot、高位为generation。常用 player32769、view32770、region32771，player 下一代为65537。删除校验完整 generation；旧删除不能移除新代实体。动态实体、portal 与 HUD slot 共用回收池，切图不能重置分配游标并与现存 slot 冲突。

原件 codec500个样本、完整包顺序、46项稀疏字段和实际浏览器结果的最终索引见 [迁移报告](../../reports/client-update-2026-12-06.json)。历史旧 build 截图和通过列表保留其原始身份。静态原件、REA 与 WAT 身份见 [codec.md](codec.md)。

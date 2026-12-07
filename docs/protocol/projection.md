# 当前构建的实体投影

本文适用于 2026-12-06 观测的 build `4b854d78ea869acd61008ade02181ecdd4f72866`。实现为 `server/wire/projection.hpp`、`combat_projection.hpp`、`equipment_projection.hpp`；`protocol/builds/4b854d78.json` 定义编号与载荷，`protocol.hpp` 为生成绑定。47项已命名字段见 [projection-fields.json](projection-fields.json)，全部30个组件及未命名成员的读取边界见 [entity-components.json](entity-components.json)。前一构建 `8446a535` 的文档冻结于 `reference/4b854d78/evidence/migration/baseline-docs/docs/protocol/`。

## 世界帧边界

外层 codec 解开后，S→C world_snapshot1 按以下顺序读取。世界消费者为 `f1437`，应用分发为 `f4022`，内嵌命令消费者为 `f1983`。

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
| 10 | 两个 u8 | 实体后的 skip，当前均发0，不计入 blockBytes |
| 11 | 命令流 | 每项 varuint 应用 tag 及一条 `f1983` 命令；raw0结束 |
| 12 | 两个 u8 | skip，当前发0 |
| 13 | varuint | 原件消费但业务含义未确认，当前发0 |

skip 字节不能仅因本地发0就命名为保留 flag。无删除、无实体时 blockBytes=7。无命令时，实体零结束符之后仍有六个尾部零字节，不能截断。`8446a535` 在实体结束后跳过1字节，新版 `f1437` 跳过2字节，由规格常量 `transport.snapshot_trailer_bytes` 定义；新旧 tick 路径在这里汇合。继续发送旧的一字节分隔会吞掉首个命令 tag，例如 tag76/cmd36/handle0x8093 被读成 tag36/cmd19，从而触发原件 unreachable。对照与首次运行时 trap 见 `reference/4b854d78/evidence/migration/snapshot-command-trap.json`。原件最终按消费游标重新 XOR 缓冲；不完整尾部可能改写相邻排队消息。尾部结构来自原消费者的有界对照，不能由分发函数的结构一致推导整个调用图等价。

实体正文仅对严格较新的 tick 应用；旧 tick 路径按 blockBytes 跳过删除和实体，再消费内嵌命令。内嵌命令 tag 使用 tick+1，使效果只在其投影比旧最大 tick 新时生效。世界回执只证明帧头被读到，完整画面另需原客户端验证。

## 实体头和初始 full

每条记录先写 u32le 完整 handle，再写 u8 header。原件把 header XOR226 后解释：

| 解开后的 bit | 行为 |
| --- | --- |
| 1 | full固定字段顺序 |
| 8 | arriving 原生到达动画 |
| 2 | 跳过组件安装列表 |
| 64 | 安装列表改为固定 u32le component mask |
| 32 | 读取组件的扩展完整成员 |

因此普通 sparse/header226、full227、full+arriving235。非 mask 模式使用递增 component ID：对正差分 XOR1 后写 varuint，raw1结束。mask 模式读固定四字节 u32le 并清除高两位；共有30个可安装组件。

当前服务端使用的 full schema 是组件1(radius)和4(transform)，列表编码 `00 02 01`，等效固定 mask 为 `0x09`。其正文严格为19字节：

```text
u8 radiusFlags(0), f32 radius, u32 parentHandle, f32 x, f32 y, u16 angle
```

相较 `8446a535`，完整 transform 从 parent、Y、angle、X 改为 parent、X、Y、angle，字节数相同。角度按 `2π/65535` 转换，坐标用普通世界(x,y)。初始 full 的半径建立插值前值；新实体不应仅靠 sparse radius 从0插值。证据为 `reference/4b854d78/evidence/migration/entity-schema-audit.json` 与原件 `f1437`、安装器 `f1949`。

首次掉落可用 arriving235 触发原生到达动画，已有实体不重复标记。录制读取器另支持7种经原件核对的完整 mask：32、9、134217821、134225997、134220877、134483021、134221133。它保持 health/shield/flags 与 layer/flags 的公共读取结果，但按本构建的 flags/health/shield、flags/layer 线序消费。未实现的扩展 effects 正文和未知 mask 保持不透明，不能猜测跳过字节数。

## 当前服务使用的 sparse 字段

sparse 先发 header226 和空组件流 raw1，然后按递增 field ID 写差分 XOR1；raw1 结束字段流。字段会安装所属组件，未出现的字段保留旧值。当前确认并实现47项已命名字段。

| 字段含义 | ID | wire payload |
| --- | --- | --- |
| radius | 2 | f32 |
| flower_flags/gaze | 4/6 | varuint/u8 |
| talents/equipment | 8/10 | 14字节天赋位图 / equipment_projection.hpp |
| health_flags/health/shield | 16/17/18 | 各u8 |
| position_x/position_y/angle | 20/21/22 | f32/f32/u16 |
| petal_descriptor/petal_flags | 23/24 | type varuint及非零type的rarity u8 / u8 |
| slot_index/recharge/health/petals/counter/flags | 25/26/27/28/29/30 | u8/varuint/u8/有索引的8个handle/varuint/u8 |
| render_flags/render_layer | 31/32 | 各u8 |
| map_resource/mob_state | 34/36 | kind及seed两个varuint / u8 |
| death_source/view_flags/camera_y | 37/39/40 | variant/u8/f32 |
| view_follow/camera_x/view_zoom | 42/43/45 | u32le handle/f32/f32 |
| mob_descriptor/mob_flags | 46/47 | descriptor/u8 |
| effect_flags/status_labels | 48/51 | u16/status_labels变体 |
| name/name_metadata | 54/53 | 各NUL终止字符串 |
| web_flags/projectile_type/projectile_flags | 55/56/57 | u8/varuint/u8 |
| loot_count/loot_flags/loot_descriptor | 58/59/60 | varuint/u8/variant及descriptor |
| monotonic_milliseconds/unix_seconds | 63/65 | 各f64 |
| segment_leader/portal_color | 94/100 | u32le handle / 三个RGB u8 |
| attached_source/petal_owner | 101/102 | 各u32le完整handle |

同类型分支必须核对消费者。health17 与 shield18、slot_index25 与 slot_health27、camera_x43 与 camera_y40 均已独立核对；字段字典保留准确的原函数字行范围和消费者证据。projectile_type56 在线路上为 varuint，原件随后缩窄存入内存中的u8，不能把内存成员类型当作线类型。`status_labels` 的有界载荷实现见 `combat_projection.hpp` 和字段字典。

`mob_state` 是 field36、组件9、getter `f1419`；`web_flags` 是 field55、组件14、getter `f1418`。两者同为u8，必须用原生消费者区别：`f1429` 在组件14存在时绘制蛛网，而附着投射物 `f1328` 对源mob11/56/71直接查询组件9的状态位4。旧 `8446a535` 已有同一依赖，属于迁移时必须保留的既有契约；普通mob通过既有 `mob_state` 投影安装并更新真实状态，不额外添加动画默认组件。只按相同线类型匹配会把mob画成蛛网，并使附着投射物查询不存在的状态表而卡住。证据包含旧/新 `f1328` 的映射后逐指令比较。

所属实体 field102 解析后的指针写 entity+148；跟随变换 field101 写 entity+136。递归 world-transform 消费者 `f452` 沿 entity+136 计算，并以 entity+60 的 bit8 标记。自由投射物保留 owner、清除 attachment，才能直接使用世界坐标；附着投射物使用 attachment 和相对坐标。

## 坐标、相机和时钟

transform X 为 field20，写组件+24；Y 为 field21，写+28；angle22 写+32。full 顺序为 parent、X、Y、angle，sparse 顺序为 X、Y、angle。独立消费者、世界缓存与不相等的 X/Y 回归共同核对坐标含义。

相机 X 为 field43，写 view+112；Y 为 field40，写+48。渲染消费者 `f1986` 核对两个轴。`camera_delta(view,x,y)` 的API参数顺序保持x/y，线序按40/Y、43/X排序，对应tag `29 02 01`。follow42 本身不会补相机坐标，spawn、移动、代际复用及恢复均需维护相机。zoom45 和 flags39 独立；开始页 flags4/follow0，Ready 后 flags0/follow player，与 player 在同一权威 tick 提交。

monotonic_milliseconds63 写 renderer owner+40，unix_seconds65 写+64。`f1983` 对前者使用1000毫秒阈值，`f2604` 对后者使用43200秒周期；时钟的单位由消费者确认。

## 地图、handle 和验证

region 实体建立原点 transform，用 map_resource34 提供嵌入资源 kind 与 seed；player 的 parent 指向 region，view 的 follow 指向 player。地图 kind 仍为 training_grounds0、garden1、desert2、ocean3、jungle4、ant_hell7、sewers17、factory19。地图 kind 与 field ID 是不同编号空间。地图几何来自 `reference/4b854d78/embedded/maps/`。

本地 handle 低15位为slot、高位为generation。常用 player32769、view32770、region32771，player 下一代为65537。删除校验完整 generation；旧删除不能移除新代实体。动态实体、portal 与 HUD slot 共用回收池，切图不能重置分配游标并与现存 slot 冲突。

原件 codec500样本（476个合法样本）、完整包顺序、47项已命名字段、30组件清单及浏览器验证的索引见 [迁移报告](../../reports/client-migration-4b854d78.json)。历史旧 build 的录制、截图和通过列表保留其原始身份；NOV30、DEC04、DEC06 三个Python别名继续绑定历史 build，CURRENT 绑定本构建。静态原件与 WAT 身份见 [codec.md](codec.md)。

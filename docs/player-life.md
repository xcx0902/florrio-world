# 玩家控制与生命状态机

本文件是 `server/sim/player_input.hpp`、`server/sim/player_session.*` 与 `server/world/world_instance.*` 的契约。所有网络回调只入队；`WorldInstance::step(dt)` 在 tick 边界统一改变权威状态。

## 1. 状态转换

```text
        join(account, connection, spawn)
none ─────────────────────────────────► alive
  ▲                                      │  kill(life)
  │                                      ▼
  │                                   dead
  │                                      │  respawn(controller, old life)
  │                                      └────► alive (new LifeId + new EntityId)
  │
  ├── expire(account) / voluntary leave ──► departed
  └── disconnected ──► alive (no controller; reconnect reattach, same LifeId/body)
```

- `join` 首次创建 `LifeId` 与 `EntityId`；同一账号的第二个连接只重绑控制票据，不创建第二个身体。
- `reattach`/新物理连接只改控制票据；`LifeId`、`EntityId` 和位置保留。
- `kill` 只把身体标为非 alive，停止攻击/防御并记录死亡；旧输入仍以 `dead` 拒绝。
- `respawn` 先删除旧尸体，再分配**新 LifeId**、新代际身体与新控制票据；旧 `LifeId` 的输入为 stale。
- `disconnected` 释放控制但保留身体，允许重连；`voluntary`/`expired` 删除身体并进入 departed。
- Abandon game 的空请求 `leave_run` 和死亡界面 Continue 的空请求 `continue_after_death` 均退出当前生命，清除实体投影与 follow，再以 view flag 4 回到 Ready。region/view、epoch 与可靠请求序号保留。Continue 随后发出的 `leave_run` 在主页仍会得到确认。再次点击 Ready 才创建新生命及 wire 代际。
- Abandon 和死亡退出本局时释放小队席位，再次 Ready 尝试加入原队。留在同一页面时优先在本图最高级检查点重生，副图则使用本次实际入口。刷新或关闭页面后重新登录会清除该文档的检查点和副图入口，主页显示最后明确选择的主图，从该图出生点进入。

## 2. 输入命令

当前原版 `input` 命令的 payload 通常为 14 字节；buttons 使用 varuint，不能按固定 u8 定界。命令号以[当前协议规格](../protocol/README.md)为准：

```text
varuint buttons, f32 angle, f32 distance, u8 field3, f32 zoom
```

- `angle` / `distance` 是**从玩家指向鼠标世界点的相对极坐标**：方向为 `(cos(angle), sin(angle))`，距离为 `distance`（模拟单位）。原件输入 writer 用 `clamp(distance / 100, 0, 1)` 缩放预测速度；服务端相应取 `min(maxSpeed * dt * clamp(distance / 100, 0, 1), distance)`。基础最大速度按 Garden-Shortcut 与 Ant-Hell-2 的直线移动校准为 `312.5 units/s`，采样方法和精度边界见 [移动证据](protocol/evidence/flower-movement-calibration.json)。
- `distance <= movement.inputTargetStop (0.001)` 是显式停止，不移动。
- `buttons` 的 bit0/bit1 映射为 attack/defend（`input.attackBit=1`、`input.defendBit=2`），bit2 为教程状态。原版真实鼠标输入验证左键对应 attack，右键对应 defend；花瓣轨道的攻击/防御半径以独立规则控制。
- buttons 的宽 varuint 会完整消费；当前模拟只支持 8 位 flags，超出范围会显式拒绝。`field3`、`zoom` 保留但当前不改世界状态。
- 玩家身体投影始终使用角度0，脸部保持直立；模拟朝向通过独立瞳孔方向字段发送，attack/defend 通过独立表情字段发送。停止移动时也会同步按键变化，其他玩家能看到同样的表情。花瓣/弹体保留各自旋转。新玩家 health 满、shield 为0，后续 health 更新不增加 shield。
- 原件定期发送 `renderer_scale`，正文为单个 f32 显示比例。宿主完整消费并确认这条遥测。
- `leave_run` 之前可发送 `exit_status`，正文为单个 u8 状态上报。它同样被消费和确认，后续退出记录按可靠批次正常处理。
- 每条可靠记录带 `sequence`。同一连接的新序列才覆盖旧输入；重复/旧序列不重复移动。
- 输入在 `WorldInstance::step` 的 tick 边界消费；`LifeAuthority` 再次校验连接票据、`LifeId`、map/world 与距离上限。

## 3. 控制权限

- 一个连接同一时刻只有一张票据：`AccountId + LifeId + EntityId`。
- 一个生命同一时刻只被一个连接控制；每次新 document 的 hello48 创建独立逻辑组，清理前一文档的生命并由最新身份组持有控制权；同一组的 op49 物理池共用可靠序号和投影，短暂重连保留原生命和位置。旧身份组的输入、旧 op49 和离线清理不能夺回控制权；新文档 Ready 后只创建一个新活体。
- 被替换的旧 document 保持物理 socket 但只读：服务端看到 `sessions_.current` 为假时丢弃输入，并继续发送空的顺序快照防止原客户端因无流自动重连、再以新 document 抢回控制权；旧组不再收到任何世界投影。`tests/native/world_session_test.cpp` 的 `replacement_pickup_resume` 验证旧输入、旧 resume、旧 ACK 均不污染新 document。
- 旧 `LifeId`、旧代际 `EntityId`、旧 epoch/sequence 都不会命中新生命：`LifeAuthority` 返回 `stale_life`/`unauthorized_connection`/`dead`，`PlayerRegistry` 在移动前拒绝。
- 死亡后的连续按键只进入拒绝日志，不改变尸体位置；重生后旧 ACK/旧输入不会移动新身体。

## 4. 碰撞与移动

`LifeAuthority` 的 `MovementFilter` 由 `WorldInstance` 安装为 `GardenMap::resolve_move`。移动沿圆形身体的扫掠路径检查墙壁，并把剩余位移投影到碰撞边的切线以滑动；地图边界是实体边界。碰撞半径来自 entity profile（玩家基础半径 25，怪物按物种及稀有度取值），与 UI 绘制尺寸分开。

身体相互挤压按局部重叠深度和半径平方分配位移，每个身体每 tick 的分离路程最多为 `min(radius / 4, 160 * dt)`。拥挤时保留尚未消解的重叠并在后续 tick 继续分离，避免为寻找空地瞬移怪物。花朵可以穿过 shortcut 和休息区域，怪物的移动及生成会把这些区域视为阻挡；区域内和钻地期间的花朵禁用花瓣并退出怪物追踪。

## 5. 验收

- 原生：`tests/native/world_test.cpp` 覆盖 `join → move → duplicate identity → kill → dead input → respawn new LifeId → old life input rejected → voluntary leave/rejoin`、attack/defend/stop、确定性与碰撞样本。
- 浏览器：`npm run test:browser -- --case player-life` 用原版客户端验证四方向移动、attack/defend、停止、死亡后输入与重生新生命。`map-garden` 验证实际地图与生态投影。
- 表情专项：`npm run test:faces` 检查真实嘴型、攻击眼神、松键恢复和四方向瞳孔；普通 attack/defend 的状态染色插值必须为0，截图与报告写入 `reports/local/faces/`。
- 服务端保留零血尸体供原生死亡界面绘制，并发送致命一击的怪物类型和稀有度；来源未知时客户端显示本地化的默认提示。
- `tests/native/world_session_test.cpp` 覆盖实际协议批次、旧生命/旧 resume、唯一拾取与回执通知。`combat-death` 验证真实战斗阵亡、怪物死因、Continue 返回主页和点击 Ready 后的新生命。
- `movement` 验证初始满血、零护盾与四方向移动时脸部保持正向；`abandon` 在收到周期遥测后验证连续两次 Abandon → Ready → 新生命。原生测试另覆盖未确认退出投影的物理恢复与旧退出请求重传。

## 6. 残余未知

- 官方服务端的精确基础速度常量、加速度、停止阈值及 tick 率。当前基础速度是录像位置与实际到达时间的拟合值；不从录像 tick 编号假定固定 tick 率。
- 输入命令 field3/zoom 的完整游戏语义。
- 普通检查点、同图 Yggdrasil 救援、特殊地区和跨图生命切换的当前规则及校准边界见[持续世界](world-continuity.md)。
- 官方重复连接/旧连接策略；当前是本地“一个账号一个生命、一个控制者”的确定性策略。

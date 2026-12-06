# 冻结原客户端的地图切换投影

当前应用适用于 build `4b854d78ea869acd61008ade02181ecdd4f72866`，WASM SHA-256 `7d6966e957e9aab1ad1a084cac416002f1ec402a361933017fad4f2c6615203d`。本页下方 f1412／f2108 函数号、旧 ID 和 seq 轨迹均是旧 build 的历史证据，不可直接用于当前编解码。当前编号见下表；新命令consumer为f1983，原函数无负载边界已执行核对，完整清单见 `protocol/inventory/4b854d78.json`。具体本版UI通过情况以文末迁移报告为准。历史依据是已冻结的消费者、本地真实 socket 验收及下述官方录制；本地验收不等同于官方服务端规则证明。

| 用途 | 2026-11-30 录制 ID | 当前常量／ID |
| --- | ---: | --- |
| 地图资源字段 | 81 | `entity_field::map_resource`34 |
| 门 RGB 字段 | 73 | `portal_color`100 |
| 位置 x / y | 24 / 23 | `position_x`20 / `position_y`21 |
| 相机 x / y | 95 / 94 | `camera_x`43 / `camera_y`40 |
| 视图 flags / follow | 89 / 91 | `view_flags`39 / `view_follow`42 |
| 传送开始／结束命令 | 89 / 67 | `server_command::warp_start`98 / `warp_end`14 |
| 输入命令 | 65 | `client_command::input`7 |
| transform component | 4 | `entity_component::transform`4 |

2026-12-05 的当前 Sewers／Sewers-Battery 原始帧校准见 [入口与原生离场报告](../recording/sewers-portals.md) 和 [可复跑证据](../recording/evidence/sewers-portals.json)。当前入口是在源世界完成可取消的约1000ms计时；退出入口、失去控制或死亡会取消。既有 flower flags260 经292、356、324保留，不能用单独32/64覆盖外观。下面旧 build 的981ms及录制到达间隔只说明历史片段，不再用于本地980ms定时。

原始 2026-11-30 文档完整保存在 [归档](../../reference/367f7f58/evidence/client-update/baseline-docs/docs/protocol/world-transfers.md)。下面从旧版原件和官方录像恢复的状态机仍是实现依据；稀疏字段已按当前常量重新排序，原片段保留旧版本身份。

地图使用旧版 ECS component 22，安装函数 `f1066`；稀疏字段 81 交给 `f2092` 读取两个 varuint。第一个存为 region+12 的 u16 kind，第二个存为 region+16 的 u32 seed/cache key。读取完成同时把 region+20 的延迟资源引用归零，随后 `f1938 → f464(region+12)` 按新 kind 解析嵌入资源。因此普通静态地图可以由同一 socket 上的世界投影切换，无需自绘客户端或修改原件。

地图名称表在 Wasm memory 4391728，共 30 个 u32 C-string 指针，`f811` 按零起始索引分配 ID。完整表和逐字段证据见 [投影字典](projection-fields.json) 与 [原件指令证据](evidence/projection-static.json)。本批实际接入的 ID 如下。

| 地图             | kind |
| ---------------- | ---: |
| Training Grounds |    0 |
| Garden           |    1 |
| Desert           |    2 |
| Ocean            |    3 |
| Jungle           |    4 |
| Ant Hell         |    7 |
| Sewers           |   17 |
| Factory          |   19 |

地图资源名称与路由 ID 是两个不同身份。`map-0` 的标签同时列出 training_grounds、garden、crystal_room，不能当作单个实例 ID。名称表包含 pyramid（20），但没有对应嵌入 TMJ，故动态布局留为 unresolved，不以别图代替。

普通实体的地图归属由 transform parent 建立，`f812` 沿父实体解析 component22。切图必须先清理源世界实体及关联 owner、slot 和重播缓存，再安装目标 region、player 和 view；同一 projection 的删除段由 `f1412` 在实体记录之前消费。只清服务端缓存而不发删除会保留原客户端实体；无删除重发 region/view 也会在消费者列表中添加重复记录，已有 W1-unconfirmed 原浏览器证据表明这会令渲染器越界。

world tick 需要在同一 epoch 内保持递增。旧 tick 的实体正文受 `f1412` 的累计最大 tick 门控；可靠请求 ACK、物理回执与 projection baseline 是独立状态。新的目标 baseline 不应继承源 map 的待重播记录，旧 ACK 也不得确认尚未发布的新 baseline。服务端迁移 operation 与客户端 tick 的关联由应用层维护；operation 字符串不被当作新 wire opcode。

传送门与离场旋转另有本地官方录制依据：`data/local/recording/From-Training-Ground-To-Garden/`。seq331 的 Training Grounds 门包含 components 2/4/7/20/23，半径 100、图层 7、RGB `ffffff`；Garden 到达基线同样含白色门。冻结消费者 `f1412` 的稀疏字段 73 调用 `f1478` 安装 component20，并读取三个 RGB 字节，`f1430` 绘制多层旋转多边形。服务端将已启用静态路由的门接入此原生组件；未启用的目的地不显示入口。门句柄随源地图删除，重建时重新安装，普通增量和 Ready 循环保留现有门，避免重复组件。

传送花朵必须分为可见旋转与离场两个阶段。录制 seq18144（130415ms）先设置 flower flags32，保持 health177、renderer flags0、图层16和半径25；到 seq18300（131396ms）才变为 flags96、health0、renderer flags1、图层6，并清除 view follow，同帧花瓣 health0/renderer flags1；seq18303 随即将 flower flags 改为64。`f633` 对 `flags & 96` 启动旋转，但 `f2585` 会将 renderer flags1 的实体在150ms内淡出。因此从 flags64/renderer flags1 开始等待会跳过约981ms的可见旋转。

可见自转期间还必须继续发布 flower与petal的fields23/24，及跟随flower的camera94/95。录制多条物理socket会乱序到达，例如 seq18159 的tick41671313晚于tick41671316到达；按到达时间分析会误判轨迹。按tick排序后，花朵确实围绕门中心(10240,19968)运动；后段ticks41671337..43的轨道半径中位数47.888，平均角速度约−10.611 rad/s，此时客户端command65的移动距离已为0，不能归因于用户绕圈。花朵自身radius字段仍为25。同期花瓣位置也持续更新，不能仅保留flags32并冻结源世界所有位置。逐tick轨迹、去重后的输入与花瓣位置见[公转录制证据](evidence/portal-orbit-recording.json)。

seq18300 的实体终止符之后还嵌有命令89（`59`，无参数），其 tag41671345 为该帧 tick41671344 加1；随后四帧重复相同tag。冻结消费者 `f1412` 按此前最大tick去重，`f2108` 的命令89设置原生传送状态5104120；`f1951` 据此播放圆形收幕，`f2078` 同时抑制死亡界面。目标花朵基线 seq18459（132855ms）同帧命令67（`43`，无参数）清除此状态。两条命令必须随对应实体帧原子发送，避免 health0/follow0 与传送模式之间出现死亡界面。view字段89值2不作为黑屏指令使用；它与命令89属于不同字段空间。

当前自动入口先在源世界保留权威、移动输入和正常身体/花瓣/相机投影，持续约1000ms后才提交迁移。该常量位于两份当前录像的服务器时钟阈值区间 (976.068,1007.340]ms 与 (994.159,1022.654]ms 内。point入口半径采用100；Battery的相邻位置证据与上一个模拟端点判定相容，原服精确的判定阶段仍未恢复。离开门立即清除入口 bit32 和计时；到达后的新生命必须先离开返回门才能重新触发。旧地图的 departed 记录不参与当前入口计时。

迁移完成的首个发布帧保留原外观并置32|64（录像 flags356），同时发送health0/render flags1/layer6、view follow0和当前warp_start98；下一个发布tick仅清除bit32（flags324）。再保留约1040ms收幕，删除源实体，发布目标基线和当前warp_end14（旧录制命令67）。这一1040ms仍是早期本地验收常量，不能从跨分片的socket到达间隔证明。真实入口已经在源模拟完成旋转，不在session重复合成一秒轨迹。

开发直接迁移没有源世界入口等待，因此仅在该路径保留约1000ms演示旋转，之后进入相同收幕流程；迁移前保存源位置、源门与花瓣。具备真实源门时延续旧演示轨道−10.6rad/s、约47.5半径和径向指数系数10/s，这仍是局部近似。当前Sewers端点不支持统一固定圆，门的完整吸引/弹簧力尚未恢复。无源门的开发直接切图不合成绕门运动。花朵自身的正向最大10rad/s旋转由原件花朵消费者处理flags&96，独立于上述身体绕门轨迹；不添加客户端绘制。

录制的目标region比目标花朵早419ms到达，这是跨连接录制的到达间隔；本地同一socket将目标region/player/view合并发布，不人为增加这段网络等待。源投影的health0只用于消失，目标生命值仍由服务端权威状态决定，传送不计作死亡。动画帧的合法物理回执仅回收已经消费的投影队列额度，不能确认目标操作或放开目标输入；直到真实目标基线发布后才设置目标授权回执下限。将队列回收与该授权下限混用会在32帧后卡死转场，现有路由回归覆盖超过64帧的离场回执。重播保留同帧命令并用新tick重新标记；物理重连若需完整重建，或传送中退出到Ready，目标基线需附当前 warp_end14（录制为命令67），避免残留黑幕。

`W3-portals` 通过原件鼠标离开并重新进入门，检查实际画布白色门、旋转阶段的世界花朵黄色像素和连续角度、身体绕门及五片花瓣绕身体的连续轨迹、原生圆形收幕、无死亡/Continue界面、目标花朵重新可见、到达后输入、收幕中重连及传送中退出。轨迹每30ms独立只读采样，避免截图延迟令快速公转角度混叠。`W3-static-edges` 同时检查21条边切换后的门数量，排除源门残留。2026-12-03 的纠正证据与验收见 [传送验证记录](../verification/portal-transfer-correction.json)。

本地验收入口为 `tools/client/w3-cases.mjs`，只使用现有只读 Wasm观察器、原件键鼠输入与权威开发夹具。逐地图验证实际资源加载、单一 region/view、原战斗和掉落渲染、持久入库、原死亡/Continue/Ready、地图进出和物理重连。2026-12-02 的[验收记录](../verification/w3-acceptance.json)汇总35个不同用例的通过证据：全量34/35，静态边隔离生态战斗后复验1/1（21条边）；原失败报告保留。实际画面与逐case记录位于对应 `reports/local/w3-*/`。

当前版本回归状态见 [迁移报告](../../reports/client-migration-4b854d78.json)；上面的 2026-12-02／03 验收记录属于旧 build。

# Sewers录像审计与重建修复

2026-12-05。已结合录像、对应websocket帧、当前原client提取物和本地英文wiki，
分析录像中的所有已识别mob、主角实际使用的花瓣及下面13项机制，并完成有证据支持的修复。
所有显示继续走原client已有实体字段、slot数字和特效命令。

## 报告与覆盖范围

| 报告 | 内容 |
| --- | --- |
| [mob行为与参数](../protocol/sewers-mobs.md) | Sewers六种mob的全部已见rarity、半径、图层、移动分布、攻击/警戒状态，以及开场Garden物种清单 |
| [主角花瓣与战斗机制](../protocol/sewers-petals.md) | 23种花瓣、24种type/rarity组合、14组装备更新证据、导出参数、Sponge/Totem/Battery/Second Chance |
| [轨道弹簧与Bubble推进](sewers-physics.md) | 离散公式、单位、移动中心、自由运动统计、真实轨迹回归和冲量首跳 |
| [吸附的开始、保持与释放](sewers-attraction.md) | 不带Lentil的边界、目标记忆、200拟合、保留的一帧例外和三段真实轨迹 |
| [实体碰撞与Rubber](sewers-collision.md) | 三条衰减尾迹、几何接触、半径平方质量证据、尚未识别的初始冲量 |
| [弹飞修复与反冲校准](sewers-knockback.md) | 21次接触、平均/衰减后速度换算、基础200、Rubber加算、近墙Fly与附件位置跳变 |
| [原生尺寸与mob重叠](sewers-overlap.md) | 原Fly完整绘制链、半径目录修复、真实母子穿透、附件/死亡/新生与未解重叠候选 |
| [原生显示与生命周期](../protocol/sewers-native-display.md) | 黄色血条消费者链、Miss/Evade、闪电、slot数字、layer、Poison死亡和退出时序 |
| [Battery逐次充能和连锁范围](sewers-battery.md) | Sewers-Battery槽位原始字节、首跳/后续范围正反例和表面距离排序 |
| [伤害反馈与Second Chance底部状态](../protocol/sewers-native-feedback.md) | 电伤青蓝字、field54活动/冷却、花朵受伤数字和连续毒伤震屏 |
| [进入传送门的原生旋转](sewers-portals.md) | 约1秒源世界充能、自转与逆时针绕门牵引、离开范围取消、外观位和跨图时序 |

数据来自`data/local/recording/Sewers`，约54分钟，445498个事件、267406个双向websocket帧。
client build为`367f7f58cf1d58cdab9c5375804f83d84adb471f`；
events SHA-256为`b31b50f411d719e37f89feaef3bf794ed17fb78b0f9e397352fa9499661a5f0b`。
原始录像、事件和认证包不加入此次提交。

开场约135秒仍在Garden，socket`.32`–`.36`；Sewers为`.38`–`.42`五路分片，
共96361张world snapshot。必须先分shard，再按epoch/tick合并；不同shard会重用tick。
时间差使用原生field85服务器毫秒时钟，不能跨socket按浏览器收包时间求速度。
resume连接显式指定本次CURRENT build解码，避免因没有hello漏掉四路数据。

Sewers本段识别6136个独立mob handle：Spider690、Fly2439、Roach920、Moth1006、
Silverfish320、Garbage761；主角view-follow跨9条生命。花瓣归属同时检查owner、
active槽1–10和slot到物理实体的链接。reserve槽或别人的花瓣不计作主角使用过。
开场Garden的Rock、蚂蚁、Hornet、Centipede等也列在mob报告，未归为Sewers生态。

## 证据优先级和限制

1. `reference/367f7f58`中的client.wasm/WAT、tooltip导出和录制原生字段。
2. `reference/wiki/en`的当前Function/Stats/Behavior；本地快照抓取于2026-12-01。
3. 中文wiki仅作补充；不使用过时或非本体机制。

报告逐项区分原件字段、录像测量、wiki规则和本地拟合。原client不含完整官方服务端AI，
收包也没有直接给出控制输入、碰撞前速度或大多数mob的目标身份。
未知记录长度停止该解析路径，不通过猜长度把后续字节拼成完整世界重放。
证据JSON保存sequence、socket、tick、offset/endOffset和测量残差，便于回到原事件复核。

wiki内部也存在矛盾：Roach/Moth血量表以原client tooltip覆盖错字；Spider速度档位以
原client和独立录像覆盖地图概要。Garbage本地专页支持10秒、并发3/终生6；
2026-12-05在线搜索仍返回约5个月前缓存的12只/死亡20%说法，与本地专页冲突。
本次没有把旧搜索缓存当成更新的现行规则，死亡概率0.5仍标为未校准的本地值。

## 逐项结果

| 关注项 | 结论、修复及其证据边界 |
| --- | --- |
| 1. Second Chance | 两档分别0.3s/60s、1.5s/30s，挡致死留1实际HP。黄色血条走field50的bit5，与毒等位OR组合；field13保持正常存活/死亡值。Sponge还款可触发，保护内移除Sponge可清债。录像约1.5s窗口、实际致死回归、晚加入观察者和保护到期均有验证。 |
| 2. petal attraction | 首次距离用正常轨道目标点到mob边缘，不用已甩远的花瓣本体。无Lentil边界支持防御27、普通34.5拟合；Lentil导出加算。加入独立目标保持，owner到mob边缘约200释放。攻击姿态阈值、多目标排序和Lentil对保持距离的作用仍未隔离；一帧例外完整保留。 |
| 3. orbit弹簧 | 基础角速度改为2.5rad/s，防御目标半径35→40，普通65保留；轨道中心改读前一flower端点。沿用经独立录像验证的非线性弹簧与0.992/ms速度保留率，保留惯性。三段移动轨迹及三段吸附切换均有生产回归。 |
| 4. 实体碰撞反冲 | 接触边界支持flower半径25，尾迹支持0.992/ms。后续21次接触校准支持基础200、控制位移换算为衰减后速度；修复分离重叠的速度反馈、近墙小mob误搬和附件建立的虚假撞击速度。质量指数及完整原服阶段仍有限制，见后续反冲报告。 |
| 5. Silverfish甩Garbage | field44父链接、局部偏移`(两半径和,0)`，Garbage layer9、载体12。删除凭空1.1rad/s自主公转；随载体转头甩动，转向上限2rad/s、携带速度212.132。拾取改为同rarity、未占用、走近后建立链接；载体死亡立即释放，命中盒不落后一tick。搜索320/逃跑4s仍为本地值。 |
| 6. Fly/Talisman闪避与文字 | Fly物理闪避90%，Talisman按失败概率乘算且装填期间保留；毒/闪电绕过。补上原生cmd99 kind4=Miss、kind5=Evade，目标为victim、amount0也发送。概率机制与真实session投影有测试，不新增文字层。 |
| 7. Rubber knockback | Legendary导出+1.5经20次接触校准为额外1500单位/秒，与基础200加算；移除对整个速度反射乘2.5的旧公式。可叠加/装填仍有效、PVP和Undead例外保留，其他rarity及多Rubber仍属规则外推。延后Lightning仍可由活Rubber接收。 |
| 8. Battery触发和闪电 | 仅花朵受到mob/flower body contact触发，在Sponge吸收前执行；projectile/毒/闪电/还款不触发。Sewers-Battery确认逐次消耗三充能，槽健康255→170→85→0，耗尽回充；Mythic2916×最多7目标/次。原生cmd75第一段从flower中心出发。首击中心到边缘600、后续边缘间距300是正反例约束的校准值；shock0.4s仍为本地默认。 |
| 9. Totem回血和数字 | 活Totem按mob最后一击加层，每层独立10s，Mythic243HP/s/层，再乘治疗加成；无层不回血，摧毁清层，跨tick到期精确积分。上方数字改用slot实体field1，当前field6链接决定内容，避免将先前Root层数错认成Totem。 |
| 10. Sponge吸伤、摧毁还伤和数字 | 去掉旧30%HP池，改为每次完整欠伤并按该命中原定period恒速偿还；Mythic18s、Ultra21s，最大HP×0.5。毒不延期；移除/销毁/禁用释放剩余欠伤。Lightning保留种类供Rubber接收；原生slot数字显示剩余总额。125点真实数字明显支持分段线性，取整规则和切换时当前HP换算仍未识别。 |
| 11. mob layer | Sewers五种活动mob12，Garbage9；开场Rock/Dandelion9、Ant Hole4。layer和死亡renderFlags分开处理，按原生字段发送。 |
| 12. 进入/死亡/退出/abandon | 死亡前缓存花朵穿戴外观，保留view/zoom所需stats；死亡撤下战斗花瓣时不抹去装饰。死亡layer6，Poison源使用field65 variant2/value0。进入、Continue、菜单退出、abandon、断线恢复沿用原生状态与过渡，自动化覆盖原client死亡外观及Continue。 |
| 13. keyboard movement | 原client不重发完全相同的输入。服务端改为逐tick持续应用最后已接受方向，直到distance0、死亡或控制权更换；新包仍校验sequence，每tick最多推进一次。原client开启Keyboard movement后长按D、松键停止的浏览器回归通过。 |

## Sewers-Battery复核补充

以下为第二轮8项反馈的结果，先依据两段录像的原始字段核对，再修改生产实现。

| 关注项 | 校准结果 |
| --- | --- |
| 电伤数字 | 负伤事件保留伤害种类，mob电伤使用原生cmd99 kind2，RGB(54,255,231)。 |
| Battery | 每次成功放电扣一个charge，slot健康255→170→85→0，耗尽整体回充；Nazar同样按剩余次数显示。首击花朵中心到目标边缘600、后续目标边缘间300；两者为录像正反例约束的拟合常数。Fly只闪避物理伤害。 |
| Second Chance底部状态 | field54发talent68活动/84冷却，按原生打包byte更新进度；47条连续录像label完全匹配，死亡继续显示冷却，到期移除。 |
| Fly半径 | 补齐catalog缺失项，Common碰撞半径30→14，按固定rarity倍率放大。原renderer身体半径14，7是描边宽度，不能据其把碰撞半径再减半。 |
| 怪物重叠 | Fly与其活着的Garbage母体允许重叠；其他关系保留普通碰撞。附件局部坐标、死亡动画与出生同点须分别核对，不能据视觉重叠关闭所有mob碰撞。逐帧审计见重叠报告。 |
| 花朵受伤字 | 不再对flower发送负伤数值，普通受击反馈、Evade和已有治疗路径继续使用原生命令。 |
| 连续毒伤震屏 | poison扣血不逐tick发cmd58；血量与紫色毒状态照常更新，瞬间接触仍能触发受击反馈。 |
| 传送门旋转 | 在源世界计时约1000ms，用appearance bit32触发原生自转；真实身体受向内偏转36°、随距离平方变化的牵引，先吸入再逆时针绕门，花瓣和相机随动。Battery连续18次更新最大误差0.004808。走出门、死亡或断线取消；到达防重触发，完成后不重复旋转。参数为录像拟合。 |

额外修复包括：Roach速度按`250+500√(HP/maxHP)`拟合且保留受激目标；Moth首次真实
受伤即锁存正弦逃跑，诱饵不覆盖受惊状态；Garbage孵化并发/终生预算分开，Fly母体牵引
及母死释放；Nazar三次98%减伤后完整reload，不再通过属性重算补充；Ultra Bulb使用
导出2100半径及0.5s activation；八种花瓣碰撞半径按原生full记录修正。
Bubble由460单位瞬移改为同tick每泡约1400单位/秒的衰减速度冲量，并带动Moon。

## 已修改的实现入口

| 文件 | 作用 |
| --- | --- |
| [combat.cpp](../../server/world/combat.cpp) | Sponge债务、伤害处理、Battery、Totem最后一击、Nazar、Moth受伤、死亡原因 |
| [petal_abilities.cpp](../../server/world/petal_abilities.cpp) | 前一轨道中心、吸附记忆、Totem分层治疗、Bulb范围、Bubble向量积分 |
| [world_instance.cpp](../../server/world/world_instance.cpp) | 持续输入、死亡外观、counter、Second Chance effect位、附件释放 |
| [spatial_constraints.cpp](../../server/world/spatial_constraints.cpp) | 携带附件的固定碰撞、死亡穿戴外观 |
| [mob_ai.cpp](../../server/world/mob_ai.cpp) | Sewers mob状态、携带/拾取、移动与孵化 |
| [player_session.cpp](../../server/sim/player_session.cpp) | 输入sequence接收与逐tick持续应用分开；控制权更换清旧输入 |
| [session.cpp](../../server/app/session.cpp)、[combat_projection.hpp](../../server/wire/combat_projection.hpp) | 原生layer、field44/50/65、Miss/Evade、闪电与数字投影 |
| [catalog生成器](../../tools/catalog/generate.py)、[behavior合并器](../../tools/behaviors/merge.py) | 参数源与生成数据保持一致，raw记录保留unknowns |

## 验证与复现

```sh
cmake --build build/world/native --parallel 4
ctest --test-dir build/world/native --output-on-failure --parallel 4
python3 -m unittest discover -s tests/recording -p '*_test.py'
python3 tools/catalog/generate.py --check
python3 tools/behaviors/merge.py --check
node tools/client/wearables-test.mjs
node tools/client/sewers-feedback-test.mjs
git diff --check
```

本轮原生测试23项、录制解析Python测试45项全部通过；catalog/behavior生成一致性通过。
原client浏览器wearables测试通过，报告位于本地`reports/local/wearables/report.json`：
Keyboard movement只在开始长按时输入计数29→30，之后三次采样x持续增加，松键计数31、
distance0，后续x保持不变；并检查原生库存交互、装饰显示、死亡保留和Continue。
第二轮`sewers-feedback`原客户端回归也通过，实际观察槽健康255→170→85→0及完整回充、
Fly半径14、物理evasion=1时仍收到电伤、原生青蓝数字和闪电；本地报告位于
`reports/local/sewers-feedback/report.json`。
这些是当前重建的回归，不能替代对未识别官方参数的独立证据。

各报告末尾有对应审计脚本命令；默认从原始events重解码，缓存为可选加速。
已对petal/Bubble/吸附/碰撞证据执行原始事件重解码对比；碰撞107条见证的214个显式坐标、
句柄及偏移逐项核对。运动fixture保存原端点及出处，未用重建程序生成“观测预期值”。

## 保留的未知项

多数Sewers mob的初始警戒550、Fly家园1200/600、Silverfish搜索320/逃跑4s、
Fly/Moth的精确波形和惯性参数仍是本地默认或拟合；录像中其他花朵与诱饵使目标身份不唯一。
Garbage周期/预算按wiki专页，出生死亡概率尚未完成逐母体实测。
两段录像已证实Fly可穿过本母Garbage，但Sewers仍有18类非母子深重叠候选未能唯一归因；
完整字段与限制见[重叠审计](sewers-overlap.md)，这些候选未用于扩大碰撞例外。
碰撞的质量指数、复杂多体与固定附件响应、完整原服阶段顺序、攻击吸附边界、多目标排序、一次异常释放、
Battery范围现已由[Sewers-Battery正反例](sewers-battery.md)校准为首击600/后续300，但未宣称取得原服常数；shock、Faster jitter、Dust弧宽、Powder边界和Cog暂停细节仍未精确恢复。

后续受控录制应分别隔离：无诱饵单mob的进出警戒、固定接触角的0/1/2 Rubber、
完整生命周期的单Garbage、攻击姿态及不同Lentil数的吸附切换。
这些缺口保留在报告和参数源中，避免将通过本地测试误当成已证明原服全部行为。

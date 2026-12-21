# Garden-SuperHornet：中立反击、移动和显示层级校准

后续 Super+ Hornet/Wasp 预警、旋转放刺及后代规则见[专项校准](super-shooter-calibration.md)；下文保留本轮原有范围。

2026-12-04。已核对 `data/local/recording/Garden-SuperHornet` 的原canvas画面与同源WebSocket帧，
再修改服务端行为表和生产逻辑。客户端构建为 `367f7f58cf1d58cdab9c5375804f83d84adb471f`；
`events.ndjson` SHA-256为 `b655bfb07f93da7b28e42893c93671a6a78a7167ca9560002ad2d5a3408a8150`。
继续使用原客户端的mob、朝向、实体层级和Pollen显示路径，没有增加客户端绘图。

本轮范围为Bee、Ladybug、Garden Centipede、Bumble Bee、蚁穴遮挡及Hornet普通移动。
**本轮不校准或新增Super+ Hornet特殊攻击。** 前轮的尾弹、预测、Spider织网、可受击Dandelion种子、
蚁穴中心生成和无碰撞冲量修复均保留，详见[Garden-2/Garden-AntHole报告](garden2-calibration.md)。

## 实装参数

速度单位为协议世界单位/秒；正弦频率均为角频率rad/s。驱动速度是AI期望速度，
经过惯性、转弯、碰撞和击退后的实际中心位移可以更小或短暂更大。

| 对象 | 普通伤害触发 | 闲逛 | 追击/攻击 | 朝向与参数边界 |
| --- | --- | --- | --- | --- |
| Bee | Common/Unusual被动；Rare+中立反击 | 保留慢曲行、停顿与换向，驱动125 | 身体接触伤害；正弦追击驱动500、速度响应10/s；摆幅1.3rad、角频率3.2rad/s | 头朝期望驱动方向，速度存在滞后。1.3/3.2是短轨迹的局部拟合，未唯一恢复完整波形；保留wiki的追原目标直至其死亡 |
| Ladybug | Common/Unusual被动；Rare+中立反击 | 分段直线、停顿与换向，移动平台120 | 身体接触伤害；持续直接追击300，保留速度响应10/s | 每tick直接朝当前目标，不按惯性速度转头。无可分离的周期冲刺证据；精确脱战距离仍未测 |
| Garden Centipede原头及被截断的继任头 | Common–Rare被动；Epic+中立反击 | 25，连续慢曲行；`θ=base±0.006t+0.6sin(0.1t+phase)` | 身体接触伤害；Epic+继任头追击击断者，稳定300；其余身体跟随前导 | 追击头直接朝目标；完整跟随段仍可state0。曲行初始化保持当前朝向，初始相位和漂移符号的分布为本地选择 |
| Bumble Bee | 普通伤害保持被动；Uranium例外未校准 | 驱动400；`θ=base+0.6sin(3t+phase)`；保留惯性10/s | 持续Pollen约0.32s一份和身体接触伤害 | 头朝驱动方向；无35%自然随机停顿。基准航向约5–8s换一次是本地近似，不是测得的原生随机分布 |
| Hornet普通移动 | 保留既有锁定/射击规则 | 保留既有闲逛 | 驱动300跟随目标；目标靠近时主动后退驱动为0；保留发射后坐 | 普通锁定每tick朝花朵；射击前摇临时按已锁定方向转身。悬停阈值及后坐140仍是未独立恢复的本地值 |
| Ant Hole | 仍可受击；洞体不参与重叠分离和碰撞冲量 | 静止 | 保留中心生成和终生生成预算 | 服务端发送原生layer4；活动怪物layer12，覆盖蚁穴且不依赖Y或handle先后 |

被动并不表示没有身体接触伤害。低级Bee/Ladybug被Uranium、Light Bulb等特别挑衅的规则继续沿用
现有wiki实现，不能把“普通伤害不反击”扩写为对所有挑衅免疫。Bumble Bee的Light Bulb/Honey免疫保持。
HP、护甲、身体伤害和Pollen伤害/生命继续读取原client.wasm提取的catalog，不使用旧wiki表覆盖。

## Bee、Ladybug：确认受击反击，分开头朝向和位移

[Bee/Bumble详细报告](garden-superhornet-bee-evidence.md)使用新录像主连接的4055帧，
并与Garden-2的Mythic Bee活体追击交叉核对。
Rare Bee `13177978` 在tick1140651出现HP255→242、state0→1，之后头对目标的偏角可达76.6°；
旧0.85rad摆幅只能到48.7°，明显不足。实际速度方向在部分转弯处比头滞后约20–27°，
因此新增“身体朝驱动方向”的数据参数，同时保留速度惯性。

新Rare/Epic的有效追击片段都不足1.2s；观测最大速度约479/490，支持500驱动。
固定角频率3.2时，摆幅0.85的联合角RMSE为0.251rad，改1.3降为0.159rad。
允许每段独立常数偏置可得到另一种更高频率拟合，故1.3/3.2明确保留为最小本地模型，
不将它标为已取得原服精确公式，也不另外添加冲刺周期。

[Ladybug详细报告](garden-superhornet-ladybug-centipede-evidence.md)记录7次存活的明确0→1边沿，
都伴随本tick或上一tick的伤害。Rare `12850156` 距镜头约862时受伤，下一tick约854即警戒，
此前靠近时仍是满血state0；另一个Rare在约276距离仍未警戒。
因此保留按伤害归因锁定攻击者的中立机制，不添加接近即警戒。

Ladybug的Rare和Ultra追击有独立约299的长平台，采用300；Common至Legendary闲逛移动平台约120。
此前Ladybug缺少明确`chaseSpeed`，会回退到通用速度；本轮补齐300。
数百个追击样本的头角与上一tick目标方位误差仅约0.007–0.011°，支持直接朝向当前目标；
原先朝惯性速度的行为会产生错误转头延迟。速度响应10/s保留为本地实现，未宣称唯一恢复了其积分公式。

## Garden Centipede：Epic门槛、继任和连续慢弯

只校准ID12/13；不将Jungle、Desert、Hel蜈蚣混入。
本地英文wiki快照写Rare+，中文快照写Epic+；此次录像提供了更强的反例：

| 事件 | 后继及可观察结果 |
| --- | --- |
| Rare `12946751` 在tick1146662死亡 | `16157067` 存活15.377s，483次逐tick位移中位24.981，始终state0 |
| Rare `14650454` 在tick1146461死亡 | `13483821` 存活26.541s，831次位移中位24.967，始终state0 |
| Epic `11218537` 在tick1145980死亡 | `11540486` 在1145985成为state1；后续逐段继任，稳定追击约300 |

据此将头和身体的普通反击门槛都改为Epic，并在死亡处理里按继任者rarity判断是否锁定击断者。
旧逻辑无论rarity都会让新头追凶，违背Rare后继长时间被动的原帧。
只解除直接后继的leader，前半链和其余尾段的leader关系保留。
Epic多次交接相隔5tick，但中间缺少后继位置更新，不能硬编码成攻击前摇。

原始头和Rare被动继任头的慢弯高度吻合0.6rad、0.1rad/s与±0.006rad/s漂移；
多个12–40s窗口的角残差约0.0015–0.0016° RMS，接近u16角度的量化误差。
原先复用分段直线/随机停顿不能恢复它，所以新增持续慢转模式，跳过定时重置基准方向。
其正弦周期约62.83s；追击300、闲逛25都明确配置，身体成为头后采用同一模型。
被动继任开始曲行时以当前朝向连续初始化，避免随机反向折入尾链；这项初始化选择属于本地实现，
不宣称已恢复原生相位重置规则。

完整身体跟随段不必设置警戒位，不能据state0将整段追击速度强制限为25。
现有跟随路径继续根据leader位移追赶。原录像尚未分离出Epic非致命中段受击的整链仇恨传播，
本轮不凭空新增此传播规则；精确脱战和未录到的Legendary+分档亦未测。

## Bumble Bee：持续摆动400，基准换向与停顿分开

32个至少3.5s的干净连续窗口给出摆幅中位0.59995rad、角频率中位3.00rad/s，
横跨Common至Legendary；Garden-2独立9段也一致。各档速度中位约392–394，
上包络约400，符合400驱动经连续转弯与惯性后的位移。

移除通用wander的35%随机停顿，保留间歇更换基准航向。录像中有头角骤变后实际速度短暂下降的情况，
这属于惯性转弯，不能改为定时静止。5–8s的基准换向范围近似来自常见4–8s干净片段；
碰撞和视野缺口使精确计时分布不可辨识。各实体独立初始化基准方向和相位，随机分布为本地选择。

保留原生type5、source43、layer11的Pollen和约0.32s生成；没有把Pollen画成客户端附加特效。
本轮不声称恢复Uranium激怒后的轨迹或Pollen的独立寿命测量。

## Hornet：近距离不主动退却

[独立审计JSON](evidence/garden-superhornet-hornet-audit.json)按原主连接保留坐标、
头对flower角误差、径/切向速度、服务端时钟、发射关联及分段视频位置。
径向速度正数表示向flower接近，负数表示远离。

Rare `13934191`，tick1148421，中心距120.65，径向速度约−3.37、切向约−49.40；
tick1148431中心距127.59，径向约−2.57、切向约−49.56。
这些点位于发射之间，明显不支持旧逻辑在过近时持续以`−0.9×300=−270`主动径向后退。
同时存在约50的切向分量，因此不能将它们包装成“整个身体完全静止”。

结合画面中的跟随、前摇、发射、后坐和再次接近，将Hornet的`retreatSpeedScale`改0。
这是普通移动的最小更正；保留前轮已校准的头朝当前flower、发射后坐和尾弹独立实体。
同一时刻其它flower和友军可能是真实目标，部分距离仍有歧义，
故不据这些混合窗口伪造新的精确悬停半径或全局切向公式。

已查看`3dfc9852-8692-4d08-84b7-d88d798bb5b4.webm`约14–18s及
`3e1f8ec4-8d5d-407f-b3c1-7575e5cddbe4.webm`约24.8–28.8s的普通Hornet连续动作。
射击前摇仍可临时转身；Super+特殊旋转/召唤不在此次恢复范围。

## 蚁穴：用原客户端层级覆盖

[层级专项报告](garden-superhornet-ant-hole-layer-evidence.md)核对全部19,467快照：
38条蚁穴full都为style `[4,0]`，Hornet ID11的1019条full均为`[12,0]`。
原WASM排序先比较layer，只有同层才比较Y和handle；原重建给所有mob统一12，才出现怪物被洞覆盖。

服务端将Ant Hole设layer4，其余活动mob保持12；不改客户端排序。
约483.6s录像直接看到蚂蚁覆盖红色受击蚁穴，且17只同批蚂蚁出生坐标与穴中心完全相同。
层级修正独立于碰撞：洞体仍不参与重叠分离或冲量，但保留受击和原生成逻辑。
本轮明确校准的是蚁穴4与蚂蚁/Hornet等重叠对象的顺序；原始Rock、Dandelion样本为9，
也高于4，未在此扩展逐物种的其余层级校准。

## 实现与验证

行为源为 `data/behaviors/raw/mobs.json`，
通过`tools/behaviors/merge.py`白名单生成运行时`behaviors.json`。
运动和朝向在`server/world/mob_ai.cpp`，继任门槛在`combat.cpp`，原生显示层在`server/app/session.cpp`。

新增回归使用真实投射物伤害、死亡与会话解码，覆盖C/U/R/E/L普通反击门槛、完整链切断/leader保留、
继任头25/300、蜈蚣连续70s慢弯、Bee头角与速度滞后、Bumble持续摆动以及蚁穴层级。
运动参数的断言在隔离接触冲量后测量；链完整性另在完整生产链上断言，避免把碰撞位移误当AI速度。
Hornet近距测试改为无主动退移，既有发射预测、前摇与后坐测试继续覆盖。

```sh
python3 tools/recording/audit/superhornet_bee.py --output docs/protocol/evidence/garden-superhornet-bee-audit.json
python3 tools/recording/audit/superhornet_ladybug_centipede.py --output docs/protocol/evidence/garden-superhornet-ladybug-centipede-audit.json
python3 tools/recording/audit/superhornet_hornet.py --output docs/protocol/evidence/garden-superhornet-hornet-audit.json
python3 tools/recording/audit/ant_hole_layer.py --output docs/protocol/evidence/garden-superhornet-ant-hole-layer-audit.json
python3 tools/behaviors/merge.py --check
python3 -m unittest discover -s tests/recording -p '*_test.py'
cmake --build build/world/native --parallel 4
ctest --test-dir build/world/native --output-on-failure
```

2026-12-04最终验证：原生构建成功，完整CTest **22/22通过**，包含本轮新增反击/断链/曲行/层级断言；
录像解码单元测试 **35/35通过**；`merge.py --check`与`git diff --check`通过。
八个相关审计脚本的Python语法检查通过；本轮四个审计均已从原录像复跑，
Hornet审计另写入临时文件并确认与保留JSON完全一致。详细证据链接已检查可解析。

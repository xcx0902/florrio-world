# Garden-SuperHornet：蚁穴与怪物的原生绘制层级

## 结论

Ant Hole 应通过原协议 `render_layer`（sparse field27）设为 **4**，活动蚂蚁、Hornet、Bee 等使用 **12**。这样原客户端会先绘制蚁穴，再绘制覆盖在其上方的怪物。服务端曾将所有 `EntityKind::mob` 统一设为12，造成蚁穴也进入普通怪物的位置排序；相互重叠时，可能覆盖住怪物。

这是服务端投影参数修复，不需要修改原客户端、不需要新增绘制或UI，也不涉及碰撞。此前已验证的“蚁穴不参与重叠碰撞冲量”应继续保留。

这里的 **mob type** 与 **render layer** 属于两个编号空间：Ant Hole type9、Hornet type11、Centipede头type12/身体type13；它们的绘制层分别是4、12、12/12。不能因为蜈蚣type12恰好与普通怪物layer12相同而混淆。

## 录像与帧的直接证据

来源是本地 `data/local/recording/Garden-SuperHornet/`。握手 sequence122 在 `page:16590.32` 同时给出 protocol/resource build `367f7f58cf1d58cdab9c5375804f83d84adb471f`。使用该冻结版本分别解码每个物理socket，共得到19467个 world snapshot。

所有38条可独立校验的蚁穴full记录，来自7个唯一handle，`styleBytes` 均为 `[4,0]`。这些是完整记录数量，包含视野重入与多socket重复，不能当作38个蚁穴。扫描已经通过full确认的handle后，没有发现field27层级变更；发现20条field28=1（原生消失动画）变化。flags变化不改变layer。

| 原生实体 | mob type | full中的layer | render flags | 可校验full条数 |
|---|---:|---:|---:|---:|
| Ant Hole | 9 | 4 | 0 | 38 |
| Baby Ant | 5 | 12 | 0 / 1 | 735 / 16 |
| Worker Ant | 6 | 12 | 0 / 1 | 494 / 67 |
| Soldier Ant | 7 | 12 | 0 / 1 | 955 / 188 |
| Queen Ant | 8 | 12 | 0 / 1 | 15 / 10 |
| Hornet | 11 | 12 | 0 | 1019 |
| Centipede头 / 身体 | 12 / 13 | 12 | 0 / 0或1 | 144 / 1329或18 |

一个可直接观看的重叠实例在录像起点后 **483.6秒**：

- canvas文件：`6d5d2233-06d8-4146-83c9-c18b411af294.webm`，片段内 **12.596300秒**。
- 原分辨率1864×872，画面左下偏中区域可见受击变红的蚁穴，黑色蚂蚁覆盖在穴口中央。下图仅从原视频裁切并放大，没有标注或增绘。
- 对应蚁穴handle `12631274`、Epic、中心 `(16627.82421875,56954.26171875)`、半径76；首次full在sequence64083 / tick1150359 / offset815，`styleBytes=[4,0]`。
- sequence67147、tick1151000、`page:16590.36`、relative483473ms，17只蚂蚁首次full恰好位于这个中心，包含9 Soldier、6 Worker、2 Baby。全部 `styleBytes=[12,0]`，field43均直接指向该蚁穴handle。
- 例如Soldier handle `14549372` 的完整记录位于offset47..94、radius30、Rare；其坐标与穴中心逐位相同，following记录边界校验通过。这里的相互重叠由协议坐标证明，不只是像素判断。

![原录像中蚂蚁覆盖蚁穴](evidence/garden-superhornet-ant-hole-layer-crop.png)

机器可复查的计数、完整记录来源、选中批次与静态WAT摘录保存在 [garden-superhornet-ant-hole-layer-audit.json](evidence/garden-superhornet-ant-hole-layer-audit.json)。

## 原客户端如何消费层级

静态证据来自仓库的 `reference/2026-12-04/client.wasm`，SHA256为 `0eac9565f03db5cb53bd4efb5eeef9625d5ce96ea39e13d19e122f1ab4d31d10`。使用本机WABT1.0.42的 `wasm2wat` 直接导出，WAT SHA256为 `df14f91b1937086128667bbadd429515517a94d669e0c34226c1a8708b130b8a`。下列行号均相对各自函数首行。

1. `f1219` 行1..8取得 `entity+80` 的style组件。
2. 世界消费者 `f1434` 行32231..32277将field27的u8写入 `style+12`；行32278..32324将field28写入 `style+13`。full的style组件按同样顺序存layer与flags，因此已解码的 `[4,0]` 确实代表layer4/flags0。
3. 原渲染总入口 `f1971` 行14478..14532将style指针列表交给 `f1451` 排序。`f1451` 行27..35等位置调用比较器 `f536`。
4. `f536` 行18..25、93..98读取两实体 `style+12`。行149..156在layer不同时返回 `rhs.layer > lhs.layer`，即layer升序。特殊层15/16会处理跟随玩家的花瓣/花朵；这不改变layer4与12之间的顺序。
5. `f536` 行158..230只有同层时才以原生世界Y坐标（transform缓存+368）排序，再以handle低15位打破平局。因此把蚁穴错误设12，不能保证蚂蚁始终画在穴口上方。
6. `f1971` 行15968..15983沿已排序列表递增迭代并调用 `f1450` 原生实体绘制。layer4先画、layer12后画，与录像中蚂蚁覆盖穴口一致。

这里是原客户端静态消费者与历史运行录像的相互佐证；没有通过自绘复现来反推原行为。REA CLI在本机进程启动/清理诊断失败，未取得可使用的REA Evidence ID，所以上述明确标为原WABT导出与直接录像证据，而不声称来自成功的REA动态分析。

## 最小服务端修复与检查点

`server/app/session.cpp` 的 `world_entity_records` 在appearance分支选择layer并调用 `wire::entity_style_delta`；该helper已经正确把参数写入field27。只需在mob层级选择处让 `entity.mob == Mob::ant_hole` 返回4，其余活动mob继续12。出生、首次可见与恢复重投影均经过这个路径，因此不需要为蚁穴添加额外渲染对象或每tick覆盖layer。

`entity_layer_delta` 仍用于已有的玩家生死等独立层级变化；蚁穴不应借用field28消失标志来调整绘制顺序。投影修复也无需改动蚁穴半径、出生位置、密度推力或碰撞判定。

本调查只新增独立分析脚本、JSON、录像裁切和此报告，没有修改共享服务端实现或测试。父任务负责将layer4改动集成并验证。另观察到Dandelion(type36)与Rock(type1)在本录像使用layer9；这是独立可见参数，此处的最小蚁穴修复不将其扩展为未经审阅的其它行为调整。

复跑：

```sh
wasm2wat reference/2026-12-04/client.wasm -o /tmp/garden-superhornet-native-client.wat
python3 tools/recording/audit/ant_hole_layer.py --wat /tmp/garden-superhornet-native-client.wat
python3 -m py_compile tools/recording/audit/ant_hole_layer.py
```

已知full布局扫描并非所有实体的完整语法树；没有扫描结果不代表实体从未出现。录像采集与原生插值存在短延迟，483.6秒截图与483.473秒出生帧应理解为同一短窗口。7个已识别蚁穴、全部38条full的一致layer4，以及直接排序消费者，已经足以确定这个修复。

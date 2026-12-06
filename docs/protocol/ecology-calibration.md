# Garden / Jungle 生成比例与密度校准（2026-12-04）

可复核统计保存在 [ecology-recording-audit.json](evidence/ecology-recording-audit.json)。
重现命令：

```sh
python3 tools/recording/audit/ecology.py --output docs/protocol/evidence/ecology-recording-audit.json
```

输入为 `data/local/recording/Garden`（历史 build `b7216fcf…`）和
`data/local/recording/Jungle`（当前 build `367f7f58…`）。分别选取主物理连接
`page:64574.61`、`page:36285.36`，使用已有的独立冻结 codec / 实体 reader；
不把五条并行连接重复看到的同一怪物当作五次生成。报告包含输入 SHA-256、首条
full 的事件号、实体 ID、位置与分区统计，不保存包体或鉴权字段。

## 种类与权重

Garden 主连接辨认出 9 个 Centipede 头、96 个身体；Jungle 为 24 个 Jungle
Centipede 头、218 个身体。原先等权池给 Garden / Jungle 蜈蚣头分配约
12.5% / 11.1% 的抽取率，每个头又生成九节身体，明显高于录像中的链数占比。

拟合只使用首次观察位置落在纯 `garden` / `jungle` 多边形内的不同
`(epoch, handle)`。显式添加 Spider、Hornet、Bee、Wasp、Termite 等物种的特殊区
不参与默认池拟合。身体另行统计，概率分母只计头部/独立怪物。

| Garden sid | 相对权重 |
| --- | ---: |
| rock | 23 |
| ladybug | 54 |
| bee | 59 |
| ant_baby | 30 |
| ant_worker | 25 |
| ant_soldier | 39 |
| ant_hole | 2 |
| centipede | 8 |
| hornet | 43 |
| spider | 30 |
| bumble_bee | 8 |
| dandelion | 7 |

合计 328，Centipede 头占 2.44%。Garden 普通区域现在也能生成 Spider、Hornet，
以及录像在普通区域中观察到的 Bumble Bee 和 Dandelion。

| Jungle sid | 相对权重 |
| --- | ---: |
| bush | 125 |
| leafbug | 165 |
| mantis | 226 |
| firefly | 91 |
| wasp | 220 |
| centipede_evil | 23 |
| ladybug_dark | 127 |
| termite_mound | 13 |
| leafbug_shiny | 3 |

合计 993，Jungle Centipede 头占 2.32%。原 client / catalog 的类型 14/15 对应
`centipede_evil` / `centipede_evil_body`，不是 Garden 的 12/13；沿用原 client
渲染，不增加显示层。Jungle Ladybug 使用类型 19 的 `ladybug_dark`。

普通 Jungle 池不再混入 Baby/Worker/Soldier Termite；纯池区域的本次首次观察中
没有这些类型，录像中的它们来自洞内或明确的白蚁区域。TMJ 中指定白蚁的区域仍按
原配置生成。Magic Firefly 的 22 个纯池区域观测不直接转成常驻池概率：本地英文
wiki 明确描述其周期波次，本次统计不能确定波次调度。

池内权重归一化到 TMJ 所指定的池权重。例如 `spider:1;garden:1` 仍表示
1 份额外 Spider 加 1 份完整 Garden 池，保留特殊区域的浓度。其他生物群系的
默认池权重不变。种类依据还与 `reference/wiki/en/areas/Garden.md`、
`Jungle.md` 及 `mobs/Centipede_(Jungle).md` 当前正文交叉核对，未使用历史地图段落。

## 密度

逐帧维护已识别的 mob full、已知 sparse 坐标前缀和删除列表，统计以相机为中心、
半径 1000 的圆内独立怪物。要求圆心与圆周 16 个采样点位于同一纯池多边形内；
排除身体和地图靶。Garden 的 203 个合格快照约为每圆 3.94 个头，Jungle 的
589 个合格快照约为每圆 4.19 个头，即每百万平方地图单位约 1.25 / 1.33 个头。

常规 TMJ `density=1.4`，服务端采用取整后的本地尺度：

| 地图 | 每单位 density 对应的头部面积 | 常规区域头部目标 / 百万平方单位 |
| --- | ---: | ---: |
| Garden | 1,100,000 | 1.273 |
| Jungle | 1,050,000 | 1.333 |
| 其他地图 | 1,000,000（原值） | 由各自 TMJ 决定 |

区域容量仍为 `ceil(area × density / area_per_mob)`，点生成器仍至少一个，
分节身体不占独立生成槽。地图内的密度比、显式权重、稀有度、重刷间隔与延迟保留。
主要变化是降低蜈蚣和蚁穴对实体总数的放大，把常规遇敌比例分配给录像中的主要物种。

这些是录像支持的本地近似，不是恢复出的官方生成公式。首次进入视野不等于出生；
移动、战斗、召唤、可见范围和未知布局都会影响样本。密度是部分可辨认实体的普查，
未扣除碰撞孔洞，圆包含关系也是采样近似；相邻快照相关，不应作为独立试验计算置信度。

## 验证

`world_ecology` 在无玩家的开放区域对两个生物群系各采样 128 个固定种子，
检查种类、头部占比、正确身体 ID、区域容量，以及混合池/显式权重的守恒。
同时读取真实 Garden/Jungle 编译地图验证池展开，防止普通 Garden 蜈蚣重新进入 Jungle。

本次采样 Garden 为 4,096 个头中的 97 条蜈蚣（2.37%），Jungle 为 4,352 个头中的
97 条蜈蚣（2.23%）。22 项原生测试与 35 项录像 reader 测试通过，录像报告重跑逐项一致。
真实编译地图、seed=43、首次 `step(0.05)` 的对照中，Garden 蜈蚣头从 293 降至 35，
Hornet 从 34 增至 297、Spider 从 23 增至 206；Jungle 从 317 条错误的 Garden
蜈蚣变为 66 条正确的 Jungle 蜈蚣，Mantis 从 351 增至 689、Wasp 从 369 增至 660。
这些全图固定种子数量用于检查本地实现效果，不代表录像或官方服务器的精确存量。

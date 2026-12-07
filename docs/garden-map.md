# Garden 编译地图（G2）

本文件记录 `data/maps/garden.compiled.json` 的来源、生成方式、碰撞语义与验收样本。它是服务端地图输入，不是自绘地图，也不是从旧项目复制的 `tile512 × 5` 常数。

## 1. 输入身份

| 文件 | SHA-256 | 字节 |
| --- | --- | --- |
| `reference/367f7f58/embedded/maps/garden.tmj` | `798fd4992eb4b2889904cc51da754e9f7c573966803e0142c882fa4f9d163184` | 282755 |
| `reference/367f7f58/embedded/tiles/tileset.tsj` | `1778cd9f9ac5cb0992d5f3245a760c8b0678677bb398f3e3b9c264b49bfbfeae` | 135089 |
| `data/maps/garden.compiled.json` | `eb566a7c500d9c659392719a6f5d3c25df7fe8a5a9867b35c7ef49df39fd6b26` | 602606 |

`data/maps/garden.package.json` 记录 source 与 compiled 两个身份；宿主启动时校验 compiled digest，并只读取 `data/maps/garden.compiled.json`，运行时不读 `reference/`。

## 2. 生成

```sh
npm run compile:map
```

工具为 `tools/maps/compile_garden.mjs`。它：

1. 校验 TMJ 的 SHA-256 与字节数；
2. 解析 TMJ 的 gzip+base64 tile layer；
3. 对每个非空 GID 去掉 Tiled 的高位翻转标记，并按 TMJ 的 512 单位 tile 格与 tileset 的 256 单位图块之间的 2 倍关系变换；
4. 只把**不声明 `covers_everything`** 的 tile 的 `objectgroup` 形状加入碰撞；`covers_everything` 是地面/可行走覆盖，地面 tile 即便带有整块 objectgroup 也不作为墙；
5. 把 map 自己的 `collisions`/`collision` objectgroup 加入碰撞；
6. 导出全部 `respawn_area`、`checkpoint`、`warp`/`warp_destination` 与 `spawn_mobs` 多边形；
7. 写回 package 的 `status: compiled`、compiled 路径/摘要/字节数/多边形数。

编译结果保留完整 Garden 碰撞（3345 个多边形），不以出生点矩形代替整图；`playableRegion` 只是 G2 初始验收/出生移动边界，不是碰撞裁剪。

## 3. 坐标

- `grid`: 121×121 tiles，`tileWidth = tileHeight = 512`，地图边界 `[0,0]..[61952,61952]`。
- `spawn`: `[20736, 24320]`，来自 `warps.respawn_area` 的矩形中心，和 W1 原浏览器消费的相机/实体值相同。
- `coordinates.tileToSimulationUnits = 512`（MEASURED，规则包 `data/rules/rules.json`）。
- `coordinates.simulationToWireUnits = 1`（MEASURED，W1 组件 4 与相机 94/95 的 20736/24320 在原件画面上落在同一世界点）。
- `playableRegion`: `[18688,22272]..[22784,26368]`，出生点向外 2048 单位；用于 G2 的初始验收，不作为永久地图裁剪。

## 4. 碰撞语义与验收样本

`server/world/garden_map.cpp` 使用 `core::QuadTree` 按多边形 AABB 建立索引，`blocked()` 再做圆-矩形/圆-多边形精确测试。`resolve_move()` 检查圆形身体的扫掠路径，并允许沿碰撞边切线滑动。圆半径由实体 profile 提供（玩家基础半径 25），与 UI 绘制尺寸分开。

编译数据的 `shortcuts` 和 `disablePetals` 保留为独立区域。花朵进入时禁用花瓣；怪物的 `mob_blocked()` 与 `resolve_mob_move()` 把区域作为额外障碍，生成位置检查也使用相同约束，防止穿过狭窄 shortcut 或在其中刷怪。

原生测试 `tests/native/world_test.cpp::map_contract` 固定以下样本：

| 样本 | 期望 |
| --- | --- |
| `spawn = (20736,24320)` | 可行走 |
| `(20736,22200)` | 被 water_tl 多边形阻挡 |
| 从 `(20736,24000)` 向北 3000 | 停在 water 边缘 `22280 < y < 22380`，终点不再碰墙 |
| `(20736,23500)` | 可行走 |
| 地图边界外 | 阻挡 |
| compiled digest 错配 | 拒绝加载 |

## 5. 已知边界

- 地面 tile 的 `covers_everything` 语义来自当前 tileset 数据与原始消费者画面；水/泥土/城堡中心是否全部可行走仍应由 CAP-02 逐区域复核。
- 碰撞只使用 tile objectgroup 与显式 collision object；Garden 当前 `collisions` objectgroup 为空。
- 正式世界按 `spawnAreas` 刷怪。检查点和跨图数据已解析并保留，仍待接入相应的玩家流程。
- `playableRegion` 是本地验收范围，不是官方边界。

## 6. 刷怪

Garden 的 41 个刷怪多边形来自冻结 TMJ。每个区独立维护存量，按 `mobs` 的权重抽物种，以
`difficulty` 加权选择目录中存在的稀有度，并在多边形内选择避开墙壁和现有实体的位置。世界步进时填充存量，怪物移除后按区补充。地图的 `extraSpawnDelay` 会推迟初次刷怪，并叠加到重刷间隔。当前地图的 `team` 保留供后续队伍行为使用。

Garden 默认池按录像中的独立个体比例加权，包含普通区域的 Spider、Hornet、Bumble Bee 和 Dandelion；
Centipede 头占约 2.44%。Garden 各区按 `area × density / 1,100,000` 计算目标存量，按区向上取整。
常规区每百万平方地图单位约有 1.27 只独立怪物，密集区约有 1.64 只。分节怪物按头部计作一只，基础重刷间隔为 4 秒。
录像统计、Jungle 种类修正与近似边界见 [生成校准说明](protocol/ecology-calibration.md)。
稀有度曲线根据本地官方英文 Wiki 的难度档位建立。地图生成的怪物由现有行为系统驱动，接触战斗使用现有结算。

## 7. 基础内容输入

首条闭环的 ID/sid 与显示/暂定战斗值登记在 [当前内容目录](catalog.md)（`data/catalog/catalog.json`）：Basic (`1/basic`)、Rose (`5/rose`)、Missile (`9/missile`)、Rock (`1/rock`)、Ladybug (`3/ladybug`) 与 Baby Ant (`5/ant_baby`)。目录覆盖 118 花瓣 / 83 怪物 ID；Tooltip 数值只用于显示/夹具，不代表官方服务端伤害、冷却或碰撞；`projectile.speed/lifetimeMs/collisionRadius` 明确为 `null`，留给 G4。

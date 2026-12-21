# 当前世界地图与对象编译

主页点击地图选择按钮会清除目标地图的 checkpoint 和重入位置，下次 Ready 从该图出生点开始；重复点击当前地图同样生效。其他地图的 checkpoint 保留，普通 Abandon／Continue 后直接 Ready 仍保留本图 checkpoint。

默认输入由 `data/client.json.build` 选择对应的 `reference/<build前8字符>/`，使用从该版 client.wasm 提取的 29 份 TMJ、`tiles/tileset.tsj`、SVG、`m28n.json` 和英文地图名。也可用第一个命令行参数指定历史快照。编译时对地图及每份依赖按 `analysis/embedded-files.json` 校验字节数与 SHA-256，原件不改。运行宿主只读取 `data/maps`，不读取 reference。

```sh
python3 tools/maps/compile_world.py
python3 tools/maps/compile_world.py --overlays reports/local/world-maps/overlays
python3 tests/world_maps_test.py
python3 tests/tiled_import_test.py
```

`data/maps/index.json` 为 `world.map-index/1`，包含转换器身份、输入 Wasm/manifest 身份、29 图的依赖摘要、对象计数、五项独立状态、路由组和有向静态边；`report.json` 同时记录每图结果及错误。缺依赖、原件身份不符、非法编码、无效必需字段、未解析的非动态传送目标使构建失败，上一份成功 index 保留。每图运行数据位于 `world/<mapId>.compiled.json`，摘要在 index 内校验。相同输入重复编译的所有 JSON 字节相同。

`present`、`routeConfigured`、`clientNamePresent`、`liveObserved`、`implemented` 分别表示资源存在、m28n 配置存在、英文名称存在、原服运行观察、当前本地运行接入。前面三项是独立静态事实；`liveObserved` 当前全部为 false，本地浏览器夹具不冒充原服采集。当前启用 Training Grounds、Garden、Desert、Ocean、Jungle、Ant Hell、Hel、Sewers、Factory、Crystal Room 十张静态资源图，以及动态 Pyramid。Crystal Room 为私人实例，Termite Mound 的 `ant_hole*` 资源按实例加载，不属于公开选图。endpoint 不是 WorldInstanceId，map-0 的三个配置名称分别保留。

Pyramid 登记为 `runtime-generated`，`br/pyramid` 登记为 `dynamic-map-unresolved`，不拿其他地下城替代。41 条有向 warp 中，39 条指向嵌入图中的唯一同名对象，2 条指向动态 Pyramid；当前启用 24 条。Training Grounds → Garden 只有单向声明，不凭邻接关系生成反向边。

## 几何与对象

基础导入器处理有限地图和无限块、JSON/Base64 GID、gzip/zlib、firstgid、水平/垂直/对角翻转、嵌套组、旋转、对象锚点和 TSJ 碰撞形状。编译图的 `layers` 保留原层属性、parentId、visibility/opacity/offset 的累计结果和稀疏 `[column,row,gid]`。`*entities` 仅在名称精确匹配且 image 为空时登记为原件的虚拟实体层；其他缺图继续报错。

每个对象保留 `map/layer/object` 稳定 id、原 objectId/layerId、shape、原始对象、typed properties 及严格归一化值。629 个对象逐一对应原 TMJ；所有原属性及其类型完整保留。同位置的 spawn 对象不会合并。未知对象类型和属性以稳定 id 写入 unknowns，当前冻结输入没有未登记类型。`spawn_mobs`、checkpoint、warp、warp_destination、respawn_area、shortcut、disable_petals、rift_location 及其他装饰/脚本对象均保留在覆盖分母。

运行碰撞共 27,328 个多边形，其中 Garden 有 3,345 个形状。`collisions=false` 的图层和 `covers_everything=true` 的 tile 不参与物理碰撞，原始层/GID/shape 仍保留；minimap 属性与物理碰撞不合并。map tile 的 512 资源单位与 SVG/TSJ 的 256 像素由 placement 变换处理，不把图片宽度当成模拟半径。

数值字符串仅接受有限十进制/指数形式，如 `-5.0` 按 -5 保留，非法字符串不会回退成 0。`max_rarity=unusual` 机械映射为槽 1；force rarity 为槽 0..9；原始字符串/整数类型另行保留。Jungle 的八档 Dummy/Titan、Ocean Oracle、Crystal 等 point spawn 保留点形状与 density=0，不伪造面积矩形。缺省密度/难度/队伍/延时的本地默认值与安全 spawn 回退被显式标为 LOCAL-CHOICE，不能据此宣称官方生态概率或单位已校准。

## 验证边界

`world_maps_test.py` 比对全量原对象/属性与静态边，检查启用/未启用资源分离、Garden 完整几何、点生成及 rarity，重复编译检查逐字节确定性。损坏原 TMJ 和删除真实 SVG 依赖均使转换失败，上一份成功 index 与运行产物保留。`tiled_import_test.py` 另外覆盖八种 GID 翻转、图层嵌套、旋转/椭圆/折线、负坐标 chunk、gzip/zlib、引用与损坏输入。开发 overlay 输出碰撞多边形与 warp 位置，正式游戏仍只由原客户端绘制。

`world_transfer_test` 原生测试对十张启用静态图执行安全出生，并以独立 winding-number/穷举碰撞算法核对空间索引的随机点与多种半径；逐一执行 24 条具名传送与源 warp 的真实触发。测试同时覆盖到达去抖、重复操作、目标占用/不可用、旧生命输入和重连后的唯一控制权。开发用 `position_at_warp` 仅为隔离入口附近怪物战斗而沿用出生保护时长；它仍由正常 router step 触发传送，不改正式游戏的移动/战斗顺序。

```sh
cmake --build build/world/native --target world_transfer_test
build/world/native/world_transfer_test
```

这些编译检查证明输入身份、几何变换和对象覆盖；官方碰撞语义、未知服务端密度/稀有度公式需按证据边界继续校准。逐图可操作画面、战斗/拾取、复活和迁移消费由 `map-*`、`static-edges`、`portals` 等原浏览器用例验证，不能由本页静态测试代替。

## 逐图分母

下表由同一冻结输入的编译结果记录；“名称”只表示英文原件有显示名称。

| 地图               | 路由组 | 名称 | 启用 | 对象 | 碰撞多边形 | spawn | checkpoint | warp及落点 |
| ------------------ | ------ | ---- | ------ | ---- | ---------- | ----- | ---------- | ---------- |
| `a`                | —      | 否   | 否     | 2    | 308        | 0     | 0          | 0          |
| `ant_hell`         | map-4  | 是   | 是     | 200  | 4346       | 191   | 3          | 3          |
| `ant_hole1`        | —      | 是   | 否     | 0    | 166        | 0     | 0          | 0          |
| `ant_hole2`        | —      | 是   | 否     | 0    | 166        | 0     | 0          | 0          |
| `ant_hole3`        | —      | 是   | 否     | 0    | 54         | 0     | 0          | 0          |
| `ant_hole4`        | —      | 是   | 否     | 0    | 22         | 0     | 0          | 0          |
| `ant_hole5`        | —      | 是   | 否     | 0    | 14         | 0     | 0          | 0          |
| `b`                | —      | 否   | 否     | 5    | 224        | 4     | 0          | 0          |
| `battle_royale`    | —      | 否   | 否     | 0    | 212        | 0     | 0          | 0          |
| `br/ant_hell`      | —      | 是   | 否     | 14   | 258        | 11    | 0          | 3          |
| `br/factory`       | —      | 是   | 否     | 3    | 190        | 1     | 0          | 1          |
| `br/hel`           | map-5  | 是   | 否     | 2    | 162        | 2     | 0          | 0          |
| `br/main`          | map-9  | 是   | 否     | 31   | 909        | 15    | 0          | 9          |
| `br/ocean`         | —      | 是   | 否     | 5    | 160        | 2     | 0          | 3          |
| `br/sewers`        | —      | 否   | 否     | 4    | 374        | 2     | 0          | 1          |
| `br/victory`       | —      | 是   | 否     | 3    | 38         | 0     | 0          | 1          |
| `crystal_room`     | map-0  | 是   | 是     | 3    | 20         | 1     | 0          | 2          |
| `desert`           | map-1  | 是   | 是     | 66   | 2064       | 35    | 17         | 4          |
| `factory`          | map-7  | 是   | 是     | 20   | 2936       | 16    | 1          | 1          |
| `garden`           | map-0  | 是   | 是     | 82   | 3345       | 41    | 20         | 8          |
| `hel`              | map-5  | 是   | 是     | 16   | 422        | 14    | 0          | 0          |
| `jungle`           | map-3  | 是   | 是     | 68   | 3142       | 38    | 24         | 4          |
| `ocean`            | map-2  | 是   | 是     | 67   | 3690       | 38    | 22         | 2          |
| `pvp1`             | —      | 否   | 否     | 1    | 348        | 1     | 0          | 0          |
| `pvp2`             | —      | 否   | 否     | 1    | 416        | 1     | 0          | 0          |
| `pvp3`             | —      | 否   | 否     | 1    | 486        | 1     | 0          | 0          |
| `sewers`           | map-6  | 是   | 是     | 29   | 2493       | 26    | 1          | 1          |
| `training_grounds` | map-0  | 是   | 是     | 6    | 289        | 4     | 0          | 1          |
| `worm`             | —      | 是   | 否     | 0    | 74         | 0     | 0          | 0          |

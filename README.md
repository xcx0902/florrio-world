# florrio-world

当前版本 florr.io 的服务端重建项目：使用固定的原版客户端，实现独立的 C++20 权威服务端。客户端身份由 `data/client.json` 选择，地图、协议、内容与玩法规则分别从各自的当前版本数据加载。

## 本地运行

首次安装请阅读[完整安装与启动教程](INSTALLATION.md)，包含 Windows（WSL2）、Linux 和 macOS 的依赖安装、构建、启动与常见问题。

需要 Node.js 22+、CMake 3.20+、C++20 编译器、SQLite3 和 OpenSSL 3.0+ Crypto 开发库。首次构建会下载固定版本的 Boost 头文件。

```sh
npm ci
npm run build
npm start
```

打开 **<http://localhost:8490/>** 或 **<http://127.0.0.1:8490/>**。默认存档为 `data/local/guests.sqlite`，端口可通过 `WORLD_PREVIEW_PORT` 或 `--port` 修改。

独立 Rift 模式使用 `npm start -- --rift`，纯内存运行，不读写数据库，也不提供管理、注册或 Bug 页面。双服部署及奖励兑换见 [Rift 独立模式](docs/rift.md)。

允许局域网设备通过本机 IP 访问：

```sh
npm start -- --host 0.0.0.0
# 也可使用环境变量：WORLD_PREVIEW_HOST=0.0.0.0 npm start
```

随后在其他设备访问 `http://服务器IP:8490/`。`--host` 也可指定本机的某个 IPv4 或 IPv6 地址；默认只监听 `127.0.0.1`。客户端的发现与 WebSocket 会跟随页面地址和端口。

静态资源可通过启动参数 `--cdn https://static.example.com/florrio/release-001/` 改为从 CDN 加载；
不指定时仍由本机服务器提供。先运行 `npm run export:cdn -- --out build/cdn/release-001`，
将输出目录内的文件按原结构上传到该前缀。上传清单、响应头和更新步骤见 [CDN 部署](docs/cdn.md)。
CDN 资源加载失败或超时时，页面会自动刷新一次并回源服务器，随后 5 分钟内优先使用服务器资源。

地图模拟和玩家投影共用常驻线程池。线程池优先分配各地图的模拟任务，空闲线程协助同图的花瓣转速、
启用判定、轨道排布、伤害接触检测和实体碰撞候选生成。单图达到 512 个实体后也会启用线程池。
同图玩家较多时分批并行投影。可通过 `npm start -- --world-threads 4` 限制工作线程，`--world-threads 1` 切回串行。
默认值 `0` 根据硬件核数和任务数选择，显式上限为 64。
各图完成同一 tick 后统一处理转图与投影。性能对照见[并行模拟实测](reports/world-parallel-performance-2026-12-10.md)。
模拟间隔（tick）和发布间隔（publish）默认均为 30 ms，每次启动可独立修改：

```sh
npm start -- --tick-ms 30 --publish-ms 60
```

省略的参数沿用默认值，启动参数只对本次运行生效。两者均须为正整数毫秒；
发布在模拟步结束时检查，实际频率不会高于 tick 频率。
30/60 ms 配置的实测见[30 ms 性能记录](reports/world-30ms-compiler-performance-2026-12-10.md)。

独立账号页位于 **`/register`**，提供注册、登录和重设密码三个页签。注册时用户名直接保存为游戏的永久昵称；注册或登录成功后，将 Token 写入 `localStorage.cp6_player_id` 并自动跳转游戏主页，不通过 URL 传递 Token。原有 `/?token=...` 登录链接继续可用，验证账号后写入本地存储并启动原版客户端。详细规则见[账号注册与登录](docs/accounts.md)。

管理员页面位于 **`/admin`**，使用游戏同源登录状态。管理员由数据库 `guests.is_admin` 设置，可查看用户在线状态、地图和公会，修改库存、等级、Stars 及全局初始花瓣和每日登录赠送 Stars。设置方式见[管理页面](docs/admin.md)。

原版商店默认每 20 小时随机轮换十个花瓣，稀有度数量和刷新间隔可在管理页配置，也可立即刷新，支持 Stars 购买、锁定和解锁报价。每日登录 Stars 按 UTC+8 自然日发放，默认赠送量为 `0`，可在管理页开启。详见[商店与 Stars](docs/shop.md)。

Bug 报告页面位于 **`/report-bug`**。所有人可查看报告，已登录账号和游戏游客可提交并自动记录用户名；管理员可修改状态或删除报告。详见 [Bug 报告](docs/bugs.md)。

## 主要入口

- [原版资源与提取结果](reference/52618cae/README.md)：当前客户端快照和研究材料（历史快照各自保留 README）。
- [协议说明](docs/protocol/transport.md)：传输、消息与客户端对接。
- [协议版本层](protocol/README.md)：共享 build 定义、生成绑定与后续升级步骤。
- [52618cae 迁移验收](reports/client-update-52618cae.md)：本次变化、迁移范围及实际验证报告（[8dc46ade](reports/client-update-8dc46ade.md) 等历史报告保持原身份）。
- [内容目录](docs/catalog.md)、[世界地图](docs/world-maps.md)、[经济与配装](docs/economy.md)：主要玩法说明。
- [Rift 独立模式](docs/rift.md)：独立启动、单局规则、内存状态及主服奖励兑换。
- [模拟契约](docs/simulation-contract.md)、[怪物与花瓣机理](docs/behaviors.md)：运行时规则及校准证据边界。
- [商店与 Stars](docs/shop.md)：可配置轮换、锁定报价、购买与每日登录赠送。
- [小队、公会与聊天](docs/social.md)：原生社交入口、聊天命令、保存与结算规则。
- [账号注册与登录](docs/accounts.md)：注册、登录、重设密码与原有登录链接兼容。
- [管理页面](docs/admin.md)：数据库管理员权限、用户存档及全局初始花瓣。
- [编码规范](docs/conventions.md)：开发约定。
- [录像分析工具](tools/recording/README.md)：录制数据与 WebSocket 分析。

## 常用验证

```sh
npm run verify:reference  # 校验原版资源
npm run test:wire         # 构建并运行 C++ 测试
npm run test:unit         # Node.js 单元测试
npm run test:browser      # 原版浏览器验收
```

浏览器验收使用已安装的 Chrome，可通过 `WORLD_BROWSER` 指定路径；报告保存到 `reports/local/`。其余命令见 [package.json](package.json)。
浏览器用例按功能命名，例如 `--case session-*`、`--case multiplayer`、`--case map-garden`、`--case portals`；使用 `--case '*'` 运行全部用例。
`npm run verify:standalone` 在不含历史计划、已编译产物和相邻仓库的副本中构建、测试并启动宿主。

GitHub Actions 的 [CI 工作流](.github/workflows/ci.yml) 在推送、Pull Request 和手动触发时运行 CTest、Node.js、Python 工具与数据测试以及浏览器验收，并验证独立构建；仅存放静态资源的 `cdn` 分支除外。浏览器脚本自动发现并分为四组，共用同一次构建的宿主，主浏览器验收使用 `--case '*'`。测试报告、截图和日志可在工作流的 Artifacts 中下载。
各测试类别独立执行；原生测试失败后，已构建的宿主仍供 Node.js 与浏览器测试使用。同组浏览器脚本也会在失败后继续，最后由 `All test results` 任务汇总所有类别及每个浏览器脚本的结果，任一类别失败都会使最终检查失败。
CI 不运行 `tests/protocol-spec.test.mjs` 和 `tests/recording/` 下的协议、录像分析测试，也不依赖未纳入版本控制的研究证据或私人录像。

原始游戏资源归其原权利人，仅作为兼容性研究输入；字体许可随快照保存。

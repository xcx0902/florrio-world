# 全新安装与启动

本文介绍如何从零安装并在本机启动 florrio-world，分别提供 Windows（WSL2）、Linux 和 macOS 的步骤。完成后，在浏览器打开 `http://localhost:8490/` 即可进入原版客户端。

本项目同时运行 Node.js 本地 HTTP / WebSocket 代理和 C++20 服务端；`npm start` 会自动启动两者。

## 环境依赖

| 依赖 | 要求与用途 | 获取方式 |
| --- | --- | --- |
| Git | 获取项目源码 | Linux 包管理器；macOS Command Line Tools |
| Node.js 与 npm | Node.js **22 或以上**；npm 随 Node.js 安装 | 本文使用 Linux / WSL 的 nvm 或 macOS 的 Homebrew 安装 Node.js 22 |
| CMake | **3.20 或以上** | 系统包管理器或 Homebrew |
| C++ 编译器与构建工具 | 支持 **C++20** 的编译器，以及 Make 等构建工具 | Ubuntu 的 `build-essential`；macOS 的 Xcode Command Line Tools |
| SQLite3 开发库 | 包括头文件及链接库，用于本地存档 | Ubuntu 的 `libsqlite3-dev`；Homebrew 的 `sqlite` |
| OpenSSL 开发库 | **3.0 或以上**，需要 Crypto 组件 | Ubuntu 的 `libssl-dev`；Homebrew 的 `openssl@3` |
| Boost 头文件 | 项目锁定为 **1.86.0** | 首次 CMake 配置时自动下载并校验，无需另行安装 |
| 浏览器 | 能运行 WebAssembly / WebGL 的浏览器，可使用 Chrome 或 Edge | 浏览器官方安装渠道；Windows 可直接使用已有的 Edge |

首次安装需要联网获取源码、npm 包和 Boost。SQLite 是嵌入式数据库，不需要另外启动数据库服务。Python 3 用于地图编译、数据生成和录像分析等维护任务，普通构建和启动无需安装。

## Windows：使用 WSL2 + Ubuntu

本教程使用 WSL2 中的 Linux 工具链运行服务，并用 Windows 浏览器访问。以下不是原生 PowerShell / MSVC 构建教程。

### 1. 安装 WSL2

使用 Windows 11，或 Windows 10 2004（内部版本 19041）及以上版本。以管理员身份打开 **PowerShell**，执行：

```powershell
wsl --install -d Ubuntu-24.04
```

按提示重启电脑，打开开始菜单中的 Ubuntu 24.04，完成 Linux 用户名和密码设置。输入密码时终端不显示字符，属于正常现象。

在 PowerShell 中检查：

```powershell
wsl --list --verbose
```

确认 `Ubuntu-24.04` 的 `VERSION` 为 `2`；如为 `1`，执行：

```powershell
wsl --set-version Ubuntu-24.04 2
```

如果系统提示虚拟化未启用，按 WSL 官方安装说明启用固件中的虚拟化及 Windows 的虚拟机平台功能后重试。

### 2. 在 Ubuntu 中安装并启动

接下来所有安装、克隆、构建和启动命令都在 **Ubuntu 终端**中执行。完整执行下方 [Linux 安装步骤](#linuxubuntu--debian)，使用 Ubuntu 的用户主目录保存项目，例如 `~/florrio-world`。不要混用 Windows 安装的 Node.js、npm 或 CMake。

运行 `npm start` 后保持 Ubuntu 终端打开，在 **Windows 浏览器**访问：

```text
http://localhost:8490/
```

以后可以从开始菜单打开 Ubuntu，或在 PowerShell 中执行 `wsl -d Ubuntu-24.04`，再按[日常启动](#日常启动停止与存档)操作。

WSL 安装及本机网络访问的官方说明见 [Microsoft WSL 安装文档](https://learn.microsoft.com/windows/wsl/install)和 [WSL 网络文档](https://learn.microsoft.com/windows/wsl/networking)。

## Linux：Ubuntu / Debian

以下以 **Ubuntu 24.04 LTS** 为例，也适用于 WSL2 中的 Ubuntu 24.04。其他 Debian 系发行版可以使用相同包名，但应先确认软件版本满足上面的要求；其他发行版需用自己的包管理器安装等价开发包。

### 1. 安装编译与系统依赖

打开终端执行：

```sh
sudo apt update
sudo apt install -y git curl ca-certificates build-essential cmake libsqlite3-dev libssl-dev
```

检查工具是否就绪：

```sh
git --version
cmake --version
c++ --version
```

CMake 应为 3.20 或以上。Ubuntu 24.04 默认工具链提供所需的 C++20 支持和 OpenSSL 3 开发库。

### 2. 安装 Node.js 22 与 npm

使用 [nvm 官方项目](https://github.com/nvm-sh/nvm)安装并管理 Node.js，避免发行版仓库中的 Node.js 版本过低：

```sh
curl -fsSL https://raw.githubusercontent.com/nvm-sh/nvm/v0.40.3/install.sh -o /tmp/florrio-world-nvm-install.sh
bash /tmp/florrio-world-nvm-install.sh
export NVM_DIR="$HOME/.nvm"
. "$NVM_DIR/nvm.sh"
nvm install 22
nvm alias default 22
nvm use 22
node --version
npm --version
```

`node --version` 应输出 `v22.x.x`。安装脚本会配置 shell 启动文件；如果新终端里找不到 `nvm` 或 `node`，重新执行上面的 `export NVM_DIR=...` 和 `. "$NVM_DIR/nvm.sh"`，再运行 `nvm use 22`。不要使用 `sudo npm`。

### 3. 获取项目并首次构建

```sh
cd ~
git clone https://github.com/xcx0902/florrio-world.git
cd florrio-world
npm ci
npm run verify:reference
npm run build
npm start
```

如果仓库需要权限，请先确保 Git 能访问该仓库。`npm ci` 按锁文件安装 Node.js 依赖；`verify:reference` 检查随仓库保存的原版客户端资源；首次 `build` 会下载锁定版本的 Boost，再编译服务端和原生测试程序。

启动成功后终端会输出 `World original client: http://localhost:8490/`。保持终端运行，在本机浏览器打开这个地址。Windows / WSL 用户使用 Windows 浏览器打开同一地址。

## macOS

以下使用 Xcode Command Line Tools 和 Homebrew。Apple Silicon 与 Intel Mac 的 Homebrew 安装路径不同，下面通过 `brew --prefix` 获取依赖位置。

### 1. 安装编译工具与 Homebrew

打开“终端”，执行：

```sh
xcode-select --install
```

在弹窗中完成 Command Line Tools 安装；如果提示已安装，继续下一步。它提供 Apple Clang、Make 和 Git 等工具。

如果尚未安装 Homebrew，按 [Homebrew 官网](https://brew.sh/)安装：

```sh
curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh -o /tmp/florrio-world-homebrew-install.sh
/bin/bash /tmp/florrio-world-homebrew-install.sh
```

安装结束后，执行安装器输出的 **Next steps** 中配置 `brew shellenv` 的命令，使当前终端和后续终端都能使用 `brew`。然后检查：

```sh
brew --version
clang++ --version
git --version
```

### 2. 安装 Node.js、CMake 与开发库

```sh
brew install node@22 cmake openssl@3 sqlite
export PATH="$(brew --prefix node@22)/bin:$PATH"
node --version
npm --version
cmake --version
```

`node@22` 的可执行文件需要加入 `PATH`。上面的 `export` 对当前终端生效；使用 macOS 默认 zsh 时，把同样一行加入 `~/.zshrc`，新终端即可直接使用 Node.js 22。使用其他 shell 时添加到相应的启动文件。

### 3. 获取项目并首次构建

```sh
cd ~
git clone https://github.com/xcx0902/florrio-world.git
cd florrio-world
npm ci
npm run verify:reference
cmake -S . -B build/world/native -DCMAKE_BUILD_TYPE=Release \
  -DOPENSSL_ROOT_DIR="$(brew --prefix openssl@3)" \
  -DCMAKE_PREFIX_PATH="$(brew --prefix sqlite)"
cmake --build build/world/native --parallel 4
npm start
```

首次配置时显式传入 Homebrew 的 OpenSSL 和 SQLite 路径，帮助 CMake 找到开发库。这两条 CMake 命令完成 `npm run build` 对应的配置和编译工作，结果同样位于 `build/world/native/`。后续未更换依赖位置时，可以直接使用 `npm run build`，CMake 会保留缓存中的查找路径。

保持终端运行，在浏览器打开 `http://localhost:8490/`。

## 日常启动、停止与存档

安装完成后，再次启动只需在项目根目录执行：

```sh
cd ~/florrio-world
npm start
```

如果克隆到其他位置，请使用实际目录。启动入口会自动启动 C++ 服务端并代理客户端连接，不需要另开终端手动启动 `world_host`。编译产物必须已存在；修改 C++ 源码后先执行 `npm run build`。

- **访问地址**：本机使用 `http://localhost:8490/` 或 `http://127.0.0.1:8490/`；其他设备通过下方的监听 IP 配置访问。请通过 HTTP 服务打开，不要双击 `web/index.html`。
- **开始游戏**：按原版客户端提示使用游客流程；如果出现 Passkey 提示，可选择原生的 Skip。Passkey 使用说明见 [Passkey 注册与登录](docs/protocol/passkeys.md)，HTTP IP 页面使用游客流程。
- **停止服务**：在运行 `npm start` 的终端按 `Ctrl+C`，入口会关闭本地代理及其 C++ 子进程。
- **服务端存档**：默认位于项目内的 `data/local/guests.sqlite`，首次运行会创建。备份时先停止服务，再复制整个 `data/local/` 目录。游客身份还依赖浏览器本地数据，恢复数据库后应使用原浏览器配置及相同访问地址。
- **WSL 文件位置**：例如 Linux 中的 `~/florrio-world/data/local/`；可在该目录执行 `explorer.exe .` 用 Windows 资源管理器打开。
- **监听范围**：Node.js 入口默认绑定 `127.0.0.1`；通过 `--host` 或 `WORLD_PREVIEW_HOST` 可指定监听 IP。C++ 后端由入口代理，仍使用自动分配的回环端口。

### 独立 Rift 模式

同一套构建可使用 `npm start -- --rift` 启动 Rift，不读写任何 SQLite 数据库，也不提供管理、注册或 Bug 页面。与主服同时运行时指定不同端口，例如 `npm start -- --rift --port 8492 --rift-main-url http://localhost:8490/`。一局结束后，死亡玩家须点 Continue 并由客户端确认回到主页；所有玩家均已退出游戏或断线，且奖励凭据已确认收到后进程关闭。部署、复活和奖励公钥配置见 [Rift 独立模式](docs/rift.md)。

### 清理旧存档记录

新版服务端首次打开旧存档时自动升级到 v31，删除 `pickup_outbox`、`pickup_operations`、`mob_defeat_events`、`economy_operations` 和 `npc_operation_results` 五张表及其全部历史记录。玩家的库存、经验、累计击杀、NPC 冷却和锻造归属继续持久保存。重启后玩家通过完整库存同步恢复物品，旧拾取动画不会补发。

游戏进程在内存中管理这五类记录，每 10 秒尝试清理已完成且无需重试的记录。主连接与奖励线程共享同一份缓存。每份存档应只由一个游戏进程提供服务。

删表释放的页面可由 SQLite 复用，文件大小可能维持原值。升级后运行 `npm run db:cleanup` 可只读预览空闲页占用、零余额库存行和过期公会邀请。要收缩文件，先停止使用该存档的所有服务，再运行 `npm run db:cleanup -- --apply`。自定义存档可在 `--` 后追加 `--db /path/to/guests.sqlite`。脚本申请独占锁，在数据库旁的 `backups/` 中备份当前存档，清理后执行 `VACUUM`。只有空闲页时也可执行压缩。

离线工具还支持 v6 至 v30 存档。对这些版本，脚本会额外清理已投递的拾取通知、已结算的旧世界拾取和击杀去重记录、会话经济操作及对应 NPC 结果、Sacrifice 操作。旧版服务端仍需的待投递拾取及其账本、其他格式的操作键会保留至 v31 迁移。

预览和正式清理都会报告存档里已有的外键异常。脚本在提交前逐项对比清理前后的异常，发现新增异常就回滚。若清理后仍有历史异常，脚本会列出涉及的表和数量，例如管理员档案缺失的 Bug 奖励凭证会保留并提示。

### 修改端口

在 Linux、macOS 或 WSL 的终端中：

```sh
WORLD_PREVIEW_PORT=8492 npm start
```

随后访问 `http://localhost:8492/`。这是浏览器访问的入口端口；C++ 后端由入口自动分配本机端口，无需另行设置。

### 指定监听 IP，允许局域网访问

```sh
npm start -- --host 0.0.0.0 --port 8490
```

`0.0.0.0` 表示监听所有 IPv4 网卡。假设服务器的局域网 IP 为 `192.168.1.20`，其他设备访问 `http://192.168.1.20:8490/`。也可只监听该网卡：

```sh
npm start -- --host 192.168.1.20
# 环境变量形式；命令行参数优先
WORLD_PREVIEW_HOST=0.0.0.0 WORLD_PREVIEW_PORT=8490 npm start
```

IPv6 示例为 `npm start -- --host ::1`，访问 `http://[::1]:8490/`；监听所有 IPv6 网卡可使用 `--host ::`。浏览器、服务发现和 WebSocket 使用相同的页面地址与端口，客户端无需另填服务器 IP。

如需直接运行 C++ 主机，其监听参数同样为 `build/world/native/world_host --host 127.0.0.1 --port 8491`。日常运行仍使用 `npm start`，由 Node 入口提供原版客户端资源。

### 修改模拟与发布间隔

tick 和 publish 默认均为 30 ms，可在每次启动时独立指定：

```sh
npm start -- --tick-ms 30 --publish-ms 60
```

`--tick-ms` 是模拟步长，`--publish-ms` 是向客户端发布世界状态的间隔，均为正整数毫秒。
省略的参数沿用默认值，设置仅对本次运行生效。发布在模拟步结束时检查，实际频率不会高于 tick 频率。
直接运行 C++ 主机时同样支持这两个参数；启动日志 `simulation.stepMs/publishMs` 记录实际生效值。

### 验证安装

可在另一个终端中，从项目根目录执行：

```sh
npm run verify:reference
curl --fail http://localhost:8490/world/health
```

第二条命令要求服务正在运行；修改过端口时也要修改这里的地址。应返回服务端健康信息 JSON，其中：

- `buildTime`：本次服务端构建的 UTC 时间（ISO 8601），同时提供 `buildType` 和 `compiler`。
- `sourceSha256`：按仓库相对路径列出的逐文件 SHA256，覆盖 `server/` 的 C++ 源码与头文件、CMake 配置和依赖锁文件。构建时嵌入二进制，运行时不依赖源码目录；增量构建会刷新，源码和构建身份未变时保留原构建时间。设置 `SOURCE_DATE_EPOCH` 时按该时间生成，以支持可复现构建。
- `environment`：当前运行系统、内核发行版本、内核版本详情和 CPU 架构。
- `cpu`：CPU 型号、逻辑核心数和物理核心数；无法探测的型号为 `unknown`，核心数为 `null`。支持 macOS 和 Linux（含 WSL2）。
- `worldThreads` 是地图模拟和玩家投影共用的并行线程上限，自动模式已解析为具体数值。`worldWorkerThreads` 是当前已创建的工作线程数，单图多人投影也可使用多个工作线程。
- `cpu.usagePercent`：运行主机的整体 CPU 利用率（`0`–`100`）；`cpu.cores` 按逻辑核心列出 `id` 和 `usagePercent`，不是仅统计本服务进程。每秒读取系统计数器，以相邻两次采样间的忙碌时间比例计算；Linux 的 idle 和 iowait 均视为空闲。`sampleWindowMs` 是实际采样窗口，`sampleAgeMs` 是样本距当前的时间。首个采样窗口尚未完成或数据不可用时，利用率为 `null`；接口读取最近样本，不等待采样。

管理员可在 `/admin` 的「性能」页查看线程、CPU 和执行耗时，页面可见时每 2 秒刷新。
数据接口为 `GET /world/admin/performance`，沿用管理页的 Bearer 身份验证，仅管理员可读。
线程和 CPU 字段与健康接口口径相同。

`tick` 统计所有已加载世界的一次模拟步骤（包含并行工作线程的等待），
`publish` 统计一次发布中所有连接的状态投影和发送入队，不包含异步网络写入等待。
两者独立记录单调时钟耗时，`budgetMs` 分别使用实际生效的 `--tick-ms` 和 `--publish-ms`。
最近 60 秒内各保留最多 65,536 个样本；`p50Ms`、`p95Ms`、`p99Ms` 使用 nearest-rank 分位数，
`overBudgetPercent` 是耗时严格大于预算的样本占比（`0`–`100`），另有 `samples` 和 `overBudgetSamples`。
没有样本时分位数和超预算比例均为 `null`，不显示为零。

需要进一步验证时：

```sh
npm run test:unit
npm run test:wire
```

浏览器自动验收 `npm run test:browser` 另外需要安装 Chrome，可通过 `WORLD_BROWSER` 指定可执行文件路径。普通启动不需要先运行浏览器自动验收，也无需额外执行 Playwright 浏览器下载。

## 常见问题

| 现象 | 处理方式 |
| --- | --- |
| `node` / `npm` / `cmake` 找不到，或 Node.js 低于 22 | 按当前系统的步骤安装并加载 PATH；WSL 内使用 Linux 工具，macOS 加载 `node@22` 的 PATH。 |
| CMake 找不到 SQLite3 或 OpenSSL | Ubuntu 安装 `libsqlite3-dev` 和 `libssl-dev`，仅有命令行程序不够；macOS 重跑带 `OPENSSL_ROOT_DIR` 和 `CMAKE_PREFIX_PATH` 的配置命令。 |
| Boost 下载超时或失败 | 确认能访问 `archives.boost.io` 并重试构建；也可使用下方的离线压缩包方式。 |
| `world_host` 无法启动、提示 `ENOENT` | 确认从项目根目录运行且已成功编译，检查 `build/world/native/world_host` 是否存在；Windows 用户按 WSL 路线执行。 |
| `EADDRINUSE` | 入口端口已被占用，停止占用程序，或用 `WORLD_PREVIEW_PORT=8492 npm start` 切换端口。 |
| 页面一直 Loading | 确认终端中服务仍在运行，使用当前启动入口提供的客户端；检查 `verify:reference` 结果及浏览器控制台错误。 |
| 原版资源校验失败或缺失 | 恢复同一提交中的 `reference/` 文件，重新运行 `npm run verify:reference`；不能用其他版本的 JS / WASM 替换快照。 |
| 编译进程因内存不足退出 | 使用 `cmake --build build/world/native --parallel 1` 降低并发。 |
| WSL 中健康检查成功，但 Windows 浏览器打不开 | 先排除 Windows 上的同端口冲突、代理和 WSL localhost 转发配置问题，参考上面的 WSL 网络文档。 |

### 使用预先下载的 Boost 压缩包

在能联网的机器上，从项目锁文件 `cmake/dependencies.lock.json` 记录的官方地址下载 **`boost_1_86_0.tar.bz2`**，保持压缩包原样，将其复制到目标机器。配置时指定绝对路径，例如：

```sh
cmake -S . -B build/world/native -DCMAKE_BUILD_TYPE=Release \
  -DWORLD_BOOST_ARCHIVE=/absolute/path/to/boost_1_86_0.tar.bz2
cmake --build build/world/native --parallel 4
npm start
```

将 `/absolute/path/to/boost_1_86_0.tar.bz2` 替换为实际文件路径；包含空格时给整个路径加双引号。macOS 首次配置时还需加上前文的 OpenSSL / SQLite 参数。CMake 会按锁文件验证 SHA-256；此方式仅替代 Boost 下载，其他依赖仍需事先安装。

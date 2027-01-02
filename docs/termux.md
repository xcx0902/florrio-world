# Termux (Android) 构建

`build-for-termux.sh` 用于在 Termux（Android，aarch64）上安装依赖、配置并编译 `world_host`。

## 前置条件

- Termux（官方版，非 root）
- 仓库位于支持符号链接的文件系统（例如 `~/florrio-world`）。**不要放在 `/storage/emulated/0/` 或 `/sdcard/`**，Android 共享存储不支持 symlink，`npm ci` 和脚本的 symlink 检查都会失败。
- 首次运行需要网络：`pkg install` 安装依赖、`git clone` 拉取仓库、CMake 首次配置下载固定版本 Boost 头文件。
- 同一仓库同一时刻只能运行一个 `build-for-termux.sh` 实例。脚本用 `.git/florrio-termux-build.lock` 上的 `flock` 串行化；第二个实例会立即失败并提示。

脚本会自动检测并安装以下包（缺失时通过 `pkg install -y` 安装）：

`git`、`cmake`、`ninja`、`clang`、`nodejs-lts`、`python`、`pkg-config`、`util-linux`、`sqlite`、`openssl`。

Node 需 >= 22，CMake 需 >= 3.20，OpenSSL 需 >= 3.0（Crypto 组件）。

## 快速开始

在仓库根目录：

```sh
bash build-for-termux.sh
```

首次运行会：

1. 检查并安装缺失依赖。
2. 校验当前文件系统支持符号链接。
3. 获取仓库级并发锁。
4. 校验当前分支 upstream 对应的 remote URL。
5. `git pull --ff-only` 更新仓库（若脚本自身在 pull 后有更新，会重新执行新版脚本）。
6. `npm ci`。
7. 首次或生成器不匹配时 `cmake -G "Ninja Multi-Config" ...` 配置，之后直接编译。
8. 编译失败自动重试（默认 2 次），不删除构建目录，重跑即断点续跑。
9. 更新 `build/world/native/world_host` 软链接到实际产物。
10. 释放并发锁（进程退出时自动释放）。

构建完成后启动：

```sh
npm start
```

打开 <http://127.0.0.1:8490/>。

如果脚本**不在仓库内**（例如通过聊天发送到 Termux 的独立文件），运行后会：

1. 安装缺失依赖。
2. `git clone` 到 `./florrio-world`（已有合法仓库则复用）。
3. `git pull --ff-only`。
4. `exec` 仓库内的 `build-for-termux.sh --continue`。
5. 仓库外的引导脚本在构建成功后自动删除（仅当自身名为 `build-for-termux.sh`、不是 symlink、位于仓库外）。

## 选项

| 选项 | 说明 |
|---|---|
| `--debug` | 使用 `Debug` 配置（默认 `Release`）。产物在 `build/world/native/Debug/world_host`，软链接会指向它。 |
| `--dry-run` | 只打印将要执行的命令，不执行 `pkg install`、`git clone`、`git pull`、`rm -rf`、`npm ci`、`cmake`、`ln`。symlink 实测与并发锁检查也会跳过。 |
| `--jobs N` | 并行编译任务数（默认 `2`）。手机内存有限，建议保持 1-2。 |
| `--retries N` | 构建失败自动重试次数（默认 `2`）。重试前不会删除构建目录，Ninja 会从断点继续。 |
| `--continue` | 由外部引导脚本调用时使用，跳过 clone 检查并在构建成功后清理外部引导脚本。一般不需要手动传。 |
| `-h`, `--help` | 显示帮助。 |

## 环境变量

| 变量 | 默认值 | 说明 |
|---|---|---|
| `FLORRIO_REPO_URL` | `https://github.com/xcx0902/florrio-world.git` | 覆盖 clone 使用的仓库 URL。仅支持 `https://`、`http://`、`git://`、`ssh://`、`git@` scp 形式或本地路径；`ext::`、`file::` 等会被拒绝。非官方 URL 会打印警告。 |
| `FLORRIO_BUILD_RETRIES` | `2` | 覆盖默认重试次数。 |
| `JOBS` | `2` | 覆盖默认并行度。 |
| `FLORRIO_ALLOW_NON_TERMUX` | 未设置 | 设为 `1` 允许在非 Termux 环境运行（仅测试用）。 |
| `FLORRIO_SELF_UPDATED` | 内部使用 | 由脚本自身设置为 `1`，防止 `git pull` 后脚本自更新循环。 |
| `FLORRIO_BUILD_LOCK_HELD` | 内部使用 | 由脚本自身设置为 `1`，标记当前进程已持有并发锁（`exec` 自更新后沿用同一 fd）。 |
| `FLORRIO_BOOTSTRAP_SCRIPT` | 内部使用 | 由外部引导脚本设置为自身路径，供构建成功后的清理逻辑使用。 |

## 为什么强制 `Ninja Multi-Config`

`cmake/BuildIdentity.cmake` 用 `$<CONFIG>` 生成 `build_info.cpp`：

```cmake
set(WORLD_BUILD_INFO_SOURCE "${CMAKE_CURRENT_BINARY_DIR}/generated/$<CONFIG>/build_info.cpp")
```

在单配置生成器（Unix Makefiles）下，`add_library` 的源文件列表在配置阶段求值 `$<CONFIG>` 为空，而 `add_custom_target` 在构建阶段求值为 `Release`，两边路径不匹配，CMake 配置阶段会报：

```text
Cannot find source file: .../build/world/native/generated/build_info.cpp
```

`Ninja Multi-Config` 是多配置生成器，`$<CONFIG>` 在配置阶段即可解析，路径一致。所以脚本强制使用 `-G "Ninja Multi-Config"`，并在检测到 `CMakeCache.txt` 的生成器不是 `Ninja Multi-Config` 时自动清理构建目录。

如果上游修复了 `BuildIdentity.cmake` 的路径问题，可以不再强制该生成器，但脚本的自动清理逻辑仍兼容既有构建目录。

## 产物与软链接

构建完成后：

- 实际二进制：`build/world/native/<Config>/world_host`
- `tools/client/serve.mjs` 固定查找：`build/world/native/world_host`

脚本在编译完成后执行：

```sh
ln -sfn -- "<Config>/world_host" build/world/native/world_host
```

这样 `npm start` 不需要修改即可找到正确产物。使用软链接而非复制，重新编译后自动生效。

## 增量构建

- 首次：`rm -rf build/world/native` → `cmake -G "Ninja Multi-Config" ...` → 编译。
- 后续：直接 `cmake --build ... --config Release --parallel 2`，Ninja 只重编改动的文件。
- 检测到旧生成器（非 `Ninja Multi-Config`）时：清理构建目录 → 重新配置。
- 检测到 `Debug`/`Release` 切换时：`<Config>/world_host` 路径不同，软链接指向当前配置。

## 并发与锁

脚本在进入仓库后、`git pull` 之前获取仓库级锁：

```sh
flock -n <fd> .git/florrio-termux-build.lock
```

- 锁由 `util-linux` 的 `flock` 提供，脚本会在缺失时自动 `pkg install util-linux`。
- 第二个实例会立即以「另一个 build-for-termux.sh 进程正在运行」退出，不会等待，也不会污染 `node_modules` 或 `build/world/native`。
- 锁文件位于 `.git/` 下，不被 git 跟踪，也不受 `rm -rf build/world/native` 影响。
- 脚本 `exec` 自更新后沿用同一个 fd 和 `FLORRIO_BUILD_LOCK_HELD=1`，不会重复加锁，也不会提前释放。
- 进程退出（正常或异常）时内核自动释放锁。

## 故障排查

### `npm ci` 报 `EPERM: operation not permitted, symlink`

项目位于 Android 共享存储（`/storage/emulated/0/` 或 `/sdcard/`）。移到 Termux 私有目录（`~/`）后重试。

### CMake 报 `Cannot find source file: .../build_info.cpp`

使用了单配置生成器。脚本会自动使用 `Ninja Multi-Config`，若手动运行 CMake 请自行加 `-G "Ninja Multi-Config"`。

### 编译被 OOM 杀（`Killed` / `cc1plus: fatal error: Killed signal`）

`--jobs` 太高。降到 `--jobs 1` 重跑，Ninja 会从断点续跑，不会从头来。Boost 头文件编译很吃内存。

### `git pull` 失败

脚本会 `die`。手动检查仓库状态（未提交改动、分支分叉、remote 配置）后重跑。`--ff-only` 只接受 fast-forward，不会产生合并提交。

### 没有 upstream remote

脚本会打印警告并跳过 `git pull`，继续用当前版本构建。可以手动设置：

```sh
git branch --set-upstream-to=origin/online
```

### `另一个 build-for-termux.sh 进程正在运行`

同一仓库已有实例在跑。等它结束（`ps` 查看、或看 `build-for-termux.sh` 终端），或确认无残留进程后重试：

```sh
# 查看持有锁的进程（有 lsof 的话）
lsof .git/florrio-termux-build.lock 2>/dev/null || true
# 或直接找进程
ps -ef | grep build-for-termux.sh | grep -v grep
```

锁文件本身不需要删除——`flock` 锁绑定在进程上，进程退出即释放。

### `world_host` 找不到（`spawn ... ENOENT`）

软链接缺失。检查：

```sh
ls -l build/world/native/world_host
```

若缺失，重跑脚本会自动重建，或手动：

```sh
ln -sfn -- Release/world_host build/world/native/world_host
```

### 终端无输出但提示符正常

可能是不小心按了 Ctrl-S（XOFF）暂停了终端输出。按 Ctrl-Q（XON）恢复，或在 `~/.bashrc` 加 `stty -ixon` 永久禁用 flow control。

## 安全说明

- 脚本会自动 `git pull --ff-only`，并在脚本自身有更新时 `exec` 新版脚本。**这等价于信任远程仓库的最新提交**，只应在信任的仓库上运行。
- `FLORRIO_REPO_URL` 和实际 pull 的 remote URL（解析 `branch.<name>.remote`，fallback `origin`）都经过协议白名单校验；`ext::`、`file::` 等会被拒绝。
- `git clone`、`rm -rf`、`ln -sfn`、`rm -f` 使用 `--` 防止选项注入。
- `cleanup_bootstrap` 只删除满足以下条件的文件：`--continue` 且 `FLORRIO_BOOTSTRAP_SCRIPT` 已设置、路径在仓库外、basename 为 `build-for-termux.sh`、不是 symlink、不是当前脚本自身。
- `verify_build_paths` 拒绝 `build`、`build/world`、`build/world/native`、`node_modules` 任一级为 symlink，并校验 `realpath` 仍在仓库内。
- 并发锁通过 `.git/florrio-termux-build.lock` 的 `flock` 实现；锁文件在 `.git/` 下，不由 git 跟踪。
- git 全局/系统配置（`url.*.insteadOf`、`protocol.*.allow` 等）视为本机信任边界。
- `npm ci` 会写入 `node_modules` 并可能执行 `package.json` 的 install scripts，属信任仓库边界的正常行为。

## 与 `npm run build` 的关系

仓库的 `npm run build` 使用默认生成器（Unix Makefiles），在 Termux 上会触发上文提到的 `build_info.cpp` 路径问题。**Termux 用户请使用 `build-for-termux.sh`**。

`npm run build` 在 Linux/macOS 桌面环境（或默认生成器为多配置时）不受影响。

## 与 `tools/client/updater.mjs` 的关系

`online` 分支包含 `npm run update`（`tools/client/updater.mjs`）作为在线更新器，用于更新客户端资源和按文件分类触发重建。`build-for-termux.sh` 不依赖也不调用它，两者互不干扰：

- `build-for-termux.sh` 面向 Termux 首次/日常构建，直接 `git pull --ff-only` + CMake 构建。
- `updater.mjs` 面向线上运行时的增量更新和 CDN 资源切换。

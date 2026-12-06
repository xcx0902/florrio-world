# florrio-world

当前版本 florr.io 的服务端重建项目：使用固定的原版客户端，实现独立的 C++20 权威服务端。玩法与兼容性仍在持续完善，进度见[实施计划](goals/README.md)。

## 本地运行

首次安装请阅读[完整安装与启动教程](INSTALLATION.md)，包含 Windows（WSL2）、Linux 和 macOS 的依赖安装、构建、启动与常见问题。

需要 Node.js 22+、CMake 3.20+、C++20 编译器、SQLite3 和 OpenSSL 3.0+ Crypto 开发库。首次构建会下载固定版本的 Boost 头文件。

```sh
npm ci
npm run build
npm start
```

打开 **<http://localhost:8490/>**（请使用 `localhost`，直接访问 `127.0.0.1` 会停在 Loading）。默认存档为 `data/local/guests.sqlite`，端口可通过 `WORLD_PREVIEW_PORT` 修改。

## 主要入口

- [实施计划与进度](goals/README.md)：阶段目标、任务与验收记录。
- [版本与证据边界](goals/00-current-version-and-evidence.md)：当前客户端基线、已确认信息与待解问题。
- [原版资源与提取结果](reference/2026-12-06/README.md)：客户端快照和研究材料。
- [协议说明](docs/protocol/transport.md)：传输、消息与客户端对接。
- [协议版本层](protocol/README.md)：共享 build 定义、生成绑定与后续升级步骤。
- [2026-12-06 迁移验收](reports/client-update-2026-12-06.md)：本次变化、迁移范围及实际验证报告。
- [内容目录](docs/catalog.md)、[世界地图](docs/world-maps.md)、[经济与配装](docs/economy.md)：主要玩法说明。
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

原始游戏资源归其原权利人，仅作为兼容性研究输入；字体许可随快照保存。

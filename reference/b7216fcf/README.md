# 当前原版客户端快照

采集日期：2026-11-30，Asia/Shanghai。build：`b7216fcfdce20df7d438dec9bec4a7284e66f6f3`。

## 文件与来源

| 路径 | 内容 | 性质 |
| --- | --- | --- |
| `client.js` / `client.wasm` | 官方静态站下载的 JS 与 Wasm | 原始下载字节；完整大小、URL、SHA-256 见 [清单](../client-manifest.json) |
| `Ubuntu-B.ttf` | 同一 build 使用的字体 | 原始下载字节；许可在 `ubuntu-LICENCE.txt` |
| 图标及 `manifest.json` | 页面图标、安装图标和应用 manifest | 同一 build 静态站下载 |
| `index.remote.html` | 浏览器成功请求 `https://florr.io/` 的公开页面 | `Response.text()` UTF-8 保存的 HTML；不是 HTTP 传输层字节记录，也不是本地启动页面 |
| `embedded/` | 从 Wasm 的静态资源表提取的 252 文件 | 29 地图、85 语言文件、137 瓦片/tileset 文件、1 `m28n.json`；每个文件有原件位置与哈希 |
| `exports/` | 本地运行原件后调用原导出函数所得数据 | 118 花瓣、73 怪物、96 天赋记录；详见 `exports/provenance.json` |
| `analysis/` | 布局、JS 桥、候选目录、资源位置 | 自动提取的分析结果；不是原作者源代码 |
| `evidence/` | 原版登录截图、发现响应、调试记录、REA 证据 | 取证边界与失败案例均保留 |

原始 JS 为 126,021 字节，SHA-256 `6c48dd11aeedd5747fc9b90fb3927e2e43c92fb5b5f8eafb021e58274d541415`。
原始 Wasm 为 9,409,820 字节，SHA-256 `5bd99d3ef8e20d6ca7fb61dcee4368373d8615cbf5526e541240ebe67e034633`。

## 提取和解释

`npm run inspect:client` 只解析二进制，不执行游戏、不访问网络。它解析 Wasm active data segments，以经验证的 `{name_ptr,name_len,data_ptr,data_len}` 四个 LE u32 资源表项提取内容；`analysis/embedded-files.json` 记录表地址、内存地址、Wasm 文件偏移、长度和哈希。原版 Wasm 自身已经包含这些资源，预览不需要再从 HTTP 加载一份 `embedded/`。

`exports/*.jsonl` 来自原件 `_Util_GetPetals`、`_Util_GetMobs`、`_Util_GetTalents` 的 UTF-8 返回值，每行一个 JSON 对象。它们包含客户端目录 ID、稀有度提示数值、部分掉落和天赋依赖。稀有度记录是稀疏表示：字段缺失、空对象和 `false` 必须保留区别。服务端逻辑、默认值继承和 wire 类型映射仍需恢复。

`_Util_GetAssemblerMatrix` 此次只返回占位字符串，保存在 `exports/assembler-result.json`；没有恢复出 Assembler 配方矩阵。

文本索引中的 23 地图名键、84 怪物名键、120 花瓣名键、113 天赋名键含模板、子类和显示变体，不能直接当可玩实体数量；10 个稀有度名也不表示每个物品都有全部十档。29 个地图文件中存在历史/占位资源。配置有 `pyramid`，嵌入表中没有 `maps/pyramid.tmj`，其布局生成/下发流程待恢复。

## 已验证与仍待补齐

- 正常浏览器成功打开官方入口；记录了实际 JS/Wasm/font URL 和 `window.versionHash`。
- 线上点击 guest 后收到 `florrio-map-0-green/findEach/` 的 200 JSON，但画面持续 Connecting；未获得真实战斗、制作或传送证据。
- 本地 `http://localhost:8490/` 已显示原版登录画面，字体就绪；原 JS/Wasm 未打补丁。
- `evidence/local-preview-rea.json` 与 `local-preview-ipv4-loading.png` 是最初使用 `127.0.0.1` 时的失败证据；最终成功见 `local-preview.png`、`local-preview-summary.json`。Wasm `$3308` 的主机名比较可解释该差异。
- REA 静态证据压缩在 `evidence/rea-evidence.json.gz`；内含解码 WAT、工具身份、部分覆盖限制。WAT 不是原始 C++ 源码；JS 语义图触及保留上限，不能声称全图完整。

后续协议、动态地图、原服运行时规则与完整联机步骤见 [计划](../../goals/README.md)。

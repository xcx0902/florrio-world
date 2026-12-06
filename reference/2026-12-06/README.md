# florr.io 客户端快照 · 2026-12-06

本快照于 **2026-12-06 13:03:30（Asia/Shanghai）**观测官方首页取得，
对应 UTC 为 2026-12-06T05:03:30.890Z。该时间是观测时间，官方发布日期未知；
HTTP Last-Modified 仅作为来源证据保留。

- build：`8446a53529c8f53465a40f7f69c48cf565c97db0`
- 原始 JS：132767 bytes，SHA-256 `7a5545a5a0f5cbe56f62d7a4b74a1077a3d5ed2a5c5fc8de3b6cb69984af5018`
- 原始 WASM：9922009 bytes，SHA-256 `939a7deaf140663c709800868710cceb4e168a6f8e602c131cbc440097a3fead`
- 比较基准：应用迁移前选用的 `reference/2026-12-04`，build `367f7f58cf1d58cdab9c5375804f83d84adb471f`。

完整差异与源码适配清单见 [analysis/compatibility-report.md](analysis/compatibility-report.md)。
应用已全面切换到本版。协议版本定义见仓库 `protocol/`，最终验证索引见
`reports/client-update-2026-12-06.json`。原始 JS/Wasm 与派生网络适配器分别保留。

## 目录

结构沿用当前快照：

| 路径 | 内容 |
| --- | --- |
| 根目录 | 官方 HTML、JS、WASM、字体、图标及原始 PWA `manifest.json` |
| `analysis/` | Wasm 布局、资源索引、英文候选名称、JS 桥接定位及兼容性报告 |
| `embedded/` | 从本版原始 Wasm 重建并验证的 266 个内置资源 |
| `exports/` | 执行原始工具导出获得的花瓣、怪物、天赋数据和来源记录 |
| `evidence/client-update/` | 响应元数据、REA/WAT、协议和实体审计、原 Wasm 探针及复现脚本 |
| `client-manifest.json` | 本快照独立的文件清单及来源；不替换应用的 `reference/client-manifest.json` |
| `evidence/archive-inventory.json` | 所有归档文件的字节数与 SHA-256；gzip 同时记录解压后身份 |

`manifest.json` 是官方原始 PWA 文件，与归档用的 `client-manifest.json` 含义不同。
`ubuntu-LICENCE.txt` 沿用 2026-12-04 快照；新下载字体与旧字体逐字节相同，
继承来源在归档 manifest 中注明。

## 主要结论

外层 codec 参数、可靠消息的 256 字节密钥、命令编号、实体字段和内存布局均变化，
不能直接替换客户端文件。JS 新增音频、硬件、语言及 WebGL 指纹采集；
指纹请求的外层 wire schema 保持不变。原生 Passkey 弹层增加警告文案。

266 个内置资源无增删，其中 257 个不变、9 个本地化文件变化。
所有 29 张 TMJ、2 个 TSJ、135 个 SVG 和 `m28n.json` 不变。
原 Wasm 工具导出的 118 条花瓣、73 条怪物、96 条天赋数据与旧版逐字节相同；
Assembler 仍只返回占位字符串。以上内容证据不代表已证明官方服务端全部玩法不变。

## 来源及证据边界

`index.remote.html` 是隔离浏览器取得的官方首页响应原文，包含 versionHash/baseHref。
其余官方静态文件通过该 build 的公开静态地址下载，响应状态、时间和 hash 记录在
[static-responses.json](evidence/client-update/static-responses.json)；
首页元数据见 [homepage-response.json](evidence/client-update/homepage-response.json)。
未登录官方账号或进行官方联机游戏。

REA 6.10.1 配合 WABT 1.0.42 校验通过。完整成功证据为
`rea-new-complete.json.gz`（`ev_950471efe516a24ba4b679d292c754e297be0e492f585cda14f7f6fa045c96d6`）。
`rea-sandbox-failure.json` 是保留的早期失败诊断，不是成功验收。

`function-candidates.json`、`entity-field-candidates.json` 及 `field-*-candidate-*.diff`
是初步候选，含已知的歧义匹配。最终采用
[sparse-field-audit.json](evidence/client-update/sparse-field-audit.json)、
[full-audit.json](evidence/client-update/full-audit.json) 和
[protocol-summary.json](evidence/client-update/protocol-summary.json)；
不可把候选表整体写入服务端。WAT 行号均为指定函数内的一基行号。

## 离线校验与复现

在仓库根目录运行：

~~~sh
python3 reference/2026-12-06/evidence/client-update/archive.py
python3 reference/2026-12-06/evidence/client-update/full-audit.py
python3 reference/2026-12-06/evidence/client-update/sparse-field-audit.py
python3 reference/2026-12-06/evidence/client-update/protocol-audit.py
node reference/2026-12-06/evidence/client-update/protocol-codec-probe.mjs
node reference/2026-12-06/evidence/client-update/export-catalog.mjs
python3 reference/2026-12-06/evidence/client-update/content-diff.py
node reference/2026-12-06/evidence/client-update/compare-glue.mjs
~~~

`archive.py` 默认只验证；维护此快照的分析材料后，可显式用 `--write` 重建本快照
manifest/inventory。大文件使用无损 gzip；不归档 Python 字节码缓存。
这些检查不替代切换应用后的浏览器、服务端及录制回放验收。

codec 对照基准已从 `docs/protocol/fixtures/codec-original.json` 冻结复制到
`evidence/client-update/protocol-old-codec-fixture.json`（旧 build 与文件 hash 在探针中断言），
后续迁移不会改变这次比较基准。`compare-glue.mjs` 检查新适配器只接受本版、拒绝前一版，并验证两处精确网络替换。
初始调查时的 JS 兼容性报告保留在 `js-compatibility-initial.json`；它不代表当前验收状态。

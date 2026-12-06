# florr.io 客户端快照 · 4b854d78

于 **2026-12-06 20:38:26（Asia/Shanghai）**观测官方首页，UTC 为
`2026-12-06T12:38:26.235Z`。完整 build 为
`4b854d78ea869acd61008ade02181ecdd4f72866`。该时间是采集时间，官方发布日期未知；
HTTP Last-Modified 仅保留为响应元数据。

本版比较基准为上一应用版本 [8446a535](../8446a535/README.md)。当前应用已由
`reference/client-manifest.json` 和 `data/client.json` 选择本 build。
归档时的差异调查见 [analysis/compatibility-report.md](analysis/compatibility-report.md)，
实际适配与运行验证见[迁移验收](../../reports/client-migration-4b854d78.md)。

| 原始文件 | 字节数 | SHA-256 |
| --- | ---: | --- |
| client.js | 132766 | `065303d3261732b675886e5c435c662cc2ac10171f18a7e6c2edc358628fe6de` |
| client.wasm | 9888250 | `7d6966e957e9aab1ad1a084cac416002f1ec402a361933017fad4f2c6615203d` |

结构沿用已有快照：根目录保存官方 HTML、JS、Wasm、字体、图标、PWA manifest 与字体许可证；
`analysis/` 保存提取索引和差异报告；`embedded/` 保存原 Wasm 中提取的 266 个资源；
`exports/` 保存实际运行原工具函数获得的花瓣、怪物、天赋和 Assembler 数据；
`evidence/client-update/` 保存响应元数据、复现脚本、REA/WAT 与协议证据。
`client-manifest.json` 是本快照的归档清单，`evidence/archive-inventory.json` 覆盖全目录并记录 gzip 的解压后身份。

266 个内置资源、7 个辅助下载原件，以及四份工具导出均与基准版逐字节相同。
工具导出分别包含 118 条花瓣、73 条怪物、96 条天赋；Assembler 仍是占位字符串。
这些结果不证明全部执行逻辑或官方服务端规则相同。协议参数、命令、实体字段和运行时布局
必须按新原件核对，不能用内容数据相同推定协议兼容。

官方首页先由隔离浏览器取得成功的 200 响应，原始响应正文保存为 `index.remote.html`；
普通 HTTP 请求及最初无界面浏览器遇到 403。成功页面中的 `versionHash`、`baseHref` 与实际脚本 URL
共同指向本 build。静态文件由对应官方 build 地址下载，下载字节与响应元数据逐项关联。
未使用官方账号或进入官方联机游戏。所有原件均未修改；没有新增游戏画面或覆盖界面。

REA 6.10.1 配合 WABT 1.0.42 的成功证据为 `rea-new-complete.json.gz`，Evidence ID：
`ev_d585dd003a91bf8a712bea0e021c04e82432a166d4482ecbb44757da49aec664`。
同目录 `rea-configuration-failure.json`、`rea-input-failure.json` 保留早期失败诊断，不是成功验证。
WAT 是二进制解码表示，不是作者源代码，也不是运行时观测。

在仓库根目录可复现：

```sh
python3 reference/4b854d78/evidence/client-update/inspect-new.py --snapshot reference/4b854d78
node reference/4b854d78/evidence/client-update/export-catalog.mjs
python3 reference/4b854d78/evidence/client-update/compare-artifacts.py
python3 reference/4b854d78/evidence/client-update/archive.py
```

`archive.py` 默认只验证；显式 `--write` 才刷新独立清单和 inventory，始终不更改应用选择。
协议和 JS 比对脚本的复现方式见各自报告。旧日期目录到 build 前缀的映射见
[../build-directory-map.json](../build-directory-map.json)。观测日期作为元数据保留，同一天可以归档多个 build。

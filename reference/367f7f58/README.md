# florr.io 客户端快照 · 2026-12-04

观测日期为 2026 年 12 月 4 日（Asia/Shanghai），不代表官方发布日期。

- build：`367f7f58cf1d58cdab9c5375804f83d84adb471f`
- 原始 JS：129015 bytes，SHA-256 `06712fc2a2932173f2da075dd9d3e1a7a4c6ee3ced158b39973a08672d8886bf`
- 原始 WASM：9835691 bytes，SHA-256 `0eac9565f03db5cb53bd4efb5eeef9625d5ce96ea39e13d19e122f1ab4d31d10`

结构沿用上次快照：根目录保存官方静态原件；`analysis/` 是静态提取索引；`embedded/` 保存 266 个 WASM 内置资源；`exports/` 保存实际执行原版工具导出所得的图鉴和天赋数据；`evidence/` 保存分析证据。

原调查目录 `data/local/client-update-2026-12-04/new/` 内容移入快照根目录。其余调查文件保留相对目录结构，整体移入 `evidence/client-update/`；大于 1 MiB 的 WAT/JSON 采用无损 gzip。`evidence/archive-inventory.json` 记录每个文件原始路径、归档路径、解压后长度和 SHA-256。Python 字节码缓存未归档。

`evidence/client-update/` 包含成功证据、比较用旧版提取物和失败/候选分析。`rea-new-complete.json.gz` 是成功完整 REA 结果（ev_9202cbadd9bab99ac8509cdd79842c5b403e615a2a47906b5efcecc3abd613c3）；`rea-new.json`、`rea-new-authorized.json` 是失败尝试。函数近似匹配和候选 diff 不能单独作为字段语义证据；八个同构字段的最终纠正见 `semantic-field-corrections.json`，其优先于最初 `agent-wire-world-used-tags.json` 的相应候选。最终协议映射见仓库 `server/wire/protocol.hpp` 和 `reports/client-update-2026-12-04.json`。

浏览器报告、截图、临时协议探针、帧数据和测试日志集中在 `evidence/validation/`，保留 `reports/local/`、`tmp/` 等相对目录；新增归档的原始长度和 SHA-256 记录在 `evidence/validation/archive-inventory.json`。早期失败记录保留，最终验收以 `evidence/client-update/browser-acceptance.json` 及仓库迁移报告为准。

所有相对于旧目录的路径原样保存在归档证据中，以便追溯；复现时使用 inventory 的映射，`.gz` 文件须先解压到临时目录。当前维护工具从本快照读取。旧快照 `reference/b7216fcf` 保持原样。

根页面 build/baseHref/脚本 URL 在浏览器实测；此次未取得可保留的原始 HTML，因此不生成 `index.remote.html`。字体许可证沿用相同原字体的 Ubuntu Font Licence。

本地应用仅对 JS 做两处网络 URL 转接；原 WASM、渲染和原生 UI 不作修改。Passkey 暂不支持，保留原生游客及 Skip 流程，账户的 hasPasskey 为 false。

入场时可能显示的 “Consolation prize” 面板是原生的未完成成就自动追踪；初始化与设置命令映射、解码器默认值及渲染消费证据见 `evidence/client-update/tracked-achievement-audit.md`。

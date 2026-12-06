# 客户端参考快照

客户端版本统一存放在 `reference/<build hex 前8字符>/`。完整 build hash、观测日期、原件来源及 SHA-256 保存在各快照的说明或清单中；观测日期不等同于官方发布日期，同一天也可能出现多个 build。

当前应用选择由 [client-manifest.json](client-manifest.json) 和 `data/client.json` 共同记录。新下载的参考快照仅用于研究，完成协议与运行时适配后再切换应用。

| build 前缀 | 观测日期 | 状态 |
| --- | --- | --- |
| [b7216fcf](b7216fcf/README.md) | 2026-11-30 | 历史快照 |
| [367f7f58](367f7f58/README.md) | 2026-12-04 | 历史快照 |
| [8446a535](8446a535/README.md) | 2026-12-06 | 历史快照 |
| [4b854d78](4b854d78/README.md) | 2026-12-06 | 当前应用使用；见[迁移验收](../reports/client-migration-4b854d78.md) |

原日期目录到 build 目录的对应关系见 [build-directory-map.json](build-directory-map.json)。维护中的源码、文档、清单和复现脚本已同步路径；原始响应、录制、REA 证据及 gzip 文件保留原始字节，其中的历史路径通过该映射解析。该映射也记录已维护归档文件迁移前后的身份，快照清单按实际保存的字节重新计算。

`embedded/` 为从指定原 Wasm 中验证提取的资源，`exports/` 为执行原客户端工具函数得到的数据，`analysis/` 和 `evidence/` 保存分析及其边界。原客户端的 JS、Wasm、HTML、字体、图标和嵌入资源不因目录重命名而改变。

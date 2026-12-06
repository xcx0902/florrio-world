# JavaScript 桥与内容导出差异

比较应用当前 build `8446a53529c8f53465a40f7f69c48cf565c97db0` 与线上新 build
`4b854d78ea869acd61008ade02181ecdd4f72866`。本报告核对官方原件、静态 JS AST、
原 Wasm constructors 与四个工具导出；没有执行官方登录或联机玩法。

## 原件和内容

| 项目 | 当前应用 | 新版 |
| --- | --- | --- |
| JS bytes | 132767 | 132766 |
| JS SHA-256 | `7a5545a5a0f5cbe56f62d7a4b74a1077a3d5ed2a5c5fc8de3b6cb69984af5018` | `065303d3261732b675886e5c435c662cc2ac10171f18a7e6c2edc358628fe6de` |
| Wasm bytes | 9922009 | 9888250 |
| Wasm SHA-256 | `939a7deaf140663c709800868710cceb4e168a6f8e602c131cbc440097a3fead` | `7d6966e957e9aab1ad1a084cac416002f1ec402a361933017fad4f2c6615203d` |

266 个内置文件全部逐字节相同，无增加或删除。内容包括 29 个 TMJ、2 个 TSJ、135 个 SVG、
99 个语言文本和 `m28n.json`。两版各自的每个资源都从记录的 Wasm 文件片段重建，并核对长度、
SHA-256 和实际 `embedded/` 文件；验证脚本为 `evidence/client-update/content-diff.py`。
字体、五个 PNG 图标及 PWA manifest 均未改变；具体原件逐项表见
`evidence/client-update/content-diff.json` 的 `rootAssets`（以逐项表为准）。

原版 Wasm 的四个工具导出各调用两次并断言输出一致，结果与旧版全部逐字节相同：
118 条 petals、73 条 mobs、96 条 talents；Assembler 继续返回 `"nah dawg"` 占位字符串。
运行由独立 Node 进程提供空持久化环境、英文 locale、固定时钟和确定性熵；不调用 `_main`，
不执行网络操作。未列入白名单的 import 立即抛错。原始 Wasm 没有修改。
完整绑定、原 JS import 片段、实际调用序列和输出哈希见
`exports/provenance.json`、`evidence/client-update/export-imports.json`。

这些结果支持保留现有地图和导出目录内容；它们不证明全部玩法、官方服务端规则或启用状态未变，
也不把本地化名称顺序当成 wire ID。

## 网络和命名导出

| 接口 | 当前应用 | 新版 |
| --- | --- | --- |
| WebSocket construct | 4591276 | 4585302 |
| WebSocket close | 4592029 | 4586055 |
| WebSocket ready/send/poll | 4592255 / 4592299 / 4592436 | 4586281 / 4586325 / 4586462 |
| XHR URL 替换模式 | `var n=x(h),q=a+112,t=x(q);` | 相同，各恰好一次 |
| memory / constructors / table | `Nf / Of / yg` | 相同 |
| malloc / free | `Qf / Pf` | `Pf / Qf` |
| mobs / petals / talents / assembler | `Tf / Uf / Vf / Xf` | `Yf / Zf / _f / ag` |
| fingerprint audio done | `fg` | `xg` |

JS glue 中共有 49 个直接 `= k.asm.<export>` 绑定，36 个绑定目标改变，没有新增或删除绑定名。
完整旧/新表和源文件行号、UTF-8 偏移保存在 `js-compatibility.json`。只复制旧混淆 export 名会调用
错误函数，尤其 malloc/free 交换会影响任何运行时探针。原 JS 与原 Wasm 必须配套。

`tools/client/adapt.mjs` 已通过实际调用确认拒绝新 JS。将来切换前，需要更新精确的
build、bytes、SHA、原件路径及 Wasm hash；把 WebSocket ID 改为上表值，保留原始 hostname
比较、事件队列和 allocator 流程。XHR 模式目前可复用，仍应断言唯一匹配。
这次调查没有把应用切换到新 build。

## 指纹与静态比较边界

Acorn 解析得到两版均为 140 个 `Jc` 内联桥。移除源码位置和字面量写法、在每个桥内一致重命名
非浏览器标识符，同时保留全部节点结构、运算符、字面值及静态 property 名后，两版桥形状的
多重集合完全相同：122 项有唯一候选，18 项存在多个同形候选。桥地址和生成顺序改变。

| 指纹桥 | 当前应用 | 新版 | 结果 |
| --- | --- | --- | --- |
| OfflineAudioContext | 4600353 | 4588170 | 唯一同形候选；三秒超时和返回常量均保留 |
| hardwareConcurrency/deviceMemory | 4602076 | 4589893 | 唯一同形候选 |
| Intl locale/format | 4602177 | 4589994 | 唯一同形候选 |
| WebGL renderer/extensions/capabilities/render hash | 4602551 | 4590368 | 唯一同形候选 |

这些类别在当前应用基线已经存在，本次未发现新增类别的静态证据。所选桥的完整原始函数体、
hash、匹配方法和位置保存在 `evidence/client-update/js-compatibility.json`。

标识符重命名会隐藏外部回调身份，形状一致不能证明整个 JS 行为一致，也不能证明 Wasm import
调用点或函数签名一致；18 个重复形状尤其不能直接作为唯一映射。Wasm 接口和协议应以独立报告
为准。这里不把 AST 候选当作字段语义、协议正确性、反作弊用途或官方服务端行为证据。

## 复现

```sh
node reference/4b854d78/evidence/client-update/export-catalog.mjs
python3 reference/4b854d78/evidence/client-update/content-diff.py
node reference/4b854d78/evidence/client-update/compare-glue.mjs
```

最后一个脚本使用本环境已安装的 Acorn，版本记录在输出 JSON；不下载依赖。
导出和静态脚本仅重建本快照的派生证据；不会改写官方 JS/Wasm 或应用当前选用版本。

# 公网源码 SHA256 与最后提交的比对

检查时间：2026-12-11 20:14:57，Asia/Shanghai。

基准提交：`75bf4fecb867503d1182170fc905532993e11f6d`，提交时间为 2026-12-11 16:18:16 +08:00。

公网 `/world/health` 返回：

- revision：`75bf4fecb867`
- revisionDirty：`true`
- buildTime：`2026-12-11T10:57:45Z`，即北京时间 18:57:45

## 结果

| 项目 | 数量 |
| --- | ---: |
| 公网列出的源码及构建文件 | 101 |
| 与基准提交完全一致 | 94 |
| 与基准提交不一致 | 7 |
| 公网列出但基准提交不存在 | 0 |
| 按构建规则应列出但公网未列出 | 0 |

下表仅展示不一致项，哈希缩写为前 16 位。全部 101 项的完整 SHA256、判定及当前工作区哈希保存在同目录的 `public-health-source-comparison-2026-12-11.json`。

| 文件 | 公网 SHA256 前16位 | 提交 SHA256 前16位 |
| --- | --- | --- |
| `server/sim/entity_store.cpp` | `f09f1775c08dff09` | `f2859b47cb36289b` |
| `server/world/combat.cpp` | `ffd363dabb047f62` | `0046713a9245302c` |
| `server/world/combat_math.hpp` | `54bc357a53ef970f` | `dd16c5881737cce6` |
| `server/world/mob_ai.cpp` | `c1599e6473ac1cec` | `dadf9bd3ae640e05` |
| `server/world/petal_abilities.cpp` | `12388e817ffbfc26` | `d362b8c084bc2365` |
| `server/world/world_instance.cpp` | `25550bb8a281625a` | `3bb4af942abbd7b9` |
| `server/world/world_instance.hpp` | `ac9bf743c98781be` | `15f222b58eb2b997` |

上述七项也均不能通过 LF/CRLF 转换、补上或去掉文件最后一个换行与公网哈希匹配。哈希不同证明字节不同，尚不能仅凭哈希确定具体变更行或语义差异。

## 方法与范围

逐项读取公网 `sourceSha256`，从固定提交的 Git tree 获取对应 blob，再用 SHA256 计算原始字节。没有使用当前工作区未提交的修复作为基准。

同时依据 `cmake/BuildIdentity.cmake` 的规则，核对提交中的 `server/*.{cpp,hpp,h,inc,inl}`、`cmake/*.{cmake,in,json}` 及 `CMakeLists.txt`；应有文件总数也是 101，清单完整。

`sourceSha256` 是构建时嵌入的文件摘要，不是接口请求时重新读取部署目录。此比对针对接口报告的构建源码身份；没有将地图、catalog、behaviors 等运行数据包认定为已完成逐文件比对。

## 与怪物消失排查的关系

七个差异文件覆盖实体删除底层、碰撞伤害计算、怪物 AI、花瓣效果及世界实例生命周期。因此，本地源码审计不能直接证明公网对应实现也有完全相同的保护条件。

此前修复的 `server/world/spatial_constraints.cpp`：

- 公网和最后提交都为 `507776d29fed1ee0e36aad8b3ea382d4625c1ba33fffb862998b5d46afa4d96a`。
- 当前本地修复后为 `23a7db11b63ff9af6089b15e7230b212c4363743beea9383c9db196cb17c8a3b`。

这表明该修复尚未包含在当前公网接口所报告的构建中。要定位公网七份差异源码的具体行为，仍需要对应构建时的源码或 patch；本次没有获取这些文件的内容。

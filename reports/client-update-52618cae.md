# 客户端迁移：8dc46ade → 52618cae

迁移与回归已通过。当前选择完整build为 `52618caec8c835bda88ce34c17aa6214ef3f7f84`，之前为 `8dc46ade67d906996cddb2913fa0dda2966e98be`。本报告仅记录这次工作区实测；未提交或部署。[机器可读报告](client-update-52618cae.json) 包含摘要、文件哈希与证据索引。

原件于2026-12-07 17:54:39.642（Asia/Shanghai）取回。首页探测为HTTP403/Cloudflare challenge，因此未确认它是否为线上最新版本，官方发布时间未知。[原响应记录](../reference/52618cae/evidence/client-update/homepage-response.json)

## 原件与内容

| 原件 | 8dc46ade bytes | 52618cae bytes | 新版SHA-256 |
| --- | ---: | ---: | --- |
| Wasm | 9,796,142 | 10,085,026 | `049ab99c570f9209b7b4ebfdd3f772c05751bebf1ab0fb78618e40c376262f42` |
| JS | 133,697 | 133,694 | `bb8c221a1c41953eb40351d2a4ee8b8eaffdba5e81a8b8c5528d0b80a40852ef` |

289项输入、根清单与当前build一致。REA静态检查为valid，362imports、7572内部函数、49exports；解压WAT的SHA为 `0361364933d2619569c106bb68c18b1e54d78359f4edbe75440b8b362d1535f5`，evidence ID为 `ev_aed4149e93546e02b726159be70036f5d5b7382aa3af8838f47226d8a71048d2`。[REA摘要](../reference/52618cae/evidence/client-update/rea-wasm-summary.json)

266嵌入文件中259个逐字节相同，7种语言的ui.txt各新增11个Disconnected界面键。29张地图和41条转场保持相同。原工具导出的118种花瓣、73种mob、96项天赋和Assembler占位结果也逐字节相同；应用catalog仍含83个非debug mob ID。[内容比较](../reference/52618cae/evidence/content-update/content-comparison.json)

## 协议与原生布局

新规格为 [52618cae.json](../protocol/builds/52618cae.json)，统一生成C++绑定并供JS和Python录制工具读取。历史build继续保留，共7份。28个命名客户端命令中27个ID变化（nickname仍为2），15个服务端命令全部变化；47个字段中45个ID变化，21组件中19个变化。

| codec参数 | 8dc46ade | 52618cae |
| --- | ---: | ---: |
| `multiplier` | 78844 | 103225 |
| `increment` | 469 | 910 |
| `modulus` | 2147483584 | 2147483521 |
| `client_tx_initial` | 1478854210 | 3714022529 |
| `client_rx_initial` | 1156403521 | 3391571840 |
| `client_permutation_seed` | 511502143 | 2746670462 |
| `server_permutation_seed` | 833952832 | 3069121151 |
| `client_rounds_modulus` | 3 | 6 |
| `server_rounds_modulus` | 2 | 2 |
| `body_key_bytes` | 5 | 4 |

每个非保留帧推进5次状态；可靠流key SHA为 `25bceedb9fb79ca0fe68c1a3fdd8a8dedbf5da39d3145a1237cb3dfa0aad4f10`。原codec的500次执行与独立模型核对通过。[规范夹具](../docs/protocol/fixtures/codec-original.json)

原dispatcher库存为37个显式分支：15个已注册、14个仅边界已知、8个不透明；另有一个边界已知default。服务端只生成已注册命令。原件执行覆盖15个单项、15条与288条连续流、7组default/转场、30个补充分支、5个真实u32写入和1476字节profile。[命令执行证据](../reference/52618cae/evidence/commands/protocol-runtime-samples.json)

`warp_start=10`、`warp_end=6`，旧78现在为notice；default改为varuint、descriptor和packed bool，不能套用旧默认分支。profile仍为v12；hasPasskey是第四个packed bool（mask8）。新版断线消费者会写入原生Disconnected界面状态；错误build与物理重连分别由浏览器验证。[协议摘要](../reference/52618cae/evidence/protocol/protocol-summary.json)

| 字段语义 | 52618cae |
| --- | --- |
| health / shield / health_flags | 1 / 2 / 3 |
| name / name_metadata | 58 / 59 |
| Unix秒 / 推进毫秒 | 92 / 94 |
| mob_state / web_flags | 38(component10) / 60(component16) |
| X / Y / parent | 29(raw+12) / 30(raw+16) / resolved+20 |
| attached_source / petal_owner | 100(entity+136) / 101(entity+148)，两者独立 |

最小full组件为 `[4,7]`、raw mask72，wire顺序为 `flags:u8, radius:f32, X:f32, Y:f32, parent:typed-u32, angle:u16`。header XOR203，full1、arriving128、skip64、bitmask16、extended2。快照删除前缀1字节、实体前缀1字节、block外trailer2字节，空block7字节。

9组原Wasm世界探针通过，包含47个独立字段目的地、full/parent、非零删除与padding、raw mask/skip、轴向、HUD名称、双时钟、web与mob分离、attachment世界坐标。歧义字段另接原消费者证明；这不等于47种渲染效果均单独视觉验收。[世界执行证据](../reference/52618cae/evidence/entity/world-runtime-samples.json)

只读布局同步了entity stride408、组件指针、health12/13/14、cameraX56/Y136、renderer owner+24936、lightning stride440、Unix536/monotonic560等；代码/data段哈希未变。[布局审计](../reference/52618cae/evidence/runtime/runtime-audit.json)

## 应用行为与验证

原Wasm按原字节提供，JS仅有XHR/WS两处URL桥接，未增加原client画面。[适配审计](../docs/client-adaptations.json)

新版会在登录按钮仍可见时预建地图连接。浏览器验收已改为实际点击原生Play as guest，再等待Ready。曾尝试的label缓存观察器修改已撤销，最终仍使用原始绘制观察与原生UI判据。

Passkey原构造器把首个challenge标为已请求，首次注册前需要服务器主动发送96。服务端已在新title会话使用现有一次性Challenge下发首个挑战，保留过期、签名、计数器与失败校验；不对resume池重复重置。点击Play as guest会清除预连接profile有效标志`5662544`，因此服务端收到有序初始化27后补回当前profile72，恢复已绑定账户的刷新登录。[原件流程审计](../reference/52618cae/evidence/protocol/passkey-flow-audit.json)

| 验证 | 本次结果 | 证据 |
| --- | --- | --- |
| Release与dev构建 | 通过 | [build](local/client-update-52618cae/validation/build-complete.log) |
| C++ / JS / 录制解析 | 25/25 / 44/44 / 98/98 | [validation](local/client-update-52618cae/validation/summary.json) |
| 地图 / fetch / recorder | 11/11 / 9/9 / 5/5 | [validation](local/client-update-52618cae/validation/summary.json) |
| 原件codec / world | 500观察 / 9组通过 | [codec](../docs/protocol/fixtures/codec-original.json)、[world](../reference/52618cae/evidence/entity/world-runtime-samples.json) |
| 原client浏览器 | 43/43 项覆盖（全套 42/43＋G3定向复验1/1） | [覆盖索引](local/client-update-52618cae/validation/browser-final-coverage.json) |
| 昵称 / 表情 / 穿戴 | 4账户 / 10状态 / 7样本通过 | [name](local/client-update-52618cae/name-final/report.json)、[faces](local/client-update-52618cae/faces/report.json)、[wearables](local/client-update-52618cae/wearables/report.json) |
| 装备合成 / 天赋重置 | 通过 | [economy](local/client-update-52618cae/economy/report.json)、[talents](local/client-update-52618cae/talents-final/report.json) |
| Passkey | 通过12项流程检查 | [passkey](local/client-update-52618cae/passkey-complete/report.json) |
| 等级属性 / XP | 56组 / 200阈值 / 398边界 | [level](../reference/52618cae/evidence/runtime/player-level-stats.json) |

浏览器范围包括8张主地图、Ready入场、通知、聊天、持久化、战斗投影、gallery、救援、检查点、地图切换、物理重连与错误build拒绝。初次全套为41/43；第二轮42/43，两项重连已通过，W2-05入场像素判据未满足。该用例随后按相同判据单独通过，并在最后全套中通过。

最后全套为42/43，唯一失败为W2-G3：停止输入期间自然投射物在tick232/291命中，血量从200降至190、180，击退干扰了静止测量。修正后的纯输入用例使用现有empty夹具，保留2单位静止界限并增加零移动输入要求；定向复验1/1通过，600毫秒位置变化为0。最终覆盖因此为43项通过，**不是单次全套43/43**。其余42项代码与生产代码保持原验收时身份，[来源比较](local/client-update-52618cae/validation/movement-recheck-source.json)保留前后源文件哈希。自然战斗由八张主地图与战斗专项覆盖。

初始Passkey未发挑战、注册后刷新等待以及其他探针/测试构造失败都保留原文件，原因和后续证据见JSON报告。

## 复现与边界

以下使用当前用例名复跑；上面的迁移结果和归档保留原来的用例名。

```sh
npm run protocol:check
npm run verify:reference
npm run catalog:check
npm run behaviors:check
npm run build:dev
ctest --test-dir build/world/native --output-on-failure
npm run test:unit
npm run test:recording
npm run test:maps
node tools/client/browser-test.mjs --case '*' --output reports/local/browser-current/all
node tools/client/browser-test.mjs --case player-life --output reports/local/browser-current/player-life
WORLD_PASSKEY_OUTPUT=reports/local/browser-current/passkey node tools/client/passkey-test.mjs
```

8个不透明命令仍不发送，只支持审计过的full mask72。内容相同与兼容测试不证明官方服务端任意算法相同。原件导出探针只在内存新增export，实际应用不使用这些导出。`reference/*/evidence/`和`reports/local/`沿用既有忽略规则；未强制暂存，未修改无关mob-collision工作。

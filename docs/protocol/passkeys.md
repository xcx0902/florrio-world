# Passkey 注册与登录

适用原客户端 build：`52618caec8c835bda88ce34c17aa6214ef3f7f84`。
实现使用原版登录页及账户页，不增加画面。归档的客户端 JS/Wasm 不变。
本地适配层通过原运行时 `Module.preMainLoop` 回调，在每帧开始前将原生 `passkeySkipped`
标志（本版地址 `4663825`）置 1，屏蔽高等级访客的绑定提示及十秒 Skip 倒计时；
刷新及账户状态重置后仍生效。`hasPasskey` 继续反映真实凭据，手动绑定及登录流程保持可用。
本版边界见[原件分发器证据](../../reference/52618cae/evidence/commands/server-dispatcher-inventory.json)；[历史原件证据](passkey-evidence.md)保留当时的函数号和命令号。

## 使用

构建需要 OpenSSL 3.0+ 的 Crypto 开发库，另需 README 中列出的现有依赖。
运行 `npm run build && npm start`，打开 `http://localhost:8490/`。
已有访客点击左上角账户图标，再通过原生 **Add a Passkey** 将凭据绑定到当前存档，等级 1 即可使用。
其他浏览器或设备通过
原生 **Sign in with Passkey** 恢复该凭据对应的账户，昵称、库存、配装、天赋和地图进度继续使用同一存档。
浏览器与认证器必须支持可发现凭据（resident key）。设备间是否同步凭据由系统的密码管理器决定。

本地开发使用 `localhost` 的 HTTP 安全上下文。其他主机使用 HTTPS，宿主的 `--origin`
必须与浏览器 origin 完全一致，包括非默认端口，不能包含路径或尾随斜杠。
Node 启动器已自动将本地 origin 传给 C++ 宿主；直接启动宿主未配置 origin 时禁用 Passkey。
HTTP IP 页面可正常使用游客流程；Passkey 仍使用 `localhost` 或 HTTPS 域名，其签名来源不会被启动主机名适配改写。
RP ID 按原桥从主机名选择，通常为当前 hostname；原件对 `florr.io` 及其子域使用 `florr.io`。
端口不属于 RP ID，但属于每次响应校验的 origin。更换 RP 主机名会使已有凭据不可用。

## 线协议与会话

登录继续使用标准 transport 48 hello。首次身份初始化在标题页下发 profile、初始化及设置时，
同时通过命令 96 预发 32 字节挑战，供原客户端缓存；点击 Add a Passkey 或 Sign in with Passkey 时直接使用。
本版原件构造认证状态时把 `requested` 置 1，挑战长度为 0，因此不能等待点击后才发送挑战。
旧版 Add 处理直接发送挑战请求，本版改为共用的缓存读取流程；见[启动与字段审计](../../reference/52618cae/evidence/protocol/passkey-flow-audit.json)。

| 方向 | 命令 | 负载与行为 |
| --- | --- | --- |
| C→S | 46 | 无负载；后续需要挑战时为逻辑会话生成新的 32 字节随机挑战 |
| S→C | 96 | `varuint(length), challenge bytes`；清除 pending 标记并缓存，认证已激活时进入原生 create/get 桥 |
| C→S | 1 | 长度包裹的 raw ID、ZigZag 算法、SPKI DER、clientDataJSON |
| C→S | 57 | 长度包裹的 clientDataJSON、authenticatorData、signature、userHandle、raw ID |
| S→C | 72 | profile v12；第四个 packed bool（mask 8）为真实 hasPasskey |
| S→C | 91 | 验证成功后保存对应账户的访问凭据到原生 `cp6_player_id` |
| S→C | 82 | 失败时重置原生认证状态，回到登录页，可重新尝试 |
| C→S | 27 | 原生 Play as guest 的无负载身份提交；服务器回复当前 profile 72，恢复原件登录状态 |
| C→S | 90 | 原生初始化回传的长度 blob；仅确认边界，随后挑战仍可处理 |

命令 3 是原件的 unknown credential 信号，负载为 credential ID；它不重置认证状态，本实现不发送。
失败另走原生 notice 提供通用提示，不泄露账户或具体校验失败原因。
浏览器取消系统对话框时由原客户端自身恢复，不提交 1/57。

挑战在同一逻辑会话的物理 socket 池中共享，有效期两分钟。每次回传先消费挑战，成功与失败都不能重放；
新挑战替换旧挑战。注册和登录仅允许在标题页进行。
物理 socket 的 resume 不重建或替换同一逻辑会话的挑战。
本版会在用户点击 Play as guest 前建立 world 连接并接收初始账户信息。
点击时原件可能清除账户已载入标记，再发送命令 27；必须回复当前 profile 72，
仅确认可靠序号或重发设置初始化 90 会使原界面停在 Logging in。
成功登录保留当前文档的可靠序号和 socket 池，切换账户数据、重建标题页投影，并恢复目标账户的设置。
同一账户继续采用已有的最新文档控制策略。

profile 第一条字符串是公开账户 handle：
`SHA256("passkey-user/1:" + account bearer)` 的 64 字节十六进制文本。
它用作原桥 `user.id`，不再包含访问凭据。访问凭据只通过独立命令 91 传递。
所有可发现凭据登录都必须提供与保存值一致的 userHandle。
第二条 profile 字符串是原生 support PIN，本地未实现支持后台，保持为空；第三条才是永久昵称。

## 校验与存储

`server/auth/passkey.*` 使用 OpenSSL 验证 ES256（P-256）和 RS256（2048–8192 bit RSA）。
检查精确 origin、类型、单次挑战、禁止 cross-origin/top-origin 嵌入，以及完整 SPKI 和公钥参数。
登录还检查 RP ID SHA-256、用户在场 UP、认证器标志和签名
`authenticatorData || SHA256(clientDataJSON)`。
原客户端请求 `userVerification: discouraged`，因此 UV 不作为必须条件。
签名计数必须递增；前后都为零的无计数认证器仍可使用。计数以比较后更新的方式提交。

SQLite 自动迁移到 schema 11，`passkeys` 表保存 credential ID、公钥、公开 handle、算法和计数，
关联现有 profiles，不保存私钥。单账户最多 10 个凭据，credential ID 全局唯一；
重复注册不能替换公钥或把凭据移到其他账户。注册和 profile version 更新在同一事务中完成。

原客户端的注册回传**不含 attestationObject 或创建阶段 authenticatorData**。
因此注册依赖已经持有当前账户访问凭据的会话，只能校验挑战、来源、类型和公钥，
无法证明创建阶段的 RP hash、UP/UV 或硬件来源。登录使用完整签名 assertion 验证持钥证明。
这项兼容性限制记录于原件证据，未通过新增 JS 桥或替换客户端来补造字段。

## 验证

```sh
npm run build
ctest --test-dir build/world/native --output-on-failure
npm run test:unit
npm run test:passkey
node tools/client/passkey-skip-test.mjs
npm run verify:reference
```

`world_passkey` 覆盖 EC/RSA 真签名、错误来源/挑战/类型/签名/RP/UP/handle、
挑战重放与过期、二进制截断/尾随字段、账户切换、失败重试、凭据唯一性及计数持久化。
`test:passkey` 使用安装的 Chrome 和 CDP 虚拟可发现认证器，通过原画布按钮验证注册、
进度保持、Ready、空浏览器登录、刷新、未知凭据拒绝、失败后重试和宿主重启。
`passkey-skip-test.mjs` 验证高等级未绑定账号刷新后直接进入 Ready，不显示绑定提示或倒计时，
且账户页仍提供 Add a Passkey。
截图与结果在 `reports/local/passkey/`；虚拟私钥只存在测试进程内存中，不写入报告。

当前 build 的静态边界见 `reference/52618cae/evidence/commands/`；本版浏览器验收见 `reports/client-update-52618cae.json`。

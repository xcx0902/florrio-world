# Passkey 注册与登录

适用原客户端 build：`4b854d78ea869acd61008ade02181ecdd4f72866`。
实现使用原版登录页、账户页及高等级访客的 Add a Passkey 提示，不增加画面，不修改客户端 JS/Wasm。
协议依据见[原件证据](passkey-evidence.md)。原件继续显示凭据保管警告及 Skip 倒计时。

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
RP ID 按原桥从主机名选择，通常为当前 hostname；原件对 `florr.io` 及其子域使用 `florr.io`。
端口不属于 RP ID，但属于每次响应校验的 origin。更换 RP 主机名会使已有凭据不可用。

## 线协议与会话

登录继续使用标准 transport 48 hello，先获得当前访客会话，再请求挑战。

| 方向 | 命令 | 负载与行为 |
| --- | --- | --- |
| C→S | 76 | 无负载；为逻辑会话生成 32 字节随机挑战 |
| S→C | 45 | `varuint(length), challenge bytes`；进入原生 create/get 桥 |
| C→S | 47 | 长度包裹的 raw ID、ZigZag 算法、SPKI DER、clientDataJSON |
| C→S | 38 | 长度包裹的 clientDataJSON、authenticatorData、signature、userHandle、raw ID |
| S→C | 39 | profile v12；第四个 packed bool（mask 8）为真实 hasPasskey |
| S→C | 66 | 验证成功后保存对应账户的访问凭据到原生 `cp6_player_id` |
| S→C | 61 | 失败时重置原生认证状态，回到登录页，可重新尝试 |
| C→S | 18 | 原生初始化回传的长度 blob；仅确认边界，随后挑战仍可处理 |

命令 68 是原件的 unknown credential 信号，负载为 credential ID；它不重置认证状态，本实现不发送。
失败另走原生 notice 提供通用提示，不泄露账户或具体校验失败原因。
浏览器取消系统对话框时由原客户端自身恢复，不提交 47/38。

挑战在同一逻辑会话的物理 socket 池中共享，有效期两分钟。每次回传先消费挑战，成功与失败都不能重放；
新挑战替换旧挑战。注册和登录仅允许在标题页进行。
成功登录保留当前文档的可靠序号和 socket 池，切换账户数据、重建标题页投影，并恢复目标账户的设置。
同一账户继续采用已有的最新文档控制策略。

profile 第一条字符串是公开账户 handle：
`SHA256("passkey-user/1:" + account bearer)` 的 64 字节十六进制文本。
它用作原桥 `user.id`，不再包含访问凭据。访问凭据只通过独立命令 66 传递。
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
npm run verify:reference
```

`world_passkey` 覆盖 EC/RSA 真签名、错误来源/挑战/类型/签名/RP/UP/handle、
挑战重放与过期、二进制截断/尾随字段、账户切换、失败重试、凭据唯一性及计数持久化。
`test:passkey` 使用安装的 Chrome 和 CDP 虚拟可发现认证器，通过原画布按钮验证注册、
进度保持、Ready、空浏览器登录、刷新、未知凭据拒绝、失败后重试和宿主重启。
截图与结果在 `reports/local/passkey/`；虚拟私钥只存在测试进程内存中，不写入报告。

当前 build 的静态边界和原函数探针见 `reference/4b854d78/evidence/migration/protocol-summary.json`；新版本的浏览器验收状态以 `reports/client-migration-4b854d78.json` 为准，旧版测试通过记录不自动迁移。

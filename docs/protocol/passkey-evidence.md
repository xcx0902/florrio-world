# 原客户端 Passkey 协议证据

适用 build：`4b854d78ea869acd61008ade02181ecdd4f72866`（2026-12-06观测）。Wasm SHA-256：`7d6966e957e9aab1ad1a084cac416002f1ec402a361933017fad4f2c6615203d`；JS SHA-256：`065303d3261732b675886e5c435c662cc2ac10171f18a7e6c2edc358628fe6de`。原件位于 `reference/4b854d78/`。

最终命令和精确指令见 [迁移协议证据](../../reference/4b854d78/evidence/migration/protocol-summary.json)，其 `passkeyWriters` 记录两个回调写入体的有界比较；原函数读取样本见 `protocol-runtime-samples.json`。JS 桥的新旧 AST 形状及数字 key 对应保存在 [js-compatibility.json](../../reference/4b854d78/evidence/client-update/js-compatibility.json)。`8446a535` 的完整旧地址、函数号和浏览器记录保存在 [迁移前文档](../../reference/4b854d78/evidence/migration/baseline-docs/docs/protocol/passkey-evidence.md)，不能作为本版地址。

## 原生入口与桥

仍使用原版 Sign in with Passkey / Add a Passkey 入口，先走标准 guest hello（transport48、build、`cp6_player_id`、resource build三个C string）。本地不添加UI或认证桥。

| 原始 JS 桥数字 key | 用途 |
| --- | --- |
| 4586900 | RP ID，按 location.hostname 选择 |
| 4573193 | navigator.credentials.create |
| 4574893 | navigator.credentials.get |
| 4576281 | preventSilentAccess |
| 4576457 | signalCurrentUserDetails |
| 4576742 | signalUnknownCredential |

这六个桥在初始比较中均有唯一的相同规范化AST对应。RP ID 对 `florr.io` 及其子域使用 `florr.io`，其他主机使用当前 hostname。create 要求 residentKey required、userVerification discouraged、attestation none，并声明ES256(-7)/RS256(-257)。get 使用 mediation optional、userVerification discouraged，不设置 allowCredentials。桥的有界静态形状比较不等于整个客户端或官方服务器行为相同。

## 挑战与回传

C→S reliable command76 是空负载挑战请求（原写入函数 `f2129`）；S→C command45 为 `varuint(length), challenge bytes`，由 `f1983` 按原生认证状态进入桥。command45 的长度边界已通过原 `f1983` skip-effects读取样本，该样本不触发WebAuthn或UI。

创建回调写入函数为 `f4053`，原 `f4975` 与其893行规范化指令完全一致；只预先替换独立核对的opcode写入25→47，再规范化直接调用目标、重定位地址、local和branch编号，其余小常量和内存offset均保留。

```text
47
varuint(blob length)
blob {
  varuint(credential ID length), credential ID bytes
  varint32-ZigZag(public key algorithm)
  varuint(SPKI DER length), SPKI DER bytes
  clientDataJSON C string
}
```

算法-7/-257编码为13/513。credential ID来自rawId，公钥来自response.getPublicKey()的SPKI DER。载荷没有attestationObject、创建阶段authenticatorData或创建签名；本地注册继续绑定已有账户会话并检查挑战、来源、类型和公钥，登录另验证完整签名assertion。

登录回调写入函数为 `f4050`，与原 `f4972` 的1666行指令在相同限定规范化、opcode93→38后完全一致：

```text
38
varuint(blob length)
blob {
  clientDataJSON C string
  varuint(authenticatorData length), authenticatorData bytes
  varuint(signature length), signature bytes
  userHandle C string
  varuint(credential ID length), credential ID bytes
}
```

authenticatorData、signature、rawId保持二进制；userHandle经原生字符串以C string发送，缺失时为空。因此本地公开handle使用不含NUL的ASCII，并校验所有长度和尾随数据。

## Profile 与恢复

本版 profile39 的内层由 `f1720` 读取，仍为version12。第一条string是稳定公开账户handle，原桥以其UTF-8 bytes作为user.id；访问凭据由独立identity66写入 `cp6_player_id`。第二条为本地保持空的support PIN，第三条为永久昵称。

hasPasskey为进度后四个packed bool的第四位(mask8)，没有额外字节。完整原函数档案探针恰好读取1476字节，并验证实际hasPasskey字节 `5153987`、Exp、库存、进度、天赋和Gallery存储值；这些验证不依赖旧版内存offset。

S→C command68的payload是长度包裹的rawId，用于signalUnknownCredential，本地不发送；通用失败使用无负载command61和notice78。command68/61读取边界均有原函数样本。取消系统对话框由原件回调恢复，不提交47/38。

失败重连可能产生C→S initialize_reply18，其payload仍为varuint长度及初始化blob，必须完整消费才能继续同批中的挑战76。可靠命令18与外层opcode4属于不同编号空间。

## 验证范围

`tools/client/passkey-test.mjs` 使用本版原Wasm、Canvas按钮及Chrome CDP虚拟可发现认证器。实际本版通过情况以 [迁移报告](../../reports/client-migration-4b854d78.json) 和对应本地报告为准；旧版完整浏览器验收保留在baseline，不自动变成本版通过。

有界写入体比较、skip-effects读取和完整账户探针分别证明对应编码、读取边界与所测存储值；它们不单独证明原生注册/登录交互已经通过。

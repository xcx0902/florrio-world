# 原客户端 Passkey 协议证据

适用 build：`8446a53529c8f53465a40f7f69c48cf565c97db0`（2026-12-06观测）。Wasm SHA-256：`939a7deaf140663c709800868710cceb4e168a6f8e602c131cbc440097a3fead`。

依据是冻结的 `reference/2026-12-06/client.js`、`evidence/client-update/new.wat.gz` 及 REA/WABT 1.0.42 完整证据 `rea-new-complete.json.gz`，Evidence ID `ev_950471efe516a24ba4b679d292c754e297be0e492f585cda14f7f6fa045c96d6`。命令定位和原始 WAT 片段见同目录 [protocol-summary.json](../../reference/2026-12-06/evidence/client-update/protocol-summary.json)，运行时地址证明见 `observer-runtime-layout.json`。2026-12-04 的详细旧编号和指令行号保存在 [迁移前文档](../../reference/2026-12-06/evidence/client-update/baseline-docs/docs/protocol/passkey-evidence.md)，不能作为本版地址。

## 原生入口与桥

“Sign in with Passkey” 的 `f3704` 把认证状态字节 `4980120` 设为1；“Add a Passkey” 的 `f2153` 设为2。相邻 `4980121` 是 busy 状态。1/2 分别进入 get/create；仍先使用标准 guest hello（transport48、build、`cp6_player_id`、resource build三个C string），没有独立 Passkey transport。

| 原始 JS 桥数字 key | 用途 |
| --- | --- |
| 4606083 | RP ID，按 location.hostname 选择 |
| 4592869 | navigator.credentials.create |
| 4594569 | navigator.credentials.get |
| 4595957 | preventSilentAccess |
| 4596133 | signalCurrentUserDetails |
| 4596418 | signalUnknownCredential |

RP ID 对 `florr.io` 及其子域返回 `florr.io`，其他主机使用当前 hostname，因此 localhost 无需额外修改。create 要求可发现凭据（residentKey required）、userVerification discouraged、attestation none，并声明ES256(-7)/RS256(-257)。get 使用 mediation optional、userVerification discouraged，不设置 allowCredentials。新版原生 Passkey 提示新增保管凭据的警告，继续使用原有按钮和倒计时。

## 挑战及创建回传

C→S reliable command90 是空负载挑战请求；S→C command18 为 `varuint(length), challenge bytes`，由 `f2357` 按认证状态进入原桥。挑战作为原始 bytes 传入 WebAuthn。

原件创建回调写入函数为 `f4975`，完整 payload：

```text
25
varuint(blob length)
blob {
  varuint(credential ID length), credential ID bytes
  varint32-ZigZag(public key algorithm)
  varuint(SPKI DER length), SPKI DER bytes
  clientDataJSON C string
}
```

算法-7/-257编码为13/513。credential ID 来自 rawId，公钥来自 response.getPublicKey() 的SPKI DER。载荷没有 attestationObject、创建阶段authenticatorData或创建签名，因而不能从该回传证明创建时的RP hash、UP/UV或硬件来源。注册绑定已有账户会话，并检查挑战、来源、类型和公钥；登录另验证完整签名 assertion。

## 登录回传

原件登录回调写入函数为 `f4972`，完整 payload：

```text
93
varuint(blob length)
blob {
  clientDataJSON C string
  varuint(authenticatorData length), authenticatorData bytes
  varuint(signature length), signature bytes
  userHandle C string
  varuint(credential ID length), credential ID bytes
}
```

authenticatorData、signature、rawId 保持二进制；userHandle 复制成native字符串并以C string发送，缺失时为空。因此本地公开handle使用不含NUL的ASCII，严格校验所有长度和无尾随数据。

## Profile 与认证恢复

本版 profile reader 是 `f2594`，仍为version12。第一条string/account handle在 `4980136`，support PIN在 `4980148`，永久昵称在 `4980160`。原桥把第一条string的原始UTF-8 bytes用于 user.id，不做base64解码；该字段应为稳定的公开账户handle，不能填访问凭据。账户访问凭据由独立 identity45 写入 `cp6_player_id`。本地support PIN保持为空。

hasPasskey是进度后四个packed bool的第四位(mask8)，不是额外字节。本版地址为 `4991763`；profile ready为 `4991954`，显示等级为 `4991788`。成功登录的profile48用于核对 assertion userHandle，并通过原桥更新当前用户信息。

S→C command68 的payload是长度包裹的rawId，用于signalUnknownCredential，不会通用重置认证状态，本实现不发送。通用失败使用无负载command50和notice31，回到原生登录页。取消系统对话框由原件回调自行恢复，不提交25/93。

失败重连可能产生 C→S initialize_reply4，其payload仍是varuint长度及初始化blob。该边界必须完整消费，才能继续处理同一批中的挑战90；不能把它与外层opcode4混为一谈。

## 运行时验证

`tools/client/passkey-test.mjs` 使用未修改的本版Wasm与原生Canvas按钮、Chrome CDP虚拟可发现认证器，验证原生注册、进度保留、Ready、空浏览器登录、账户切换、刷新、未知凭据拒绝、失败重试、宿主重启及等级1账户页注册。结果写入 `reports/local/passkey/report.json`，最终身份与报告hash由 [迁移报告](../../reports/client-update-2026-12-06.json) 汇总；虚拟私钥仅存在测试进程内存中。

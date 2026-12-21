# 当前 build 的服务发现与本地网络适配

当前客户端为 2026-12-07 17:54:39（Asia/Shanghai）抓取的 build `52618caec8c835bda88ce34c17aa6214ef3f7f84`，原始资源位于 `reference/52618cae`。JS SHA-256 为 `bb8c221a1c41953eb40351d2a4ee8b8eaffdba5e81a8b8c5528d0b80a40852ef`，WASM 为 `049ab99c570f9209b7b4ebfdd3f772c05751bebf1ab0fb78618e40c376262f42`。抓取时站点首页返回 Cloudflare 403 challenge，未证明该 build 仍在线。来源登记见 [discovery-routes.json](discovery-routes.json)，派生副本审计见 [client-adaptations.json](../client-adaptations.json)。

## 发现与响应

原生客户端使用 HTTPS API 发现 endpoint，再建立游戏 WebSocket；初始 endpoint 是 `florrio-map-0-green`。region latency 独立使用 `latency` endpoint，并通过单字节 `00` echo 选取 region。`cp6.forceServerID` 接受 server ID，按 `/server/<id>` 查询；它不能作为本地主机端口配置。

endpoint 响应的根 `servers` 为 object，按 region 取具有字符串 `id`、`ipv4` 和可选 `ipv6` 的对象。指定服务器响应直接包含这些字段。HTTP 页面使用 IP 地址建立游戏 socket；HTTPS 页面使用 `<id>.s.m28n.net`。本地 fixture 例如：

```json
{"servers":{"vultr-miami":{"id":"world-map-0","ipv4":"127.0.0.1","ipv6":"::1"}}}
```

原响应 fixture 位于 [fixtures/discovery](fixtures/discovery)，由 `tools/client/discovery.mjs` 提供。本地发现路径由宿主定义：

| 原件 URL | 本地 URL/响应 |
| --- | --- |
| `https://api.n.m28.io/endpoint/florrio-map-0-green/findEach/` | 同源 `/world/discovery/endpoint/florrio-map-0-green/findEach/`；200 map0 fixture |
| `https://api.n.m28.io/endpoint/florrio-map-{1..9}-green/findEach/` | 同源相应路径；200 空 `servers` |
| `https://api.n.m28.io/endpoint/latency/findEach/` | 同源 `/world/discovery/endpoint/latency/findEach/`；200 latency fixture |
| `https://api.n.m28.io/server/world-map-0` | 同源 `/world/discovery/server/world-map-0`；200 根 server 对象 |
| `https://api.n.m28.io/server/<unknown>` | 同源对应路径；404 |
| `ws://127.0.0.1:443/` | 同源 `/world/socket/world-map-0` |
| `ws(s)://<id>.s.m28n.net/` | 同源 `/world/socket/<id>`；宿主提供 `world-map-0` 与 `world-latency` |

当前世界由同一游戏宿主中的 `WorldRouter` 执行转移，不依赖额外的官方 endpoint。latency socket 独立于游戏 codec，宿主原样 echo 并响应关闭。

## 原件适配

`tools/client/adapt.mjs` 先校验冻结 JS 的大小与 SHA-256，再要求每个锚点恰好命中一次。当前适配两个网络 URL 桥和一个启动主机名桥：

```text
HTTP:      var n=y(h),q=a+112,t=y(q);
WebSocket: 4612512:a=>{a=y(a);var b=new WebSocket(a);
Hostname:  4625081:()=>R(location.hostname)
```

URL 分别交给先加载的 `web/local.js` 中 `__worldLocal.http` 和 `__worldLocal.socket`。派生文件写入 `build/runtime`，WASM 保持原件。客户端自己的 hostname 检查、事件入队、内存复制及网络消费逻辑继续执行。未知 socket URL 会拒绝并记录 `socket-rejected`；其它外部请求受本地 CSP 限制。

启动主机名桥向原件返回其支持的 `localhost`，以允许通过 IP 加载；浏览器真实的 `location` 和独立的 Passkey RP 主机名桥保持原样。两个网络 URL 桥使用页面真实 origin，因此 IPv4、IPv6 与自定义端口均走同源发现和 WebSocket。发现 fixture 中的 `127.0.0.1:443` 只是原件构造桥的输入标记，实际连接始终改写到页面地址。

Node 入口支持 `--host` / `WORLD_PREVIEW_HOST`，默认 `127.0.0.1`。WebSocket 升级校验请求的 Origin 与 Host 对应的 HTTP origin 一致，再代理到回环 C++ 主机；代理为其固定配置归一化传输 Origin，Passkey 签名内的真实 origin 仍按原校验执行。HTTP IP 页面使用游客流程。直接运行 C++ 主机可通过 `--host` 指定其监听 IP。

适配器记录有界的 `__worldNetworkLog`；浏览器测试独立复制 socket 消息并观察原生画布。Ready 的位置随标题布局变化，测试点击实际绘制的原生标签位置。高等级访客的 Passkey 提示沿原生倒计时与 Skip 继续。

## 验证与历史证据

`node --test tests/client-adapter.test.mjs` 直接执行新版 `4612512` bridge，检查 hostname 处理、原消息数组入队和同步字节副本。真实客户端的发现失败、邀请、Ready、持续输入和物理恢复由 `tools/client/browser-test.mjs` 验证，实际本版结果登记在 [更新报告](../../reports/client-update-52618cae.json)。

`node tools/client/browser-test.mjs --case session-addresses` 通过 IPv4 回环、所有 IPv4 网卡上的本机局域网 IP（可用时）及 IPv6 回环访问原客户端，验证游客登录、Ready 入图和实际 socket 地址。

早期 build `8446a535` 的详细函数号、内存地址和验证证据保存在[迁移前文档](../../reference/4b854d78/evidence/migration/baseline-docs/docs/protocol/discovery.md)。更早的 [discovery-static.json](evidence/discovery-static.json) 明确绑定 `b7216fcf`，其中地址只适用于对应旧客户端。本次升级前的文档见[基线归档](../../reference/52618cae/evidence/client-update/baseline-docs/docs/protocol/discovery.md)。本版两个 URL 桥由原 JS 字节和派生审计绑定，导出绑定见[原件导出记录](../../reference/52618cae/exports/provenance.json)。

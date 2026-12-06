# 当前 build 的服务发现与本地网络适配

当前客户端为 2026-12-06 观察到的 build `4b854d78ea869acd61008ade02181ecdd4f72866`，原始资源位于 `reference/4b854d78`。JS SHA-256 为 `065303d3261732b675886e5c435c662cc2ac10171f18a7e6c2edc358628fe6de`，WASM 为 `7d6966e957e9aab1ad1a084cac416002f1ec402a361933017fad4f2c6615203d`。来源登记见 [discovery-routes.json](discovery-routes.json)，派生副本审计见 [client-adaptations.json](../client-adaptations.json)。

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

当前八图由同一游戏宿主中的 `WorldRouter` 执行转移，不依赖额外的官方 endpoint。latency socket 独立于游戏 codec，宿主原样 echo 并响应关闭。

## 原件适配

`tools/client/adapt.mjs` 先校验冻结 JS 的大小与 SHA-256，再要求每个锚点恰好命中一次。当前只改写两处 URL：

```text
HTTP:      var n=x(h),q=a+112,t=x(q);
WebSocket: 4585302:a=>{a=x(a);var b=new WebSocket(a);
```

URL 分别交给先加载的 `web/local.js` 中 `__worldLocal.http` 和 `__worldLocal.socket`。派生文件写入 `build/runtime`，WASM 保持原件。客户端自己的 hostname 检查、事件入队、内存复制及网络消费逻辑继续执行。未知 socket URL 会拒绝并记录 `socket-rejected`；其它外部请求受本地 CSP 限制。

适配器记录有界的 `__worldNetworkLog`；浏览器测试独立复制 socket 消息并观察原生画布。Ready 的位置随标题布局变化，测试点击实际绘制的原生标签位置。高等级访客的 Passkey 提示沿原生倒计时与 Skip 继续。

## 验证与历史证据

`node --test tests/client-adapter.test.mjs` 直接执行新版 `4585302` bridge，检查 hostname 处理、原消息数组入队和同步字节副本。真实客户端的发现失败、邀请、Ready、持续输入和物理恢复由 `tools/client/browser-test.mjs` 验证，实际本版结果登记在 [更新报告](../../reports/client-update-4b854d78.json)。

升级前 build `8446a535` 的详细函数号、内存地址和 W1 证据保存在 [迁移前文档](../../reference/4b854d78/evidence/migration/baseline-docs/docs/protocol/discovery.md)。更早的 [discovery-static.json](evidence/discovery-static.json) 明确绑定 `b7216fcf`，其中地址只适用于对应旧客户端。新版两个 URL 桥及导出绑定的静态比较见 [js-compatibility.json](../../reference/4b854d78/evidence/client-update/js-compatibility.json)。

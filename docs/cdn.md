# 静态资源 CDN 部署

启动时通过 `--cdn` 指定静态资源前缀。省略参数时，所有资源继续由当前服务器提供。
首页和账号、管理、怪物地图、Unique、Bug 报告等 HTML 页面始终由游戏服务器提供；
页面中的脚本、样式、Wasm、字体、图标和地图预览资源使用 CDN。
页面导航、账号接口、发现接口及游戏 WebSocket 继续使用页面所在的服务器。

## 导出和上传

在仓库根目录执行：

```sh
npm run export:cdn -- --out build/cdn/release-001
```

默认输出目录为 `build/cdn/`。导出会先校验原版资源，再生成适配后的 `client.js`、
地图预览 JSON 和可独立加载的 SVG。原版归档文件保持原样。
导出与本地服务器共用资源清单和转换逻辑；不需要手工从 `reference/`、`web/` 拼装上传目录。

将 **`build/cdn/release-001/` 内的内容**按原目录结构上传到静态托管的目标前缀。
例如目标为 `https://static.example.com/florrio/release-001/`，上传后应可直接访问：

```text
https://static.example.com/florrio/release-001/client.js
https://static.example.com/florrio/release-001/client.wasm
https://static.example.com/florrio/release-001/assets/catalog/manifest.json
https://static.example.com/florrio/release-001/static/tiles/tileset.tsj
```

随后启动：

```sh
npm start -- --host 0.0.0.0 --cdn https://static.example.com/florrio/release-001/
```

前缀支持子目录，末尾 `/` 可省略。仅接受绝对 HTTP(S) 地址，不接受用户名、密码、
查询参数或片段；特殊路径字符需使用 URL 百分号编码。HTTPS 游戏页面应配置 HTTPS 静态地址。
服务器仅将资源地址交给浏览器，不会在启动时下载 CDN 文件。

## GitHub Actions 自动发布

`.github/workflows/publish-cdn.yml` 在 push 包含静态资源或导出依赖的变动时运行，
排除 `cdn` 分支。触发路径包括网页 JS/CSS、图标、原版客户端和地图资源、
资源清单、导出与适配脚本，以及它们读取的版本配置；修改 workflow 或 `package.json`
也会触发。仅修改服务端实现、HTML 页面或文档时不会运行。

workflow 使用 Node.js 22 执行 `npm run export:cdn`，把导出包内容发布到 `cdn` 分支根目录，
目录结构与下文的 `release-001/` 内部一致。首次发布自动创建该分支，之后保留提交历史并
删除已移除的资源；导出结果未变化时跳过提交。所有来源分支的发布串行执行。
使用仓库自带的 `GITHUB_TOKEN` 和 `contents: write` 权限，无需额外配置密钥。

`cdn` 分支保存最新导出包，不会自动部署到外部托管或修改服务器的 `--cdn` 参数。
可以在固定前缀发布更新，缓存会在下次请求时重新校验；也可以使用 **`cdn` 分支上的具体提交 SHA**
或托管平台生成的独立版本地址作为前缀，便于整包切换与回退。

## 上传目录

当前基线导出 457 个运行资源，另有两个部署辅助文件。完整文件清单、MIME 类型、
字节数和 SHA-256 由 `cdn-manifest.json` 自动记录，随版本变化，以实际导出结果为准。

```text
release-001/
├── client.js                 # 项目适配后的客户端
├── client.wasm               # 原版 Wasm
├── Ubuntu-B.ttf
├── manifest.json             # 图标地址已改为相对路径
├── favicon-16x16.png
├── favicon-32x32.png
├── apple-touch-icon.png
├── android-chrome-192x192.png
├── android-chrome-512x512.png
├── local.js
├── bootstrap.js
├── register.js
├── register.css
├── admin.js
├── admin.css
├── admin-map.js
├── world-map.js
├── mobs.js
├── mobs.css
├── game-icons.js
├── game-icons.css
├── unique.js
├── unique.css
├── report-bug.js
├── report-bug.css
├── assets/
│   └── catalog/
│       ├── manifest.json
│       └── …                 # 导出清单中的全部 SVG，保留子目录
├── static/
│   ├── maps/
│   │   └── *.tmj             # 仅可见 tilelayer 和 tilesets 的预览数据
│   └── tiles/
│       ├── tileset.tsj
│       └── *.svg             # 已补充 SVG XML namespace
├── cdn-manifest.json          # 部署元数据，可保留在本地供上传工具使用
└── _headers                  # Cloudflare Pages / Netlify 响应头规则
```

上传所有运行资源。不要上传仓库、数据库、原版提取材料或 HTML 页面。
CSS 字体、JS 模块依赖和地图贴图均使用相对地址，因此同一导出包可放在不同域名或子目录。
浏览器里的游戏连接仍基于页面地址，不会连接到静态托管域名。

## 静态托管响应头

导出目录的 `_headers` 可供支持该格式的 Cloudflare Pages / Netlify 使用。
使用对象存储或其他托管服务时，需在对应控制台或上传工具中设置等效响应头；
单纯上传 `_headers` 文件不会自动改变对象存储的响应头。

```http
Access-Control-Allow-Origin: *
Access-Control-Expose-Headers: Content-Length, Content-Encoding
Cache-Control: public, max-age=0, must-revalidate
X-Content-Type-Options: nosniff
```

资源可以保存在浏览器和 CDN 缓存中，但每次使用前必须重新校验。
托管服务应提供随资源内容变化的 `ETag` 或准确的 `Last-Modified`，并支持条件请求：
资源未变化时返回 `304` 复用缓存，变化后返回 `200` 和新内容；没有校验标识时需重新下载。
不要另外配置覆盖该响应头的长缓存 TTL 或允许返回旧内容的规则。

跨域模块、Wasm、字体和绘制到 Canvas 的地图图片需要允许跨域访问。
公开资源无需携带账号凭据。服务器会按 `--cdn` 的域名更新页面 CSP。
若在游戏服务器前另有代理设置 CSP，也需放行该静态域名。

各文件的 `Content-Type` 见 `cdn-manifest.json`，尤其确保：

| 文件 | Content-Type |
| --- | --- |
| `*.js` | `text/javascript; charset=utf-8` |
| `*.css` | `text/css; charset=utf-8` |
| `client.wasm` | `application/wasm` |
| `Ubuntu-B.ttf` | `font/ttf` |
| `*.svg` | `image/svg+xml` |
| `*.tmj`、`*.tsj`、普通 `*.json` | `application/json` |
| 根目录 `manifest.json` | `application/manifest+json` |
| `*.png` | `image/png` |

可以由托管平台压缩 JS、CSS、JSON、SVG 和 Wasm。启用压缩时应正确返回 `Content-Encoding`；
下载进度会在可确定原始总长度时显示百分比，其余情况显示实际已读字节和速度。

## 更新与回退

每次修改客户端适配、网页 JS/CSS、图标或地图资源后，导出到空目录并完整发布。
使用固定前缀时，尽量通过托管平台的原子部署切换整包，避免脚本和 Wasm 来自不同版本；
更新生效后，用户下一次访问或刷新页面时会校验资源并加载变更内容，已打开的页面不会主动刷新。
使用独立版本前缀时，完整上传并确认可访问，再用新前缀重启服务器；版本号需覆盖整个导出包，
不能仅以原版客户端 build 判断资源是否变化。

首次从旧的一年 `immutable` 策略迁移时，应使用新前缀并重启服务器，绕过浏览器中尚未过期的旧缓存。
如果 CDN 还保存着旧响应头，也需清理对应缓存；仅修改源站响应头无法撤回浏览器已缓存的长期有效响应。

启用 CDN 时，本地资源端点始终可访问。浏览器在 HTML 中先安装回源保护，
再加载 CDN 资源，因此保护脚本不依赖 CDN。脚本、模块依赖、样式、图片、字体、
地图 JSON 和 Wasm 发生加载错误时，会自动刷新一次并从当前游戏服务器加载全部静态资源。
脚本、模块、样式、图片或字体等待 10 秒仍未完成时触发回源；通过 Fetch 加载的
地图 JSON 和 Wasm 则在连续 10 秒没有数据进展或单次下载超过 60 秒时触发。
Wasm 流式下载按收到的数据更新计时，懒加载图片进入可见区域后才开始计时。

回源保留原页面路径、其他查询参数和片段，并附加 `__world_cdn=off`，避免 Cookie 被禁用时
循环刷新。浏览器同时写入 5 分钟有效的 `world_cdn_fallback` Cookie，
使该时段内其他页面也直接回源；到期后的新访问重新尝试 CDN。
当前地址带有 `__world_cdn=off` 时会持续使用服务器资源，删除该参数并等待 Cookie 到期
即可重新尝试 CDN。账号接口和游戏 WebSocket 的错误不会触发此切换。
整页回源会重新初始化客户端，确保脚本和 Wasm 来自同一份服务器资源。

省略 `--cdn` 并重启也可恢复本地资源加载，不会安装 CDN 保护或额外计时器。

若仅运行原版静态预览，使用 `npm run export:cdn -- --out build/cdn/preview --static`
导出未适配的客户端，并配合 `npm run preview:client -- --static --cdn <前缀>` 使用；
普通游戏服务使用默认导出模式。

## 验证

```sh
npm run test:cdn
```

该命令验证前缀校验、各页面的资源地址与 CSP、账号及发现接口保持同源、
跨域 Wasm 下载进度、错误与超时回源、取消下载时的处理、导出完整性、缓存校验策略，以及地图与 SVG 转换结果。
实际部署后可在浏览器 Network 中确认静态请求指向 CDN，`/world/*` 指向游戏服务器。

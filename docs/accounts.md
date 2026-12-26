# 账号注册与登录

启动服务后访问 `/register`（`/register/`、`/register.html` 同样可用），页面提供「注册账号」「登录」「重设密码」三个页签。注册时提供用户名和密码，用户名直接作为游戏内的永久昵称保存。登录时使用已注册的用户名和密码。注册或登录成功后，页面将账号 Token 写入 `localStorage.cp6_player_id` 并确认写入成功，随后自动跳转游戏主页 `/`，不通过 URL 传递 Token。存储失败时保留在账号页并显示提示；注册已经成功的账号可在允许本地存储后切换到「登录」重试。

用户名沿用游戏的永久昵称规则：3–13 位，只允许 ASCII 英文字母、数字、`_`、`-`，至少含 3 位字母或数字，两个符号不能相邻，包括 `_-`、`-_`。用户名不区分大小写且永久唯一，与已有游客昵称共用命名空间。规则来自当前原件的[昵称提示提取物](../reference/52618cae/embedded/i18n/en_US/ui.txt)及现有 `Guests::set_name` 校验。

密码区分大小写，保留首尾空格，长度为 8–128 个 UTF-8 字节，不接受 NUL。英文字符各占 1 字节，中文等字符占多个字节。这是本地独立账号页的密码规则。

账号和游戏存档共用 `data/local/guests.sqlite`。数据库自动迁移到 schema 46，`account_passwords` 保存 scrypt/1 校验值和独立随机盐（N=32768，r=8，p=1，32 字节校验值，16 字节随机盐以十六进制保存），不保存明文密码。账号、永久昵称和密码凭据在同一个事务中提交；初始库存沿用现有发放流程。密码计算使用有界工作线程队列，不阻塞游戏主循环。`account_tokens` 仅保存重设后的登录 Token，存档关联键保持稳定；游戏连接通过共享内存标记检查失效，不在每帧查询数据库。

已有账号可在「重设密码」中粘贴登录 Token 或选择「使用本机登录 Token」，输入新密码后提交。游客首次设置密码时沿用游戏昵称，尚未取名的游客需要按提示补填永久用户名。成功后点击「前往登录」，使用用户名和新密码登录。重设密码本身不切换本机账号。密码和新 Token 在同一事务中提交。旧密码、旧 Token 和旧登录链接立即失效，已有游戏连接会退出，旧连接凭据也不能恢复登录。重新登录后使用新 Token，游戏进度、公会、Passkey 和权限保持不变。

启动时，bootstrap 先获取全局游客策略。管理员关闭「是否允许游客」后，没有本地 token 或 token 无效的访问会跳转 `/register`；已有有效 token（包括原有游客存档）仍可进入。配置或验证服务不可用时停止启动并显示重试提示，不将服务异常当作账号失效。

原有 `/?token=...` 登录链接继续可用。打开链接时，页面先向服务端验证 token 存在，再写入 `localStorage.cp6_player_id` 并确认写入成功，然后加载原版 `client.js`。原生账号握手继续使用这一 token，昵称、库存和进度由服务端正常投影。链接中的 token 在写入后从当前地址栏移除；刷新继续使用本地存储中的同一账号。页面和响应禁用 Referrer 传播。无效链接在允许游客时显示错误，禁止游客时跳转 `/register`；存储失败会停止客户端启动，不回退创建游客。

独立页面不会给原游戏画布增加控件，也不修改原客户端 JS/Wasm。原生登录入口和 Ready 流程保持原样。Token 和登录链接都是持有即可登录的凭据，应妥善保管；外网部署使用 HTTPS。

## HTTP 接口

接口使用同源 JSON POST；响应不缓存。

`GET /world/accounts/policy` 公开返回 `{"allowGuests":true}` 或 `{"allowGuests":false}`，供 bootstrap 在原客户端加载前决定是否需要身份验证。

| 路由 | 请求 | 成功响应 |
| --- | --- | --- |
| `/world/accounts/register` | `{"username":"Petal_1","password":"example-password"}` | `201`，`{"username":"Petal_1","token":"...","url":"/?token=..."}` |
| `/world/accounts/token` | 同上，用户名不区分大小写；登录页调用此接口验证密码 | `200`，返回账号当前的 Token |
| `/world/accounts/reset-password` | `{"token":"...","password":"new-password"}`，未取名时返回 `400 name-required`，补充 `username` 后重试 | `200`，返回永久用户名、新 Token 和新登录链接 |
| `/world/accounts/verify` | `{"token":"..."}` | `204`，仅验证当前 Token 有效，不创建账号 |

无效输入返回 `400`，用户名重复返回 `409`，用户名密码错误或未知 token 返回 `401`。请求过大返回 `413`，非 JSON 返回 `415`，并发队列已满返回 `429`，账号服务暂不可用返回 `503`。未知用户名与错误密码使用相同的通用错误，响应不包含 Token。

## 验证

```sh
npm run build
ctest --test-dir build/world/native --output-on-failure
npm run test:unit
npm run test:accounts
npm run verify:reference
```

原生测试覆盖命名规则、密码校验、重名及并发注册、事务回滚、schema 14 迁移和重启恢复；Node 测试覆盖 HTTP 入口和客户端启动顺序；浏览器测试覆盖注册与登录直接写入本地存储并跳转、存储失败、密码重设、错误密码、移动布局、原有 Token 链接兼容，以及原版游戏中的昵称及存档。浏览器测试使用临时存档，不修改日常存档。

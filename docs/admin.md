# 管理页面

访问 `/admin`（`/admin/`、`/admin.html` 同样可用）。页面读取同源 `localStorage.cp6_player_id`，使用 `Authorization: Bearer <token>` 调用管理接口。未登录或未知 token 返回 `401`，普通账号返回 `403`；所有接口均在服务端检查权限。页面外壳可公开加载，用户数据和编辑操作只对管理员开放。

## 设置管理员

启动一次新版服务，数据库会自动迁移到 schema 21。默认所有账号都是普通用户；在数据库中显式设置管理员：

```sh
sqlite3 data/local/guests.sqlite \
  "UPDATE guests SET is_admin=1 WHERE token=(SELECT account FROM profiles WHERE name='YourName');"
```

将 `is_admin` 改回 `0` 可立即撤销权限，无需重启。管理员账号仍使用游戏本身的 token 登录；先在相同域名和端口登录游戏，再打开 `/admin`。`localhost` 和 `127.0.0.1` 的 localStorage 不共用。

## 功能

- [Bug 报告](bugs.md)页面位于 `/report-bug`，管理员可修改报告状态或删除报告。
- 用户列表包含已注册账号与游客：公开 ID、昵称、管理员标识、在线状态、地图、公会、等级。在线状态按逻辑会话计算，连接池的多个 socket 只算一个用户；离线显示最后保存的地图。列表每 5 秒刷新，可搜索并筛选在线用户。
- 编辑库存按花瓣种类、稀有度、数量保存，数量包含已装备的副本。数量设为 `0` 或移除行会清空对应库存；未修改的种类保持原值。数量范围为 `0..4294967295`，仅允许当前目录中存在的花瓣及稀有度。
- 等级范围为当前客户端的 `1..200`。更改等级将经验设为目标等级的起点；仅改库存不改变经验。降级后若已有天赋的消耗超过新等级可用点数，则退款全部天赋。超出库存数量或新槽位上限的装备自动卸下，花瓣不会额外消耗。在线玩家会通过原生 profile、配装和世界属性投影同步。
- 全局 `starter_grant` 表替代写死的初始花瓣，迁移默认仍为 Common Basic ×5、Common Rose ×1。修改后仅影响尚未首次领取的账号，已有账号不会重复领取。首次发放会按 type、rarity 排序，将前五个副本装备到初始主动槽位；可配置空发放。
- 「全局设置」中的「是否允许游客」默认开启，保存到 `world_settings` 表。关闭后，下次进入或刷新游戏会在 bootstrap 阶段验证 `localStorage.cp6_player_id`；缺失、格式错误或数据库中不存在的 token 跳转 `/register`，原客户端不会启动。登录链接中的 token 同样受校验。已有有效 token（包括原有游客存档）继续使用原存档；开关不踢出已在线玩家。配置或验证服务异常时显示错误，刷新可重试。
- 「系统通知」可填写正文并通过色盘或 `#RRGGBB` 选择文字颜色，发送到所有地图的在线玩家。通知使用原生 opcode `78`，显示在原客户端聊天栏中；按逻辑会话投递，连接池不会重复计数或显示。正文最多 512 个 UTF-8 字节，支持换行，不接受空白正文、NUL、其他控制字符或无效 UTF-8。发送后显示接收人数；失败或没有在线玩家时保留正文。离线玩家不会在之后登录时收到历史通知。

「全局设置」中的「奖励花瓣集合」配置 Bug 奖励的花瓣种类和稀有度，集合可为空，同一花瓣和稀有度只保留一项。在 [Bug 报告页](bugs.md) 中由管理员手动发奖，每条报告最多发放一次，从集合等概率抽取 1 个花瓣，直接记入报告者存档。

存档、初始花瓣和全局设置均使用事务及版本检查，冲突返回 `409` 并保留页面草稿；重新载入后再修改。管理接口只返回公开用户 ID，不返回其他用户的登录 token。

## HTTP 接口

所有响应禁用缓存。写请求使用 JSON；存档及配置版本以十进制字符串传递，发送通知不需要版本。

| 方法 | 路由 | 内容 |
| --- | --- | --- |
| GET | `/world/admin/users` | 所有用户及实时在线状态 |
| GET | `/world/admin/users/<public-id>` | 用户资料、库存及 version |
| PATCH | `/world/admin/users/<public-id>` | `{"version":"1","level":20,"inventory":[{"type":1,"rarity":0,"count":10}]}`，level 和 inventory 均可省略其一 |
| GET | `/world/admin/catalog` | 当前可用花瓣、稀有度及最大等级 |
| GET | `/world/admin/starter-grant` | 全局配置及 version |
| PUT | `/world/admin/starter-grant` | `{"version":"0","inventory":[{"type":1,"rarity":0,"count":5},{"type":5,"rarity":0,"count":1}]}`，整体替换 |
| GET | `/world/admin/settings` | 全局设置 `{"version":"0","allowGuests":true,"baseDropMultiplier":1,"bugRewardPool":[]}` |
| PUT | `/world/admin/settings` | `{"version":"0","allowGuests":false,"baseDropMultiplier":1,"bugRewardPool":[{"type":1,"rarity":0,"count":1}]}` |
| POST | `/world/admin/notices` | `{"message":"服务器将在五分钟后维护","color":"#ffd278"}`，返回 `{"recipients":3}`，人数为本次已入队的在线逻辑会话数量 |

bootstrap 使用公开的 `GET /world/accounts/policy` 获取 `{"allowGuests":true}`，无需管理员身份，不返回其他配置或用户数据。

## 验证

`npm run test:unit` 包含管理 HTTP 回归：权限、无 token 泄露、库存与等级校验、冲突、装备和天赋一致性、全局初始花瓣、空发放、持久化、通知正文与颜色校验及权限撤销。`ctest --test-dir build/world/native --output-on-failure` 覆盖现有经济、会话和历史 schema 的迁移兼容性，以及系统通知跨地图投递、RGB、连接池去重和离线排除。

`npm run test:admin` 使用临时数据库和原版客户端验收页面权限、在线地图与公会、实时等级同步、冲突草稿、初始花瓣配置、系统通知的实际文字颜色及 360/390/1280/1440 宽度布局，截图与报告保存在 `reports/local/admin/`。

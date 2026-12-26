# 管理页面

访问 `/admin`（`/admin/`、`/admin.html` 同样可用）。页面读取同源 `localStorage.cp6_player_id`，使用 `Authorization: Bearer <token>` 调用管理接口。未登录或未知 token 返回 `401`，普通账号返回 `403`；所有接口均在服务端检查权限。页面外壳可公开加载，用户数据和编辑操作只对管理员开放。

## 设置管理员

启动一次新版服务，数据库会自动迁移到 schema 34。默认所有账号都是普通用户。可在数据库中显式设置管理员。

```sh
sqlite3 data/local/guests.sqlite \
  "UPDATE guests SET is_admin=1 WHERE token=(SELECT account FROM profiles WHERE name='YourName');"
```

将 `is_admin` 改回 `0` 可立即撤销权限，无需重启。管理员账号仍使用游戏本身的 token 登录；先在相同域名和端口登录游戏，再打开 `/admin`。`localhost` 和 `127.0.0.1` 的 localStorage 不共用。

## 功能

- [Bug 报告](bugs.md)页面位于 `/report-bug`，管理员可修改报告状态或删除报告。
- `/mobs` 向所有访客展示所选地图中存活的 Super、Eternal 和 Unique 怪物。位置每 3 秒更新，点击列表可定位。地图下方按剩余时间展示自然 Super 的冷却。查看未启动的地图只加载底图。
- 「全局设置」中的「每只怪物的默认面积基准」控制自然刷怪目标数量：区域面积 × 原有 density ÷ 面积基准，向上取整且至少为 1。数值越小越密集；默认 1000000，迁移保留 Garden 1100000、Jungle 1050000、Pyramid 700000 的覆盖值。「按地图设置面积基准」可展开编辑，留空恢复使用默认值。保存后立即重算已加载地图的目标数量，现有怪物保留，新地图和金字塔换图沿用设置。补怪仅等待地图的 extra_spawn_delay，不再加固定 4 秒。
- 「全局设置」中的 Super 冷却按地图和怪物种类独立计算，默认 900 秒，可按种类覆盖。启用时，同种自然 Super 存活期间暂停补刷，死亡后开始倒计时，到期后恢复自然生成资格。填 `0` 关闭限制。手动生成和召唤不参与计时。
- `/unique` 公开展示当前由 Titan 锻造的 Unique 花瓣、所有者、锻造时间与剩余冷却。倒计时每秒更新，列表每 30 秒刷新。管理员可逐项设置剩余秒数，填 `0` 立即结束冷却。
- 「全局设置」中的 Forge 冷却上下限从下次锻造起生效，默认最短 3600 秒、最长 1209600 秒。首次锻造采用最长冷却，重铸取两次锻造间隔的一半，再限制在设定范围内。上下限可相等。
- 用户列表包含已注册账号与游客：公开 ID、昵称、管理员标识、在线状态、地图、公会、等级。在线状态按逻辑会话计算，连接池的多个 socket 只算一个用户；离线显示最后保存的地图。列表每 5 秒刷新，可搜索并筛选在线用户。
- 编辑库存按花瓣种类、稀有度、数量保存，数量包含已装备的副本。数量设为 `0` 或移除行会清空对应库存；未修改的种类保持原值。数量范围为 `0..4294967295`，仅允许当前目录中存在的花瓣及稀有度。
- 等级范围为当前客户端的 `1..200`。更改等级将经验设为目标等级的起点；仅改库存不改变经验。降级后若已有天赋的消耗超过新等级可用点数，则退款全部天赋。超出库存数量或新槽位上限的装备自动卸下，花瓣不会额外消耗。在线玩家会通过原生 profile、配装和世界属性投影同步。
- 用户编辑页可直接修改 Stars 余额，范围为 `0..4294967295`，保存后同步到在线用户的原生商店。
- 「全局设置」中的「每日登录赠送 Stars」按 UTC+8 自然日，每个账号每天首次进入游戏时领取一次；持续在线跨日也会领取。默认 `0` 关闭赠送，不补发离线日期。赠送额和余额均限制在 `0..4294967295`，余额到上限时截断，修改配置不会重复发放当天已领取的奖励。
- 「全局设置」中的「初始等级」只在创建游客或注册账号时生效。默认 0 表示 0 EXP，1 至 199 表示距下一级差 1 EXP，200 表示达到满级。
- 「全局设置」中的「初始花瓣」单独保存。全局 `starter_grant` 表替代写死的初始花瓣，迁移默认仍为 Common Basic ×5、Common Rose ×1。修改后仅影响尚未首次领取的账号，已有账号不会重复领取。首次发放会按 type、rarity 排序，将前五个副本装备到初始主动槽位；可配置空发放。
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
| PATCH | `/world/admin/users/<public-id>` | `{"version":"1","level":20,"stars":5000,"inventory":[{"type":1,"rarity":0,"count":10}]}`，level、stars 和 inventory 可分别省略，至少提供一项 |
| GET | `/world/admin/catalog` | 当前可用花瓣、稀有度及最大等级 |
| GET | `/world/admin/starter-grant` | 全局配置及 version |
| PUT | `/world/admin/starter-grant` | `{"version":"0","inventory":[{"type":1,"rarity":0,"count":5},{"type":5,"rarity":0,"count":1}]}`，整体替换 |
| GET | `/world/admin/settings` | 全局设置 `{"version":"0","allowGuests":true,"baseDropMultiplier":1,"initialLevel":0,"dailyLoginStars":0,"squadLevelLimit":20,"forgeMinSeconds":3600,"forgeMaxSeconds":1209600,"bugRewardPool":[]}` |
| PUT | `/world/admin/settings` | `{"version":"0","allowGuests":false,"baseDropMultiplier":1,"initialLevel":0,"dailyLoginStars":100,"forgeMinSeconds":3600,"forgeMaxSeconds":1209600,"bugRewardPool":[{"type":1,"rarity":0,"count":1}]}`。可选的冷却字段及 `dailyLoginStars`、`areaPerMob`、`areaPerMobOverrides` 可省略以保留当前值。`areaPerMobOverrides` 为 `[{"map":"garden","areaPerMob":1100000}]`，空列表清除地图覆盖；GET 另返回可配置的地图列表 `areaPerMobMaps` |
| GET | `/world/unique` | 公开列表，时间戳使用 Unix 毫秒。管理员另可获得每项的 `version` |
| GET | `/world/mobs` | 公开地图列表，含当前可用的白蚁丘实例 |
| GET | `/world/mobs/<地图 ID>/map` | 公开底图尺寸、版本和图层资源，金字塔直接返回当前迷宫图层 |
| GET | `/world/mobs/<地图 ID>` | 公开 Super 及以上怪物位置和自然 Super 剩余冷却毫秒数 |
| PATCH | `/world/admin/unique` | `{"type":5,"version":"1","readyAtMs":1797500000000,"remainingSeconds":60}`。提交列表中的原始版本和截止时间，记录变更时返回 `409` |
| POST | `/world/admin/notices` | `{"message":"服务器将在五分钟后维护","color":"#ffd278"}`，返回 `{"recipients":3}`，人数为本次已入队的在线逻辑会话数量 |

bootstrap 使用公开的 `GET /world/accounts/policy` 获取 `{"allowGuests":true}`，无需管理员身份，不返回其他配置或用户数据。

## 验证

`npm run test:unit` 包含管理 HTTP 回归：权限、无 token 泄露、库存与等级校验、冲突、装备和天赋一致性、全局初始花瓣、空发放、持久化、通知正文与颜色校验及权限撤销。`ctest --test-dir build/world/native --output-on-failure` 覆盖现有经济、会话和历史 schema 的迁移兼容性，以及系统通知跨地图投递、RGB、连接池去重和离线排除。

`npm run test:admin` 使用临时数据库和原版客户端验收页面权限、在线地图与公会、实时等级同步、冲突草稿、初始花瓣配置、系统通知的实际文字颜色及 360/390/1280/1440 宽度布局，截图与报告保存在 `reports/local/admin/`。

商店配置位于「全局设置 → 商店」：Legendary、Mythic、Ultra、Super 各档数量必须合计为 10，刷新间隔以秒为单位（默认 72000）。保存后数量用于下次刷新，间隔从上次刷新时间重新计算；「立即刷新商店」使用已保存的配置重新选取商品并重置倒计时。锁定的个人报价继续保留，刷新操作写入管理日志。

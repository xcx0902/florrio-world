# 建议板

访问 `/suggestions`（也支持 `/suggestions/` 和 `/suggestions.html`），账号页和管理页有入口。页面与 `/report-bug` 风格一致。

## 玩家

- 公开查看所有建议，无需登录；提交、投票和“我的建议”需要同源 `localStorage.cp6_player_id`（注册账号与游戏游客均可）。投票只允许已注册的网站账号（账号名下存在密码或通行密钥），未注册的游戏游客投票返回 403 `account-required`。
- 提交字段：标题（最多 300 字节）、分类（玩法/经济/界面/活动/其他）、详情（最多 12000 字节）。用户名取当前账号名，客户端无法伪造作者或状态。
- 列表默认按最新排序、每页 10 条，可切换每页 20/50/全部；可按状态（待评估/已采纳/开发中/已上线/已拒绝/已合并）、分类筛选，也可切换“热度”排序（按票数从高到低，最多返回前 50 条）。
- 每个账号对每条建议最多一票，可取消；重复投票/取消是幂等的。未登录时投票按钮禁用。票数按网站账号所关联游戏账号的等级加权：`max(1, 等级 - 115)`，投票时记录权重（之后等级变化不改变已投票的权重），热度排序与展示的票数都使用权重之和。
- 管理员在管理页「全局设置」的「奖励花瓣集合」配置奖励花瓣池；管理员对已采纳/已上线等建议点「发放奖励」时从池中等概率随机发放 1 个花瓣，每条建议一次，库存、存档版本与奖励记录同事务提交。删除建议不撤销奖励。

## 管理员

- 权限沿用 `guests.is_admin`，登录账号在「管理控制台」拥有管理员身份后可在页面直接操作。
- 可修改状态、填写官方回复（最多 2000 字节）、把建议合并到另一条建议（状态选“已合并”时必须填写其他建议的编号）、删除建议（需携带当前版本号，冲突返回 409；删除会级联删除投票，奖励记录保留）。
- 发放奖励与漏洞追踪器共用奖励花瓣池。

## 数据表（schema 59）

- `suggestions`：`id`, `account`, `username`, `title`, `description`, `category`, `status`, `admin_note`, `merged_into`, `version`, `created_at`, `updated_at`；索引 `suggestions_status(status, id)`。
- `suggestion_votes`：`suggestion_id`, `account`, `created_at`, `weight`（投票时的权重，默认 1，`CHECK(weight>=1)`），主键 `(suggestion_id, account)`；索引 `suggestion_votes_account(account)`。建议删除时级联删除。
- `suggestion_rewards`：`suggestion_id` 主键，`account`, `administrator`, `type`, `rarity`, `granted_at`；不设外键，删除建议保留奖励；触发器禁止修改/删除奖励记录。

## HTTP 接口

| 方法 | 路径 | 权限 | 说明 |
| --- | --- | --- | --- |
| GET | `/world/suggestions` | 公开 | 列表。查询参数：`sort=new|hot`、`status=`、`category=`、`mine=1`（需登录）、`before=`；返回 `{"suggestions":[...],"nextBefore":...}`，每页 50 条；带 Bearer 时返回当前账号的 `voted` |
| GET | `/world/suggestions/me` | 登录 | 返回 `{"username","isAdmin"}` |
| POST | `/world/suggestions` | 登录 | 提交建议 `{"title","category","description"}`，返回 201 `{"id":"..."}`；非管理员受频率限制（429） |
| POST | `/world/suggestions/<id>/vote` | 网站账号 | 投票（幂等），返回 `{"voted":true,"votes":N}`；票数加权 |
| DELETE | `/world/suggestions/<id>/vote` | 网站账号 | 取消投票（幂等），返回 `{"voted":false,"votes":N}` |
| POST | `/world/suggestions/<id>/reward` | 管理员 | 发放奖励，返回 `{"saved":true}` |
| PATCH | `/world/suggestions/<id>` | 管理员 | `{"version","status"?,"adminNote"?,"mergedInto"?}`；至少提供一个字段；版本检查 |
| DELETE | `/world/suggestions/<id>` | 管理员 | `{"version"}`；版本检查，删除后投票级联清除、奖励保留 |

错误码：`invalid-token` 401、`account-banned`/`admin-required`/`account-required` 403、`unknown-suggestion` 404、`version-conflict`/`already-rewarded` 409、`too-many-requests` 429、`request-too-large` 413、`json-required` 415、`suggestions-unavailable` 503；其余请求错误为 400（`invalid-request`、`invalid-suggestion`、`empty-reward-pool`、`integer-overflow`）。

## 验证

- `npm run test:unit` 包含 `tests/suggestions-http.test.mjs`（建议板 HTTP 回归：迁移、权限、校验、投票幂等、热度排序、合并、奖励、删除级联与重启持久化）。
- `npm run test:suggestions` 运行页面浏览器测试。

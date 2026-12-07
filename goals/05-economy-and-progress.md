# 库存、经济、成长与持久档案实施计划

基线：2026-11-30 冻结客户端 build `b7216fcfdce20df7d438dec9bec4a7284e66f6f3`。本文件对应 W5，依赖 W0 证据/W1 协议，并由 W8 校准、W10 发布验收；按 E0/P0→E1→E2/E3→E4/E5→P1→P2 推进。

## 已有证据与执行边界

本地原件 `reference/b7216fcf/exports/` 导出118花瓣、73怪物、96天赋，区别于 localized 文本候选120/84/113；文案键不等于有效定义。下文 U/T/A/TU/R/C 指 `embedded/i18n/en_US/` 的 ui/talents/achievements/tutorial/rarities/chat.txt。线上 guest 后停在 Connecting；localhost 无补丁预览已到原版登录，经济操作尚未实测。

R 列 Common/Unusual/Rare/Epic/Legendary/Mythic/Ultra/Super/Eternal/Unique，未证明都能逐级制作。`rarities` 是稀疏记录：Basic 首档 droppable=false、下一档=true；`{}` 不等于零或全可用。恢复继承/默认/限制，保留 raw/resolved 与字段来源。

`premiumPrice/baseChance/tooltip` 不证明最终价格/掉落/战斗算法。Assembler 导出仅 `"nah dawg"`，配方未知；T 的 crafting 文案未见于96节点，不补造节点。禁止套用 Wave 旧概率、失败损耗或 XP 曲线。

## E0 · 建立经济规则登记表

**前置：** 冻结清单和原件导出通过哈希验证。

**动作：**

1. 生成 `data/<build>/economy/evidence.json`：ruleId、来源路径/字段、证据类型、状态、未知项、fixtureIds；区分导出、读取路径、实测和复刻值。
2. 建118花瓣/10档/73怪物/96天赋引用表；检查重复 ID、孤立 sid、缺依赖，保留 ID 空洞。
3. 为每个花瓣×稀有度分别登记“客户端可显示、可持有、可装备、可掉落、可购买、可制作、可吸收”；未知填 unknown，禁止一列 true 推导其它列。
4. 原件探针覆盖 `{}`/false/0/空 tooltip、magicVersion/magicPetal/isPassive/isStackable/numCopies；引用型 tooltip 不误作数值。

**产物/验收：** 转换规范、能力矩阵及缺口；resolved 可逐值追溯，未知规则明确拒绝或开发配置。

## E1 · 库存、配装和快捷交换

**前置：** E0、当前库存/装备协议。

**动作：** Basic/Light/Rock 先验证堆叠、排序、主/备用槽，再覆盖全目录；numCopies 派生粒数与库存分离。逐项采集拖放、点击、数字键、交换、卸下、自动装备掉落和 O 保存；记录请求/确认/当前槽/持久槽及刷新结果。

tick 边界原子更新配装，校验账号/生命/区域、槽解锁、持有量、重复占用、不可堆叠与冷却。换槽最低回充联动 reload；已装备物品能否消耗单独取证。断线保存已提交配装。

**产物/验收：** inventory/loadout 规则与原版用例；双窗装备最后一件、装备后制作/吸收、交换中死亡、保存中断线：无负数/越界，重连显示与数据库一致。

## E2 · 普通制作、批量操作与失败状态

**前置：** E1、当前 craft 协议与界面。

**动作：**

1. 按来源→目标档恢复材料数、可制作 sid、解锁、概率、损耗/返还、连续失败/投入影响与上限。U 的制作文案参数化；教程“五件”不推广到所有 NPC/配方/档位。
2. 采集首次/重复/换种/重登/失败前后概率，判断保底/补偿及作用域；高档未观察则标未知，不能宣称没有保底。
3. 小样本不反推精确公式；注入 RNG 边界验证成功、各损耗和保底，记录一次抽样结果，重发不重抽。
4. 若有批量/自动入口，恢复停止/保留/目标/取消；有界作业，每次子交易稳定 key，取消只停未执行部分。

**产物/验收：** craft 规则、保底缺口、黄金包和交易流水；成功/失败/返还核账，不足/保护项拒绝；超时、批次中断、并发不重扣/重产/重推进保底。

## E3 · XP、等级、TP 与 96 节点天赋

**前置：** E0/E1、档案协议与击杀归属。

**动作：**

1. 恢复等级阈值、每级/初始 TP、基础属性/上限；测阈值−1/等于/+1、跨多级/上限。mob exp 稀疏字段不等于实际所得；测参与伤害、组队、召唤、距离、死亡/跨图分享。
2. 96节点建 DAG 检缺依赖/环。inventory6 cost=3，inventory7 deps前者/cost=6；确认增量成本和 rarity 是否购买条件，保留 ID 空洞。
3. 恢复长按升级/移除、Reset/退款和依赖回退；祖先撤销原子处理后代、TP、槽和配装；TP 分来源，reset 不重复发收入。
4. health/medic/summoner/reload/body_damage/petal_rotation/reach/second_chance/magnetism/poison/concentrated_poison/duplicator/antennae/petal_health/luck 逐族接模拟；验证顺序/下限/叠加/作用对象，tooltip 非统一乘法。
5. 测 duplicator3/4 的 Eternal/Unique 排除/解除、不可堆叠与最左槽；antennae 联动 AOI，second_chance 冷却不被退款/重连绕过。T 文本候选须原件/运行验证。

**产物/验收：** progression/talents 规则、effect 绑定与96节点状态；原版 TP/属性一致，并发/reset/跨多级不造点，撤销无残槽/副本/视野。

## E4 · 吸收、成就、教程和挑战

**前置：** E2/E3、持久操作账本。

| 子任务 | 动作与产物 | 验收 |
| --- | --- | --- |
| E4-A 吸收 | U/Absorb 声称消耗花瓣换 XP、Crystal Energy 消耗和每小时恢复。恢复各物品收益、能量成本/上限/恢复、离线恢复、天赋影响、已装备/特殊物品限制，输出 `absorb.json` | 吸收、XP、能量、升级/TP 同事务；满能量/不足/零量/跨多级/离线一小时及重启均测；客户端改时间不增能 |
| E4-B 成就 | A 定义很多编号，先列全 key 并恢复阈值、奖励 TP、隐藏/追踪和领取方式；由已提交事件驱动计数，不直接相信客户端进度。输出事件→成就映射 | 同一击杀/制作结果重发不重复计数；完成与领取分开时只领一次；追踪不改变奖励 |
| E4-C 教程 | A/0..9 与 TU 提供候选序列：移动、击杀、拾取、装备、收集、升级、用 TP、收集材料、制作、结束。恢复各阶段阈值/条件和首次制作必成功的适用边界 | 死亡、未入局/需离局提示、重连继续、材料不足和重复提交逐步实测；保证成功只发生在已证实教程状态 |
| E4-D 挑战/Bonus | U 有 DailyChallenge、stars 奖励入口和 Bonus 定时掉落文案；恢复任务周期、计数资格、领取、自动激活、在线计时与换日规则 | 使用服务端时钟测试日界、断线、跨区域、重复领取、停服恢复；用例记录原版文案参数与权威状态 |

## E5 · 商店、货币与 NPC 经济

**前置：** 对应原版界面/数据通道可达，E1–E4/P0 具备事务；U/C 只有功能线索。

| 子任务 | 动作与产物 | 专项验收 |
| --- | --- | --- |
| 商店/Stars | 恢复今日报价、刷新/Lock、magic 解锁/绑定限制；报价存 id/version/expiresAt，购买重验；先做本地虚拟币账本/测试充值，真实支付单独集成 | 过期价、重复点击、余额不足不扣；刷新/锁定后原版一致 |
| Trader/Coin | U 声称花瓣换同档 coin；导出 coin id=74。恢复数量、费用、可逆性、冷却；物品 coin 与 stars 分账 | 死亡/远离/跨图不能绕限制，重试不重复换取 |
| Oracle | 恢复保证制作的成本、报价/档位/冷却/预言字段；材料、费用、产物、冷却同提交 | 成功不走普通制作 RNG；过期报价/离开 NPC 的结果可追溯 |
| Forge/Unique | U 声称后来者锻造使旧持有人返还 Super 且少一件；恢复材料和冷却，建每种全局唯一 owner | 两世界同时锻造、旧主人离线/装备中：唯一 owner、返还恰一次、补发通知 |
| Assembler | utility 返回占位，配方未知；追踪 UI 输入/输出与请求配方标识，恢复多输入矩阵/限制 | 未恢复项不能凭文案造配方；输入扣除/产物同事务 |
| Plinko | U 有入口/Auto；恢复实际虚拟物品投入/结算、限额/冷却和中断状态 | 不从动画倒推结果/赔率；重连只结算一次 |

**产物/验收：** offers/npc-recipes/currencies/unique-ownership 规则与来源表；每项覆盖距离、死亡、跨图、冷却、余额和过期报价，流水可完整还原。

## P0 · 目标表与提交契约

**前置：** E0 数据契约；按 SQLite 单机起步，数据库格式版本独立于客户端 build。

| 目标表 | 最小字段/约束 |
| --- | --- |
| accounts/profile | id、凭证哈希/绑定、version、catalog_build、XP/level/name/tutorial；身份分离 |
| inventory/loadout/presets | account/type/rarity/count 非负；槽位置/解锁版本/预设 |
| wallet/ledger | account/currency/balance；operation_id、delta、reason、balance_after；余额非负、流水不可变 |
| operations/outbox | account+key 唯一、参数指纹/状态/结果/规则版本；消息/游标/去重键 |
| craft_progress/absorb_state | type/rarity保底、能量/结算时刻；未证实字段 disabled |
| talent_unlocks/tp_ledger | node_id/cost/rules；TP收支来源唯一，可核账 |
| achievements/tutorial/challenges/bonus | 版本/计数/状态/领取/周期/有效期/在线时长；奖励唯一 |
| offers/npc_cooldowns/unique_owners | 报价/锁定/到期；Unique type唯一、旧owner/补偿引用 |
| schema_migrations/audit_events | migration版本/校验/时刻；管理修改/补偿/规则来源 |

**动作：** 鉴权→内部 key/规范参数→幂等查询→校验 profile_version/资源→抽样一次→写库存/成长/进度/结果/outbox→COMMIT→广播。原协议无长期 key 时用可靠序号+持久会话映射，不能只做 socket 内存去重；同 key 异参数拒绝。写锁/忙等待有上限；账号串行，Unique 再按统一顺序锁类型。

**验收：** 守恒检查以显式来源/消耗项为准；不能假设所有交易物品总数守恒。凭证与游戏 RNG 分开；计数/XP 使用可检查溢出的整数，报价金额不使用二进制浮点。

## P1 · 并发、断电与迁移逐步验收

1. 夹具建 A/B：五材料、固定 XP/TP/能量/报价；存数据库摘要。原版执行成功/失败/吸收/购买，对比界面、流水、operation 和档案版本。
2. 扣材前/后、抽样后、COMMIT 前、提交后回包前分别退出进程；重启重发同 key。未提交恢复原状，已提交重放原结果；outbox 补发不重复奖励。
3. 双连接竞争最后五材料、同槽装备/吸收、最后 TP、同成就和报价；仅合法顺序成功，无半扣/假确认。
4. A/B 跨世界同时锻造同种 Unique，旧主人离线；核对 owner 唯一、补偿一次、装备失效和通知补发。
5. 生产格式 v1 样本备份→迁移 v2→启动→原版重连，核对 ID/稀有度/库存/天赋依赖；保留未知物品，不按新目录顺序解释旧 id。
6. 迁移中断重跑、磁盘满、SQLITE_BUSY、损坏备份分别留失败报告；失败不开放可写服。回退同时恢复备份、规则与服务器包。

**产物/放行：** `tests/scenarios/economy/*.json`、故障报告、恢复步骤与数据差异；所有路径无负库存/重复奖励/错误所有权，原版恢复后能继续交易。

## P2 · 本域完成标准

E 项链接原版输入→服务端命令→提交→最终画面及失败回归。报告分可显示/持有/交易/模拟生效/原版实测覆盖；118花瓣/96天赋导出不等于完成。Assembler/保底/高级档等未知项列未完成。未来统一入口为 test:unit/test:wire/test:browser/test:parity/build/package；当前仅 verify:reference、inspect:client、preview:client 已实现。

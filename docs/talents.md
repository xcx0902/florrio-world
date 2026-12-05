# Talents

本实现以冻结客户端 `367f7f58cf1d58cdab9c5375804f83d84adb471f` 的 96 个有效天赋节点为准。
节点 ID、前置、单节点 TP 和 tooltip 原值来自
`reference/2026-12-04/exports/talents.jsonl`，本次导出与旧版逐字节一致。
旧版录像事件定位保存在 [`talent-operations.json`](protocol/evidence/talent-operations.json)；
新版原生 UI 的购买、退款、重置及存档验证见
[`browser-talents.json`](../reference/2026-12-04/evidence/client-update/browser-talents.json)。

## 操作和协议

原客户端长按未激活图标时递归补购前置，逐节点发送可靠请求
`client_command::buy_talent`（8），正文为 `varuint(talentId)`。
长按已激活图标时递归移除依赖它的节点，逐节点发送
`client_command::refund_talent`（39）及相同正文。
服务端仍须独立校验有效 ID、前置、余额和重复操作。
Reset 按钮发送 `client_command::reset_talents`（13），无正文，不收费，归还所有已花费 TP。
编号统一维护于 `server/wire/protocol.hpp`，JS 工具使用 `tools/client/protocol.mjs`。

旧 build 的 `Talent-Operations` 录像实测：事件 2256，23246 ms，购买 Reload 的全部九级
（32–38、72、93），一次长按共发九个请求；事件 2603，26143 ms，Reset；
事件 3319，31070 ms，补购 Health2/3 后购买 Second Chance1/2；
事件 3535，32591 ms，购买 Health4–9；事件 4127，36688 ms，购买 Petal Rotation1–5；
事件 4489，39215 ms，再次 Reset。同一可靠请求跨物理连接重发，须按逻辑序号去重。
录像未实际提交退款请求；退款命令和顺序由 WASM 静态指令确认。

Profile 的 142 字节 `progress` 是另一份状态，不能拿来装天赋。
当前账号结构使用 `profile::version`（12），在 profile 扩展中以 `profile::talents`（tag1）读取长度前缀的
14 字节天赋位图。`bits[id >> 3] & (1 << (id & 7))` 表示节点是否激活。
扩展标签是增量编码：`wire = (tag - previousTag) xor 1`，初始 `previousTag=0`；
终止值恒为1。例如天赋 tag1：`0,14,<14bytes>`；紧接 Gallery tag2：
`0,<length>,<gallery>`；最后 `1`。通过原生投影更新原界面，不能新增画面。

游戏内玩家还需要单独投影 `entity_field::talents`（25）：14字节原始位图，不带长度前缀。
原生花瓣栏读取其中 Loadout 位7–11决定5–10组栏位；
仅更新账号profile会刷新菜单，却不会增加游戏内栏位。

## 当前效果

| 天赋 | 冻结客户端效果 |
| --- | --- |
| Loadout | 五级依次开放第6–10组主/备用花瓣槽 |
| Health | 九级基础血量倍率1.30、1.69、2.20、2.86、3.71、4.83、6.27、8.16、10.60；倍率的tooltip按两位小数显示，原界面逐级乘1.3 |
| Sharp Edges | 每个激活节点逐级乘1.38；八级，原客户端f4848的身体伤害显示以此计算 |
| Body Toxicity | 接触附加0.6倍身体伤害，作为持续1秒的毒伤 |
| Reload | 冷却倍率0.9、0.81、0.729、0.6561、0.52488、0.419904、0.3359232、0.26873856、0.188116992；换瓣最低冷却2、1.5、1、0.5、0秒 |
| Petal Rotation | 五级2.5→3.1→3.7→4.3→4.9→5.5 rad/s |
| Petal Health | 前八级逐级×1.15，Eternal再×1.3225；WASM tooltip保留f32的细微舍入 |
| Medic | 前八级逐级×1.15，Eternal再×1.3225；作用于自己花瓣给自身或队友的治疗 |
| Summoner | 召唤物血量按Medic相同倍率增加 |
| Reach | 每级攻击半径+50，共三级；需要Unusual Loadout |
| Antennae | 视野累计+25%、+50%、+100%；需要Common Loadout；视角field90分别为0.8、2/3、0.5 |
| Magnetism | 活着时拾取半径+1000；需要Legendary Loadout |
| Second Chance | 致死伤害触发0.3秒免死/60秒冷却；二级1.5秒/30秒；需要Rare Health；effect字段50的bit5（0x20）驱动原客户端黄色血条 |
| Luck | 九级节点分别+0.10、0.15、0.20、0.25、0.30、0.35、0.40、0.45、0.50；影响附近刷怪难度与Dice暴击概率 |
| Poison | 九个节点各+6.25%毒伤；Rare的七个节点为分叉，不能错误地当成顺序链 |
| Concentrated Poison | DPS×1.2，时长÷1.2，总毒伤不变；前置为poison6 |
| Duplicator | Legendary/Ultra为已有至少两个粒子的花瓣各加一个副本；Super为首槽可堆叠花瓣额外加副本，暂不作用Eternal/Unique；Eternal解除该稀有度限制 |

最终运行数值应采用WASM提取原值；上表为便于核对的说明。
Second Chance黄条字段以当前构建消费者为准：f1434将field50写入entity+92效果组件的u16，
f1238拷贝到health draw-state+25，f1456读取bit5并插值血条颜色。
此前“health flags位0控制黄条”的解释有误；Sewers主角field13在整段首次活动窗口保持3，
而effect50按32→0、37→5切换，激活位须与其他效果位组合。
窗口内health11=1是归一化血量byte，不能据此推断精确1HP。
函数行号、原始帧及约1.5秒的两次窗口见
[`Sewers原生显示证据`](protocol/sewers-native-display.md#second-chance黄色血条存活和冷却)。
英文当前wiki也提供操作说明；其中Health第一行误写25%，但冻结tooltip及原界面计算为30%，采用WASM。
Sharp Edges英文wiki称各节点相加，但冻结客户端f4848逐节点乘1.38，采用WASM。
Crafting、Talented Crafting、Salvaging、Rigid Body、Quick Hands均处于wiki的Removed章节，
当前96节点导出不存在这些节点；不能因旧翻译残留而重新加入。

TP来自等级：`level + floor(level/5) + 8*floor(level/10) - 1`。
等级1为0TP，每逢5尾等级增加2TP，0尾增加10TP，其余等级增加1TP。
WASM采用等价式`level + 9*floor(level/10) + floor((level+5)/10) - 1`。
当前冻结客户端的经验等级最多200级，即399TP；wiki提及311级620TP，不能覆盖此构建的上限。
天赋只花TP；Reset不扣经验、不降级。

天赋节点按账号存入SQLite，购买、退款、Reset与可靠请求去重记录在同一事务中提交；
重连和刷新均投影同一14字节原生位图。Loadout每级同步增加主槽与备用槽，
备用槽按新的主槽数重新编号，保留相同栏位的装备；缩减时超出范围的栏位清空，花瓣仍在库存。

等级基础血量与身体伤害以`player-level-stats.json`的WASM提取值为准：
等级1为200血量/25身体伤害，55级达到11634血量/1454.236565422356身体伤害，
之后基础属性保持不变。Health先对天赋的100点系数取整，再乘等级成长并最终取整，
不能直接对已经取整的基础血量相乘。
提取证据见[`player-level-stats.json`](../reference/2026-12-04/evidence/player-level-stats.json)，
可用`node tools/client/extract-level-stats.mjs --check`核对生成物与当前冻结WASM一致。

Luck运行效果按当前英文wiki的[`Luck (attribute)`](../reference/wiki/en/petals/Luck_(attribute).md)
和[`Dice`](../reference/wiki/en/petals/Dice.md)：3000半径内玩家的合计Luck用于
`difficulty += log(1 + sum(1 + playerLuck)) / log(1.3)`；每名玩家的基础1只影响刷怪。
Dice暴击率为`0.05 + 0.04 * playerLuck`，暴击伤害35倍，基础刷怪Luck不计入暴击率。

## 证据边界

录像长按时间和具体动画见 `data/local/recording/Talent-Operations/canvas/`，第二段开始于
相对2313 ms、第三段开始于32586.7 ms。录像显示原界面在Reset后回到167TP、基础血量约11.6k，
Health Eternal后约123k。不同连接晚到的快照不能按接收先后当作单一世界状态。
等级基础血量/身体伤害由独立的 `client.wasm` 提取物负责，本说明不以wiki公式替代二进制数据。

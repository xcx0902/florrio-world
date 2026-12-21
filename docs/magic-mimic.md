# Magic 与 Mimic 机理核对

数值优先使用 `reference/52618cae/exports/petals.jsonl` 经 catalog 解析后的属性；机理使用
`reference/wiki/en/petals/`、`reference/wiki/en/mechanics/Mana.md`，中文
`reference/wiki/zh/petals/` 与 `reference/wiki/zh/mechanics/魔法.md` 补充。排除历史机制。

| 花瓣 | 当前结算 |
| --- | --- |
| Orb | 1.5 秒后补充缺少的法力，Common 每次至多 8.25；满蓝时保留。消耗后回充 2.5 秒，轨道固定使用防御半径。 |
| Magic Leaf | 存活时每秒恢复法力，破坏后暂停；Common 精确值为 2.55/s，容量 57.75。 |
| Magic Cactus | Common 增加 115.5 容量，不生成法力；换装仅夹取超过新容量的余额。 |
| Magic Stinger | 生成和每次重生支付 Common 10，随品质翻倍；单颗、1 耐久、回充 1 秒。 |
| Blueberries | 每颗生成支付 Common 1.2；数量包含 Duplicator。每颗造成 Common 30 闪电伤害，保留耐久、连续命中且不连锁；发射时不重复扣蓝。 |
| Magic Missile | 生成支付 Common 5.4；0.2 秒激活，起射辅助瞄准，飞行不追踪；未发射伤害为完整伤害的 1/5。 |
| Magic Cotton | 无可碰撞耐久，吸收伤害不破坏；Common 每点法力抵消 0.5 伤害，随品质乘 1.5。余额不足时透出余伤，与 Cotton / Lotus 按槽从左到右结算，Sponge 先延期再偿付。 |
| Magic Eye | 攻击时花费当前法力的一半，乘导出 `lightning_per_mana`，最多命中 7 个目标；无目标不扣蓝，使用导出 1 秒激活间隔。 |
| Magic Stick | 每 0.5 秒尝试生成一只友方 Sandstorm，成功后按单只成本扣蓝；Common 20，召唤物 30 生命/伤害，各品质乘 3，寿命 20 秒。 |
| Magic Bubble | 生成支付 Common 5；无碰撞、不可叠加，防御时沿实际移动方向推动花；存在 Moon 时改为只推动 Moon。 |

主要 wiki 页面为 `Mana_Orb.md`、`Blueberries.md`、`*_ -_Magic.md` 对应页面及 `Mimic.md`。
Magic Stick 英文上限为 15，中文为 10，按优先级采用英文。英文没有明确上限属于单个花瓣还是玩家，
当前按每名玩家 15 只实现。0.5 秒连续召唤间隔沿用导出 activation time。
Orb / Magic Leaf 的 `base_max_mana` 多来源相加沿用现有实现；wiki 未明确是相加还是取最大值。
这两项仍属于本地解释。

Blueberries 英文正文的 Ultra 96 与同页表格和原件的 76.8 不一致，采用原件。
未发射的 Blueberries 使用英文页所述的单颗弹体伤害；中文页将其列为 1/5 伤害的说法不再额外叠加。
Magic Eye 正文的 2 秒与原件 1 秒不一致，采用原件。未引入 Magic Stick 已移除的维护费用，
也未使用 Magic Cotton 历史上的耐久/生成成本版本。

## 掉落

每个私有掉落领取者独立使用主槽 Orb 的最高品质，Orb 暂时破坏/回充不影响转换资格。
中文魔法页明确限定“稀有度小于或等于魔法球”，因此超过 Orb 品质的档位保留普通版本，
不降级、不把更高品质的概率转移到 Orb 品质。

| 普通版本 | 魔法版本 |
| --- | --- |
| Rose | Orb |
| Peas / Grapes | Blueberries |
| Cotton | Magic Cotton |
| Stinger / Blood Stinger | Magic Stinger |
| Leaf / Golden Leaf / Dead Leaf | Magic Leaf |
| Cactus | Magic Cactus |
| Third Eye | Magic Eye |
| Missile / Mecha Missile | Magic Missile |
| Mysterious Stick | Magic Stick |
| Bubble | Magic Bubble |

Orb 达到魔法版本最低掉落品质后，在不高于 Orb 的各档使用魔法版本自己的 `droppable`，
其余档使用普通版本，随后沿用原客户端阈值/权重公式计算整张分布。不能先抽取普通花瓣再改类型，
因为低档 Golden Leafbug、Mecha Wasp、Diver Ant 的普通版本可能不可掉落，魔法版本仍可掉落。
Magic Leaf / Missile 最低 Unusual，Stick 最低 Epic，Eye 最低 Mythic，其他最低 Common；
最高均为 Ultra。Magic Firefly 的直接 Orb 掉落不受装备门槛限制。

## Mimic

仅复制直接左邻主槽，最左回绕到最后一个已解锁主槽；不跳过空槽，不能复制 Mimic 或 Corruption。
保留库存/装备中的 Mimic 类型，世界实体使用被复制类型和 Mimic 自身品质，完整加载耐久、伤害、
治疗、回充、特殊能力及耗蓝。原客户端继续负责装备栏图标与描述变化。

换装会重新解析相邻来源，未改变的装备不重置实体、耐久或计时；改变来源重新进入复制花瓣的换装回充。
不可叠加类型的同品质实体优先于 Mimic，更高品质 Mimic 则禁用实体。
Duplicator 按被复制类型、Mimic 品质和所在槽生效。Mjolnir 与 Fragment 共用 ID 94，
因此非 Unique Mimic 自动使用相应品质的 Fragment 属性和原生图像。

## Pollen、Rose 与 Dahlia

依据 `reference/wiki/en/petals/{Pollen,Rose,Dahlia}.md`，并与中文花粉、玫瑰、大丽花页面核对：

- Pollen 与 Light 一样，逐颗占用独立的等间距轨道位置，取消小簇偏移和敌人吸引。
  出生激活等待 0.5 秒；攻击或防御时原花瓣落地，保持位置 5 秒，可攻击怪物并拦截敌方弹体。
  落地立即开始 2 秒回充，新的轨道花瓣可与地面旧花瓣共存。
- Pollen 放置点使用当前姿态的基础轨道目标；wiki 未明确给出放置位置的精确运动算法，
  因此该位置选择属于本地实现。
- Rose / Dahlia 保留导出的 1.5 秒激活等待、逐颗治疗与回充，不随攻击向外伸展。
  寻向改用现有轨道弹簧，并检查沿运动路径是否进入吸收范围，避免满速移动时追不上或穿过花朵。
- 优先治疗受伤的使用者；没有自疗需求时可治疗附近花朵。满血目标与本 tick 已排队的治疗均纳入判断，
  多余治疗花瓣回到轨道。Hel、Rift 与 Corruption 禁止的共享治疗不会生效。

## 三种 Missile

依据 `reference/wiki/en/petals/{Missile,Missile_-_Magic,Missile_-_Mecha}.md`
与 `reference/wiki/zh/petals/{导弹,魔法导弹,机械导弹}.md`：

| 项目 | 当前结算 |
| --- | --- |
| 发射 | 从花朵到花瓣的实际径向起射，保留同一实体及剩余耐久；攻击且未防御时触发，发射即开始回充。 |
| 普通 / Magic | 在起射方向的有效扇区内选取最近目标，完成一次辅助瞄准，此后直线飞行。Magic 按生成次数付费，无普通回充等待，激活等待 0.2 秒。 |
| Mecha | 不使用普通起射辅助瞄准；只有主槽中已解锁、启用且品质不低于导弹的 Mecha Antennae 才开启追踪。飞行途中移除或禁用控制器立即停止追踪。 |
| 伤害 / 耐久 | 未发射伤害为完整值的 20%。发射后仍以剩余耐久比例计算伤害，碰撞交换耐久，对怪物沿用每 tick 至多 10 次接触；不再命中一次就无条件删除。 |
| 原生显示 | 发射后由原生花瓣 renderer 在 layer 14 绘制，保留 owner 关联；field 17 的 bit 0 控制 Mecha 追踪标记。 |

速度与最长寿命仍为本地参数：普通 / Magic 为 520、1.8 秒，Mecha 为 480、2 秒；
起射辅助瞄准范围 340、半角 0.85 rad，Mecha 搜索范围 520。wiki 确认 Mecha 更慢及追踪门控，
没有给出这些精确常量，不能将其视为原服已解码数值。

## 原客户端法力条

使用原件 `player` component 2 的 field 11（`B`），对应 component 偏移 32。
原件 SHA-256 为 `049ab99c570f9209b7b4ebfdd3f772c05751bebf1ab0fb78618e40c376262f42`。
静态证据来自 REA `ev_aed4149e93546e02b726159be70036f5d5b7382aa3af8838f47226d8a71048d2`，
完整结果保存在 `reports/local/client-update-52618cae/wasm-inspection.json`。

- f1568 在 field 11 分支把字节写入 player+32。
- f1247（函数内第 937–944 行）将其除以 255，写入临时 health appearance+28，
  此偏移属于绘制结构，不是持久 health component。
- f1554（45–54、355–400 行）依据该比例绘制 RGB 66/227/245 的蓝色条。
- field 9 是另一种全屏效果强度，不是法力。

服务器在完整投影和变化时发送归一化字节：无容量为 0，有容量时为 1–255，保留空蓝条可见性。
转图保留当前法力并夹取到新容量，死亡清除旧生命的池。

## 原客户端验收

用 `node tools/client/browser-test.mjs --case magic-petals --output reports/local/magic-petals` 复跑。
测试通过正常 hello / Ready 流程进入原客户端，以真实鼠标输入触发行为，只读观察内存和画布像素。
装备种子使用隔离的临时数据库，手动时钟只属于开发宿主。

此前的浏览器验收观察到：

- 玩家 component+32 收到正法力比例，花朵下方检测到原生 RGB 66/227/245 像素并保存截图。
- Pollen 原实体落地，位置保持不变；原生场景从 3 颗变为旧地面与新轨道共存的 6 颗，
  旧花瓣到期后回到 3 颗。
- 普通、Mecha 与 Magic Missile 均以原 handle 切换到 layer 14，Mecha flag 从 0 变为 1，
  Magic Missile 使用原生青色 renderer；无法支付费用的 Ultra Mimic 不会免费生成导弹，
  装备栏仍保持 Mimic 身份。

历史结果与截图保留原名：`reports/local/magic-petals-browser-final/report.json`、
同目录 `W2-magic-petals-state.json` 及相邻 PNG。核心行为另由 `world_magic_mimic`、
完整/增量投影由 `world_world_session` 回归覆盖。

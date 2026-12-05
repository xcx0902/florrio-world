# Sewers：原生显示、装备范围与生命周期证据

此报告只使用 `data/local/recording/Sewers`、当前 client.wasm 提取物和本地英文 wiki。玩法与参数补充见 `sewers-mobs.md`、`sewers-petals.md`，运动拟合见 `../recording/evidence/sewers-physics.json`；电击颜色、Second Chance底部状态和毒伤震屏的Sewers-Battery交叉核对见 `sewers-native-feedback.md`。所有状态和特效由原 client 的现有字段与命令绘制。

## 来源、时间与覆盖边界

- client build：`367f7f58cf1d58cdab9c5375804f83d84adb471f`。
- `events.ndjson` SHA-256：`b31b50f411d719e37f89feaef3bf794ed17fb78b0f9e397352fa9499661a5f0b`。
- 原版 WAT：`reference/2026-12-04/evidence/client-update/new.wat.gz`。下面的模块行号以该 gzip 解压后的完整 WAT 为准；function-local 行号从 `(func` 为第1行。
- 原版字段分支定位：同目录 `agent-wire-world-fields.json`；花瓣和天赋导出：`reference/2026-12-04/exports/{petals,talents}.jsonl`。
- 数字、原始 record hex、native WAT 短摘录和装备范围见 `evidence/sewers-native-display.json`。它不包含认证帧。
- `tools/recording/sewers_wire_audit.py` 可复现已知字段与命令的有界解码。未知 full 布局和未知命令长度都会停止当前路径，不能把输出称为完整世界重放。

录像开头还有 Garden，socket `.32`–`.36` 与后来的 Sewers `.38`–`.42` 有重叠 epoch/tick。只按 epoch/tick 合并会把不同地图和角色混在一起。本报告的 Sewers 部分为 **96,361 张 world snapshot**：`.38` 19,433张、`.39` 19,357张、`.40` 19,256张、`.41` 19,188张、`.42` 19,127张。五个物理 socket 各拿部分 tick，单独取 `.38` 会漏短暂状态。

时间间隔优先读原生 singleton32776 的 field85 毫秒时钟。`relativeMs` 是浏览器接收/记录时间，跨socket会乱序；tick也不能在整段录像中机械地除以30。下表中 sequence 是录制文件序号，不是逻辑时间排序。

## Second Chance：黄色血条、存活和冷却

**激活显示走 field50 的 bit5 (`0x20`)，不是 field13 的 bit0。** 当前原版存在完整消费者链：

1. f1434 的 field50 分支（local38790–38881）调用 f902，写入 entity+92 的效果组件+12，类型u16le。
2. f1238 local53–60（模块362952–362959）把该u16拷贝到 health draw-state+25。
3. f1456 local1043–1092（模块523709–523758）读取 draw-state+25 的bit5，插值到绘制状态+16。
4. f1456 local1685起（模块524351起）用这个插值把血条从 RGB `(117,221,52)` 混到 `(245,255,101)`。因此短暂黄条和渐变由原client完成。

容易混淆的黄色分支在 f6475/f6397/f6364：它们读取entity+96→+14&1。+96由f1217安装，field57/58更新其mob descriptor/flags；这是mob显示状态，不是flower Second Chance。不能拿旧build中的同号函数或health flags注释解释它。

同一主角flower51941168的两个真实窗口：

| 证据 | tick | sequence/socket | fields | 原生时钟间隔 |
| --- | ---: | --- | --- | ---: |
| 第一次HP到最低可见byte | 3680877 | 13526/.40 | health11=1 | — |
| 第一次活动 | 3680878 | 13523/.41 | health11=1，effect50=32；label54 variant2/value68 | — |
| 第一次结束 | 3680924 | 13803/.42 | health11=24，effect50=0；label改value84 | 从HP最低到结束1.500702s |
| 最后一次触发前 | 3691475 | 64643/.38 | health11=1，effect50=5 | — |
| 最后一次活动 | 3691476 | 64595/.39 | health11=1，effect50=37=5+32；label54 variant2/value68 | — |
| 最后活动tick | 3691517 | 多socket合并 | bit5仍保持 | — |
| 最后一次结束 | 3691518 | 64847/.41 | health11=43，effect50=5；label改value84 | 从首次bit5到结束1.536486s |
| 随后死亡 | 3691536 | 64911/.39 | health11=0，layer27=6，effect50=1 | — |

录像518.0秒的顶部血条为黄，519.2秒已恢复绿，519.7秒死亡。约1.5秒的窗口、致死时HP止于最低值、随后可接受治疗、结束后又会死亡，与当前原版导出及英文 `Talents_-_Second_Chance.md` 的Mythic规则一致：1.5秒临时保护、30秒冷却；Legendary为0.3秒/60秒。health11=1是归一化血量byte，不能称为精确1HP。

field54的variant2/value68不应叫“Talisman”：这里与petal id有命名空间冲突。`exports/talents.jsonl`第54行是id68/`second_chance1`/[0.3,60]，第70行是id84/`second_chance2`/[1.5,30]。活动出现68、冷却出现84的样本必须原样记录，不宜按图标id直接判定活动rarity。Talisman只有被动物理闪避，没有上述HP最低值和1.5秒保护窗口。

同一flower的health flags field13在入场seq7049/t3679449变为3，整个首次活动窗口没有变化，到死后seq65184/t3691587才变2。因此field13低位不能作为Second Chance激活信号；其更完整语义仍需独立恢复。效果bit应与其他effect50位做OR组合：毒/受击时37→5，不能把激活/结束一律写32→0覆盖其他效果。

英文wiki还明确：出生时有类似保护且不启动冷却，Hel为例外；Sponge换出释放的欠伤可被Second Chance保护吞掉。这里的fatal保护并非无条件把health恢复成满血，录像活动期的回血来自独立治疗机制。

## 原生 Miss / Evade 和 Battery 闪电

f1969的cmd99固定为 `u32 victimHandle + u8 kind + f32 amount`。

| kind | 原生文本 | Sewers正例 |
| --- | --- | --- |
| 4 | `Miss` | seq9659/.38/t3680033，victim46868362（Rare Fly），amount0 |
| 5 | `Evade` | seq15679/.38/t3681325，victim51941168，amount0 |

原版i18n分支可核对：f1969模块777675附近读取 `UI/Damage/Miss`（data ptr70687/len14）；模块777821附近读取 `UI/Damage/Evade`（ptr95042/len15）。amount0不能作为“不显示”的条件。它们是受击目标的反馈，不应借攻击者句柄显示，也不应合用同一个枚举值。

本次有界命令读取共154,902条cmd99：kind0为80,148、kind2为11,620、kind4为52,019、kind5为11,115。数字有多socket/累计命令重复，不能拿这些数量直接估计Fly/Talisman实际闪避概率。kind3没有在已解析尾部中出现也不能证明游戏不使用它。

cmd75为四个f32：`source.x, source.y, target.x, target.y`，原client绘制闪电。本次读到2,504条。seq13791/.38/t3680930在offset1862的source=`[24060.984375,34234.76171875]`，与同帧主角field29/31中心逐位相同；最近Battery49064306距20.574。该批16条弧有重复/多次触发、后续mob到mob跳段，不能简单把包里的第一条当作本次主角的第一击，或据包顺序重建完整因果链。可确认至少此初段从花朵中心出发，后续使用上一被击目标的位置。

## Totem/Sponge上方数字的实体归属

数字在loadout slot实体，**不在物理petal实体**。field1为varuint，0隐藏，正数n显示n−1。f2385 local2236起（模块1038801–1038835）读取slot-state+12，跳过0，减1后写icon的counter。field6是按索引更新的物理petal句柄数组。

因此应按当前时刻field6链接确认slot内容，同一个slot句柄可能先装Root再装Totem。slot7199320在t3679519链接Root5529695（65M），其0→1→2是Root层数；后来t3680890/seq13601链接Totem49481956（105M），此时field1=1/2/3/5/14分别显示0/1/2/4/13，才是Totem层数。把最早slot描述永久附着在句柄上会污染分析。

主角Sponge slot46608100于seq15113/.41/t3681208发field1=414（显示413），seq15124/t3681210发458（显示457），之后逐渐下降。欠伤线性偿付与Totem的独立到期层数详见 `sewers-petals.md` 及其原始counter证据。counter只有整数，无法仅据它确定内部小数取整。

## 所有mob的图层、Silverfish装载Garbage

严格排除开头Garden并按完整descriptor统计，Sewers出现6种mob、6,136个不同 `(epoch,handle)`，重发full不是新mob。

| mob/id | 观测rarity | 不同handle | 活体layer |
| --- | --- | ---: | ---: |
| Spider21 | Common–Ultra | 690 | 12 |
| Fly42 | Common–Ultra | 2,439 | 12 |
| Roach52 | Common–Ultra | 920 | 12 |
| Moth53 | Common–Mythic | 1,006 | 12 |
| Silverfish80 | Common–Ultra | 320 | 12 |
| Garbage81 | Common–Ultra | 761 | 9 |

所有这些full样本的活体style.flags为0；消失动画样本为1。field27是layer，field28是render flags，不应混作同一枚举。Garbage的较低layer允许Silverfish/其他mob在它上方绘制。

seq64143/.38/t3691390的Garbage43465623（Legendary、radius120）出现field29=210、31=0、44=48538869，source是Silverfish48538869（radius90）。这是原生attachment：local offset长度正好是两半径之和；Garbage通过source旋转显示到外侧。不能继续把它当静止世界位置，不能只改Garbage angle而不建立field44链接。装载、旋转与降速参数见mob报告。

## 主角实际用过的花瓣范围

通过view field67定位主角的9条生命，用flower owner和active装备field22的槽1–10交叉核实，共 **23种花瓣、24种type/rarity组合**（Sponge两种rarity）：

Light2U、Faster12M、Bubble13M、Antennae17U、Leaf22U、Sand26U、Sponge40M/U、Powder47M、Basil49M、Poo52U、Bulb55U、Rubber62L、Bur64M、Root65M、Talisman68U、Battery69M、Disc72M、Nazar92L、Cog98U、Totem105M、Triangle106U、Dust111U、Lentil113M。

Reserve槽11–20还出现Mythic/Ultra Yucca、Ultra Magnet、Ultra Ant Egg、Ultra Shovel、Mythic Magic Leaf、Legendary Magic Bubble、Mythic Bandage；本次active字段未确认使用它们，不能把下排图标当作实战使用证据。也不能把其他玩家owner的petal归到主角。

Dust是特别短暂的样本：seq12740/t3680703装备Ultra Dust，t3680724就完整切换下一套，五socket合起来也只有很短窗口。只看 `.38` 或只读physical full census会漏掉Dust；仅凭此窗口无法可靠拟合它的完整攻击弧轨迹。

## 进入、死亡、离开和abandon的显示

- playing状态由view-follow67、花朵health/layer、相机和原生client的菜单状态共同决定，不应只用“连接上/有实体”代替。
- seq64911/.39/t3691536主角health11=0，layer27=6。相同帧view48344378 field65=`variant2/value0`，视频显示“被Poison摧毁”。f1434 field65 local40823–40830调用f1963；其variant2读varuint后截u8，不能把它误解成mob descriptor。
- 519.7秒死亡面板出现时，主角仍带着装饰花瓣；520.5秒仍然显示，死亡不会取消Antennae/Disc等穿戴外观。不能因physical petals撤下而顺手清花朵装饰状态。
- 521.7秒原生圆形过渡收回地图和死亡面板；522.3秒Ready菜单；523.4秒Loading。seq65258/.38/t3691610的view field63=4、67=0，对应退出到菜单。
- 入场/死亡/退出/abandon应复用原生过渡和菜单；abandon属于用户明确结束当前生命，与暂时断开物理socket不同。此次Poison死亡片段直接证明死亡与退出的外观时序；它不能单独确定所有退出原因的服务器处理延时。

## 工具行为与复核方式

`sewers_wire_audit.py` 的额外字段来自当前f1434/f1967而不是按字节猜长度：6/36为嵌套索引句柄数组；54为可选label数组（variant0/1 descriptor，2为u8截断varuint，3为u32 varuint，后跟格式byte和zigzag整数）；65支持当前原生special死亡源。command22/24/55由f1969分别在模块747361、754150、756569附近调用f970读取长度，作为不透明blob跳过。

工具先读取已知full schema，按entity块起点/full结束位置建立边界，再连续读稀疏记录并检查下一header；未知布局停止该路径，不扫描任意header把float或string当记录。full扫描自身仍是候选发现，报告保留这个限制。受影响的短样本使用精确句柄、完整标签终止符和下一header复核，并保存raw hex。

可运行：

```sh
python3 -m tools.recording.sewers_wire_audit data/local/recording/Sewers \
  --connection page:28257.38 --connection page:28257.39 \
  --connection page:28257.40 --connection page:28257.41 \
  --connection page:28257.42 --output /tmp/sewers-native-display.json
```

输出含native命令、完整full候选、flower/view/slot状态以及停止诊断。它刻意不猜unknown command的长度，也不从认证区域扫描实体。命令数量是已解析尾部的覆盖数，未知前置命令可能遮住后续事件。

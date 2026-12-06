# Sewers / Sewers-Battery：伤害反馈与 Second Chance 状态补充

此报告补充 `sewers-native-display.md`，核对电击数字颜色、Second Chance 底部图标、主角受伤数字和持续中毒的受击反馈。全部使用原 client 的既有字段和命令，没有新增客户端画面。

证据为当前 build `367f7f58cf1d58cdab9c5375804f83d84adb471f` 的原始 WAT、两段视频和 websocket 帧。原始字节、逐帧时钟、命令尾完整性与统计保存于 `evidence/sewers-native-feedback.json`；可复现读取器为 `tools/recording/audit/sewers_feedback.py`。

| 录像 | events.ndjson SHA-256 | 本报告选择范围 |
| --- | --- | --- |
| Sewers | `b31b50f411d719e37f89feaef3bf794ed17fb78b0f9e397352fa9499661a5f0b` | sockets page:28257.38–42，epoch1，96,290张 snapshot |
| Sewers-Battery | `01a6c5f760b4b1a6fe07fbee7c6587971eab30d166fe5d5816914452c620b2ad` | sockets page:68090.58/.59/.61/.62/.63，epoch1，7,956张 snapshot |

主角句柄来自 view-follow：Sewers为原报告列出的9条生命；Sewers-Battery为view51979397跟随flower50503564。Battery录像前面还有其他shard，不能把相同tick或相同epoch在整个录像中直接合并。seq8821/.59/t3954182的view field67=50503564；seq8828/.59/t3954184退出Loading状态；seq42348/.62/t3961998 follow清0。

![原视频：电伤数字、Second Chance活动和冷却图标](evidence/sewers-feedback-visual.png)

图左取Battery录像relative381.256秒（视频`bc35714e-60a6-41be-b11c-642dc1b99d21.webm`内25.35秒），2916为青蓝色，物理1392为红色；图右两块取Sewers的518.0/519.2秒。裁切保留原像素，只在图外添加证据标签。

## 电击数字由 cmd99 的 kind2 选择

f1969 local37117–37167消费cmd99的kind并选择原生颜色。数字payload固定为`u32 victimHandle, u8 kind, f32 absoluteAmount`。颜色映射如下：

| kind | 原生含义 | RGB |
| ---: | --- | --- |
| 0 | 物理伤害数字 | 255,85,85 |
| 1 | 毒伤数字 | 206,118,219 |
| 2 | 电伤数字 | 54,255,231 |
| 3 | 治疗数字 | 255,148,201 |
| 4 | Miss | 原生白色文字 |
| 5 | Evade | 原生白色文字 |

直接正例：Sewers-Battery seq15164，socket page:68090.61，epoch1/t3955651，offset775–785，cmd99 victim8904033、kind2、amount2916，原始命令hex为`6361dd87000200403645`。目标是Common Garbage（完整descriptor81、radius40）；同批后续对Fly10443689等目标也使用kind2/2916。截图的数值和颜色与该帧对应。

重建此前对所有负health-change一律调用kind0，导致闪电虽然存在，数字仍是红色。现在health-change事件保留权威`DamageKind`，Session按physical→0、poison→1、lightning→2发原生cmd99。radiation等未在此确认颜色的类别维持既有默认值，不根据名称猜颜色。kind4/5的amount0仍然保留。

## Second Chance 底部心形图标、进度与冷却

黄色血条仍由effect50 bit5控制，详见原报告；底部状态图标另走field54，单发黄色血条不能生成这个图标。

field54为16个可选label的稀疏数组。索引增量使用XOR1编码，presence0移除该项；presence1后进入f1967。Second Chance使用variant2，随后是u8截断的talent-id varuint、一个打包byte、zigzag整数0。当前Mythic实际样本在活动时使用talent68，冷却时使用talent84；这个图标id不能拿来推断实际天赋等级。

| 阶段 | 原始record | field54 index1 |
| --- | --- | --- |
| 初次活动 | seq13523/.41/t3680878，offset66 | variant2/value68/packed124/number0 |
| 最后活动 | t3680923 | variant2/value68/packed2/number0 |
| 开始显示冷却 | seq13803/.42/t3680924，offset146 | variant2/value84/packed249/number0 |

f1967 local846–867拆开打包byte：bit7为背景样式；低7位左移1作为进度，低7位127特判为255。f1434 local39083起把label数组写到entity+92效果组件的+28位置，每项20字节。f2389 local5060–5071遍历16项；local5357–5364读取进度byte/255，新widget用该值初始化；已有widget在local5369–5414平滑跟随。图标、位置、背景和进度环均由原HUD绘制。

从原生singleton32776的field85取激活tick3680877的时钟119958317.8500009ms，持续时间1500ms。对t3680878–3680924共47个连续原始label（46个活动、1个冷却），下面的生产端量化式逐项完全一致：

```text
packed = min(127, floor(clamp(remaining / duration, 0, 1) * 255) // 2)
if cooldown: packed |= 128
```

活动第一个byte124对应剩余约1.469秒；结束后使用从激活时刻起算的30秒冷却，剩余约28.499秒，量化后121|128=249。不是等活动结束再额外启动完整30秒。冷却剩余时间和活动剩余时间由WorldEntityView从权威模拟时钟提供，因此新观察者、重建baseline与跨帧delta都能取得正确图标。量化值没变时不重复发field54；冷却到期发presence0移除。死亡后仍继续显示冷却，原视频519.7/520.5秒有直接正例。

英文wiki `reference/wiki/en/talents/Talents_-_Second_Chance.md` 与当前talent导出确认Legendary为0.3秒/60秒、Mythic为1.5秒/30秒。此次录像直接确认的是Mythic；活动68/冷却84的显示组合按原样保留。

## 主角负伤不发数值字，保留 Evade 和受击反馈

只对view-follow明确确认的主角句柄统计，Sewers9条生命的已解析命令尾合计2,343条cmd58、3,638条cmd99 kind5；没有kind0/1/2/3数字。Battery主角50503564有82条cmd58，没有cmd99。不能把完整实体中的所有petalOwner都视为flower：mob导弹、Garbage装载关系也可使用该链接。

原f1969只要求cmd99目标有有效transform；它没有“flower无法显示数字”的限制。因此这是服务器的反馈投影选择，不能通过修改原客户端数字renderer处理。重建现在只对mob输出负伤数值，flower受到实际瞬间攻击仍输出cmd58，保留原生Evade和已有瞬间治疗数字路径。

上述全程否定统计有明确覆盖边界：未知长度命令（主要79）会停止该帧尾，不能称为完整全程解码，也不能仅凭此次录像否定其他场景的治疗数字。fixture保留每种停止命令的数量；统计含可靠重发及多socket重复，不能解释为实际攻击次数或闪避概率。

## 持续中毒不能把每次扣血都当作冲击

f1969的cmd58在local19956起读`u32 target + u8 amount`。local20090–20131比较目标与当前view跟随的flower；相等时写入屏幕震动时间、开启标记，并累加`amount/255`。local20132–20154又在目标renderer添加红色脉冲，最小强度0.1。因此amount0仍会闪红；不能把小于1个归一化byte的毒伤照常发58，再认为它等于“没有反馈”。

原Sewers最后死亡前，t3691518–3691536连续19个tick的主角HPbyte为：

```text
43 40 38 36 33 31 29 26 24 22 19 17 14 12 9 6 4 1 0
```

19条原始command tail均完整解码到终止序列，没有未知命令遮挡。只有t3691526（seq64885/.39，offset1527，amount1）和t3691533（seq64882/.41，offset1509，amount0）出现主角58，其余17条没有；后一个同时出现电弧与其他mob伤害。两条正例不能仅凭时间就归因为毒，它们可能含同期接触攻击；但这段足以否定“每个持续毒伤health-change都触发58”。死亡view的原生特殊原因是Poison，身体紫色由effect50 bit0表达。

重建修复为持续`DamageKind::poison`不产生cmd58，仍更新血量和毒状态；普通瞬间物理、电击受击保持既有冲击反馈。此次证据没有单独确定radiation的颜色与震屏策略，因此没有扩大到所有持续伤害类别。

## 复核

```sh
python3 -m tools.recording.audit.sewers_feedback --output /tmp/sewers-native-feedback.json
python3 -m unittest tests.recording.sewers_feedback_test tests.recording.sewers_native_display_test
```

新增原始字节测试验证47条label、连续毒伤19条尾部、Battery kind2 payload和主角统计边界。原生wire测试锁定实际kind2命令与field54 payload；session测试覆盖SC活动baseline、冷却delta、死亡保留和到期清除，以及主角瞬间受击、持续毒伤、mob紫字。独立构建目录`/tmp/florr-sewers-wire-build`中的`world_wire_test`和`world_world_session_test`均已通过。

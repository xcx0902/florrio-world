# Sewers：Fly 原生尺寸与 mob 重叠分类

2026-12-05。补充 [mob 行为报告](../protocol/sewers-mobs.md) 与
[碰撞及 Rubber 审计](sewers-collision.md)。本次修复了目录遗漏导致的 Fly、Moth、Garbage
碰撞半径错误，并只给 Fly 与其母 Garbage 增加成对的物理分离例外。
没有修改原客户端，也没有用更大的碰撞圈补偿翅膀或死亡动画。

证据与工具：

- [两段录像的几何、亲缘、死亡与全部最长重叠候选](evidence/sewers-overlap.json)，
  对应 [sewers_overlap_audit.py](../../tools/recording/sewers_overlap_audit.py)。
- [原生完整绘制链的命令与摘要](evidence/sewers-fly-native-render.json)，
  对应 [fly-render-audit.mjs](../../tools/client/fly-render-audit.mjs)。

## 1. 半径、原生身体与翅膀不是同一件事

实际目录检查发现 `tools/catalog/generate.py` 的 `MOB_RADIUS` 缺少 Fly、Moth、Garbage。
它们都回退到 Common 半径30；因此 Fly 的物理圈曾为30，而原client画出的身体为14。
单改发送给client的field8不能解决这种不一致：原 Fly 身体绘制并不按该字段常态缩放。

本次补入 Fly14、Moth15、Garbage40，并显式写出 Roach30、Silverfish30。
重新生成 `data/catalog/catalog.json` 后，模拟与wire投影采用对应实际半径。
Spider17原本正确。全量full记录的每种rarity始终只有下表一个半径，没有发现 Fly 的
随机尺寸；不能套用 Rock、Bubble、Sponge、Bush 的随机半径规则。

| mob | Common / Unusual / Rare / Epic / Legendary / Mythic / Ultra 半径 | layer |
| --- | --- | ---: |
| Spider | 17 / 20.4 / 25.5 / 32.3 / 51 / 85 / 136 | 12 |
| Fly | 14 / 16.8 / 21 / 26.6 / 42 / 70 / 112 | 12 |
| Roach | 30 / 36 / 45 / 57 / 90 / 150 / 240 | 12 |
| Moth | 15 / 18 / 22.5 / 28.5 / 45 / 75 / 未见 | 12 |
| Silverfish | 30 / 36 / 45 / 57 / 90 / 150 / 240 | 12 |
| Garbage | 40 / 48 / 60 / 76 / 120 / 200 / 320 | 9 |

这里按常用小数显示；完整float32在JSON中，例如Unusual Fly为16.80000114440918。
稀有度倍率为1、1.2、1.5、1.9、3、5、8。原生绘制表还含Super13、Eternal/Unique20，
但后几档没有在这两段录像被观察到，不能把probe结果写成录像实测。

### 实际执行原绘制链

probe使用 `reference/2026-12-04/client.wasm`，SHA-256为
`0eac9565f03db5cb53bd4efb5eeef9625d5ce96ea39e13d19e122f1ab4d31d10`。
仅在内存增加原f1450与f490的export，不改函数体；执行原global constructors，构造原
radius、transform、effect、mob组件，再调用原f1450外层、原factory与原f6385绘制函数。
结果直接取原canvas命令缓冲，不以手写的Fly图形代替原件执行。

固定rarity后，分别把radius组件的两个值改成7、14、28、70、140；五次输出逐字节相同。
每个rarity的原始命令长度与SHA-256均在JSON中。它们包括：

- 身体为 `arc(0,0,14,0,2π)`；线宽为7。
- 两翼为 `ellipse(-7,-8,12,9,+π/10)` 与 `ellipse(-7,+8,12,9,-π/10)`。
- Mythic外层矩阵为5倍，身体半径因此为70；不是把field8再乘5。

opcode解释使用同一原件 `client.js`：setTransform为6，arc为31、ellipse为32，
lineWidth为33。WAT里的 `f32.const 7; call 408` 是线宽，不能误读为身体半径7。
翅膀和描边会伸出身体圆；整个可见翼展不对应一个更大的物理圆。
f1450确有radius/50路径，但属于其他可选组件，不是本Fly的mob绘制分支。

## 2. 真实母子穿透：例外只属于对应的母 Garbage

field43是原生source handle；它不等于玩家AccountId。Fly的source可指向Garbage。
field44则是附件父链接，二者不能混用。公共root32795不能当作一只Garbage，更不能据此
把所有source32795的Fly算成兄弟。

Sewers中Mythic Fly45981513的source为Garbage48335998。两者半径分别70与200，
同包位置连续65tick处于距离小于半径和一半的状态（3704916–3704980）。其中：

| tick | 中心距离 / 半径和 | Fly HP byte / Garbage HP byte | 原事件定位 |
| --- | --- | --- | --- |
| 3704916 | 124.943 / 270 | 255 / 248 | seq132661，`.39`，offset971 / 484 |
| 3704941 | 5.514181 / 270 | 255 / 230 | seq132791，`.39`，offset559 / 307 |
| 3704980 | 133.527 / 270 | 255 / 229 | seq129484，`.38`，offset566 / 251 |

双方renderFlags为0、field44为0。3704941的Garbage记录明确含HP230与位置；这不是
用死母体坐标或携带局部坐标制造的重叠。Fly的原生source full记录在seq128475、
tick3704730、`.38`、offset994–1041。

独立Sewers-Battery中也有7个连续tick（3959030–3959036）：Epic Fly46480745与其
母Garbage53086121。tick3959035距离21.482252、半径和102.6000004，比例0.209379；
HP分别255与7、flags均0。seq30802、`.61`，Fly offset205–224，Garbage offset92–103。

反例很重要：

| 关系 | 连续贴住半径和，距离误差小于0.01 | 对应handle / source |
| --- | --- | --- |
| Sewers无关Fly与Garbage | 3691278–3691351，共74tick | Fly45981513的母体是48335998，接触的却是Garbage50467717 |
| Sewers同母兄弟Fly | 3723009–3723138，共130tick | 46770114与48473229，母体46380258 |
| Battery无关Fly与Garbage | 3955742–3955752，共11tick | Fly51945789的source10573933，另一只Garbage54300220 |
| Battery同母兄弟Fly | 3958814–3958831，共18tick | 33378087与46314509，母体51188672 |

因此当前仅在 `mob_brains_[fly].summoner == garbage.id` 且物种确为Fly/Garbage时跳过
物理分离，双向pair均适用。没有把两只wild mob的空owner视为“同阵营即可互穿”，也没有
给所有兄弟添加例外。接触伤害仍由既有敌我判断决定，不由这条几何例外代替。

## 3. 附件局部坐标、死亡动画与新生同位

Silverfish携带的Garbage通过field44链接载体；x/y为局部坐标，例如Legendary的
`(210,0)`恰为Silverfish90+Garbage120。应先转成
`carrier.position + carrier.facing × (rCarrier+rGarbage)`，才可与世界实体算距离。
本审计把field44非零的对象排除在普通world pair统计之外。Garbage在layer9、Silverfish
在12，表示前后绘制顺序，不能把它们当成物理阵营或据此推导可互穿。

死亡则检查health0与renderFlags bit0，不能只看对象是否仍有位置更新。原f2598的死亡
过渡在约150ms内淡出，并从1倍放到2倍；这个额外视觉半径不代表活体碰撞圈。
Garbage死亡还可能在同一个中心生成新Fly，例如：

| 录像 / tick | 新Fly / 死Garbage | 原事件与状态 |
| --- | --- | --- |
| Sewers /3682820 | 47948471 /40880094 | seq22896、`.38`；Fly full offset494–541为HP255/flags0，Garbage offset979–999为HP0/flags1 |
| Battery /3956038 | 57121249 /54533509 | seq17006、`.59`；Fly full offset294–341为HP255/flags0，Garbage offset357–385为HP0/flags1 |

这些同位实例不是“活母体可穿透”的证明，也不支持让全部新生实体长期忽略碰撞。
它们与上一节的双方存活、持续穿中心证据分开保存。

## 4. 全量审计仍有未解重叠，不能据此改成普遍穿透

主Sewers shard使用`.38`–`.42`，共96361个world包；Battery主shard为
`.58/.59/.61/.62/.63`，共8055个。按epoch/tick合并属性，但一个距离样本要求双方在
**同一个包**明确更新位置。先前坐标不拿来冒充同tick位置；静止对象未发位置的接触因此
可能不在统计内。每个observer的delete只移除自身，最后一个observer离开才清实体状态。

条件样本限定距离≤1.1倍半径和。Sewers共872168个near pair样本，其中177332个
距半径和小于0.01。母子之外仍有1617个距离低于半径和一半的候选，不能忽略。
Battery有5637个near pair样本、2160个贴边样本；该段低于一半的9个样本全为母子。
这不是全世界完整碰撞事件总数，也不是某个过滤规则的错误率。

JSON保留了每个关系的最长连续段，包括以下全部非母子deep-overlap类别：

| 关系 | 最长段tick | 连续tick数 | 该段最小距离/半径和 |
| --- | --- | ---: | ---: |
| Fly–Garbage | 3704021–3704032 | 12 | .336618 |
| Fly–Moth | 3704929–3704940 | 12 | .254000 |
| Fly–Roach | 3704069–3704073 | 5 | .351229 |
| Fly–Silverfish | 3704074–3704075 | 2 | .424251 |
| Fly，未确认同母 | 3704935–3704943 | 9 | .137551 |
| Fly，同母 | 3760382–3760397 | 16 | .386612 |
| Moth–Garbage | 3743792 | 1 | .454447 |
| Moth–Moth | 3745683–3745688 | 6 | .359461 |
| Moth–Silverfish | 3704086 | 1 | .455158 |
| Roach–Garbage | 3719650–3719652 | 3 | .485360 |
| Roach–Moth | 3703988–3703990 | 3 | .303319 |
| Roach–Roach | 3704111–3704114 | 4 | .425967 |
| Spider–Fly | 3745134–3745152 | 19 | .265397 |
| Spider–Garbage | 3719581–3719586 | 6 | .305356 |
| Spider–Moth | 3773333–3773335 | 3 | .332808 |
| Spider–Roach | 3725035–3725040 | 6 | .425160 |
| Spider–Silverfish | 3760481–3760485 | 5 | .388258 |
| Spider–Spider | 3760449–3760457 | 9 | .415840 |

例如Fly兄弟49196746/49513394在3760393的明确同包坐标给出32.475距离，半径和84。
seq386126、`.41`、offset1354/178；49196746的HP0/flags1死亡更新直到3760403才出现，
不能把这个候选直接解释为已知的死亡动画。Spider44319231/Fly47260876在3745147的
同包距离比例为.265397，seq320487、`.40`、offset562/290；其HP继承自更早更新，完整
状态仍有解析边界限制。二者都保留为未解，未据此新增Fly兄弟或Spider/Fly穿透规则。

已知的一类假阳性是未知full挡住顺序解析，漏掉其后的死亡sparse：例如seq39899、
tick3686461，Fly52013612的offset751–774明确含HP0/flags1，而后继handle是petal。
若额外要求后继也必须是已知mob，就会漏掉这条真实死亡行，并把尸体误当活体。
新工具补救只扫描已由full确立的mob handle，限制为已知scalar字段、有限坐标、互不重叠
记录和合法后继边界；这类起点仍标为
`known-full-handle-scalar-candidate-with-following-boundary`，不冒充顺序走到的边界。

未知长度仍可能遮住状态；原件没有发送碰撞前速度、所有内部过滤和模拟阶段。
逐offset核验能确认引用字段确实在原包，不证明所有继承属性都没有漏更新。
短时多体挤压、出生阶段、未恢复组件与死亡/移除阶段都还需要逐例隔离；没有把这些可能性
任意挑一项当成上述18类的已知原因。

## 5. 当前实现中的固定体与执行阶段

`resolve_body_collisions`先排除死亡、非正HP/半径、出生当tick孵化等对象，再按有效owner、
health-owner family、附件source及明确的母子例外过滤。普通Garbage的stationary AI不等于
物理固定；它仍可被其他实体推移。被携带Garbage则是固定附件，移动由载体决定。
Rock、Cactus、Sponge、Ant Hole、immovable行为、地图对象等已有各自固定规则。

当前重建冻结广相候选，按slot次序每pair处理一次；后续pair的位置纠正可把先前pair
重新挤入，且没有迭代回扫。当前step中mob移动先于contacts，contacts后再结算健康与
死亡。这可以解释为何不能把单个重叠端点直接当作“完全不碰撞”；但原录像尚未唯一确定
原服执行顺序，也不能用此笼统解释全部深重叠。

半径平方质量、float32接触准入、双精度响应与Rubber速度冲量公式本次保持不变；
参数支持和未识别项见[独立碰撞报告](sewers-collision.md)。未参考layer给物理规则分组。

## 验证与复现

```sh
python3 tools/recording/sewers_overlap_audit.py --verify-raw
node tools/client/fly-render-audit.mjs /tmp/sewers-fly-native-render.json
python3 tools/catalog/generate.py --check --self-test
ctest --test-dir build/world/native -R '^world_sewers_behavior$' --output-on-failure
```

若已有可信本地缓存，可增加
`--cache Sewers=/tmp/sewers-all-world-frames.pkl`
与`--cache Sewers-Battery=/tmp/sewers-battery-world-frames.pkl`加速几何审计；`--verify-raw`
仍独立读取原始events，直接解码每条公开witness的offset，核对handle、结尾、
sequence/socket/epoch/tick、收包相对时间、显式坐标及source/HP/flags出处。
本次共核验531个原始world包中的942条唯一记录（149条full、793条sparse），2076个
显式字段全部一致。输出只保存几何、状态与原事件定位，不保存认证包。

两段完整几何审计从原events重跑的结果与缓存产物逐字节一致；原件绘制probe也逐字节
复现。`world_sewers_behavior`已通过，新增覆盖41种实际观察到的mob/rarity半径，
Fly目录/碰撞/wire半径一致、母子持续穿透、无关Garbage与同母兄弟仍分离。
统一构建的23项CTest亦已全过。

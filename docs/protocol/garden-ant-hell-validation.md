# Garden / Ant-Hell 行为修复与验证

日期：2026-12-03。仅修改 `florrio-world` 的服务端、数据生成、取证和测试工具。
原始客户端 build 为 `b7216fcfdce20df7d438dec9bec4a7284e66f6f3`，Wasm SHA-256 为
`5bd99d3ef8e20d6ca7fb61dcee4368373d8615cbf5526e541240ebe67e034633`。
客户端资源保持冻结，画面通过原有协议字段与原生 renderer 接入。

## 覆盖与证据

两份录制的已验证 full-record 布局共包含 **17 种 mob、51 种 petal**。
Ant-Hell 为 17/50，Garden 为 14/19；Garden 新增 Honey。
这份清单包括其他玩家的 petal，不等于所有被动装备或所有状态均被录像观测。

- [完整录制清单、原始半径与帧证据](evidence/garden-recording-audit.json)
- [独立协议与 Canvas 证据审计](evidence/recorded-behavior-audit.md)
- [17 种 mob 的行为、尺寸、速度、警戒与剩余边界](garden-ant-hell-mob-behaviors.md)
- [51 种 petal 的显示、能力、效果与剩余边界](garden-ant-hell-petal-behaviors.md)
- [原有 Ant-Hell 尺寸与运动校准](ant-hell-calibration.md)

取证优先级为冻结 Wasm/导出及原始录制、当前英文 wiki、中文 wiki；不采用历史或非本体章节。
导出值、录帧直接测量、wiki 机制与本地拟合分别标注，未测定常数没有写成官方精确值。

## 主要改动

Mob：独立 Ant Hole 终生召唤预算、Queen 降级产蛋/孵化/母体上限、Hornet 预测射击/后坐/高级特殊攻击、
Spider 铺网与巨网、Bumble Pollen、Dandelion 十枚真实附着种子/同实体发射/死亡爆发、Centipede 完整分节属性及跟随、
Rock 分裂、Honey 目标与累计免疫、目标记忆及地下目标过滤。
Dandelion 命中的 20% 减疗按冻结提示叠加，持续 30s；逐次独立到期属于 LOCAL 模型。
共享批量召唤空间索引降低 Garden 初始蚁群生成成本，保留实体总数与放置判定。

Petal：51 种录制半径、完整 tooltip/标量继承语义、分组毒伤、Cotton/Lotus 槽位顺序、
Leaf/Yucca/Fang/Basil 治疗、Root 最高稀有度单槽护甲、Powder、Shell、Shovel、Honey、Uranium、
Triangle、Glass、Compass、Cog，以及 Wing/Orange/Light/Ant Egg 等轨迹或多实体布局。
精确导出数值与本地运动参数的边界见逐项覆盖表。

显示协议：原生 projectile 类型 1/2/5 保留来源；Web 使用真正的 component 28 / sparse 102，
Spider 为白网 flags 0、普通玩家 Web 为黄网 flags 1、Electric Web 为黄底青色脉冲 flags 3。
玩家 Web 从装备发射到落地保留 owner life 与 flower source，地面半径和十秒有效期使用对应机制。
Lightning 使用原生 command 73 坐标段；Shell、静止朝向和半径变化独立同步。
Dandelion 通过 field84 关联局部变换，发射时同一 handle 切回世界坐标并清除该关联；
field85 来源在脱离时保留。普通中毒与 Shovel 使用原生 field96 的 bit1/bit8，
分别恢复中毒紫色与地下圆点，组合和过期各自同步。
视野内实体先分配真实 handle，再发来源关联；来源重新进入视野时刷新 link。
新远端玩家的完整实体先于其天赋和装备状态发送，修复仅显示 petal 而缺失花朵的回归。

## 自动回归结果

| 验证 | 命令 | 结果 |
| --- | --- | --- |
| Release 全量构建 | `cmake --build build/world/native --parallel 4` | 通过，包含生产与开发 host |
| Native 全量 | `ctest --test-dir build/world/native --output-on-failure` | **19/19 通过，72.56s**，含最后的 Dandelion 减疗叠加/中毒/钻地/远端 baseline 回归 |
| 录制解析 | `npm run test:recording` | **17/17 通过** |
| Node 单元与冻结资源 | `npm run test:unit` | **20/20 通过**，含 280 个冻结资源校验 |
| Catalog 可再生性 | `npm run catalog:check` | 通过 |
| Behavior 可再生性 | `npm run behaviors:check` | 通过 |
| 独立证据重算 | 三个 recording audit 脚本输出到临时文件后比较 JSON | scene / native visual / petal motion 均一致 |

新增 `world_petal_recording` 和 `world_recording_combat` 回归，覆盖真实能力生命周期、跨实体效果、
时间步长独立性、来源保留、叠加/互斥与槽位顺序。真实装备 Ultra Web/Electric Web 的回归验证
发射后转换为原生地面网、200 半径、十秒有效期、owner/source 关联及到期删除。
原有 combat、talent、behavior、session、转场、空间约束与渲染层测试一并通过。
Dandelion 回归还验证十枚真实种子的旋转跟随、附着种子可被击破、破坏后不再生、
同实体发射与晚加入观察者的 baseline/delta；field96 回归覆盖 `0→8→9→1→0`，
钻地和中毒标志独立叠加、清除。Shovel 换装测试保留真实十五秒冷却后再等待激活。
真实 Dandelion 命中回归验证减疗叠加、部分到期、全部恢复及 100% 上限，防止多次命中仍只有一层的错误。

## 历史原客户端验收

六组验收均在 2026-12-03 使用 fresh `world_host_dev` 与隔离 Chrome 158.0.8127.89 通过；
截图已逐张检查。观察器保留原 Canvas 调用和参数，不添加绘图、不写入客户端 Wasm 内存。

| Case | 已验收行为 | 本地报告 |
| --- | --- | --- |
| `W2-recorded-native` | 原生 Dandelion/Hornet/Pollen 的 renderer、半径、来源、层级；Spider 白网与 Electric 黄底青色脉冲、Web102 pool/opacity；Shell 护盾；三段 Lightning 的真实白色像素、2.5 宽轮廓、500ms 线性淡出与到期清理 | `reports/local/recorded-native/report.json` |
| `W2-recorded-shovel` | 真实装备与右键激活；native field96 flags 0→8→0；layer5 原生黑点半径25、alpha0.2；出土后花朵恢复且黑点停止绘制 | `reports/local/recorded-shovel/report.json` |
| `W2-recorded-dandelion` | 两代各十枚真实种子，36° 槽位、0.36R 半径和 1.8R 附着距离；20 枚原生 drawImage 的位置/旋转/缩放及白色像素通过；真实 Basic 受击单发与死亡散射复用 handle、清除附着并切换为世界坐标 | `reports/local/recorded-dandelion/report.json` |
| `W2-recorded-poison` | 真实 Spider 接触触发 field96 bit1、原生 poison 插值与紫色绘制；退出接触后毒到期，标志/插值清零并恢复原色 | `reports/local/recorded-poison/report.json` |
| `W2-02` | 双客户端独立移动/攻击、双方花朵同步、本地五个 petal 层级；修复新玩家完整实体必须先于装备字段发送的回归 | `reports/local/recorded-regression-w2-02/report.json` |
| `W2-03` | 实体碰撞、击退、地图阻挡，以及真实左键下 petal 接触伤害 | `reports/local/recorded-regression-w2-03/report.json` |

当前复跑命令、只读观测细节及历史截图名见[独立证据审计](evidence/recorded-behavior-audit.md#original-client-acceptance-on-2026-12-03)。
Shovel 验收只在临时服务端数据库准备装备，然后重启 host 并通过原客户端正常进入与操作。
六项通过不等于已逐帧重放全部 mob/petal 的所有状态。

## 尚未恢复的官方常数

逐项表保留了明确的 LOCAL 范围：部分高稀有度追击上限/警戒外推、状态迟滞、
特殊攻击节奏、Wing/Orange 的精确运动公式、投射速度、Shell 衰减、Honey 免疫阈值、
Uranium 衰减与存续时间、Bubble 冲量、部分稀有度减速插值等。
这些实现已具有可回归行为，现有录制和 wiki 不足以证明所有常数与官方一致。
Worm 钻地显隐字段尚无可证明的完整原生路径；已确认的轨迹由正常位置/生命值驱动。
不将 descriptor 所有权位、生命值或 field86 猜作身体显隐开关。

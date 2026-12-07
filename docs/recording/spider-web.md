# Spider-Web：蜘蛛网将玩家速度降至约 30%

来源为 `data/local/recording/Spider-Web`，build
`4b854d78ea869acd61008ade02181ecdd4f72866`。Legendary 和 Mythic Spider 的普通网迹内，
玩家稳定移动速度均约为正常速度的 **30%**，即减速约 **70%**。

测量报告见 [evidence/spider-web.json](evidence/spider-web.json)，
原始实体、服务器时钟和输入记录片段见
[spider-web-motion.json](../../tests/recording/fixtures/spider-web-motion.json)。复现：

```sh
python3 tools/recording/audit/spider_web.py \
  --output docs/recording/evidence/spider-web.json \
  --fixture tests/recording/fixtures/spider-web-motion.json
python3 -m unittest discover -s tests/recording -p 'spider_web_test.py' -v
```

## 测量方法

各物理连接分别从头解码，再合并最终 Garden 会话的 epoch1：`page:29145.35` 至 `.39`，
共 10,937 个世界快照。此前的页面、其他服务器和 epoch0 不参与测量。
事件文件 SHA-256 为 `2c4937acaf7e66fe64556d80987ab366edfc86b874e881539070d6fc77087efc`。

玩家 handle 为 `13240676`，坐标直接取本 build 的 sparse 字段 `20/21`；
服务器时钟实体 `32776` 的字段 `63` 是单调毫秒。速度使用相邻 tick 的实际时间差：

```text
speed = distance(position[t], position[t-1]) * 1000 / (clock[t] - clock[t-1])
```

每个窗口保留全部相邻间隔，不根据预期比例剔除速度样本。每个端点均有原始双坐标字段，
并关联该 snapshot 的 ack 所确认的最新 input。四段减速窗口内玩家 HP 均为 255，
鼠标距离均超过 500，排除了鼠标靠近花心造成的低速输入。第二段无网基线包含自然回血，
其速度仍约 312。所有 full/sparse 候选均检查后继记录头，sparse 额外排除 full 内的 owner 引用字节。

## 稳定速度平台

| 状态 | tick 区间 | 相邻间隔数 | 中位速度 | 相对正常 312.5 |
| --- | --- | --- | --- | --- |
| 无网，Legendary 区间前 | 713931–713942 | 12 | 312.162 | 99.89% |
| 无网，Mythic 区间前 | 719829–719836 | 8 | 311.383 | 99.64% |
| Legendary 单张网 | 713975–713990 | 16 | 93.949 | 30.06% |
| Legendary，末两个间隔重叠两张网 | 714240–714260 | 21 | 93.717 | 29.99% |
| Mythic 第一张网 | 719915–719935 | 21 | 93.696 | 29.98% |
| Mythic 第二张网 | 719970–719980 | 11 | 94.063 | 30.10% |

以两段无网窗口全部间隔的中位速度 311.728 为基准，四段比例为 30.06%–30.17%。
采用 `0.3` 是与这些平台相符的重建常数；这是录像拟合，并非恢复了原服务端源码。
转向、正常移动惯性、tick 时长和 float32 坐标量化均会影响单个间隔。

地面网 `14556986` 关联 Spider `15503684`，descriptor 为 type21/rarity4；
Mythic 两张网 `13632918/17370318` 均关联 Spider `13077221`，type21/rarity5。
Legendary 网半径为 35.70000076293945，Mythic 为 59.5，分别对应源蜘蛛半径 51/85 的 0.7 倍。
样本保存了这些源实体的完整记录、偏移与事件号，避免仅凭画面颜色推断稀有度。

地面网使用录像中的固定 full mask `0x0800204d`、style layer2/renderFlags8，
附件链接为 0，源链接指向蜘蛛。专用读取器只接受这里观察到的两个固定布局，
保留 style 后一字节为 `nativeByte`，不修改共享协议表或推测其余 full 布局。
玩家 full 的已知半径前缀为 25；只读取该前缀，不把整条玩家 full 宣称为已解析。
按网半径加玩家半径检查，714259/714260 两个移动间隔的起点确实同时覆盖两张网，
速度仍约 93.5，没有降至两次乘算后的约 28.1。

## 录像复核

以下两个完整视频段均可见玩家位于白色蜘蛛网迹上。视频有采样和显示延迟，
用于核对场景，数值测量仍以服务器坐标和时钟为准。

| 视频段 | 录像总相对起点 | 已检查的段内时间 | 对应场景 |
| --- | --- | --- | --- |
| `canvas/6b1cbddc-c575-44f5-b44f-ad32dd5e1b0b.webm` | 358.9924s | 12.2s | Legendary 网迹 |
| `canvas/2fdae58d-babf-4ce3-822b-c1932ba0fd42.webm` | 541.9809s | 27.9s | Mythic 网迹 |

早期录制存在视频缺段和页面关闭警告；上述两个视频的 metadata 均为 `complete=true`，
校准窗口来自最后一次页面实例。接收时间会成批到达，不能拿 `relativeMs` 差值算逐 tick 速度。
首次进入视野也不当作网出生或死亡。

## 服务端校准

`refresh_web_slow` 对敌方普通网使用 `0.3`。原先将 Web 花瓣的
`.7^(1.5^(webRarity-targetRarity))` 套到玩家，导致 Legendary/Mythic 网分别只保留
约 16.44%/6.66% 速度，即约 51.36/20.82，明显低于本录像的平台。
[Garden-3 的 Web 花瓣证据](../protocol/garden3-web-evidence.md) 测量的是玩家花瓣减速 mob，
继续支撑该花瓣的稀有度曲线。两类来源现在各用自己的测量依据。

已有原生测试覆盖单张 Legendary、两张 Legendary、Legendary/Mythic 混合重叠，
并在 10ms/50ms 两种步长下验证 93.75 的网内速度、重叠不叠加及离网清除减速通道。
本录像直接隔离出的范围仅是 Legendary/Mythic 普通 Spider 网对玩家；其他敌方普通网
沿用 0.3 是重建假设，未将其写成所有物种、稀有度和目标都已独立实测的结论。

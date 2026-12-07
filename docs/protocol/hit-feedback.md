# 受击闪色与伤害数字

依据：当前客户端 build `367f7f58cf1d58cdab9c5375804f83d84adb471f` 的 Jungle、Ocean-2 原录像 WebSocket 指令，以及同 build 的 `reference/367f7f58/exports/mobs.jsonl`。

## 闪色 amount

```text
amount = min(255, floor(D / maxHealth * 255))
```

`D` 为该次命中的完整伤害，取减伤、护甲和吸收结算后的数值，保留超过剩余生命的部分。`amount` 是 u8，允许为 0。原客户端 `f1969` 对它计算 `clamp(pow(amount / 255, 0.2), 0.1, 1)`，因此 0 仍触发最低强度闪色。原客户端负责约 150ms 的白色转红色及衰减。

当前命令 58 的载荷为 `u32le handle + u8 amount`。同帧中同一目标只按首笔新伤害发送一次闪色，后续伤害数字继续逐笔发送，交由原客户端按其 200ms 规则合并。

## 完整伤害与实际扣血

`WorldEvent.value` 仍记录实际生命变化，供生命结算、贡献和吸血等逻辑使用；`WorldEvent.hit_damage` 另行记录未按剩余生命裁剪的伤害，供闪色和伤害数字使用。

当前伤害数字命令 99 使用 `u32le handle + u8 kind + f32 amount`，普通伤害 kind=0。显示值取 `hit_damage`，不以实际扣血代替，也不在服务端预先合并。治疗数字继续使用实际治疗量和原生 kind=3。

发送端将原生反馈指令嵌入同一快照的实体更新之后，使首次出现的目标和已投影目标的致死一击仍可由原客户端通过 handle 解析位置和生命组件。指令随投影保留，以 tick+1 标记抑制重放时的重复特效。没有新增客户端绘制逻辑。

## 录像样本与回归

严格解析完整命令流并核验实体记录边界，排除 Rock、Cactus 等可变生命物种，使用同版本导出表的最大生命。仅接受 tag=tick+1 的新伤害，按 epoch/tick/handle 去除多个物理连接的副本，在同一物理帧内取第一笔伤害及闪色。482 个普通 mob 命中样本全部匹配上述公式，其中 31 个 amount=0；228 组多笔伤害全部按首笔匹配闪色。

| 录像 / sequence | mob | 完整伤害 D | maxHealth | 录像 amount |
|---|---|---:|---:|---:|
| Jungle / 24915 | Mythic Wasp | 11136.9921875 | 189540 | 14 |
| Ocean-2 / 27588 | Mythic Sponge | 804.1620483398438 | 315900 | 0 |
| Jungle / 16817 | Legendary Termite Overmind | 22807.412109375 | 162000 | 35 |

最后一例在前一 tick 的生命字节仅为 1，随后变为 0，伤害数字及闪色仍对应完整的 22807.412109375，证明需要保留过量伤害。

`fixtures/hit-feedback-recorded.tsv` 保存全部 482 对原始指令，移除包裹它们的 tag，保留命令 ID 和载荷原字节。`world_wire` 对照这些原字节验证闪色和伤害数字编码；`world_world_session` 验证首次投影顺序、轻伤 amount0、残血击杀、同帧逐笔伤害及首笔闪色，并检查实际扣血统计和不重复发布。

原始 `events.ndjson` SHA256：

```text
Jungle  91ea7d2fc9331c308a36a9f97aeff7ba6cf332d0de710afd0bd57a5f9c2a942c
Ocean-2 8549b4988ba5cdb41d48b5c709812fcfcbfe7e3915bbc065c25857e80ed56188
```

这些录像确认普通 mob 命中的公式、过量伤害和同帧选择规则；尚不足以恢复官方服务端的内部浮点运算顺序或所有特殊伤害机制。

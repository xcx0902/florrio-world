# 识别器泛化规则（2026-12-21）

本次增强针对 `data/local/build-spec` 和 `data/local/recognize` 的原始
`client.wasm`，只使用静态 Wasm 指令、控制流和读写关系。规则不依赖 build
hash、固定 opcode、固定内存偏移或单个版本的指纹。

## 通用规则

- 命令分支先验证 reader-error 的缓存字节：同一字节必须同时控制跳过效果和
  分发结果；字符串清理等跳过路径仍保留。
- 初始化 blob 只接受“设置了 settings reader 随后检查的 ready 位”的分支，
  共享的 lazy 一次性初始化不算 ready 位。
- 组件 presence 支持普通掩码、带 `local.tee` 的长 prologue 以及有符号高位
 读取；长 prologue 只有在同一实体上确实写回同一 presence 位时才算组件存储。
- sparse 字段的补名需要两个独立证据：full component 的受保护读取和 sparse
  getter 必须指向同一成员偏移，并且 owner/component 唯一。`talents` 要求两
  个重叠的 8 字节复制共同覆盖 14 字节；`slot_flags`、`mob_flags`、
  `effect_flags` 分别要求对应的掩码和 owner。
- `hit_flash` 的变体要求完整的六字节栈复制（标志、句柄、数量），并在后续
  效果中实际消费复制出的完整句柄、数量归一化值和标志。只看相似指令形状不
  会命中。

## 审计结果

修改前重新运行基线后，29 个目标共有 112 个 unresolved；当前规则恢复 62
项，剩余 50 项：

- `clientCommands.initialize_reply`：18 个；
- `entityComponents.web`：16 个；
- `entityFields.web_flags`：16 个。

另有历史样本 `b7216fcf` 保留 5 个 passkey 项，未计入上述 29 个目标。

`web`/`web_flags` 暂不宣称“字段不存在”：当前样本中没有足够独立的消费者
证据，故继续保留 unresolved，也没有放宽 strict 判定。43 个去重后的原件
横向核验均命中 6 个新增角色（另有 transform 的两个关联角色），且未改变
已有 ID、类型、payload 或 full reader。

验证使用 WABT 1.0.42 的静态解析；结果 JSON 仅写入审计临时目录，不覆盖
原始 build 规格或训练指纹。

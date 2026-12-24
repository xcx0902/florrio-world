这是当前版本 florr.io 的服务端重建项目。

`goals/` 仅保留历史计划和验收记录。构建、运行、数据生成和测试不得依赖该目录；实现和用例按当前版本的实际功能命名。

若遇到不确定的玩法、工作机理等，请按以下优先级查找：

1. reference 中原 client.wasm 中的提取物
2. reference/wiki/en 中的英文官方维基（爬取自 https://official-florrio.fandom.com/）
3. reference/wiki/zh 中的中文维基（爬取自 https://florrio.fandom.com/zh/wiki/）

在查找维基时，请特别注意，不应参考任何标有「过时」或「非 florr.io 本体相关」的内容。

data/local/recording 中存放了一些由 tools/recorder-extension 录制的游戏片段，也可用作权威参考。其中 websocket 帧（可用 tools 中 recording/protocol 工具解码）可用于分析客户端发送和接收使用的信息格式。

可适当参考同级项目 florrio-legacy, florrio-wave 的实现并复用，但不得以其为基准。

严禁在原 client 上新增画面。必须接入原 client 中的显示逻辑。

实现新功能时，务必考虑性能问题。

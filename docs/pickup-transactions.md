# 拾取提交契约

SQLite 保存库存、图鉴、经验、装备等玩家进度。每份打开的存档在游戏进程内共享拾取记录、待投递通知、击杀去重记录以及[经济操作](economy.md)和 NPC 的重试结果。最后一个存储连接关闭时，进程释放该存档的缓存。

## 提交边界

`Guests::pickup(token, drop_key, type, rarity, count, rules_version)` 只接收权威世界在 tick 内确认的拾取请求。活体按当前拾取范围判定，在线玩家阵亡后持续收取死亡点 1000 单位内的个人掉落，直至退出或复活。`drop_key` 必须由服务端生成，在同一掉落的所有竞争者、重复发布和重连之间不变；世界进程重启的新掉落须有新的命名空间，不能以 wire handle 或可复用 EntityId 单独作 key。

一次 `BEGIN IMMEDIATE` 内依次执行：

1. 按 `drop_key` 查询本批次和共享缓存中的操作；同账号、同参数及规则版本返回原结果，异账号返回 `drop-already-claimed`，同 key 异参数返回 `operation-conflict`。
2. 验证已识别账号、类型/稀有度/数量边界及整数上限。
3. 更新库存与档案版本，在本地暂存拾取结果和通知。
4. 持有缓存锁提交事务，成功后将预先分配的记录合并到共享缓存并返回 `committed=true`。世界随后删除掉落并投影拾取动画和库存结果。失败时释放暂存记录并回滚事务。

`replayed=true` 表示已经提交的同一操作，只能恢复结果，不能再次奖励。每个 `Guests` 对象用 mutex 串行调用，同一进程内的独立连接通过 SQLite 写锁和共享缓存竞争同一掉落。普通连接的忙等待为 250 ms。模拟回调和奖励写入各用独立连接，遇到写锁立即返回。写入失败时世界保留掉落和击杀批次，0.5 秒后重试。通知确认遇到缓存锁则留到后续回执继续处理。WAL 达到 1000 页后由独立线程用单独连接执行 PASSIVE 检查点。

文件存档的宿主使用一个后台写线程处理击杀和拾取。每张地图各允许一批击杀和一批拾取在途，每批最多 128 条。所有地图的新提交在同一 tick 内共享 0.5 ms 等待预算，超时后逐 tick 非阻塞查询结果。等待期间按接触时的角色和掉落锁定后续拾取，提交成功后才移除掉落并发出拾取事件。正常停服时，宿主等待在途写入结束，再提交地图中排队的奖励。私有内存库仍同步执行。

管理页 `databaseCallbacks` 统计模拟线程的回调耗时。达到 30 ms 的后台写入和前台回调分别在标准错误输出 `Slow reward write` 和 `Slow reward callback`，包含操作、记录数和耗时。

库存和版本使用有符号 64 位可检查整数，SQL 约束要求 `typeof(count/version)='integer'`，避免 SQLite 整数溢出后自动转浮点。数量为正、类型为 1..65535、稀有度为 0..9 是存储格式边界，实际可掉落类型/档位仍由当前内容与规则校验。直接调用的默认操作规则身份为 `pickup/1`；运行宿主传入实际规则包身份。

## 持久化与通知

SQLite 文件存档使用 WAL、`synchronous=NORMAL` 和外键。大多数事务提交时无需单独同步 WAL，检查点仍会同步。断电或操作系统崩溃时，最近已提交的事务可能回滚。`cache_size` 按连接设置，主连接 32 MiB，模拟连接和奖励写入连接各 16 MiB，检查点连接 4 MiB，合计目标 68 MiB，按需分配。

`user_version` 与客户端 build 分离。首次建库以及旧版本迁移同样在事务内完成；旧 guest token 与已有库存保留；未来版本拒绝启动且不降级。迁移 SQL 的 SHA-256 保存于 `schema_migrations`。

`Guests::identify` 在返回账号前调用幂等的 starter 事务：5 Common Basic（type=1, rarity=0）加 1 Common Rose（type=5, rarity=0），并把五个 Basic 放入活动槽 0..4。`profiles.starter_granted` 与库存、`equipment` 和档案版本在同一个事务提交；已有账号首次在此版本登录也获得一次赠送。重连、重启、复活均不重新赠送，原有战利品保留。库存数量包含已装备副本，赠送不创建掉落 claim 或拾取 outbox。

`inventory(token)` 与 `profile_version(token)` 是重连和重启后的权威恢复源。`pending_pickups(token)` 按账号和档案版本分页读取内存通知。可靠投影回执每次确认最多 128 条，直接从内存移除。重启后只同步完整库存，旧动画不再补发。

宿主在世界步进之间每 10 秒尝试清理一次。保留尚在队列或等待重试的掉落和击杀、当前生命的 Sacrifice、逻辑会话下一条可能重试的请求和待处理锻造。在线或可恢复会话保留未确认通知及对应拾取记录。最后一条物理连接断开超过 5 分钟后，清理过期会话和剩余通知。缓存正忙时跳过本轮清理。

v31 迁移在同一事务中先删除 `pickup_outbox`，再删除 `pickup_operations`、`mob_defeat_events`、`npc_operation_results` 和 `economy_operations`。历史迁移校验和保留。旧通知随表删除，已结算物品通过完整库存同步恢复。需要收缩数据库文件时，可按[存档清理说明](../INSTALLATION.md#清理旧存档记录)离线压缩。

## 验收

`tests/native/store_test.cpp` 覆盖：新身份与恢复、starter 赠送/槽位、旧账号并发登录只赠一次、赠送事务回滚、同 key 重放、异参数/规则身份冲突、未知账号/非法参数、两个账号在独立 SQLite 连接上同时争抢、重启恢复库存和版本、丢弃旧通知、跨账号 ack 拒绝、内存清理、旧库迁移和未来版本拒绝。`tests/native/world_session_test.cpp` 从真实 `WorldInstance` 接近拾取，验证 drop 在提交后才删除、profile 命令携带绝对库存、receipt 驱动的 outbox 确认和独立宿主重启恢复；浏览器 `pickup` 用三个隔离原客户端争抢同一掉落并重启，断言三份库存中的新增战利品合计恰为 1。

故障夹具通过延迟外键约束触发提交失败，验证库存和档案版本回滚、内存中没有残留结果，并用同 key 成功重试。另测库存与版本 `INT64_MAX` 边界、写锁饱和的有界失败，确认没有浮点余额、残留事务或半份经济结果。

执行：`ctest --test-dir build/world/native -R world_store --output-on-failure`。这证明本地事务契约，不证明官方掉率、共享奖励或新号赠送规则。

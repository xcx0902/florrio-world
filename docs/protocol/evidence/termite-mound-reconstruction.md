# Jungle 入口、蜈蚣掉落和水蛭血条修复依据

## 原始客户端和录像

Jungle 录像使用 build `367f7f58cf1d58cdab9c5375804f83d84adb471f`。
`events.ndjson` SHA-256 为
`91ea7d2fc9331c308a36a9f97aeff7ba6cf332d0de710afd0bd57a5f9c2a942c`。
下列证据仅包含实体记录，不包含认证消息。

- seq11044，93.470s：入口 handle4040166，mob49 / rarity4，半径120，
  坐标(39017.8711,50288.1289)，healthBytes `[255,0,2]`，effectFlags32。
- seq12606，104.572s，tick546483：洞内 region handle4495411，component18，
  资源 kind10、seed0。offset508至522 的完整记录为
  `33984400471301000a0000000000`；offset522 后继是合法 mob47 / rarity4 记录。
- 原资源注册表
  [projection-static.json](projection-static.json) 将 kind8至12依次对应
  `ant_hole1` 至 `ant_hole5`。因此录像直接确认 Legendary 使用 `ant_hole3`。
- 原始 TMJ 及其编译物已有五种洞内地图；本次直接投影这些资源。
  原客户端、贴图和画面逻辑均未增加自定义图层。
- Ocean-2 seq6524 的 Leech head 为 healthBytes `[255,0,2]`，body 为
  `[255,0,4]`。当前客户端 f2409 的 mask2 控制血条/稀有度标签。
  身体仍接收共享 HP、原生 mob35 及前节引用，仅去除独立血条。

进出洞的画面时间、洞内四类白蚁和 Legendary Overmind 另见
[Jungle 分析](jungle-behavior-analysis.md)。可见实体流不等于完整出生流水，
不能单凭录像的可见数量反推全洞人口。

## 服务端规则

采用未标过时或非本体的本地英文 wiki：

- [Termite Mound](../../../reference/wiki/en/mobs/Termite_Mound.md)：
  无敌入口、每个入口独立实例、随机落点、清场后奖励并返回、超时释放幸存者。
- [Termite Mound Area](../../../reference/wiki/en/areas/Termite_Mound_\(Area\).md)：
  1 Overmind、26 Soldier、8 Worker、5 Baby；10% 概率额外生成同稀有度 Digger。
  Overmind 与入口同稀有度。人口只在创建实例时生成一次。
- 蜈蚣各身体节独立结算奖励。导出 catalog 的 body 没有独立掉落/XP 行，
  结算时使用对应 Garden/Jungle/Desert/Hel 头部的奖励表，击杀记录仍保留 body ID。
  分裂后晋升为头的身体采用同一规则。

清场/超时返回复用已有跨世界所有权和原生 region baseline。
未拾取掉落按账号重映射到返回后的 LifeId，保留数量和经济幂等 key。
超时幸存者逐只检查外部可用位置，成功迁出后才删除洞内原实体；
临时状态的截止时间转换为目标世界时钟，避免重复释放和错误的状态时长。

## 尚未由录像确定的参数

- 超时存在 wiki 冲突：mob 页（2026-11-04 修订）写10分钟，area 页
  （2026-10-15 修订）写5分钟。当前选600秒，从首次成功进入开始计时；
  Jungle 的短暂进洞过程不能验证超时常量。
- 除 Legendary→`ant_hole3` 外，大小映射采用本地规则：
  C/U/R→5，E→4，L→3，M→2，Ultra+→1。
- 39只普通白蚁的精确稀有度分布尚未恢复，当前均匀采样 Common 至入口稀有度。
- 共享的 Super 13倍半径策略会给 Overmind 半径1170，超过所有原版洞室净空。
  洞内暂以上限720保证碰撞可放置，配置为
  `interiorOvermindMaxRadius`，不将这一上限声称为原版实测值。
  已确认的 Legendary 半径270不受影响。

## 回归范围

`world_termite_mound` 覆盖碰洞进入、固定人口、多人共享和多入口隔离、
原生资源编号、清场返回和单次奖励、私人掉落转移、600秒超时及单次释放，
并检查 Common 至 Super 人口均能放入原图。

`world_combat` 覆盖四类蜈蚣中段、晋升头和原头的独立私人掉落/XP、
掉落倍率及防重复结算。`world_world_session` 覆盖 Leech 全血和半血投影。

`world_route_session` 使用实际会话收发流程验证即时进出洞、首帧确认、
拒绝旧地图回执，以及清场返回后再次完成确认。即时传送跳过旋转动画时，
也必须在实际发布目标地图 baseline 时安装新的 receipt floor。

`node tools/client/ocean-jungle-test.mjs` 通过原始页面、正常 WebSocket 和
只读 Wasm/Canvas 观察验证原生 Leech，以及 kind10 洞内地图进入、清场后
返回原地图。截图及运行结果写入 `reports/local/ocean-jungle/`。

## 2026-12-12 验证结果

- Release 构建通过。
- `ctest --test-dir build/world/native --output-on-failure --parallel 2
  -E '^world_social_rewards$'`：36/36 通过，包含新增蟻丘和会话回归。
  `world_social_rewards` 的十万掉落/八十万实体容量压力用例此前运行155秒后
  中止，本次未重跑，不将其计入通过项。
- `npm run behaviors:check` 与 `git diff --check` 通过。
- 浏览器回归在单线程和默认多线程配置均通过；最终报告为默认配置，
  Chromium `158.0.8127.109`，无页面错误或外部请求。进入和返回的
  region/view 数量均为1，两次传送均确认完成。已检查实际截图。
- `npm run test:unit`：69项通过、4项失败（含1个父测试汇总）。
  协议 golden fixture 的 spec 哈希与 HEAD 已有不一致；
  另有2个未改动的 HTTP Origin 断言期望403而实际101。未扩展修改这些测试。

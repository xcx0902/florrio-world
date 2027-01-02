# 2027-01-02 · 主页语言、Quality 与 debug 修复证据

原件仍是 `reference/52618cae/client.wasm`，SHA-256
`049ab99c570f9209b7b4ebfdd3f772c05751bebf1ab0fb78618e40c376262f42`。
旧 JS 仅核对浏览器接口，SHA-256
`bb8c221a1c41953eb40351d2a4ee8b8eaffdba5e81a8b8c5528d0b80a40852ef`。

## 原件锚点与恢复内容

- 语言：`03_funcs.wat:82148` 的 `f1259_i18n_resolve_selected_locale` 先按保存值原样查表，无效时遍历浏览器候选；`10_funcs.wat:21705` 的 `f2500_tryLanguageCandidate` 将浏览器候选中的 `-` 换为 `_`。`02_funcs.wat:101576` 的 `f0841_initLanguageCodes` 和 `10_funcs.wat:22033` 的 `f2501_resolveLanguageCode` 接受 7 个 canonical code，以及 `en/vn/pt/ja/ru` 别名。没有大小写或区域前缀推断。恢复在 `core/locale_selection.hpp`，浏览器只传 `navigator.languages`。HomeApplication 启动时选择 catalog，并刷新 title、prompt、settings 和 changelog 的原有文本 owner。
- 语言生效时机：原资源 `UI/Settings/Language/Warning` 明确说明重新启动后生效。保留现有下拉对 `florrio_lang` 的持久化，不在运行中替换语言 owner；刷新客户端后按保存值重新启动。
- Quality：`06_funcs.wat:143467` 的 `f1925_frameTick` 从本地 quality byte 选择 `0 => 0.5f`、非零 `=> 1.0f`，写入绘制宿主 render scale。该函数起始段 `06_funcs.wat:137128` 将浏览器尺寸乘该值作为物理 framebuffer。`02_funcs.wat:183106` 的 `f1070_computeUiScale` 使用这个 render scale 计算桌面最小 UI scale。恢复让 HomeApplication 从真实 preferences 取得 quality，更新物理尺寸并传入 HomeScene/TitleScene；鼠标坐标乘同一值。UiViewport 现在分别携带 UI scale 与 render scale，供原滚动条逻辑使用。
- Debug：`13_funcs.wat:225490–227100`，`f3969_updateAndDrawClientUi` 的分号按下边沿切换分支，排除文字输入焦点；使用 12px、白字、黑色 0.12 描边、右下角四行，行距 14。时序为页面绘制后、toolbar tooltip flush 前。timing 部分保留 101 个可见样本、每 10 个可见帧格式化一次，FPS 平滑系数精确保留为 `-0x1.93630aa0b9d5ap-9`，隐藏时仍更新上次 clock。这里是逐分支静态恢复，**没有声称 timing 绘制已经完成原件执行差分**。
- Debug 计数：`05_funcs.wat:1` 的 `f1568_processTimedUpdateQueue` 及其创建/修改/删除路径对应 typed `HomeWorldEntityCounts`；unknown 为尚未出现的被引用实体数量。创建/修改/删除随已接受快照维护，unknown 仅在 debug 显示时读取 pending reference 表。CanvasCommands 通过自身 surface 创建、resize、release 生命周期统计上下文数量与像素数。内存行调用 libc `sbrk(0)` 取得 allocator break 的 KB 值，对应原 `02_funcs.wat:150438` 的 `f0964_sbrkAligned(0)`；不读原件对象或线性内存。

## 验证

1. `tests/client/preferences-debug-core.test.cpp` 原生 Clang 与 Emscripten/Node 均通过：精确 locale lookup 与回退、Low/High 同逻辑尺寸、分号边沿、文字焦点抑制、10 帧格式化、101 样本上限、Canvas surface 生命周期。
2. `node --test tests/client/debug-entity-counts-probe.test.mjs` 通过。该实验只添加原件 export，code/data sections 不变；8 例比较原件和 candidate 的全部 5 个实体计数，覆盖创建、重复修改、悬空引用、引用出现、旧代删除、有效删除、清引用和同槽新代。结果在 `reports/client/ui-corrections-20270102/preferences-debug/entity-counts-differential.json`。
3. `node --test tests/client/settings-page-layout-original.test.mjs` 通过；该 composed Settings 位置实验由本轮布局修复提供，并纳入 original-probe suite。
4. 浏览器命令：

   ```sh
   node tools/client/recovery/home-preferences-debug-browser-check.mjs build/client/ui-corrections-release-20270102-v1 reports/client/ui-corrections-20270102/preferences-debug
   ```

   本地真实 host 与 Chrome 实测通过。报告 `report.json` 和截图保留在上述输出目录：
   - navigator 的 en-US/zh-CN/zh-TW；保存 ja_JP；无效保存值回退。
   - Low 真实 canvas 640×360，UI 逻辑 1829×1029；在 Graphics 里点击 High 后为 1280×720，逻辑尺寸相同，刷新仍为 High。
   - 在 Game 的 Language 下拉点击简体中文，当前 catalog 保持 en_US；刷新后 catalog 为 zh_CN。
   - 分号显示 framebuffer、timing、ctx、entities 和原 Build 文本，再按分号关闭。

浏览器实测验证当前恢复路径的可见行为，未把候选截图或自身 core assertions 当作原件 timing differential。其它尚未恢复的原游戏文字输入控件不在本次主页焦点覆盖范围。

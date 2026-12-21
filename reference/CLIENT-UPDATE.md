# 客户端抓取与升级操作

只归档一个已知build时，在仓库根目录执行以下命令。参数必须是完整40位hex，工具会统一转为小写并保存到 `reference/<前8位>/`：

```sh
npm run fetch:client -- 8dc46ade67d906996cddb2913fa0dda2966e98be
npm run fetch:client -- 8dc46ade67d906996cddb2913fa0dda2966e98be --verify
```

第一条命令从公开静态CDN抓取 `client.js`、`client.wasm`、`Ubuntu-B.ttf`、五个PNG图标和PWA `manifest.json`，并生成 `download.json`、初始 `client-manifest.json`、`README.md`。需要Python 3.10+及curl；完整项目另需Node 22+、CMake/C++工具链及WABT，首次检出先执行 `npm ci`。

`download.json`登记完整hash、原始URL、实际抓取时间、HTTP状态、响应头、大小及SHA-256。HTTP压缩会解码，JS原有CRLF和所有文件内容保持不变。只有9项均下载并通过格式检查后才发布目标目录；404、挑战页、损坏文件或中途失败不会留下半个快照。工具检查Wasm容器边界，完整指令验证在后面的WABT步骤进行。

重复抓取已有build时，会核对远端与已有字节，不重写原件、README或清单；同一前8位但完整hash不同会报错。`--verify`只离线核对这9项，也兼容历史快照的 `client-manifest.json`。它不替代应用所有输入的 `npm run verify:reference`。

其他用法：

```sh
# 下载较慢时调整单次请求超时和并发；暂存内容仍位于目标父目录。
npm run fetch:client -- 8dc46ade67d906996cddb2913fa0dda2966e98be --timeout 120 --jobs 2
# 可将对照下载放在独立位置，不触碰现有快照。
npm run fetch:client -- 8dc46ade67d906996cddb2913fa0dda2966e98be --reference-dir reports/local/client-fetch/reference
npm run test:client-fetch
```

`--base-url`可指定静态镜像目录（URL后仍自动拼接完整build和文件名）。默认值为 `https://static.florr.io`。该工具不执行客户端、不抓取官方游戏会话、不提取Wasm资源，也不切换 `data/client.json` 或根清单。给定build能下载成功，只能证明该build的静态原件可获取，不能据此称其为“当前线上最新版本”。

## 1. 确定基线并保存上下文

以下升级步骤在仓库根目录、同一bash会话中执行。将示例 `UPDATE_BUILD` 替换为待升级的完整hash；本例hash是2026-12-07归档的8dc46ade。先完成上面的抓取，再进入协议迁移。已有工作应保留，必要时使用独立分支或worktree。

```bash
set -euo pipefail
UPDATE_OLD_BUILD=$(node -p 'JSON.parse(require("fs").readFileSync("data/client.json", "utf8")).build')
UPDATE_BUILD='8dc46ade67d906996cddb2913fa0dda2966e98be'
UPDATE_BUILD=$(python3 -c 'import sys; v=sys.argv[1].lower(); assert len(v)==40 and all(c in "0123456789abcdef" for c in v); print(v)' "$UPDATE_BUILD")
UPDATE_PREFIX=${UPDATE_BUILD:0:8}
UPDATE_OLD_SNAPSHOT="reference/${UPDATE_OLD_BUILD:0:8}"
UPDATE_SNAPSHOT="reference/$UPDATE_PREFIX"
UPDATE_EVIDENCE="$UPDATE_SNAPSHOT/evidence"
UPDATE_REPORT="reports/local/client-update-$UPDATE_PREFIX"

npm run fetch:client -- "$UPDATE_BUILD"
npm run fetch:client -- "$UPDATE_BUILD" --verify
# 同build只需做抓取/校验；实际升级必须选择不同的新build。
test "$UPDATE_BUILD" != "$UPDATE_OLD_BUILD"
mkdir -p "$UPDATE_EVIDENCE/client-update" "$UPDATE_REPORT"
git rev-parse HEAD > "$UPDATE_REPORT/baseline-revision.txt"
git status --short > "$UPDATE_REPORT/baseline-status.txt"
git diff --binary > "$UPDATE_REPORT/baseline.patch"
python3 - "$UPDATE_EVIDENCE/client-update/baseline-docs" <<'PY'
from pathlib import Path
import shutil, sys
backup = Path(sys.argv[1])
shutil.copytree('docs/protocol', backup / 'docs/protocol', dirs_exist_ok=False)
for name in ('README.md', 'reference/README.md', 'reference/client-manifest.json',
             'data/client.json', 'protocol/README.md', 'docs/client-adaptations.json'):
    target = backup / name
    target.parent.mkdir(parents=True, exist_ok=True)
    shutil.copy2(name, target)
PY
```

基线备份只在首次建立时运行，重新进入同一次升级时复用原备份。历史 `reference/<旧前缀>/`、`protocol/builds/<旧前缀>.json`、原始录制和旧报告都保留身份，不改名、不批量替换内部旧hash。`reference/*/evidence/`、`reports/local/`按现有规则被git忽略；需要交接时单独保存这些本地证据，不能指望新clone自动带有它们。

若需要证明“线上版本”，另从公开首页保存真实 `index.remote.html` 和 `evidence/client-update/homepage-response.json`，登记URL、HTTP状态、headers、`observedAtUtc`，核对HTML中的 `versionHash`/`baseHref`确为目标build。首页已更新到别的hash时，记录其真实身份。Cloudflare挑战页或403响应不得冒充原始首页。抓取时间、HTTP Last-Modified和官方发布日期分别记录；不知道发布日期就写unknown。

## 2. 提取静态资源和原工具输出

```bash
command -v wasm-validate
command -v wasm2wat
wasm-validate "$UPDATE_SNAPSHOT/client.wasm"
mkdir -p "$UPDATE_EVIDENCE/protocol" "$UPDATE_EVIDENCE/codec" \
  "$UPDATE_EVIDENCE/commands" "$UPDATE_EVIDENCE/entity" \
  "$UPDATE_EVIDENCE/runtime" "$UPDATE_EVIDENCE/content-update"
wasm2wat "$UPDATE_SNAPSHOT/client.wasm" | gzip -n > "$UPDATE_EVIDENCE/protocol/new.wat.gz"
npm run inspect:client -- --snapshot "$UPDATE_SNAPSHOT"
```

`inspect_client.py`只读原Wasm并生成 `analysis/`、`embedded/`。它有明确的数据段、英文标记和资源表假设；如果断言失败，先对照新Wasm更新解析器。不能为了得到旧数量而删资源、填旧地址或忽略异常。记录WABT版本、原Wasm哈希和解压WAT哈希。

目录输出必须来自新原件。上次的实用导出器在 `reference/8dc46ade/evidence/content-update/export-catalog.mjs`；本地有该证据时，可以复制到新build的同名位置作为起点。执行前逐项更新并核实：

- 原JS和Wasm的SHA-256、完整build、previous路径、reproduction路径。
- 从新JS恢复 `___wasm_call_ctors`、`_malloc`、`_Util_GetPetals`、`_Util_GetMobs`、`_Util_GetTalents`、`_Util_GetAssemblerMatrix` 的真实绑定。
- 新版imports及ASM_CONST分支。只实现已核对的环境语义，其他调用继续抛错；不运行main、UI或官方网络。
- 各原工具执行两次，比较完整原始字节；保存 `exports/provenance.json` 和实际import调用证据。缺少旧本地探针时，从证据归档恢复，或按这些约束重建。

完成适配后执行：

```bash
node "$UPDATE_EVIDENCE/content-update/export-catalog.mjs"
python3 - "$UPDATE_OLD_SNAPSHOT" "$UPDATE_SNAPSHOT" > "$UPDATE_EVIDENCE/content-update/content-comparison.json" <<'PY'
from pathlib import Path
import hashlib, json, sys
old, new = map(Path, sys.argv[1:])
def identities(root, group):
    folder = root / group
    assert folder.is_dir(), folder
    return {p.relative_to(folder).as_posix(): hashlib.sha256(p.read_bytes()).hexdigest()
            for p in sorted(folder.rglob('*')) if p.is_file() and p.name != 'provenance.json'}
result = {}
for group in ('embedded', 'exports'):
    a, b = identities(old, group), identities(new, group)
    result[group] = dict(oldCount=len(a), newCount=len(b),
        added=sorted(b.keys()-a.keys()), removed=sorted(a.keys()-b.keys()),
        changed=sorted(k for k in a.keys() & b.keys() if a[k] != b[k]),
        identical=sum(a[k] == b[k] for k in a.keys() & b.keys()))
print(json.dumps(result, ensure_ascii=False, indent=2))
PY
```

8dc46ade的比较基线是266项embedded、29张地图、118种petals、73种导出mobs、96项talents。这些是历史观察值，未来数量可以改变。新增或修改的内容逐项审阅；工具文案不等于服务端结算参数。没有新Wasm依据时，再按AGENTS.md查英文维基、中文维基及原始录制，排除过时和非本体内容。

## 3. 先还原协议，再改服务端

先定位原接收器、可靠分发器、世界读取器、组件安装器和输入写入器。完整WAT、精确函数片段、原内存字节、探针输入输出都保存在本build的 `evidence/`。函数相似度用于定位，不能单独证明语义相同；所有函数号、table slot、字段ID和地址都需重新核对。

| 核对项 | 必须恢复/验证的内容 | 建议产物 |
| --- | --- | --- |
| codec | LCG参数、初始state、置换seed、保留opcode及顺序、轮数、body key长度、每帧推进次数、原导出表/slot | `codec/codec-facts.json`、`protocol/protocol-codec-samples.json` |
| 可靠流 | 256字节key的原内存地址、完整字节、SHA-256及实际XOR路径 | `codec/codec-facts.json` |
| 双向命令 | 每个opcode的原写入/读取分支、payload、真实消费边界、varuint/tag、default和未知分支 | `commands/command-facts.json`、`protocol/inventory/<前缀>.json` |
| 外层与profile | hello/resume/token/reliable/ACK/压缩、typed整数变换、profile版本和扩展tag循环、完整库存/XP/天赋/gallery/Passkey | `commands/protocol-runtime-samples.json` |
| entity | header XOR及各bit、sparse tag累计、组件ID、full成员顺序/raw mask、skip/arriving/extended分支 | `entity/projection-fields.json`、`entity/component-inventory.json` |
| 世界快照 | blockBytes的起止，删除handle前后各自的reserved区、zeroHandle、block外trailer、内嵌命令及终止尾 | `entity/protocol-anchors.json`、`entity/world-runtime-samples.json` |
| 消费者与布局 | X/Y到插值和矩阵的真实路径、parent/follow、显示名与metadata、两个clock、集合/getter、JS网络桥 | `entity/axis-audit.json`、`entity/name-audit.json`、`runtime/runtime-audit.json` |

本次升级最容易重复踩到的三处差异：

1. c9的转场默认别名0在8dc进入多字符串默认分支，必须改用显式 `warp_start=78`。无payload命令也要用连续命令流验证，不能只看“没有崩溃”。
2. raw transform槽位相同，真实X/Y插值绑定仍可交换。用不同符号、不同数值的X/Y，执行full和sparse，再追到原矩阵平移；不能交换相机来补偿错误的实体轴向。
3. 同样的两个string槽位，显示角色也可变化。8dc实际HUD显示field52/name+24，metadata为field51/name+12；要验证最新HUD文字，不能只看标题缓存。

另外分别验证field46毫秒时钟和field48 Unix秒的消费者；profile的default循环变化不能凭空解释成新增tag。原函数探针应包含非零删除、不同reserved字节、长UTF-8、非零handle、不同float、raw mask/typed-u32差异、完整profile与连续命令。未知分支保持 `opaque`/`known-boundary`，复合full布局未审计前继续拒绝。

可从上次的 `protocol/protocol-codec-probe.mjs`、`commands/protocol-runtime-probe.mjs`、`entity/world-runtime-probe.mjs`（均位于旧 `evidence/`）复制探针后适配。先核对哈希、函数签名、导出及所需数据文件，再执行：

```bash
node "$UPDATE_EVIDENCE/protocol/protocol-codec-probe.mjs"
node "$UPDATE_EVIDENCE/commands/protocol-runtime-probe.mjs"
node "$UPDATE_EVIDENCE/entity/world-runtime-probe.mjs"
```

探针只追加内存中的导出，确认原code/data sections不变；准确提供memcpy等必要import，其他调用抛错。skip-effects探针证明命令读取边界，实际UI副作用留待真实浏览器验收。协议总结另存 `evidence/protocol/protocol-summary.json`，区分静态核对、原函数执行与浏览器观察。

## 4. 落实版本事实与运行时适配

在有 `.codegraph/` 的工作区，理解/定位代码先用CodeGraph，例如：

```sh
codegraph explore "snapshot_frame runtimeLayout adaptClient validateSpec"
```

具体修改位置：

| 文件 | 操作 |
| --- | --- |
| `protocol/builds/<新前缀>.json` | 新建本build事实；填真实codec/key/commands/fields/components/header/full/profile/transport及证据路径。旧规格保留。 |
| `protocol/inventory/<新前缀>.json` | 登记完整可达consumer、消费边界、实现状态与来源哈希。 |
| `server/wire/projection.hpp`等语义writer | 只有结构/行为变化才改逻辑；版本数字由规格生成，避免散落常量。 |
| `tools/client/adapt.mjs` | 更新原件路径、大小、哈希、HTTP及WebSocket桥的唯一匹配；保存完整审计。 |
| `tools/client/runtime-layout.mjs` | 更新原内存、globals、getters、组件偏移、真实消费者、table/codec slot；不要按相同raw offset沿用旧语义。 |
| `tools/client/codec-probe.mjs` | 更新来源函数列表/证据和诊断布局；夹具必须重新来自新原codec。 |
| `tools/client/extract-level-stats.mjs`、`fly-render-audit.mjs` | 核对函数/bridge/地址及数学、渲染假设，再重新执行。 |
| `tools/recording/` | 共用版本事实；新增结构保留历史默认，旧录制继续选原build。 |
| `tests/native/`、`tests/protocol-spec.test.mjs`、`tests/recording/` | 更新独立wire字节及读取器，增加真实结构差异的回归；别只让测试导入writer的同一组常量。 |
| `docs/protocol/` | 更新current文档、消息/字段/组件JSON及发现路由；历史证据正文明确标注原build。 |

严禁在原client新增画面。原JS、Wasm、HTML原件保持原字节；运行JS只做已审计的网络URL适配，显示和玩法反馈走原client逻辑。发现路由来自新 `embedded/m28n.json`，未实现世界继续保留明确边界。内容有变化时同步catalog和地图解释，不以相邻legacy项目作为权威。

## 5. 冻结完整输入清单并选择新版

只有 `analysis/`、`embedded/`、`exports/`及前面的核对完成后，才把初始9项清单扩充为应用完整输入。新字体与旧字体字节一致时可沿用许可；字节不同则先取得对应许可并在快照README登记来源。下面脚本从实际文件重算清单，验证下载原件仍符合首次抓取记录，不使用“复制旧manifest再替换前缀”的方法：

```bash
python3 - "$UPDATE_BUILD" "$UPDATE_OLD_BUILD" <<'PY'
from pathlib import Path
import hashlib, json, mimetypes, shutil, sys
root = Path.cwd()
build, old_build = sys.argv[1:]
snapshot, old = root/'reference'/build[:8], root/'reference'/old_build[:8]
manifest = json.loads((snapshot/'client-manifest.json').read_text())
download = json.loads((snapshot/'download.json').read_text())
assert manifest['buildHash'] == download['buildHash'] == build
def identity(path):
    assert path.is_file() and not path.is_symlink(), path
    data = path.read_bytes()
    return dict(path=path.relative_to(root).as_posix(), bytes=len(data),
                sha256=hashlib.sha256(data).hexdigest())
files = []
for item in download['files']:
    source = snapshot/item['path']
    row = identity(source)
    assert (row['bytes'], row['sha256']) == (item['bytes'], item['sha256']), source
    original = next(x for x in manifest['files'] if x['path'] == row['path'])
    files.append(dict(original, **row))
wasm_sha = identity(snapshot/'client.wasm')['sha256']
for group in ('embedded', 'exports', 'analysis'):
    folder = snapshot/group
    assert folder.is_dir() and any(folder.iterdir()), folder
    for path in sorted(folder.rglob('*')):
        if path.is_dir():
            continue
        content_type = ('application/json' if path.suffix in ('.json', '.tmj', '.tsj') else
                        'application/x-ndjson' if path.suffix == '.jsonl' else
                        mimetypes.guess_type(path.name)[0] or 'application/octet-stream')
        files.append(dict(identity(path), contentType=content_type,
            role=('extracted-original-resource' if group == 'embedded' else
                  'original-client-export-or-provenance' if group == 'exports' else 'analysis-or-documentation'),
            sourceWasmSha256=wasm_sha))
license_path = snapshot/'ubuntu-LICENCE.txt'
if not license_path.exists() and (old/'Ubuntu-B.ttf').read_bytes() == (snapshot/'Ubuntu-B.ttf').read_bytes():
    shutil.copy2(old/'ubuntu-LICENCE.txt', license_path)
files.append(dict(identity(license_path), contentType='text/plain', role='font-license'))
assert len({x['path'] for x in files}) == len(files)
manifest['files'] = files
manifest['dependencyCoverage']['confirmed'] = 'Downloaded assets and reviewed embedded/exports/analysis input files'
manifest['dependencyCoverage']['unconfirmed'] = ['Additional deferred/external resources not established by this inventory']
(snapshot/'client-manifest.json').write_text(json.dumps(manifest, ensure_ascii=False, indent=2)+'\n')
print(f'Frozen {len(files)} inputs for {build}')
PY
```

如果新增了其他下载依赖，先将其真实来源、哈希及serveAt登记到清单，并调整上述脚本的下载部分；不能拿未核对的URL或旧build字节冒充新输入。首页是研究证据，应用入口仍是本地 `web/index.html`。新旧本地证据齐备后，执行实际切换：

```bash
# 新规格应已通过schema校验，且完整hash匹配文件名。
node --input-type=module -e 'import {getBuildSpec} from "./tools/protocol/spec.mjs"; getBuildSpec(process.argv[1]);' "$UPDATE_BUILD"
cp "$UPDATE_SNAPSHOT/client-manifest.json" reference/client-manifest.json
python3 - "$UPDATE_BUILD" "$UPDATE_OLD_BUILD" <<'PY'
from pathlib import Path
import hashlib, json, sys
build, old = sys.argv[1:]
raw = Path('reference/client-manifest.json').read_bytes()
assert json.loads(raw)['buildHash'] == build
path = Path('data/client.json')
selected = json.loads(path.read_text())
assert selected['build'] == old
selected.update(build=build, manifestSha256=hashlib.sha256(raw).hexdigest())
path.write_text(json.dumps(selected, indent=2)+'\n')
path = Path('web/index.html')
html = path.read_text()
before = f"window.versionHash = '{old}';"
assert html.count(before) == 1
path.write_text(html.replace(before, f"window.versionHash = '{build}';"))
PY
npm run protocol:generate
npm run protocol:check
npm run verify:reference
node tools/client/adapt.mjs build/runtime
cp build/runtime/client-adaptations.json docs/client-adaptations.json
node tools/client/extract-level-stats.mjs
node tools/client/fly-render-audit.mjs "$UPDATE_EVIDENCE/runtime/fly-render.json"
npm run catalog:generate
npm run catalog:check
npm run behaviors:merge
npm run behaviors:check
npm run compile:world -- "$UPDATE_SNAPSHOT"
```

`compile:world` 读取显式快照，更新 `data/maps/world/`、`index.json` 和 `report.json`。Garden 与其他地图使用同一个索引和编译器。宿主要求索引、内容目录与所选客户端一致，并要求行为包覆盖目录中的全部身份。内容计数或地图结构变化时，先确认真实数据含义，再更新生成器断言及 `data/behaviors/raw/` 中对应的行为条目。

## 6. 分层验收并归档结果

先构建和检查wire，成功后再跑原client浏览器；每次输出放在本次build目录。以下命令会实际检查当前选择的build：

```bash
npm run build:dev > "$UPDATE_REPORT/build.log" 2>&1
ctest --test-dir build/world/native --output-on-failure > "$UPDATE_REPORT/native.log" 2>&1
npm run test:unit > "$UPDATE_REPORT/unit.log" 2>&1
npm run test:recording > "$UPDATE_REPORT/recording.log" 2>&1
npm run test:maps > "$UPDATE_REPORT/maps.log" 2>&1
npm run probe:codec > "$UPDATE_REPORT/codec-browser.log" 2>&1
node tools/client/browser-test.mjs --case '*' --output "$UPDATE_REPORT/browser" > "$UPDATE_REPORT/browser.log" 2>&1
WORLD_NAME_OUTPUT="$UPDATE_REPORT/name" npm run test:name > "$UPDATE_REPORT/name.log" 2>&1
WORLD_FACE_OUTPUT="$UPDATE_REPORT/faces" npm run test:faces > "$UPDATE_REPORT/faces.log" 2>&1
WORLD_WEARABLES_OUTPUT="$UPDATE_REPORT/wearables" npm run test:wearables > "$UPDATE_REPORT/wearables.log" 2>&1
WORLD_ECONOMY_OUTPUT="$UPDATE_REPORT/economy" npm run test:economy > "$UPDATE_REPORT/economy.log" 2>&1
WORLD_TALENTS_OUTPUT="$UPDATE_REPORT/talents" npm run test:talents > "$UPDATE_REPORT/talents.log" 2>&1
WORLD_PASSKEY_OUTPUT="$UPDATE_REPORT/passkey" npm run test:passkey > "$UPDATE_REPORT/passkey.log" 2>&1
```

codec浏览器工具会更新 `docs/protocol/fixtures/codec-original.{json,tsv}`，其本地采集报告固定写入 `reports/local/codec-probe/report.json`；采集后复制该目录到本次 `UPDATE_REPORT`，保留首次采集身份。开始前已在步骤1备份旧规范夹具。检查新夹具的build、manifest SHA和spec SHA，不可把旧观察改标签当新执行结果。

关注Ready/初始化、所有已启用地图、传送与重连、非零删除、移动和相机、战斗/拾取、装备与合成、天赋/Reset、最新HUD昵称、表情和穿戴、Passkey创建/返回登录/重启持久化。Passkey严格持久化比较在真实Ready后使用已有empty fixture隔离偶发战斗XP；不要放宽比较或改生产玩法来消除测试噪声。

基线8dc曾通过native25、unit43、recording91、地图11、浏览器43例，另有昵称4账户、表情10状态、穿戴7样本及Passkey12检查。未来按实际运行统计，不硬写旧计数。失败截图、wire样本、日志移入有明确原因的目录，修复后保留；只重跑受影响检查，结构或公共投影改变时跑完整相关套件。

收尾顺序：

1. 在新快照 README、`reference/README.md`、根 README 和当前协议文档登记实际 build、原件哈希、观察时间及范围。
2. 写 `reports/client-update-<新前缀>.md` 和 `.json`：old/new身份、内容比较、协议差异、修改位置、真实通过/失败结果、证据链接、剩余opaque及不支持full布局。可参考 [8dc迁移报告](../reports/client-update-8dc46ade.md)。
3. 最后补证据/元数据若改变了spec字节，重新 `npm run protocol:generate` 和 `npm run protocol:check`。若改变manifest输入，先重算build清单、复制根清单、更新 `data/client.json.manifestSha256`，再重新采集受影响的规范夹具；不要保留旧SHA。
4. 执行下列最终检查，确认选中build、根/版本清单、生成绑定和夹具身份一致。审阅diff，再按任务要求提交或部署；抓取工具本身不执行这些动作。

```bash
npm run fetch:client -- "$UPDATE_BUILD" --verify
npm run protocol:check
npm run verify:reference
npm run catalog:check
npm run behaviors:check
npm run verify:standalone
git diff --check
git status --short
```

当前schema的JS/Python协议注册表自动读取 `protocol/builds/*.json`，无需手工修改列表；服务端仍只接受 `data/client.json`选中的build。升级异常时使用步骤1的基线及版本控制恢复此次应用选择和代码改动，保留新快照与失败证据，不能只回退hash而继续运行新版writer。

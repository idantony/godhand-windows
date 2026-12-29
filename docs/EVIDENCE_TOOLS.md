# Evidence tools / 证据工具

## Check the starting techniques / 核对初始招式

```powershell
python -B tools/check-ordinary-save-reload.py check-record $SlotFile --room 0x104 --require-default-combos
```

The optional flag also works with the two-process save and reload check.
It requires the selected slot to contain one of the two New Game layouts.
The check compares six technique IDs and levels per set plus its limit,
ignoring the two padding bytes. Without the flag, the report labels the
sets `default`, `empty` or `custom`. A legitimate customized save can
still be used for a route test. This check never edits the card.

双进程存读档检查也支持此选项。启用后，实际选中的存档必须符合两种新游戏配置
之一。检查覆盖每组的六个技能编号、等级和连段上限，忽略两个填充字节。
默认只报告初始、空白或自定义三种状态，自定义存档仍可用于流程测试。
工具只读，不会更改存档。

<a id="clear-card-reload"></a>
## Check a clean launch from a clear save / 核对通关存档冷启动

```powershell
python -B tools/check-clear-card-reload.py $Case --source-profile $OriginalProfile
```

This offline check uses a separate native Windows `--qa-load` run. Supply
the source profile that received the R022 clear save and a case directory
with the following private evidence. Retain the recorded executable locally.

* `plan.json` contains the command array, the executable SHA-256 in `exe`,
  zero-based `slot` and the three file hashes in `inputs` keyed by basename.
* `profile/` contains only the matching record, `icon.sys` and `godh0.ico`.
* `result.json` records the cap exit code in `code`, unchanged-file flag in
  `same`, stop reason in `reason` and SHA-256 of the uncompressed log in `log`.
* `stderr.full.log.gz` contains the complete native trace. By default the
  check requires at least 30 active R100 frames after loading.

The checker reads local evidence without launching the command. It verifies
internal consistency. Logs are unsigned and inputs are synthetic. Keep the
profile, binaries and logs outside the source tree.

离线核对需要原本写入通关存档的目录，以及独立进程的测试目录。后者只放
选中槽位的记录和两个图标、启动计划、结果和完整压缩日志。检查器会校验文件
哈希、通关记录、读取阶段和进入 R100 后的帧数，默认至少 30 帧。它不会执行
日志里的命令。记录未经签名，使用了测试输入，不能据此判定手动流程已通关。

## Enemy Take diagnostics / 敌人受击诊断

The common enemy Take caller emits the existing opt-in `NATIVE_FRONTIER` record
on any rejected callee, including guards without a dedicated probe. It records
the actual source class, original contact parameters and retained reaction
fields. Other enemy sources retain their own dependency/stamp layout; props
and short or absent views remain unknown where fields are unavailable. Position
aliases are read only when their complete vector lies within the declared view.

These project tools support readable source recovery. They do not generate a
finished port or execute guest instructions in the production runtime.

## Standalone Windows check / 独立 Windows 版检查

[Run and verify the hidden R103 keyboard route](../tools/hidden-r103.md)
with a native receipt, a source snapshot and a private copy of the card.
The offline check binds received input, enemy rosters, scene presents and
the captured backbuffer to the same run. Check the HP evidence separately.

用[隐藏窗口路线](../tools/hidden-r103.md)验证普通版读档、前进、攻击和画面呈现。
离线复核只读取已有记录。通过存档副本、输入、敌人名册和截帧核对同一次运行。
出拳是否命中要另外核对目标血量。

## Offline checks / 离线检查

Run these commands from the source tree. Supply a pinned upstream checkout,
its commit, the local ELF, a fresh private report path and an existing CPU case.
Neither command starts the game.

在源码工作树中运行以下命令。先指定上游仓库、固定提交、本地 ELF、全新的私有报告路径和已有的
CPU 回放目录。两条命令都不会启动游戏。

```powershell
python -B tools/frontier-evidence.py --project-root . --source-root . --upstream-root $upstream --pin $commit --elf $elf --address 00274238,0020D140,0020A7E0 --direct-callees --max-direct-callees 8 --summary --output $report
python -B tools/replay-startup-cpu-case.py --check-reference --reference $case
```

`--summary` prints a compact index on stdout alongside the full JSON report.
Check offsets, guards, ambiguous ownership and omitted targets before using a
candidate. For example, the upstream metadata places stop `0020A7E0` inside
`0020A178`. Consult the recorded guard and actor state before grouping stops.

`--summary` 在保留完整报告的同时输出精简索引。先看入口偏移、条件编译、重叠归属和省略数量。
例如上游元数据显示，停点 `0020A7E0` 位于 `0020A178` 内。归类时还要看实际拒绝条件和角色状态。

`--check-reference` checks the starting card, tape against applied samples,
paired trace, comparison range and pinned schedule files. Keep the recorded
comparison range separate from the last completed tick. If an older trace
has no cleanup diagnostic, the result says `not-recorded`. The strict
`--through-last-complete` option still requires recorded cleanup. Validate
an explicit interval on the intended build before extending a short route.

`--check-reference` 核对起始存档、输入带与实际采样、状态记录、既有比较范围和已固定的时序文件。
最后完成的一步可能超出原比较范围。旧记录没有退出清理信息时会标成 `not-recorded`，
正式回放的 `--through-last-complete` 仍要求清理凭证。在目标构建上重新核对明确区间后再接续短路线。

### Short reproductions / 短路线复现

```powershell
python -B tools/summarize-cpu-stops.py $short $long --output $stops
python -B tools/plan-roulette-input.py --reference $opening --command 7 --tail 140 --output $segments
```

The first command groups recorded terminal guards and lists state variants,
input identities and individual replay times. Check excluded cases and compare
the actor, contact and branch conditions. A shared PC alone gives no equivalence.
Use the second command on a verified idle R100/R103 wheel before confirmation.
It reads the choices in that recording and writes a fresh input plan. Pass the
printed `through_tick`, `tick_cap` and file to the replay tool as `--through-tick`,
`--tick-cap` and `--segments`. Verify the new route on the intended executable.
A different card, position or RNG history may exercise another branch.

第一条命令按停点的拒绝条件分组，列出各组的现场差异、输入标识和单次回放耗时。检查被排除的记录，
再核对角色、攻击参数和分支。第二条命令从 R100 或 R103 已核对的轮盘待选状态读取当次选项，
生成新的物理输入文件。把输出的比较终点、总帧数和文件路径交给回放脚本。存档、位置和随机数
可能改变后续分支，短线通过后仍要回跑原路线。

### Motion samples and replay timing / 动作采样与回放时序

```powershell
python -B tools/inspect-motion-cues.py --index analysis/asset-index.json --asset em/em02.dat --verify-disc --rows 98 B8 138 144 150 18C 19C 1AC 1B8 2E0 2E8 4B8 --output $spans
python -B tools/inspect-motion-cues.py --index analysis/asset-index.json --asset em/em02.dat --verify-disc --mot 1ab440 --seq 1ad180 --output $matches
```

To check whether different enemy packs can share the same attack logic, use a
single comparison before adding a placement-specific case.

```powershell
python -B tools/inspect-motion-cues.py --index analysis/asset-index.json --asset em/em0e.dat --compare-asset em/em17.dat --compare-asset em/em1d.dat --rows 69c 6a4 6b0 6dc 6f4 6d0
```

This reads each indexed resource once. The report compares the MOT frame
count, track count and flags, and the exact ordered records in the speed,
sound, interval and effect tables. It ignores changes to file offsets.
`missing` lists absent SEQ columns. A comparison with an undecoded nonempty
table fails. The report contains no original event bytes. For these packs
the ten candidate pairs match. The original dispatcher still restricts
6D0 to runtime 216 after a second far-range draw. Check each actor's own
model, sound bank and effect ownership before changing live code.

Use fresh private output paths. Verify the motion and sequence pair against
the original caller, including the start time, blend, flags and release.
Test the sampled frame and both sides of each interval boundary. Keep
controller input, gameplay state and sound observations as separate checks.
[The interval test helper](../tests/core/attack_interval_fixture.h) expands
the original flag intervals into one value per frame. The EM27 and attached
MD1 tests apply these values to both mirror directions. Use the same owner
and resource checks when the action changes after a hit. The MD1 body hit
and the player's Triangle hit share the six recovery rows. Their collision
sources, RNG and reaction checks remain separate.

[区间测试工具](../tests/core/attack_interval_fixture.h)从原始动作资源逐帧展开标志，
供 EM27 和 MD1 的左右镜像测试复用。受击切换动作后仍要核对动作归属与资源代次。
MD1 撞击和玩家三角键攻击共用六条恢复动作，但碰撞来源、随机数消耗和反应要分别验证。
手动提供动作帧或碰撞记录的测试只证明对应函数的行为，整条路线仍需实际输入回放。

The optional CPU probe setting `--fast-movie-polls` omits host sleeps with
a recorded movie schedule. In one comparison all 9,828 controller and
state samples agreed, but 11 sound observations differed. Use normal
polls for milestone runs. Keep the strict timing comparison enabled.

将结果写到新的本地私有路径。反查动作和序列后，回到原调用点确认起帧、混合、
标志和旧动作释放方式，测试区间边界及相邻帧。分别核对输入、状态与声音观察值。
CPU 探针的 `--fast-movie-polls` 可按已记录的影片时序省去主机等待。
一次对照中，9,828 步输入和状态完全一致，但有 11 条声音观察值不同。
阶段验收仍用正常等待，并保留严格的时序比较。

### Inspecting an attack / 核对攻击来源

```powershell
python -B tools/audit-switch-table.py --elf reference/SLUS_215.03 --give 7,18,25,34 --output $targets
python -B tools/inspect-motion-cues.py --index analysis/asset-index.json --asset em/em04.dat --effects --both-sequences --row 0x8d8 --row 0x8e4 --output $cues
python -B tools/inspect-effect-source.py --iso $iso --core58 --index 29 --index 32 --all-rows --output $effects
```

Use fresh output paths. Give IDs are decimal here. The first report checks eight
switch sites on the pinned ELF. Confirm the index arithmetic, branch and delay
slot at the caller. The second command reads the indexed resource once and
shows both SEQ choices at row +4 and +8. For a single explicit pair use
`--row 0x8e4:0x8ec`. An effect record stores its frame at +4, a sound record at
+0. The last command reads the EST entries for bank 0x58 from CORE part 7.
Check the live queue and selected member again on retry.

输出文件使用新路径。第一条命令按十进制 Give 编号核对八处跳转表，仍需检查调用方的
下标、分支和延迟槽。第二条命令一次读取资源，分别列出动作行 +4 和 +8 两个 SEQ 分支。
特效记录在 +4 存帧号，声音记录在 +0 存帧号。第三条命令从 CORE 第 7 部分读取
0x58 库中的两组特效。实际触发时要核对队列和选中的资源，暂停重试后也要核对。

`summarize-device-actors.py CASE --output FRESH.json` hashes existing launch,
verification and stderr records and groups successful actor submissions by
scene/handle/kind. It preserves raw opacity/flags and missing fields, accepts
both recorded capture schemas, and reports trace/hash problems explicitly.
It neither authenticates the EXE again nor inspects pixels or accepts gameplay;
use the source-identity and capture-export tools for those separate checks.

`plan-draw-skip.py` accepts `--retain-draw-intervals FIRST:END_EXCLUSIVE ...`.
These intervals stay drawn when the proposed omission range or tick cap grows.
Retain previously validated resumption points across framebuffer-feedback and
asset initialization. CPU state4 alone does not prove valid display history.
The resulting schedule still requires an actual matching device run; changing
the schedule must not fabricate renderer history or weaken source checks.

GPU source6's omitted interval ending9203 fails at its first restored scene9053;
the same EXE/CPU/input with drawing retained from9185 matches all9282 states,
including704 scene Presents. Both runs retain their separate identities. This
is evidence for that explicit schedule, not proof that arbitrary gameplay
intervals are safe to omit.

`build-native.py --archive-report FRESH.json` records the selected project and
child working directory, initial source hashes, each linked test's source and
EXE hashes, and the EXE hash immediately before execution. A changed EXE is
rejected before launch, including when executable reuse is disabled. Failure
receipts recheck sources and retain complete combined stdout/stderr in fresh
`FRESH.json.failures/` text files with hashes; the usual step `output` remains a
short tail. Use those private files after a shared build writer releases its
lock: shared step logs may belong to a later run. No binary copies are made.

With `--archive-report`, every actually executed `test-*` process also writes
its complete raw combined stdout/stderr directly to fresh private
`REPORT.json.outputs/` files while the build writer is held. Each `test_output`
record binds path/size/SHA to command, cwd, compiled/execute EXE identities,
compiled sources and the initial source manifest. No EXE/DLL copies are made.
`log` and the JSON output tail remain presentation-only mutable diagnostics;
markers or matching tails cannot authenticate them after another writer runs.
`verify-build-source.py` checks new output bindings and full byte hashes when
present; historical reports without this optional field remain compatible.


- Run `python -B tools/build-native.py --focus mc-file-save` for the native
  save-file regression. Its fixture lives under scratch and needs no private
  ISO or extracted files. ISO-dependent checks resolve the disc baseline when
  selected.
- `--focus mc-save-control` exercises the occupied slot's default No choice
  through the original save control and verifies that all three files match
  their starting bytes. The focused fixture uses the user's ISO.
- [check-replay-checkpoints.py](../skill/ps2-source-port/scripts/check-replay-checkpoints.py)
  checks ordered tick markers in a saved trace or during an isolated replay.
  Use it on fixed input tapes with known title and menu readiness points.
  With `--require-clean-startup-card`, it also checks the ordinary
  `NATIVE_INPUT` trace from tick 1 through the first title. On a writable
  God Hand test card, the scan must run and the startup warning must stay
  closed. Later Load prompts are allowed. Use `--log` to check an archived run.
- The standard Windows executable accepts `--trace-native-input`. Each
  `NATIVE_INPUT` JSON line on stderr records the applied sample and the state
  after that tick. Read the menu fields for readiness and the player fields
  for input response. `scene_serial` tracks the scheduler and
  `scene_presents` counts successful window presents.
  If the game stops at an attached sound failure, the same trace reports
  `NATIVE_ATTACHED_VOICE_FAILURE` with the bank, program and actor state
  captured at the failure. 角色音效引发停止时，普通运行日志会记录音色库、
  音色编号和失败当时的角色状态。
- For a New Game trace with `--observe-enemies FIRST LAST` followed by
  `--observe-r102-room FIRST LAST`, use `tools/replay-r100-newgame-cpu-case.py`
  with `--match-movie-polls` before Direct3D replay. It checks the observed
  launch and log hashes, clean exit, absent card and matched input prefix,
  then records the two diagnostic ranges it omits. Check the fresh run's
  comparison and terminal separately. A Retry press or second tape needs
  its own replay and cannot be dropped when importing the observation.
  带上述两组观测区间的新游戏录像，在 Direct3D 回放前先用该工具重跑 CPU 流程。
  工具核对启动与日志哈希、清理状态、无存档条件和输入前缀，并登记移除的观测区间。
  另行对比新录像的状态和终点。含重试确认或第二段输入的录像不能直接按普通流程导入。
- R100 pad replay accepts the older eight-column CSV and the ten-column
  version ending in `left_trigger,right_trigger`. The older format uses
  zero for both triggers. Trigger-only changes are kept when multiple input
  samples fall between player updates.
  For later rooms, append a numeric `room` column to **every** ten-column
  row. Start in R100 (decimal 256) and use the player update counter from
  the trace across transitions. A single Move can have multiple physical
  samples in the same room. Only the requested room consumes those samples.
  For example, R105 is decimal 261. Observe the first controllable Move
  again if the route or executable changes. The QA host emits
  `QA_ROOM_PAD_STATE` for each applied sample outside R100.
  `verify-r100-device-case.py` compares these samples with the CPU trace
  and checks full coverage of the later-room rows. End a device tape
  within the capture run. Keep diagnostic input that extends beyond the
  run separate from tapes used for verification.
  跨房间录像在十列格式末尾增加 `room` 列，每行都写十进制房间号。R100 为 256，
  R105 为 261。玩家更新计数沿用实际回放的连续值，过场后不要从零开始。
  同一次玩家更新内可记录多次按键变化。显卡验证还会核对后续房间的实际输入、
  暂停期间的按键和每一行是否都被采样。
  Use `tools/make-r100-pad-variant.py` to change the left stick or the right
  trigger over a Player Move interval in a fresh output tape. The end Move
  is exclusive. Compare the observed startup and input traces through the
  last unedited Move before classifying a route change.
- Set `GODHAND_TRACE_XAUDIO2=1` in the test process to record source PCM
  statistics, master gain and source queue completion on stderr.
  [check-xaudio2-trace.py](../skill/ps2-source-port/scripts/check-xaudio2-trace.py)
  joins finite sources by voice ID. It checks nonzero payload and observed
  device progress before a queue empties. Use `--require-muted` to require
  zero master gain throughout the recorded submissions.
- Set `GODHAND_TRACE_WINMM=1` in the test process to trace ADX and movie
  submission and normal completion. [check-winmm-trace.py](../skill/ps2-source-port/scripts/check-winmm-trace.py)
  matches each completed buffer by source, stream and buffer ID. It reports
  nonzero decoded PCM and nonzero submitted PCM separately. Use
  `--require-submitted-nonzero` for a check of the actual payload sent to WinMM.
- `tools/run-ghidra.ps1` exports explicit function probes with the installed
  Ghidra/EmotionEngine language. `-MaxInstructions` accepts 1..65536 and defaults
  to 2048. Reports include the limit, captured count and `disassemblyTruncated`.
  Requested and expanded addresses are normalized to avoid duplicate entries.
- `tools/function-context.py` verifies the report's ELF identity, raw instruction
  bytes/words, function ranges and direct-call targets. Version2 summarizes
  verified static memory operands as register + signed offset + nominal width.
  Register operands alone do not establish class fields, aliases or live values.
  Optional SNR2/REL metadata can identify imports; unresolved calls stay unknown.
- `tools/frontier-evidence.py` accepts a trace or a list of addresses and an
  upstream Git revision. It reports the containing function, the offset from
  its entry, and possible native source locations. Use the exact source snapshot
  from the executable's build receipt for trace line numbers. The address and
  source classification can then guide a comparison with the local disc ELF.
  Each named C body includes its pinned source line and conditional-compilation
  context. Check for a separate assembly reference before reusing a guarded body.
  With explicit `--elf`, opt into `--direct-callees` to locate one layer of
  JAL/external-J targets from the requested hashed spans. `--max-direct-callees`
  defaults to 32 (range 1..128); the report separates requested addresses from
  deduplicated candidates, retains parent queries/sites, and counts truncation.
  Internal JAL and unmapped targets stay candidates; this is not execution or
  reusable-source proof. Discovered targets are not recursively scanned.
  For a separate source-only inventory, use `--project-root ROOT --source-root
  SNAPSHOT --native-motion-calls --output FRESH.json` without upstream/ELF flags.
  It lists native `gh_actor_motion_call_open_parameters_002a8578` call arguments,
  enclosing function/line, source hashes, lexical qualification context and
  nearby address annotations. Zero and nonconstant `release_previous` values
  are review candidates, not established bugs: compare the original caller and
  preserve explicit unsupported cleanup boundaries. The parser balances nested
  expressions but does not preprocess C or prove control flow. Function-level
  earlier checks may not dominate a call; unknown/unscoped symbol lines remain
  visible. `--max-motion-calls` defaults to256 (range1..1024), reports truncation,
  and emits at most16 enclosing controls,32 earlier checks and32 local predicates
  per call. Inputs are limited to256 matching src C/C++ files,4MiB each. No game
  bytes are read or emitted. The default address-lookup output remains unchanged.
  For guest motion-call release evidence, use `--project-root ROOT --source-root
  SNAPSHOT --elf USER_ELF --motion-t1-range 217980:218c48 --output FRESH.json`.
  Repeat `--motion-t1-range START:END` for hexadecimal end-exclusive ranges;
  `--motion-entry VA` adds a known entry boundary. Up to64 ranges/1MiB are allowed.
  The report lists JAL2A8578 sites, locally known t1 values before/after the delay
  slot, its assignment address, and C `release_previous` (`(t1 & 0xffff) == 0`
  after the callee masks its argument at 2A857C). Direct incoming
  targets throughout the file-backed ELF reset local constants, as do transfers,
  entries and unknown clobbers. It does not guess across branches or recover
  unknown indirect entries. Supply function entries/ranges accordingly. This is
  supporting evidence only; no original instruction words are emitted.
  定义位置同时标出条件编译分支和同名汇编引用，方便区分可读源码与原版实际采用的实现。
  给定回放日志或一组地址、上游 Git 版本和本次程序的源码快照，可查出所属函数、
  函数内偏移和本地候选源码位置，再与用户镜像内的 ELF 核对。
- For repeatable input trials, add `--keep-executable` to a single-target
  `tools/build-project.py --windows-report-dir DIR` build. The target receipt's
  `archived_executable` is a verified copy that survives the next shared build.
  需要复跑同一组输入时，在单目标构建中加上这两个选项。回执会记录程序副本的路径，
  构建工具会核对本次源码和程序哈希，下一次增量构建仍可复用同一个构建目录。
- To try a different controller input on the same save, pass `--variant-tape`
  to `tools/replay-startup-cpu-case.py`. End the comparison before the first
  changed input. The receipt records both tape hashes, the first changed tick
  and whether the game consumed it. For ordinary Windows keyboard input, see
  the [keyboard verification guide](../skill/ps2-source-port/references/ordinary-keyboard.md).
  同一存档可用新手柄输入试走另一条路线。报告记录两份输入的哈希、首个变更节拍，
  以及游戏有没有走到该输入。
- The CPU replay receipt includes `terminal_source_stops` when the final
  input and state enclose a diagnostic with the terminal address. Look up
  its file and line in the source snapshot used to build that executable.
  When several callers report the same address, this identifies the check
  that actually ran.
  当多个调用点报告同一地址时，可从回执的 `terminal_source_stops` 查看最后一个
  节拍实际触发的检查，再用对应构建的源码快照核对行号。
  The CPU and Direct3D QA probes share the in-room post-tick inventory
  observation. Read the on-disk save hashes separately when verifying a save.
  CPU 与 Direct3D 验证程序共用进房后的逐帧库存观测。验证写档时另查磁盘存档哈希。
- Run `python -B tools/replay_inventory.py stderr.log` on a finished raw
  controller replay. The report shows the first and last observed keycard
  counts, contiguous tick ranges and changes between adjacent observations.
  A recording without the observer reports `unknown-no-observer`.
  CPU replay receipts contain the same result in `inventory`.
  该工具可直接读取已结束的 CPU 或 Direct3D 手柄回放日志，列出库存观测区间与相邻
  节拍的卡数变化。缺少观测的旧日志会标为未知；CPU 回放回执也包含这份汇总。
- `tools/freeze-source.py` records immutable authored source and checked worker
  inputs. A fresh linked worktree can use `--clean-git-head --resources-from PROJECT`
  to borrow that checkout's toolchain and reference data. Its source receipt
  records the worktree commit, the resource checkout and the disc baseline hash.
  The requested destination appears only after a same-parent staging copy has
  passed all checks, borrowed junctions are ready and its receipt is complete.
  Await the freezer's successful exit before launching a build. An early launch
  sees no destination; failed `.freezing-*` siblings remain diagnostic evidence
  and are not build inputs. Existing live-worktree builds are unchanged.
  新工作树可直接借用项目的工具与私有输入，收据分别记录源码提交、资源目录和镜像基线哈希。
  It also supports verified worker
  bundles. Build reports fingerprint the exact inputs; staged source can come
  from that verified copy while other workers continue editing.
  Worker receipts with absolute paths use their `relative` names and must
  supply each `supersedes` fingerprint or explicitly declare a new file.
  Relative receipts can pin predecessors in the top-level `supersedes` map
  or in each file's `base_sha256`. Supply dependent overlays in order. The
  composer checks each predecessor against the bytes selected so far.
- `tools/rebase-source-overlay.py` moves a pinned text overlay to a newer frozen
  source snapshot. It verifies both receipts and prerequisites, merges disjoint
  edits, and writes a fresh bundle to project scratch. Absolute worker receipts
  also check their relative source and predecessor paths. For a relative
  receipt without a base, `--source-base RECEIPT SHA256` pins the source
  snapshot and verifies its file hashes before the merge. A new file may omit
  the predecessor when the pinned base confirms it was absent. To combine
  changes to different tokens on one line, pass the worker recipe with
  `--tokens` and `--tokens-sha256`. Each replacement must have a unique
  match and the recipe must reproduce the complete pinned worker file from
  its base. Unresolved conflicts fail before publishing a new bundle.
  The `collect` command takes `--base`, `--source` and their SHA-256 pins.
  It packages changed or added files from an already frozen sequence of
  overlays into one checked bundle. Use the result as a freeze or rebase input.
- `tools/record-startup-frontier.py` verifies a completed Windows QA process
  against its source and executable receipts, records the observed original
  stop or native rendering error, and fingerprints its logs and optional raw
  capture. Its output records an unfinished observation.
  Use `--title-load` for a title Load Game QA cohort. It verifies the isolated
  profile path and records the card and UI phases, slot mask and presents.
  `tools/prepare-title-load-qa.py` creates a fresh synthetic slot3 with a valid
  original timestamp and checksum in that scratch profile. Pass
  `--build-scratch` to both the launcher and the recorder when a new execution
  cohort reuses a verified executable from an earlier scratch. The source
  snapshot, compiled executable and runner still have matching fingerprints.
  `inspect-title-graphics.exe ISO --texture 1 49` reads a language texture's
  TIM2 dimensions, palette format and TEX0 even before the renderer admits it.
  Windows builds and native tests share compiled C objects across frozen
  source copies. A changed source or reachable project header changes that
  unit's cache key. Cached object bytes are checked before linking. Both
  builders accept `--object-cache` to select a shared cache and
  `--no-object-cache` for a cold build. Native test executables link against
  one archive of compiled modules. `--focus game-save-roundtrip` exercises
  the real Door map and slot write with an isolated card profile.
  When attached audio fails at the stopping original address, the proof
  records its bank, program, part, flags and delay.
  The QA launcher rejects a mismatch with the snapshot's launcher before it
  reserves outputs, since the execution proof checks those exact bytes.
  Each Windows build keeps `build-report.json` next to its executable. The QA
  launcher and recorders use that report for the selected build scratch, so
  another build of the same source can update the snapshot's latest report
  without invalidating an earlier replay. Use a fresh build scratch to retain
  both executables.
  Full native test runs keep their progress and final result under the selected
  scratch at `logs/native/native-verification.json`. The snapshot's analysis
  copy records the latest terminal result.
  `tools/stage-verified-snapshot.py --check-only` accepts separate
  `--native-build-scratch` and `--windows-build-scratch` paths. Pass
  `--windows-target` to select the Windows report. Verify the frozen inputs
  from both builds before staging.
  `--capture-series` verifies each logged 512×448 world/composite pair against
  its process hash and counts nonblack RGB pixels independently of alpha.
  Compare both surfaces and the logged Fade color when diagnosing a black frame.
  Builds with capture presentation tracking identify which prepared frames
  were presented by the window before the execution stopped.
  `--require-presented-player-damage` checks an original player Take record
  and the same target's HP decrease on successive visible presented frames.
  The QA `QA_SCENARIO_TASK` marker identifies a failed nested task slot and
  Scenario substage when the host reports an original script frontier.
  `GH_ACTOR_FRONTIER` ties the original draw stop to a separate actor handle,
  class, Draw substage and raw root flags.
- Windows startup QA records the current 0202 actor's original placement and
  state bytes in the `QA_ENEMY_PLACEMENT` stderr record when available.
- `tools/build-native.py --focus game-enemy-started-pitch --focus game-om324-started-pitch`
  runs the original-disc voice regressions with a test-only recording transport.
  They verify the PCM and command sequence without opening an audio device.
- `tools/normalize-staged-eof.py` plans or removes reported terminal blank lines
  from Git's staged text only. Other whitespace errors stop it before the index
  changes. It preserves the working tree, frozen snapshots and executable modes.
- `tools/check-test-contracts.py` checks literal C entry-point `argc` assertions
  against the build manifest before compilation. The build runs this check too.
  Conditional, optional or unrecognized contracts remain explicitly unknown;
  the actual tests still validate their arguments and behavior.
- `tools/compare-r100-pad-traces.py BASELINE CANDIDATE --require-baseline`
  checks that the candidate reproduces every recorded baseline gameplay update
  in order. Exit status 2 means the candidate lost coverage or changed gameplay.
  The report locates the first missing update and the first offset change for
  each timeline. Check the terminal replay report for the route's endpoint.

Example using your own prepared input and an installed analysis toolchain:

```powershell
.\tools\run-ghidra.ps1 -ProjectName local_probe -Addresses @('00108AB0') -MaxInstructions 4096 -OutputJson 'E:\godhand_windows\analysis\player-private.json'
python -B tools/function-context.py --report analysis/player-private.json --elf reference/SLUS_215.03 --address 00108AB0 --output analysis/player-context-private.json
python -B tools/check-test-contracts.py
python -B tools/normalize-staged-eof.py
python -B tools/normalize-staged-eof.py --apply --report analysis/new-eof-receipt-private.json
```

Generated disassembly and decompiler reports stay in ignored `analysis/`.
Caches and builds default to `.work/`. The local Ghidra project directory is
`ghidra-work/`. Public source includes no game bytes or tool binaries. Byte verification is evidence provenance, not proof that inferred
C, complete control flow, numerical behavior or gameplay is correct. Separate
native tests and actual execution remain required.

这些工具服务于可读源码恢复，不会直接生成完整移植版。Ghidra 导出器明确记录大函数的
指令上限和截断状态；函数工具核对用户 ELF 的实际字节、调用／导入及静态访存操作。
“寄存器＋偏移”仍需结合调用者和生命周期才能解释为字段，未知项保留未知。
固定源码工具让多智能体继续工作时，验证仍对应同一批准确源码。原始反汇编报告留在
私有 `analysis/`。缓存和构建默认放在 `.work/`，Ghidra 项目放在 `ghidra-work/`。字节核对不能
代替原生测试、实际执行或可玩验收。

同类可复现问题第二次出现时，优先固化成检查或修复工具。行尾工具只处理暂存区中
报告的尾部空行；参数工具会在编译前拦住“测试需要一个文件却传了两个”的明确矛盾。
未知参数约定仍保留未知，两项工具均有回归及真实失败案例验证。


`run-ghidra.ps1` validates each new headless run before publishing its report.
Pass addresses as quoted hexadecimal strings: PowerShell can interpret an
unquoted value containing `e` as scientific notation. The wrapper creates a new
run directory under `.work/ghidra/runs/`, checks logs and the requested function
set, and verifies raw words against the same ELF. A process exit code of zero is insufficient.
Choose a fresh output filename; a failed or repeated probe never replaces an
existing report. `tests/tools/test_validate_ghidra_report.py` covers these failures.

Ghidra 包装工具现在会核对本轮日志、完整函数清单、输出生成时间和实际 ELF 指令字。
地址必须写成带引号的十六进制字符串，避免 PowerShell 把含 e 的地址解析为科学计数。
即使进程返回 0，Java 报错或缺少报告也会失败；已有报告始终保留，请使用新输出文件名。

`tools/inspect-actor-sound.c` audits core sound programs by default. Pass
`--ses se/em00.ses 0 1 2` after the ISO and report paths to inspect those
programs in an isolated SES registry. The report includes program fields,
sample offsets, ADSR and decoded frame counts. It writes JSON only and uses
no audio device. Registry bank 1 in this report is local to the audit.
Use `--ses se/r100.ses --external 0d 35 36` to follow the three gate cues
through their AFD rows to the AFS member offsets and ADX headers.

声音检查工具可用 `--ses se/em00.ses 0 1 2` 核对指定音效表、样本偏移、ADSR 和解码
帧数。报告的 bank 1 是检查工具的临时编号，游戏运行时由原版音效表管理器分配编号。
`--ses se/r100.ses --external 0d 35 36` 可沿 AFD 记录核对开门音效的 AFS 成员偏移和 ADX 头。

`python -B tools/inspect-motion-cues.py --index analysis/asset-index.json --asset em/em00.dat --row 0x518`
reads the selected resource from the local disc and verifies its indexed hash. Repeat
`--row` to list sound records from several clips in one read. Each record preserves
its stored frame, bank, program, flags and variation field. To identify which sample
played, compare these records with the runtime bank lookup and audio submission.

这条命令只从本地镜像读取选中的资源并核对哈希。重复传入 `--row` 可一次查看多个动作的音效记录。
报告保留原表的帧号、音库、音效编号、标志和变体值。核对实际播放的样本时，还需对照运行时音库映射和音频提交记录。

The CPU replay tool reuses the recorded movie poll schedule when its path and hash
are available. For an older recording with only the hash, supply the matching file
with `--movie-polls`. The next recording retains both the path and the hash.

CPU 回放会按记录的路径和哈希复用影片时序文件。旧记录若仅有哈希，用 `--movie-polls` 指定匹配的文件；
新回放会同时保存路径和哈希。

`tools/export-startup-capture.py --proof RECEIPT --output IMAGE.png` converts
the latest nonblack, presented composite to RGB PNG after checking its recorded
capture hash. `--scene` selects a specific presented frame. Use `--layer world`
for the pre-UI surface and label that image accordingly when sharing it.

截图导出默认取最后一个已显示的非黑合成帧，并核对原始像素的哈希。指定 `--scene`
可导出某一已显示帧。`--layer world` 输出叠加 UI 和遮罩之前的场景层。

Use `--ticks 19512 19610 --output NEW_DIRECTORY` to export several captured
ticks from a verified device tail or a full device replay. Full replays need
an explicit tick capture plan and no draw skips. Select increasing ticks from
that receipt. The tool checks their input, state and presentation records.
A tick and its presented scene can have different numbers.

用 `--ticks 19512 19610 --output NEW_DIRECTORY` 可从已核验的图形回放尾段或完整回放
一次导出多张截图。完整回放须事先按步数安排截图，全程不跳绘。按升序选取本次回执中实际捕获的
步数，工具会核对对应输入、状态和画面呈现记录。场景帧号可能与步数不同。

`tools/record-native-milestone.py` consolidates matching private evidence. It
checks source, artifact and report hashes, the executed Windows path, two RNG
reports and the actual hidden/muted QA result. A nonzero unfinished stop needs
an explicit matching `--expected-frontier`; it never becomes playable acceptance.
The output must be a new ignored `analysis/*-private.json`, and existing evidence
is not overwritten. It does not build, launch the game or publish progress.

```powershell
python -B tools/record-native-milestone.py --snapshot '.\.work\snapshots\room-transition-67' --scratch '.\.work\verification\room-transition-67' --output 'E:\godhand_windows\analysis\new-proof-private.json' --expected-frontier 00186928
```

西区的输入回放比对可加 `--require-baseline` 自动检查验收范围。工具会标出首条缺失的
基准记录、首处玩法差异和场景编号偏移。完整路线的终点由回放终止报告确认。
Windows 构建会在可执行文件旁保存 `build-report.json`。回放复用旧构建时读取这份
报告。为每次构建指定新的输出目录，可保留先前的程序和证据。

验收汇总工具核对固定源码、二进制、报告与实际运行是否属于同一批；失败报告、混合
版本和覆盖旧证据都会被拒绝。未完成的停止必须明确指定预期地址；工具只记录事实，
不推算完成比例，不把开发测试通过当成可玩验收，也不会自动推送仓库。

Portable verification profiles can borrow an ISO and FFmpeg without changing
the original files' metadata:

```powershell
python -B tools/borrow-input.py --source 'E:\godhand_windows\own-disc.iso' --destination 'E:\godhand_windows\.work\verification\new-case\portable\game.iso'
python -B tools/borrow-input.py --source 'E:\godhand_windows\.tools\ffmpeg-version\bin\ffmpeg.exe' --destination 'E:\godhand_windows\.work\verification\new-case\portable\ffmpeg.exe'
```

The destination directory must exist and each destination must be new. This
creates file symlinks; Windows needs Developer Mode or a symlink-capable account.
Use it for the ISO/FFmpeg inputs; retain the executable itself in the portable
directory, since ordinary launch canonicalizes the executable path.
Failure never falls back to hardlinks, copies or attribute changes. The output
verifies the link identity, not content provenance. Keep the build receipt and
the existing input hash/pin checks for those separate proofs.

Hardlink creation itself changes the source's NT ChangeTime/link count even
when its content, attributes and last-write time are unchanged. Using a fresh
hardlink for ISO/FFmpeg can therefore invalidate another run's strict input
pins or cached hash. `freeze-source.py` only borrows their directories through
junctions; parallel freezes do not change the contained files' metadata.
Do not ignore ChangeTime differences or restore timestamps to hide them.

普通验收目录借用 ISO/FFmpeg 时使用上述文件符号链接入口，避免重复手写硬链接造成原文件
NT ChangeTime 变化。命令拒绝覆盖已有文件或断链，不复制镜像，不写源文件属性，也不降低
回放的变更检查强度。EXE 的构建收据和输入内容来源仍需分别核对。
## Startup field and handoff comparison

Reuse `skill/ps2-source-port/scripts/compare-replay-prefix.py` with
`--tag QA_R100_STARTUP_MT --require-contiguous --from-tick 0 --before-tick N
--first-difference-per-field --transition-field room --transition-field main`.
This compares raw ticks without rebasing, lists every field's first difference,
and retains each side's first room/main transition before/after records with
line numbers and tick delta. Set `N` to the required exclusive limit; missing
ticks/selected fields remain errors, and absent transitions are explicit nulls.
It reads only the supplied logs and does not run or control a game process.
See the [replay verification guide](../skill/ps2-source-port/references/replay-verification.md).

## Compare a controller variation with the observed end

Before trying another controller tape against a known stop, run
`python tools/compare-pad-prefix.py VERIFIED_CPU_CASE CANDIDATE_TAPE`.
The report gives the first differing tick and controls, and checks every
applied pad sample against the previous run. If the candidate first changes
after that run stopped, changing the tape cannot affect its earlier pad
input. Check the executable, starting card and timing inputs before carrying
over any gameplay result.

For raw CPU replay, `--through-last-complete` can replace `--through-tick`.
The options are mutually exclusive. The runner requires a verified reference,
checks the full trace hash, terminal and continuous raw/state pairs, and excludes
a failed phase-1 tick while retaining a completed phase-0 cap tick. New launch
and verification JSON record the numeric `through_tick` and `comparison_bound`
with reference trace/verification hashes. Invalid or truncated references fail
before creating an output directory or launching a process.

## Compare two input branches

```powershell
python -B tools/compare-cpu-branches.py LEFT_CASE RIGHT_CASE --output NEW_REPORT.json
```

Use this after two CPU replays that start from the same tape, executable
and card and compare through the same tick. The tool checks the recorded
hashes and compares both prefixes against their respective reference
logs. It reports the first differing controller sample and completed
state fields, including player position. Enemy and room comparisons
cover only the reported windows with corresponding observations. Inspect
the terminal records separately. An interrupted update can have partial
side effects.

An accepted door request can precede a change of room by hundreds of
updates. Set `GODHAND_TRACE_NATIVE_INPUT=1` on the QA process to inspect
`QA_DOOR_EVENT` and `QA_DOOR_TICK`. Check the button, action callback,
lock, request result, fade and destination together. The save map can
wait indefinitely for a menu choice. Check the actual room and the
return of player control before reporting a transition.

## Produce a repeatable short route

A certified save and the matching CPU binary can produce a new reference
without an older recording of this slot. The example uses the return from
R102, slot index 2 and the original load menu. Choose a fresh destination.

```powershell
python -B tools/record-slot-reload.py --writer $writer --receipt $receipt --destination $reload --slot 2 --room 0x101 --hp 28 --ticks 850 --sound-through-tick 454 --observe-from 490
python -B tools/summarize-cpu-stops.py --triage --batch $shortBatch --batch $longBatch --output $newReport
```

Use the reference in `reload.json` only after the independent replay passes.
The slot contents are private. Loading a save or choosing Retry can change
the random stream. Compare each route against its own reference, then
confirm the intended change on continuous play. For a completed prefix use
`--through-tick`. Reserve `--retry-raw` with `--observe-before-stop` for
a failed reference with a known last complete tick.

Triage checks receipts and log hashes and reads the last observations to
group similar stops. Inspect the caller, collision source, motion, sampled
flags and retained power before sharing a fix. Keep full verification for
acceptance. See [native test scheduling](native-pipeline.md) for the
optional overlap of linking and ordered tests.

## Reopen a newly written card in a second CPU process

Run the writer recording with `--expect-save-slot N`. In a separate
`replay-startup-cpu-case.py` invocation, use the original load recording as
`--reference` and add `--profile-from-writes RECORDED_WRITE FRESH_WRITE`.
Both arguments identify complete CPU writer case directories. The first must
have produced the card used in the original load recording. The second supplies
the actual bytes copied into the new process's card directory.

The runner checks the writer's completion frames, on-disk record checksum,
icons and other slots for each card. Two valid writes may differ in their
Windows timestamps and resulting checksums. The load still has to match the
requested input and state comparison. Inspect `written_card_source` in the load
receipt for both writers' verification hashes and the launch receipt hash.
Use the title-load trace and active room to establish how far the reader got.

## CPU Game Over observation and explicit Retry variants

`probe-startup-cpu.exe` keeps its existing arguments. Set
`GODHAND_QA_GAME_OVER_TRACE=1` on the child process to reuse the existing
`QA_NATIVE_STATE` / `QA_REPLAY_RESOURCES` observations after zero HP, on state
changes and periodically. `retry_ready=1` comes from the original cockpit's
active panel, phase and Retry choice; zero HP alone is not a menu witness.

For a separate New Game `--pad-tape` experiment, explicitly set
`GODHAND_QA_GAME_OVER_RETRY=1`. The existing `QAGameOverRetryProbe` waits for
that menu, uses the native Z-to-Cross input mapping once, verifies both mapped
press and release, and observes the continue counter, same-room handoff, new
UI epoch and restored HP. `QA_CPU_RETRY` describes CPU observations and always
sets `presented:false`; it is not a Windows presentation test. With no suffix,
the probe stops at the first observed reloaded scene.

Optionally set `GODHAND_QA_RETRY_PAD_TAPE` to an explicit post-reload physical
tape in the existing nine-column tick format (`tick buttons lx ly rx ry lt rt
connected`). Its local tick starts at zero and is bound to the observed reload
tick, not a guessed clock. The existing parser validates it. The probe records
the actual applied samples as `QA_R200_APPLIED`, advances the normal native
input path, and waits until all samples complete or a real frontier occurs.
Keep the original tape, suffix provenance, new launch/environment, actual
press/release and card verification separately. Label any newly authored
release/neutral tail as a new plan rather than an old measured record.

All switches are absent by default and affect only the developer CPU probe.
The standard Python replay runners sanitize QA environment variables, so these
experiments require an explicit archived developer launch. Base controller
`QA_R100_PAD_STATE` records do not describe an added keyboard Cross or a
post-reload override; use the full `QA_NATIVE_STATE` input fields and applied
suffix records for those intervals. Completion certifies the bounded probe,
not a defeat, room transition or complete gameplay route.

### Ordinary Windows media observations

The zero-argument Windows program exports actual audio-exit waits and Movie0
frame/EOF poll indices only with `GODHAND_TRACE_NATIVE_INPUT=1`. The stderr
markers retain the existing `QA_SOUND_EXIT_WAIT` and `QA_MOVIE0_READ_POLLS`
formats for `sound_exit_schedule.records()` and
`movie0_polls.recorded_movie_polls()`. Ordinary wait rows additionally identify
`origin: ordinary-observed`; their raw and exposed readiness are identical.
These are measurements, with no schedule consumption, hold, injected readiness,
or playback delay in the ordinary build. A Movie0 record requires successful
real EOF after 90 frames; incomplete movies do not produce a completed record.
Existing reader limits still apply and may reject an unusually slow measured
movie rather than relabel it as a reusable QA schedule. Preserve the original
ordinary launch, log, executable receipt and input trace with any derived tape.

### Replaying ordinary Windows input

Run `python tools/export-ordinary-input-tape.py --process TRIAL/process.json --destination CAPTURE`
on a completed, traced, zero-argument window run with an unchanged memory card.
The exporter checks the ordinary executable and both process logs against their recorded hashes.
It uses the digital word and four controller wire bytes sampled each tick. Those bytes also
represent keyboard movement. The exported tape chooses an equivalent controller value for each byte.
The companion `window-port.txt` records focus and port connection on each tick.
Recordings from before the wire bytes were logged cannot be exported.

For a loaded card, the [ordinary CPU replay](ordinary-input-cpu-parity.md) clones the
matched slot, replays the recorded input and verifies both sets of file hashes.
For an absent card, the ordinary launcher creates an empty directory before starting the scheduler.
Give the CPU probe a new empty directory in `ISO FFMPEG EMPTY_PROFILE TICKS --raw-new-game-tape CAPTURE/input.txt`.
This mode draws the card-menu inputs from the recording.
Set `GODHAND_QA_WINDOW_PORT_TAPE` to the companion file to replay focus and connection changes.
Use the ordinary trace's measured movie and sound schedules for timing-sensitive comparisons.
Compare `CAPTURE/comparison-reference.log` and the CPU stderr with `watch-replay-prefix.py`
through the recorded tick count. The reference contains observed Windows state, including RNG,
HP, position and scene serial. Its pad samples are the exported equivalents. A recorded
native frontier can be reproduced in this workflow. Present counts come from the original window.


### CPU finite title-audio acceleration

`--finite-title-audio-from-window` finds the checkpoint in an ordinary
recording with a single measured title-audio release. It follows the title's
exit states back to the final frame before teardown. On a saved-card load the
destination can be known for several frames. The runner checks that the load
completed. If the title menu remains live until the audio release poll, it
also checks the selected destination, the occupied slot mask, load phases
3 through 5 and the menu closing on that poll.
Two keyboard captures selected R100 at ticks 445 and 446 respectively.
The CPU must then confirm the real device drain and match every recorded input
and state. Use explicit timing or full pacing for other recordings.

For repeated ordinary-window comparisons, pass `--static-reference CASE` to
`replay-ordinary-input-cpu.py` with an earlier verified ordinary or R100 pad
replay. The tool keeps the ISO and decoder open during the new run. It reuses
their verified hashes only when the file identities, timestamps and native
change times match. The launch receipt records the number of static bytes
read for hashing. Distinct portable copies still require the same content hash.

`replay-ordinary-input-cpu.py --finite-title-audio TICK ROOM` opts into a single
real finite-source drain at an already observed title-state4/phase0 checkpoint,
before sound-exit begins. For the recorded ordinary empty-card R100 route the
verified checkpoint is `445 0x100`; its original sound-exit read occurs at448.
The existing QA host waits at most3000ms for actual queued finite mono sources,
without advancing host ticks, RNG, input, engine nodes, or manufacturing readiness.
The ordinary executable and game logic have no new control. The probe accepts
`--raw-new-game-tape TAPE --qa-wait-title-finite-audio TICK ROOM`; the new raw mode
requires both explicit values. Historical raw-R200 defaults remain compatible.

Use the same authenticated source, raw input, port states, Movie0 and actual
sound-exit recording and compare every raw/state field including RNG. The tool
requires one successful bounded gate/readback and the normal strict comparison;
wrong context, timeout, remaining queued sources or changed engine count fail.
It cannot be combined with `--window-cadence`. A different title choice, source
set, Movie0 schedule or checkpoint needs its own strict verification. If this
real readiness strategy diverges, retain the recording and use the existing
full cadence; do not shift input ticks or fabricate ready values. This option
only removes wall-clock pacing; it does not imply more gameplay progress.

### Return-to-title soft-reset prefix

The native30B420 continuation waits each original SyncV on an independent
QueryPerformanceCounter/Sleep elapsed-time boundary at the nominal NTSC field
interval1001/60000s. This is a documented native elapsed-time surrogate, not a
PS2 field interrupt or a measured display-vblank phase; one30Hz host update is
never treated as onefield. It does not add host input ticks, GlobalTask visits,
frame RNG or scene updates. Its
supported prefix reuses registry/model/aux release (including the already empty
case), black background, four global-fiber cancellations, and movie stop/idle
provider closure. The native FFmpeg backend owns every process/pipe/wave buffer
per track and has no persistent codec worker; its finish boundary requires all
tracks closed. The original flag mask and fade stop then execute. At `2CA040`
the host releases linked sound requests, drains the driver, resets sound tables
and closes the three sample heaps and codec providers. `QA_SOFT_RESET_TABLES`
records CORE, PL00 and BGM0 registration flags in that order before and after
cleanup. The three `closed` values refer to both room heaps and the persistent
heap. The R101 Game Over No CPU replay also executes the subsequent disc and
card services and reaches warm sound initialization at `2C9F58`.
`NATIVE_SOFT_RESET_STEP` (QA or optional ordinary trace) records actual completed
services; pending SyncV completion is reflected in its independent boundary count after
the elapsed interval. A reached sound boundary is not a usable title restart.

### Finding allocations that survive a soft reset

Pass `--heap-origins` to `replay-startup-cpu-case.py` when the recorded route
stops during soft reset. Keep the matching build PDB beside the archived test
executable to resolve function names locally. The test host captures caller
addresses when the native heap allocates and reports just the blocks still
live at the stop. `heap-origins.json` groups those blocks by call site, keeps
their pointer and size, and must account for the full heap balance. An
unresolved symbol is printed as `?` beside its executable-relative address.
Pointer values identify owners within one process. Use the call site, the
matching executable and the original allocation arguments to establish the
corresponding arena.

### CPU cadence tail (QA only)

`replay-startup-cpu-case.py --window-cadence-from-tick N` runs fast until
1-based tick N, then establishes a fresh wall-clock anchor and uses the existing
30000/1001 Windows cadence. It is mutually exclusive with full `--window-cadence`.
Neither default nor full cadence changes. The host reports the actual start,
paced tick count and elapsed tail; the runner authenticates these observations.
No ready signal is changed: strict input/state/RNG, Movie0 and real sound-exit
records must still match. A suitable start is recording-specific; if readiness
diverges, retain the first difference and use full cadence.

Add `--window-cadence-through-tick M` to pace only the inclusive 1-based
post-tick interval N..M, then resume the original fast replay path. M requires
N and must fit the input cap. This changes wall-clock scheduling only: actual
audio readiness still must satisfy the recorded sound-exit protocol. The runner
clears inherited cadence settings and requires `QA_CPU_WINDOW_CADENCE_RANGE`
with requested bounds, actual first/last paced ticks (zero if unreached), actual
count, and elapsed time frozen after the last paced sleep. Early stops report
only reached ticks. Binaries lacking that proof are rejected; full cadence and
unbounded from-tick retain their previous contracts. Interval timing includes
host work between paced ticks and is not a GPU or controlled performance test.

`replay-cpu-routes.py --plan PLAN.json --receipt RECEIPT.json --destination FRESH
--jobs 2` runs separate retained tapes against one pinned CPU executable. Each
raw route may explicitly include `tick_cap`, `window_cadence_from_tick`,
`window_cadence_through_tick`, `observe_enemies: [FIRST, LAST]` and
`observe_r102_room: [FIRST, LAST]`. These options preserve each route's own
comparison prefix and measured movie/audio schedules. Conflicting pacing,
invalid ranges and options on the older R100 pad format are rejected before
launch. The batch also verifies the requested bounds in each actual launch
receipt; it never treats omitted pacing or observations as inherited settings.
All selected routes execute even when another independent route fails.

For a failed raw reference, save the following array next to the reference
directory. A relative path is resolved against the plan file.

```json
[{"name":"timed","reference":"previous/timed","through_last_complete":true,"match_movie_polls":true,"observe_before_stop":48}]
```

```powershell
python -B tools/replay-cpu-routes.py --plan $plan --receipt $receipt --destination $batch --jobs 1
python -B tools/summarize-cpu-stops.py --batch $batch --output $report
```

The plan inherits the recorded cap when omitted. Preflight checks each distinct
tape and rejects an impossible cap before starting workers. The example checks
the complete prefix and records both enemy and room observations from 48 ticks
before the old failure through the cap. Use `observe_from_tick` for an absolute
start. Do not mix these shortcuts with explicit windows. Repeat `--batch` to
compare local raw batches. Review excluded cases, state variants and the first
new failure. A tick cap only marks the end of the chosen input interval.
Timing ratios help order investigations across routes. To measure a speedup
use identical inputs, recording options and end conditions on both runs.
For a voice failure use the request and sequence evidence from the same tick.
A `seq_claim` has no verified record origin. The earlier `frame_sound` can
belong to another call.

失败的原始手柄录入可用上面的简写。相对路径从计划文件所在目录算起。省略上限时沿用原值。
工具先逐份核对录入哈希和长度，超限会在启动前报错。示例核对上一次完整结束的所有步骤，
从旧停点前 48 步开始同时记录敌人和房间。可用 `observe_from_tick` 指定起点，两种简写与
显式窗口互斥。重复传入 `--batch` 可比较多组结果。优先复现耗时最短的同类问题，核对每个
变体和被排除的记录。到达输入上限不能证明过关。要测优化幅度须保持输入、采样和终点一致。
声音错误按同一步的请求及序列核对，`seq_claim` 仅表示请求自报，`frame_sound` 可能是更早的缓存值。


### Reusing a recorded approach / 复用旧路线的操作

```powershell
python -B tools/align-pad-route.py $case --tick 9778 --donor $older --search 13335 13418 --frames 480 --tolerance 1.2 --output $freshPlan
python -B tools/replay-cpu-routes.py --plan $freshPlan --receipt $receipt --destination $freshBatch --jobs 1
```

Use completed raw/state pairs from local recordings with clean shutdown.
The tool checks both tapes against their applied inputs and recorded trace
hashes. It compares the last eight player positions and actions in the same
room, then ranks eligible approaches by RMS distance. The search bounds are
inclusive state ticks. Input index N follows tick N. Keep the printed source
hashes and bounds with the private plan. This is an input proposal only.
Recheck the reference prefix, facing, enemy actions and result in a fresh run.

两份录像都要有正常清理记录。工具核对输入、逐帧状态记录的哈希与配对顺序，
默认比较同房间连续八帧的动作和位置。搜索起止都包含在内，选误差最小且能提供
所需完整输入的片段。只复制手柄操作，保留原路线到指定帧为止。私下保留输出的
来源哈希和区间，重新回放核对前段、朝向、敌人行动及实际结果。

### Checking native edits and replaying failed recordings

```powershell
python -B tools/check-native-syntax.py src/core/game_actor_sequence.c src/core/game_enemy_move_knockdown.inc tests/core/r103_em14_fall_take_fixture.inc
python -B tools/replay-cpu-routes.py --receipt $receipt --retry-raw "wake=$wake" --retry-raw "turn=$turn" --observe-before-stop 96 --destination $fresh --jobs 2
```

The syntax check invokes the project compiler's Clang frontend without
acquiring the build lock or writing objects. It resolves fragments through
sibling includes, checks each owning C file once and uses test include paths
for test programs. Pass the owning C file for other layouts. Run the relevant
native tests and replay on a frozen build after this check. The object cache
follows headers included by nested fragments. A volatile time macro in that
chain disables reuse for the affected translation unit.

The second command accepts failed raw recordings. Supply an archived CPU
receipt, two previous case directories and a fresh result directory. Each
case retains its own input cap and movie polling. Comparison covers the last
complete tick. Room and enemy observations begin 48 ticks before the failed
tick by default. The example uses 96. The generated `plan.json` is saved
before replay. Use `--plan` to repeat it or mix different observation windows.

语法预检不占构建锁，也不生成目标文件。工具会沿同目录的嵌套引用找到需要检查的 C 文件并去重。
跨目录引用请直接指定所属 C 文件。预检后仍需运行定向测试，并在冻结版本上核对录像。
对象缓存会继续追踪片段内引用的头文件，依赖中有时间宏时禁用该编译单元的缓存复用。

批量复测可直接传入多个失败的原始手柄录像目录、归档的 CPU 构建凭证和新输出目录。
各条路线沿用各自的输入上限与影片轮询，逐步比对到旧录像最后完整的一步。
默认从停点前 48 步开始观察房间和敌人，示例改为 96 步。运行前自动保存 `plan.json`。
不同输入格式或不同观察范围仍可使用 `--plan`。

### Compare controller branches / 批量试手柄输入

In a fresh raw `--plan`, add an inline `segments` list to each route with
an explicit `through_tick`. For example, save this array next to the
`recording` directory. Run the command above with `--plan branches.json`
in place of the retry and observation arguments.

```json
[
  {"name":"back","reference":"recording","through_tick":6661,"observe_from_tick":6625,
   "segments":[{"frames":27,"ry":-32767},{"frames":685,"buttons":32768,"pulse_every":9}]},
  {"name":"left","reference":"recording","through_tick":6661,"observe_from_tick":6625,
   "segments":[{"frames":27,"rx":-32767},{"frames":685,"buttons":32768,"pulse_every":9}]}
]
```

The batch validates all edits before starting a worker. Each child compares
the original input and state through tick 6661 and observes the variant from
6662. The cap defaults to the end of the edits. Keep the emitted segment
files, expanded pads and separate route logs. Use a fresh batch for variants.
`results.json` reports batch wall time, per-route elapsed time and, on new
raw runs, replay time, CPU permit wait and pad hash. Parallel times overlap.
Use `tools/summarize-r103-arena.py CASE` to check both HP values at the
same tick within one room epoch. An observed extension has no prior match.

在原始手柄路线的 `--plan` 中为每条分支写明 `through_tick` 和 `segments`。
将上述数组存为录像文件夹旁的 `branches.json`，把批量命令中的重试和观察参数换成
`--plan branches.json`。工具会在启动前检查所有分支。示例比对到 6661 步，之后分别尝试
后闪、左闪和连续出招，默认跑到输入段末尾。分支请用新目录，保留生成的输入、日志和摘要。
`results.json` 分开记录整批用时、单路耗时、回放耗时、并发名额等待及手柄输入哈希。
并行任务耗时有重叠。竞技场摘要中的 `boss_hp` 按房间轮次记录同一步的双人血量。
不同步的最低值不可相加。新探索的部分只作观察。

Compare several arena routes with both enemy observations and
`GODHAND_QA_R103_WAVE_TRACE=1`. The report keeps each attempt separate.

```powershell
python -B tools/summarize-r103-arena.py --batch $left $right --output $report
```

Check `integrity` first. `minimum_total_player_alive` reads the three HP
values on one tick. In `bosses_by_stamp`, compare `first_zero_hp` with
`first_dead_poll_true`. The latter includes the room clock. Check comparison
coverage for each event. `first_all_dead` requires both complete masks
and an explicit confirmation on one poll. Check the exit separately.

多条竞技场回放可用上面的批量命令比对。录制时需开启敌人观测与房间脚本跟踪。
先查 `integrity`，再看各轮次 `minimum_total_player_alive` 中同一步的三方血量。
`bosses_by_stamp` 分开记录每名敌人首次血量归零与房间首次确认死亡的时点，并标明
比对范围。只有同一次轮询的两个掩码均完整且明确确认双 Boss 死亡，才会记录
`first_all_dead`。另行核对离场与房间切换。

To reconstruct the next MT draw for a focused test, run
`python -B tools/inspect-replay-rng.py CASE_A CASE_B`. This reads the
terminal state of each CPU replay in one bounded scan. Block zero starts
after the initial twist. A candidate is unique only within the searched
range. Check the consuming call in the game before attributing a draw.

`inspect-replay-rng.py` 可一次读取多条 CPU 录像的终点，离线定位随机数序列。
第 0 块从首次状态更新后算起。唯一匹配只在搜索范围内成立。归因到某次判定前，
还要检查实际的调用顺序。

### Native test executable reuse

`build-native.py` has an explicit `STANDALONE_QA_SOURCES` descriptor for reviewed
CRT/header-only and self-stubbed QA programs. These recipes link their test
source without the unused native archive or broad project `-I` roots. A changed
registered source path or added transport fails for review; a new unresolved
production function fails the real link. All other programs keep their existing
archive/transport/include recipe. Reuse still authenticates every input of the
actual recipe and executes every selected test. `compiler_recipe` in an archived
compiler step preserves its expanded response-file words; `process_executed`
still distinguishes a reused executable from a real compiler invocation.

Archived reports retain each reuse decision while the native writer still owns
its inputs: the previous receipt hash/source and optional `mismatch` distinguish
recipe, dependency bytes, include-name catalogs and binary inputs. Aggregate
`miss_reasons` and `mismatch_components` count programs; component counts can
overlap. These fields explain decisions without changing authentication or
skipping actual test execution. Older reports lack this breakdown; a later
shared EXE or receipt cannot reconstruct their original miss reason. Changing
the reuse helper itself changes its authenticated protocol and rebuilds older
receipts once.

`build-native.py --reuse-test-executables` explicitly opts into authenticating
an existing test EXE in the SAME stable `build/native` root before skipping its
compiler/linker process. Every selected test still runs. The default remains the
original compile/link path until full-suite wall-clock evidence supports a change.
It adds only dependency/receipt metadata, not another EXE cache.
`--no-test-executable-reuse` explicitly selects the default path; `--no-object-cache`
also disables reuse. No hardware/audio/game testing is added implicitly. The first
opt-in build collects compiler dependency receipts and can cost more; legacy
outputs without this dependency evidence are rebuilt rather than adopted blindly.

The key binds the exact raw test/header/include bytes (no Git/EOL normalization),
compiler-generated `-MD` dependencies including system headers and `.inc`,
command/ABI/assertion flags, special recording transport objects, native archive,
ObjectCache toolchain identity, helper protocol and source-root identity. Header
search namespaces, including supported parent paths resolved via `-I`, prevent
new earlier headers from silently shadowing the captured graph. Existing EXE
bytes are checked before reuse and after tests. Final source SHA authentication
is shared with the builder, without using mtime to decide source equality.
Unknown macro/embedded/include mechanisms, unbounded/private search roots,
time-dependent sources or unverified toolchains rebuild. Cache receipt write
failure degrades to rebuilding on a later run; actual input changes fail.

Reuse is intentionally conservative across worktree/snapshot paths and after any
native archive content change. For best repeat speed use the same immutable
snapshot and stable output root. A Git-clean file with different LF/CRLF bytes
is a different compiler input. Source changes during a build invalidate its
receipt. Reports distinguish reused compile/link steps (`process_executed:false`)
from real test execution; cumulative step seconds are not wall-clock duration.

The shared `build-project.py` wrapper forwards both explicit policies. A separate
`--reuse-frozen-test-executables` opt-in accepts equivalent **clean Git freezes**
across source roots. It actually compiles new test EXEs with the unique
`-ffile-prefix-map=SNAPSHOT=.` mapping and publishes a versioned equivalence
receipt only after all checks pass. An older EXE/receipt is never promoted.

Both original and current snapshot directories and their source Git repository
must remain available. Every authored raw SHA-256, manifest, Git tree/blob and
supported text/EOL rule is verified; additional or replaced authored namespace
entries fail closed. Only relative test-source recipes and a bounded known flag
set are certified. The normalized key replaces the one exact mapping and
project-local dependency/catalog names; external paths, actual dependency bytes,
include shadows, binary object/archive bytes, compiler identity and EXE content
retain their checks. Raw LF/CRLF differences still rebuild. Unmapped paths,
unknown recipe options, file naming directives, macro includes, volatile or
embedded-input mechanisms do not receive an equivalence receipt. Default
`--reuse-test-executables` continues to reject other worktree/snapshot roots.
Every selected test executes even when its compile/link process is reused.

### Declared replay checkpoint diagnostic

`python -B tools/diagnose-replay-realignment.py baseline.log replay.log
--before-tick 10098 --checkpoint-tick 625 --stable-span 1 --ignore-field scene`
reports the original strict first difference, the complete records at a declared
checkpoint, agreement for every tick of the requested span, and the first later
field-level difference. The default tag is `QA_NATIVE_STATE`; another continuous
JSON stream can be selected with `--tag`. Tick numbers are never rebased.

The existing strict comparator remains unchanged. Exclusions are explicit and
apply only to checkpoint/post-checkpoint diagnostics; the report still includes
the strict checkpoint and later strict differences. A one-tick span establishes
only that checkpoint, not a stable period or an accepted prefix. If the declared
span differs, no subsequent realignment claim is produced. Gaps, duplicate ticks,
truncated records and missing excluded fields reject. A strict mismatch returns
exit1 even if the projected checkpoint agrees; invalid evidence returns65.
The report hashes the actual captured input bytes. It does not run the game,
change input, ignore earlier failures for acceptance, or infer corrected logic.

The measured device replay also accepts `--skip-draw-intervals FIRST:END_EXCLUSIVE ...`
for up to eight sorted QA omission intervals. The existing single-interval option
is unchanged. Every omitted tick must be a ready gameplay frame; original host
updates and CPU Draw/packets remain active. Keep at least32 drawn ticks between
intervals, retain transition warmup explicitly, and retain16 drawn final ticks.
Sparse captures after multiple intervals require12 prior successful tail Presents.
The receipt separates omitted ticks from actual Presents and checks independent
native Present counters across intervening transitions. This is bounded tail
rendering evidence, never a claim that the entire route was drawn.

### Frozen source and build identities

`python -B tools/summarize-cpu-frontier.py CASE --output FRESH.json` reads one
existing CPU case and prints a short diagnosis inventory. It reuses the saved
`comparison.json` first difference; it does not recompute or accept a prefix.
The JSON retains the last CPU voice, enemy/player stop, completed-call fields,
plain PCM descriptor/sample metadata, and request/lifecycle observations with
line numbers. A queued event is associated only by the returned original handle;
an unrelated earlier queue never becomes a later failed request's submission.
That stage describes the last recorded request, not an inferred identity with
the separate CPU voice context or enemy stop.
Missing, malformed and partial tags stay explicit. Crossing a tick predicts no
cue, frame, actor state or callback. Prepared/submitted observations never prove
audibility. Only stderr tags are summarized; the input log is fingerprinted.
An adjacent retained-build receipt/report supplies recorded executable and source
identities. `--source PATH` optionally overrides its recorded source path for a
read-only compiled-input hash check; this is not full frozen-cohort verification.
The command never executes logged commands, reads game assets, edits eligibility
or launches a replay. Without `--output` it writes stable JSON to stdout; an
explicit output must be fresh. See `verify-build-source.py` below for full checks.

`python -B tools/verify-build-source.py --snapshot SOURCE
--native-report native.json --windows-receipt BUILD/receipt.json
--launch replay/launch.json --output FRESH.json` checks a frozen cohort without
building or executing it. Each report/receipt/launch option can be repeated.
It rehashes every authored snapshot file, checks native initial/final inputs,
successful steps and recorded compilation/execution identities, and checks each
Windows receipt's adjacent build report and retained executable. Native shared
executables need not remain on disk: their same-run recorded identities are
checked, so later shared writers cannot be mistaken for the tested executable.
Native reports without actual execution identity are rejected.

Modern `argv`/`exe_sha256` and legacy `command`/`input_sha256[command[0]]`
launches must name a retained executable belonging to a supplied Windows receipt.
An explicit CPU receipt hash must match a supplied CPU receipt. The fresh JSON
records full versus focused native status separately; failure returns1 with a
reason. This validates source/build identity only, not gameplay or pixel results.

Reviewed standalone-only native focus runs also omit preparation of the unused
native module objects/archive. The existing explicit standalone link contracts,
complete source snapshot capture, public-header check, executable authentication,
actual test execution and final source/output verification remain mandatory.
The report records `native_module_preparation` and lists only prepared modules
and declared artifacts; an old shared archive is never claimed as this run's
output. Full builds and any focus containing an ordinary archive-linked test
still prepare and authenticate the complete native archive as before. This is a
focused tooling saving, not a change to ordinary/full test executable reuse.

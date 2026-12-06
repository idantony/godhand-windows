# Build and inspect / 构建与检查

Run these commands from the repository root.
请在仓库根目录执行以下命令。 [Project status / 项目现状](../README.md)

### Prepare and build

The repository contains authored source, tests and tools. Supply your own ISO.
No game binaries/assets, BIOS, private SDK, tool binaries or credentials are
included. The patched input is version-bound; a different release needs its own
baseline and source verification.

```powershell
.\tools\bootstrap-toolchain.ps1
python -B .\tools\prepare-inputs.py --iso 'X:\your\God Hand.iso'
python -B .\tools\build-native.py --scratch '.\.work\builds\test-tools'
python -B .\tools\verify_rng.py
```

For the complete shared build, run `python -B tools/build-project.py`. It first
runs native module verification, then builds the main Windows program and all
Windows inspection tools. The two stable roots are `.work/builds/main` and
`.work/builds/test-tools` in the canonical project, sharing `.work/cache` so
unchanged core objects compile once. Use `--only main` to build the program or
`--only test-tools` to verify modules and build the inspection tools.
For a local iteration, `--only model-qa` (or another inspection target)
builds just that tool. `--only windows-tools` builds all inspection tools.
The entry supports `--jobs 4`, `--hardware-audio` and `--movie-codec PATH` and updates
existing outputs. `GODHAND_WORK_ROOT` can override the canonical work root.
For milestone verification, add `--windows-report-dir FRESH_DIR` to keep each
target's build report, executable hash and console output from that run.

运行 `python -B tools/build-project.py` 会先执行原生模块验证，再构建 Windows
主程序与全部 Windows 检查工具。正式产物固定在主项目
`.work/builds/main`，测试及工具固定在 `.work/builds/test-tools`，共用
`.work/cache`，未变化的核心对象只编译一次。`--only main` 或
`--only test-tools` 分别用于单独构建主程序，以及验证模块并构建检查工具。
日常调试可以用 `--only model-qa` 等目标名称单独构建一个检查工具，也可以用
`--only windows-tools` 一次构建检查工具。两种方式都复用原构建目录和缓存。
支持 `--jobs 4`、`--hardware-audio` 和 `--movie-codec PATH`，重复运行会更新
已有产物。`GODHAND_WORK_ROOT` 可覆盖主项目工作目录。
阶段验收时加上 `--windows-report-dir 新目录`，即可一起保存各目标本次构建的报告、
可执行文件哈希和控制台输出。

The optional Windows presentation target needs Windows SDK x64 import libraries
for D3D11/DXGI/D3DCompiler, a hardware D3D11 device and an audio device. Movie0
requires an explicit FFmpeg executable; the tested build is Gyan FFmpeg9.0.2
essentials, distributed separately under its own license. Pass its path below.

The window, model and UI renderers select one hardware adapter for the process.
They prefer a D3D11 feature level 11.0 NVIDIA adapter, with other capable
hardware available as a fallback. Set `GODHAND_D3D11_ADAPTER_INDEX` to a DXGI
adapter index to select it explicitly. The startup log records the selected
vendor, device and LUID.

To launch the shared build, double-click `godhand-windows.exe` in
`.work/builds/main/build/windows-native`. Place one game ISO in the project
root and one FFmpeg installation under `.tools/ffmpeg-*/bin/ffmpeg.exe`.
For a portable installation, place the executable, one game ISO and
`ffmpeg.exe` together in a writable folder. Both layouts open a visible
window and use `saves/slot0` in the project root or portable folder. On
first launch the program creates an empty card there.

To select a different ISO, card or FFmpeg, supply their paths explicitly.
Unicode paths are supported.

```powershell
python -B .\tools\build-project.py --only main
& '.\.work\builds\main\build\windows-native\godhand-windows.exe' `
  --iso 'X:\your\God Hand.iso' --profile 'X:\your\native-profile' `
  --ffmpeg 'X:\tools\ffmpeg.exe' --show
```

The native profile directory represents card slot0. A missing directory takes
the original no-card path. Startup reads the original per-save header files
and validates their version. Title Load restores the verified R100 test profile.
Save I/O has separate checks; complete game progression remains under development.
Use WASD for movement and the arrow keys for the D-pad. Z maps to Cross,
X to Circle, C to Square, Escape to Triangle and Enter to Start. The original
ELF tables determine logical confirm and cancel.
Use `--trace-native-input` to write the accepted input and resulting menu,
room and player state to standard error. It also records the cumulative
number of scene presents. To collect this trace on a no-argument launch,
set `GODHAND_TRACE_NATIVE_INPUT=1` in the launching process's environment.
The R100 QA pad reader accepts both recorded CSV formats, including the
version with analog triggers.
With explicit paths, use `--show` to display the window. `--muted` silences only
this program's output while retaining actual device processing/completion.

Exit code **4** reports an unfinished execution frontier. It is expected at the
current unfinished scenario boundary and never means the game is complete. `--prefix`
selects the bounded first-MC-frame developer check. Scheduler visits are not
proof of complete original frame timing.

For the explicitly synthetic, hidden startup acceptance check:

```powershell
python -B .\tools\build-windows.py --target startup-qa --scratch '.\.work\builds\test-tools'
& '.\.work\builds\test-tools\build\windows-startup-qa\probe-native-startup.exe' `
  --iso 'X:\your\God Hand.iso' --profile 'X:\your\native-profile' `
  --ffmpeg 'X:\tools\ffmpeg.exe' --hidden --muted --qa-new-game --max-ticks 2000
python -B .\tools\build-native.py --scratch '.\.work\builds\test-tools' --hardware-audio --movie-codec 'X:\tools\ffmpeg.exe'
```

`--qa-confirm` and `--qa-new-game` exist only in the separate QA target. Real rendering/audio/video
consumers are required; unknown operations stop at explicit frontiers.

For a fast logic replay, build `--target startup-cpu-qa` and run
`probe-startup-cpu.exe` with the ISO path, FFmpeg path, absent profile path
and positive tick limit in that order. It drives the same title
and battle input, records completed packet frames, and reports the first
unsupported original operation. This target uses muted XAudio2 for sound
effects and collects drawing packets without presenting a window.

For a controlled R003 graphics replay, freeze the source and build the frozen
`startup-qa` target. Run `tools/run-startup-qa.py --r003-controlled` with that
`--snapshot`, the `--build-scratch` used by the build, and a fresh `--scratch`.
The probe uses the original R100 A38 destination at the title handoff. Its
report records presented R003 frames and EV02 cuts. Use `--capture-frame` to
select a scene serial and `--capture-count` to retain consecutive frames.
To inspect the same room's scheduler and drawing packets quickly, append
`--r003-controlled` to `probe-startup-cpu.exe` after the tick limit.

For the R102 presentation replay, run the `startup-qa` executable with
`--hidden --muted --max-ticks 7300 --qa-r102-capture` and add
`--qa-capture FILE --qa-capture-count 16`. Give this replay a fresh profile.
This option enables the test-only R105 gate and exit setup.
To reproduce the saved route, create a checkpoint with the CPU QA executable
using its usual arguments, a fresh empty card directory and `--r102-save`.
Pass a copy of that profile to `startup-qa` with `--qa-load --qa-r102-walk`
and `--qa-capture FILE --qa-capture-count 36`. The game reads the checkpoint
through its original title menu.

On Windows, the card backend stages each save file in its slot directory.
A successful close publishes the complete file. The isolated regression
`python -B tools/build-native.py --focus mc-file-save` runs without an ISO.

| Directory | Purpose |
|---|---|
| `src/`, `tests/` | Recovered source, native backends and meaningful checks |
| `tools/` | Input preparation, repeatable builds and inspection |
| `docs/` | Curated public progress |
| `skill/ps2-source-port/` | Independent reusable skill and resumable notes |
| `reference/`, `analysis/` | Private input/evidence, excluded from Git |
| `vendor/`, `.tools/` | Pinned upstream and local tools, excluded from Git |

Builds, caches and logs default to the ignored `.work/` directory in the
project. Scripts accept alternate scratch and compiler paths. Original game
data remains read-only. Attribution:
[NOTICE.md](../NOTICE.md).

Next work continues the first battle and its exit, then verifies the subsequent
scene, in-game saving and full progression through the original game.
Local commits retain rollback points. Public pushes mark substantial milestones.


### 构建与运行

按上方英文段落的准备、构建和运行命令操作，替换为自己的 ISO、原生存档目录及
FFmpeg 路径。公共仓库不含游戏程序/资源、BIOS、私有 SDK、工具二进制或密钥。
Windows 窗口目标还需要 Windows SDK 的 x64 图形库、D3D11 硬件和音频设备。
窗口、模型与 UI 渲染器在同一个进程中使用同一块显卡。默认优先选支持 D3D11 功能级别 11.0
的 NVIDIA 显卡，也可回退至满足要求的其他显卡。设置 `GODHAND_D3D11_ADAPTER_INDEX` 可以按
DXGI 索引显式选卡。启动日志会记录厂商、设备编号和 LUID。
标准 Windows 程序接受含中文等 Unicode 字符的 ISO、存档和 FFmpeg 路径。

双击 `.work/builds/main/build/windows-native` 下的 `godhand-windows.exe` 即可打开游戏窗口。
将一份游戏 ISO 放在项目根目录，并将一份 FFmpeg 安装在 `.tools/ffmpeg-*/bin/ffmpeg.exe`。
便携使用时，把主程序、一份游戏 ISO 和 `ffmpeg.exe` 放进同一个可写文件夹即可。
首次启动会在项目根目录或便携文件夹下创建空记忆卡目录 `saves/slot0`，以后沿用此目录。

也可以显式指定 ISO、FFmpeg 和存档路径。此时加 `--show` 显示窗口，`--muted` 仅静音本程序。
显式指定的存档目录不存在时，程序走原版无卡分支。标题读档已验证恢复 R100 测试档。完整流程仍在开发。
Windows 存档后端在槽目录中暂存各文件，成功关闭后提交。执行
`python -B tools/build-native.py --focus mc-file-save` 可在无需 ISO 的情况下验证写档和恢复。
WASD 移动，方向键对应十字键。Z 对应叉键，X 对应圆圈，C 对应方块，Esc 对应三角，
Enter 对应 Start。确认和取消由原版 ELF 映射表决定。
加上 `--trace-native-input` 可在标准错误流记录已接收的输入、更新后的菜单与场景状态，以及
实际呈现的场景帧累计数。无参数启动时，可在启动进程的环境中设置
`GODHAND_TRACE_NATIVE_INPUT=1` 获取相同记录。
R100 手柄回放工具兼容八列和十列记录，十列格式保留模拟扳机。

当前以退出码 **4** 报告下一个尚未接通的原始调用，并非游戏完成。独立 `startup-qa` 目标才
包含合成输入选项 `--qa-confirm` 和 `--qa-new-game`；生产目标没有该选项。真实图形、音频或视频消费失败
会明确停止，不用空回调假装完成。

快速逻辑回放使用 `--target startup-cpu-qa`。运行 `probe-startup-cpu.exe` 时依次传入 ISO、
FFmpeg、一个不存在的存档目录和正整数 tick 上限。该工具复用标题和战斗的测试输入，
记录完成的绘制指令帧，并报告第一个尚未接通的原始调用。工具以静音 XAudio2 处理音效，
收集绘制指令时不呈现窗口。

单独验证 R003 画面时，先冻结源码并构建该快照的 `startup-qa` 目标。用
`tools/run-startup-qa.py --r003-controlled` 指定 `--snapshot`、构建时的
`--build-scratch` 和新的 `--scratch`。回放在标题交接处使用原版 R100 A38
目的地，报告实际呈现的 R003 帧和 EV02 镜头。用 `--capture-frame` 指定画面帧号，
用 `--capture-count` 保存连续帧。
需要快速查看同一房间的调度和绘制指令时，在 `probe-startup-cpu.exe` 的 tick 上限后
追加 `--r003-controlled`。

复现 R102 画面时，给 `startup-qa` 可执行程序传入
`--hidden --muted --max-ticks 7300 --qa-r102-capture`，并用
`--qa-capture FILE --qa-capture-count 16` 保存画面。请使用新的存档目录。
该选项启用测试用的 R105 门与出口起始状态。
要复现读档路线，用空白存档目录运行 CPU QA，并在参数末尾加 `--r102-save` 写出存档。
将这个存档目录的副本传给 `startup-qa`，使用 `--qa-load --qa-r102-walk` 和
`--qa-capture FILE --qa-capture-count 36`。游戏会经原版标题菜单读取存档。

构建、缓存和日志默认保存在项目内由 Git 忽略的 `.work/` 目录。原镜像始终只读，
原始反汇编等私有恢复证据及外部工具二进制保存在本地。
自制源码核验工具见 [证据工具说明](EVIDENCE_TOOLS.md)。
独立 [PS2 移植 skill](../skill/ps2-source-port/SKILL.md) 随开发维护。

原加密标题 BGM 已逐样本匹配独立 vgmstream 输出；真实资源测试也覆盖附属 ADPCM
音效与原随机音高。世界绘制保留原共享 OT 顺序、材质和打包坐标，完整 16 位 XY 覆盖
通过独立逐像素检查。原行走／跑步状态及 PL00 动画根位移已通过分项测试，平台模拟量
输入仍在接线。开场最终合成画面已验证淡入、对话姿态和镜头切换，下一段剧情调度和
战斗仍在恢复。

接下来继续首战和开门流程，验证后续场景、游戏内存档和完整游戏流程。
本地提交保留回退，大节点才推送。当前状态见 [进展数据](progress.json)。

Run `python -B tools/build-project.py --only native-tests` to run just the
native suite in the shared test build. Add repeated `--focus TEST` options to
run selected checks. The same command accepts the hardware, codec, reference
WAV and archive options used by the full build.

只跑原生测试可用 `python -B tools/build-project.py --only native-tests`。
用一个或多个 `--focus 测试名` 选择专项检查，继续复用共享构建和缓存。
音频设备、解码器、参考 WAV 与报告归档沿用全量构建选项。

### Replay a recorded R100 CPU session / 重跑 R100 的 CPU 记录

Pass the directory of a prior empty-card run, the archived CPU build receipt,
and a fresh output directory. Use the original disc image and recorded input.
从已有的空卡新游戏记录重跑时，依次传入参考目录、CPU 构建回执和新的输出目录。
程序从参考记录读取原镜像与输入文件的位置。

```powershell
python -B tools/replay-r100-newgame-cpu-case.py --reference $oldRun --receipt $cpuReceipt --destination $newRun
```

In `comparison.json`, `replay_observation` identifies the old and new actors
at the stop and the first recorded player update past the previous sample.
Inspect the matched fields and scene offset when evaluating progress.
`verification.json` records the process exit, input checks and terminal
state. The runner hashes the disc once per replay and keeps its handle open. Add
`--match-movie-polls` to repeat the exact 90 frame reads and EOF read captured
by a recent QA build. The tool checks the actual decoder reads on replay and
carries the verified schedule into subsequent runs from that recording.

比较结果 `comparison.json` 记录两次停在哪个对象、越过旧采样点后的首次更新和血量。
判断玩法进展时可同时查看各字段的首次差异与场景帧偏移。进程退出、输入校验和终态
见 `verification.json`。每次回放校验镜像时仅读取一遍，并持续持有文件句柄。 新版 QA 会记录实际读取 90 个影片帧和到达文件末尾的时点。用
`--match-movie-polls` 可复用这份时序，工具会比对解码器的实际读取记录。后续从
这份回放继续时会自动继承已核对的时序。

To freeze the current clean committed source without maintaining overlay lists:

```powershell
python -B tools/freeze-source.py --clean-git-head --destination E:/godhand_windows/.work/verification/FRESH/source
```

This opt-in mode inventories tracked authored files from HEAD, requires no
tracked changes or nonignored untracked files, and verifies HEAD/tree and Git
blob identities before and after copying. It additionally checks worktree
bytes against Git clean/EOL rules even for assume-unchanged files. Authored
inputs use the public source scope and binary/size rules. The receipt retains
HEAD, tree, blob identities, exact copied source SHA256 and verification status.
Committed additions and deletions need no manual overlay list.
The full native suite checks its selected `reference/` directory before
compiling: `SLUS_215.03`, `render/face_hm00.tm2`, `model/om0e.scr` and
`overlays/r207.rel` must exist. An incomplete borrowed directory reports all
missing fixtures immediately; it is not populated or redirected automatically.
`reference/.gitkeep` is recorded as a borrowed tracked path, rather than a
missing authored file. Existing tool/reference junction and disc-baseline
rules remain in use; ignored private trees are not enumerated or copied.
This flag cannot be combined with base/overlay/rebase options. Existing modes
retain their behavior. A concurrent change leaves failed scratch without a
successful snapshot receipt; retry with a fresh destination.

Ordinary failure tracing through `GODHAND_TRACE_NATIVE_INPUT=1` now distinguishes
the two enemy Take guards that share `0020A7E0`. Its `NATIVE_FRONTIER` summary
records bounded actor/contact context and explicit unknowns without enabling QA
or changing default zero-argument behavior. See
[ordinary frontier summaries](native-frontier-summary.md).

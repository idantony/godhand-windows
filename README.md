# God Hand — Windows Source Port / Windows 源码移植

[English](#english) · [简体中文](#简体中文)

## English

An unfinished native Windows source port of the original PS2 game. The project
recovers readable original behavior and replaces platform services, following
the OpenGOAL approach. The standalone program loads the user's own game data;
it does not ship a PS2 emulator or use a gameplay remake.

**Current verified milestone: source `b79dd46`, 439 actually executed native tests
/ 1,300 build-test steps passed.** Main, CPU and waypoint programs build from
that frozen source. All 1,708 authored files and 1,385 native compile inputs are
authenticated. The CPU executable is byte-identical, with the same complete
827-file compile-source map, to the executed `1145506` build. Those retained
launches keep their original identity; the final change corrects a sound fixture.

| Route on this CPU executable | Measured result | Remaining boundary |
| --- | --- | --- |
| R100 New Game | 15,001 shared Move observations match; tick17,500/frontier0 | Gene naturally defeated; no room clear |
| R101 paired grab and death | All19,200 input/state pairs match; original D6 and two B4 requests reach native submission; Retry becomes ready | Gene0/key1; confirmation and complete room reentry are not verified by this run |
| R101 other counter recording | All18,831 pairs match; original MD0 CORE7 is prepared at18,832 | The following CORE134 request stops before that frame's voice update; new CORE7 submission is not claimed |
| R102 two transform requests | All9,199 /9,240 pairs match; correct original initial motions and complete registered220 construction | Next frames9,200 /9,241 stop at the special-environment service; door closed |

The transform uses its own MD0/TM3 resource, original330HP selection, initial
flags, shadow, collision, effects, behavior and hit areas. Room scripts count
live actors: creating the new enemy changes the observed count1→0. This is not
a room clear. CORE5 now uses the original AFD0 stereo24kHz ADX/71,689 frames;
the earlier placeholder ADPCM path is corrected. Pending sound keeps its
captured source generation; real same-address replacement tests reject renewal.

Separate `c6d11e5` Direct3D evidence matches all9,199 inputs/states and records
646 scene Presents plus186 card-interface Presents. World/composite scenes
9,047–9,049 are captured. A separately versioned QA observer experiment preserves
all six image hashes. The birth image has body gaps/dark triangles; zero child opacity and
parent submission are observed, but complete model appearance remains unverified.
This earlier device build is kept distinct from the final CPU/native suite.

Game tests request **10% per-process Windows volume** and read it back before
output. Silent tests stay software-muted; other apps and master volume are left
alone. CPU packets, actual GPU presentation and audible playback have separate
acceptance scopes. No full R100 clear, R101 exit or complete game progression is
established by this milestone.

### Build and run

Supply the version-bound game ISO. The repository contains authored code and
tools; original game data and installed dependencies stay private.

```powershell
.\tools\bootstrap-toolchain.ps1
python -B .\tools\prepare-inputs.py --iso 'X:\your\God Hand.iso'
python -B .\tools\build-project.py --only main
```

Double-click `.work/builds/main/build/windows-native/godhand-windows.exe` with
one ISO in the project root and FFmpeg under `.tools/ffmpeg-*/bin/ffmpeg.exe`.
Explicit ISO, profile and FFmpeg paths are also supported. WASD moves; Z/C/X/Esc
map to Cross/Square/Circle/Triangle, and Enter to Start. Exit4 reports an
unfinished native operation. This remains a development build.

[Detailed build, launch and QA commands](docs/BUILDING.md) ·
[Measured progress](docs/PROGRESS.md) · [Machine-readable state](docs/progress.json) ·
[Evidence tools](docs/EVIDENCE_TOOLS.md) · [Attribution](NOTICE.md)

Builds use two shared roots, `.work/builds/main` and `.work/builds/test-tools`,
plus a shared cache. The full suite still executes every selected test when
verified executable reuse is enabled. The latest run reused453 build programs
and rebuilt6; these include optional build targets and are not test counts.
`tools/summarize-cpu-frontier.py CASE --output FRESH.json` summarizes recorded
frontier/source/voice observations without running or repairing the game.

The independent [PS2 source-port skill](skill/ps2-source-port/SKILL.md) is maintained
for reuse. [Earlier README and measured routes](https://github.com/idantony/godhand-windows/blob/c320866350a1be981fc5bb9519000331f029be3e/README.md)
retain their own versions. Local commits preserve rollback; public pushes mark
substantial verified milestones.

## 简体中文

这是尚未完成的《神之手》PS2→Windows 原生源码移植。项目采用 OpenGOAL 式方法，恢复可读的
原游戏行为，并替换平台服务。独立程序加载用户自己的游戏数据，不打包 PS2 模拟器，也不重做玩法。

**当前验收节点 `b79dd46`：439项实际执行的原生测试、1,300个构建／测试步骤全部通过。**
主程序、CPU及航点程序均从同一冻结源码构建；1,708份源码文件与1,385份原生编译输入已核验。
CPU程序与实际运行的 `1145506` 字节完全一致，827份编译源码映射也相同；原进程记录仍保留原身份，
最后一次变更修正了旧声音测试夹具。

| 本CPU程序的路线 | 实测结果 | 尚未完成的部分 |
| --- | --- | --- |
| R100新游戏 | 15,001条共享Move记录一致；17,500步／frontier0 | Gene自然死亡，未清场 |
| R101配对抓取与死亡 | 19,200条输入／状态全部一致；D6及两次B4均到达原生音频提交，Retry变为可确认 | Gene0HP／钥匙1；本轮未验收确认后完整重进房间 |
| R101另一条反击录带 | 前18,831条一致；18,832步真实MD0 CORE7完成准备 | 随后的CORE134请求阻塞本帧音频更新，未声称新CORE7已提交 |
| R102两种变身请求 | 前9,199／9,240条一致；正确原登场动作及注册220构造完成 | 下一步9,200／9,241停于特殊环境服务，门仍关闭 |

变身角色使用自己的MD0／TM3资源，保留原330HP选择、标志、阴影、碰撞、特效、行为和受击区域。
房间脚本按存活数计算计数，新角色生成使观测值1→0，不能当成清场。CORE5已修正为原AFD0双声道
24kHz ADX／71,689帧，原先的占位ADPCM路径已纠正。延迟音频保留首次捕获的资源代；真实同地址
换代测试会拒绝用新资源续用旧请求。

独立 `c6d11e5` Direct3D验证匹配9,199条输入／状态，实际呈现646场景帧及186读卡界面帧，并保存
9,047至9,049场景的世界／合成层。另行版本化的QA绘制观察实验中，六张图像哈希保持一致。出生帧存在身体缺口
和暗色三角；已观测到新角色零透明度、旧角色仍提交，但尚未验收完整模型外观。图形版本与最终CPU／
原生测试版本分别记录。

测试对游戏进程设为 **Windows音量10%** 并在输出前回读；静音测试继续软件静音，不调整其他程序
或主音量。CPU绘制指令、真实GPU呈现和实际可听分别验收。本节点未证明R100完整清场、R101出口
或整部游戏流程完成。

### 构建与运行

准备对应版本的ISO，执行上方构建命令。公共仓库保留自制源码与工具，游戏数据及依赖安装保持本地。
主程序位于 `.work/builds/main/build/windows-native/godhand-windows.exe`；项目根目录放一份ISO，
FFmpeg置于 `.tools/ffmpeg-*/bin/ffmpeg.exe` 即可双击启动，也可显式指定ISO、存档和FFmpeg路径。
WASD移动，Z／C／X／Esc分别对应叉／方块／圆圈／三角，Enter对应Start。退出码4表示尚未接通的
原始调用，当前仍是开发版本。

[详细构建、启动及检查命令](docs/BUILDING.md) · [验收进展](docs/PROGRESS.md) ·
[进度数据](docs/progress.json) · [证据工具](docs/EVIDENCE_TOOLS.md) · [来源与许可](NOTICE.md)

主程序与检查工具分别使用两个固定构建目录，共享缓存。启用认证后的执行文件复用时，每项选中的测试
仍实际执行；本轮复用453个构建程序、重建6个，包含可选编译目标，不是测试数量。
`tools/summarize-cpu-frontier.py` 可用一次命令汇总已有阻塞、源码与声音阶段记录，不重跑或自动修改游戏。
独立 [PS2移植skill](skill/ps2-source-port/SKILL.md) 持续维护。
[较早README及实测记录](https://github.com/idantony/godhand-windows/blob/c320866350a1be981fc5bb9519000331f029be3e/README.md)
保留各自版本；本地提交用于回退，大节点才公开推送。

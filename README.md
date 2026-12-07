# God Hand — Windows Source Port / Windows 源码移植

[English](#english) · [简体中文](#简体中文)

## English

An unfinished native Windows source port of the original PS2 game. The project
recovers readable original behavior and replaces platform services, following
the OpenGOAL approach. The standalone program loads the user's own game data;
it does not ship a PS2 emulator or use a gameplay remake.

**Current verified milestone: source `eafbfcbf`, 441 actually executed native tests
/ 1,305 build-test steps passed.** Main, CPU and Direct3D QA programs build from
the same frozen source. All 1,725 authored files and 1,399 native compile inputs
are authenticated; the kept CPU and device programs have 829 and 857 inputs.
The comparisons below repeat retained native recordings; they are not PS2
hardware-equivalence measurements.

| Route on this CPU executable | Measured result | Remaining boundary |
| --- | --- | --- |
| R100 New Game | 15,001 shared Move observations match; tick17,500/frontier0 | Gene naturally defeated; no room clear |
| R101 counter and getup | All18,929 input/state pairs match; original ground/counter/getup chain and normal AI continue | Gene11HP/key1 at the cap; no room exit |
| R101 Retry | All20,500 pairs match, including confirmation and fresh room reentry | Retry resets the room; it does not establish a clear |
| R102 two transform requests | Prior9,257 /9,240 pairs match; complete frames reach9,282 /9,283 with Gene100/new enemy330HP | Next9,283 /9,284 stop at effect cleanup `300628`; door closed |

The new form now runs original wake/wait/idle behavior on its own MD0/TM3,
with shared environment, terrain, scene AT and ambient effects. In one actual
R102 run, the original E2 benefit returns completely at9,265: the original
award marker records `3E2`, Heat fills, and the selected `0:DE` sound reaches
native submission. This does not establish the item's complete retirement.

Same-source Direct3D evidence matches all9,282 input/state pairs and records
704 scene Presents plus186 card-interface Presents. Five world/composite pairs
include the actually presented final scene9,132. The new form is opaque, with
its body/legs visible; a card billboard obscures its head, so complete appearance
remains unverified. A failed omission schedule is retained separately; the
successful run preserves drawing history across the transformation.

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
verified executable reuse is enabled.
`tools/summarize-cpu-frontier.py CASE --output FRESH.json` summarizes recorded
frontier/source/voice observations without running or repairing the game.
`tools/summarize-device-actors.py` summarizes recorded successful submissions;
the draw-skip planner can explicitly retain required drawing intervals.

The independent [PS2 source-port skill](skill/ps2-source-port/SKILL.md) is maintained
for reuse. [Earlier README and measured routes](https://github.com/idantony/godhand-windows/blob/c320866350a1be981fc5bb9519000331f029be3e/README.md)
retain their own versions. Local commits preserve rollback; public pushes mark
substantial verified milestones.

## 简体中文

这是尚未完成的《神之手》PS2→Windows 原生源码移植。项目采用 OpenGOAL 式方法，恢复可读的
原游戏行为，并替换平台服务。独立程序加载用户自己的游戏数据，不打包 PS2 模拟器，也不重做玩法。

**当前验收节点 `eafbfcbf`：441项实际执行的原生测试、1,305个构建／测试步骤全部通过。**
主程序、CPU及Direct3D检查程序来自同一冻结源码；1,725份源码文件与1,399份原生编译输入已核验，
CPU和图形程序分别绑定829、857份编译输入。下表对照的是保留的原生回放，不是PS2硬件等价测量。

| 本CPU程序的路线 | 实测结果 | 尚未完成的部分 |
| --- | --- | --- |
| R100新游戏 | 15,001条共享Move记录一致；17,500步／frontier0 | Gene自然死亡，未清场 |
| R101反击与起身 | 18,929条输入／状态全部一致；原地面、反击、起身及后续正常AI运行 | 截止时Gene11HP／钥匙1，未到出口 |
| R101重试 | 20,500条一致，包含确认Retry及完整重进房间 | 重试复位不等于清场 |
| R102两种变身请求 | 前9,257／9,240条一致；完整帧推进至9,282／9,283，Gene100、新敌人330HP | 下一步9,283／9,284停于效果清理`300628`，门仍关闭 |

新角色已使用自己的MD0／TM3执行原唤醒、等待和待机行为，并接入共有环境、地形、场景AT与持续特效。
一条实际R102回放在9,265步完成原E2收益调用：原奖励字段记录`3E2`、能量补满，实际选择的`0:DE`
音效进入原生播放队列；这不代表道具的完整退场生命周期已完成。

同源Direct3D验证匹配9,282条输入／状态，实际呈现704场景帧及186读卡界面帧，保存五组世界／合成层，
包括真正呈现的最终场景9,132。新角色已不透明，身体和双腿可见；卡片遮挡头部，完整外观仍未验收。
失败的跳绘安排单独保留，成功回放保留了变身前后的必要绘制历史。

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

主程序与检查工具分别使用两个固定构建目录，共享缓存。启用认证后的执行文件复用时，每项选中的测试仍实际执行。
`tools/summarize-cpu-frontier.py` 可用一次命令汇总已有阻塞、源码与声音阶段记录，不重跑或自动修改游戏。
`tools/summarize-device-actors.py` 汇总已有成功绘制记录；跳绘计划工具可显式保留必须绘制的区间。
独立 [PS2移植skill](skill/ps2-source-port/SKILL.md) 持续维护。
[较早README及实测记录](https://github.com/idantony/godhand-windows/blob/c320866350a1be981fc5bb9519000331f029be3e/README.md)
保留各自版本；本地提交用于回退，大节点才公开推送。

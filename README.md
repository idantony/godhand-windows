# God Hand — Windows Source Port / Windows 源码移植

[English](#english) · [简体中文](#简体中文)

## English

An unfinished native Windows source port of the original PS2 game. The project
recovers readable original behavior and replaces platform services, following
the OpenGOAL approach. The standalone program loads the user's own game data;
it does not ship a PS2 emulator or use a gameplay remake.

**Two R100 New Game routes defeat the first enemy.** At tick 5,200 Gene
has 44 HP after repeated Square inputs and 60 HP after a sidestep and
Triangle. Enemy 0 reached zero HP at ticks 4,151 and 3,838 respectively,
then left the active list. The main Windows and CPU QA programs were rebuilt
from `3e2714e1`. All 441 native tests passed in 1,305 build and test steps.

**R102 on a prepared save.** A kick breaks a wooden door and exposes enemies
inside. On `f170ba57`, Direct3D replay matched the CPU run for all 12,210
input and state pairs. It presented 1,743 scene frames, skipping two earlier
drawing intervals. Two other routes each recorded two defeats by tick 12,991.
The separate progression gate still requires at least six defeats and other
room and player conditions.

The ordinary Windows run below was measured separately on `12edf864`.
It launched without arguments on an empty test profile, reached
R100 and accepted movement and Square through its own window. It presented 1,700
scene frames and closed normally at tick 1,868. A separate checker verified the
capture and input logs after the driver rejected an unfamiliar completion label.
Physical controller input and a full room clear remain unverified.

Earlier CPU checkpoints recorded in `0e4b5943` follow.

| Route | Measured result on the CPU QA program | Remaining boundary |
| --- | --- | --- |
| R100 New Game | 15,001 player updates match through tick 17,500 | Gene was defeated |
| R101 counter and getup | 18,929 input and state pairs match | Gene has 11 HP and one key at the cap |
| R101 Retry | 20,500 pairs match through confirmation and reentry | Retry resets the room |
| R102 from a prepared save | The E2 benefit and transformed enemy routes match 10,000 and 9,650 pairs respectively | One defeat recorded, door closed |
| R102 close combat | After the last Triangle input at tick 11,641, the count reaches two at 11,738. Enemy 2 leaves at 11,780. Gene has 36 HP at 12,991 | The door needs at least six defeats and additional room and player conditions |

The transformed enemy now uses its own assets for retreat, recovery, attack
and effects. The comparisons use recorded native runs. PS2 hardware parity
and continuous progression between rooms remain open.

The Direct3D replay matched all 12,991 input and state pairs. It presented
4,413 scene frames and 186 card-interface frames, with 18 pairs of world and
composite captures. Two early draw intervals were skipped. The final combat
sequence was drawn continuously. Trails now preserve vertex depth until pixel
interpolation. Their appearance and the lower-left HUD still need comparison
with the original game.

Game tests set the Windows session for the test process to **10%** and read
it back. Silent tests stay software-muted. Actual listening and physical
controller checks are separate from automated playback.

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

**R100 新游戏已有两条路线击败首名敌人。** 连续出拳和侧闪接三角键两条路线中，
编号 0 的敌人分别在第 4,151、3,838 步生命归零，随后离场。跑到第 5,200 步时，
Gene 分别剩 44、60 点生命。Windows 主程序和 CPU 检查程序已从 `3e2714e1`
重新构建，1,305 个构建和测试步骤中包含的 441 项原生测试全部通过。

**R102 预备存档实测。** Gene 踢碎木门后可以看到屋内敌人。`f170ba57` 的 Direct3D
回放与 CPU 运行的 12,210 组输入和状态全部一致。前段跳过两段绘制，实际呈现 1,743 帧场景。
另两条路线跑到第 12,991 步时各记录两次击破。用于推进关卡的出口门仍需至少六次击破，
并满足其他房间和玩家状态条件。

普通 Windows 程序的实测来自较早的 `12edf864`。当时使用空白测试存档零参数启动，
进入 R100 后通过窗口接收了键盘移动和方块键，共呈现 1,700 帧场景，在第 1,868 步正常关闭。
测试脚本未识别短路线的完成标签，独立检查器随后核验了画面和输入日志。实体手柄和完整清场仍待验证。

下表保留 `0e4b5943` 记录的较早 CPU 实测结果。

| 路线 | CPU 检查程序实测结果 | 尚未完成的部分 |
| --- | --- | --- |
| R100 新游戏 | 跑到第 17,500 步，15,001 次主角更新一致 | Gene 被击败 |
| R101 反击与起身 | 18,929 组输入和状态一致 | 截止时 Gene 剩 11 点生命和一把钥匙 |
| R101 重试 | 20,500 组一致，包括确认重试和重新进入房间 | 重试会重置房间 |
| R102 预备存档 | E2 收益和变身敌人两条路线分别匹配 10,000 和 9,650 组 | 只记录到一次击败，门仍关闭 |
| R102 近身交战 | 第 11,641 步后松开三角键，第 11,738 步计数增至 2，编号 2 的敌人在第 11,780 步离场。第 12,991 步 Gene 剩 36 点生命 | 开门至少需要 6 次击破，还需满足房间和玩家状态条件 |

变身敌人已经使用自己的原版资源执行后撤、恢复、攻击和特效。上述对照采用保留的原生回放。
与 PS2 实机的一致性及跨房间连续流程仍待验证。

Direct3D 回放的 12,991 组输入和状态全部匹配，实际呈现 4,413 帧场景和 186 帧读卡界面，
保存了 18 组世界层和合成层画面。前段跳过两段绘制，最后一段战斗连续绘制。
拖尾深度已保留到像素插值阶段，外观和左下角界面仍需与原版对照。

测试只把游戏进程的 Windows 会话音量设为 **10%** 并回读。静音测试保持软件静音。
实际听感和实体手柄操作另行验收。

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

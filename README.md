# God Hand — Windows Source Port / Windows 源码移植

[English](#english) · [简体中文](#简体中文)

## English

An unfinished native Windows source port of the original PS2 game. The project
recovers readable original behavior and replaces platform services, following
the OpenGOAL approach. The standalone program loads the user's own game data;
it does not ship a PS2 emulator or use a gameplay remake.

**The Windows build renders the opening fight and accepts controller input.**
The native Windows renderer also shows the R605 and R704 introductions.

[Build and run](#build-and-run) · [Verification notes](docs/PROGRESS.md)

### Current status

- **Opening combat** · A test controller uses the live enemy roster and
  ordinary pad input. Separate native replays matched 5,929 and 6,337
  updates. Both saw two enemies fall before the player died. The game now shares
  the capture animation and hit checks across two enemy models. Counter
  selection uses the original hit and rank conditions across encounters.
  [Combat checks and limits](docs/PROGRESS.md#ordinary-combat)
- **Enemy movement** · Six destination modes share three original tables.
  Slow walking and approaching the player use separate tables and share
  animation binding, turning and retry logic. Three more tables select
  idle and both turns. Attack selection uses the animation that played,
  even when the next action has already changed. A right-hand weapon
  can replace the animation and its event sequence together. A shield in
  the other hand keeps the original pair.
  [Rear evasion](docs/PROGRESS.md#rear-evade) uses separate tables for
  the initial animation and the next action.
  [Movement tests and limits](docs/PROGRESS.md#movement-dispatch)
- **Knockdowns and turns** · Two original tables select the fall animation
  and any extra voice. Enemies keep the selected get-up animation as their
  stun timer expires. Turning uses the registered model's animation pair.
  Pickup, recovery and two attacks share a decision when playback ends.
  [Dispatch and replay checks](docs/PROGRESS.md#enemy-motion-tables)
- **Breakable objects** · Fourteen object types use the same four-state
  dispatch. The original game data determines the active method. The port
  shares hit timing, fragment motion and removal while preserving differences
  in sound, mesh layers and item drops. [Evidence and limits](docs/PROGRESS.md#prop-methods)
- **Combat** · Enemy attack selection, hit reactions and recovery now use shared
  rules from the original game. A hit retains its damage and source across
  callbacks. Rear punches and kicks can trigger footsteps on the same animation.
  Multiple transformed enemies can now coexist. Attacks share the original
  geometry profiles and guards use the issued animation and sampled interval.
  Equipped and picked-up weapons share the same combat logic. Melee sounds
  follow events in the active animation. Hit, dodge and counter rolls use
  the original selector and rank tables. Resuming an interrupted hit sound
  preserves both damage and the enemy's counter gauge.
  [Combo and shield checks](docs/PROGRESS.md#combo-selection)
  · [Opening fight and retry](docs/PROGRESS.md#transformed-opening)
- **Attacks and exits** · Melee playback keeps the sequence chosen by the
  attack. Default doors use the live trigger and the loaded jump table.
  [Coverage and limits](docs/PROGRESS.md#issued-actions)
- **Chase and attack** · A chase can trigger two decisions in one update.
  Ten enemy types use the same close-range selector with three continuations.
  Grab attempts and successful holds use separate game tables.
  Button prompts now dispatch by the original action. Shared handling covers
  pickup, interaction and three enemy responses. Local scripts still control
  individual exits. Scene scripts share area lookup, jump setup and enemy
  status queries. Camera actions share motion playback and recovery after
  an interrupted call. [Prompt checks](docs/PROGRESS.md#prompt-dispatch)
  · [Chase checks](docs/PROGRESS.md#shared-chase) · [Grab checks](docs/PROGRESS.md#grab-tables)
- **Recovery and effects** · Unarmed enemies share recovery rules across rooms.
  Event and ambient effects use their registered particle settings.
  [Tests and limits](docs/PROGRESS.md#shared-recovery)
- **Melee selection** · Enemy attacks follow the original dispatch tables.
  [Interrupted attacks and sound bank order](docs/PROGRESS.md#melee-retries) ·
  [R104 results with and without a test assist](docs/PROGRESS.md#melee-dispatch)
- **Sidesteps** · Unarmed enemies use the original tables to pick a side
  and decide whether to attack, wait or change action.
  [Combat and room audio checks](docs/PROGRESS.md#sidestep)
- **Drops and pickups** · Two enemy death paths share one item selection.
  Regular coin values and pickup sounds follow the item type across rooms.
  [Checks and limits](docs/PROGRESS.md#shared-drops)
- **Save and retry** · In a fresh Windows process, a saved game loaded into R104.
  After the player died, one Retry restored 100 HP and the next attack
  began. [Save check](docs/PROGRESS.md#save-combat) · [Retry and Heat tests](docs/PROGRESS.md#heat-retry)
- **Campaign** · A scripted run with combat assists covered all eight stages
  and returned to the opening fight. A separate Windows process loaded a clear
  save. Ordinary fights can still stop on missing behavior. A full unassisted
  playthrough with continuous Windows rendering remains unverified.
  [Route and limits](docs/PROGRESS.md#fresh-start)
- **Casino** · The Windows build runs slots, Chihuahua racing, blackjack and
  video poker. [Casino checks](docs/PROGRESS.md#casino)

[Previous results and limitations](docs/PORT_HISTORY.md#english)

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

**Windows 版能渲染开场战斗并响应手柄输入。**
Windows 图形版也已显示 R605、R704 的登场过场。

[构建与运行](#构建与运行) · [验证记录](docs/PROGRESS.md)

### 当前进度

- **开场战斗** · 测试工具根据场上敌人生成普通手柄输入。两段独立原生回放
  分别核对了 5,929 和 6,337 次更新。两次都是两名敌人倒下，随后玩家阵亡。
  两种敌人模型已共用抓取动画与命中判断。反击选择共用原版的命中和等级条件。
  [战斗验证与边界](docs/PROGRESS.md#ordinary-combat)
- **敌人移动** · 六种目的地移动模式共用三张原版表。
  慢行和接近玩家各有一张表，共用动画绑定、转向与中断恢复逻辑。
  另三张表选择待机与左右转身。
  即使下一动作已经改变，选招仍依据实际播放的动画。右手武器会同时替换动画和
  事件序列，左手盾牌保留原配对。
  [后撤闪避](docs/PROGRESS.md#rear-evade)按两张原版表分别选择动画和后续动作。
  [移动验证与限制](docs/PROGRESS.md#movement-dispatch)
- **倒地与转向** · 两张原版表决定倒地动作和额外语音。眩晕计时结束时，
  敌人会继续播放已选的起身动作。转向按当前模型的动作和事件序列配对。
  拾取、恢复和两种攻击共用动画结束后的选招流程。
  [分派与回放验证](docs/PROGRESS.md#enemy-motion-tables)
- **可破坏物件** · 14 种物件共用一套四状态流程，按原版数据选取当前方法。
  受击计时、碎片运动和移除逻辑共用，音效、模型层和掉落保留各自差异。
  [验证范围与限制](docs/PROGRESS.md#prop-methods)
- **战斗** · 敌人选招、受击和恢复共用原版规则。受击后续处理会保留伤害和来源。
  多个变身敌人可以同时存在。攻击范围按原版编号统一生成，防御判定依据实际
  发出的动作和采样区间。自带武器与场景拾取武器共用攻击流程，近战音效从
  当前动作的事件序列读取。受击、闪避和反击按原版选择器及难度表判定。
  受击音效中断后再继续，伤害和反击积累都只计算一次。
  [连击与盾牌验证](docs/PROGRESS.md#combo-selection)
  · [首战过门与死亡重试](docs/PROGRESS.md#transformed-opening)
- **攻击与出口** · 近战动画沿用出招时选好的序列。普通出口读取当前触发器和
  房间跳转表。[验证范围与限制](docs/PROGRESS.md#issued-actions)
- **追击与出招** · 一帧内可能先后触发两次追击决策。10 种敌人共用近战选择器，
  后续保留 3 种分支。抓取起手与抓住玩家后的动作由两张原版表分别决定。
  按键提示按原版动作分派。拾取、互动和三种敌人提示共用入口，特殊出口
  仍由关卡脚本处理。场景脚本共用区域查询、跳跃设置和敌人状态查询。
  部分带镜头的玩家动作共用动画播放与中断恢复逻辑。[提示验证](docs/PROGRESS.md#prompt-dispatch)
  · [追击验证](docs/PROGRESS.md#shared-chase) · [抓取验证](docs/PROGRESS.md#grab-tables)
- **收招与特效** · 空手敌人跨房间共用收招规则。事件与场景特效直接读取已登记的粒子参数。[验证范围](docs/PROGRESS.md#shared-recovery)
- **近战选招** · 敌人按原版分派表选招。[出招中断与音库分配](docs/PROGRESS.md#melee-retries) · [R104 无辅助与辅助测试结果](docs/PROGRESS.md#melee-dispatch)
- **侧移** · 空手敌人按原版动作表选择方向，再判断是否攻击、等待或换招。
  [战斗与房间音效验证](docs/PROGRESS.md#sidestep)
- **掉落与拾取** · 两条敌人死亡流程共用物品选择逻辑。六种金币在不同房间
  按相同的面值和音效规则处理。[验证范围与限制](docs/PROGRESS.md#shared-drops)
- **读档与重试** · Windows 版重启读档进入 R104。玩家死亡后确认一次重试，
  恢复到 100 点生命值，随后能再次出拳。
  [存档验证](docs/PROGRESS.md#save-combat) · [重试与神之手验证](docs/PROGRESS.md#heat-retry)
- **主线** · 脚本操作加战斗辅助已经跑过八关，片尾后回到开场战斗。
  另一个 Windows 进程成功读取了通关存档。普通战斗仍会遇到未移植的行为，
  Windows 版从头到尾连续渲染、无辅助手动通关尚未验证。
  [路线与限制](docs/PROGRESS.md#fresh-start)
- **赌场** · Windows 版已能运行老虎机、吉娃娃赛跑、二十一点和视频扑克。
  [赌场验证](docs/PROGRESS.md#casino)

[历次验证结果与限制](docs/PORT_HISTORY.md#简体中文)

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

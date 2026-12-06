# God Hand — Windows Source Port / Windows 源码移植

[English](#english) · [简体中文](#简体中文)

**Windows test audio / Windows 测试音量**

The native test runner requests 10% Windows application volume. The game reads the
session volume back before submitting sound effects, music or movie audio. Existing
silent tests keep their mute setting. See the [Windows audio test guide](docs/test-session-volume.md).

原生测试工具把游戏进程的 Windows 音量设为 10%。音效、音乐和过场各自在播放前回读
音量，原先静音的测试继续静音。[Windows 音频测试说明](docs/test-session-volume.md)

**Current measured routes / 当前路线实测 · 2026-12-06**

CPU build `d817061` completes the R100 heavy enemy's death and fade on the
new-game recording. At Work clock 16,864 the manager releases that enemy.
The replay continues to another enemy's effect at tick 16,921. The same
executable matches all 13,687 inputs and states on an R101 recording, with
Gene at 64 HP and zero keycards. [Heavy enemy verification](docs/heavy-zero-health.md)

CPU 构建 `d817061` 在新档录带中完成了 R100 重型敌人的死亡和淡出，管理器在
Work 时钟 16,864 将其移除。回放继续到第 16,921 步另一名敌人的特效请求。
同一个程序也逐步复现了 R101 录带的全部 13,687 步输入与状态，终点 Gene 有
64 HP，钥匙卡为零。[重型敌人验证说明](docs/heavy-zero-health.md)

The `ea78d6a` Direct3D run presents all 18,850 scene frames through the
19,000-tick cap. Its 14,257 recorded pad observations and 46 heavy-death
updates match the CPU run. Gene dies during the neutral tail.

`ea78d6a` 的 Direct3D 回放实际呈现了全部 18,850 个场景帧，运行至第 19,000 步。
14,257 条手柄观察和 46 次重型敌人死亡更新均与 CPU 一致。Gene 在中性输入尾段死亡。

Integrated CPU build `b0f8897` matches all 13,299 recorded inputs and gameplay
states on an R101 route through defeat and Retry. Gene has 100 HP at the end,
with zero keycards. The same executable matches all 17,800 records on an R103
boss route through a rank-two counter check. Gene has zero HP at that cap.
The keycard carrier and arena exit still need verification.

整合 CPU 构建 `b0f8897` 逐步复现了 R101 路线的全部 13,299 步输入与游戏状态，
包括死亡和重试。终点 Gene 恢复到 100 HP，钥匙卡为零。同一个程序也逐步复现了
R103 头目路线的全部 17,800 步，经过等级二的反击检查，终点 Gene 的生命为零。
钥匙携带者及竞技场出口仍待验证。

In two ordinary Windows runs from the new R103 save, Gene approached a
first-wave enemy to 1.12 world units. The window received one C press at
tick 1,745. The same enemy's HP fell from 74 to 71 at 1,756 in both runs.
One run captured the 640×480 backbuffer at the HP change and closed normally.
A later ordinary Windows build also completed the incoming hit. Gene's HP
fell from 73 to 66 at tick 1,832 and to 57 at 1,883. The enemy interrupted
his punch. The game captured the backbuffer and closed normally after tick
1,905. The driver reported the interrupted attack and counted 1,904 ticks;
the game recorded one more update during capture. A repeat observed that last
update in the window and exported all 1,905 inputs.

普通 Windows 版从新写入的 R103 存档读档，两次用键盘接近首波敌人至 1.12
个游戏单位。窗口都在第 1,745 步收到一次 C 键，第 1,756 步同一敌人的生命
从 74 降到 71。一次在扣血时取得 640×480 窗口画面后正常关闭。后续普通
Windows 构建也完成了反击结算。第 1,832 步 Gene 的生命从 73 降到 66，
第 1,883 步又降到 57，出拳被打断。游戏取得截图并在第 1,905 步后正常关闭。
测试驱动在第 1,904 步判定出拳中断。复测时又观察到采图后的最后一步，
共导出 1,905 步窗口输入。

A separate R101 CPU replay passed both breakable cylinders and the item
drop that previously stopped the run at tick 1,235. It used recorded keyboard
input through tick 1,042 and neutral input afterward. Gene reached zero HP
at 1,588. The replay continued to its requested end at 3,042 in R101.

另一条 R101 CPU 回放通过了两个圆柱物件的破坏和道具掉落。此前运行会在
第 1,235 步掉落道具时停止。这条录带前 1,042 步来自真实键盘输入，随后保持
无输入。Gene 于第 1,588 步生命归零，回放在 R101 运行至指定的第 3,042 步。

On integrated CPU build `21d4701`, the R102 exit wrote slot 001 at tick
11,128. A second process on the same build loaded that exact card from the
title. At tick 720 Gene was in R103 with 100 HP. All 11,355 writer steps and
1,000 reader steps matched their respective recordings. The reader preserved
all six card files. The ordinary Windows executable built from the same source
then loaded an independent copy of that newly written card from the title.
It rendered 1,599 scene frames, accepted a keyboard punch and recorded Gene
at 57 HP after the enemy interrupted him. The window closed normally. All six
files still matched the original write. Replaying the keyboard recording on the
CPU matched the window on every input and gameplay state from tick 1 to 1,905.

集成 CPU 构建 `21d4701` 在第 11,128 步从 R102 出口写入 001 号槽。
同一构建的第二个进程从标题菜单读入这次写出的存档，第 720 步 Gene 在
R103，生命为 100。写档的 11,355 步和读档的 1,000 步分别与各自录带吻合，
读档后两个槽的六个文件哈希均保持一致。同一源码构建的普通 Windows 主程序
随后从标题菜单读取这次新写存档的独立副本，呈现 1,599 个场景帧，接受键盘
出拳，并记录到 Gene 被打断、生命降至 57。窗口正常关闭，两个槽的六个文件
仍与写档时一致。用 CPU 重放此次窗口键盘录带，全部 1,905 步的输入和游戏
状态逐步一致。

On a separate R103 controller recording at `4347216`, the fifth arena enemy dropped a
health pickup. Gene collected it at tick 15,392 and went from 9 to 29 HP.
Direct3D matched all 16,020 controller inputs and gameplay states and
presented 15,720 scene frames. The captures include the last frame at 9 HP
and the next at 29 HP.
He entered the boss wave at 20 HP with two roulette charges and full Heat.
In a CPU replay on `ec37dc9`, one Shockwave hit both bosses on successive
updates, 16,112 and 16,113. Each went from 621 to 541 HP. Both updates
completed. At 16,732, with Gene at 1 HP, the replay stopped on the first
boss's next reaction.

构建 `4347216` 的另一条 R103 手柄录带中，第五名敌人掉出了回复道具。Gene 在第 15,392 步拾取，
生命从 9 回到 29。Direct3D 回放的 16,020 步输入与游戏状态都与 CPU 逐步吻合，
共呈现 15,720 个场景帧，截到了从 9 HP 变为 29 HP 的相邻两帧。
他以 20 HP、两格轮盘和满 Heat 进入双头目战。`ec37dc9` 的 CPU 回放中，
同一记冲击波在第 16,112 和 16,113 步先后命中两名头目，各从 621 降到 541 HP。
两步都完成了。第 16,732 步，Gene 剩 1 HP，回放停在第一名头目的后续反应。

On `086b7e3`, Windows Direct3D presented 16,431 scene frames on that
Shockwave route. All 16,732 inputs and gameplay states matched the CPU run.
Captures of both hits include the world render and final composite.

在 `086b7e3` 上，Windows Direct3D 沿这条冲击波路线实际呈现了 16,431 个场景帧。
全部 16,732 步输入与游戏状态逐步对齐 CPU 回放。两次命中都截到了场景渲染与最终合成画面。

In the R103 boss fight, a Direct3D replay matched all 17,951 recorded
inputs and gameplay states. It presented 9,701 scene frames, including the
last one, and skipped 7,950 earlier draws. Late captures show ghosting on
the characters and HUD. On a separate CPU recording, one attack at tick
18,110 took the two bosses to 337 and 331 HP. Gene was alive with 1 HP at
18,188. The arena exit remained closed. On another CPU route, a boss attack
killed Gene. A Cross press selected Retry and he returned to R103 with 100 HP.

R103 双头目战的 Direct3D 回放对齐了全部 17,951 步输入与游戏状态。测试跳过
中段 7,950 次绘制，实际呈现 9,701 个场景帧，包含最后一帧。战斗后段的截图中，
人物和 HUD 可见重影。另一条 CPU 录带在第 18,110 步同时命中两名头目，两人
分别剩 337 和 331 HP。第 18,188 步 Gene 仍有 1 HP，竞技场出口仍关闭。
还有一条 CPU 路线验证了被头目击倒后按叉键重试，Gene 在 R103 恢复至 100 HP。

From a copy of an R102 bar save, recorded controller input cleared all three
R103 arena waves. The sixth defeat registered at tick 15,844 and both bosses
entered with 621 HP each. Windows Direct3D build `4202015` matched the CPU
on all 16,015 inputs and states and presented 15,715 scene frames. Gene had
21 HP and the exit remained closed. A subsequent CPU replay continued the
fight. The boss hit left Gene at 8 HP. After defeat, a Cross input at tick
16,193 selected Retry. At tick 16,330 Gene was back in R103 with 100 HP.
The same CPU executable on `6ba8045` reproduced all 16,330 retry inputs
and states and also passed the bar save route below. On a separate CPU
recording (`57bb27f`), two Shockwaves and their knockback took both bosses
from 621 to 451 HP by tick 16,465. On build `c67a3d2`, follow-up melee
attacks brought them to 367 and 415 HP. A later dodge kept Gene alive until
tick 17,527 with 1 HP. He died on the next step. The arena exit is still closed.

从 R102 酒吧存档副本出发，录制的手柄输入打完了 R103 竞技场三波敌人。
第 15,844 步登记第六次击倒，两名头目各以 621 HP 登场。Windows Direct3D 构建
`4202015` 的 16,015 步输入与状态全部和 CPU 吻合，实际呈现 15,715 个场景帧。
此时 Gene 剩 21 HP，出口仍关闭。后续 CPU 回放中，头目一击让 Gene 剩下 8 HP。
阵亡后在第 16,193 步按叉键重试，到第 16,330 步已在 R103 恢复至 100 HP。
`6ba8045` 的同一个 CPU 程序既复现了重试录带全部 16,330 步输入与状态，也验证了
下述酒吧存档路线。另一条 CPU 录带（`57bb27f`）中，两次冲击波及其击退让两名头目
在第 16,465 步均由 621 HP 降至 451 HP。在构建 `c67a3d2` 中，接上近战后，
两人的生命进一步降至 367 和 415。一次稍晚的侧闪让 Gene 以 1 HP 撑到第 17,527 步，
下一步阵亡。竞技场出口仍关闭。

Full Direct3D has verified the first two waves and the start of wave three:
all 15,094 CPU input/state pairs matched, with 14,793 scene presentations.
Wave three started at tick 14,494; Gene had 9 HP at 15,093 and died on the
following update. The exit remained closed.

全程 Direct3D 已验证前两波及第三波登场：15,094 步输入与状态全部对齐 CPU，
实际呈现 14,793 个场景帧。第三波在第 14,494 步开启，Gene 在第 15,093 步剩
9 HP，下一步阵亡，出口仍关闭。

From a copied R102 save, Gene defeated the two opening R103 opponents with
recorded controller input. Both started at 74 HP. They reached zero at
ticks 13,165 and 13,273 and left the actor registry at 13,293 and 13,401.
Gene had 41 HP when the second opponent left. Two Windows CPU builds matched
all 13,654 input/state pairs. Full Direct3D also matched every step and
captured the second knockout. An updated QA run presented 13,354 scene frames,
including the recording's terminal scene.
The recording ends in R103 with Gene at 28 HP. All three save files kept
their original hashes.

从 R102 存档副本出发，实测用手柄输入击倒了 R103 竞技场开场的两名敌人。两人
均从 74 HP 起，在第 13,165、13,273 步降到零，各自完成死亡动作并在第 13,293、
13,401 步退场。第二人退场时 Gene 还剩 41 HP。两份 Windows CPU 构建与全程
Direct3D 图形版均对齐 13,654 步输入与状态，并截取了第二人被击倒的场面。
更新后的 QA 回放实际呈现 13,354 个场景帧，包含录带的终点场景。录带结束时 Gene
还有 28 HP，仍在 R103，三个存档文件的哈希均保持一致。

On that same 13,654-step recording, the full and accelerated QA device runs
matched all inputs/states and 26 audio waits. Five captured scenes, comprising
ten world/composite image planes, matched byte for byte. The accelerated run
omitted 7,950 middle draws and presented 5,404 scenes versus 13,354 in the full
run. Measured wall time for this pair was 982.4 → 511.8 seconds. This is one
QA case; the omitted middle frames have no rendering verification.

在同一条 13,654 步录带上，全程与加速 QA 图形回放的输入、状态及 26 次音频等待
均吻合。五个场景的十张场景层/合成层图像逐字节一致。加速回放跳过中段 7,950 次
绘制，实际呈现 5,404 个场景，全程版为 13,354 个。本组实测墙钟时间为
982.4 → 511.8 秒；这是单个 QA 个案，被跳过的中段画面未经渲染验证。

On a separate eight-hit recording, four Square attacks, a stick evade and
four more hits took one opponent from 74 to 40 HP. Full Direct3D matched
all 12,618 CPU input/state pairs and presented 12,318 scene frames. The
accelerated replay presented 4,368. Both the world layer and the composite
matched byte for byte across four captures at the end of the fight sequence.

另一条八击录带用四次方块攻击、摇杆闪避和后续四击，把一名敌人的 HP 从 74 打到
40。全程 Direct3D 对齐 CPU 的 12,618 步输入与状态，实际呈现 12,318 帧。
加速回放实际呈现 4,368 帧。两者在这段交手末尾截取的四帧中，场景层与最终
合成画面均逐字节一致。

In the ordinary Windows program (`acf4112`), a keyboard run started a new
game, reached R100, and returned to the title after Gene died. **Load Game**
then restored the existing R102 slot in the same process. Gene walked 1.88
world units in 16 inputs at 100 HP. The three files on the copied card kept
their original hashes.

普通 Windows 版（`acf4112`）用键盘从新游戏进入 R100。Gene 阵亡后选「否」回到
标题，再选「读取游戏」，同一进程成功读入已有的 R102 存档。Gene 以 100 HP 恢复
操作，16 步键盘输入移动了 1.88 个单位。存档副本中的三个文件哈希均保持一致。

In a separate full Direct3D replay from the R102 slot, Gene reached R103,
took damage, died and retried. One Cross press restored him to 100 HP.
He moved 0.50 units after the restart. The CPU and device runs matched all
13,310 inputs and game states. The device presented 13,008 scene frames.
All 39 audio waits released on the same schedule. The observed active sound
counts varied across runs.

另一条从 R102 存档出发的完整 Direct3D 回放验证了竞技场中的受伤、阵亡和重试。
按一次叉键后，Gene 在 R103 恢复到 100 HP，随后移动了 0.50 个单位。CPU 与图形
回放的全部 13,310 步输入和游戏状态吻合，设备呈现了 13,008 个场景帧。39 次音频
等待的放行时机吻合，各次运行观测到的活动音效数量有差异。

From a copied R102 save, the Windows CPU build `654f469` replayed the bar
fight and exit through to player control in R103. The sixth defeat registered
at tick 9,986. Gene reached the gate trigger at 10,943, crossed the gate at
11,248 and chose **Don't save** at 11,672. The room changed at 11,710. After
the R103 opening event, 16 stick inputs moved Gene about 0.51 units. He
finished at 100 HP. All 12,672 inputs and states and 26 audio waits matched
the reference. The three save files kept their hashes.

The full Windows Direct3D run then matched the CPU on every one of those
12,672 steps, presented 12,372 scene frames and captured Gene under the
arena lights in R103. A separate CPU replay on `e14c8f6` chose **Save** at the
exit, selected empty slot 001 and completed the write at tick 11,128. The new
46,080-byte record passed the original checksum and points to R103. Both icon
files were created and all three files in slot 000 retained their hashes.
The Direct3D build also wrote slot 001. It matched all 11,355 recorded input
and state pairs and presented 10,883 scene frames. The two records differed
only in the save time and its checksum.
A new CPU process started with the six files from the CPU writer. It confirmed
the most recent slot (001), then selected Continue on the map. By tick 720
Gene was in R103 at 100 HP. Both slots retained their hashes through tick 1,000.
A separate CPU process loaded a copy of the card written by Direct3D and
reached the same room with 100 HP. All six files retained their hashes.
The ordinary Windows program also cold-loaded the Direct3D writer's card
from the title menu. After the arena intro, 24 keyboard movement samples moved
Gene 2.836 units at 100 HP. The six files retained their hashes.

The ordinary Windows executable on `9e18f22` also loaded slot 001 from a
six-file copy of the card written by the same revision's CPU build. It started
without command-line arguments. After the arena intro, 24 keyboard movement
samples moved Gene 2.836 units. The window presented 1,179 scene frames,
captured a 640×480 backbuffer and closed normally. All six files kept their hashes.

Windows 整合版 `654f469` 从 R102 存档副本开始，已在无画面回放中打完酒吧战、
穿门并在 R103 恢复操作。第 9,986 步登记第六次击倒，第 10,943 步进入开门触发区，
第 11,248 步穿过中门。第 11,672 步选**不存档**，第 11,710 步切入 R103。
开场事件结束后，连续 16 次摇杆输入让 Gene 移动约 0.51 个单位，终点生命为 100。
全部 12,672 步输入与状态、26 次音频等待均与参考记录吻合，三个存档文件的哈希保持一致。

完整 Windows Direct3D 图形回放也逐步对齐了这 12,672 步，共呈现 12,372 个
场景帧，末帧能看到 Gene 站在 R103 竞技场的灯光下。另一条 CPU 回放在
`e14c8f6` 的 R102 出口选择**存档**，选中空槽 001，第 11,128 步完成写盘。
新存档为 46,080 字节，通过原格式校验，目标房间为 R103。两个图标文件均已生成，
旧槽 000 的三个文件哈希一致。Direct3D 版也成功写入 001，全部 11,355 步输入和
状态与 CPU 版吻合，实际呈现 10,883 个场景帧。两份记录仅存档时间及校验值有别。
新的 CPU 进程用 CPU 版写出的六个文件启动，从标题菜单确认最新的
001 号槽，再在地图上选「继续」。第 720 步 Gene 已进入 R103，生命为 100。
回放运行到第 1,000 步，两个槽的文件哈希均保持一致。
另一个 CPU 进程读取了 Direct3D 实际写出的卡副本，也以 100 HP 进入竞技场，
六个文件的哈希全部保持一致。
普通 Windows 程序也从标题菜单读回了显卡版写出的卡。竞技场开场结束后，
24 次键盘移动输入让 Gene 前进 2.836 个单位，生命为 100，六个卡文件的哈希保持一致。

普通 Windows 程序 `9e18f22` 也完成了读档。用同版本 CPU 构建写出的六个文件启动
零参数程序，从标题菜单读入 001。竞技场开场结束后，连续 24 次键盘移动输入让 Gene
前进 2.836 个场景单位。窗口呈现 1,179 个场景帧，捕获了 640×480 的游戏画面，
随后正常关闭。六个文件的哈希全部保持一致。

A second ordinary keyboard run loaded the same slot and approached the opening
opponents. A single C press triggered Gene's light attack at tick 1,492. He
returned to idle at 1,524 with 100 HP. This run measured the player's action.

另一次普通版键盘测试从同一存档进场，向开场敌人靠近。单按一次 C 后，Gene
在第 1,492 步出轻拳，第 1,524 步收招并回到待机，生命为 100。这次实测确认了玩家的出拳动作。

On R100's absent-card New Game CPU route, the registered enemy's normal wall
response reduced its HP from 44 to 34. The original CORE 0:7 sound binding
then allowed 30 further completed Move updates. On build `ded81a6` the enemy
also finished getting up and entered state `1300`. The next stop was tick
12,975 (`00157568`). With the original mirror argument accepted for this
enemy's walk, turn and idle animations, the same input ran through tick
16,421. Gene had 42 HP. A different enemy's update stopped the run at 16,422.
All 13 recorded audio waits matched and the card remained empty.

R100 空卡新游戏 CPU 路线中，已登记敌人的常规撞墙反应将其生命从 44 降到 34。
接通原 CORE 0:7 声音绑定后，同一手柄输入又完成 30 次 Move 更新。
构建 `ded81a6` 中，该敌人随后完成起身，进入状态 `1300`。CPU 回放的下一停点
为第 12,975 步 `00157568`。接通该敌人行走、转身和待机动画的原版镜像参数后，
同一份输入跑完第 16,421 步，Gene 剩 42 HP。第 16,422 步停在另一名敌人的
状态更新。13 次录制音频等待均吻合，存储卡仍为空。

In the ordinary Windows build `3736bdb`, Gene died in R100. Selecting **No**
on the Game Over screen returned to **Press Start**. A second keyboard press
opened the title menu. The Right key selected **Load Game** at tick 3,632.
A 640×480 image captured from the window backbuffer shows that selection.
The game then closed normally.

普通 Windows 版 `3736bdb` 已验证 R100 的死亡返回流程。Gene 阵亡后，在继续
画面选**否**能回到「Press Start」，再次按键打开标题菜单。第 3,632 步按右键
选中了 **Load Game**。窗口捕获的 640×480 画面确认了选中项，随后游戏正常关闭。

The ordinary Windows executable loaded a private R101 save from its title menu.
It displayed 743 scene frames. At 100 HP the captured 640×480 window backbuffer
shows Gene running past two vases. He then took a hit and reached 82 HP. This
route stops at a scene-object update (`0018E128`) on tick 1,042. Two CPU replays
matched every recorded input and state through that stop. In this case, waiting
for the seven live title sounds to finish cut replay time from 35 to 8 seconds.

普通 Windows 程序已从标题菜单读入测试存档并进入 R101，呈现了 743 个场景帧。
从窗口取得的 640×480 画面中，Gene 正跑过两个花瓶，随后受到攻击，生命从 100 降到 82。
这条路线在第 1,042 步停在场景物件更新（`0018E128`）。两次 CPU 回放的每一步输入和状态
都和窗口一致。只在标题退出时等待七个音源真正播完，这段回放就从 35 秒缩短到 8 秒。

Earlier R102 checkpoints remain recorded separately. On the five-of-six
defeat route, CPU and full Direct3D on `59348dc` matched all 9,012 inputs and
states, 13 audio waits and three card hashes. Gene had 100 HP; Direct3D
presented 8,713 scene frames, including all three requested final captures.
The older four-defeat route on `4b70133` matched 7,807 steps: scene frames
7,656 and 7,657 have presentation receipts, while capture 7,658 does not.

较早的 R102 检查点单独保留：五次击倒路线在 `59348dc` 的 CPU 与全程 Direct3D
上对齐了全部 9,012 步、13 次音频等待和三份卡文件哈希，Gene 剩 100 HP。
图形版呈现 8,713 个场景帧，末尾请求的三帧均有呈现记录。更早的四次击倒路线在
`4b70133` 对齐 7,807 步，其中场景 7,656、7,657 已确认呈现，抓取的 7,658
缺少呈现回执。

On the R101 zero-keycard save, the original input on `4b70133` stopped at
10,097. On a different controller route, Gene reached the enemy carrying a
keycard. Build `ec37dc9` matched all 10,277 inputs and states from that
recording, including the enemy's attack trail. The next attack-area request
stopped the update there. Gene had 58 HP and zero keycards.

R101 零卡存档的原录带在 `4b70133` 上停于第 10,097 步。换一条手柄路线后，
Gene 接近了携带钥匙卡的敌人。`ec37dc9` 复现了这条录带全部 10,277 步输入与状态，
包括敌人攻击时的拖尾效果。回放随后停在攻击判定区域的请求上，Gene 剩 58 HP，卡数为零。

In build `d0ed135`, the R102 room registered the **third of six defeats**.
A Square attack reduced the enemy from 1 HP to zero at tick 6,179. The death
animation advanced and the room counted the defeat at tick 6,235. The player
had 31 HP and could still move. Two muted Windows CPU runs, one with a room
counter trace, matched on all 6,479 inputs and states. The gate was still closed
at the last room-counter sample. Integration build `df3f14b` reproduced all
6,479 steps and 13 audio waits. All three save files kept their hashes.

在 `d0ed135` 的 R102 回放中，房间已登记**六次击倒中的第三次**。第 6,179 步，
一记方块键攻击把敌人从 1 HP 打到 0 HP。死亡动作继续播放，第 6,235 步房间计数
变为 3/6。玩家剩 31 HP，之后仍可移动。两次 Windows 静音 CPU 回放的 6,479 步
输入和状态全部一致，其中一次额外记录了房间计数。最后一次采样时，门仍关闭。
本地整合版 `df3f14b` 也复现了全部 6,479 步和 13 次音频等待，三个存档文件哈希保持一致。

Choosing **No** at R101 Game Over returned to the title in a muted Windows CPU
replay. The first 10,800 inputs and states and all 27 audio waits matched the
original recording. At the extra controller poll the test supplied an explicitly
authored neutral sample. Build `96d8f42` reached **Press Start** with a measured
desktop refresh. The following menu routes used recorded desktop refresh samples.

R101 死亡后选「否」已在 Windows 静音 CPU 回放中返回标题。前 10,800 步的输入和
状态、27 次音频等待均与原录带一致。游戏额外读取一次手柄时，测试单独提供了一次无按键
输入。`96d8f42` 采到实际桌面刷新并到达「按开始键」。下列菜单回放使用已记录的刷新样本。

| After returning to the title / 返回标题后 | Windows CPU replay / Windows CPU 回放 |
| --- | --- |
| **New Game / 新游戏** | Selected a difficulty and entered R100 with 100 HP. After the opening event Gene moved 1.27 world units in 12 stick samples and performed a Square attack. / 选完难度以 100 HP 进入 R100，开场事件结束后，12 步摇杆输入移动了 1.27 个世界单位，方块键出拳生效。 |
| **Load Game / 读档** | Loaded the private zero-keycard save and resumed R101 at 100 HP. All three files kept their hashes on both the load and new-game routes. / 从测试用零钥匙卡存档回到 R101，生命为 100。读档与新游戏两条路线的三个存档文件哈希均保持一致。 |
| **Options / 设置** | Right moved the cursor from 1 to 2. Confirming the option stopped at the unbound settings entry at tick 10,998. / 方向键向右将选项从 1 移到 2。确认后，第 10,998 步停在尚未接入的设置入口。 |

In build `f8c9834`, an ordinary keyboard New Game reached R100. Gene died,
the player confirmed Retry with **Z**, moved again with **W** and attacked with
**C**. The window closed normally after 3,473 scene presentations. Replaying
its inputs on CPU matched all 3,642 ticks, including both audio waits.

普通 Windows 版 `f8c9834` 的键盘新游戏已实测走通 R100 的死亡重试。按 **Z** 确认后，
Gene 以 100 HP 恢复控制，随后 **W** 移动与 **C** 攻击均生效。窗口呈现了 3,473 个场景帧后正常关闭；
CPU 回放对齐了全部 3,642 步和两次音频等待。

On Windows, an earlier keyboard New Game in build `dd2a147` reached R100,
displayed 3,301 scene frames and ran through two grabs. Gene returned to idle
after each one. A later lethal hit stopped the run at tick 3,469 during the
death-music call. A CPU replay of the window recording matched all 3,469 inputs
and states, including RNG, from the first tick.

普通 Windows 版 `dd2a147` 用键盘从新游戏进入 R100，呈现了 3,301 个场景帧。
玩家两次被抓后都回到待机，随后受到致命一击，在第 3,469 步的死亡音乐调用处停住。
把这次窗口实际收到的输入交给 CPU 回放后，从第一步起的 3,469 条输入和状态逐项一致，包含随机数。

Build `e171a69` passed 428 native tests. On its separate R102 CPU recording,
Retry reloaded the same room with 100 HP. All 11,786 inputs and states matched
and the three save files kept their original hashes. The west-street prop
recording still stops at tick 5,895. [Route details and earlier tests](docs/PROGRESS.md)

整合版 `e171a69` 通过 428 项原生测试。另一条 R102 存档 CPU 回放从死亡菜单选择重试，
玩家以 100 HP 重回同一房间。11,786 条输入和状态全部对齐，三个存档文件的哈希保持一致。
西街物件路线仍停在第 5,895 步。[各路线实测与历史记录](docs/PROGRESS.md)

**Playing and saving on Windows / Windows 启动、操作与存读档 · 2026-12-02**

| Launching the ordinary executable / 双击普通主程序 | Verified on Windows / Windows 实测 |
| --- | --- |
| New Game with an empty card / 空卡新游戏 | R100, 1,699 Direct3D scene frames, keyboard movement and attacks, normal close / 进入 R100，键盘移动和攻击生效，呈现 1,699 个场景帧后正常关窗 |
| Load Game with a copied save / 读取已有存档副本 | R102, 340 scene frames, 24 keyboard movement samples / 进入 R102，呈现 340 个场景帧，连续接受 24 次键盘移动输入 |
| Save at the R101 gate and restart / 在 R101 门后存档并重启 | Opened the save menu immediately, overwrote a slot, closed the game and loaded R104 from the title / 立即打开存档菜单、覆盖存档，关窗后重新启动，从标题菜单读入 R104 |
| Save to an empty slot / 另存到空槽 | Created slot 1 while keeping slot 0 intact, then selected the new save from the title and entered R104 / 在保留原槽 0 的情况下新建槽 1，重启后选中新档进入 R104 |
| Minimize and resume / 最小化后恢复 | The opening movie pauses its picture and audio. The title and active R102 gameplay also resume, with movement and saves intact / 片头画面和声音随最小化暂停；标题及 R102 游玩中均能恢复，角色可继续移动，存档完好 |
| Resume play from the new record / 从新写入的存档继续操作 | EV05 finished, then 26 keyboard samples moved Gene 3.074 units. Direct3D presented 2,276 scene frames / EV05 播完后，连续 26 次键盘输入让 Gene 移动了 3.074 单位。Direct3D 共呈现 2,276 个场景帧 |
| R101 zero-keycard save, defeat and Retry / R101 零卡档死亡重试 | The ordinary executable accepted one Z confirmation, restored 100 HP and moved Gene 4.00 units on 26 W-key updates. All three save files kept their hashes / 普通主程序接受一次 Z 键确认，恢复至 100 HP；连续 26 次 W 键输入后 Gene 移动 4.00 个单位，三个存档文件哈希均未变 |
| Natural defeat and Retry in R104 / R104 自然受击、死亡与重试 | With no combat input after EV05, Gene fell from 100 HP to 0. The original Retry menu restored 100 HP, then 26 W-key ticks moved him 3.072 units / EV05 后不作战斗输入，Gene 从 100 HP 自然受击至 0；原版 Retry 菜单恢复 100 HP，随后 26 次 W 键输入移动了 3.072 单位 |

These runs used the local disc image and a standard Windows account. On first
launch the program creates `saves/slot0`. The R101 gate save-and-reload tests
start with three keycards already on the save. The separate R101 defeat and
Retry test starts with zero keycards. Collecting all three in ordinary play
and finishing the campaign remain to be verified.

这些测试使用本地镜像和普通 Windows 用户权限。主程序首次启动会创建 `saves/slot0`。
R101 门后的存读档测试从已有三张钥匙卡的存档副本开始。单独验证 R101 死亡重试时，
起始存档持有零张钥匙卡。普通游玩中自行集齐三张卡和连续通关仍待验证。

In R104, the ordinary Windows executable accepted four Square inputs from the
keyboard. Gene took damage, fell at tick 3,414, recovered 100 HP through the
original Retry menu and walked 3.07 units. Direct3D presented 3,410 scene frames,
and all six save files kept their original hashes. A read-only observer saw the
first two punches reduce the boss from 1,000 HP to 997 and then 994, with both
impact sounds starting on XAudio2. All 2,102 ordinary input and gameplay records
from room entry through the second hit matched the observer. A separate run that
entered the room one tick later reached the unfinished counter branch
`0020D2A0`. A boss victory remains to be verified.

R104 的普通 Windows 主程序接受了四次键盘方块攻击。Gene 在第 3,414 个节拍倒地，
通过原版重试菜单恢复到 100 HP，随后移动了 3.07 个单位。Direct3D 呈现了 3,410 个
场景帧，六个存档文件的哈希全部与开局一致。只读观测版测到前两拳分别把首领从
1,000 HP 打到 997 和 994，两次命中音效都在 XAudio2 上启动。从进房到第二拳，
两版的 2,102 条输入和玩法记录逐条一致。另一次运行晚一个节拍进房，走到了尚待
移植的反击分支 `0020D2A0`。战胜首领仍待验证。

On an earlier build, Windows Direct3D and the native CPU build replayed the same 11,786 controller
samples from an R102 save. With the title audio completion exposed at the
recorded tick, both entered R103 with 9 HP. Direct3D presented another 931
scene frames in R103. After the intro, 16 stick updates moved the player 0.506
world units. An earlier Direct3D run with ordinary device timing entered R102
twelve ticks sooner and stopped before the room change.

较早版本的 Windows Direct3D 和原生 CPU 构建从同一个 R102 存档回放了 11,786 次手柄输入。
按记录的节拍通知游戏标题音频已播完后，两者都以 9 HP 进入 R103。Direct3D 在房间
就绪后又呈现了 931 帧。过场结束，连续 16 次摇杆输入让玩家移动了 0.506 个世界单位。
此前采用普通设备时序的 Direct3D 回放提前 12 个节拍进入 R102，在换房前中断。

The ordinary Windows executable also ran a keyboard route from a copied R102
save on the device's own clock. All 2,178 keyboard samples after room entry
matched the plan. The game presented 2,476 scene frames. Gene took damage and
had 37 HP when the player input handler stopped at tick 2,775. The original
save files kept their hashes. The R103 transition above used its separately
recorded controller inputs and title audio schedule.

普通 Windows 主程序从 R102 存档副本开始，按设备实际时序运行。进房后的 2,178 次
键盘输入逐条符合计划。游戏呈现了 2,476 个场景帧，Gene 在战斗中受伤，在第 2,775
个节拍剩 37 HP 时停在玩家输入处理。存档文件哈希与开局一致。上方进入 R103 的回放
使用了另一组手柄输入和事先记录的标题音频时序。

In R200, the corrected Triangle motion starts on frame 5. The original zero-key
input recording now reaches an enemy's hit handler at tick 848. On an alternate
CPU recording, five normal menu movements select Roulette command 14. Its
projectile reaches an enemy at tick 1,014 with effect 0x27 and power 80.
Damage resolution on that contact is still open. On the two-key recording,
a Circle kick reaches its target at tick 1,979 with the corrected effect
0x19 and power 10.

R200 的 Triangle 动作现从原版第 5 帧开始。用旧零钥匙输入回放，游戏在第 848
个节拍进入敌人的受击处理。另一条 CPU 路线上，五次菜单方向输入选中轮盘指令
14，发射物在第 1,014 个节拍命中，效果编号为 0x27，威力为 80，这次伤害仍待
结算。两钥匙回放中的圆圈踢击在第 1,979 个节拍命中，修正后的效果编号为
0x19，威力为 10。

**R100 and R101 combat / R100 与 R101 的战斗进度**

On the integrated CPU build `fdbe4c0`, the R100 opening fight reaches
two counted defeats with 85 HP. Gene's Square hit reduces the next enemy
from 74 HP to 71. Its recoil stops at update 2,834; the door is still closed.
In R101, after a zero-keycard Retry, the key carrier completes its recovery.
The next Square hits a different, armed enemy and reaches an unfinished hit
response at update 2,360. Gene has 73 HP and zero keycards on this route.

合并构建 `fdbe4c0` 的 CPU 回放中，R100 开场记下两次击倒，Gene 剩 85 HP。
方块攻击把下一名敌人从 74 HP 打到 71 HP，第 2,834 步停在它的受击动作，门仍关闭。
R101 零卡重试后，携卡敌人已走完起身动作，下一拳打中另一名持械敌人；第 2,360 步
到达尚未接通的受击反应，此时 Gene 有 73 HP、零张钥匙卡。

**R101 item restoration on Retry / R101 重试后的房间物品**

On the corrected native CPU build, a zero-keycard save entered R101 with three
placed currency items. An enemy defeated Gene at tick 1,597. The Retry menu
accepted one confirm at 1,677. Gameplay resumed at 1,784 with 100 HP. The
same three currency kinds each had one placed actor, zero runtime copies and
zero serialized item rows. After 42 forward inputs and release, Gene had moved
5.54 units horizontally. The three profile files kept their original hashes. The Direct3D
build matched 1,943 controller samples, displayed 1,642 scene frames and agreed
with both room item counts. All four renderer error counters stayed at zero.

修正版原生 CPU 从零卡存档进入 R101，进场时有三件预放金币。Gene 在第 1,597 步
被敌人击倒，第 1,677 步按下一次确认，第 1,784 步满血恢复操作。重载前后，三种
金币各有一个场景实例，动态副本和存档物品记录均为零。向前推摇杆 42 步再松开后，
水平移动了 5.54 个单位，三个存档文件哈希均未变。Direct3D 实机回放逐一复现了
1,943 次输入，呈现 1,642 个场景帧，进场和重试时的物件计数均与 CPU 一致。

The placement correction also changes combat RNG. On this build the previous
first-keycard recording reaches an unfinished enemy hit at tick 1,509.
The first and further keycards need fresh verification with this correction.

金币放置修正也改变了战斗随机数。旧版首卡路线在修正版的第 1,509 步遇到尚未接通的
敌人受击分支；在修正版上从零卡取得首卡并继续收集，仍待实测。

**Earlier first-keycard build / 旧版首卡记录**

On build `922fe68`, Gene entered the side door with one keycard and 4 HP.
A hit reduced his HP to zero at tick 13,832. Retry became selectable at
13,996. One confirm press at 14,132 reloaded R101. Gameplay resumed at
14,231 with 100 HP and one keycard. Holding the stick forward for 42 updates
and releasing it moved Gene 5.38 units. All three save files kept their
original hashes. The room had three placed currency objects before death and six
after reload. Room item restoration remains under investigation.

在构建 `922fe68` 中，Gene 带着一张钥匙卡和 4 HP 进入侧门，在第 13,832 步倒地。
第 13,996 步可以选择重试，第 14,132 步按下一次确认。第 14,231 步恢复场内操作时有
100 HP、1 张钥匙卡。向前推摇杆 42 步后松开，Gene 共移动 5.38 个单位。
三个存档文件的哈希均与进场前一致。房内金币物件从死亡前的 3 件变成重载后的 6 件，
物件恢复仍在核查。

At commit `2c3eea0`, a different controller route cleared the R101
fight and collected the first keycard. Gene turned toward the dropped key
and walked over it. Inventory changed from 0 to 1 at tick 13,264 and held
through tick 13,299 with 4 HP. The CPU replay began from a zero-card save
copy and preserved all three save files.

构建 `2c3eea0` 在另一条手柄路线上打完了这场战斗。Gene 转身走向敌人掉落的钥匙，
在第 13,264 步取得首张卡，到第 13,299 步仍有 4 HP、1 张卡。此次 CPU 回放
从零卡存档副本开始，三个存档文件的哈希与开局一致。

The Windows device build at that commit reproduced the pickup. Direct3D presented
12,999 scene frames, and the HUD showed one keycard and the next-area prompt
at tick 13,268. All 13,299 controller samples and 12,675 gameplay states
matched the CPU reference, with a constant scene-serial offset of seven.
Two further CPU routes used the side door and collected the 1,000-gold
placement. The wallet rose from 1,200 to 2,200 while the key count held at one.

同一段输入在该版 Windows 显卡构建中也拿到了首卡。Direct3D 实际呈现 12,999
个场景帧，第 13,268 步的画面显示钥匙 ×1 和门前的 `NEXT AREA` 提示。13,299
次手柄输入和 12,675 条玩法状态与 CPU 基准一致，场景序号固定相差 7。后续两条
CPU 路线分别通过了侧门、领到了 1,000 金币，后者的钱包从 1,200 变为 2,200，
钥匙数始终为 1。

A Windows Direct3D replay starting from a zero-keycard R101 save recorded
the first card at tick 12,605. Four ticks later the presented frame showed
the door prompt and a keycard count of one. The run presented 12,400 scene
frames and ended at the 12,700-tick limit with 3 HP. It used an earlier
combat build, recorded controller input and a fixed title-audio completion
tick. All three save files kept their original hashes.

Windows Direct3D 从 R101 的零卡存档副本开始回放，在第 12,605 步取得第一张卡。
四步后的实机画面能看到门前提示和右下角的钥匙卡 ×1。这趟回放共呈现 12,400 个
场景帧，跑完 12,700 步时剩 3 HP，三份存档文件的哈希都没变。它使用较早版本的
战斗逻辑、记录的手柄输入和固定的标题音频完成节拍。

On the R101 CPU controller recording, restoring the original recovery random
draw changed the fight at tick 11,778. An enemy dropped a healing item, and
Gene picked it up at tick 11,858, restoring his HP from 3 to 23. The run
reached another enemy hit at tick 12,272 with 4 HP and zero keycards.

Windows Direct3D reproduced the corrected-RNG R101 route: HP rose from 3 to 23
at tick 11,858, then the run stopped at `0020A7E0` at tick 12,272 with 4 HP and
zero keycards. All 12,272 controller samples and 11,648 gameplay states from
tick 625 matched the CPU reference, apart from a constant scene-serial offset
of 5. It presented 11,972 scene frames with zero renderer errors and unchanged
save files. This device-QA replay exposed genuinely completed title audio no
earlier than tick 568 for R101.

On a separate R200 recording, two hits reduced Gene’s HP from 65 to 54
and then 43. The next enemy attack stopped at tick 1,335.

在 R101 的 CPU 手柄回放中，恢复原版的一次随机取值后，战斗从第 11,778 个节拍
开始发生变化。敌人掉落回复道具，Gene 在第 11,858 步拾取，生命从 3 回到 23。
第 12,272 步停在另一名敌人的受击处理，此时 Gene 剩 4 HP，持有 0 张钥匙卡。

Windows Direct3D 也复现了修正 RNG 后的 R101 路线：第 11,858 步生命从 3 回到 23，
第 12,272 步以 4 HP、0 张钥匙卡停在 `0020A7E0`。全部 12,272 次手柄输入和从第
625 步起的 11,648 条玩法状态与 CPU 基准吻合，只有场景序号固定相差 5。共呈现
11,972 个场景帧，渲染无报错，存档文件不变。这是设备 QA 回放；仅将已经真正完成
的标题音频通知延后到 R101 的第 568 步。

在另一条 R200 录带中，Gene 连挨两次攻击，生命从 65 降到 54，再降到 43。
随后敌人的一次攻击在第 1,335 步中断。

[Verification details / 验证详情](docs/PROGRESS.md)

See the [short R100 upload-cache measurement](docs/structured-upload-cache.md) for its scoped performance and pixel/state checks.

有界结构缓冲缓存的短 R100 性能及像素/状态核对见[测量说明](docs/structured-upload-cache.md)。

## English

Recover readable source for the original PS2 **God Hand**, preserve its gameplay
and assets, and replace platform dependencies with native Windows implementations.
This follows OpenGOAL's source recovery/platform adaptation method. God Hand was
not written in GOAL, so Jak's specialized decompiler is not directly applicable.

**Early development.** The Windows New Game replay plays all ten original
opening cuts and reaches two-way combat in R100. Four Triangle hits lower
the first enemy's HP from 74 to 26. The hidden, muted run presents 2,606
scene frames, including Gene's recovery prompt and an original grab with
its left-stick escape prompt. A second input replay triggers the paired
counter and registers collisions with two enemies, leaving them at 16 and
24 HP. A recorded pad route in a full Windows New Game replay defeats both
opening enemies with Gene at 1 HP. The original room save records both deaths
and Windows presents scene 3732. The replay schedules the original difficulty
confirmation to reproduce the startup timing. The same 2,125 gameplay inputs
match the native CPU replay. A longer Windows replay continues for 900
presented frames after victory, plays the original post-battle event and
enters the later grab-escape animation. Gene still has 1 HP.

In a Windows New Game replay, stick input reaches the first tutorial. Circle
opens the original panel and Cross dismisses it. The game presents the original
text and right-stick icon while the room remains visible.

A separate Windows title-load run restores an original-format test save and
presents R100. A controlled Windows run selects R003 at the title handoff,
presents all 28 original EV02 cuts over 2,785 frames, then follows the original
room exit to R105. After Gene's defeat, Cross confirms Continue in the original
Game Over menu. Windows presents the reloaded R105 with Gene at 100 HP. A
separate native CPU replay continues for 60 game frames after that reload.

The archived Windows QA build repeats the controlled R105 test. Direct3D
presents Game Over at scene 4230 and the reloaded R105 at scene 4322 with
100 HP and zero renderer errors. The standard Windows executable also loads
an R102 save through the original menus, presents 539 scene frames, and
registers movement from ordinary keyboard input. The test save files retain
their original bytes.

Another actual-disc CPU replay restores the R100 checkpoint from Game Over and
registers movement and a Square attack after the reload. An original controller
recording reaches the AT10 area with Gene alive in a native CPU replay.

A separate integration test followed the continuous West route from New Game
through all 28 EV02 cuts in R003 and entered R105 at tick 20,053. The native CPU
run matched 16,007 archived startup and gameplay records. It stopped at an
unfinished R105 enemy attack branch. A continuous Direct3D replay on the same
route reaches that stop in R105 and presents 20,122 scene frames with zero
graphics errors.

A later private replay selects the original R105 Game Over Retry and
returns to gameplay at 100 HP. A Direct3D diagnostic restores captured
display history and presents scene 20,140 with the original HUD and
enemy-marker ordering.

A separate Windows title-load replay uses an original-format R101 test save,
confirms the original chapter map and presents R101 at scene 461. It runs to
the planned 800-tick limit with 187 player updates and zero renderer errors.
Independent native CPU replays validate left-stick movement and a Square attack.
A longer Windows replay uses the original pad mappings to open the R101 gate
and walk into the corridor beyond it.

A controlled Windows replay begins with the R105 gate open in room save data
and Gene at the original exit. Native audio plays the gate sound, and the
original transition loads R002. Direct3D presents 3,390 consecutive R002
frames through all 24 shots of Event 04 and the original save prompt. The
replay selects Continue with the original pad input. A follow-up replay
presents the first 16 consecutive R102 frames with the original stage, Gene,
enemies and HUD.

A newer controlled Windows run completes the same transition and continues
through the first 36 R102 presentations. After the original Continue menu,
24 stick inputs move Gene 3.08 scene units with 100 HP. The run verifies 16
consecutive captures with matching pre-UI frames and zero renderer errors.

The original save menu at the end of Event 04 writes a valid R102 checkpoint.
A fresh launch loads that checkpoint through the original title and save-map
flow. Direct3D presents 36 consecutive R102 frames while a controlled stick
input moves Gene. Two independent title-load runs also present the first
verified R102 melee hit and its follow-through. Square lowers the targeted
enemy from 74 to 71 HP. Each run captures the same 32 consecutive Direct3D
frames with matching world and HUD-composited images. In a separate CPU
replay from New Game, the same enemy's counterattack lowers Gene from 100
to 91 HP.

A controlled native replay from the R105 exit writes a fresh R102 slot
through the original Event 04 save menu. A separate launch of the standard
Windows executable loads a byte-identical copy through the original title
menu, presents 539 frames, and moves Gene 2.83 scene units with keyboard
input. A Direct3D combat replay from the same new save reproduces the
Square hit. The save data and both icons retain their original bytes.

A native CPU replay loads the same fresh save and follows recorded controller
input through the R102 exit and the original Continue menu. It reaches R103
with scene-frame serial 11,632 and no unfinished call at the planned tick
limit. A separate Windows QA run follows the same input and switches to
Direct3D before the end of Event 1A. It presents 26 frames, including eight
R103 frames after the event, with zero renderer or window errors. The copied
save is unchanged. The resulting images differ from the earlier build.

A later R102 title-load replay presents 88 Direct3D frames covering an enemy
attack, Gene's hit reaction at 45 to 36 HP, and the enemy's recovery. A CPU
test starts with the mid-room gate's defeat conditions set in the card and
verifies the gate sequence with five reinforcements over 120 room frames.
The integrated New Game CPU replay reaches 1,113 R102 room frames at its
planned limit.

A later native replay starts from an isolated R102 card with the gate's defeat
conditions set. Stick input follows the original corridor and Circle activates
the original exit. The replay chooses Continue in the original save map, enters
R103 through its original door spawn, restores the carried paper, and completes
all 11 EV1A shots with Gene at 100 HP. It runs more than 840 R103 CPU frames
before reaching the original arena setup. A Windows replay uses native CPU
title setup, then Direct3D presents all 776 R102 frames in the route and 12
consecutive R103 frames after the transition, with zero renderer errors.
A longer replay switches to Direct3D shortly before the R102 exit and
presents 1,122 consecutive R103 frames. It presents all 11 original EV1A
shots, returns to the arena with Gene still carrying the paper from R102,
and reaches the first enemy hit, which lowers Gene from 100 to 91 HP.
The replay reports zero graphics errors. A separate input replay through
the same exit presses Square and lowers the first enemy from 74 to 71 HP.

Another saved R102 route plays all 12 original EV1B shots and resumes
gameplay. After a lethal enemy hit, the replay selects Retry in the original
Game Over menu. Gene reloads the checkpoint at 100 HP, and Direct3D presents
64 consecutive frames after the reload.

Native CPU replays also verify R100's original Game Over and Retry flow and
R101's box throw and 200 G pickup. R100 reloads with 100 HP and continues
for 120 gameplay frames. A longer R101 replay runs for 4,494 native CPU
frames and verifies the box and item releases, the original DIE marker
and enemy audio. R101's later combat presentation remains in development.

A later R100 controller replay reaches Game Over after a West encounter.
The original Cross confirmation increments the Continue count. The room
retires the stopped Heat effects and the Devil before reloading. The native
CPU replay restores Gene to 100 HP and records three updated player frames.
The Windows QA replay switches to Direct3D before the menu and presents
224 frames, including Game Over and the reloaded R100 scene at 100 HP.
An extended replay presents 350 frames through renewed combat. After control
returns, 24 left-stick samples move Gene 1.05 scene units at 100 HP. Later
combat takes Gene to 82 HP before the bounded replay ends in R100.
On a separate native CPU replay, Gene approaches the opening enemy after
Retry and presses Square. The original hit takes the enemy from 74 to 71 HP
while Gene stays at 100 HP. The replay reaches the enemy's next response.
The native Windows replay also presents the hit and 80 more consecutive
frames. The enemy remains at 71 HP. The last frame shows the original
left-stick recovery prompt. A follow-up replay changes the stick direction
seven times, restores control and presents the next regular walk. The enemy
interrupts that walk and later defeats Gene. The run presents 443 scene
frames with no graphics errors. A separate right-stick dodge avoids the
attack that interrupted the walk and preserves Gene's 35 HP. A follow-up
Square hits both enemies in the same presented frame. Their HP changes from
71 to 68 and from 74 to 71 while Gene remains at 35 HP. A separate CPU replay
confirms a second Retry, restores 100 HP and resumes the native room update.

The new-game east route now breaks the original door, continues into the
armed encounter, and reaches the original Game Over menu after a lethal
hit. Confirming Retry restores Gene to 100 HP in R100. A separate west-route
replay reaches the original reinforcement area and lands two Triangle hits
during its Devil encounter. A controller replay from a zero-defeat R102
checkpoint records all six qualifying defeats. Gene collects the original
attack-boost drop after the fifth defeat and lands the sixth by escaping a
grab and countering. With 9 HP, he continues through the original exit and
confirms Continue on the save map. The same replay enters R103 and produces
12 consecutive frames with native world and actor packets. The loaded save
has the same SHA-256 before and after the run. An extended replay on the
same source completes all 11 EV1A shots and verifies analog movement after
the first arena wave starts. Direct3D presents 86 R102 and 10 R103 scene
frames around the exit, plus eight consecutive arena frames after EV1A and
its fade finish. Both Direct3D runs report zero renderer errors.
The continuous replay also reaches the original Game Over menu in R103.
After confirming Retry, Gene returns to the arena at 100 HP and defeats both
first-wave enemies. The original encounter ledger records both defeats. Gene
has 56 HP after the second defeat. Direct3D presents 118 scene frames through
the second defeat with zero renderer errors.
A longer replay from the same save defeats all six enemies across the first
three waves. The original encounter ledger records all six defeats. Gene
enters the original twin-boss introduction with 24 HP. Both bosses have
621 HP, and left-stick input moves Gene after the camera releases control.
Direct3D presents 79 scene frames around the boss entrance with zero
renderer errors.
A native CPU replay loads an isolated R103 test save and uses original pad
inputs to defeat all six enemies in the first three arena waves. Gene takes
the original healing drop and enters the twin boss wave with 58 HP. The replay
submits render commands for the boss models and continues into their original
attack selection. A muted Direct3D replay presents 6,908 scene frames through
the original boss entrance with zero renderer errors. A separate controlled
fight starts with the first three
waves cleared and verifies three hits from the first boss's original combo.
Gene's HP drops from 100 to 87. On the replay that clears all six enemies,
the original paired throw lowers Gene's HP from 58 to 40. He gets back up
and regains control. On one route, Square lowers the second boss's HP from
597 to 594. On another route, Triangle lands twice, lowering the second
boss's HP from 597 to 573.
The boss then evades and lands the original roundhouse. A muted Direct3D
replay presents the original paired throw.
A separate controller replay reaches Game Over after a lethal paired throw.
Confirming Retry restores Gene to 100 HP and returns him to the R103 battle.
The coordinated flank attack also runs through contact and withdrawal.
It lowers Gene's HP from 31 to 17 and then to 12 on the fall. A separate
right-stick dodge avoids that attack and leaves Gene at 31 HP for the next
exchange.
Two native R103 title-load replays escape the first boss's sustained grab
with real button presses and restore player control. Leaving the pad neutral
during the grab plays the original lethal motion. Pressing Cross in the
original Game Over menu reloads R103 at 100 HP and resumes scene updates.
The same input tape presents 106 Direct3D scene frames covering the menu and
the first visible scene after Retry. In a separate fight, an amplified Triangle
hit lowers the second boss from 549 to 525 HP, followed by another hit to 513.
A right-stick dodge during the original attack cancel window avoids the first
boss's next grab attempt.
Full boss clearance remains in development. Earlier Direct3D replays present the escape counter and the movement that
follows it after entering R103 through the original door from R102.

A separate test starts with all enemies marked defeated and places Gene at
the original interaction areas. Circle opens the arena's post-battle dialogue,
Cross closes it, and Circle at the original return door loads R102. The native
CPU replay completes 120 R102 frames. Both original English post-battle
messages pass drawing and dismissal checks.

### Verified progress

The native Windows replay confirms the R021 results with the original Cross
input, awards 50,100 G in the verified case and renders EV07 through its
final shot. A scheduler replay completes all 22 authored shots, releases
the scene and returns to R021.

The Stage 2 map shows the route and the original Save, Continue, Enter Shop
and Enter Casino options. The Continue path enters R003 and prefetches the
original EV08 audio. A separate replay uses the original Start shortcut
during EV07 and writes a new card slot through the original Save menu.
A fresh process reads that slot from the title menu and enters R003. The
record contains 50,100 G and the Stage 1 unlock flags. Overwrite confirmation
replaces the selected record and preserves the other slot and menu icons.
Declining leaves both slots unchanged.

The native Continue replay completes EV08 and enters the original R200
corridor. Once the opening camera releases control, the left stick moves
Gene in the rendered scene. The replay continues through the first catapult
launch, flight and impact. Separate checks verify the original impact
effects and collision-area cleanup.

Two Windows replays load an original-format R200 diagnostic save and verify
combat in both directions. A Triangle input hits two enemies twice each,
bringing both from 96 to 72 HP. On a separate route, EM1A's attack takes
Gene from 100 to 92 HP and triggers the original hurt animation.
A longer Windows replay walks past the opening attackers and activates
the original road trigger. It records the room flag change and starts the
next two enemies while Gene stays at 100 HP. A follow-up replay presents
1,446 Direct3D scene frames through the encounter. Original enemy hits take
Gene from 89 to 78, 67 and then 56 HP, with no graphics errors recorded.
A recorded route from an original-format R200 test save opens the Roulette
Wheel with R1, navigates with the stick and confirms Shockwave. The original
command 14 spawns a rank-one projectile. The projectile hits the first key
carrier and takes its HP from 72 to 0. Direct3D presents the recoil and
wall reaction. A recorded walk collects the dropped key at tick 1221 and
the original HUD shows ×1 at tick 1225. The isolated save-file bytes stay
unchanged. A separate controlled replay starts with two carried keys and
confirms the original unlock prompt. The game transfers both keys to the
room record and resets the gate callback. The ordinary door action and
same-room jump then place Gene at the original JMP1 arrival point. Direct3D
presents the fade and the resumed controller input moves Gene on the other
side. The second key pickup on the normal route and further movement
past the landing still need verification.

A later fidelity audit restored R200's original texture exchanges and their
elite-enemy types. At the tested rank, the three exchanged constructor cases
complete with 388 HP, original scale/motion selection and equipment. Native
tests also verify the held weapon and enemy retirement after manager removal.
The earlier corrected controlled Windows replay matched 1,540 state/RNG records
and inputs, presented 1,236 scene frames with zero graphics errors, and captured
the visible part-15 attack trails at scenes 720–723. That evidence is retained.
A newer integrated replay reaches tick 1558 and presents 1,254 scene frames with
zero graphics errors. All 1,558 state/RNG records and raw input samples match
the CPU replay, and the isolated original-format card stays unchanged. The CPU
run takes 10.688 seconds versus 83.328 seconds for Direct3D, a measured 7.80×
runtime gain excluding builds. Its private Movie0 delivery adapter and real
finite-audio wait are QA tools; actual Direct3D uses native environmental clocks.
Scenes 1391–1394 show the exit door, Gene and HUD; ESP24 trails are outside the
camera view, so these images do not establish their visible appearance. The next
unfinished operation in that Direct3D run is the voice path at 002CBF78.
The original EM0C attack sounds now pass 40 genuine fixture combinations. A later
CPU replay crosses that boundary and reaches tick 1568 at 0012C0F8 with unchanged
card bytes; these ten additional ticks are CPU-only evidence. The integrated
suite passes all 407 native checks. The ordinary Windows program and all eight
inspection targets build from the same source in the two fixed build directories.
The focused coverage includes 17 ESP24 and 14 part-15 fixture cases. The earlier R200 key and gate
observations above predate the texture-exchange correction; natural key pickup
and subsequent progression still need verification on the corrected baseline.

The progression replay uses the earlier EV07 Start shortcut and sets the
boss to 60 HP immediately before the original 80-point Shockwave. A separate
full-health combat replay raises Heat with an L2 taunt and lands two hits
after evading the counterattack. The full-health victory and the rest of
Stage 2 remain in development.

The Windows port now renders combat in both the R104 boss arena and the R101
side arena. In R104, a recorded Triangle input hits the boss after the original
intro. A second replay enters through the original keycard gate and verifies a
boss projectile's launch, flight, hit and removal. Gene's HP drops from 100
to 80 on contact. A right-stick evade on the same approach avoids the hit.
In R101, a native CPU replay enters the side arena from an unchanged
zero-card save, clears the four original waves and picks up the keycard
after defeating the pair of bosses. The carried count changes from zero to
one. Windows presentation of the later waves remains in development.

The original R104 Retry menu now accepts a recorded Cross input after Gene's
defeat. The native replay retires the old room, restores the checkpoint and
resumes the fight with Gene at 100 HP and the boss at 1,000 HP. A separate
Direct3D replay presents the second hit on the boss as its HP reaches 991.
In R100's west area, a replay earns and activates Heat and records ten of the
twelve defeats required by the original gate.

After R104 Retry, recorded controls exercise both outcomes of the boss's hold.
Alternating Cross and Triangle frees Gene at 100 HP. He can then walk and
start another Triangle attack. Waiting in the hold triggers the original
impact and recovery, leaving Gene at 77 HP. Direct3D also presents the hold
and its distortion effect. A separate test save initialized
with the original New Game equipment verifies two 12-point contacts from one
Triangle press, taking the boss from 1,070 to 1,046 HP.

- Read-only access to 1445 resources and 81 overlays from the user's patched
  NTSC-U `SLUS-21503` disc. All 81 overlay hashes match the pinned upstream
  manifest; the boot ELF and loaded image differ from its retail baseline.
- Original serial task behavior runs on native Windows fibers, including nested
  Scenario tasks and same-slot tail restart. DVD jobs perform actual ISO reads,
  priority selection, sector padding and original task waits.
- Actual MC prompts, text, window and TIM2 cursor draw through restricted D3D11
  backends. Absent-card and empty-profile paths execute original Control,
  digital input mapping, limited real SFX and normal resource cleanup.
- The opening runs with the original nine-actor roster, motion playback,
  model-backed particles, nested emitters and shared render queues. Final
  composites near the ninth cut show the original characters and street.
  The opening camera and event actor owners retire through the recovered quit path.
- Limited MC ADPCM voices use real XAudio2. Movie0 uses an explicit native
  FFmpeg codec process and Windows audio. Reference DSP/GS numerical profiles
  are documented; they are not PS2 hardware-equivalence claims or complete audio.
- Original case0 initialization, HUD setup, room state, camera reset and room
  allocation operate on shared native owners. Asset descriptors are distinct
  from completed model/animation rendering or gameplay.
- Actual first-room construction creates 156 static objects and all 69 cold
  OMS objects. Parent PL00 and child PL01 share original parts/nodes, child
  springs and attachment. Original player initialization executes initial motion
  binding, bone sampling, terrain IK and matrix recovery, followed by spawn and
  camera binding. Four runtime tutorial objects from 3EB use the original
  factory and registries. The first original FX call 0x30F228 completes and
  creates four ambient emitters. Subsequent opening frames create original
  event effects, update their lifetimes and render sprites and framebuffer warp.
- That earlier regression build passed 390 native checks.
  This run includes muted hardware audio and movie decoding. Earlier runs also
  exercised the two optional independent ADX sample comparisons.
  Restricted GPU pixels match separate CPU equations. The recovered OT traversal
  preserves bank order, bucket depth, LIFO packet groups and previous-frame presentation.
- The two RNG routines in the same DLL pass 20544 exact state/float-bit
  comparisons across 10272 seeds against a restricted actual-instruction model,
  not console traces.

Native encrypted title BGM matches every sample from independent vgmstream
output. Real-resource tests cover attached ADPCM voices with original random
pitch. Native world rendering preserves the original shared OT order, material
state and packed coordinates; exact wide integer coverage is independently
checked across the full 16-bit XY range. Original walk/run states and their
PL00 animation/root displacement pass focused tests. Windows QA exercises
native input mapping with synthetic gamepad samples. The opening's final
composites include the original fade, dialogue poses and camera changes.
R103 runs the original reinforcements and opens the twin-boss fight. Recorded
controller input verifies Heat activation, damage to both bosses, and return to
normal movement. A Direct3D 11 replay shows the aura appear and expire. A
controlled test lowers the bosses' HP before landing real attacks and verifies
both defeat records, the arena-clear flag, and the original item drops.
In that controlled fight, each boss is set to 12 HP before the finishing
attack. Recorded controller input then walks Gene to the original return door
and presses Cross. Direct3D 11 presents 587 scene frames across the test. Once
the return fade clears, Gene is visible in the R102 corridor at 90 HP with the
original HUD and zero renderer, GPU or window errors. A separate full-HP replay
verifies the original flank charge and the boss's rear Triangle recoil and footstep.

The combined build verifies eight registered defeats on the original R100
west route, with Gene at 1 HP. In R103, a separate controller replay starts
with both bosses at 597 HP. Back + Circle and its collateral hit lower their
HP to 572 and 587. The first Roulette Shockwave hits both bosses for 80.
A second Shockwave and its recoil collision leave them at 412 and 487 HP,
with Gene alive at tick 9,000. Direct3D presents 462 frames across the first
two attacks with zero renderer errors. The complete full-HP fight remains in
development.

The next fixed controller replay activates Heat after both Shockwaves.
Heat expiry hits both bosses, and a later Triangle hits each twice. At
tick 9,650 the bosses have 450 and 383 HP, with Gene at 7 HP. A separate
fixed West route records nine original defeats by tick 10,208, with Gene at
1 HP. The active West gate calls for twelve defeats.

Direct3D 11 now presents the original R104 EV05 intro from an original-format
R104 test save prepared before launch. After the original fade clears, the
first shot shows Gene facing the boss. The fixed run renders through camera
cut 9 with zero renderer, GPU, effect or window errors. A longer Direct3D
replay verifies the original English captions. The native CPU replay finishes
EV05 and enters R104's original boss initialization.

A separate Windows replay starts from an original-format R101 test save
prepared with three keycards and a test landing position. Recorded controller
input opens the original door, selects Continue on the save map, and enters
R104. Direct3D presents 1,170 scene frames across the run with zero graphics
errors, including the R104 boss intro. In a longer native replay from the same
R101 save, the intro ends and left-stick input moves Gene using the original
walk state. A separate Direct3D replay from the R104 test save shows Gene
walking in the boss arena after the fade clears. The R103 twin-boss replay
also verifies two forward evades that preserve health and award Heat and
level points. Collecting all three cards during play and completing the boss
fights remain in development.

Project evidence tools verify actual instruction bytes, calls, imports and
static memory sites. Their generated reports remain private; see
[Evidence tools / 证据工具](docs/EVIDENCE_TOOLS.md).

Current boundaries: [docs/progress.json](docs/progress.json).
Milestone history: [docs/PROGRESS.md](docs/PROGRESS.md).
Upstream PS2 matching coverage is not this native port's completion percentage.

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
builds just that tool. `--only windows-tools` builds all eight inspection tools.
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
`--only windows-tools` 一次构建八个检查工具。两种方式都复用原构建目录和缓存。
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
In-game save creation and the full progression remain under development.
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
[NOTICE.md](NOTICE.md).

Next work continues the first battle and its exit, then verifies the subsequent
scene, in-game saving and full progression through the original game.
Local commits retain rollback points. Public pushes mark substantial milestones.

## 简体中文

恢复《神之手》原游戏的可读源码，保留原玩法和资源，用原生 Windows 实现替换 PS2
平台依赖。采用 OpenGOAL 的源码恢复与平台移植方法；本作不是 GOAL 程序，不能直接
使用 Jak 专用反编译器。

**仍处于早期开发。** Windows 新游戏回放播完原版开场十个镜头并进入 R100 双向战斗。
四次三角攻击命中，把第一个敌人的 HP 从 74 打到 26。隐藏、静音的实跑共呈现
2,606 个场景帧，包括 Gene 倒地后的恢复提示、原版抓技和左摇杆挣脱提示。另一轮输入回放触发了原版
挣脱反击，撞击后的两名敌人分别剩下 16 和 24 HP。Windows 新游戏回放用录制的手柄输入击败了
开场的两名敌人，Gene 剩 1 HP。原版房间存档记录两名敌人的死亡，Windows 呈现了第 3732 帧。
回放通过安排原版难度确认的时机复现启动流程。同样的 2,125 次玩家更新与无画面回放逐项对齐，
更长的一轮 Windows 回放在首战后继续呈现 900 帧，经过原版战后事件并进入随后一次抓技的
挣脱动画，Gene 仍剩 1 HP。

Windows 新游戏回放通过摇杆走到首个教程，按圆圈打开原版面板，再按叉键关闭。画面显示原版文字、
右摇杆图标和教程背后的场景。

独立的 Windows 标题读档实跑恢复了原版格式的测试档，并呈现 R100。受控实跑在标题交接处
选入 R003，呈现 EV02 全部 28 个镜头，共 2,785 帧，随后沿原版房间切换进入 R105。
Gene 战败后，按叉键在原版 Game Over 菜单中选择继续。Windows 呈现重载后的 R105，Gene
恢复到 100 HP。单独的无画面原盘回放在这次重载后又完成 60 帧。

当时的 Windows 验证构建复跑了受控的 R105 流程。Direct3D 在第 4230 帧呈现 Game Over，
并于第 4322 帧呈现重载后的 R105。Gene 恢复到 100 HP，渲染错误为零。标准 Windows
程序还通过原版菜单加载了 R102 存档，呈现 539 帧，并响应普通键盘移动。测试存档文件
保持原有字节。

另一轮无画面原盘回放恢复了 R100 检查点，重载后接收移动和方块攻击。一轮原盘无画面回放
通过录制的原版手柄输入走到 R100 的 AT10 区域，Gene 仍然存活。

一轮独立集成测试从新游戏沿西区连续推进，在 R003 播完 EV02 全部 28 个镜头，于第 20,053 个
tick 进入 R105。原生 CPU 回放与归档中的 16,007 条启动及游戏状态记录一致，随后停在 R105
敌人一个尚未覆盖的攻击分支。相同路线的连续 Direct3D 回放也到达 R105 的同一处，呈现
20,122 个场景帧，图形错误为零。

后续私有回放确认 R105 原版 Game Over 的 Retry，重进关卡后 Gene 恢复到 100 HP。
Direct3D 验证从已呈现的画面恢复显示历史，并按原版 HUD 和敌人标记顺序呈现第 20,140 帧。

另一轮 Windows 回放从标题读取 R101 的原版格式测试档，经原版章节地图确认，在第 461 帧呈现
R101。运行到预定的 800 tick 上限，完成 187 次玩家更新，渲染无报错。独立的无画面回放也
验证了摇杆移动和方块攻击。更长的 Windows 回放使用原版手柄映射打开 R101 的门，并走进门后的走廊。

一轮受控的 Windows 回放从 R105 已开门的存档状态开始，并把 Gene 放在原版出口。原生音频
播放开门声，原版房间切换载入 R002。Direct3D 连续呈现了 R002 的 3,390 帧，完整播放 EV04 的
24 个镜头并显示原版保存界面。回放用原版按键选择继续。后续回放连续呈现了 R102 的前 16 帧，
显示原版场景、Gene、敌人与 HUD。

新一轮受控 Windows 回放完成了同一转场，并继续呈现 R102 的前 36 帧。通过原版菜单选择
继续后，24 次摇杆输入使 Gene 移动约 3.08 个场景单位，生命值保持 100。回放核验了
连续 16 张截图及其对应的界面合成前画面，渲染错误为零。

EV04 结尾的原版保存菜单已写出有效的 R102 存档。重新启动后，通过原版标题菜单和存档地图
读入该存档。测试用摇杆让 Gene 移动，Direct3D 连续呈现 R102 的 36 帧。两次独立读档
还验证了 R102 首次近战命中，方块攻击将目标敌人的生命值从 74 降到 71，并播放原版受击动作。
两次回放各捕获 32 个连续的 Direct3D 帧，对应的场景和 HUD 合成画面逐帧一致。
另一轮从新游戏开始的 CPU 回放验证了同一敌人的反击，Gene 的生命值从 100 降到 91。

一次从 R105 出口开始的受控原生回放，在 EV04 的原版保存菜单写入了新的 R102 存档。
标准 Windows 程序重新启动后，通过原版标题菜单读取该存档的逐字节副本，呈现了 539 帧，
并响应普通键盘输入让 Gene 移动 2.83 个场景单位。另一轮 Direct3D 回放从同一个新档
复现了方块命中。存档数据和两个图标保持原有字节。

原生 CPU 回放读取同一个新档，用录制的手柄输入通过 R102 出口，在原版菜单选择「继续」。
回放到达 R103，达到预定上限时场景帧编号为 11,632，未遇到未实现调用。
另一轮 Windows 验证使用同样的输入，在 EV1A 结束前切换到 Direct3D，实际呈现了 26 帧，
其中 8 帧位于过场结束后的 R103。渲染与窗口错误均为零，存档副本保持原样。
采集画面与较早构建存在像素差异。

后续 R102 读档回放呈现了 88 个 Direct3D 帧，覆盖敌人攻击、Gene 从 45 HP 降到 36 HP 的
受击反应，以及敌人收招。CPU 测试用预置击败条件的存档验证了中段门和五个增援，运行了 120 个
房间帧。合并版本的新游戏 CPU 回放在 1,113 个 R102 房间帧达到预定上限。

后续原生回放从预置击败条件的隔离 R102 存档开始。摇杆沿原版走廊移动，圆圈打开原版出口，
在原版保存地图选择「继续」后从原版门口进入 R103。回放恢复了随身纸片，并以 100 HP 播完
EV1A 的全部 11 个镜头。进入原版竞技场初始化前已运行超过 840 个 R103 CPU 帧。
Windows 回放用原生 CPU 完成标题流程，随后 Direct3D 呈现路线中的全部 776 个 R102 帧，
转场后又连续呈现 12 个 R103 帧，渲染器报错为零。另一次回放在 R102 出口前切换到
Direct3D，进入 R103 后连续呈现 1,122 帧。回放播完原版 EV1A 的全部 11 个镜头，进入竞技场时
Gene 仍带着从 R102 拿到的纸片，随后第一下敌方命中将他的生命值从 100 降到 91。
回放未报告图形错误。另一轮回放经过同一出口，按方块命中第一波敌人，将其生命值从 74 降到 71。

另一条 R102 读档路线播完原版 EV1B 的全部 12 个镜头并回到可操作状态。Gene 被敌人击倒后，
回放在原版 Game Over 菜单选择重试。他以 100 HP 读回检查点，随后 Direct3D 连续呈现 64 帧。

原生 CPU 回放验证了 R100 的原版 Game Over 和重试，以及 R101 的投箱和拾取 200 金币。
R100 重载后以 100 点生命值开始并继续运行 120 帧。较长的 R101 回放运行了 4,494 个原生 CPU 帧，
验证了箱子与掉落物释放、原版 DIE 标记和敌人音效。R101 后续战斗的画面仍待验收。

另一轮手柄回放在 R100 西侧遭遇战后进入原版 Game Over。按叉键确认后，Continue 计数加一。
重载前释放已停止的热力特效并退役 Devil。原生 CPU 回放中，Gene 恢复到 100 HP，
重载后又完成了三次玩家更新。
Windows 验证在菜单出现前切换到 Direct3D，实际呈现 224 帧，捕获了 Game Over
菜单和以 100 HP 重载后的 R100 场景。
延长回放实际呈现了 350 帧，覆盖重载后的交战。恢复控制后，24 次左摇杆输入使 Gene 在
100 HP 时移动 1.05 个场景单位。随后交战让 Gene 降到 82 HP，回放在 R100 达到预定结束点。
另一条原生 CPU 回放在重试后用左摇杆接近首名敌人，再按一次方块。原版攻击命中后，
敌人从 74 降到 71 HP，Gene 保持 100 HP。回放推进到敌人的后续回应。
原生 Windows 回放也实际呈现命中，并连续呈现之后的 80 帧，敌人保持 71 HP。
最后一帧可见原版左摇杆恢复提示。后续回放交替拨动左摇杆七次，恢复控制并呈现下一次普通行走。
敌人随后打断行走并再次击倒 Gene。这条回放实际呈现 443 帧，图形错误为零。
另一条回放用右摇杆侧闪避开这次攻击。随后按方块，同一实际呈现帧中两名敌人分别从 71 降到
68 HP、从 74 降到 71 HP，Gene 保持 35 HP。另一条 CPU 回放确认第二次重试恢复了 100 HP，
并继续执行原版房间更新。

从新游戏开始的东侧回放打破原版木门，在后续持械战斗中被击倒，并在原版 Game Over 界面
确认重试，以 100 HP 回到 R100。西侧回放进入原版增援区域，在恶魔遭遇期间打出两次三角攻击。
R102 从零击败存档开始，经手柄回放完成开门所需的全部六次击败。Gene 拾取第五次击败后掉落的
原版攻击强化，并用挣脱反击完成第六次击败。他带着 9 HP 走到原版出口，在保存地图确认继续。
同一条回放进入 R103，连续生成 12 帧原生场景与角色绘制数据。载入的存档在回放前后哈希一致。
延长回放播完 EV1A 的全部 11 个镜头，验证首波敌人启动后的摇杆移动。Direct3D 在转场附近
呈现了 86 个 R102 场景帧和 10 个 R103 场景帧，在 EV1A 及淡出结束后又连续呈现了 8 个竞技场帧。
两项 Direct3D 回放的渲染器报错均为零。
同一条连续路线还在 R103 进入原版 Game Over 菜单，确认重试后以 100 HP 回到竞技场，随后
击败首波两名敌人。原版遭遇记录登记了两次击败，第二次击败后 Gene 还剩 56 HP。
Direct3D 呈现了直到第二次击败的 118 个场景帧，渲染器报错为零。
从同一份存档延长回放后，打完前三波共六名敌人，原版遭遇记录登记了全部六次击败。
Gene 带着 24 HP 进入原版双头目入场，两名头目各有 621 HP。过场交还控制后，可用左摇杆移动 Gene。
Direct3D 呈现了双头目入场前后的 79 帧，渲染器报错为零。
原生 CPU 回放从独立的 R103 测试存档开始，用原版手柄输入击倒前三波共六名敌人。
Gene 拿到原版恢复道具，以 58 HP 进入双头目战。回放提交两名头目的模型绘制指令，并运行到
原版选招。静音 Direct3D 回放呈现了 6,908 个场景帧，覆盖原版头目入场，渲染器报错为零。
另一项受控测试预置前三波已清场，验证首名头目连击三次命中，Gene 从 100 HP
降到 87 HP。清完六名敌人的回放继续进入双头目战，原版合投让 Gene 从 58 HP 降到 40。
Gene 起身恢复操作后，方块路线将第二名头目的生命值从 597 降到 594。
三角路线连续命中两次，将第二名头目的生命值从 597 降到 573，随后验证了头目的闪避和回旋踢。
静音 Direct3D 回放呈现了合投过程。另一条手柄回放在 Gene 被合投击倒后进入原版 Game Over 菜单，确认重试后
以 100 HP 回到 R103 继续战斗。原版夹击已运行至侧翼命中和收招，Gene 的 HP 从 31 降到 17，
倒地时再降到 12。另一条路线用右摇杆闪避这次攻击，以 31 HP 进入下一次交锋。
两条从标题读档进入 R103 的原生回放通过连续按键挣脱首名头目的持续抓投，恢复操作。
抓投期间保持手柄无输入会播放原版致死动作。在原版 Game Over 菜单按叉键重试，
Gene 以 100 HP 回到 R103，场景继续运行。
同一份手柄回放用 Direct3D 呈现了 106 帧，覆盖失败菜单和重试后的首个可见场景。
另一条路线中，强化三角命中将第二名头目的 HP 从 549 降到 525，随后再次命中降到 513。
在原版攻击允许取消的时机使用右摇杆，成功躲过首名头目的下一次抓取。
完整头目战仍在开发中。较早的 Direct3D 回放从 R102 经原版门进入 R103，
已呈现挣脱反击和随后的摇杆移动。

另一次测试预置全场已清，并将 Gene 放到原版交互区域。用圆圈打开战后对白，叉键关闭，
再在原版返回门按圆圈加载 R102。原生 CPU 回放进入 R102 后连续运行 120 帧。
两条原版英文战后对白均通过绘制和关闭测试。

### 已验证的进展

原生 Windows 回放用原版叉键确认 R021 结算，测试路线领取了 50,100 G，并渲染 EV07
至最后一镜。调度回放跑完原版的全部 22 个镜头，释放过场对象后返回 R021。

第二关地图显示路线和原版的保存、继续、进入商店、进入赌场四个选项。选择继续会进入
R003，并预读原版 EV08 音频。另一条回放用原版 Start 跳过 EV07，再通过原版保存菜单
写入新槽位。新进程从标题菜单读入该存档并进入 R003，存档中的 50,100 G 和首关解锁
标记均已核对。确认覆盖会替换当前槽位并保留另一槽位及菜单图标。取消覆盖后，两份
存档均保持原样。

原生流程回放从继续选项进入 EV08，过场播完后切换到第二关的原版 R200 走廊。
开场镜头交还控制后，左摇杆能让画面中的主角走动。回放跑过了第一发投石机的发射、
飞行和落地。单独的检查也验证了原版落地特效和命中区域清理。

两条 Windows 回放加载原版格式的 R200 诊断存档，验证双方都能命中。按一次三角键，
两名敌人各被命中两次，血量都从 96 HP 降到 72 HP。另一条路线中，EM1A 的攻击使
Gene 从 100 HP 降到 92 HP，并触发了原版受击动作。
一条更长的 Windows 回放走过开场交战区，触发了原版道路事件。房间进度标记随之写入，
下一批两名敌人入场，Gene 保持 100 HP。后续回放用 Direct3D 呈现了这场战斗的 1,446 帧，
原版敌人的几次攻击让 Gene 的血量从 89 依次降到 78、67 和 56 HP。全程记录的图形错误为零。
另一条回放从原版格式的 R200 测试存档开始，按 R1 打开轮盘，用摇杆选择并确认冲击波。
原版命令 14 发射了一阶弹体，命中首枚钥匙携带者，使其从 72 降到 0 HP。Direct3D 呈现了
受击和撞墙反应。主角按录制的摇杆输入走近，在第 1221 个运行节拍拾取掉落的钥匙，
原版 HUD 在第 1225 个节拍显示 ×1。隔离测试存档的文件内容保持一致。另一条受控回放
预置两把钥匙，经原版提示确认后，游戏把两把钥匙存入房间记录并重置门的回调。
之后按原版门操作，Gene 落位在同一房间的 JMP1 到达点。Direct3D 呈现了淡入，
恢复后的手柄输入也使 Gene 在门的另一侧移动。正常路线的第二把钥匙拾取和落位后的
继续推进仍需验证。

后续原行为审查恢复了 R200 的原版换贴图及其精英敌人类型。当前测试等级下，三种换装
构造流程均以 388 HP 完成，并保留原版体型、动作选择和装备。原生测试还验证了手持武器，
以及敌人从管理器移除后的销毁流程。较早的修正基线 Windows 回放对上 1,540 条状态、随机数和输入，实际呈现 1,236 帧，
图形错误为零；第 720–723 帧确实显示了 part-15 攻击轨迹，这份历史证据继续保留。
更新后的整合回放推进至第 1558 个节拍，实际呈现 1,254 帧，图形错误为零；全部 1,558 条
状态／随机数记录及原始输入均与 CPU 回放一致，隔离的原版格式存档字节不变。
CPU 用时 10.688 秒，Direct3D 用时 83.328 秒，不含构建的实测运行加速为 7.80 倍。
CPU 的私有片头影片交付适配和真实有限音频等待仅用于 QA；实际 Direct3D 使用原生环境时钟。
第 1391–1394 帧显示出口门、Gene 与 HUD，ESP24 轨迹位于镜头外，因此不能据此确认其可见外观。
该次 Direct3D 回放停在 002CBF78 的语音路径。原版 EM0C 攻击声音现已通过 40 组真实资源
测试；后续 CPU 回放越过该边界，推进到第 1568 个节拍的 0012C0F8，存档字节不变。
新增的十个节拍仅有 CPU 验证。整合版全部 407 项原生检查通过，普通 Windows 主程序和
八个检查目标均从同一份源码在两个固定构建目录内构建成功。专项覆盖还包含 17 条 ESP24
和 14 条 part-15 内部测试。上文 R200 钥匙和门流程属于换贴图修正前的历史验证；
修正后基线的自然拾取钥匙和后续流程仍待验证。

这条流程回放此前用了原版 Start 快捷键跳过 EV07，并在原版 80 点冲击波命中前将
头目血量设为 60 HP。另一条满血战斗回放通过 L2 挑衅积攒斗气，闪避反击后命中两次。
满血获胜和第二关后续流程仍在开发。

Windows 端已能呈现 R104 头目战和 R101 支线竞技场的原版战斗。R104 播完原版过场后，
回放中的三角键攻击命中头目。另一条回放经原版钥匙卡门进入 R104，验证了头目的普通弹
从发射、飞行到命中和清理的流程。Gene 中弹后从 100 HP 降到 80 HP，同一路线加一次
右摇杆侧闪即可避开。R101 的原生 CPU 回放从未编辑的零钥匙卡存档进入支线竞技场，
打完原版四波、击败最后两名头目并拾起钥匙卡，持有数量从零变为一。后续几波的 Windows
画面呈现仍在开发中。

R104 的原版重试菜单已经能在 Gene 战败后接收回放中的叉键。原生流程清理旧房间、
恢复检查点并继续战斗，Gene 回到 100 HP，头目回到 1,000 HP。另一条 Direct3D
回放呈现了第二次命中，头目血量降到 991。R100 西区的回放通过原版输入积攒并激活
热血，已记入开门所需的十二次击倒中的十次。

R104 重试后，原生手柄回放验证了头目抱摔的两种结果。交替按叉键和三角键，
Gene 能以 100 HP 挣脱，随后可以移动并再次发动三角攻击。保持无输入会触发原版抱摔
受击与起身流程，Gene 剩余 77 HP。Direct3D 回放也呈现了抱摔与屏幕扭曲效果。
另一份测试档使用原版新游戏的默认装备，一次三角键
连中两段，每段扣 12 点，头目血量从 1,070 降到 1,046 HP。

- 从用户补丁镜像只读索引 1445 项资源和 81 个动态模块。模块哈希与固定上游一致；
  补丁主程序和加载映像与上游零售版不同，不能照搬其匹配结论。
- Windows fiber 实现原串行任务、嵌套 Scenario 调度和同槽位尾重启；DVD 队列读取
  真实 ISO，保留排序、扇区补齐和原等待逻辑。
- 存储卡提示文字、窗口和原 TIM2 光标已实际绘制。无卡和空目录分支执行原 Control、
  按键映射、有限真实音效和正常资源释放。原版格式的测试存档可从标题菜单恢复并进入 R100。
- 开场使用原版九个角色、动作、模型粒子、嵌套发射器和共享绘制队列。第九个镜头
  附近的最终合成帧可见原版角色和街道，开场相机和角色由恢复的清理流程退出。
- 存储卡 ADPCM 音效通过真实 XAudio2 处理；片头通过原生 FFmpeg 进程及 Windows
  音频设备播放。数值参考策略有明确范围，不声称完整音频或 PS2 实机位精确。
- 原系统、HUD、房间、相机和内存池初始化共用真实原生状态；描述解析不代表模型、
  动画、战斗或游戏场景已经完成。
- 首房间实际创建156个静态对象和全部69个冷启动OMS物件。玩家与子模型
  共用原版部件、节点、弹性骨骼和绑定；玩家初始化执行初始动作绑定、骨骼采样、
  地面IK与矩阵回写，随后完成出生和摄像机绑定。来自3EB的4个运行时教程
  物件使用原工厂和注册表。首个原始 FX 调用 0x30F228 创建 4 个环境发射器。
  后续片头帧创建原剧情特效，更新其生命周期，并绘制精灵和画面扭曲。
- 当时的回归构建通过 390 项原生检查，包括静音设备音频和影片解码。
  先前回归也完成了两项可选的独立 ADX 样本对比。受限 GPU 像素与独立 CPU 方程一致。
  绘制保留原 OT 的层级、
  深度、同桶后进先出和上一帧提交顺序。
- 同一DLL中的两个RNG对10272个种子完成20544次状态／浮点位精确比较，依据实际指令的受限模型验证；
  这不是 PS2 实机验证。上游匹配比例也不是本项目的移植完成比例。

R103 已运行原版增援并进入双头目战。手柄回放验证了强化启动、同时命中两名头目
以及强化耗尽后恢复普通行动，Direct3D 11 回放显示了光效出现和消退。受控测试
在最后一击前分别将两名头目的 HP 设为 12，再用实际攻击验证两次击败登记、原版胜利
标志与掉落。录像随后用手柄走到原版出口并按叉键，Direct3D 11 共呈现 587 帧。
淡入结束后，R102 显示角色、走廊和 HUD，Gene 剩余 90 HP，渲染器、GPU 和窗口
均无报错。另一段完整初始血量的录像验证了原版蓄力夹击，以及从背后用三角键命中头目时
的受击动作和脚步声。

合并构建验证了 R100 西区原版战斗登记的八次击倒，Gene 当时剩余 1 HP。R103 的另一条
手柄回放从两名头目各有 597 HP 开始。后＋圆圈及击飞碰撞分别将其打到 572 和 587 HP。
第一发轮盘冲击波各造成 80 点伤害。第二发冲击波及其击飞碰撞后，两名头目分别剩余
412 和 487 HP，Gene 在第 9,000 帧仍然存活。Direct3D 呈现了前两招的 462 帧，
渲染器无报错。完整血量的双头目实战仍在验证。

下一条固定手柄回放在两发冲击波之后启动强化。强化耗尽时命中两名头目，随后三角键
对两名头目各命中两次。第 9,650 帧两名头目剩余 450 和 383 HP，Gene 剩余 7 HP。
另一条西区固定回放到第 10,208 帧已登记九次原版击倒，Gene 剩余 1 HP。
当前西区出口条件要求十二次击倒。

Direct3D 11 已能从启动前准备的原版格式 R104 测试存档呈现原版 EV05 过场。
淡入结束后，首个镜头显示 Gene 面向头目。固定回放呈现到编号 9 的镜头，渲染器、
GPU、特效和窗口均无报错。更长的 Direct3D 回放验证了原版英文字幕。原生 CPU 回放播完
EV05，进入 R104 原版头目初始化。

另一条 Windows 回放从预置三张钥匙卡与测试落点的 R101 原版格式存档开始。固定手柄输入
打开原版门，在保存地图选择「继续」并进入 R104。Direct3D 在本次回放中呈现 1,170 个
场景帧，包含 R104 的头目过场，图形相关报错为零。用同一份 R101 测试档延长回放，过场
结束后左摇杆能通过原版行走状态移动 Gene。另一条从 R104 测试档开始的 Direct3D 回放在
淡出结束后呈现了头目场景里的行走。R103 双头目战也验证了两次前闪成功保住血量，获得
Heat 和段位分。实战收齐三张卡和完成头目战仍在开发。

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
自制源码核验工具见 [证据工具说明](docs/EVIDENCE_TOOLS.md)。
独立 [PS2 移植 skill](skill/ps2-source-port/SKILL.md) 随开发维护。

原加密标题 BGM 已逐样本匹配独立 vgmstream 输出；真实资源测试也覆盖附属 ADPCM
音效与原随机音高。世界绘制保留原共享 OT 顺序、材质和打包坐标，完整 16 位 XY 覆盖
通过独立逐像素检查。原行走／跑步状态及 PL00 动画根位移已通过分项测试，平台模拟量
输入仍在接线。开场最终合成画面已验证淡入、对话姿态和镜头切换，下一段剧情调度和
战斗仍在恢复。

接下来继续首战和开门流程，验证后续场景、游戏内存档和完整游戏流程。
本地提交保留回退，大节点才推送。当前状态见 [进展数据](docs/progress.json)。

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
[ordinary frontier summaries](docs/native-frontier-summary.md).

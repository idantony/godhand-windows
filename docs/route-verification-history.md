# Build-pinned route verification history / 各版本路线验证记录

These historical runs retain their own source and executable scope. Later original-logic corrections may change their controls, RNG or outcome; consult the current README and frozen receipts for current verification.

这里保留各版本的实测记录。后续原逻辑修正可能改变控制路线、随机数或结果；当前验证范围以 README 和对应冻结回执为准。

**Earlier combined routes / 较早整合路线 · 2026-12-06**

Build `549ce9d` matches14830 shared R100 Move observations to17329/Gene5,
all14699 R101 inputs/states to Gene100/zero keys/26ECD0, and all20800
R102-save→R103 inputs/states to a frontier0 cap with Gene defeated.
The default native suite passes436 tests on79c4fc6;20 optional checks were
unrequested. These precede the later original probe/recoil and retreat-tail
corrections and are not the current combined-source baseline.

`549ce9d` 匹配R100的14830条Move观察，到17329步剩5血；R101的14699步输入／状态
全部一致，终点100血、零钥匙卡；R102存档到R103的20800步全部一致，到上限frontier0，
玩家已阵亡。79c4fc6通过436项默认原生测试、20项可选检查未请求。这些结果早于原版
反击／受击和后撤尾部修正，不是当前整合源码的基准。

CPU build `d817061` completes the R100 heavy enemy's death and fade on the
new-game recording. At Work clock 16,864 the manager releases that enemy.
The replay continues to another enemy's effect at tick 16,921. The same
executable matches all 13,687 inputs and states on an R101 recording, with
Gene at 64 HP and zero keycards. [Heavy enemy verification](heavy-zero-health.md)

CPU 构建 `d817061` 在新档录带中完成了 R100 重型敌人的死亡和淡出，管理器在
Work 时钟 16,864 将其移除。回放继续到第 16,921 步另一名敌人的特效请求。
同一个程序也逐步复现了 R101 录带的全部 13,687 步输入与状态，终点 Gene 有
64 HP，钥匙卡为零。[重型敌人验证说明](heavy-zero-health.md)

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
recording still stops at tick 5,895. [Route details and earlier tests](PROGRESS.md)

整合版 `e171a69` 通过 428 项原生测试。另一条 R102 存档 CPU 回放从死亡菜单选择重试，
玩家以 100 HP 重回同一房间。11,786 条输入和状态全部对齐，三个存档文件的哈希保持一致。
西街物件路线仍停在第 5,895 步。[各路线实测与历史记录](PROGRESS.md)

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

[Verification details / 验证详情](PROGRESS.md)

See the [short R100 upload-cache measurement](structured-upload-cache.md) for its scoped performance and pixel/state checks.

有界结构缓冲缓存的短 R100 性能及像素/状态核对见[测量说明](structured-upload-cache.md)。


## Original-call checkpoint f256cc4 / 原版调用阶段

**Current measured routes / 当前路线实测 · 2026-12-06**

This is an unfinished native source port. Combined source `f256cc4` passes
436 native tests and builds the ordinary Windows program. Its single CPU
executable independently verifies these four recordings:

| Route | Same-build verification | Terminal |
| --- | --- | --- |
| R100 New Game, Triangle | 14,667 shared Move observations match | Tick 17,166: Gene 10 HP; enemy stamp11 HP0, original fall entry `0024C0F0` still partial |
| R101 grab escapes and counters | All 14,310 inputs and states match | Gene 73 HP, key carrier 219 HP, zero keys; next mirrored idle call `00157568` |
| R101 corrected rear evade | All 15,082 inputs and states match | Frontier0 at cap; Gene10 HP, carrier277 HP, zero keys |
| R102 enemy charge | All 3,160 inputs and states match | Tick3159 completes EM00 HP53→33; reverse collision at3160 stops in `0020A178` |

All 1,294 default native build/test steps pass; 20 optional hardware/codec
checks were unrequested. The saved routes use isolated card copies: three
files remain unchanged per run, with matched sound-release waits. New Game
creates no card. These are CPU logic/packet checks, with clean host teardown;
this milestone does not add a new GPU gameplay run or establish room clearance.

Original-source review corrected counter-probe ordering and a missing rear-evade
random choice. Motion returns now retain the actual completed original call,
including its resource, start, blend, mirror and release contract. Older
recordings keep their own build labels when those corrections change a route.

Earlier Windows verification includes 18,850 presented R100 scene frames and
46 heavy-death updates matching CPU, and ordinary keyboard hit/capture/close
runs. The [short R100 cache measurement](docs/structured-upload-cache.md)
reduces mean frame-loop time by 3.3–4.8%, with identical states and 24 captured
pixel planes. That measurement does not establish whole-game performance.

这是尚未完成的原生源码移植。整合源码 `f256cc4` 通过436项原生测试，普通 Windows
主程序构建成功。同一 CPU 程序独立验证了上表四份录带：R100 三角攻击路线的14,667条
Move观察一致，第17,166步 Gene剩10血，stamp11敌人生命为零，仍停在原倒地入口；
R101 两次挣脱反击路线的14,310步输入和状态全部一致，Gene73血、持钥匙敌人219血，
钥匙为零。另一份后撤修正录带复现15,082步，终点 Gene10血、敌人277血、零钥匙。
R102 冲撞路线复现3,160步：第3,159步完整结算敌人生命53→33，下一步反向碰撞仍待接入。

默认构建与测试共1,294个步骤全部通过；20项硬件／codec可选检查未启用。各存档路线的
三份卡文件保持一致，音频退场等待匹配，新档路线没有创建存档。以上是 CPU 原逻辑和
图形包验证，均正常清理；本轮未新增 GPU 玩法实测，也不能证明房间清场或连续通关。
原函数审查修正了反击探测顺序和后撤末尾漏掉的随机选择，动作返回按真实完成调用的
资源、起始帧、混合、镜像和释放参数核验。旧录带保留各自版本，避免把旧宿主错误当原版行为。

此前已验证 R100 的18,850个实际
场景帧、46次重型敌人死亡更新，以及普通窗口的键盘命中、采图和正常关闭。
[短路线缓存优化实测](docs/structured-upload-cache.md)改善3.3–4.8%帧循环耗时，
状态与24张像素平面保持一致，不能扩大为全游戏性能结论。

[Detailed historical runs / 历史实测详情](docs/route-verification-history.md) ·
[Verification details / 验证详情](docs/PROGRESS.md) ·
[Resume instructions / 工作恢复记录](skill/ps2-source-port/references/resume.md)


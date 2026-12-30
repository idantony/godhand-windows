# Verified progress

This source port remains incomplete. Bounded native gameplay is verified below.
The chosen route is readable recovery with native platform adaptation.
[Machine-readable results](progress.json) separate focused route checks
from the broader test run recorded under `current_milestone`.

## Pressure counters / 受击反击

Ordinary hits use the original behavior tables to check the five reaction
selectors. A selected pressure counter restores HP before starting the
timer and requesting CORE 7C. A paused sound retains the issued animation
and original hit. Tests cover a changed sequence, rank, resource generation
and copied call. The final random draw occurs once after the sound returns.

普通命中使用原版行为表核对五个受击参数。触发反击后，先恢复生命值，
再设置计时器并请求 CORE 7C 音效。音效暂停期间保留原动作和命中记录。
测试覆盖了替换动作序列、改变难度、更换资源代次和复制调用的情况。
只有音效调用返回后才进行最后一次随机抽取。

The hit handler at `20A768` checks the reaction selector and rank.
Eligible hits add 5 points when recorded power is below 10. Higher values,
including 10, add 20 points.
A running timer suppresses the increase and still allows the threshold
check. The activation hit test uses an effect that keeps its base power
even with the amplification flag set. It interrupts both sound calls,
changes the recorded power to check rejection, then resumes the original
hit and checks the timer and the random state.

原版 `20A768` 按受击参数和难度判断能否积累反击值。符合条件时，
命中记录中的威力低于 10 就加 5 点，否则加 20 点。计时器运行期间
不加点，仍要检查是否超过阈值。测试使用一种带增幅标记仍按基础威力
计算的命中，分别在两次音效调用中断时篡改威力并确认程序拒绝续播。
恢复原记录后再继续，核对计时器和随机数状态。

## Idle, turning and retaliation / 待机、转身与反击

The idle and signed turn tables select the original motion and event
sequence. The same completed step feeds attack selection and the
continuation after a decline. The selection can change before the next
animation starts. Tests include a missing sample, a changed resource,
the two hand slots and a retry with unchanged random state.

A separate input tape previously stopped inside the rank-two counter
probe. On the native CPU build the preceding states matched through tick
4,293. At 4,294 the target went from 16 HP to 12. Neutral input then
reached tick 5,200 without another unsupported operation. The player died.
This tests the hit and its continuation, without establishing room clearance.

待机、左转和右转按原表选取动画与事件序列。选招和未出招后的移动共用
本次采样，即使下一动作已经改变，也能核对刚才播放的动画。测试覆盖缺失采样、
资源失效、双手装备和中断重试，并核对随机数状态。

另一段普通输入曾停在二级反击判断。原生 CPU 版前 4,293 次更新与旧回放一致，
第 4,294 次更新时目标生命值从 16 降至 12。后续空输入跑到第 5,200 次更新，
没有再遇到未实现的操作。玩家阵亡，这段记录只验证了受击和后续流程。

With the same controller continuing after that hit, the next independent
CPU replay matched all 6,337 inputs and states. Two enemies fell and a third
had 47 HP left when the player died. The test does not establish room clearance.

让测试手柄在这次命中后继续操作，独立 CPU 回放的 6,337 次输入和状态全部吻合。
两名敌人倒下，第三名敌人剩 47 点生命时玩家阵亡。尚未验证这个房间能正常打通。

<a id="ordinary-combat"></a>
## Ordinary input in the opening fight / 开场普通手柄战斗

The CPU probe used a connected window input prefix through tick 3,690.
The [combat controller](qa-waypoint-pad.md#combat-from-a-live-roster)
then steered towards nearby opponents and pressed Square. It changed
only the pad. A fresh stock CPU process reproduced all inputs and reported
states through tick 5,929. Two enemies reached zero HP. The run stopped
when the player's HP reached zero. This checks a bounded fight. It does
not establish a cleared room, frame accuracy on PS2 or a full playthrough.

- On a fixed earlier tape the heavy target took a hit at tick 4,224
  (428 to 398 HP). Its reaction uses the original substate table.
- A second tape reproduced the same states through tick 4,519.
  At tick 4,520 the selected capture began. With neutral input after
  that tick the game continued through tick 4,780.
- The two unarmed models use the same issued motion, selected sequence
  and sampled events. The tests check paused release, wrong resources,
  stale calls, both mirrors, both rank-dependent sequences and the three
  attached effect emitters. The emitter keeps its model and part after
  the AI changes action.
- A separate input stream interrupted a melee swing at tick 4,455.
  A four-point punch reduced enemy HP from 74 to 66. With the suppression
  timer active, the same punch at the same animation sample dealt four.
  Re-entering the completed hit did not repeat the debit.

CPU 测试先重放前 3,690 次窗口输入，再由测试工具根据场上敌人控制方向和方块键。
工具只发送手柄输入。关闭自动决策后，独立进程从启动开始重放，5,929 次更新的
输入与记录状态逐次一致。两名敌人生命值归零，随后玩家阵亡。这段验证只覆盖
一场有限时长的战斗，尚未证明清场、PS2 逐帧一致或全流程通关。

- 固定输入在第 4,224 次更新击中重型敌人，生命值从 428 降至 398，反应由原版子状态表决定。
- 第二段输入的前 4,519 次更新与旧记录一致，第 4,520 次更新开始抓取。
  之后松开按键，游戏继续到第 4,780 次更新。
- 两种空手敌人共用动作、难度对应的事件序列和采样结果。测试覆盖暂停后继续释放、
  错误资源、过期调用、左右镜像、两种难度序列和三个特效发射器。角色切换动作后，
  已生成的特效仍挂在原模型的对应部位。
- 另一段输入在第 4,455 次更新打断敌人的近战动作。基础伤害为 4 的拳击命中易伤窗口，
  生命值从 74 降至 66。相同采样在抑制计时器生效的测试中只扣 4 点。重复处理同一次
  命中没有再次扣血。

<a id="rear-evade"></a>
## Rear evasion / 后撤闪避

The game selects a clip at the start of a rear evade and makes a second
choice when that clip exits. The two lookups have different index ranges.
`436120` has 122 entries and 19 distinct targets. The native decoder returns
the animation pair, duration, speed and required service. Tests check
the ordinary rows against the original loads and the special rows against
both draw outcomes and both sequence variants.

At exit, `436310` has 127 entries. The current handlers cover 9 of 17
targets, shared by 118 entries. The other 8 targets stop explicitly.
A decoded row still needs a live actor, the correct equipment and the
required service. For dependency `0x250`, squared distance above 9 selects
a direct successor. At exactly 9 control returns to the shared selector.
An attack ending with no active event flags can still be valid. The
interval check uses the sequence issued for that attack. For direct
evades the selector can accept a verified clip, seek position, mirror
and completed sample from the caller. The shared EC/F0 pair still needs
its deflection or recoil history.

后撤开始时选动画，结束时再选下一步。两次查表的起始编号不同。
第一张表 `436120` 的 122 项共用 19 个入口。原生代码解析出动画和事件序列、
时长、速度以及所需的特殊操作。测试对照原始读取指令核验普通项，
并检查特殊项在不同随机结果和序列标记下的选择。

第二张表 `436310` 的 127 项共用 17 个入口。目前已接入 9 个，涉及 118 项。
其余 8 个入口会明确停止。实际播放还要检查角色、装备和特殊操作是否就绪。
例如编号 `0x250` 的距离平方大于 9 时直接确定下一招，等于 9 时回到共用选择流程。
攻击结束时事件标记可以为零，校验依据是出招时绑定的事件序列。
普通后撤会核验动画、起始帧、镜像方向和采样状态，再交给共用选择流程。
格挡和受击后撤都能使用 EC/F0，仍要核对之前的动作。

<a id="movement-dispatch"></a>
## Enemy movement / 敌人移动

- Slow walking reads the 125 entries of the original table at 4352E0.
  They lead to 21 handlers. The test compares the 19 simple handlers
  with directory loads in the user's executable. Two more choose a
  sequence or request a voice cue. A linked companion still needs its
  own actor when the link is active.
- An R100 enemy outside the former placement list now starts a slow
  walk. A test pauses the release of the previous animation, rejects
  changes to the facing, sequence or equipment, then completes the
  release. The walk timer consumes one random draw across retries.
  Unarmed walk, approach and chase share a check at the new bind. Both
  facings reject a mismatched event sequence or a wrong blend duration.
- The wall check uses the hit surface. If it misses, the next check
  uses the current scene's jump data. For EM11 the retreat decision
  comes first and compares horizontal distance to two destinations.

- 慢行读取原版 4352E0 表。125 个表项指向 21 种处理逻辑，其中 19 种直接读取
  动画和事件序列的目录。测试逐项核对了用户程序里的读取指令。另外两种涉及
  序列选择或语音。需要联动随从时，仍缺独立的随从角色。
- R100 中一个原先不在名单里的敌人现在能开始慢行。测试暂停旧动画的释放，
  分别检查镜像、事件序列和武器归属错误都会被拒绝，恢复后慢行计时只消耗
  一次随机数。空手慢行、接近和追赶共用一套新动作检查，两个朝向都拒绝
  错配的事件序列和错误的动画混合时长。
- 墙面检测按碰撞表面属性判断，未命中后读取当前场景的跳跃数据。EM11 会先
  判断是否撤退，选择目的地时比较两个候选点与玩家的水平距离。

- In the R104 test, the enemy finishes action 66, chooses action 13 and
  starts walking on its next update through the original method table.
  The test checks both animation offsets, the release of the previous
  sequence and the random draw used by the pose update.
- Destination modes 0, 1, 2, 3, 6 and 7 use three tables. The native code
  shares the turn, motion sample, root movement and arrival checks. Modes
  2 and 3 can request a line-of-sight check. The return-home mode keeps
  its own arrival action. Entries that need a sound or a linked object
  still require those services.
- Approaching the player uses a separate table at 435500. Its 125 entries
  lead to 24 distinct handlers. Nineteen load an adjacent animation and
  event sequence. The rest use flags, distance or voice cues. Timeout
  transitions now depend on the live enemy type. The tests match the
  direct loads against the original instructions, check the order of
  equipment overrides and reject stale actors and sequences before
  sampling. They cover selected encounters. Full campaign play and all
  linked-object and sound paths remain unverified.

- R104 的测试中，敌人完成动作 66，选中动作 13，在下一次更新时经原版方法表
  开始走动。测试核对了动画与事件序列的偏移、旧序列的释放，以及姿态更新消耗
  的随机数。
- 目的地模式 0、1、2、3、6、7 使用三张表，共用转向、动画采样、根节点移动和
  到达判断。模式 2 和 3 可以检查视线，返回原位时有独立的到达动作。涉及声音
  或联动物件的分支仍依赖相应服务。
- 接近玩家时，原版使用 435500 表。125 个表项指向 24 段逻辑，其中 19 段直接
  读取相邻的动画和事件序列，其余根据标记、距离或语音请求处理。超时换招按
  当前敌人类型决定。测试逐组对照原版读取指令，检查装备覆盖顺序，并验证
  失效角色和旧序列会在采样前被拒绝。验证覆盖了部分战斗，完整通关、联动物件
  及声音仍需继续验证。

<a id="enemy-motion-tables"></a>
## Enemy motion tables / 敌人动作表

- The two fall tables contain 117 selectors and 12 distinct pairs of
  handlers. One shared routine chooses the direction from the fall side
  and mirror bit. Three pairs use one animation for both directions but
  change the effect. Two different handlers can use the same animation
  while only one plays an extra voice.
- An ordinary get-up selects one animation using the incoming sequence
  flags and stun timer. Once it starts, the original call identifies the
  animation even after those values change.
- Ten live dependency values select the same two turn rows. For an
  unarmed turn in that group, the registered owner and loaded data select
  the animation. A suspended release keeps the chosen direction. The next
  action requires a real end sample. The tests reject a swapped sequence,
  an expired resource and a turn still in progress.
- A single routine now steps the animation and calls the selector on
  completion for pickup, both recovery actions, action 66 and the final
  clips of attacks 0C and 29. The caller still controls root motion and
  attachment order. The recovery caller checks the issued animation and
  sequence against the original dispatch table, including the equipment
  override. A pause before selection can resume without another sample,
  sound or random draw. Tests reject an altered endpoint or release flag.
- Two breakable objects in different rooms now issue sounds through the
  same live request. A changed sound bank invalidates an old request.
  Tests use muted playback.

The table counts describe selection logic. They do not count completed
encounters. A CPU replay matched 3,850 recorded Windows states through
load, death and retry with both save copies unchanged. This comparison
checks gameplay state only. An unassisted campaign remains unverified.

- 两张倒地表共有 117 个选择编号，指向 12 对处理函数。统一入口根据倒地方向和
  镜像标记选动作。三组处理函数左右共用动画，特效仍按方向区分。另有两组
  处理函数使用相同动画，其中一组会额外播放语音。
- 普通起身根据落地时的动作标记和眩晕计时选动画。开始后沿用当次调用记录，
  计时器归零或标记变化都不会中途换动作。
- 拾取、两种恢复动作、动作 66 和攻击 0C、29 的收招共用采样和选招流程。
  各自保留原版的位移与装备挂接顺序。恢复动作根据原版分派表核对已经发出的
  动画和事件序列，包括持械时替换的动作。选招前暂停再恢复，不重复推进动画、
  播放声音或抽取随机数。测试覆盖了篡改结束位置和释放标记的情况。
- 10 个运行时编号共用两行转向数据。此组空手转向根据当前对象和所载资源
  取动作。释放旧动作时即使中断，也会保留已选方向。转向真正播完才会进入
  结束后的决策。测试覆盖了事件序列错配、资源失效和动作未结束。
- 不同房间的两种可破坏物件共用实际破碎请求发声。切换音库后，旧请求失效。
  验证时保持静音。

这些数量表示选动作的规则覆盖范围。读档、死亡和重试的 CPU 回放与 Windows
实机操作记录连续 3,850 帧状态一致，两个存档副本均未改变。对比只检查游戏
状态，无辅助完整通关仍待验证。

<a id="prop-methods"></a>
## Breakable objects and equipment / 可破坏物件与武器

Fourteen original Move routines differ in the location of their state table.
The Windows port reads the descriptors from the loaded executable and uses
native handlers. Across their 202-instruction break methods, four sites
vary. They select the effect, sound program, fragment initializer and part
limit. Mesh switching and vertical velocity vary independently in the
initializer. Item selection still has its own continuations.

- OM41A uses mesh layers and a 0.4 upward multiplier. A real placement
  produced eight fragment records from 48 random draws. Retrying the
  suspended collision call preserved the records and stream position.
- OM325 calls bank 2, program 0. The previous implementation selected the
  disabled program 2. A muted test verified the original R200 sample at
  16 kHz, nonzero decoded audio, and a native voice with the expected
  pitch-adjusted duration. OM419 requests program 2 on hit. The actual
  R302 bank disables this row, so the audio service returns no handle.
- The equipped attack selector checks the live right-hand attachment,
  current movement and the sampled interval. Changing the room alone
  no longer changes eligibility. Movement playback shares the same
  open and step calls after interruption.

The tests cover representative paths. Some object checks stop at the
sound or collision service. Completion of every item drop and ordinary
unassisted campaign play remain unverified.

14 个原版 Move 函数只有状态表位置不同。Windows 版从加载的游戏文件读取方法表，
用原生代码执行。破碎函数各有 202 条指令，只有四处不同，分别选择特效、音效、
碎片初始化方法和部件上限。模型切换方式与碎片纵向速度可独立变化。掉落选择
保留各自的后续处理。

- OM41A 按模型层切换，纵向速度倍率为 0.4。实物测试用 48 次随机数生成了
  8 块碎片，碰撞调用暂停后重试，碎片记录和随机数位置都没有变化。
- OM325 破碎时原版调用 2 号音库的 0 号音效。旧实现误选了已禁用的 2 号。
  静音测试确认 R200 的原始音频为 16 kHz，解码数据非零，原生播放长度符合
  变调结果。OM419 则在受击时请求 2 号音效，实际 R302 音库禁用了这一项，
  因此音频服务返回空句柄。
- 持武器选招会检查右手实际装备、已发出的移动动作和采样区间。只改变房间号
  不会改变选招资格。移动动画共用启动和中断后继续播放的逻辑。

测试覆盖了代表性路径，部分物件只验证到音效或碰撞调用。全部掉落结果和无辅助
完整通关仍待验证。

<a id="prompt-dispatch"></a>
## Action prompts and borrowed motion / 动作提示和借用动画

The Windows host routes an accepted prompt by its original callback.
During a grab, a native reference keeps the issuing actor and resource
generation through selection and a suspended call. A changed target cannot
inherit the previous press. The player and enemy now share the same
ownership check for short grabs. Scripted exits keep their own unit checks
and task arguments.

Windows 端按选中提示的原版回调处理输入。抓取提示记录发起者和资源代次，
从选中到中断恢复都核对同一对象，后来的敌人不能接走先前的按键。短抓时，
玩家和敌人共用同一套来源检查。特殊出口仍会检查触发区域和任务参数。

A native fixture places the player near part 4 of an enemy from R602, then
presses the action button. It checks a stale slot, a blocked press and
a retry after the button is released. The enemy enters 5D phase 2 and the
player enters class 1 action 1E. Separate checks exercise the borrowed
motion pairs for 1D and 1E. The two rear strikes share class 0 action 17.
A frame test starts from the original method table and pauses motion
binding, camera setup, sampling and slowdown through test callbacks.
It reaches hit detection with one rank award. Full fights, visual timing
and continuous play through these encounters remain unverified.

原生测试将玩家放到 R602 敌人模型的第 4 号部位附近，再按下动作键。
测试覆盖失效提示、战斗状态阻止操作，以及松开按键后的中断恢复。敌人进入
5D 动作的阶段 2，玩家进入第 1 类动作 1E。另有测试检查 1D、1E 借用的
动画与序列。两种向后反击共用第 0 类动作 17。帧测试从原版方法表开始，
通过测试回调让动画绑定、相机设置、采样和慢动作分别暂停，确认执行到
命中判定时只加分一次。完整战斗、画面时序及连续游玩仍待验证。

### Common scene and motion services / 场景和动作共用逻辑

The scene scripts now use a shared area-center lookup in 18 places, a
jump binding in 10 and an enemy status query in 13. The area tests check
a truncated ID, an absent unit and a disabled unit. Required and optional
lookups still handle absence differently.

A shared root step handles 71 enemy paths that apply rotation and then
translation at unit scale. A forced failure between the two checks that
retry applies only the missing translation. Paths with a different scale
or an intervening event keep their original order.

Player actions 34 and 35 use two PL00 clips with the same placement
and camera logic. They preserve the player's height. They share camera
tracking, sampling, exit and movement with action 17. The strike alone
uses scoring, hit detection and the input tail. Tests use the original
dispatch table with interrupted callbacks and separately bind the clips
from disc with an active previous sequence. They do not establish both
actions occurring during continuous play.

场景脚本中有 18 处共用区域中心查询，10 处共用跳跃设置，13 处共用
敌人状态查询。测试覆盖编号截断、缺少区域和区域停用，并保留必需查询
与可选查询在缺少区域时的不同行为。

71 处敌人动作按原顺序先旋转再位移，两步的倍率均为 1。测试在两步之间
触发失败，确认恢复时只补位移。倍率不同或中间有事件的动作保留原有顺序。

玩家动作 34、35 使用不同的 PL00 动画，定位时都保留当前高度。两者与
动作 17 共用相机跟随、采样、退出和位移。只有反击执行加分、命中判定
和后续输入。测试从原版分派表进入，在回调处中断再恢复，另用光盘数据
检查替换旧动画序列。仍需在连续游玩中验证两种定位动作的触发和画面。

<a id="grab-tables"></a>
## Grab attempts, misses and holds / 抓取、落空与抓住玩家

The game selects the grab animation separately from the action it sends to
the player on contact. Of the 60 table entries sharing one short animation
layout, 58 select one hold and two select another. A successful reach sets
the attacker's cooldown and disables its collision before the player
callback. A miss can leave the same animation playing after armor expires.

原版分两步决定抓取动作。共用同一种短抓取布局的 60 个表项里，58 个抓中后
触发一种擒拿，另外 2 个触发另一种。抓中时先设置敌人冷却并关闭其碰撞，
再调用玩家逻辑。抓空后即使霸体结束，原抓取动画仍可继续播放。

The player then dispatches the request through the original 42-slot action
table. A native R504 test moves the target within reach and lets the enemy
choose and sample its combo. It reaches argument 11, pauses, resumes and
changes to the hold state. The test checks the queued effect, distortion
update and particle retirement. The callback is a test double. This does
not establish a playable boss fight.

玩家端通过原版 42 项动作表处理请求。R504 原生测试把目标移到攻击范围内，
由敌人选招并推进连招。抓取请求以参数 11 进入测试回调，暂停后继续，敌人
随即进入擒拿状态。测试还检查了特效队列、扭曲效果更新和粒子回收。
这里用测试回调接收抓取请求，尚未验证完整头目战。

The directory test reads both original 125-entry tables and checks the two
lower selectors that take the default path. It also checks changes at the
distance thresholds. A separate CPU replay starts with 4,127 recorded Windows
input steps, then uses scripted controller input to dodge, approach and
punch. At step 4,302 an enemy that missed a grab loses three HP and reacts.
The replay reaches step 5,520 without an assist or save changes. These checks
cover dispatch and a combat sequence. Full fights and chapter progression
still need live Windows verification.

目录测试读取原版两张各有 125 项的表，另检查走默认分支的两个较小编号和
距离阈值。另一项 CPU 回放先复用 4,127 步 Windows 输入记录，再用手柄脚本
闪避、靠近和出拳。第 4,302 步，抓空的敌人损失 3 点生命并进入受击动作。
回放运行到第 5,520 步，全程未开启辅助，存档没有变化。上述验证覆盖分派和
一段战斗，整场战斗与连续过关仍需在 Windows 实机验证。

Correcting the attacker's collision changed its subsequent position. In
two replays the first positional difference occurred at step 2,998 and
in the shorter replay at step 3,413. The earlier collision trace is no
longer a position reference. A separate muted Windows run from a copied
save reached death, retry, restoration to 100 HP and a subsequent hit.
That check used state records and did not compare pixels or audible output.

修正攻击者的碰撞后，敌人位置随之改变。两条回放首次出现位置差异在
第 2,998 步，较短的一条在第 3,413 步。旧版轨迹不再作为位置基准。
另一次静音 Windows 测试从存档副本进入战斗，记录了死亡、重试、恢复
100 点生命和再次受击。该测试读取运行状态，未比对画面或试听声音。

<a id="shared-chase"></a>
## Chase, attack selection and scene regions / 追击、选招与场景区域

An unarmed chase uses the active enemy type to select a motion and its event
sequence. A stride ending can trigger a decision before movement. After
movement, a second decision can occur when squared distance exceeds 9.
Both use the same animation sample, even if the first decision changes the
action. Tests exercise a live stride, a wrap, mirrored playback, an incorrect
sequence and a stale playback position.

空手追击按敌人当前类型选择动作与事件序列。一轮动画结束时，敌人可能在
移动前先选一次动作。移动后，如果距离平方大于 9，还可能再选一次。即使
第一次已经改变动作，两次判断也共用刚刚播放的动画采样。测试覆盖播放中、
循环结束、镜像动作、序列错配和播放位置过期。

The facing and close-range tables identify ten enemy types that share a
decision. Two more tables determine whether to draw again and how to act
at range. Tests use the original tables and check the grab threshold, exact
random draws and cooldowns. A paired attack starts the shared cooldown with
no personal lock. A normal close strike also starts the personal lock.

朝向和近战表共同确定了 10 种共用选招逻辑的敌人。另两张表决定是否再次
抽取随机数，以及拉开距离后的动作。测试读取原版表，核对抓取阈值、随机数
消耗和冷却时间。配合攻击只启动队伍冷却，普通近战还会启动个人冷却。

Player input and enemy decisions share the scene's ordered regions. Jump
and hazard checks retain the original room and enemy exceptions. Tests use
controlled regions on registered actors and check that a retry preserves
the chosen motion and random stream. These are component checks. They do
not establish that an entire encounter or chapter is playable.

玩家输入和敌人决策共用场景区域查询，保留原版对跳跃区、危险区及特定
敌人的例外规则。测试为已登记的角色设置受控区域，核对重试时的动作和
随机数状态。这些检查只覆盖相应逻辑，整场战斗和章节仍需连续实机验证。

<a id="shared-recovery"></a>
## Shared recovery and radial effects / 共用收招与环形特效

The original switches at `43AC50` and `43AEE0` use the enemy's current
dependency after a model exchange. The default branches share a directory.
State `6B` skips row `3E4`. State `6C` can select it. A nonzero `6C` detail or an
equipped right hand can override the pair after the draw. Movement, hit reactions and sound
now check the same motion and sequence. A regression test on the mounted
data reproduced a mismatched pair being accepted before the fix.

原版根据换装后的敌人类型选择收招动作。普通分支共用同一个动作目录。
`6B` 跳过 `3E4`，`6C` 可以选中它。`6C` 细节字段非零或右手装备生效时，原版先抽取再覆盖。
移动、受击与声音现在核对同一对动作和事件序列。测试用真实资源复现了
旧版会接受错配序列的问题，并检查了新版本能否拒绝它。

A test using the R402 and R802 actors follows the sound event through the
last animation sample. The default path now reaches the original escape
choice in the real room and with a changed test room. A stale sequence,
missing end signal, pending sound or altered endpoint stops before the
choice. The fixture stops at the following opacity service. It does not
exercise navigation or a complete room.

测试使用 R402 与 R802 的真实敌人，从声音事件继续运行到动画结束。
普通收招能在原房间和改过编号的测试房间进入原版脱离动作。序列错配、
结束信号缺失、声音等待中或末帧时间被改动时，均会在选招前停下。
独立测试到后续透明度服务为止，未覆盖导航或整关流程。

Free radial emitters with ESP00 children use the same timing and radius
rules in event and ambient tables. The host validates the registered
record, live pool slot and serial. A test cloned the input in memory and
changed the host room, burst size, radius and start time. Both the original
25-particle burst and the delayed three-particle variant completed. For
this resource the particles outlive the emitter. The event sweep releases
them without a second random draw.

事件表和场景表中的无挂点环形特效共用时钟与半径规则。测试在内存中改变
房间编号、发射数量、半径和启动时刻，验证原版 25 个粒子与延迟发射的
3 个粒子。该资源的粒子在发射器结束后仍然存在，由事件退出流程回收。
重复清理不会推进随机数。挂在角色骨骼上的特效仍需另行检查。

These tests cover the listed branches. Continuous rendering and ordinary
gameplay through all stages remain unverified.

上述验证只覆盖相关分支。全程连续渲染和无辅助通关仍待验证。

<a id="melee-retries"></a>
## Interrupted attacks and sound banks / 出招中断与音库分配

A strike keeps the animation sequence it selected even if Heat changes
while the previous effect is being released. Movement, hit reactions
and sound checks now share the four strikes selected by `21BA1C`. Some
callers still restrict those strikes by shield, frame count or effect.

The original `437440` table gives the five extra choices for dependency
`23A`. The tests run the selector, bind both sequences of each strike
and check the first local sound. Loading two other banks first moves
the same sounds from slot 1 to slot 8. Both orders passed with native
output muted. A wrong slot, a stale generation, a changed sequence or
a wrong mirror was rejected.

| Active dependency / 当前编号 | Assigned slot / 实际槽位 | Sequences checked / 序列数 |
| --- | --- | --- |
| 240 | 1 | 23 |
| 23A | 1 | 33 |
| 23A | 8 | 33 |

出招时已选定动画序列。释放上一个特效期间即使热度跨档，恢复时也会沿用原来的
选择。`21BA1C` 的四招共用一张表，持盾、帧数和特效限制仍按各自的原版条件判断。

`23A` 比基础六招多出五个选项。测试从原版 `437440` 表选招，检查每个招式的
两档序列、受击时保留的动作及首次本地音效。先载入其他两个音库会让同一音库从
槽位 1 移到槽位 8。两种顺序均通过静音测试。传错槽位、过期资源、错误序列和
错误镜像均被拒绝。

Both revisions matched 120,057 opening trace records each. This verifies
the tested sequences and CPU state only. Listening quality and a full
unassisted campaign remain unverified.

两版各自匹配了 120,057 条开场记录。本次验证只覆盖所测序列和 CPU 状态。
听感和全程无辅助通关仍待验证。

<a id="melee-dispatch"></a>
## Melee selection and the R104 result / 近战选招与 R104 结算

The default strike now has one selector. The primary switch at `437150`
and the alternate switch at `437350` have different lower bounds. An
actor can enter the default attack without indexing the first table and
still have a distinct entry in the second. The five-way choice reads
`437440`. A failed lookup leaves the random streams and the output intact.
Other families share the primary switch to choose a fixed strike, a kick,
a pair of attacks or the high attack sequence.

The physical model and the attack directory can differ. One registered
MD4 actor uses the standard 202 attack rows. The native caller checks
the live model, resource, motion, sequence and mirror when issuing the
attack. A later hit can still sample the previous clip.

| CPU replay / CPU 回放 | Observation / 观察结果 |
| --- | --- |
| R104, no assistance / 无辅助 | 4,127 recorded Windows states, then scripted input to tick 6,330. Player HP reached zero at 5,178. / 复现实录的 4,127 帧，再用脚本输入至第 6,330 帧。玩家在第 5,178 帧血量归零。 |
| R104, private test build / 独立辅助测试 | At 4,950 the test lowered boss HP from 988 to 1 once. A normal hit defeated the boss at 4,984. Results began at 6,762 and R002 loaded at 7,018. / 第 4,950 帧仅将首领血量从 988 调到 1，正常攻击在第 4,984 帧完成击杀。第 6,762 帧进入结算，第 7,018 帧切入 R002。 |

The test override is absent from the port. Both runs preserved the
source save. These CPU replays do not verify presentation, audio quality
or uninterrupted play through the game.

默认近战选招已合并到同一个函数。原版主表 `437150` 和后续分派表 `437350`
的起始编号不同。低于主表起点的敌人进入默认攻击后，仍可能在第二张表里有
专门的处理。五选一的分支读取 `437440`。读取失败时，随机数和输出都不变。
其他几类攻击也通过主表区分固定招式、踢击、二选一和高位攻击。

模型编号与攻击目录可以不同。实测有一个登记为 MD4 的模型使用 202 的攻击行。
开始出招时核对模型、资源、动作、序列和镜像方向。敌人受击时仍可能采样上一招。
正式程序不含辅助修改。两次回放都保留了原存档，未验证画面、听感及连续通关。

<a id="sidestep"></a>
## Sidesteps and room audio / 侧移与房间音效

For an ordinary unarmed enemy, the active dependency and the original
`435D60` table select a motion and sequence together. A random side is
drawn once, even when releasing the previous clip pauses. After movement,
`435F60` sends the actor to an attack check, an immediate return, or a
timed decision. A projectile hitting during the step checks the issued
pair before the reaction replaces the current action. Active Heat can
interrupt a braced standing receiver. A suspended hit keeps its debit.

The focused checks change one selector, sequence, owner or table target
at a time. Tests cover all 102 post-step entries in the supplied table
and reject an unknown target. A live EM79 fixture resumes
the timer branch with an incapacitated player. At squared distance 36
the timers run in order. One float step above 36 clears both timers and
selects another action. Attacking a standing player on this branch
remains unverified.

Two CPU replays reproduced 4,127 and 3,428 states from recorded Windows
input. The first continued to tick 4,950 with scripted input and no
assistance. Separately, a route with 46 health interventions matched its
27,856-state baseline including 15 audio waits. An earlier build left a
room ten ticks sooner while waiting on audio. The cause is still open.
These checks do not establish a continuous unassisted playthrough.

Door and break sounds use the program in the loaded room bank. The
request keeps the issuing room during a disc wait. Replacing a bank
invalidates voices still waiting on the previous generation. Audio
checks used muted sessions and did not assess listening quality.

普通空手敌人的侧移按当前敌人类型和原版 `435D60` 表成对选取动作与动画序列。
释放上一段动作时即使暂停，随机方向也只抽一次。移动后由 `435F60` 决定
检查攻击、直接结束或进入计时判断。飞行物在侧移中命中时，受击处理先核对
实际播放的那一对动作和序列。神之手处于激活状态时可以打断符合条件的站立硬扛，
受击流程暂停后不会重复扣血。

定向测试分别改变方向、动画序列、资源归属和表项，核对了用户版本中侧移后
分派表的全部 102 项，并验证了未知目标会被拒绝。计时测试使用实际注册的 EM79 和
暂时无法行动的玩家。距离平方等于 36 时两个计时器依次倒数，增大一个浮点
步长后两个计时器清零并重选动作。这条分支对站立玩家发动攻击的情况尚未验证。

两段 Windows 实录输入在 CPU 回放中分别复现 4,127 和 3,428 帧状态。
第一段随后使用脚本输入，无辅助延长到第 4,950 帧。另一路线用了 46 次保血，
27,856 帧状态和 15 次音效等待均与基线一致。此前另一个版本在音效等待期间
提前 10 帧切房，原因仍待确认。尚未验证连续无辅助通关。

开门声和物品破碎声读取当前房间音库中的音效参数。异步读盘保留发出请求时
的房间号，更换音库后，仍在等待旧音库的声音不能改用新音库继续播放。
测试会话保持静音，尚未进行听感验收。


<a id="issued-actions"></a>
## Attack selection and room exits / 攻击选择与房间出口

The original melee call at `21F658` receives the selected motion and sequence.
The native playback step now retains the selected column, including fixed,
random and shifted layouts. Mirroring and effect flags remain independent.
A suspended call keeps its selection. This change covers playback and leaves
enemy-specific attack choices in their selectors.

Default exits in the main loop use the linked trigger's jump number and door
type. The R608 fixture changes the index on the same live trigger, checks the
original work lock through the action callback and rejects copied, disabled
or scripted triggers. It also checks malformed counts and short jump tables.
Story locks, scripted callbacks and changes of area within a room still have
their own rules. This test does not establish a complete campaign replay.

原版在 `21F658` 调用播放函数前就已经选好动作与序列。移植版保留这次选择，
包括固定列、随机列和起始位置不同的序列。镜像和特效标记独立处理，暂停后
恢复仍使用原先的序列。不同敌人的出招逻辑保留在各自的选择函数中。

主循环中的普通出口从已注册的触发器读取跳转编号和门类型。R608 测试在同一
触发器上改换目标编号，调用实际交互回调检查上锁行为，并验证复制、禁用、
脚本接管和跳转表越界时拒绝普通跳转。剧情锁、脚本门和房间内区域切换仍有
各自的规则。这项检查未覆盖整条主线。

<a id="heat-retry"></a>
## Windows Retry and shared Heat reactions / Windows 重试和神之手受击规则

**Windows, ordinary play** · A fresh build from `eff131dd` started with no
arguments and a private copy of a save. Keyboard input loaded R104. HP reached
zero at tick 3,795. One confirmation entered Retry, restored 100 HP at 4,070
and allowed the next attack to start at 4,094. The process closed normally
at 4,127. The copied save stayed unchanged. Replaying the recorded inputs on
the CPU matched all 4,127 states with normal audio timing around the reload
(ticks 3,795–4,050). These are input and state checks with muted playback.

A CPU replay then extended that input recording with 823 frames of normal
controller commands. The opening 4,127 states still matched. The opponent
went from 1,000 HP to 992 and 988. The player went from 100 HP after Retry
to 1 HP by tick 4,807. The test ended at its 4,950-frame limit with both
save copies unchanged. It used no HP or gauge changes.

**Assisted combat** · A separate CPU test filled the gauge once after Retry.
With no follow-up punches, activation and exhaustion each took 5 HP from
a standing opponent. With a scripted combo, the same opponent went from
1,000 to 995 on activation, then to 902 over 15 punch contacts and 897 on
exhaustion. The test ran to tick 4,350. The gauge adjustment stays outside
the game build. Neither run verifies a full unassisted playthrough.

The live receiver, the recorded hit and the last completed animation sample
determine which standing contacts share a reaction. The pressure check uses
the original 150 and 200 thresholds. A paused sound resumes after the damage
and pressure updates. Floor, lethal and amplified cases still use separate
paths. Some special attacks and enemies remain unsupported.

**普通 Windows 测试** · `eff131dd` 的程序不带启动参数，使用独立存档副本。
键盘读档进入 R104，第 3795 帧玩家死亡，只确认一次重试。第 4070 帧恢复到
100 点生命值，第 4094 帧再次出拳，第 4127 帧正常退出。存档副本未改动。
CPU 按记录回放输入时，在第 3795 至 4050 帧保留正常音频时序，全部 4127 帧
状态一致。测试静音，验证的是输入和游戏状态。

另一组 CPU 测试在相同输入之后追加 823 帧普通手柄指令，前 4127 帧仍与
Windows 记录一致。敌人从 1000 点生命值降到 992、988，玩家从重试后的
100 点降到第 4807 帧的 1 点。测试在第 4950 帧按计划结束，存档未改动，
没有锁血或补能量。

**辅助战斗测试** · 另一组 CPU 测试仅在重试后补满一次能量。没有追加拳击时，
发动和耗尽各扣敌人 5 点生命值。加入脚本连拳后，敌人从 1000 降到 995，
15 次拳击命中后剩 902，能量耗尽时降到 897，运行至第 4350 帧。补能量只用于
独立测试。这些记录不能证明全程无辅助通关。

站立受击共用敌人身份、碰撞记录和最近一次已完成的动画采样。压力按原版
150 和 200 两档阈值判定。音效暂停后可以续播，不会重复扣血和累计压力。
倒地、致命和伤害增幅仍分开处理，部分特殊招式和敌人尚未支持。

<a id="shared-drops"></a>
## Shared combat and item rules / 共用战斗与掉落规则

At `92fba6cf`, the active animation supplies its ordered effect records.
The hit and dodge probes read the current selectors and original switch
tables. At `eff131dd`, both counter paths use the same pressure check.
Reaching the threshold consumes the second draw even when the receiver is
facing away. The cue can pause after the HP refund. Resuming it keeps the
original hit, motion and random stream. A declined counter needs no task stack.

Two death paths call the same item selector. One runs on the final attack
frame, the other during corpse handling. A pending drop retains its original
item, actor, terminal motion and resource generation. Certain keys still need
a room script. Physical initialization of the mapped containers was checked
through positioning and the sound request. Encoded rewards have separate
pickup behavior. Item `9C0` still needs its special handler.

| Item / 物品 | Base gold / 基础金币 | Normal cue / 普通音效 | Transformed cue / 变身音效 |
| --- | ---: | --- | --- |
| 3C2 | 1,000 | 0:DC | 2:C8 |
| 3C3 | 500 | 0:DE | 2:C8 |
| 3C4 | 200 | 0:D4 | 2:C8 |
| 3D6 | 200 | 0:D4 | 2:C8 |
| 3D7 | 1,000 | 0:DE | 2:C8 |
| 3D8 | 2,000 | 0:DC | 2:C8 |

The pickup check used real item and player resources, paused at the audio
service and verified that a retry kept the same balance. Substituting a
different item of the same type failed. This verifies the requested sound
and its timing up to that boundary. Audible playback remains unverified here.

The later revision passed 123 focused native checks and a muted Windows
startup. CPU comparisons matched 120,057 ordinary state records, 3,428 states
from recorded Windows input and 27,856 assisted inputs and states through
R105. The assisted route used 46 lethal-hit rescues. The checks overlap.
An unassisted campaign clear remains unverified.

Continuing the Windows input recording in the CPU runner with neutral
controls brought HP to zero at tick 3,518. Retry became available at 3,654.
One Cross press increased the continue count once. R104 resumed at 3,728
with 100 HP. A second run matched all 3,750 preceding states. Pressing
Square at 3,751 selected the attack, while neutral input kept the player
idle. These extra inputs were scripted, with no health assist. The check
covers game logic only. No new Windows frames or playback were measured.

在 `92fba6cf` 上，特效按当前动作的事件顺序触发，受击和闪避按实际选择器与
原版分派表处理。在 `eff131dd` 上，两条反击流程共用同一个判定。累计受击次数
达到门槛时，即使背对玩家也会取第二个随机数。确定反击才需要保留任务栈。
恢复生命值后若音效中断，重试时保留原受击、动作和随机数状态。

两条死亡流程分别在致命动作末帧和遗体处理阶段调用同一套物品选择逻辑。等待创建
期间会保留原物品、敌人、末帧动作和资源代次。部分钥匙仍须通过关卡脚本检查。
容器类物品已验证到初始化、摆放和请求音效，内部奖励的实际领取仍需单独验证。
物品 `9C0` 的专用逻辑尚未接通。

上表的金币测试使用真实物品和玩家资源。音效服务暂停后，重试不会重复入账。
换成同类的另一枚金币也无法继续。这里核对到音效请求，尚未验证实际听感。

后一版本通过 123 项原生检查和 Windows 静音启动验证。普通流程的 120,057 条
状态记录、按 Windows 录制输入回放的 3,428 个状态，以及到 R105 的 27,856 步
辅助输入和状态均与基准一致。辅助路线有 46 次致命伤保命。检查范围有重叠，
完整无辅助通关仍待验证。

CPU 回放接着 Windows 录制的输入继续运行，松开按键后第 3518 帧血量归零，
第 3654 帧可重试。按一次确认后继续次数加一，第 3728 帧回到 R104，血量恢复
到 100。两次回放的前 3750 帧状态完全一致。第 3751 帧，按方块键的一次
开始出拳，另一次保持待机。追加输入由测试脚本提供，全程没有保命辅助。
这段验证覆盖游戏逻辑，尚未核对对应的 Windows 画面和实际声音。

<a id="save-combat"></a>
## Save, restart and fight / 存档、重启与战斗

At `bcd92525`, a muted Windows process loaded a prepared R101 save, wrote a
new 46,080-byte slot and returned to the map. A second process loaded the new
slot into R104. Both launched without arguments. During the next 860 gameplay
updates the player moved, entered attack five times and went from 100 HP to
2 HP. Both processes closed normally. The original slot stayed unchanged.
This check ends during the fight and makes no claim about winning it.

At `f35e7250`, six counter call sites share the original effect-table dispatch.
The live dependency can select a retreat before the second lookup. The
selector and rank then determine whether to draw and which result wins.
A deferred sequence sound can retain its issuing rule while the engine still
checks the owner, resource generation, program and sample. The initial lookup
still uses specialized rules. Map saving and room retirement now use the
original placement row even if the actor occupies a different runtime slot.

Both revisions passed 90 focused native checks each and matched the 3,428
recorded Windows input states in CPU replay. The later revision also passed
muted Windows startup, matched 120,057 ordinary CPU records and retained
27,856 assisted opening inputs and states through R105 with 46 lethal-hit
assists. These overlapping runs do not establish continuous rendering,
audible output or an unassisted clear.

在 `bcd92525` 上，第一个静音 Windows 进程读取准备好的 R101 存档，另存到
新的 46,080 字节存档槽并返回地图。第二个进程读取新槽进入 R104。两次均无
命令行参数。恢复操作后的 860 次更新中，玩家移动并进入攻击状态 5 次，生命值
从 100 降到 2。两个进程都正常关闭，原存档未变。检查止于战斗中途。

在 `f35e7250` 上，六处反击调用共用原版效果表。敌人当前类型可在第二次查表前
触发后撤分支，选择器和难度决定是否取随机数及命中条件。延迟音效可沿用发声时
选定的规则，播放前仍会检查归属、资源代次、音色和样本。首次识别仍有专用规则。
地图存档和离场清理按原始配置行确认敌人归属，运行时换槽不会改变这一归属。

两个版本各通过 90 项原生检查，逻辑回放均匹配 Windows 记录的 3,428 帧状态。
后一个版本另通过静音 Windows 启动检查，匹配 120,057 条常规逻辑记录，以及
到 R105 的 27,856 帧辅助输入与状态。辅助路线有 46 次致死保护。以上检查互有
重叠，尚未验证全程连续渲染、实际听感或无辅助通关。

<a id="combo-selection"></a>
## Enemy combos and shield attacks / 敌人连击与盾牌攻击

At `8739b020`, the native combo opener reads the original 127-entry
dispatch table with 29 distinct destinations. One test checks the entire
input domain. Focused cases check the order of random draws, the selected
clip, which hit fields remain untouched and the requested effects. This
covers selection only. Running a selected action still requires a valid
actor, equipment, motion, collision and effect implementation. Some
attachments and effects remain unsupported.

A real R203 shield carrier now uses the 107-frame kick at close range
and low Heat. At higher Heat or beyond the distance threshold it also
moves the shield. The test drives both mirrors through the action and
checks sound events against the live sequence. Four melee sound handlers
now read verified events directly, replacing 274 copied entries. A queued
attack sound can survive a change of motion, while replacing its owning
resource invalidates the queued sound.

The `b19293ee` check passed 88 focused native tests. The follow-up at
`8739b020` passed 8 targeted tests. Each passed a muted Windows startup
check and matched 120,057 ordinary CPU replay records. The assisted
opening replay also retained all 27,856 controller samples and native
states through R105. It still used 46 lethal-hit assists. These checks
overlap and do not establish a full ordinary playthrough.

在 `8739b020` 上，原生连击开场逻辑按原版分派表选择动作，表中 127 个值
指向 29 个不同入口。自动检查覆盖表中全部输入，另外核对随机数顺序、
动作配对、哪些命中字段应保持原值以及特效请求。选招通过后仍需验证具体
角色的装备、动作、碰撞和特效。部分附着物和特效尚未接通。

R203 持盾敌人在低热度近距离时会使用 107 帧的踢击，距离较远或热度
升高时会联动盾牌。测试覆盖左右镜像及动作中的真实音效事件。四处近战音效
处理改为读取当前动作的事件，移除了 274 条手抄记录。排队的攻击声音允许
角色切换动作，若所属资源已被替换则拒绝播放。

`b19293ee` 通过 88 项原生检查，`8739b020` 通过 8 项针对性检查。
两个版本均通过 Windows 静音启动验证，普通逻辑回放各有 120,057 条记录
与基准一致。到达 R105 的辅助回放各有 27,856 步输入和状态一致，仍有 46 次
致命伤害保命。测试范围有重叠，完整无辅助通关仍待验证。

<a id="transformed-opening"></a>
## Opening fight and retry / 首战过门与死亡重试

The hidden, muted Windows build at `4defe6e0` replayed a fresh profile with
recorded controller inputs and audio readiness. The R100 counter reached
22 defeats with no enemies left. The run used the Next Area prompt, chose
Continue on the map, played R003 and reached R105. All 27,856 input samples
and recorded native states matched the CPU replay. Windows presented 27,687
scene frames and captured eight. The run ended at its tick cap. A private
test change kept the player alive at 1 HP on 46 lethal hits. No room change
was forced. This covers one assisted route with scheduled audio. Visual
parity, real-time performance and a full unassisted run remain open.

At `19e6b22e`, shared attack geometry and guard sampling preserved the
same CPU replay. Two real shield attacks checked the emitted offsets and
sizes. A separate ordinary CPU run matched up to tick 5,977. HP reached
zero at 5,978. Confirming Retry restored 100 HP by 6,507 and combat resumed.
The Windows capture predates the geometry change. The 107 and 92 focused
test runs overlap. The latter also passed the standalone startup check and
matched 120,057 records from the ordinary regression routes.

隐藏、静音的 Windows 版（`4defe6e0`）从空白档案开始，回放手柄输入和音频就绪时序。
R100 记录击败 22 个敌人，存活数归零。玩家通过下一地区提示，在地图选择继续，
经过 R003 进入 R105。27,856 步输入和记录的游戏状态均与逻辑版一致，实际呈现
27,687 个场景帧，采集 8 帧，到预设步数结束。私有测试改动使玩家在 46 次致命伤害
后保留 1 点血，没有强制切换房间。这条辅助路线尚不能证明画面与原版一致、
稳定实时运行或全程无辅助通关。

在 `19e6b22e` 上，攻击范围和防御采样改为共用逻辑，同一路线的逻辑回放结果不变。
两种持盾攻击验证了实际生成的碰撞盒位置和尺寸。另一次关闭保命的逻辑测试中，
前 5,977 步与辅助路线相同，第 5,978 步血量归零。确认重试后，第 6,507 步恢复到
100 点血，随后继续战斗。图形验证使用的是修改攻击范围前的版本。两批原生测试
分别通过 107 项和 92 项，范围有重叠。后者还通过了独立程序启动测试，普通回归
路线的 120,057 条记录与基线一致。

<a id="r104-finishes"></a>
## R104 finishing hits / R104 最后一击

Two native CPU kick tests loaded a private save with the starting techniques
and left the boss at the original 1,000 HP. Repeated kicks reduced HP
76 times. The last two hits took it from 16 to 4 to 0 at update 13,910.
Releasing the button after the last hit reached results at update 15,730.
Continuing to kick hit the falling boss again, then reached results at
15,839. Both runs replenished the player's HP 91 times for a total of
1,524 HP per run. The same attacks without healing ended in player defeat.

两次原生 CPU 测试均读取带初始招式的私有存档，首领保留原始 1,000 点血量。
连续踢击使首领血量下降 76 次，最后两击从 16 降到 4，再于第 13,910 次更新归零。
最后一击后松开按键，第 15,730 次更新进入结算。继续踢击时又打中了倒下的首领，
第 15,839 次更新进入结算。每趟都给玩家补血 91 次，合计 1,524 点。
关闭补血后，同样的攻击会让玩家战败。

A third run used punches. The boss lost HP 210 times, ending with
6 → 3 → 0 at update 23,270. Results followed at update 25,054.
This run replenished player HP 124 times for a total of 2,153 HP.

第三次用拳击，首领扣血 210 次，最后从 6 降到 3，于第 23,270 次更新归零，
第 25,054 次更新进入结算。玩家共补血 124 次，合计 2,153 点。

Six earlier native CPU tests used a private save with the starting techniques.
Each test changed the boss's HP once, then let the game resolve contact,
damage, knockdown and the move to the results screen. The player received
no healing. All six runs reached R021.

| Attack / 招式 | Boss HP after the adjustment and each hit / 调整后及每次命中后的首领血量 |
| --- | --- |
| Two punches / 两拳 | 7 → 4 → 0 |
| Four punches / 四连拳 | 20 → 17 → 13 → 9 → 0 |
| Critical punch / 双倍伤害拳 | 7 → 0 |
| Critical punch / 双倍伤害拳 | 8 → 0 |
| Kicks / 踢击 | 13 → 1 → 0 |
| Punches and kicks / 拳脚组合 | 100 → 97 → 85 → 73 → 61 → 49 → 37 → 25 → 13 → 1 → 0 |

The punches against 7 and 8 HP both dealt 8 damage. The fourth punch in
the four-hit chain dealt 12. The HP display stops at
zero, while the hit record keeps the full damage. In both kick finishes,
continued attacks hit the downed boss again before the game moved to
results. A normal win against all 1,000 HP remains unverified.

六次原生 CPU 测试都从带初始招式的私有测试档开始。每次只调整一次首领血量，
随后由游戏处理命中、扣血、倒地和切场。玩家没有补血，六次都进入了 R021 结算画面。
首领剩 7 点和 8 点血时的两记重拳各造成 8 点伤害，四连拳的最后一拳造成 12 点伤害。
血量最低归零，命中记录保留完整伤害。
两次以踢击收尾时，玩家继续按攻击，再次踢中了已倒地的首领，之后仍正常进入结算。
从首领 1,000 点满血开战并按正常规则获胜仍待验证。

<a id="r104-trades"></a>
## R104 simultaneous hits / R104 同时命中

The standalone Windows build loaded slot 1 from a private copy of the equipped
save described below. Keyboard input moved forward and then tapped Square
every ten updates. Both fighters began at full health. On update 2,920 the
boss lost 3 HP while the player lost 17. The original collision pass had
already copied the punch before the player entered recoil. The port now
keeps that contact's skill with the damage record, so a new technique or
an interruption does not change the previous hit.

The player fell on update 3,738. The window presented 3,414 scene frames,
closed normally and left the save unchanged. CPU replay matched all 3,738
input and state records. The replay tracked the same boss for 1,175 updates
and recorded 17 HP drops from 1,000 to 917. Two critical punches each
dealt 8 damage. The test used no health adjustments. A win from this
starting position at normal health remains unverified.

独立 Windows 程序读取下文所述初始招式存档的副本。测试从第 1 号存档位
进入战斗，键盘控制前进后每 10 次更新按一次方块。双方满血开战。
第 2,920 次更新时，首领掉了 3 点血，玩家同时掉了 17 点。碰撞处理已经
记录出拳，随后玩家进入受击动作。移植版现在保留命中时使用的招式，
确保切换招式或被打断时，上一击仍按原来的威力结算。

玩家在第 3,738 次更新时阵亡。窗口呈现 3,414 帧场景后正常关闭，
存档未变。CPU 回放逐项匹配全部 3,738 次输入和状态记录，连续跟踪同一
首领 1,175 次更新，记录到 17 次掉血，血量从 1,000 降到 917。
其中两拳各造成 8 点双倍伤害。本次测试没有调整血量。
仍需验证从该存档以正常血量完整击败首领。

<a id="r104-equipped"></a>
## R104 with the starting techniques / R104 初始招式与技能宝箱

An earlier three-card test save had empty technique sets. It could exercise
the first punch and Retry, but repeated Square did not exercise the normal
four-hit chain. For this test a private copy of the R101 setup received
the six starting sets from a native save before launch. The port leaves
existing player saves alone.

The ordinary Windows executable opened the three-card gate, wrote a new
R104 slot and closed. A second process selected that slot at the title,
played the introduction and accepted movement and repeated Square.
Both actors started at full HP. The window presented 3,104 scene frames
and closed normally after 3,428 updates. The card stayed unchanged on load.
A CPU replay matched all 3,428 input and state records. Its boss observations
showed damage of **3, 4, 4 and 6** on updates 2,628, 2,646, 2,664 and 2,684.
After seven HP drops the boss had 976 HP and the player had 23.

A different Windows run stopped near the skill chest on update 2,805.
Replaying those inputs reproduced the stop precisely. After the fix, CPU
replay agreed through update 2,804 and continued past the chest. A scripted
Circle input opened it during the fight. A diagnostic run observed the
skill book and the change from unowned to level 1 for technique 93.
With that technique already owned in a separate test copy, the same chest
paid 1,000 gold. The chest checks cover the CPU path. A continuous Windows
victory at normal health remains open.

旧三卡测试档的六组招式都是空的，之前的连续方块输入只能检验起手拳和重试。
这次在启动前，先把原生存档中的六组初始招式复制进一份独立的 R101 测试档。
程序不会自动改写玩家的旧存档。

独立 Windows 程序打开三卡门，新建 R104 存档并退出。另一个进程从标题菜单
读回该档，播完入场剧情后接受移动和连续方块输入。双方满血开战，窗口呈现
3,104 帧场景，在第 3,428 次更新后正常关闭。读档期间存档未变。
CPU 回放逐项匹配全部 3,428 次输入和状态。根据回放中的首领血量记录，
第 2,628、2,646、2,664、2,684 次更新分别造成 **3、4、4、6** 点伤害。
首领共七次掉血，最后剩 976，玩家剩 23。

另一次 Windows 测试在第 2,805 次更新靠近技能宝箱时停止。CPU 回放精确复现后，
修正版仍逐项匹配前 2,804 次更新，并能接着运行。战斗中用脚本按圆圈开箱，
诊断记录显示技能书出现，技能 93 从未拥有变为 1 级。换用已拥有该技能的
独立测试档，同一宝箱发放 1,000 金币。开箱验证覆盖原生 CPU 路径。
独立 Windows 版满血完整击败首领仍待验证。

<a id="r104-retry"></a>
## R104 combat and retry / R104 实战与重试

The standalone Windows program loaded the second save slot from the title
menu. After the introduction, scripted keyboard input moved the player
forward and pressed Square repeatedly. Both actors started at full health.
The player fell at update 2,983, confirmed Retry at 3,410 and regained
control at 3,465 with 100 HP. The window presented 3,240 scene frames and
closed normally after 100 more player updates. Both slots were unchanged.

The [CPU replay](ordinary-input-cpu-parity.md) matched all 3,565 input and
state records. The replay's enemy observations showed six HP drops from
1,000 to 976 and a new 1,000 HP boss after Retry. The first punch left the
braced ranged attack running. The next punch interrupted it after the brace
expired. A separate CPU input sequence reached the recovery and grab windup
contacts. A full boss victory with normal damage remains unverified.

独立 Windows 程序从标题菜单读取第二个存档。入场剧情结束后，脚本通过键盘
控制角色前进并连续按方块键。双方满血开战。玩家在第 2,983 次更新时倒下，
第 3,410 次确认重试，第 3,465 次恢复操作，血量回到 100。随后又运行了
100 次玩家更新。窗口共呈现 3,240 帧场景并正常关闭，两个存档均未改变。

CPU 回放逐项匹配了全部 3,565 次输入和状态。回放记录显示首领六次掉血，
从 1,000 降到 976。重试后重新登场的首领有 1,000 血。第一拳命中时首领
仍有霸体，远程攻击继续。第二拳命中时霸体已结束，攻击被打断。另一组
CPU 输入还覆盖了收招和抓取起手时挨拳的情况。正常伤害下完整击败首领仍待验证。

### Clear save and independent Windows load / 通关存档与独立读回

An assisted CPU test started from R801, reached the R022 save list and used
directional input and confirmation to write a free slot. The two existing
slots stayed unchanged. The 46,080-byte clear record passed its checksum.
The first run stopped at the extra controller poll **after** the write.
A second run supplied that poll and native display timing, wrote a new
record and returned to the title.

The ordinary Windows executable started separately with only the first
run's new slot and its two icon files. Title Load led to R100. After the
introduction, Square started a punch and the player returned to idle.
The CPU replay matched all 1,840 inputs and states. This checks the save
and load path independently of the assisted eight-stage route below.

辅助 CPU 测试从 R801 检查点进入结局，在 R022 存档列表用方向键和确认键
写入空槽。原有两槽保持不变，新通关记录为 46,080 字节，校验通过。第一次
测试写完后停在标题重置时的额外手柄轮询。第二次提供该输入及原生显示时序，
重新写档后回到标题。

独立 Windows 程序另行启动，只带第一次新写的存档和两个图标文件。在标题
选择读档后进入 R100，入场结束按方块键出拳，角色随后回到待机。CPU 回放
匹配了全部 1,840 次输入和状态。此项读写测试与下方的八关辅助流程分开进行。

<a id="fresh-start"></a>
## Fresh start through credits / 空存档开局至片尾

The native CPU test started with a new profile, used the game's Continue
after a death in R103 and reached all eight stages. No test checkpoint was
loaded. At R406 the player could still have a factory footstep waiting to
play when the room fade began. The fix checks the queued sound against the
issuing player, the room, the selected sample and its decoded length.

本次原生 CPU 测试从空存档启动，角色在 R103 死亡后使用游戏自带的续关功能，
随后连续走过八关，中途未加载测试检查点。第四关 R406 淡出时，玩家的一条脚步声
可能仍在等待播放。修复后会核对发出脚步声的角色、所在房间、选中的采样和解码长度。

| Stage or event / 关卡或事件 | Room / 房间 | Update / 更新次数 |
| --- | --- | ---: |
| 1 | R100 | 500 |
| 2 | R200 | 60,796 |
| 3 | R300 | 80,830 |
| 4 | R400 | 97,592 |
| 5 | R500 | 113,599 |
| 6 | R600 | 135,855 |
| 7 | R700 | 148,302 |
| 8 | R802 | 159,036 |
| Credits / 片尾 | R023 | 172,371 |
| Clear-save prompt / 通关存档界面 | R022 | 177,649 |
| Title / 标题 | R020 | 177,939 |
| Opening fight / 开场战斗 | R100 | 178,223 |

A first run reached the clear-save screen but kept retrying the missing
memory card. On the next run, two controller inputs selected and confirmed
the exit without saving. The game requested one additional controller
sample when resetting the title. The test supplied a neutral sample at
that request and continued to the scheduled limit of 178,905 updates.

首次测试在通关存档界面反复重试读取不存在的记忆卡。复测用方向键选择
不保存，再按确认键退出。游戏重置标题时额外轮询了一次手柄，测试在收到
请求时提供了一次空输入，随后运行到预设的 178,905 次更新上限。

A separate test loaded R102 once. It reached the credits at 136,647,
returned to the title at 142,272 and reentered the opening fight at
142,521. It ended at its planned limit of 143,181 updates. Each run
recorded one input and one native state per update. Neither encountered
an unsupported entry. The extra controller poll was recorded separately.

另一轮测试从 R102 读取一次检查点，在第 136,647 次更新进入片尾，
第 142,272 次回到标题，第 142,521 次回到开场战斗。测试到预定的
143,181 次更新结束。两轮每次更新都记录了输入和原生状态，均未遇到
尚未实现的入口。标题重置时的额外手柄轮询另行记录。

The run used scripted movement and buttons, player protection, reduced
enemy HP, enemy holds, defeat marks, gate items, cannon input and faster
movie polling. It skipped optional final lobby arenas. It did not test
continuous Windows rendering, audible playback, normal difficulty or
save compatibility throughout the campaign. The 850-update Windows
startup check and 1,082 D3D11 sample checks are separate.

本次测试使用脚本移动和按键、玩家保护、降低敌人血量、暂停敌人行动、标记击败、
补给门卡、自动开炮和加速影片轮询，跳过了终章大厅的可选竞技场。
全程连续渲染、实际听感、正常难度和存档兼容性尚待验证。独立 Windows 程序
的 850 次启动更新和 1,082 个 D3D11 采样点属于单独检查。

<a id="save-and-grab"></a>
## Ordinary save and combat variants / 普通存读档与战斗分支

Two Windows builds independently loaded a prepared R101 save with the
three gate cards, wrote a new slot from the map, quit normally and loaded
that slot through the title menu in a new process. Each run used the
ordinary executable with no arguments and automated window input.
The original slot was unchanged. Both new 46,080-byte records passed the
checksum check and led to R104. Each reader presented 24 frames there.
This check ends before player movement and does not cover obtaining the
cards or writing a clear save.

两个 Windows 构建分别读入备好三张门卡的 R101 存档，在地图界面写入
空槽，正常退出，再由新进程从标题菜单选择新槽。测试用窗口按键操控
无启动参数的普通程序。旧槽保持不变，两份新档均为 46,080 字节，
校验通过，读回后分别在 R104 呈现了 24 帧。测试在角色移动前结束，
未覆盖收集门卡或写入通关存档。

Two assisted CPU tests triggered the same R301 deck grab. Without the
stick sequence, the hold took one HP four times before the player returned
to idle. Alternating the stick triggered an escape. The guard lost 20 HP
and started moving before the player's escape animation ended. The player
returned to idle at update 2,295 and took damage from later attacks.
Both tests used checkpoint loading, positioning and combat assistance.
They reached their limits of 2,570 and 2,500 updates.

两次辅助 CPU 测试触发了同一次 R301 甲板抓取。未摇杆挣脱时，玩家在
抓取中四次各掉 1 点血，随后恢复待机。交替推动摇杆后，敌人掉了 20 点血，
先于玩家结束动作并开始移动。玩家在第 2,295 次更新恢复待机，后来又
受到攻击。两次均使用检查点、定位和战斗辅助，分别运行至 2,570 和
2,500 次更新上限。

A 12-update difference in the audio wait during Continue changed the
R103 battle. After a wake-up kick, one enemy hit another in flight and
again during the wall reaction. The second enemy's HP went from 71 to 61
to 60. The delayed route still occupied R103 at update 13,300. It missed
the earlier route's scheduled R102 return. This remains a timing-sensitive
scripted test.

续关时音频多等待了 12 次更新，改变了 R103 战斗。玩家起身踢飞一名
敌人，该敌人在飞行和撞墙反应中两次撞到同伴，同伴血量从 71 降到 61，
再降到 60。较晚的路线在第 13,300 次更新仍处于 R103，错过了原路线
预计返回 R102 的时间。脚本测试仍受音频时机影响。

A separate check slowed the trace reader for 123 updates around Continue.
It replayed 53 previously recorded sound decisions, requiring the real
audio device to be ready before each release. All 13,300 native states
matched the earlier route, including the returns to R102 and R101.

独立复测在续关前后放慢了 123 次更新的日志读取速度，重放先前记录的
53 次音频等待判断，每次放行都要求实际音频设备已经就绪。13,300 次
游戏状态比对全部吻合，按原路线回到了 R102 和 R101。

<a id="campaign"></a>
## Earlier runs from Stage 1 / 早期第一关起跑记录

One native CPU run loaded a single R102 checkpoint. It followed the original
R103 death and Continue sequence, returned to collect the cards in R101
and crossed all eight stages. The R301 cannon sequence registered all 15 hits.
At R405, facing the interaction from one unit back brought the point ahead
of the player into the trigger. The game activated the event and entered R409.

一次原生 CPU 测试仅在开始时加载了第一关的 R102 检查点。角色在 R103
死亡并使用原版续关流程，随后回到 R101 收集门卡，连续走过八个关卡。
R301 炮战命中 15 次。R405 的机关检测角色身前的位置。测试让角色后退
一个单位，面朝机关按圆圈，触发剧情并进入 R409。

| Stage / 关卡 | Room / 房间 | First observed update / 首次到达 |
| --- | --- | ---: |
| 1 | R102 | 744 |
| 2 | R200 | 25,072 |
| 3 | R300 | 45,106 |
| 4 | R400 | 61,868 |
| 5 | R500 | 77,875 |
| 6 | R600 | 100,131 |
| 7 | R700 | 112,578 |
| 8 | R802 | 123,312 |

The test reached the credits at 136,645. On returning to R020 at 142,144,
the script lacked the extra controller sample requested by the title reset.

测试第 136,645 次更新进入片尾。第 142,144 次更新返回 R020 时，测试脚本
缺少标题重置请求的额外手柄输入，测试在此停止。

A second run reached the credits at 136,647 and requested the extra poll at
142,272. The two timings differ by 128 updates. Neither test validated
the return to the opening fight from this checkpoint.

复测在第 136,647 次更新进入片尾，在第 142,272 次更新请求额外输入。
两次请求相差 128 次更新。这两次测试均未验证从该检查点回到开场战斗。

A separate run started with an absent save profile. It reached R102 at
36,468, passed the R300 interrupted strike and the R301 leader's attack
effect, and entered R400 at 97,592. At update 105,521 the test stopped in
R405 after missing the interaction. The revised approach also worked from a fresh profile. This later
run entered R409 at 100,716 and R406 at 100,959, then stopped on an attached
sound update at 104,033.

另一条测试从空存档开始，第 36,468 次更新进入 R102，经过 R300 攻击被打断
和 R301 首领攻击特效的处理，第 97,592 次更新进入 R400。测试未按时触发
R405 机关，在第 105,521 次更新停止。调整站位后，另一次空存档测试
在第 100,716 次更新进入 R409，第 100,959 次进入 R406，在第 104,033 次
更新遇到附着音效的处理问题。以上测试独立计数。

Both runs used scripted movement, controller input and combat assists.
The longer route also used enemy holds, reduced enemy HP, player protection,
defeat marks, supplied gate items and faster movie polling. Optional final
lobby arenas were skipped. These tests cover native simulation. The standalone
Windows check covered 850 startup updates. Continuous drawing, audio timing
and unassisted combat across the full route remain open.

两次测试均使用脚本移动、按键和战斗辅助。长路线还用了暂停敌人行动、降低
敌人血量、保护玩家、标记击败、补给门卡及加速影片轮询，跳过了终章大厅的
可选竞技场。全程数据来自原生逻辑测试，独立 Windows 程序另做了 850 次更新的
启动检查。全程连续绘制、音效时序和无辅助战斗仍待验证。

A separate deck fight tested a nonlethal punch. A mixed guard went from
600 to 597 HP, flew back, hit the floor and got up. The next turn and a
second hit during recovery remain separate cases. The route to the credits
used reduced HP and a different attack timing.

另一次甲板战测试中，一名敌人挨拳后血量从 600 降至 597，随后被击飞、落地、
起身。起身后的转向和恢复时再次受击需分别验证。通往片尾的那次测试降低了
敌人的血量，出拳时机也不同。

<a id="casino"></a>
## Casino / 赌场

### Walking to a table after Stage 1 / 第一关结算后步行到牌桌

The run that stopped attacking at zero HP continued through results and
the cutscene. Controller inputs took the player up the casino steps and
across the lobby to Video Poker. A 100 gold bet reduced the balance
from 50,300 to 50,200. The player lost the hand and left the table.
The 22,125 updates include the full boss fight. Only the player received
healing. Movement and dealing used the game's own rules. The check covers
CPU game state. Graphics for this entire route remain unverified.

首领血量归零后松开按键的那趟测试继续通过了结算与过场。脚本用手柄输入走上赌场
台阶，穿过大厅，坐到视频扑克桌前。押注 100 金币，余额从 50,300 降到 50,200，
输掉一局后离桌返回大厅。含首领战共 22,125 次更新。测试只给玩家补血，行走和
发牌都由游戏处理。这条完整路线已核对 CPU 游戏状态，画面仍待验证。

An earlier native CPU run loaded a private R104 save, set the boss's HP to 7 once
and finished the fight with two punches. After the results and cutscene,
controller inputs selected the casino, walked up the steps, opened the
door, crossed the lobby and opened Video Poker. The run used no position
adjustments or card overrides. A losing hand cost 100 gold. The balance
fell from 50,100 to 50,000 and the player returned to the lobby.
The run ended after 10,820 updates. This route has no graphics comparison.

原生 CPU 测试读取 R104 私有测试档，一次性将首领血量调到 7，用两拳结束战斗。
结算和过场结束后，脚本通过手柄输入选择赌场，走上台阶，开门进入大厅，
步行到牌桌并开始视频扑克。测试未调整角色位置或发牌。押 100 金币后输掉一局，
余额从 50,100 降到 50,000，离桌后回到大厅。共运行 10,820 次更新。
这条路线还没做图形对照。

A slightly different walk brought the player close to a dealer. The game
now offers the conversation there. Pressing Circle opened two pages of
English dialogue. Two confirmations advanced the text and closed it.
Movement then worked again. A separate test loaded all 23 English messages
used by the ten lobby characters from the player's disc, checked glyph output
on each page and confirmed that each conversation closed.

稍微改变行走方向就会触发大厅人物的对话提示。按圆圈后，游戏显示两页英文对话。
两次确认分别完成翻页和关闭，之后角色可以继续行走。另一次专项测试从玩家的
光盘数据读取大厅 10 个角色使用的 23 条英文消息，逐页检查文字绘制和对话关闭。

### Slots and Chihuahua Race / 老虎机与吉娃娃赛跑

The Windows slot run spent 200 gold and paid 700. It returned control beside
the machine with 356,650 gold. The normal and VIP halls use different prices
per credit, 100 and 300. CPU tests checked losses, a ticket award, payouts of
700, 5,000 and 10,000 in the normal hall and 2,100 in the VIP hall. Both
machines accepted a new wager after the player got up and sat down again.

A 500-gold bet on dog 3 lost to dog 5 on Windows. A second Windows run backed
dog 4 at 6.8 odds and received
3,400 in 340 increments of 10. The wallet went from 356,150 to 355,650 at
the counter and finished at 359,050. Button timing and the chosen lane varied
across runs. The game selected the winners.

Windows 版普通老虎机押了 200，派奖 700，离开机器后余额为 356650。
普通厅和 VIP 厅每注分别为 100 和 300。CPU 测试覆盖输局、奖券发放、
普通厅的 700、5000、10000 三档奖金，以及 VIP 厅的 2100 奖金。
两台机器都能离开后再坐下，重新下注和退款。

Windows 赛狗测试押了 3 号狗 500 金币，实际夺冠的是 5 号。另一次
Windows 测试押中 4 号狗，按 6.8 倍赔率分 340 次、每次 10 金币派奖。
余额从 356150 扣到 355650，最终为 359050。测试调整按键时机和
押注对象，赛果由游戏计算。

After collecting the 3,400 on Windows, the player could interact with the
counter again. In a separate two-race CPU test, the player collected the last
2,780 early, bet 500 on dog 2 and lost to dog 5. The second race started
with 359,050 and ended with 358,550. The prompt returned after both races.

Windows 版领完 3,400 金币后，柜台再次出现互动提示。另一次 CPU 连赛
测试提前领走最后 2,780 金币，随后押 2 号狗 500，结果 5 号夺冠。
第二场从 359,050 开始，结算后剩下 358,550。两场结束后都能再次操作柜台。

| Windows test / Windows 测试 | Matching updates / 状态一致次数 | Matching sound decisions / 音频判断一致次数 |
| --- | ---: | ---: |
| Slot payout and exit / 老虎机派奖与离席 | 7,248 | 67/67 |
| Wager cancellation / 赛狗退注 | 6,408 | 27/27 |
| Race loss / 赛狗输局 | 7,818 | 27/27 |
| Race win and exit / 赛狗赢局与返回 | 7,868 | 27/27 |

These separate tests started from an R704 checkpoint and used a boss
finish assist, scripted controls and player placement. They drew selected
frames. Audio readiness and active sound counts differed between runs, so
the full comparisons did not pass. The standalone startup check ran for
850 updates. It did not exercise casino play.

以上分段测试使用 R704 检查点、首领战收尾辅助、脚本输入和角色定位，
只绘制选定帧。底层音频就绪时机和活动音效数量仍有差异，完整比对未通过。
独立程序另做了 850 次更新的启动检查，该检查未进入赌场。

### Continuous race rendering / 赛狗连续渲染

A second Windows replay used the same earlier casino test build and
turned off draw skipping. From update 5,557 through 8,570, the renderer
presented 3,014 consecutive game frames. The run covered the race, the
3,400-gold award and the return to the counter. Six screenshots sampled
that interval. The native game state matched the CPU reference across
7,868 updates. No renderer or window error was recorded.

另一次 Windows 测试沿用先前的赌场测试版本，关闭了跳帧。从第 5,557 到
第 8,570 次更新，连续呈现 3,014 帧游戏画面，覆盖比赛、领取 3,400 金币
和返回柜台。其间保存了 6 张截图。共比对 7,868 次更新，游戏状态与 CPU
参考一致，没有报告渲染或窗口错误。

The full comparison still failed. During two earlier room changes the
Windows run reported zero active sound effects for 12 updates each,
while the CPU run reported seven and five. All 27 decisions to wait or
continue matched. The test ran muted, so it cannot establish audible
timing or playback quality.

完整比对仍未通过。此前两次换场，Windows 版各有 12 次更新的活动音效
数量为零，CPU 参考分别为 7 和 5。27 次等待或放行的判断全部一致。
测试静音运行，尚未验证实际播放时机和听感。

### Video Poker double-up payouts / 视频扑克翻倍结算

A focused test deliberately interrupted the result panel after a payout.
With a starting balance of 1,000 and an award of 200, retrying used to
raise the balance to 1,400 and enqueue a second HUD notification. Both
the win and draw paths now resume the panel with 1,200 and one notification.
The test also covers a partial payout, a full notification queue, a failed
gold update and collection in increments of ten. It calls the same payout
function as the game. The interruption was injected for this test.

定向测试在发奖后模拟结算面板加载失败。初始余额 1,000，奖金 200，修复前
重试会让余额升到 1,400，并重复显示金币提示。现在赢局和平局恢复后都保留
1,200，只增加一次提示。测试直接调用游戏的结算函数，还覆盖领了一部分后
快速收款、提示队列已满、写入失败及每次领取 10 金币的情况。

### Table games / 牌局

Assisted development runs opened the casino from the Stage 7 results menu.
They used an assisted boss finish, scripted inputs and position changes
near the lobby door and the table. The original prompts opened R007 from
R001. Both Windows runs placed a 100 gold bet, played a losing hand and
returned to R001. A separate CPU run hit a natural in Blackjack for a net
gain of 300. Another held two pair in Video Poker and collected a net 100.
A separate double-up tie also returned the original prize. These tests
used timed button presses with the original deck and balances.

| Windows run / Windows 测试 | Matching game states / 一致的游戏状态数 | Last tick / 末次更新 | Return / 返回 |
| --- | ---: | ---: | --- |
| Blackjack / 二十一点 | 7,418 | 8,120 | R001 |
| Video Poker / 视频扑克 | 7,398 | 8,100 | R001 |

Each run simulated every update from tick 703, drew selected frames and
captured six world and composite pairs. The separate world images show
card faces before the interface is drawn. Both runs agreed on all 80
sound exit decisions. Raw audio readiness differed on 36 polls in each
run and sound node counts also differed. The full comparison failed.
The standalone executable passed an 850-update startup check. These
checks used a prepared checkpoint. Continuous play from a new save remains unverified.

开发版从第七关结算菜单进入赌场。测试辅助结束首领战，用脚本输入按键，
在大厅门口和牌桌旁调整过站位，再由原版交互进入 R007。Windows 两次测试
都押了 100 金币，输掉本局后返回 R001。另有两次 CPU 测试通过调整按键时机
验证赢局，二十一点起手 21 点净赢 300，视频扑克保留两对后净赢 100。
另一次翻倍挑战打平，玩家领取了原奖金。测试沿用游戏的发牌和余额计算。

两次 Windows 测试从第 703 次更新开始逐次模拟、选帧绘制，各保留六组
场景和界面合成画面。单独的场景画面确认了牌面在绘制界面前已经可见。
两次测试的 80 次声音退出判断都一致，但各有 36 次底层音频就绪状态不同，
音效节点数也有差异，完整对照未通过。独立版通过了 850 次更新的启动检查。
以上牌局使用预备存档，从新存档连续游玩仍待验证。

<a id="late-route"></a>
## Stage 4 to the ending and real finishing hits / 第四关至结局与最后一击

A native CPU run started at R400 and returned to R100 after 82,019 updates.
No further checkpoints were loaded. It used scripted positions and buttons,
reduced HP, enemy holds and defeat marks, supplied gate items and accelerated
movie polling. This route skips the optional final lobby arenas.

原生 CPU 测试从 R400 走到片尾，再回到 R100，连续更新 82,019 次，中途没有
重读检查点。测试使用了指定站位和按键、降低血量、暂停敌人行动、标记击败、
补给门卡及加速影片轮询，跳过了终章大厅的可选竞技场。

In separate runs the harness reduced enemy HP to one. The original attack
and damage logic delivered each finishing hit and the game advanced to
the next room. In R704 the original effect cleanup ran before results.

另三次测试把敌人血量降到 1，最后一击、伤害结算和后续切换由原逻辑执行。
R704 在进入结算前完成了首领特效清理。

| Room / 房间 | Initial HP / 初始血量 | Attack / 按键 | HP zero / 归零帧 | Next room / 后续房间 |
| --- | ---: | --- | ---: | --- |
| R602 | 3,765 | Square / 方块 | 2,595 | R700 |
| R703 | 4,000 | Square / 方块 | 1,661 | R701 |
| R704 | 4,414 | Triangle / 三角 | 3,420 | R021 → R802 |

The Windows test from R806 through R801 to R023 matched the CPU replay's
recorded gameplay fields at every update from 703 through 10,220. It skipped
8,460 draws and no simulation updates. Six pairs of captures were checked.
The test scheduled 34 sound exits. Matching the CPU replay cadence reduced
the remaining differences to sound node counts on ticks 3,507–3,509.
Strict audio timing and continuous rendering across this route remain open.

Windows 测试从 R806 经 R801 进入 R023。第 703 至 10,220 帧记录的游戏状态
均与对应 CPU 回放一致。测试跳过 8,460 次绘制，保留了全部模拟更新，检查了
六组画面。测试按记录调度了 34 次声音结束事件。对齐回放节奏后，第 3,507
至 3,509 帧仍有声音节点数差异。全程逐帧渲染和声音严格同步仍待验证。

The code at `027f013e` passed 77 focused native checks and three voice
transport tests. A separate Windows application smoke test reached the title
from the user's ISO without synthetic input. The route measurements above
come from development builds with test controls.

`027f013e` 通过了 77 项原生专项检查和 3 项声音传输测试。独立 Windows
程序从用户镜像启动到标题画面，没有注入按键。上面的路线数据来自带测试
控制功能的开发构建。

<a id="stage8-finish"></a>
## Stage 8 ending and clear save / 第八关结局与通关存档

One assisted native CPU run started at R501 and reached the credits, clear
save screen, title and R100 in 60,853 updates. It used a single initial
checkpoint, with no checkpoint loads at the intervening room boundaries.
The route used scripted positions and buttons, enemy holds, defeat marks,
gate items, reduced HP and accelerated movie polling. It bypassed the
optional arenas in the final lobby.

从 R501 检查点开始，原生 CPU 流程连续执行 60,853 次更新，经过片尾、通关存档、
标题画面并回到 R100。中间没有再读检查点。测试使用了指定站位和按键、暂停
敌人行动、标记击败、提供门卡、降低血量和加速影片轮询，跳过了终章大厅的
可选竞技场。

In a separate Stage 8 run, R806 started with 5,464 HP. The harness reduced
it to 2,735 before the game's own 3-point hit and EV8A, then to 1 before
the finishing hit. R801 started with 12,000 HP and took the last hit at
3. Both finishing hits used Square and the original damage handler.
The R802 waves used scripted defeats.

另一次第八关测试中，R806 初始血量为 5,464。测试先调到 2,735，原逻辑扣除
3 点后触发 EV8A，随后调到 1 点完成最后一击。R801 初始血量为 12,000，
调到 3 点后被击败。两场最终战的最后一击均由方块键和原伤害逻辑完成。
R802 的两波敌人使用了测试标记。

A separate Windows process loaded only the new slot 19 record and its
two icons from an assisted R806 clear. The 46,080-byte mode 1 record
points from R022 to R100. All five load phases completed, then the trace
showed 575 active R100 frames. The files were unchanged.
[Offline checks](EVIDENCE_TOOLS.md#clear-card-reload) cover unsigned local
evidence. This run used the QA load command.

单独从 R806 开始的辅助通关生成了 19 号槽位。新启动的 Windows 进程通过测试
读档命令，只读取该槽位的 46,080 字节记录和两个图标。记录为模式 1，来源
R022，目标 R100。全部五个读取阶段完成后记录到 575 帧 R100 活动状态，文件
保持不变。[离线检查](EVIDENCE_TOOLS.md#clear-card-reload)使用本地未签名记录。

Windows drew every tick of a short R806 replay through tick 1,410. The
previous build stopped at tick 988 on a 2FEC38 sprite whose Z exceeded
24 bits. The revised renderer preserves the original XYZ2 depth. All 708
gameplay samples matched the CPU trace, six scene/composite pairs were
nonblack, and the four pairs from before the stop matched the earlier PNGs.
All 13 scheduled sound exits matched. The independent readiness and voice
counts differed in 12 waits at ticks 671–682, before the checkpoint loaded.

Windows 对 R806 短回放全程绘制到第 1,410 次更新。旧版本在第 988 次更新
遇到超出 24 位的精灵深度后停止。修复后保留原 XYZ2 深度，708 条玩法状态与
CPU 记录一致。六组场景图和合成图均有画面，其中旧版停止前的四组图片逐字节
相同。13 次预定声音退出全部匹配，但读入检查点之前的第 671–682 次更新中，
12 条记录的原始就绪标志与声音节点数不同。

The late-game routes used development builds. These checks do not establish
a continuous Windows playthrough, ordinary combat coverage or audio parity.

后期路线使用开发版本。Windows 全程连续绘制、常规战斗覆盖与声音一致性仍待验证。

<a id="stage8-entry"></a>
## Stage 7 arenas and Stage 8 entry / 第七关竞技场与第八关入口

Three Windows replays started from separate checkpoints. In R703 the test
held actors and marked the boss defeated after EV7A. In R701 it supplied
three cards on the first inspection and positioned the player at the gate.
The game took the cards, opened the gate and enabled the exit. In R704
the test held enemies and marked the boss defeated after EV29. The game
ran EV30, entered results at update 4,255 and reached R802 at 5,087 after
menu input. A separate R802 checkpoint replay matched the first 450
updates with enemies free to act.

三段 Windows 回放分别从检查点启动。R703 测试暂停角色行动，在 EV7A 后将首领
标记为已击败。R701 测试在首次检查大门时补给三张卡，并把玩家移到门前。
游戏收取卡片、打开大门并启用出口。R704 测试暂停敌人行动，在 EV29 后将首领
标记为已击败。游戏播放 EV30，在第 4,255 次更新时进入结算，随后接收菜单输入，
在第 5,087 次更新时进入 R802。单独从 R802 检查点启动后，敌人可自由行动，
前 450 次更新与转场路线一致。

| Route / 路线 | Matching gameplay samples / 状态匹配 | Frames presented / 显示帧 | Paced sound waits / 同节奏声音等待 | Fast differences, nodes / readiness / 快速回放差异（节点数、就绪状态） |
| --- | ---: | ---: | ---: | ---: |
| R703 → R701 | 1,876 / 1,876 | 687 | 26 / 26 | 24 / 24 |
| R701 → R704 | 2,510 / 2,510 | 691 | 26 / 26 | 24 / 14 |
| R704 → R021 → R802 | 5,528 / 5,528 | 1,107 | 27 / 27 | 24 / 24 |

The renderer reported no error in the 18 sampled world/composite pairs.
One early R703 composite was black with a visible world pass. All three
strict fast comparisons failed on sound timing. At window cadence with
the recorded exit schedule, all 11 fields matched for all 79 waits.
Continuous drawing, audio waveforms and unassisted clears remain open.

共采集 18 组场景图和合成图，渲染器未报错。R703 开头一张合成图为黑屏，
对应场景图有画面。三次快速回放均因声音时序差异未通过严格检查。使用已记录的
退出时序并按窗口节奏回放后，79 条等待记录的 11 个字段全部匹配。连续绘制、
音频波形和无辅助通关仍待验证。

<a id="stage7-entry"></a>
## From Stage 6 to Stage 7 / 从第六关进入第七关

Three separate Windows replays used checkpoints and selected frames.
R600 ran both reinforcement groups. Test positioning put the player above
the enemies and the game retired them after they fell out of bounds.
The second replay crossed from R608 into the R603 encounter with enemy
movement held. In R602 the test held enemies and marked the live boss
defeated after EV25. The game then ran EV26, results, EV27, map selection
and EV28. R700 became active at update 7,951.

三段 Windows 回放分别从检查点启动，只绘制选定的帧。R600 生成了两批援军。
测试调整了玩家位置，敌人落到场景外后由游戏处理退场。第二段暂停敌人行动，
从 R608 进入 R603 的遭遇战。第三段在 R602 暂停敌人行动，等 EV25 结束后将
场上首领标记为已击败。随后游戏运行 EV26、结算、EV27、地图选择和 EV28，
在第 7,951 次更新时进入 R700。

| Route / 路线 | Matching gameplay samples / 状态匹配 | Frames presented / 显示帧 | Sound waits / 声音等待 | Differences vs fast CPU / 快速回放差异 |
| --- | ---: | ---: | ---: | ---: |
| R600 → R606 | 1,392 / 1,392 | 709 | 26 | 24 |
| R608 → R603 | 1,807 / 1,807 | 632 | 26 | 24 |
| R602 → R021 → R002 → R021 → R004 → R700 | 8,477 / 8,477 | 2,708 | 31 | 25 |

Each run sampled six world/composite pairs. One transition composite on
the R608 route was black while the world capture contained an image.
No renderer error was reported. Strict fast comparisons failed on sound
node counts and raw readiness. At window cadence with the recorded exit
schedule, all 83 waits matched across all 11 fields. This covers timing
only. Continuous drawing, audio samples and ordinary combat remain open.

各段采集六组场景图与合成图。R608 转场有一张合成图全黑，对应场景图有画面。
渲染器未报错。快速回放的声音节点数和原始就绪状态有差异，严格检查未通过。
按窗口节奏使用已记录的退出时序后，83 条等待记录的 11 个字段均匹配。
这只验证了时序。连续绘制、音频采样和正常战斗仍待验证。

A separate CPU test simulated both tower breaks and the R700 boss defeat,
then retired the 12 R702 opponents through test controls. The original
exit reached R703, where the test stopped during effect initialization.

另一次分段 CPU 测试代为触发 R700 的两座塔被破坏和首领被击败，随后在 R702
通过测试控制让 12 个敌人退场。游戏经原版出口进入 R703，停在特效初始化。

<a id="stage6-entry"></a>
## From the ship to Stage 6 / 从船上进入第六关

Two separate Windows runs used the native renderer with selected frames
drawn. The R506 test held two enemies and marked them dead after the game
sampled their positions. The test used assisted positioning and controller
inputs for the key route into R505. In R504 a test moved the player to
the encounter trigger. Two updates after the boss spawned, the test marked
him dead and released him. The game then ran EV22, results, EV23, the map
selection and EV24. R600 became active at update 8,879. A separate CPU
replay from the R600 checkpoint matched 3,100 updates of the longer route.

两段 Windows 测试分别运行，原生渲染器只绘制选定的帧。R506 测试暂停了两名
敌人的行动，等游戏采集位置后标记两人死亡，再用辅助定位和手柄输入沿钥匙路线
进入 R505。R504 测试把玩家移到触发区域，首领生成两次更新后将其标记为死亡并
移除。随后游戏运行 EV22、结算、EV23、地图选择和 EV24。第 8,879 次更新时
R600 进入活动状态。单独从 R600 检查点启动的 CPU 回放与长路线连续匹配 3,100 次更新。

| Route / 路线 | Matching gameplay samples / 状态匹配 | Frames presented / 显示帧 | Sound waits / 声音等待 | Differences vs fast CPU / 快速回放差异 |
| --- | ---: | ---: | ---: | ---: |
| R506 → R505 | 3,876 / 3,876 | 692 | 26 | 24 |
| R504 → R021 → R002 → R021 → R004 → R600 | 10,798 / 10,798 | 1,943 | 42 | 36 |

Each run produced six nonblack world/composite pairs with no reported
renderer errors. The fast CPU comparisons failed strict sound checks on
node counts and raw readiness. At window cadence with the same exit
schedule, the CPU matched all recorded wait fields in both runs. This
checks timing only. Audio samples, continuous rendering and unassisted
combat remain unverified.

每段回放各检查六组场景图和合成图，均有画面，渲染器未报错。快速 CPU 回放的
声音节点数和原始就绪状态有差异，严格声音检查未通过。让 CPU 按窗口节奏使用
同一退出时间表后，两段回放的声音等待字段全部一致。这只验证了时序。音频采样、
连续绘制和无辅助战斗仍待验证。

<a id="stage5-ship"></a>
## Stage 5 rescue and cannon battle / 第五关救援与炮战

The first Windows replay ran from the R401 boss through the Stage 4 results,
EV19, the map and EV20. R500 became active at update 9,884. Two shorter
replays used enemy holds and scripted removals for the rescue or a forced
hostage-loss flag for the failure scene. A separate CPU check opened the
reward chest and verified roulette skill 17 in the save buffer and the end
of its pickup message.

第一段 Windows 回放从 R401 首领战经过第四关结算、EV19、地图和 EV20，
第 9,884 次更新时进入 R500。两条短回放分别用暂停敌人行动和脚本清敌触发救援，
或设置人质死亡标记触发失败过场。独立 CPU 检查还验证了开箱、存档缓冲区写入
第 17 号轮盘技，以及领取提示关闭。

The boarding replay used the original doors in R500 and R507 and the
R508 area trigger. R501 became active at update 5,901. From that checkpoint
the test moved the player to the lever, pressed the action button and
supplied predicted stick and fire inputs. The native cannon simulation
recorded 15 hits from 16 shots. The results screen showed 1,500 gold plus
a 1,000 bonus. After EV5A the test released all four enemies. EV5B played
and R503 became active at update 6,958. Ordinary deck combat remains open.

登船回放经过 R500 和 R507 的原门以及 R508 的区域触发器，第 5,901 次更新时
进入 R501。从该检查点开始，测试工具将玩家移到拉杆前，按下动作键，然后根据
预测位置输入摇杆和开火操作。原炮战逻辑判定 16 发命中 15 发。结算画面显示
1,500 金币加 1,000 奖励。EV5A 之后，测试工具移除了四名敌人。EV5B 播完后，
第 6,958 次更新时进入 R503。常规甲板战斗仍待打通。

| Replay / 回放 | Matching gameplay samples / 一致的游戏状态 | Scenes presented / 呈现场景 | Sound waits / 声音等待 | Queue mismatches / 队列差异 |
|---|---:|---:|---:|---:|
| R401 → map → R500 / 地图转场 | 12,495 | 2,406 | 42 | 36 |
| EV5F / 救援失败 | 3,878 | 625 | 13 | 12 |
| EV5E / 救援成功 | 3,878 | 625 | 13 | 12 |
| R500 → R507 → R508 → R501 / 登船 | 6,468 | 930 | 52 | 48 |
| R501 → R503 / 炮战和离船 | 7,776 | 1,425 | 26 | 24 |

Each hidden, muted Windows run compared the recorded gameplay fields with
its paired CPU run across the indicated range and checked six world and
composited frame pairs. The tests skipped drawing between selected frames.
The first run also reduced the boss to 1 HP. All sound exits followed the
recorded schedule, but node counts and raw readiness differed at the listed
waits. Strict audio verification failed. These runs overlap and do not
establish continuous play or normal progression without assists.

每段回放都在隐藏、静音的 Windows 程序上运行，按记录字段逐次对比 CPU 回放，
并检查六组场景图和合成图。测试跳过部分绘制，首段还将首领血量降到 1。
所有声音退出等待均遵循记录时序，但表中所列次数的节点数和底层就绪状态有差异，
严格音频验证未通过。多段回放有重叠，连续渲染和无辅助通关仍待验证。

For event analysis, repeat `--event` in `tools/inspect-effect-source.py` and
add `--event-summary` to check actor occurrences, camera counts and sequence
fingerprints in one ISO pass. EST row selection remains optional in this mode.
检查多段过场时可重复传入 `--event`，并加上 `--event-summary`。一次读取光盘目录
即可核查同名角色的序号、镜头数及序列指纹，也可以同时指定 EST 行。

<a id="stage4-factory"></a>
## Factory entrance to Stage 4 results / 从工厂入口到第四关结算

The Windows replay started at the R400 checkpoint. It opened the factory
route through R402, R408, R403, R404, R405 and R409. In R406 the test
lowered enemy HP from 4,287 to 1,700 to trigger the escape sequence.
It crossed R407 and reached the R401 boss introduction. The test reduced
the boss from 2,243 HP to 1. A punch took the last point at update 8,603.
EV37 played and the results screen became active at update 9,599.

Windows 回放从 R400 检查点出发，经过 R402、R408、R403、R404、R405 和 R409。
测试在 R406 把敌人血量从 4,287 调到 1,700，触发逃脱过场，随后穿过 R407，
进入 R401 首领登场过场。测试把首领从 2,243 血调到 1 血，第 8,603 次更新时
玩家出拳打掉最后一点血。播放 EV37 后，第 9,599 次更新进入结算界面。

| Check / 检查 | Result / 结果 |
|---|---|
| Gameplay / 游戏状态 | All 9,306 samples from updates 695–10,000 matched the CPU replay. / 第 695 至 10,000 次更新的 9,306 个采样全部与 CPU 回放一致。 |
| Graphics / 画面 | Windows presented 3,478 scenes. Of six captured world and composite pairs, one had a black composite during a fade. The underlying world was visible. / Windows 显示了 3,478 帧场景。六组截图中有一张合成图在淡出时全黑，底层场景可见。 |
| Results / 结算 | State and transition verified. A separate capture attempt found no matching pre-UI world frame at the results screen. / 已核对结算状态和转场。单独尝试截取结算画面时，未取得对应的界面合成前场景图。 |
| Audio / 声音 | All 131 exit waits followed the recorded schedule. Sound node counts differed at 120 waits and raw readiness differed at 108. Strict verification failed. / 131 次退出等待均按记录执行，120 次音效节点数不同，108 次底层就绪状态不同。严格验证未通过。 |

This hidden, muted Windows run used scripted inputs, positioning, player
protection and enemy holds. Simulation continued through eight draw skips.
Continuous rendering, normal combat from full HP and audible playback
still need testing.

本次 Windows 测试使用隐藏静音窗口、脚本输入、定位、玩家保护和敌人暂停。
八段区间跳过绘制，其间游戏逻辑持续运行。连续渲染、满血正常战斗和实际听感仍需验证。

<a id="stage4-entry"></a>
## From the ship to Stage 4 / 从甲板到第四关

An assisted CPU run started in R304, boarded the ship, scored all 15
cannon hits and defeated both ambushers. It returned to R304 at point 2,
spent the key at the door and crossed R305. After the R302 boss fight
it ran the results, EV15, the map menu and EV16. R400 became active at
update 15,633. The run continued to update 18,174.

CPU 辅助回放从 R304 登船，命中全部 15 炮，击败两名伏兵，回到 R304 的 2 号入口。
在门前使用钥匙后穿过 R305，打完 R302 首领战，经过结算、EV15、地图菜单和 EV16。
第 15,633 次更新进入第四关 R400，继续运行到第 18,174 次更新。

| Check / 检查 | Result / 结果 |
|---|---|
| Boss / 首领 | Test lowered HP from 2,144 to 1. The player's punch took it to zero at update 8,766. / 测试把首领从 2,144 血降到 1 血，玩家在第 8,766 次更新出拳打倒首领。 |
| Return checkpoint / 下船后检查点 | Compared 6,503–16,674 against 729–10,900. All 10,172 updates and 5,771 observed enemy records on each side matched after fixed counter offsets. / 对齐固定计数差值后，两条路线重叠的 10,172 次更新及各自记录的 5,771 条敌人数据全部一致。 |
| Windows / 原生窗口 | The shorter replay presented 2,968 scenes. All 10,172 gameplay samples matched the CPU run exactly. / 短路线显示了 2,968 帧画面，10,172 次游戏状态采样与 CPU 逐项一致。 |
| Captures / 画面 | All six world and composite pairs showed content. They cover the hit, EV14, EV15, the map, EV16 and R400. / 六组场景图和合成图均有内容，覆盖最后一击、EV14、EV15、地图、EV16 和 R400。 |
| Audio / 声音 | All 80 exit waits were accepted. Active sound counts differed at 72 waits and raw readiness differed at 71. Strict verification failed. / 80 次退出等待均被接受，其中 72 次音效节点数不同，71 次底层就绪状态不同，严格验证未通过。 |

The Windows test used a hidden, muted window and skipped drawing during
eight intervals. Simulation continued throughout. The route used scripted
inputs, positioning, player protection and combat assists. A separate
Windows run kept the boss at full HP and saw player HP fall from 100
to 38. It ended during the fight. One composite was black during a door
fade in that earlier run. Normal full-health victory, continuous graphics
and real-time audio remain open.

Windows 测试使用隐藏静音窗口，八段区间跳过绘制，游戏逻辑持续运行。测试用了脚本输入、
定位、玩家保护和战斗辅助。另一次 Windows 回放保留首领满血，玩家从 100 血被打到
38 血，测试在战斗中结束。那次回放有一张合成图遇到开门淡出，全屏为黑色。
正常血量下取胜、连续画面和实时声音仍需验证。

<a id="stage3-mast"></a>
## R301 cannon victory and Retry / R301 炮战胜利与重试

The original cannon event registered 15 hits. Windows drew the mast falling
and the camera after the battle. The long CPU replay from R102 and the
shorter route from R200 agreed over 27,022 updates after aligning the
counters. All 54,711 enemy records matched in order. In a separate CPU
test the player missed ten shots, lost the fight, selected Retry and
returned to play with 100 HP.

The hidden, muted Windows run presented 9,701 scenes in 27,745 updates,
skipping drawing in eight intervals. All six world captures and all six
composites contained visible content. No renderer or window errors were
reported. The recorded gameplay fields matched the CPU replay at each
of the 27,022 updates in the comparison window.

**Strict audio verification failed.** All 167 exit polls were accepted.
The 16 releases occurred at the same updates with empty queues. Sound
node counts differed on 133 polls and raw readiness on 97. This test
does not compare waveforms or measure uninterrupted rendering.

The route assisted positioning, protected the player, reduced enemy HP,
held nearby enemies, set a transformation cooldown and pressed the
directions shown by the cannon prompts. Separate runs allowed the gunner
and an armed guard to hit the player. Full unassisted combat, both
ambushers and the return to R304 still need end-to-end testing.

原版炮战事件记录了 15 次命中。Windows 画出了桅杆倒下和战后镜头。对齐计数后，
从 R102 开始的 CPU 长回放与从 R200 开始的短回放连续 27,022 次更新一致，
54,711 条敌人记录也按顺序逐条吻合。另一次 CPU 测试让玩家连续失手十次，
战败后选择重试，以 100 点生命值恢复战斗。

Windows 隐藏静音测试共更新 27,745 次，显示 9,701 个场景帧，分八段跳过绘制。
六组场景和合成截图都有画面，未报告渲染或窗口错误。对照范围内的 27,022 次
游戏状态采样均与 CPU 回放一致。

**音频严格验证未通过。** 167 次离场轮询均获接受。16 次放行的时刻一致，
放行时双方队列都已清空。音效节点数有 133 处差异，原始就绪状态有 97 处差异。
本次测试未比较波形，也未验证连续绘制性能。

回放使用辅助定位、玩家锁血、降低敌人生命值、暂时冻结附近敌人和设置变身冷却，
并按炮战提示自动输入方向。另有独立测试允许炮手和持械守卫击中玩家。
无辅助战斗、两名伏兵及返回 R304 的完整流程仍需连贯验证。

<a id="stage3-deck"></a>
## R301 deck and cannon controls / R301 甲板与炮战控制

On the CPU route the game entered R301 from R304, played EV3B, registered
five punch defeats, awarded 100 G and played EV3C. The gates opened and
the lever switched the player into cannon control. Starting from R102,
the test reached the gunner's entrance at update 49,476. The final 24,405
updates matched the shorter replay after aligning scene and player
counters. All 52,511 enemy records in that interval matched in order.

The Windows test stopped two updates before the CPU limit. The hidden,
muted run presented 8,534 scenes over 25,126 updates, skipping drawing
during eight intervals. All 24,403 gameplay samples in the comparison
window matched. All six world captures had visible content. One of the
six composites was black with a fade active. All 167 exit polls were
accepted and the 16 releases occurred with empty sound queues on both
runs. The audio node count differed on 144 polls and raw readiness on 108.
**Strict verification failed.** The replay used protected player health,
positioning, one-HP enemies, held bystanders and a transformation cooldown.
Normal combat and the cannon encounter still need verification.

CPU 路线从 R304 进入 R301，触发 EV3B。玩家出拳击倒五名敌人，获得 100 G。
EV3C 播完后闸门打开，拉杆将玩家切换到炮战控制。从 R102 出发的长回放在
第 49,476 次更新停于炮手登场。对齐场景和玩家计数后，末段 24,405 次更新
与短回放一致，52,511 条敌人记录按顺序逐条吻合。

Windows 隐藏静音测试比 CPU 停点早两次更新结束。25,126 次更新中实际显示
8,534 个场景帧，8 段仅跳过绘制。对照范围内 24,403 次游戏状态全部吻合。
6 张底层场景均有画面，6 张合成图中有一张在淡出入效果生效时全黑。
167 次离场轮询均获接受，两条路线在 16 次放行时都已清空音效队列。
音效节点数有 144 处差异，原始就绪状态有 108 处差异。**严格验证未通过。**
测试使用了玩家锁血、辅助定位、敌人降至 1 点血、暂时冻结其他敌人及设置变身冷却。
常规战斗和完整炮战仍待验证。

<a id="stage3-keys"></a>
## Stage 3 street key and R303 boss / 第三关街道钥匙和 R303 首领战

Two assisted routes share the same street encounter. The first two guards
went down at updates 20,836 and 20,902 of the shorter CPU replay. The room
script released the carrier. He jumped from the ledge, landed and fell to a
punch at 21,028. The original pickup and door routines led to R303. EV3A
played and the boss entered combat.

- **Windows** ran 22,600 updates on the first route. The boss hit the player
  at 22,563, reducing HP from 100 to 72. The hidden, muted run presented
  6,400 scenes and matched 21,877 CPU gameplay samples. Eight intervals
  skipped drawing while simulation continued. All eight world and composite
  image pairs contained visible output. Two street views have black gaps in
  the background and the first guard capture missed the actors. All 141 exit
  waits were accepted. The audio comparison still differs on 120 node counts
  and 84 raw readiness samples.
- **CPU** took a second route through R304. The test positioned the player and
  reduced selected enemies to one HP, including the 1,372 HP boss at 22,240.
  The player's strike at 22,255 interrupted an attack. The game awarded the
  boss key and R304 became active at 22,616 with ten initial actors. The long
  run from R102 ended at 47,748. Its last 22,677 updates and 56,530 enemy
  records matched the shorter replay with relative scene and player counters.
  The full-health fight, partner event and subsequent R304 objectives still
  need verification. Setup controls stay out of the player build.

两条路线都使用辅助定位和降血。短回放中，两名守卫在第 20,836 和 20,902 次更新倒下。
原版脚本解除持钥匙敌人的暂停，他从高台跳下，落地后在第 21,028 次更新被击倒。
玩家拾取钥匙、开门，进入 R303，看完 EV3A 过场后与首领交手。

- **Windows 画面**覆盖第一条路线的 22,600 次更新。首领在第 22,563 次更新击中玩家，
  玩家生命值从 100 降到 72。隐藏静音测试实际显示 6,400 个场景帧，8 段跳过绘制，
  模拟持续运行。21,877 次游戏状态与 CPU 回放一致。8 组场景和合成图均有画面，
  其中两张街景背景有黑色缺口，第一张守卫截图未拍到人物。141 次离场等待均获接受，
  音频节点数仍有 120 处差异，原始就绪状态有 84 处差异。
- **CPU 路线**继续到 R304。测试将首领从 1,372 点血降至 1 点，玩家在第 22,255 次
  更新出拳打断其攻击并击倒首领。拾取钥匙后，第 22,616 次更新进入 R304 的活动状态，
  首批 10 名角色已加载。从 R102 连续运行到第 47,748 次更新的长回放和短回放对齐后，
  22,677 次更新及 56,530 条敌人记录一致。常规血量完整首领战、同伴事件和 R304 后续
  目标仍待验证。正式程序不包含测试定位或降血控制。

<a id="stage3-street"></a>
## Stage 2 clear to Stage 3 / 从第二关结算到第三关街道

**Route.** The CPU replay started at R102. After both R205 keys and EV03,
the player defeated three opponents in R203 and collected three rewards.
In R206 the player punched the two stones onto the switches. The game
checked both targets and processed the lever and exit interactions.
In R202 the replay lowered two guards from 148 HP each and the boss from
1,610 HP to 1 HP each. Three player hits finished them. EV10 led to
results, followed by EV11, the map, EV12 and the R300 street. This used
scripted input, player protection and assisted positioning.

**Checks.** The long replay reached update 45,948. All 20,877 overlapping
updates and 48,125 enemy records matched the shorter replay with relative
scene and player counters. An independent run spent 2 sound polls instead
of 13 on the R021 to R003 exit and reached R300 eleven updates earlier.

A hidden, muted Windows run drew continuously to R202. It presented
15,429 scenes. All 15,107 gameplay samples and nine pairs of world and
composited images were checked. All 99 sound waits were accepted, but 84
node counts and 60 raw readiness values differed. Strict audio verification
remains open. A separate Windows run drew selected intervals through R300. It presented
5,813 scenes and matched 20,677 gameplay samples. The replay kept
simulation running across all eight skipped draw intervals. All seven
image pairs were nonblack. Audio readiness differed again. An earlier
capture attempt requested a world buffer on the results UI and stopped
at update 17,052.

**路线与限制。** CPU 从 R102 连跑到第 45,948 次更新。玩家取得 R205 两把钥匙，
通过 EV03，在 R203 击倒三名敌人并拾取三份奖励。R206 通过出拳推动两块石头，
由原机关判定开关、拉杆和出口。R202 的两名护卫各有 148 点血，首领有 1,610 点血。
测试将他们各降到 1 点血，再由玩家攻击击倒。随后经 EV10、结算页、EV11、
地图和 EV12 进入第三关。回放用了脚本输入、玩家保护和辅助定位，常规血量
战斗及无辅助通关仍待验证。

按场景和玩家计数的相对值对齐后，长短两次回放重叠的 20,877 次更新和
48,125 条敌人记录一致。另一次从结算页转到 R003 的音频等待由 13 次变为
2 次，提前 11 次更新进入 R300。

Windows 静音连续绘制至 R202，实际呈现 15,429 帧，15,107 次玩法采样一致，
检查了 9 组世界与合成画面。99 次音频等待均获接受，其中 84 次声音节点数、
60 次原始就绪值存在差异，音频时序尚未严格对齐。另一轮 Windows 回放按区间绘制，进入 R300，实际呈现 5,813 帧，20,677 次玩法采样一致。跳过绘制期间仍持续运行游戏逻辑。
7 组截图均非黑屏。音频就绪时序仍有差异。早一轮在结算界面请求世界画面，
因该页没有对应的世界绘制，截图程序在第 17,052 次更新停止。

<a id="r205-exit"></a>
## R205 gate to R110 / 从 R205 开门进入 R110

**Two-key route.** The player defeated carriers 1 and 0 in that order.
Both dropped item 3D9. The key count rose from zero to two as the player
collected them. JMP1 spent both keys before EV1E led into R110's EV03.
The replay used scripted inputs, positioning help, player protection and
one HP for each carrier. The original attacks, drops, pickups and gate
logic ran without setting the story flags directly.

**Checks.** The CPU replay from R102 reached tick 30,858. All 5,787
overlapping samples and 15,329 enemy records matched the short replay.
An earlier attempt stopped at R103 tick 7,594 when the sound device was
unready. The same inputs passed on retry. A hidden, muted Windows run
presented 5,803 scenes in 6,190 updates. All 5,467 gameplay samples matched
and all nine world/composite pairs were visible. The strict sound check
failed despite 60 completed waits. Node counts differed 48 times and
readiness values differed 24 times.

**Other branches.** In R201 a player strike broke an active arm after
a test HP adjustment. The R205 lever called in four reinforcements.
These checks were separate from the two-key route. The end of EV03,
unaided combat and a full playthrough remain open.

**双钥匙路线。** 玩家依次击倒 1 号和 0 号敌人，拾取两件 3D9，
钥匙从零增加到两把。JMP1 扣掉两把钥匙，EV1E 过场后进入 R110 的 EV03。
回放使用预设输入、站位辅助和玩家保护，两名目标均降到 1 点生命。
命中、掉落、拾取和开门走原有逻辑，未直接改写剧情标记。

**验证。** 从 R102 连续运行至第 30,858 帧，与短回放重叠的 5,787 个采样、
15,329 条敌人记录一致。早先一次在 R103 第 7,594 帧遇到音频设备未就绪，
相同输入复跑通过。隐藏静音的 Windows 版运行 6,190 帧，呈现 5,803 个场景画面。
5,467 个玩法采样一致，9 组场景图和合成图均可见。60 次声音等待全部完成，
节点数仍有 48 处不同，就绪值有 24 处不同，严格音频比对未通过。

**其他分支。** 另两次测试分别验证了 R201 机械臂激活并降低血量后被玩家击毁，
以及 R205 拉杆触发四名增援。尚未验证 EV03 结尾、无辅助战斗和全流程通关。

<a id="r201-exit"></a>
## R201 exit to R205 / 从 R201 进入 R205

**Route.** The operator dropped the second key. The original JMP1 action
consumed it and opened the gate. After the save prompt, the room changed
and six enemies loaded. This route left both arms intact. The test used
scripted input, position assistance, reduced enemy HP and player protection.

**Checks.** The CPU replay from R102 reached tick 29,798. The short replay
matched all 4,727 overlapping gameplay samples and 20,475 enemy records.
The hidden, muted Windows run presented 4,154 scenes over 4,540 updates.
All 3,817 compared gameplay samples matched. Eight captures have both world
and composite images. At scene 3922 the composite was black during the door
fade. The world image and later R205 frames were visible.

**Open issues.** The strict comparison failed. All 59 sound waits completed,
but 48 node counts and 24 readiness values differed. That run ended before the R205 fight and left both arms intact.

**路线。** 操作员掉落第二把钥匙，原版 JMP1 扣除钥匙并解锁出口。
通过存档提示后，R205 加载了 6 名敌人。两只机械臂都还在。
测试使用了预设输入、站位辅助、降低敌人血量和玩家保护。

**验证。** 从 R102 开始的 CPU 回放运行到第 29,798 帧。
两次回放重叠的 4,727 个采样和 20,475 条敌人记录一致。
Windows 隐藏静音测试运行 4,540 帧，呈现 4,154 个场景画面。
对比的 3,817 个游戏状态采样全部一致。8 组截图各含场景图和合成图。
开门淡出时第 3922 张合成画面全黑，同帧场景图和后续 R205 画面可见。

**待处理。** 严格比对未通过。59 次声音等待均完成，仍有 48 处声音节点数和
24 处就绪值不同。该次回放在 R205 战斗前结束，两只机械臂均完好。

<a id="r201-machine"></a>
## R201 bridge and machine / R201 桥面与机械臂

**Windows.** The player defeated the two bridge guards, received 200 G,
picked up their key and spent it at the door. A second press took the
player through the door. The game registered three more enemies and ran
the two camera sequences that introduce the machine. The replay stopped
just before its first attack. A separate CPU run opened the optional R204
chest and learned skill 4 before collecting the rescue key.

**Checks.** The Windows replay presented 3,595 scenes in 3,980 updates.
All 3,257 gameplay samples matched the CPU replay. Ten scenes each
produced a world image and a composite. From R102, the continuous CPU
route covered 28,328 updates. Its overlap with the checkpoint run matched
across 3,257 updates and 12,990 enemy records after aligning clocks and
session IDs. All 46 sound waits finished as scheduled. Strict audio
comparison still found 36 node-count and 12 raw readiness differences.

Scripted inputs, position assistance, player protection and reduced
enemy HP were enabled for testing. The game handled hits, drops, key
debit and the encounter triggers. Normal difficulty and victory over the
machine remain unverified.

**Windows 图形版。** 玩家击败桥上的两名守卫，获得 200 G 和一把钥匙。
游戏扣除钥匙后，再按一次互动键就能过门。门后生成三名敌人，随后播放
机械臂登场的两段镜头。本次回放在机械臂首次出招前结束。另一条 CPU
路线先开 R204 的红箱学会 4 号技能，再拾取解救人质后掉落的钥匙。

**核对结果。** Windows 版更新 3,980 次，显示 3,595 帧场景，进入游戏后
的 3,257 次采样与 CPU 回放一致，留存十组场景和合成画面。从 R102
连续运行 28,328 次更新，对齐时钟和会话编号后，重叠区间的 3,257 次
更新和 12,990 条敌人记录全部一致。46 次声音等待均按时结束，严格
比对仍发现 36 条节点数量和 12 条原始就绪状态不同。

测试使用脚本输入、辅助摆位、玩家保护和降低敌人生命值。命中、掉落、
扣钥匙和战斗触发由游戏处理。尚未验证正常难度和机械臂战胜利流程。

<a id="r204-bombs"></a>
## R204 bomb encounter and exit to R201 / R204 炸弹战与 R201 转场

**Windows.** In a replay starting from the R200 checkpoint, the game
registered six defeats in R204, cleared the bombs and ran both cuts of
EV2D. The player collected the key, spent it at the gate and took the exit
to R201. The Windows build presented 2,974 scenes in 3,359 updates.
All 2,636 gameplay samples agreed with CPU execution, including the
transition and the opening of R201. Eight captured scenes each had a
world image and a final image. All 46 sound waits finished on schedule.
Strict comparison failed on 36 node counts and 12 raw readiness readings.

**CPU.** A longer run from R102 reached R201 at the end of 28,698
updates. After aligning clocks and session identifiers, the overlapping
3,627 updates and 13,662 enemy records matched the checkpoint replay.
Both runs used scripted controls, player protection, 1 HP on selected
enemies and position assistance. The room script handled the bomb result,
inventory and door. This check leaves the optional red chest, ordinary
combat balance and the next fight unverified.

**Windows 图形版。** 从 R200 检查点出发，R204 的关卡脚本确认六名敌人
死亡，解除炸弹并播放 EV2D 的两段过场。玩家拾起钥匙、交钥匙开门，随后
抵达 R201。共更新 3,359 次，显示 2,974 个场景帧。进入游戏后的 2,636 帧
状态与 CPU 一致，留存了八组场景与合成画面。46 次声音等待均按时完成。
严格音频比对仍有 36 条节点数量和 12 条原始就绪状态不同。

**CPU。** 从 R102 连续运行 28,698 帧后已到达 R201。对齐时钟和会话编号后，
与检查点重跑重叠的 3,627 帧和 13,662 条敌人记录全部吻合。两条路线都使用
脚本按键、玩家保护、指定敌人降至 1 HP 和位置辅助。拆弹结果、钥匙收支与
开门由游戏逻辑处理。本次没有验证可选红箱、正常血量下的战斗平衡或下一场战斗。

<a id="r200-five-keys"></a>
## Five keys and the R204 handoff / 五把钥匙与 R204 转场

**Windows.** The instrumented build ran 2,171 updates and presented
1,787 scenes. R200 enemies dropped five keys. The inventory returned to
zero after each gate. Continue on the map led into R204, where the scene
showed the bombs, player and enemies. All 1,448 gameplay samples from
the first active R200 update matched the CPU replay. All 33 sound waits
ended on schedule. Strict audio comparison still failed on 12 raw readiness
samples and 24 sound node counts. This run stopped before the next attack.

**CPU.** The longer replay started at the R102 fight and stopped at update
26,520 on the armed R204 enemy's attack choice at `0x00263560`. After
aligning the clocks, the short run matched all 1,449 updates through that
stop and 9,424 enemy records. Both routes used scripted input, player
protection, 1 HP on selected targets and repositioning. R200 inventory
changes, reinforcement triggers, gate costs and map selection ran through
the game. The focused build passed 98 native checks and three audio tests.

**Windows 图形版。** 测试运行 2,171 次更新，呈现 1,787 帧场景。R200 敌人先后掉落五把钥匙，
两道门分别扣除两把和三把，开门后背包里的钥匙数均归零。在地图选择「继续」后进入
R204，画面可见引线、玩家和敌人。从 R200 首次可操作起，1,448 次游戏状态与 CPU 回放
一致。33 次声音等待均按时结束，仍有 12 次底层就绪状态和 24 次声音节点计数不同，
严格音频比对未通过。图形版在下一次攻击前结束。

**CPU 回放。** 从 R102 战斗出发，运行到第 26,520 次更新，停在 R204 持武器敌人的
攻击选择 `0x00263560`。对齐时钟后，短测试至停止点的 1,449 次更新和 9,424 条敌人
记录均与长路线一致。两条路线都用脚本输入、玩家保护、指定目标 1 点血和辅助摆位。
R200 的道具增减、增援触发、门扣费和地图选择由游戏处理。专项构建通过 98 项原生检查
和 3 项音频测试。炸弹任务尚未打通。

<a id="r200-keys"></a>
## Stage 2 entrance gate / 第二关入口的双钥匙门

**CPU replay.** A replay from R102 continued through the R104 boss and
Stage 1 results to R200. Player attacks defeated both entrance key carriers.
The two dropped items were collected at game clock values 61,002 and 61,093.
After the Circle interaction, the gate consumed both keys at 61,192. Its
deposit changed from zero to two, the inventory returned to zero and the
middle group appeared. This run stopped at update 25,569 when a shield
carrier chose its next action.

**CPU 实测。** 从 R102 出发，经过 R104 首领战和第一关结算后进入 R200。
玩家攻击击倒了入口的两名携带者，在游戏时钟 61,002 和 61,093 拾取两把钥匙。
按圆圈键交互后，门在 61,192 收下了两把钥匙。背包清零，门的计数从 0 变为 2，
中段敌人出现。这次回放停在第 25,569 次更新，持盾敌人正在选择下一步动作。

**Scope.** The replay used a private instrumented build with the gameplay
changes in `a8746f90`. The test protected the player, lowered selected enemies
to 1 HP and repositioned actors. The game handled hits, drops, pickup and
gate accounting. A short restore matched the long run over 498 updates and
5,024 enemy observations after aligning counters, including the stop.
The source passed 98 focused native checks and three audio transport tests.
The second gate and a continuous unassisted Windows run remain open.

**测试范围。** 带诊断的私有构建包含 `a8746f90` 的玩法改动。测试启用了玩家保护，
把部分敌人调到 1 点血并辅助定位。命中、掉落、拾取和开门扣账都由游戏处理。
对齐计数后，短回放与长回放的 498 次更新和 5,024 条敌人记录一致，包含停点。
源码通过 98 项原生专项检查和 3 项音频传输测试。第二道门和无辅助连续通关仍待验证。

<a id="rematch-and-cards"></a>
## R103 rematch, all three R101 cards and Stage 2 / 双首领重试战、三张钥匙卡和第二关

**Windows.** After a defeat and retry, the test positioned the player,
protected their HP and lowered enemy HP. Recorded attacks defeated six
reinforcements and both bosses. The return jump became available at update
5,474. Delaying an attack by six updates in a separate CPU replay changed
the hit from six damage to three. The return jump still opened, at 5,446.

**Windows 实测。** 战败重试后，测试脚本辅助定位、保护玩家并调低敌人血量。
回放按键击败了六名增援和两名首领，第 5,474 次更新开放返回通道。
另一次 CPU 测试把攻击推迟六次更新，命中伤害从 6 变为 3，返回通道在第 5,446 次更新开放。

The Direct3D test drew selected frames. The 4,790 recorded gameplay states
from updates 717–5,506 matched the CPU run. The game observed the same
13 sound waits. Device completion differed on 12 polls, so strict audio
comparison failed. This check covers gameplay timing only.

Direct3D 测试只绘制选定帧。第 717–5,506 次更新共 4,790 条游戏状态与 CPU 回放一致。
游戏逻辑观察到的 13 次声音等待结果相同。设备实际完成状态有 12 次不同，严格音频比对未通过。

**Three cards and the Stage 1 exit.** A Windows replay starting at R101
defeated 11 enemies across four waves. The room script spawned the third
card. The player picked it up, deposited all three, opened the gate and
hit the R104 boss for 6 damage at full starting HP (1,166 → 1,160).
Direct3D drew six selected scenes. All 4,515 recorded game states matched
the CPU replay across updates 738–5,252. The game saw the same 26 sound
wait results. Physical readiness differed on 24 polls, so strict audio
comparison failed. This run stopped before the second hit.

**三张卡与第一关出口。** 从 R101 开始的 Windows 回放击败了四波共 11 名敌人。
房间脚本生成了第三张卡。角色拾取后交出三张卡，打开大门，进入 R104 并把首领
从满血 1,166 打到 1,160。Direct3D 绘制了六个选定画面。第 738 至 5,252 次更新的
4,515 条游戏状态与 CPU 回放一致。游戏读到的 26 次声音等待结果一致，设备实际就绪
状态有 24 次不同，严格音频比对未通过。这次测试在第二次命中前结束。

**Longer CPU replay.** The first two R102 defeats used controller input.
Later assists included player protection, positioning and reduced enemy HP.
Both runs used those assists for the cards and arena. The game handled hits,
drops, pickups, inventory changes and door requests. The long run also
lowered the R104 boss to 1 HP before the first hit. It continued through
the results and interludes into R200. It stopped at the input limit after
2,349 active Stage 2 updates. A full unassisted route remains open.

**较长的 CPU 回放。** R102 的前两名敌人靠手柄输入击败，之后启用玩家保护、
辅助走位和降低敌人血量。两次测试在取卡和侧门战斗中都使用了这些辅助。
游戏负责判定命中、掉落、拾取、交卡和开门。长回放还在首次命中前把 R104 首领调到
1 点血。第一关结算和过场结束后，游戏进入 R200，在第二关运行 2,349 次更新后到达
预设输入终点。全程无辅助通关仍待验证。

| Event / 事件 | Long replay update / 长回放更新序号 |
| --- | ---: |
| Return to R102, then R101 / 返回 R102，再进 R101 | 12,568 / 12,814 |
| First and second cards / 前两张卡入账 | 12,968 / 13,182 |
| Side arena entered / 进入侧门战斗区 | 13,294 |
| Third card awarded / 第三张卡入账 | 14,789 |
| Carried 3 → 0, deposited 0 → 3 / 交出三张卡 | 14,931 |
| Gate unlocked / 大门解锁 | 15,100 |
| R104 loaded, then boss HP reached zero / 进入 R104，随后首领血量归零 | 15,293 / 17,356 |
| R021 → R002 → R021 → R003 / 结算与过场 | 19,135 / 19,336 / 22,927 / 23,300 |
| R200 loading and active play / 第二关加载与进入场景 | 25,035 / 25,072 |
| Scheduled stop / 预设终点 | 27,420 |

A shorter replay reproduced the room order. An early random cursor differed
for one update and the incoming door target differed until the first jump.
A persistent random cursor difference began 20 updates into active R200
play. Player positions later diverged. Use the long replay for Stage 2.

短回放经过相同的房间。初期随机数游标差异持续一次更新，进门前保留的目标房间
到第一次跳转时才一致。进入 R200 可操作阶段 20 次更新后，随机数游标开始持续
出现差异，随后玩家位置也出现偏差。第二关进度以长回放为准。

<a id="extended-fights"></a>
## Longer boss fights and opening combat / 延长末战与首关实测

**Opening combat.** A controller replay from a recorded R102 checkpoint
used only input after loading the checkpoint. Both the room counter and
the enemy records confirmed two defeats by update 4,202. The player had
1 HP at update 8,000. The exit was still locked. A separate assisted
R103 replay cleared the first four supporting enemies, then stopped on
a hit during the third wave. These were separate tests on development builds.

**首关战斗。** 从 R102 实际检查点恢复后，仅用手柄输入操作。到第 4,202 次更新，
房间计数和敌人记录均确认两名敌人死亡。第 8,000 次更新时玩家还剩 1 点血，出口仍锁着。
另一次 R103 辅助测试击败前两波共四名增援，在第三波的受击处理处中断。两次测试使用不同的开发构建。

**Windows run.** A test started at an R806 checkpoint with scripted input,
player protection, scripted positioning, reduced boss HP and shorter credits.
The game handled damage, death, room changes, results and the save.

**Windows 连战。** 从 R806 检查点开始，启用脚本输入、玩家保护和辅助定位，
调低两名首领的初始血量并缩短片尾。伤害、死亡、切换房间、结算和存档均由游戏处理。

| Event / 事件 | Update / 更新序号 | Observation / 结果 |
| --- | ---: | --- |
| R806 · EM56 | 2,786 → 6,024 | 5,464 → 46 (setup / 测试调整) → 0 in 10 hits / 10 次命中 |
| R801 · EM6A | 9,133 → 13,988 | 12,000 → 60 (setup / 测试调整) → 0 in 20 hits / 20 次命中 |
| R023 → R022 | 14,077 → 14,096 | Ending and results / 结局与结算 |
| Slot 19 / 第 19 槽 | 14,277 | 46,080 bytes / 字节 |
| R020 → R100 | 14,332 → 14,733 | Title and opening room / 标题与起始房间 |

Direct3D and CPU matched all recorded gameplay fields on updates 703–15,070
and all 48 sound polls. The two save records differed only in their clock
and checksum fields. The test drew selected intervals and captured eight
pairs of world and composite frames. The camera matrices were outside the
comparison. Some R801 frames showed walls or stairs after large scripted
position changes. Normal camera tracking, uninterrupted rendering and
full-health completion remain unverified.

Direct3D 和 CPU 在第 703 至 15,070 次更新间的所有已记录游戏字段均一致，
48 次声音轮询全部匹配。存档仅时钟和校验字段不同。测试绘制选定区间，采集了八组
场景图和合成图。比对范围未包含相机矩阵。脚本大幅移动角色后，R801 的部分画面
只拍到墙或楼梯。正常镜头跟随、连续绘制和原血量通关仍需验证。

<a id="two-fights"></a>
## Two consecutive boss fights / 连续两场首领战

An assisted test started from an R806 checkpoint on a private Windows
build with the changes under test. It used scripted input, positioning,
player protection, reduced boss health and shortened credits. The game
processed the hits, room transitions, results and save.

| Event / 事件 | Update / 更新序号 | Observation / 结果 |
| --- | ---: | --- |
| R806 · EM56 | 2,786 → 3,268 | 5,464 → 3 (test setup / 测试调整) → 0 |
| R801 · EM6A | 3,393 → 6,377 | 12,000 → 6 (test setup / 测试调整) |
| R801 · hits / 命中 | 6,389 → 6,487 | 6 → 3 → 0 |
| R023 → R022 | 6,576 → 6,595 | Ending and results / 结局与结算 |
| Slot 19 / 第 19 槽 | 6,776 | 46,080 bytes / 字节 |
| R020 → R100 | 6,831 → 7,232 | Title and opening room / 标题与起始房间 |

The Direct3D run matched the CPU reference on all 6,898 updates from
703 through 7,600 inclusive, with no excluded state fields. The comparison
also covered 48 sound polls and eight pairs of world and composite captures.
Only clock fields and the corresponding checksum differed between the save
records. Drawing was selective. Full-health play, audio output and continuous
rendering across these fights still need separate testing.

本次使用开发中的 Windows 测试版，从 R806 检查点开始，启用了脚本输入、辅助站位、
玩家保护和首领血量调整，并缩短了片尾。两场战斗的最后几次攻击、房间切换、结算和
存档均由游戏逻辑处理。Direct3D 版与 CPU 参考回放在第 703 至 7,600 次更新间
逐次一致，未排除任何状态字段。另核对了 48 次声音轮询和 8 组场景、合成画面。
两份通关记录仅时钟字段和对应校验值不同。测试使用选帧绘制，完整血量流程、
实际听感和两场战斗全程连续绘制仍需另验。

Separate combat tests exercised R801 arm attacks and projectile damage,
R806 guard, airborne reactions and wake kicks, and enemy cleanup before
the next R103 wave. The native tests use the disc's motion and sequence
pairs, check the previous effect release and reject mismatched calls.

其他战斗测试分别覆盖了 R801 的手臂攻击与投射物伤害、R806 的防御、空中受击与
起身踢，以及 R103 下一波敌人登场前的清理。原生测试直接读取光盘的动作和时序数据，
检查旧特效的释放，并验证错误的动作组合会被拒绝。

After full verification, 18 slow test sources moved to the object cache.
Their cumulative build time across compiler and linker jobs fell from
140.06 to 9.75 seconds on a warm rerun. The 18 tests ran again and passed.
Two fixtures that can open audio outputs now run serially.

完整回归后，18 个较慢的测试文件改为复用编译结果。对这 18 项汇总编译、依赖检查与
链接耗时，首次为 140.06 秒，命中缓存后为 9.75 秒。18 项均重新执行并通过。
两个可能打开音频设备的测试已改为串行执行。

<a id="windows-clear-reload"></a>
## Windows final fight, results and reload / Windows 末战、结算与读档

Two short runs started from a saved test position at R801. Both used
scripted input, player protection, positioning, reduced boss health and
a credits shortcut. EM6A started at 12,000 HP. The harness set health once
at tick 3,671, then the combat code processed the hits. The longer fight
left projectiles flying when the boss died. The game now finishes the
trails before releasing the effect bank. The results screen can draw
sliding digits and look up unlock messages in its room text.

| R801 HP after setup / 调整后血量 | Hit ticks / 命中时刻 | Remaining HP / 剩余血量 | Ending / 结局 | Save / 写档 | R100 | Matched updates / 状态一致 |
|---|---|---|---|---|---|---|
| 6 | 3,683 / 3,781 | 3 → 0 | 3,870 | 4,070 | 4,526 | 705–4,930 |
| 9 | 3,683 / 3,781 / 6,518 | 6 → 3 → 0 | 6,607 | 6,807 | 7,263 | 705–7,530 |

Each Direct3D replay matched its own CPU reference in that interval, with
no state fields excluded. Each checked 28 sound polls and eight pairs of
world and composite captures. The longer run omitted 5,445 draws, retaining
107 extra draws for effects that read earlier frames. Simulation continued
throughout. Each run wrote a 46,080-byte clear record in slot 19. Across each
pair only the clock fields and their checksum differed.

The title-menu test used an isolated copy of slot 19 from the two-hit run.
Windows drew the entire 2,450-update test, entered R100 at tick 576 and took
32 damage. A separate CPU run entered at tick 588 and responded to Triangle.
The source save stayed unchanged. These independent loads differed in media
timing and gameplay states. Neither test establishes uninterrupted rendering
of the full campaign or confirms audible playback.

The verified build includes a native test of the A8 counter prompt. After
two retries with no action pool, it checks that the game publishes one
offer with the same motion sample, sound count and random state. Twenty
more test files now compile separately from the final link. Frozen test
builds also recognize the exact Git line-ending rules for both core and
platform includes. Every selected test still runs.

A separate R103 test used assists to reach the room via R102. Inside R103,
enemies reduced the player to zero HP at tick 6,821. Cross on the retry screen
restored play at 100 HP at tick 7,627. Combat continued to tick 7,999.

两次短测试从 R801 的测试存档位置开始，使用脚本输入、玩家保护、定位、降血和片尾快进。
首领初始为 12,000 血，测试在第 3,671 次更新调整一次血量，后续伤害由原战斗逻辑处理。
三击路线结束时还有投射物在飞，现已能在拖尾结束后释放特效资源。
结算界面也能处理从画面边缘滑入的数字，并从本房间文字表读取解锁提示。

两条路线各自与对应的 CPU 回放逐次核对，表中区间内没有排除任何状态字段。
每条路线检查了 28 次声音轮询以及 8 组场景图和合成图。较长的一次省去 5,445 次绘制，
为依赖先前画面的特效额外保留 107 次绘制，全程照常推进游戏逻辑。
每次都在 19 号槽写入 46,080 字节的通关记录。每组记录仅时钟字段及相关校验值不同。

另取两击路线的 19 号槽副本，在标题菜单读档。Windows 全程绘制 2,450 次更新，
第 576 次进入 R100，玩家受击损失 32 血。独立 CPU 测试在第 588 次进入 R100，
并验证了三角键的操作响应。原存档未改变。两次读档的媒体时序和游戏状态存在差异。
全流程连续渲染和声音实听仍待验证。

本次原生测试也检查了 A8 反击提示。在缺少动作按钮池的情况下重试两次，
恢复后只发布一次提示，动作采样、声音次数和随机状态均保持不变。
另有 20 个测试文件改为独立编译，冻结源码的缓存校验已识别核心和平台目录
当前的换行规则。每次验证仍执行全部选定测试。

另一条路线借助测试辅助从 R102 到达 R103。在 R103 内正常战斗，玩家在第 6,821 次
更新被击倒至零血，在重试界面按下叉键后于第 7,627 次更新恢复至 100 血，
继续战斗到第 7,999 次更新。

<a id="campaign-em76"></a>
## R200 through the ending with EM76 at full health / 从 R200 到结局，保留 EM76 原始血量

Two assisted CPU runs started at an R200 checkpoint and completed 111,500
ticks each. Each observed 81 visits across 60 distinct room IDs, including
menus and transitions. EM76 lost all 2,500 HP over 230 recorded health
decreases. The room change exercised the end of the tower break animation,
detached debris, flying dagger trails and transformed enemies.
All 393,836 game state, enemy state and replay resource records matched
between runs. The comparison excludes audio timing and save file bytes.

两次无画面辅助回放都从 R200 检查点开始，分别连续运行 111,500 帧。
每次记录到 81 次房间访问，涉及 60 个不同的房间编号，含菜单和过渡场景。
EM76 经历 230 次扣血，从 2,500 降到 0。转场覆盖了塔楼破坏动画结束、
碎片脱离、飞刀拖尾和变身敌人的清理。
两次回放的 393,836 条游戏状态、敌人状态和资源记录逐条相同。
比对范围不含音频时序和存档文件字节。

| Event / 事件 | Tick / 帧 | Check / 核验 |
| --- | ---: | --- |
| R700 entrance / 进入 R700 | 45,089 | From the same continuous run / 同一条连续路线 |
| EM76 first HP reading / 首次读取血量 | 47,060 | 2,500 HP |
| Final damage / 最后一次扣血 | 90,396 | 10 → 0 HP |
| R702 entrance / 进入 R702 | 93,445 | After the second tower / 第二座塔破坏后 |
| R023 ending / 结局 | 110,167 | R806 and R801 used 1 HP / 两场末战用了 1 点血辅助 |
| Clear save / 通关档 | 110,356 | Slot 19, 46,080 bytes, target R100 / 第 19 槽，目标 R100 |
| Return / 返回 | 110,823 | R100, 651 final gameplay ticks / 最后 651 帧处于游玩状态 |

These checks used private controls, positioning, player protection,
encounter and progression assists, reduced HP outside the EM76 fight
and shortened credits. Each run checked the newly written save on its
own profile. Loading that particular save, ordinary completion and
continuous Windows rendering with audio remain separate checks.

测试使用私有输入脚本、定位、玩家保护、战斗和流程辅助、其他敌人降血及片尾快进。
两次回放分别核验了各自新写出的通关档。还需单独验证这些新档的实际读取、
普通操作通关和 Windows 全程画面与声音。

<a id="tower-combat"></a>
## Defeating EM76 at full starting HP / 击败原血量 EM76

A scripted fight brought the R700 boss from 2,500 HP to zero. The last
punch carried 10 base damage, doubled to 20 by the active hit window. The
death sequence now checks the debit separately from the original hit.
The long fight also exercised the signed 16-bit effect timer across 32,768
ticks, stun recovery, repeated punches and a grab during a player strike.

R700 首领从 2,500 点血打到 0。最后一拳的基础伤害是 10，命中时翻倍，
实际扣血 20。死亡流程会分别核对原始攻击和实际扣血。长时间战斗还覆盖了
特效计时器越过 32,768 帧、眩晕恢复、连续出拳和玩家出拳时被抓取。

| Observation / 记录 | Result / 结果 |
| --- | --- |
| Final hit / 最后一击 | Tick 42,438 · 20 → 0 HP |
| CPU and hidden D3D state / 无画面和隐藏窗口状态 | Ticks 719–42,964 · all recorded fields matched / 所有记录字段一致 |
| Sparse drawing / 分段绘制 | 1,396 scene presents, 41,165 ticks with drawing omitted / 实际提交 1,396 个场景帧，跳过 41,165 帧绘制 |
| Eight captures / 八个采样时刻 | 32868, 32915, 39094, 39123, 42438, 42454, 42482, 42962 |
| CPU room transition / 无画面版切换房间 | R702 · tick 43,184 |

Both runs used private controls on `6ecf95ac` with combat changes integrated
in `60e9eaaa`. They accelerated setup, positioned actors, scripted attacks
and protected the player. Windows ran muted and stopped at the tick limit.
The CPU reference stopped in R702 at tick 43,390 during attack selection.
The comparison ends before that stop. Audio, uninterrupted rendering and
an ordinary playthrough still need independent verification.

两次回放均以 `6ecf95ac` 为基础，加入私有测试控制和随后合入 `60e9eaaa`
的战斗改动。测试加速了前置流程，使用了角色定位、脚本攻击和玩家保护。
Windows 版静音运行到预设帧数。无画面参考回放在 R702 第 43,390 帧选择
攻击时停止，逐帧对比只覆盖此前的窗口。实际听感、连续绘制和普通通关仍待验证。

The clean `60e9eaaa` build passed 564 native tests, 23 optional checks
and all 12 Windows build targets. The replay tools now reject an omitted
interval that crosses a repeated scene during a gameplay handoff.

干净版本 `60e9eaaa` 通过 564 项原生测试、23 项可选检查和全部 12 个 Windows
构建目标。回放工具现在会在启动前检查画面停留，防止跳过场景切换时必须绘制的帧。

<a id="tower-combat-opening"></a>
## R700 combat at original boss HP / R700 原血量首领战

The earlier trip to the ending reduced EM76 to 1 HP. A separate combat
run kept his full 2,500 HP, so he could grab the player, launch homing
missiles, throw punches and retreat. The port now handles missile impact
and cleanup, the player's response to fist hits, and the original movement
and recovery sequences. EM26 can chain attacks and enter stun. EM0D can
launch a projectile and return to waiting.

此前到达结局的辅助路线把 EM76 的血量降到了 1。这次单独保留了首领的
2,500 点初始血量，测试抓投、追踪导弹、拳击和撤退。移植版已接入导弹命中
与回收、玩家中拳后的反应，以及原版移动与收招动作。EM26 可以连续攻击并进入
硬直，EM0D 可以发射投射物后回到等待状态。

| Observation / 记录 | Result / 结果 |
| --- | --- |
| EM76 first appeared / 首领首次出现 | Tick 1,659 · 2,500 HP |
| CPU and hidden D3D game state / 无画面版与隐藏窗口图形版的游戏状态 | Ticks 719–5,300 · all recorded fields matched / 所有记录字段一致 |
| World and presented captures / 场景与最终画面采样 | 8 pairs / 8 组 |
| EM76 at the tick limit / 达到帧数上限时的首领血量 | Tick 5,300 · 2,400 HP |

The replay used a build based on `4bb2bb86` with combat changes later
integrated in `eb1adcab` and private test controls. It accelerated setup,
positioned the player, supplied input and protected the player. The Windows
run was muted. No host, world GPU, renderer, post-effect or window errors
were reported. Framing during fast movement still needs review. This run
ended mid-fight and did not test an unassisted victory or audible playback.

回放基于 `4bb2bb86`，包含随后合入 `eb1adcab` 的战斗改动和私有测试控制。
测试加速了前置流程，使用脚本定位、输入和玩家保护。Windows 版静音运行，
主程序、场景 GPU、渲染、后处理和窗口均未报告错误。快速移动时的镜头构图
仍需检查。测试在交战中结束，尚未验证普通操作击败首领或实际听感。

The clean `f110a400` build passed 564 native tests, 23 optional checks
and 12 Windows targets. The R100 test now sets both inputs normally written
by the enemy counter. It checks that spawns stay blocked at the threshold
until the flag clears. The fixed executable passed 24 repeat runs.

干净版本 `f110a400` 通过 564 项原生测试、23 项可选检查和 12 个 Windows 构建目标。
R100 测试补齐了通常由敌人计数任务写入的两个输入，并检查达到计数阈值后，
标志清除前仍不能刷怪。修复后的同一程序连续复测 24 次通过。

<a id="tower-retry"></a>
## R700 trap death and retry / R700 陷阱死亡与续关

Two assisted CPU runs on `2f409c1b` started at R200 with both towers
at 200 HP. The player broke the first tower, defeated EM76, attacked
the second tower and fell into the trap. A mapped Cross input selected
Retry. The game reloaded R700 with 100 player HP and a new second tower
at 200 HP. After the tower broke, Circle at Area 13 activated the lift.
Both runs continued through R801 and the ending, then returned to R100.
The optional reward chest stayed closed.

在 `2f409c1b` 上，两次辅助回放都从 R200 出发。R700 两座塔的初始耐久各为
200。玩家打破第一座塔、击倒首领 EM76，攻击第二座塔时掉进陷阱死亡。
脚本输入叉键选择重试，R700 重载后玩家恢复 100 点血，第二座塔重新生成，
耐久恢复到 200。塔破坏后，在 13 号区域按圆圈键启动升降装置。两次都到达
R801，经过结局回到 R100。这条路线没有打开可选奖励宝箱。

| Check / 检查项 | Both runs / 两次结果 |
| --- | --- |
| Retry request and continue count 0 → 1 / 请求重试、续关次数从 0 变为 1 | 48,270 → 48,271 |
| Same-room states 5 → 3 → 4 / 同房间卸载、重载、恢复操作 | 48,302 → 48,320 → 48,349 |
| Entered R702 and returned to R100 / 进入 R702、回到 R100 | 49,473 → 67,002 |
| Identical scheduler, roster and enemy records / 完全一致的调度、敌人列表和单体记录 | 73,500 / 72,851 / 180,998 |
| Room visits and successful door interactions / 进房次数与成功的门交互 | 81 / 31 |
| Matched sound-exit polls / 一致的离场声音轮询 | 821 / 821 |

Both tests stopped at the tick limit with R100 running. They used scripted
inputs, positioning, HP edits including EM76 from 2,500 to 1 HP, player
protection, AI holds, 28 room resets, ship setup, forced transition requests,
disabled triggers and mechanical arms, and event and credits skip requests.
The harness skipped six sound requests and one evade effect in R203.
The sound-exit schedule was shared. These comparisons cover game state.
They cannot establish ordinary completion or continuous audio and video.

两次测试都在 R100 运行时达到帧数上限。脚本使用预设输入、定位、血量修改
（含 EM76 从 2,500 降至 1）、玩家保护、限制敌人行动、28 次房间重置、船战
初始设置和强制转场请求，关闭部分触发区域与机械臂，并请求跳过部分过场和
片尾。R203 跳过了 6 次声音请求和 1 次闪避特效。两次使用相同的离场声音轮询
时间表。对比范围限于游戏状态，普通操作通关和连续音画仍待验证。

A separate hidden Windows D3D11 run rendered the retry prompt and the
resumed encounter. Its recorded scheduler state matched the CPU replay
from local tick 719 through 4,972, including the lift input. The comparison
used all recorded fields and 26 shared sound-exit polls. Captures showed
that the tower can obscure the view. The test did not compare pixels.

另一次 Windows D3D11 隐藏窗口实测渲染了续关提示和恢复后的战斗。短路线的
第 719 至 4,972 帧，包含启动升降装置的输入，调度记录的所有字段均与无画面
回放一致。两端共用 26 次离场声音轮询。截图中塔身有时遮挡视野，未做逐像素
比对。

On `62a8d300`, 587 native tests and 12 Windows build targets passed.
The porting skill passed 176 tests.

在 `62a8d300` 上，587 项原生测试和 12 个 Windows 构建目标通过。
移植技能的 176 项测试也已通过。

<a id="tower-exit"></a>
## R700 tower encounter and lift / R700 塔楼战与升降出口

Two CPU replays on `58657f4b` used the original R700 progression. The
player attacked the first tower, fought EM76 after EV7B, attacked the
second tower and pressed Circle at Area 13. The lift took the player into
R702. Both runs continued through R703, R701 and R704, reached the ending,
and entered R100 at tick 64,425. The comparison ends at tick 68,000.
Neither run opened the optional reward chest.

在 `58657f4b` 上，两次无画面回放都按原流程通过 R700。玩家攻击第一座塔，
在 EV7B 过场后击倒首领 EM76，再攻击第二座塔，到 13 号区域按圆圈键乘升降装置
进入 R702。两次回放均经过 R703、R701、R704 和结局，在第 64,425 帧回到 R100，
对比截至第 68,000 帧。这两次都没有开可选的奖励宝箱。

| Check / 检查 | Result per run / 每次结果 |
| --- | --- |
| Matching scheduler, roster and individual enemy records / 一致的调度、敌人列表和单体记录 | 68,000 / 67,351 / 132,024 |
| Room visits and successful interactions / 进房与成功交互 | 81 / 31 |
| Positive-to-zero HP transitions, including repeat visits / 血量归零，含重复进房 | 65 |
| Direct progression flag edits and tower shortcuts / 直接改写进度标记与跳过塔楼战 | 0 / 0 |
| Matched sound-exit polls / 匹配的离场声音轮询 | 808 / 808 |

The harness reduced each tower and EM76 to 1 HP, used scripted input,
positioning, AI holds, player protection and 28 room resets. It also used
ship setup, disabled trigger volumes and mechanical arms, skipped six
EM08 sound requests and requested event and credit skips. The sound-exit
schedule was shared. This comparison covers simulation records only.
Full-health combat, normal progression and continuous Windows picture and
sound still need testing. Separately, 587 native tests, 12 Windows build
targets and 170 porting skill tests passed.

测试脚本把两座塔和首领的血量分别降到 1，使用预设输入、位置调整、敌人行动限制、
玩家保护和 28 次房间重置。测试还调整了船战初始状态，关闭部分触发区域和机械臂，
跳过 6 次 EM08 音效请求，并请求跳过部分过场和片尾。两次回放共用离场声音轮询
时间表。对比仅覆盖逻辑记录。完整血量战斗、正常推进和 Windows 连续画面与声音
仍需验证。另有 587 项原生测试、12 个 Windows 构建目标和 170 项移植技能测试通过。

<a id="native-flags"></a>
## Room progression without direct flag edits / 取消直接改写房间进度标记

Two assisted CPU runs on `bd7a2a14` reached the ending from R200 and returned
to R100. The test harness no longer set progression flags in R204, R303,
R506 or R701. In R701, enemies dropped three cards. The player collected
them, handed them in and used the gate after the room script opened it.
In R204 the script played EV2C and continued through the checkpoint.
The fire object's effects and looping sound were released during teardown.

在 `bd7a2a14` 上，两次无画面辅助回放都从 R200 经过结局回到 R100。测试脚本已取消
R204、R303、R506、R701 四处进度标记写入。R701 的敌人掉落三张卡，玩家拾取并交付后，
房间脚本开门，玩家通过出口。R204 播放 EV2C 后经检查点继续，离场时释放火焰物件的
特效和循环音效。

| Check / 检查 | Result / 结果 |
| --- | --- |
| Matching scheduler and enemy roster records / 一致的调度和敌人记录 | 68,000 and 67,351 |
| Room visits and successful interactions per run / 每次进房和成功交互 | 81 and 31 |
| Positive-to-zero HP transitions per run / 每次血量归零，含重复出现的敌人 | 64 |
| R501 cannon / 炮战 | 15 hits in 17 requests, award 2,500 / 17 次请求，命中 15 次，奖励 2,500 |
| Native checks and Windows targets / 原生检查和 Windows 构建目标 | 587 and 12 |

The first run replayed 610 recorded sound waits and observed 198 more.
The second reproduced all 808 game-visible waits. Device observations
varied. These checks cover neither the rendered frames nor audio output.
Both runs used scripted input, positioning, HP edits, player protection,
AI holds, 28 room resets, disabled triggers and mechanical arms, the R700
shortcut, four event skip requests and a credits skip. Other input timings
can still stop combat. Ordinary play through the campaign remains unverified.

第一次回放复用了 610 条声音等待记录，随后又记录了 198 条。第二次复现了游戏逻辑
看到的全部 808 条等待，音频设备的实际响应有差异。这两次测试均未核对画面或音频输出。
测试仍使用脚本操作、定位、修改血量、玩家保护、限制敌人行动和 28 次房间重置，
禁用了部分触发区及机械臂，绕过 R700 塔楼战，请求跳过 4 次事件和片尾字幕。
其他输入时序下战斗仍可能中断，普通操作下连续通关尚未验证。

<a id="room-flags"></a>
## Four remaining flag edits / 还需改标记的四个房间

Two 58,300-tick CPU replays with private controls on `2ce22169` reached
the ending from R200 and returned to R100. Each recorded 81 room visits
in the same order, 31 successful door or interaction callbacks and 58
positive-to-zero HP transitions. Repeat appearances can contribute multiple
transitions. Audio waits varied, so the tick numbers differed.

两次无画面辅助回放均使用 `2ce22169`，各运行 58,300 帧，从 R200 经过结局回到 R100。
两次都按相同顺序访问房间 81 次，门和交互回调成功 31 次，敌人血量从正数归零 58 次。
同一敌人重复出现可能重复计数。音频等待时长有变化，两次回放的帧号有差异。

| Route check / 路线检查 | Result / 结果 |
| --- | --- |
| Rooms with direct flag writes / 直接改标记 | R204, R303, R506, R701 |
| Flag writes removed since the previous run / 本轮取消改标记 | R203, R400, R408, R504, R603 |
| Enemies marked defeated before entry / 进房前预先标为击败 | 0 |
| R501 cannon / 炮战 | 15 hits in 17 requests, award 2,500 / 17 次开火请求，命中 15 次，奖励 2,500 |
| R600 reinforcements / 增援 | 6 + 4 enemies reduced to 1 HP before attacks / 两波 6 人和 4 人，攻击前调至 1 HP |

R400 now runs the EV40 opening before combat. The R408 test took the exit
to R403 and continued to R404. Its separate area-triggered door event
still needs work. The route used a checkpoint, scripted inputs, positioning,
HP edits, AI holds, 28 room resets, the R700 shortcut, four event skip
requests and a credits skip. Neither test checked graphics or ordinary play.

R400 现在先运行 EV40 登场过场再战斗。R408 测试从出口前往 R403，随后进入 R404。
该房间另有一段进入特定区域后触发的开门事件，仍待补齐。测试使用检查点、脚本输入、
定位、调血、限制敌人行动、28 次房间重置、R700 捷径、4 次事件跳过请求和片尾跳过。
这两次测试均未验证画面或普通操作下的连续通关。

<a id="boss-openings"></a>
## Boss openings and room exits / 首领登场与房间切换

On `8a5ed0d5` with private controls, two 55,000-tick CPU replays ran from the
R200 checkpoint through the ending and back to R100. All 55,000 scheduler records and 106,985 enemy records
matched between runs. Each recorded 31 door
or interaction callbacks and 58 positive-to-zero HP transitions. An actor
can contribute more than one transition. No room rows were marked defeated
before entry.

The test waited for each opening to release the actors, checked that the
opponent was live, then lowered HP to one. Scripted attacks produced the
zero-HP samples. The table gives the shared CPU ticks for these two runs.

在 `8a5ed0d5` 上，两次加入本地测试控制的无画面回放各运行了 55,000 帧，从 R200 检查点
经过结局回到 R100。两次的 55,000 条游戏状态和 106,985 条敌人状态逐条一致。每次记录到 31 次门或交互回调、58 次血量从正数归零。
同一角色可能多次计入，进房前没有预先标记为已击败的敌人。
测试等登场事件释放角色，确认对手已在场后降至 1 点血，再由脚本操作打出最后一击。
下表帧号在两次回放中一致。

| Room / 房间 | Intro / 事件 | HP before edit / 原血量 | 1 HP / 降血帧 | 0 HP / 归零帧 |
| --- | --- | ---: | ---: | ---: |
| R605 | EV6B | 1,660 | 32,158 | 32,210 |
| R703 | EV7A | 4,000 | 37,972 | 38,478 |
| R704 | EV29 | 4,414 | 41,097 | 41,313 |

**Remaining assists.** The script wrote flags in R204, R203, R303, R400,
R408, R506, R504, R603 and R701. It also used player protection, positioning,
timing and HP edits, 28 room resets, a shorter R700 route, four event skip
requests and a credits skip. A room reset, a skip request and a flag write
are counted separately. Other attack timings still expose missing behavior.

**剩余辅助。** 脚本直接修改了 R204、R203、R303、R400、R408、R506、R504、R603、R701
的房间标记。另有玩家保护、定位、时序和血量调整、28 次房间重置、R700 捷径、
4 次事件跳过请求和片尾跳过。重置、跳过请求与改标记分开统计。
换用其他攻击时机仍可能中断。

**Windows graphics.** Separate development builds captured eight scenes per
room. The compared state fields matched their respective CPU runs on every
tick from 709 to 1,764 in R605 and 703 to 3,262 in R704. The first R605
capture set included a black presented frame at 1,678 with a populated
world buffer. A repeat at 1,705 showed the fight. These checks cover the
sampled openings and combat only. Image accuracy throughout the transitions
remains open.

**Windows 画面。** 两个开发版本各抓取了 8 个场景。R605 的第 709 至 1,764 帧、
R704 的第 703 至 3,262 帧，受检状态均与各自的无画面回放逐帧一致。
R605 首轮第 1,678 帧的场景缓冲区有内容，最终画面全黑，复测第 1,705 帧可见战斗。
这两组检查只覆盖登场和战斗开头，转场画面是否与原版一致仍待核对。

<a id="reinforcements"></a>
## Ship guards and both reinforcement waves / 甲板守卫与两波增援

Three 52,000-tick assisted CPU runs went from R200 through the ending
and back to R100. One used the code at `afa6579a` with private test controls.
The other two used development builds based on `5cd1aa17` and `c991f50a`
with additional combat changes. Each recorded 31 door or interaction
callbacks and 57 positive-to-zero HP transitions. One opponent can
contribute several transitions across visits.

* The cannon scored 15 hits from 18 fire requests and awarded 2,500 GOLD.
  All four guards then reached zero HP in combat.
* R600 recorded six opponents in the first wave and four in the second.
  Each had adjacent positive and zero HP samples for the same actor in
  one visit. The tests used no forced clear in either encounter.
* A separate Windows run matched the CPU state for 429 consecutive ticks
  (729–1157). Eight captured scenes show the item notice, drops and the
  second wave. The comparison covers recorded gameplay fields. The
  pictures were inspected separately.

The long runs used a checkpoint, scripted inputs and positioning, ship
and lever setup, player protection, enemy HP changes, held AI actions,
28 room resets, 15 room flag writes, three suppressed transformations and
timing controls. They recorded no pre-defeated placement rows, direct
door jumps or replacement room modules. An alternate timing stopped on
an opponent changing actions in R702. Full graphics playback and ordinary progression
remain open.

三次 52,000 帧的辅助回放都从 R200 经过结局回到 R100。一次使用 `afa6579a` 加本地测试控制，
另两次使用基于 `5cd1aa17` 和 `c991f50a` 的战斗开发版。每次都记录到 31 次开门或
互动回调、57 次血量从正数降到零。重复进房可能多次统计同一名敌人。

* 炮战发出 18 次开火请求，命中 15 次，获得 2500 GOLD。随后 4 名守卫在战斗中耗尽血量。
* R600 第一波 6 人，第二波 4 人。10 名敌人在同一次进房内都有各自连续两帧的扣血归零
  记录。这两场战斗均未使用强制清敌。
* 单独的 Windows 测试在第 729 至 1157 帧连续 429 帧与 CPU 的已记录游戏状态一致。
  另行检查了 8 个场景画面，确认了物品提示、掉落物和第二波增援。

长测使用检查点、脚本输入和定位、船与拉杆设置、玩家保护、敌人降血、限制敌人行动、
28 次房间重置、15 次房间标记修改、3 次抑制变身和时序控制。未预设敌人已被击败，
也没有直接跳门或替换房间脚本。另一种时序在 R702 的敌人切换动作受击时中断。
完整画面回放和普通操作连续通关仍待验证。

<a id="cannon"></a>
## Cannon results and the R803 fight / 炮战结算与 R803 三人战

Two 48,000-tick CPU replays at `9e9bf623` ran from R200 through the
ending and back to R100. They used different combat inputs at R803.
Each recorded 30 successful door or interaction callbacks, no direct door
jumps, no replacement room scripts and no enemy rows marked dead in
advance. Both recorded 43 positive-to-zero HP transitions. Repeated
enemies can contribute more than once.

In each run, a controller script sent 18 fire requests. Original projectiles
scored 15 hits and the game awarded 2,500 GOLD. The tests set up the ship
and lever, then forced the four guards out after the battle. At R803 they
reduced three live opponents to 1 HP. Hits and death processing ran for
all three. Neither replay forced that encounter to end.

The runs also used positioning, player protection, HP reductions for the
12 R702 enemies, a reinforcement clear in R600, 15 room flag writes,
28 resets and three controls to suppress random transformations. They
replayed 529 audio exit observations through the approach to R702.

Separate muted Windows captures on development builds showed the
cannon tally and cutscene, with matching CPU state at ticks 725–3352,
and the R803 encounter at ticks 709–1289. The R803 capture ends before
unloading. A longer Windows run at `9e9bf623` rendered through the cannon
cutscene and stopped during a fade at tick 4146 (`0015C928`). After restoring
depth for the middle-boss panel, the follow-up Windows build matched
the CPU from tick 725 through tick 4632 and presented all eight captures.
That graphics test still forced the four guards out.
These runs do not establish continuous Windows play through the game.

在 `9e9bf623` 上，两条从 R200 开始的无画面辅助回放各运行 48,000 帧，
经过结局返回 R100。两条路线在 R803 采用不同的战斗输入，各完成 30 次门和机关回调，
没有直接跳门、替换房间脚本或提前标记敌人死亡。各记录到 43 次血量从正数降至零，
同一名敌人可能重复计入。

两条路线都通过控制器脚本发出 18 次开火指令，原弹道命中 15 次，结算 2500 GOLD。
测试设置了船和拉杆状态，在炮战后强制清掉四名守卫。R803 的三名敌人登场后被降到
1 血，随后通过命中和死亡流程结束战斗，未在该房间强制清敌。

其他辅助包括定位、玩家保护、给 R702 的 12 名敌人降血、清掉 R600 增援、
改写 15 次房间标记、重置 28 次房间状态和 3 次抑制随机变身。进入 R702 前，
两次回放均匹配了 529 条音频退出时序记录。

单独的 Windows 静音测试已显示炮战结算、过场和 R803 三人战。炮战第 725–3352 帧、
三人战第 709–1289 帧的状态与各自的无画面对照一致。三人战截图测试在卸载房间前结束。
在 `9e9bf623` 上延长炮战回放后，画面在过场后的第 4146 帧淡出时停下
（`0015C928`）。补齐小头目血条的绘制深度后，后续 Windows 构建从第 725 帧到
第 4632 帧与无画面对照一致，8 个截图点都通过。这条图形测试仍强制清除了四名守卫。
完整 Windows 连续通关仍待验证。

<a id="cannon-previous"></a>
## R501 cannon and assisted campaign / R501 炮战与辅助通关测试

The R200 replay at `697ecf3b` ran through the ending and returned to R100
in 45,900 ticks. The route used the original R501 script, including the
ship battle, events 5A and 5B and the exit to R503. All 30 door and
interaction callbacks returned successfully. The trace recorded zero
direct door jumps, substitute room scripts or placement rows marked
defeated in advance. It recorded 40 positive-to-zero enemy HP transitions.
A repeated enemy can contribute more than once.

This CPU run used 15 projectile placements, 15 room flag writes and 28
room resets. It also used scripted input and positioning, player protection,
enemy HP edits, timing and encounter controls, forced clears in R501 and
R803 and a reinforcement clear in R600. All 12 R702 opponents had their
HP reduced during play. Ordinary play through the campaign remains unverified.

A separate R501 checkpoint test aimed by computing stick and fire inputs.
The game handled trajectories, collision and scoring. The trace recorded
17 fire requests, 15 hits and a 2,500-point win. The test set up the ship
and lever, then cleared four enemies after the win and reached R602 by
tick 8,400. It kept the game's firing interval and projectile positions.

The full checks on `697ecf3b` passed for 564 native tests, 23 optional
tests and 11 Windows build targets. A Windows run then exposed an error
when the reticle scale crossed zero. Revision `8c4597b2` keeps the texture
coordinates attached to their corners as the reticle flips. Three focused
tests passed. A muted Windows capture showed all 15 hits on the counter.
A longer run stopped at tick 2,878 on a result message (`002AEAD0`).

在 `697ecf3b` 版本中，从 R200 开始的辅助回放运行了 45,900 帧，经过结局回到 R100。
R501 已执行原房间脚本，包括炮战、5A 和 5B 两段过场，以及通往 R503 的出口。
30 次门和机关回调全部成功，没有直接跳门、替换房间脚本或预先标记敌人已死。
日志记录到 40 次敌人血量从正数降至零，同一名敌人可能被重复统计。

这次无画面测试移动了 15 次炮弹，改写了 15 次房间标记，重置了 28 次房间状态。
测试还用了脚本输入、定位、玩家保护、敌人血量修改、时序和战斗控制，
在 R501 和 R803 强制清敌，并清掉 R600 增援。R702 的 12 名敌人都在出场后被降血。
普通操作连续通关仍待验证。

单独从 R501 检查点测试时，工具只通过计算摇杆和开火输入来瞄准。
原程序按原射速计算弹道、碰撞与得分。17 次开火指令带来 15 次命中，判胜并结算 2,500 分。
这次测试设置了船和拉杆状态，胜利后强制清掉四名敌人，到第 8,400 帧已进入 R602。

`697ecf3b` 通过了 564 项常规测试、23 项可选测试和 11 个 Windows 构建目标。
Windows 测试随后发现准星缩放经过零点时会报错。`8c4597b2` 修复了翻转时的纹理坐标，
通过了 3 项专项测试。Windows 静音测试画面已显示第 15 次命中，继续运行到
第 2,878 帧时停在结算文字读取处（`002AEAD0`）。

<a id="room-exits"></a>
## R505 hazards and stage six exits / R505 机关与第六关出口

At `a6ba5ea3`, the assisted CPU replay from R200 ran the R505 electric
chamber script and used its original exit. The replay reached the ending
and returned to R100 within 39,490 ticks. It recorded 45 positive-to-zero
enemy HP transitions and 30 successful scripted door callbacks. Four were
direct jumps at R405, R600, R603 and R605. Only R501 still used a substitute
room script. The harness also wrote room flags 14 times.

A second replay used the R600 gate, the R603 exit event and the R605 exit
in one run. It had one direct jump at R405 and the R501 substitution.
It wrote room flags nine times and separately marked the R600 reinforcements
cleared. It stopped in R702 at `0020A178` on tick 26,572. In two shorter
runs from R603 with different attack timings, the EM11 encounter and the
route through R604 both reached R602. A separate R405 revisit used a story
flag and reached R409.

These CPU runs used test controls for health, input, positioning, selected
fights and timing. Some exits occurred with live enemies. A callback may
only display a message. HP changes can include repeated enemies. No new
Windows graphics capture or ordinary campaign clear is claimed here.
All 563 regular and 23 optional tests passed. All 11 Windows targets built.

在 `a6ba5ea3` 上，从 R200 出发的无画面辅助回放运行了 R505 电击机关脚本，
使用原出口，在 39,490 帧内经过结局并返回 R100。共记录到 45 次敌人生命值从正数降为零，
30 次脚本触发的门回调都成功了。其中 R405、R600、R603 和 R605 使用了直接跳转。
仅 R501 仍替换了房间脚本，测试工具还写入了 14 次房间标记。

第二条路线把 R600 大门、R603 出口事件和 R605 出口串了起来，仅在 R405 直接跳转，
仍替换了 R501 的脚本。这条路线写入了 9 次房间标记，另外预设了 R600 增援战完成，
第 26,572 帧停在 R702 的 `0020A178`。从 R603 开始的两次短回放使用不同攻击时机，
都经过 EM11 战斗和 R604 抵达 R602。另一次 R405 重访测试预设剧情标记后进入 R409。

这些回放使用了血量、输入、定位、战斗选择和时序辅助。部分房间离开时仍有敌人存活，
门回调可能只显示消息，生命值归零次数也可能包含重复敌人。此次未重新验证 Windows
画面，普通操作连续通关仍待验证。563 项常规测试和 23 项可选测试全部通过，
11 个 Windows 目标均构建成功。

<a id="gondola"></a>
## Gondola and final arena / 缆车与最终战

On `a789bf25`, two assisted CPU replays from R702 reached the ending
and returned to R100 within 15,020 ticks. They used different R802 attack
timings. Each recorded 34 positive-to-zero enemy HP transitions, eight
successful scripted callbacks, zero indexed shortcuts and zero pre-marked
defeats. The eight fighters in the opening R802 encounter are included.

The R800 gondola used its event callback, a six-part platform, the mounted
player, the room's mono ADX sound, 60 updates and a further 30 during the
fade. The R021 results menu selected R806 from the cleared-stage flags.
A separate muted Windows test placed the player in the boarding zone.
Eight images cover the lift. All recorded state fields matched the CPU
replay for 173 consecutive ticks before room unload. The CPU continued
through the results menu to R806.

A longer CPU replay from R200 reached R100 in a 39,490-tick test. It
recorded 45 enemy HP transitions to zero, with five direct jumps
(R405, R505, R600, R603, R605) and two replaced room scripts (R501,
R505). Both routes used scripted positions, timing, HP changes, selected
encounters and input assistance. Ordinary continuous play remains unverified.
All 563 standard and 23 optional checks passed. All 11 Windows targets built.

在 `a789bf25` 上，两次从 R702 开始的无画面辅助回放采用不同的 R802 攻击时机，
都在 15,020 帧内经过结局并返回 R100。每次记录到 34 次敌人生命值从正数降为零，
包括 R802 开场的八名敌人。8 次脚本触发的回调全部成功，没有直接跳转或预置击倒标记。

R800 缆车回调让玩家随六个场景部件移动，播放房间的单声道 ADX 音效。
先移动 60 帧，淡出时再移动 30 帧。R021 结算菜单按通关标志进入 R806。
另一次静音 Windows 测试将玩家放入登车区，采集了 8 张画面。房间卸载前，
连续 173 帧的全部记录字段与无画面回放一致，后者继续经过结算菜单抵达 R806。

从 R200 开始的长回放在 39,490 帧内回到 R100，记录到 45 次敌人生命值归零。
R405、R505、R600、R603、R605 共用了 5 次直接跳转，R501 和 R505 替换了房间脚本。
两条路线都使用了定位、时序调整、血量修改、战斗选择和输入辅助。普通操作连续通关仍待验证。
563 项常规检查和 23 项可选检查通过，11 个 Windows 目标全部构建成功。

<a id="stage-eight-rooms"></a>
## 2026-12-22 · R802 and R803 fights / 第八关两场战斗

On `ab8c0ded`, 563 standard tests and 23 optional tests passed. All 11
Windows targets built. A fresh profile replayed the opening fight with
recorded input. All 14 captures matched the previous build byte for byte.

**Room tests.** Two private checkpoints used player protection, automatic
positioning, 1 HP enemies and recorded attacks. In both rooms the game
registered HP changes and the script requested the ordinary door callback.
Neither run marked enemy placements dead in advance. Each Windows run
captured eight frames and matched every recorded CPU state field up to
the start of room unload. Only the CPU runs continued into R800.

| Room | Enemies reaching zero HP | Matched ticks | Accepted door request, room tick |
| --- | --- | --- | --- |
| R802 | 8 | 731–1011 | 250 |
| R803 | 3 | 709–1289 | 550 |

R803 refused a separate request at room tick 213 even after the three HP
changes. The renderer now draws the hit sprites in their original order
after the cover strip, preserving the texture sampler and depth buffer.

**R805 retry.** With HP locked, 14 damage events left the player at
100 HP. With protection disabled and 1 HP, the first lethal hit landed on
tick 1045. The player returned to R805 with 100 HP and one continue used
on tick 1503. This test continued through tick 2300.

**Route limits.** The 14,300-tick R702 CPU replay reached R100. It recorded
26 enemy HP transitions to zero, no premarked placements and two direct
jumps, from R804 and R800. Eight enemies remained alive at the R802 exit.
Other attack timings still reach unfinished branches. The single-room
checks do not establish an uninterrupted playthrough.

在 `ab8c0ded` 上，563 项常规测试和 23 项可选测试通过，11 个 Windows 目标
构建成功。用全新存档和录制的手柄输入重跑开场战斗，14 份画面文件与上一版逐字节一致。

**房间测试。** 两次测试分别从 R802 和 R803 开始，开启玩家锁血、自动定位，
将敌人降至 1 HP 并输入攻击。游戏实际结算了八名和三名敌人的伤害，
没有预先标记敌人死亡。每场各截取 8 帧，Windows 版与无画面版连续
281 帧、581 帧的全部记录字段一致。图形测试止于房间卸载前，无画面版
继续通过原房门回到 R800。R803 的三名敌人生命值归零后，在房间第 213 帧
尝试开门仍遭拒绝，第 550 帧开门成功。

**受击与续关。** R805 锁血测试中，14 次伤害结算后玩家仍有 100 HP。
关闭保护并把玩家降至 1 HP 后，第 1045 帧受击死亡，第 1503 帧消耗一次续关
并恢复至 100 HP，测试继续到第 2300 帧。

**长路线。** 从 R702 开始的无画面回放跑到第 14,300 帧时已回到 R100，
记录到 26 次敌人血量归零，没有预先标记敌人死亡。R804 和 R800 各用了一次
直接跳转，离开 R802 时仍有八名活敌人。其他出招时机还会触发未补齐的路径，
普通操作连续通关仍待验证。

<a id="trio-door"></a>
## 2026-12-22 · R805 trio and door / R805 三人战与房门

On `dd28227d`, 562 standard and 23 optional tests passed. All 11 Windows
targets built. A fresh profile reproduced the opening fight with recorded
input. All 14 capture files matched the previous run byte for byte.

**R805.** A private test moved the protected player between the three
opponents, lowered each target to 1 HP and supplied attack input. The game
registered the hits. HP fell to zero on ticks 1000, 1001 and 1002. The
script requested the normal door callback in two runs. At room tick 486
the door still refused entry. At 548 it opened and the CPU run entered
R800. Eight Windows captures cover the encounter. All recorded fields
matched the CPU replay for ticks 705–1283, ending before room unload.

**Retry.** With protection off and the player at 1 HP, a hit led to
a restart in R805 with 100 HP and one continue. This build stopped at
`00213710` on tick 1506, just after control returned.

**Route limits.** A separate 14,300-tick CPU replay from R702 reached
R100 with 23 observed enemy HP transitions to zero. No enemy placements
were marked dead in advance. The R701 sample included nine distinct
actors from 23 placement rows. Of eight scripted exits, three selected a
destination directly. Eight opponents still had HP in R802 and three in
R803. This route used health, positioning, timing, random state and wave
controls. Ordinary play through the campaign remains unverified.

`dd28227d` 通过 562 项常规测试和 23 项选测，11 个 Windows 目标构建成功。
使用新档和录制输入复跑开场战斗，14 份画面文件与上次逐字节一致。

**R805 三人战。** 测试脚本锁住玩家血量，依次将玩家移动到三名对手身边，
把目标降到 1 HP 并输入攻击。游戏判定命中，三名敌人在第 1000、1001、
1002 帧先后归零。两次测试都调用原开门流程，房间第 486 帧仍拒绝开门，
第 548 帧放行，无画面回放随后进入 R800。Windows 版共截取 8 个画面，
第 705 至 1283 帧的全部记录字段与无画面回放一致，图形测试止于卸载房间前。

**战败续关。** 关闭锁血并把玩家降至 1 HP 后，玩家受击死亡，续关计数加一，
在原房间恢复到 100 HP。该版本在恢复控制后的第 1506 帧停于 `00213710`。

**测试范围。** 从 R702 出发的另一趟无画面回放运行 14,300 帧后抵达 R100，
共记录到 23 次敌人血量归零。没有预先把敌人标为死亡。R701 有 23 条配置，
实际采样到 9 名不同角色。脚本触发 8 次出口，其中 3 次直接选择目的地。
离开 R802 时仍有 8 名敌人存活，R803 还有 3 名。回放使用了血量、位置、
时序、随机状态和出敌控制。普通操作连续通关仍待验证。

<a id="three-cards"></a>
## 2026-12-22 · Three cards and a retry / 三卡门与死亡重试

On `61273a9b`, 562 standard tests and 23 optional tests passed. All 11
Windows targets built. A fresh profile and recorded input reproduced the
opening victory. All 14 opening captures matched the preceding run.

In a separate assisted Windows test, three enemies in R701 dropped cards.
Pickup increased the inventory from zero to three. Circle spent all three
and cleared the red seal. Pressing Circle again started the exit fade.
The graphics test matched every recorded state field against the CPU
reference for 1,193 ticks and stopped during the fade. The CPU run entered
R704. A separate test let the player take a lethal hit in R701 and confirmed
a retry from zero HP to 100 HP in a new room instance.

The longer CPU run started at an R200 checkpoint. Over 39,490 ticks it
recorded 30 door callbacks and 31 enemy HP transitions from positive to
zero, including all 12 R702 enemies and the R703, R704 and R804 bosses.
It reached the ending and returned to R100. The test premarked 20 R701
placement rows to isolate the three card carriers. Other assists included
player protection, reduced enemy HP, automatic positioning, input and RNG
adjustments, delayed transformations, a shortened voice wait and scripted
exits. Other timings can still stop in R702 when an enemy falls into
another. Normal continuous play remains unverified.

`61273a9b` 通过 562 项常规测试和 23 项可选测试，11 个 Windows 目标
构建成功。使用新档和录制的按键再次打赢开场战斗，14 份画面采样与上次一致。

另一次 Windows 辅助测试中，R701 的三名敌人分别掉卡。拾取后背包从零张
增加到三张，按圆圈交卡，红色封印消失，再按一次开始淡出。图形测试在
淡出时结束，连续 1,193 帧的全部已记录状态字段与无画面回放一致。
无画面回放继续进入 R704。另一次测试让主角在 R701 受致命伤，确认重试
后重新加载房间，生命值从零恢复到 100。

从 R200 检查点出发的长回放共 39,490 帧，记录到 30 次门回调和 31 次敌人
生命值由正数降至零，包括 R702 全部 12 名敌人和 R703、R704、R804 三名
首领。经过结局后回到 R100。为单独测试三名持卡者，R701 的其他 20 行敌人
配置预先标记为已击倒。辅助还包括锁血、降低敌人血量、自动靠近、调整输入
和随机数状态、推迟变身、缩短语音等待和脚本开门。换一组时序，R702 的敌人
倒地撞到同伴时仍可能中断。普通操作连续通关仍待验证。

<a id="arena-twelve"></a>
## 2026-12-22 · All twelve arena enemies / 竞技场连续击倒十二人

Revision `50dde9c4` passed 562 standard and 23 optional tests. All 11 Windows
targets built. Recorded controller input defeated both opening opponents in
a muted Windows run. Its 14 captures matched the previous opening check.

A separate CPU replay started at an R200 checkpoint. It recorded 30 door
callbacks and 28 positive-to-zero HP transitions over 37,690 ticks. All
12 R702 enemies entered alive. This time the first wave fought as well.
R703, R704 and R804 bosses took hits and reached zero HP in the same run.
The route continued through R806, R801, R023, R022 and R020, then returned
to active play in R100.

No enemy rows were marked dead in advance on this route. Scripted exits
still skipped encounters. Other assists included player HP lock, 1 HP
targets, automatic positioning, random state restores, transformation
delays, a one-tick adjustment to the R702 clock and a retimed neutral input
poll. Alternate timings still stop on a grab (`00129718`) or a collision
between enemies (`0020A178`). A shorter CPU replay from R702 repeated the
12 defeats and the three boss fights with 46 premarked rows elsewhere.
Neither replay tests continuous play with graphics and ordinary inputs.

版本 `50dde9c4` 通过 562 项常规测试和 23 项可选测试，11 个 Windows 目标
构建成功。静音运行 Windows 版时，录制的手柄输入击倒了开场两名敌人，
14 张抓图与上次开场测试逐字节一致。

另一次无画面测试从 R200 检查点开始。37,690 帧内记录到 30 次门回调和
28 次敌人血量由正数降至零。R702 从第一波开始，12 名敌人全部活着登场，
随后被击倒。同一轮还击倒了 R703、R704、R804 三名首领，经过 R806、
R801、R023、R022、R020，回到 R100 的可操作状态。

这条路线没有预先标记敌人死亡，但脚本开门仍跳过了部分战斗。测试还使用
玩家锁血、敌人一血、自动贴近、恢复随机数状态和推迟变身等辅助，在进入
R702 时将计时调快一帧，并调整了一次无按键输入的采样时机。其他时序仍
可能停在抓技 `00129718` 或敌人互撞 `0020A178`。从 R702 出发的短路线也
击倒了这 12 人和三名首领，其他房间预先标记了 46 行敌人。两次均未验证
正常操作下的全程画面和通关。

<a id="arena-nine"></a>
## 2026-12-22 · Nine arena defeats / 竞技场连续击倒九人

Revision `902c19fb` passed 562 standard tests and 23 optional tests. All
11 Windows targets built. In the muted Windows opening test, recorded
controller input defeated both opponents. All 14 captured images matched
the previous opening check byte for byte.

Three separate CPU tests used private checkpoint controls. They locked
player HP, reduced enemy HP, repositioned the player and restored selected
random states. Each skipped R702's first three enemies. The tests did
not present graphics.

- The longer route recorded 22 door callbacks and 20 changes from positive
  HP to zero on consecutive ticks. In R702, placements 3 through 11 all
  took damage and retired without scripted death flags. The last opponent
  appeared after the voice cue. Attacks resumed when the camera returned
  control. The route stopped at the R703 hit sound call `002CE588`.
- Another run repeated those nine defeats and defeated the R703 boss.
  It reached the R704 fight and stopped on contact at `0020A178`.
- A separate route defeated placements 3 through 5, forced retirement of
  6 through 11, then took the R703, R704 and R804 bosses to zero HP with
  attacks. It reached R800 at the 4,750-tick limit.

No run here demonstrates ordinary play from the first wave to the ending.
The older ending and save results below refer to their own builds.

版本 `902c19fb` 通过了 562 项常规测试和 23 项可选测试，11 个 Windows
目标均构建成功。Windows 静音测试中，录制的手柄输入击败了开场两名敌人，
14 张画面与上次开场测试逐字节一致。

以下三次测试独立运行，均从私有检查点开始，不显示画面。测试锁定玩家生命、
降低敌人生命、调整玩家位置，并恢复部分随机数状态。三次均跳过 R702 的
第一波三名敌人。

- 较长的一次记录到 22 次门回调和 20 次连续帧生命值从正数降至零。
  R702 编号 3 至 11 的敌人均受击并正常退场，未写入脚本死亡标记。
  最后一名敌人在语音结束后登场，镜头交还控制权后接受攻击。
  流程停在 R703 的命中音效调用 `002CE588`。
- 另一次连续击倒这 9 人后，又击败了 R703 首领。进入 R704 后，
  在命中处理 `0020A178` 处停止。
- 第三次击倒编号 3 至 5 的敌人，强制退场编号 6 至 11，随后通过攻击将
  R703、R704、R804 三名首领打至零血。到第 4,750 帧时已进入 R800。

以上记录尚不能证明从第一波开始可以正常操作通关。下文结局和存档记录
各自对应当时的构建。

<a id="arena-waves"></a>
## 2026-12-22 · Three boss fights and the R702 arena / 三场首领战和 R702 竞技场

Revision `41191637` passed 562 standard tests, 23 optional tests and 11
Windows build checks. The muted Windows QA build started with a fresh
profile and recorded controller input. Both opening enemies fell by scene
frame 3,315. The game presented another 4,350 scene frames in R100 and
the player finished with 98 HP.

A separate CPU replay started from an R200 checkpoint. It restored the
random state for each boss, locked player HP and reduced each boss to 1 HP.
Attack inputs brought all three to zero. This removed the earlier forced
result in R704. Two shorter runs with different starting distances in R703
also reached R800 after all three knockouts.

| Room / 房间 | HP before test adjustment / 调整前生命 | Zero HP tick / 归零帧 |
| --- | ---: | ---: |
| R703 | 4,000 | 25,749 |
| R704 | 4,381 | 26,555 |
| R804 | 2,716 | 27,690 |

All 30 door callbacks succeeded. After the ending the long replay returned
to active R100 at tick 35,755 with 100 HP. At tick 37,690 the player had
55 HP. The replay used positioning, warps, event and gate shortcuts, a
scripted exit after R804 and shortened audio, effects and credits.
Full-health fights and ordinary progression remain unverified.

R702 started with no placement rows marked dead. The test suspended
and marked all 12 arena opponents dead as their groups arrived.
A separate combat test lowered the second group to 1 HP each. Two enemies
reached zero at tick 1,250 and the third at 1,304. Wall impact processing
stopped at `002722A0` before retirement. Another R703 attack reached the
split effect and stopped at clone creation (`00260890`).

### 中文记录

版本 `41191637` 通过了 562 项常规测试、23 项可选测试和 11 项 Windows 构建检查。
静音的 Windows 测试程序用新档回放手柄输入。开场两名敌人到第 3,315 个场景帧
都已倒下，随后在 R100 又呈现了 4,350 帧，玩家剩余 98 血。

上表来自另一趟从 R200 检查点开始的无画面回放。测试锁定玩家生命，
在每场首领战前恢复随机数状态，把首领降到 1 血，再用攻击将其打到零。
这次去掉了此前 R704 的强制判胜。两个短回放在 R703 使用不同的起始距离，
也都在三名首领归零后到达 R800。

长回放的 30 次门事件均收到回调，没有拒绝或漏回。结局后第 35,755 帧回到可操作的
R100，玩家有 100 血，到第 37,690 帧剩 55 血。测试使用了定位、跳房、事件和门禁
捷径，R804 击倒后由脚本引导离场，部分声音、特效和片尾被缩短。满血首领战和
全程普通操作仍待验证。

进入 R702 时没有预先标记敌人死亡。敌人分批出现后，脚本暂停了全部 12 名对手
并设置死亡标记。另一次单独验证第二波的测试把三名敌人降到 1 血，前两名在
第 1,250 帧被打到零，第三名在第 1,304 帧归零，随后在撞墙处理 `002722A0`
停下，尚未验证自然退场。R703 的另一种出招已播到分身特效，在创建分身
`00260890` 时停下。

<a id="boss-retirement"></a>
## 2026-12-22 · Boss retirement / 首领退场

Revision `e2b302e0` passed 561 standard tests, 23 optional tests and all 11
Windows build checks. The muted Windows QA build loaded a fresh profile and
played recorded controller input. Both enemies in the opening fight were down
by scene frame 3,315. The run continued for 4,350 frames and ended with 98 HP.

The CPU replay below ran without rendering from a private R200 checkpoint.
It required one forced boss result, down from two on the previous route.

| Room / 房间 | Test setup / 测试设置 | Observation / 结果 |
| --- | --- | --- |
| R703 | 4,000 → 1 HP at tick 25,120 / 第 25,120 帧调血 | 0 HP at 25,401 after attack input, R701 active at 25,637 / 出拳后第 25,401 帧归零，第 25,637 帧进入 R701 |
| R704 | Forced result after 3 frames / 3 帧后强制结算 | Boss suspended at 4,382 HP / 暂停时首领还剩 4,382 点生命 |
| R804 | 2,714 → 1 HP at tick 26,572 / 第 26,572 帧调血 | 0 HP at 26,842, scripted exit / 第 26,842 帧归零，使用脚本切房 |

All 30 door callbacks succeeded. After the ending the player returned to
active R100 on tick 34,970 with 100 HP. Idle playback ended at tick 37,690
with zero HP. Assists included positioning, health and attack changes, room
jumps, bypassing the R702 trigger and shortcuts for events, effects, audio and
credits. R804 used a player HP lock. Two separate tests there reached zero boss
HP at ticks 1,046 and 1,054. One used
scripted exits after a wall impact and the other remained in the room.
A different R703 attack pattern stopped at `00245A18`. Full-health boss fights
and continuous presented play remain open.

The motion code now checks actor size before reading the enemy mirror flag.
A regression test places a short actor next to an inaccessible memory page.

版本 `e2b302e0` 通过了 561 项常规测试、23 项可选测试和 11 个 Windows 构建检查。
静音的 Windows 测试版从空白存档启动，使用录制的手柄输入。开场两名敌人在
第 3,315 个场景帧时均已倒下，继续运行 4,350 帧后玩家剩 98 点生命。

上表的长流程从 R200 检查点开始，关闭了画面显示。强制结算的首领战从上次的两场
减为一场。30 次开门回调均成功。经过结局后，第 34,970 帧回到可操作的 R100，
此时玩家有 100 点生命，待机至第 37,690 帧时生命归零。测试使用了定位、调血、
攻击控制和跳房，绕过 R702 战斗触发区，并简化了部分事件、特效、声音和片尾流程。
R804 启用了玩家锁血。两次独立测试分别于第 1,046 帧和第 1,054 帧将首领生命打到零。
一次在撞墙倒地后用脚本切房，另一次留在原房间。
另一种 R703 出招顺序仍会在 `00245A18` 停止。满血首领战和全程有画面的普通操作仍待验证。

动作代码现在会先核对物件大小，再读取敌人的镜像标记。新增回归测试把较小的物件放在
不可访问的内存页前，确保越界读取能被发现。

<a id="combat-retries"></a>
## 2026-12-22 · Combat and retries / 战斗与重试

Revision `55cc3af9` passed 559 standard tests, 23 optional tests and all
11 Windows build checks. With a fresh profile and recorded controller input,
the muted Windows QA build rendered the R100 opening fight, defeated both
enemies by scene frame 3,315 and continued for 4,350 frames. The player
finished this test with 98 HP.

Separate CPU tests locked player HP to observe repeated hits, then reduced it
to 1 before a hit to exercise death and retry. A retry counts only after a
same-room reload with a new enemy instance and restored player HP.

| Room / 房间 | Hits with HP locked / 锁血命中 | HP fell to zero / 生命归零 | Completed retries / 完整重试 |
| --- | ---: | ---: | ---: |
| R703 | 17 | 4 | 4 |
| R804 | 6 | 3 | 2 |

The assisted CPU route from R200 no longer marks enemies defeated before room
entry. It still skips the R702 trigger, suspends live bosses in R703 and R704
after three frames and forces their results at 4,000 and 4,359 HP. It leaves
R804 early. The 30 door callbacks succeeded. The run passed the ending and
returned to active R100 at tick 33,907 with 100 HP. After idling, the player
had 0 HP at tick 37,690. This route uses positioning, HP and attack controls,
room and event skips, and shortcuts for audio, effects and credits. Ordinary
continuous play, rendering and sound across the full game remain unverified.

版本 `55cc3af9` 通过 559 项常规测试、23 项可选测试和 11 项 Windows 构建检查。
静音的 Windows 测试版从空白存档开始，按录制的手柄输入完成 R100 开场战斗。
第 3,315 个场景帧时两名敌人均已倒下，之后又运行了 4,350 帧，玩家剩 98 点生命。

上表来自独立的无画面测试。先锁定玩家生命观察连续受击，再在命中前调到 1 点以触发死亡。
只有原房间重新加载、敌人实例更新且玩家恢复生命才计作完整重试。

从 R200 开始的辅助路线已去掉全部进房前的预设击败。途中仍绕过了 R702 战斗触发区，
并在 R703、R704 各运行三帧后暂停仍存活的首领，强制结算。两名首领分别剩 4,000 和
4,359 点生命。R804 提前切房。30 次门回调均成功，经过结局后于第 33,907 帧返回
R100，此时玩家有 100 点生命，待机至第 37,690 帧时生命归零。这趟回放使用定位、调血、
攻击控制、切房和跳事件，也简化了部分声音、特效和片尾流程。全程普通操作、画面和声音仍待验证。

<a id="opening-and-route"></a>
## 2026-12-22 · Opening fight and assisted route / 开场战斗与辅助回放

Revision `327a62fd` passed 556 standard tests, 23 optional tests and
verification of all 11 Windows build targets.

* The hidden, muted Windows QA build loaded a fresh profile and replayed
  controller input. It drew 7,665 scene frames in R100. Both opening enemies
  were down by frame 3,315. The player had 98 HP after 4,350 more frames.
* The separate CPU run started at an R200 checkpoint. It reached the ending,
  returned to active R100 at tick 33,996 with 100 HP and cleaned up after
  37,690 ticks. The player had zero HP after idling at the cap.
* Three placements were marked defeated in advance, one each in R703, R704
  and R804. Previously there were 18. The log showed five distinct enemy
  stamps in R407, two in R506, five in R603, one in R605, six in R608 and
  three in R803. R702 still had no enemy updates. A stamp indicates activity,
  which by itself cannot establish a combat victory.
* The CPU route used HP and attack controls, scripted positioning, direct
  room jumps, event and gate skips, and selected sound, effect and ending
  shortcuts. All 30 door callbacks returned success. Full gameplay with
  ordinary controls, graphics and sound remains unverified.
* Focused tests covered 14 first moves and 42 altered inputs, the R605
  companion's first 32 follow updates, an independent R703 enemy entry
  and nine live enemy audio owners across R506 and R603.

版本 `327a62fd` 通过 556 项常规测试、23 项可选测试和全部 11 个 Windows 构建目标的验证。

* Windows 图形测试使用隐藏窗口、静音、空白存档和录制的手柄输入，在 R100
  渲染了 7,665 个场景帧。第 3,315 帧时已击败两名开场敌人。再过 4,350 帧，玩家有 98 点生命。
* 无画面回放从 R200 检查点出发，到达结局后在第 33,996 帧返回 R100，玩家生命为 100。
  继续待机到第 37,690 帧时生命为零，退出时完成资源清理。
* 提前标记击败的配置从 18 条减至 3 条，分别位于 R703、R704 和 R804。
  R407、R506、R603、R605、R608 和 R803 各观察到 5、2、5、1、6、3 个敌人编号更新。
  R702 仍未触发战斗。这些记录只能确认敌人活动，无法据此判定战斗胜利。
* 辅助回放使用调血、攻击控制、定位、直接切房、开门与事件跳过，并简化了部分声音、
  特效和结局流程。30 次门回调均返回成功。普通操作、连续画面和声音仍待全程验证。
* 专项覆盖 14 个敌人的首次动作和 42 项错误输入、R605 关联物件的前 32 帧跟随、
  R703 独立入场，以及 R506 和 R603 共 9 个敌人的声音资源绑定。

<a id="six-rooms"></a>
## 2026-12-22 · Enemy entry and combat / 敌人入场与战斗

Revision `f576f74c` passed 555 standard and 23 optional native tests.
All 11 Windows build targets passed verification. Two private CPU replays
from an R200 checkpoint varied the exit timing in R600. Both reached the
ending and returned to active R100 with 100 HP, at ticks 34,424 and 34,295.
Both lost all HP while idle, reached tick 37,690 and released their resources.

* Each run pre-marked 18 enemy placements as defeated, down from 35. The
  first recorded four enemies updating in R407, 14 in R600, ten in R607
  and five in R608. Neither replay exercised the R702 fight.
* A separate test checked 23 placements in six rooms and rejected 138
  altered configurations. Native initialization completed for 22. The R605
  enemy still needs its OM3B8 child. An R607 grab reduced player HP from
  100 to 60 in a focused replay.
* When testing for active opponents, the native code recognizes the short
  EM30 and EM31 objects by type, virtual table and size. It treats a missing
  status field as inactive. The original access would exceed their allocation.
* The replays used positioning, HP and attack controls, pre-marked defeats,
  gate and event skips, selective effects and sound skips, and ending controls.
  Ordinary progression and uninterrupted graphics and sound remain unverified.

版本 `f576f74c` 通过 555 项常规测试、23 项可选测试和 11 个 Windows 构建目标的验证。
两次无画面回放均从 R200 检查点出发，改变了 R600 的离场时机。到达结局后，
分别在第 34,424 和 34,295 帧回到可操作的 R100，玩家生命均为 100。
随后待机期间生命归零。两次都运行到第 37,690 帧并完成资源清理。

* 每次预设击败从 35 条减到 18 条。第一次回放中，R407、R600、R607 和 R608
  分别有 4、14、10 和 5 名敌人实际更新。两次都没有触发 R702 的战斗。
* 独立测试核对了六个房间的 23 条配置，拒绝了 138 种改动。其中 22 条完成原生初始化，
  R605 还缺关联物件 OM3B8。另一次 R607 专项回放中，敌人的抓技使玩家生命从 100 降到 60。
* 原版检查敌人是否激活时，会读到 EM30、EM31 对象分配范围之外。
  原生代码核对这两种短对象的类型、虚表和实际大小后，将缺失的状态字段按未激活处理。
* 回放使用了定位、血量与攻击控制、预设击败、开门与事件跳过、部分特效和声音跳过，
  以及结局控制。普通操作推进和连续画面、声音仍待验证。

<a id="room-exits-122c1e29"></a>
## 2026-12-22 · Room exits and later encounters / 房间切换与后期战斗

Revision `122c1e29` passed 554 standard and 23 optional native tests. All
11 Windows build targets passed verification. Two CPU replays from an R200
checkpoint used different exit delays in R601. They reached the ending and
returned to active R100 at ticks 34,448 and 34,468 with 100 HP. Both players
later lost all HP while idle. Each run reached its 37,690-tick cap and cleaned up.

* The test route pre-marked 35 enemy placements as defeated, down from 80.
  In the first run, 16 enemies updated in R601, seven in R607 and nine in R802.
  Removing 12 pre-marks in R702 left its encounter untested because the
  shortened visit skipped the activation event.
* Separate tests covered the first update of 16 regular R802 placements,
  40 updates of the attached OM379, six heavy enemies in R600 and R601,
  reciprocal landing hits in R607 and four recoil motion pairs.
* Four of 18 seeded R601 probes originally stopped when changing rooms.
  A shield could outlive its owner while its effects still referred to it.
  After the cleanup fix all 18 probes reached the cap with actor updates.
* The replays ran without graphics. They still used positioning, HP and
  attack controls, pre-marked defeats, gate and event shortcuts, selected
  sound and effects skips, a shorter R702 visit and ending controls.
  Unassisted progression and uninterrupted presentation remain unverified.

版本 `122c1e29` 通过 554 项常规测试、23 项可选测试和 11 个 Windows 构建目标的验证。
两次无画面回放都从 R200 检查点出发，在 R601 采用不同的离场时机。到达结局后，
分别在第 34,448 和 34,468 帧回到 R100，玩家生命均为 100。随后待机期间生命归零。
两次回放都运行到 37,690 帧上限并完成资源清理。

* 预设击败从 80 条减到 35 条。第一次回放中，R601、R607 和 R802 分别有 16、7 和
  9 名敌人实际更新。R702 撤掉了 12 条预设击败，但缩短的流程没有触发这场战斗。
* 独立测试覆盖 R802 的 16 条普通敌人配置首次更新、挂件 OM379 的 40 次更新、
  R600 和 R601 的 6 名重型敌人、R607 双向落地碰撞及 4 组受击动作。
* R601 有时先回收敌人，盾牌的特效还留着对原对象的引用。固定 18 组随机种子测试切房，
  修复前有 4 组停在清理阶段，修复后 18 组均记录到敌人更新并运行到帧数上限。
* 两次回放仍使用定位、血量与攻击控制、预设击败、开门和事件跳过、部分音效与特效跳过、
  缩短 R702 流程及结局控制。无辅助推进和连续画面仍待验证。

<a id="later-enemies"></a>
## 2026-12-22 · Later encounters / 中后期敌人

Revision `10198b51` passed 552 standard and 23 optional native tests, plus
verification of all 11 Windows build targets. A private CPU replay from the
R200 checkpoint reached the ending and returned to active R100 with 100 HP
at tick 34,408. HP fell to zero while idle. The run stopped at its 37,690-tick
limit and released its resources.

* We removed 167 pre-marked defeats across 12 rooms, leaving 80. Some
  placements require events that the replay skips. The trace showed 13
  distinct enemy stamps updating in R402, 10 in R508 and 18 in R606.
  Across the run, enemy HP fell from a positive value to zero 13 times.
  That count can include transformations.
* Separate tests covered entry and cleanup for 47 Stage 5 placements,
  four shield cases over 160 updates each and 23 R402 sound cases.
* The replay no longer needed the early R206 exit. It still ran without
  graphics and used positioning, HP and attack controls, event and gate
  shortcuts, selected audio and effects skips, a shorter R702 visit and
  ending controls. Normal play and uninterrupted presentation are unverified.

版本 `10198b51` 通过了 552 项常规测试、23 项可选测试和全部 11 个 Windows 构建目标的验证。
无画面回放从 R200 检查点出发，到达结局后于第 34,408 帧回到 R100，玩家生命为 100。
随后待机期间生命归零。回放到第 37,690 帧上限时结束，资源清理成功。

* 12 个房间共撤掉 167 条预设击败，还剩 80 条。部分敌人要触发特定事件才会出现。
  R402、R508 和 R606 分别记录到 13、10 和 18 名敌人实际更新。
  全程观察到 13 次敌人生命从正值归零，其中可能包含变身。
* 独立测试覆盖第五关 47 条敌人配置的出场与回收、4 个盾牌用例各 160 次更新，
  以及 R402 的 23 个声音用例。
* 本轮已撤掉 R206 的提前离场，仍使用定位、血量与攻击控制、部分开门和事件跳过、
  部分音效与特效跳过、缩短 R702 流程和结局控制。无辅助游玩和连续演出仍待验证。

<a id="stage-two-replay"></a>
## 2026-12-22 · Stage 2 replay / 第二关起点的流程回放

On `7e50d31b`, 550 standard and 23 optional native tests passed. All 11 Windows
build targets passed verification. The private CPU replay ran without graphics
from an R200 checkpoint. It returned to active R100 at tick 34,167 with 100 HP.
The player later lost all HP while idle. The run stopped at its 37,690-tick
limit and released its resources.

* Removing 24 pre-marks in R206 let nine enemies update before an early
  exit. Removing another 17 in R409, R505 and R805 brought the total to
  247. Some placements depend on events that the replay may never trigger.
* Two R400 opponents started the attacks at one HP and reached zero on
  ticks 14,094 and 14,141. We counted 13 positive-to-zero enemy HP changes
  across the replay. Transformations can also follow zero HP.
* The replay still used positioning, event shortcuts, selected sound and
  effect skips, a shortened R702 visit and ending controls. Separate R702
  tests covered task scheduling and room and actor effects. Continuous
  playback and unaided progression remain unverified.

在 `7e50d31b` 上，550 项常规测试、23 项可选测试和 11 个 Windows 构建目标均通过验证。
无画面的辅助回放从 R200 检查点开始，第 34,167 帧回到 R100 时玩家有 100 点生命。
之后待机期间生命归零。回放在 37,690 帧上限结束，资源清理成功。

* R206 取消 24 条预设击败，提前离场前有 9 名敌人实际更新。R409、R505、R805
  另撤 17 条，共剩 247 条。部分敌人需要特定事件才会出现。
* R400 两名敌人的生命调为 1，分别在第 14,094 和 14,141 帧受击归零。
  整段回放观察到 13 次敌人生命由正值归零，其中可能包含变身。
* 测试仍用了定位、事件跳过、部分音效和特效跳过、缩短 R702 流程和结局控制。
  R702 的任务调度、房间与敌人特效有独立测试，完整演出和无辅助流程仍待验证。

<a id="combat-branches"></a>
## 2026-12-22 · Combat branches / 受击与死亡分支

On `7aa828fd`, all 549 standard and 23 optional native tests passed.
We verified 11 Windows build targets against the same source. The CPU
replays below used private controls without graphics presentation.

* **Stage 4.** Eight matching updates led to the same hit at local tick 785.
  At full health, enemy 0 in R400 lost three HP (148 → 145). At one HP it
  died. With the transformation cooldown set, the enemy retired. With the
  cooldown clear, an EM20 appeared. All three assisted runs reached R403.
  A 190-tick comparison of the short death test with the long replay matched
  all 1,313 enemy updates after mapping handles and aligning scene time.
* **Stage 6.** Pre-marked defeats in R601 fell from 22 to 3. Thirteen distinct
  enemy slots produced updates. Some placements are conditional. Across the
  route, 288 rows were marked defeated in advance, down from 307. We counted
  12 transitions from positive HP to zero, up from 11.
* **Campaign limits.** The assisted R200 replay reached the ending and
  returned to active play in R100 at tick 34,194 with 100 HP. After idling,
  the player had zero HP at the 37,690-tick cutoff. The test still used
  positioning, HP changes, event and gate shortcuts and selected sound and
  effect skips. Ordinary play through the campaign remains unverified.

同一版本通过 549 项常规测试、23 项可选测试，核对了 11 个 Windows 构建目标。
以下回放使用私有调试控制，未显示画面。

* **第四关**。R400 的 0 号敌人在相同的 8 帧准备动作后，于第 785 帧挨了同一拳。
  正常血量从 148 降到 145，调成 1 点血后归零。设置变身冷却时敌人退场，
  解除冷却时生成 EM20。三次辅助测试都到了 R403。对齐场景时间和角色编号后，
  短测与长回放在连续 190 帧内的 1,313 条敌人更新一致。
* **第六关**。R601 的预设击败记录从 22 条减至 3 条，实际观测到 13 个不同的
  敌人编号，部分敌人需要满足条件才出现。整条路线的预设击败从 307 条降至
  288 条，敌人血量从正数降到零的记录从 11 次增至 12 次。
* **流程限制**。从 R200 出发经过结局，在第 34,194 帧返回 R100 时玩家有 100 点血。
  继续待机至第 37,690 帧时血量已归零。测试仍调整位置和血量，跳过部分事件、
  过门条件、音效和特效。普通操作全程通关仍待验证。

<a id="active-entries"></a>
## 2026-12-22 · Enemies at room entry / 开场敌人

On `4647061d`, two sets of native tests passed (549 standard and 23 optional).
All 11 Windows build targets were verified. A separate CPU replay used
private controls to resume in R200, reach the ending and return to R100
by tick 37,690. The comparison below uses the same starting checkpoint.

| Room / 房间 | Earlier pre-defeats / 原先预设击败 | Current / 本次预设击败 | Active enemy slots observed / 实际出现的敌人编号数 |
| --- | ---: | ---: | ---: |
| R400 | 7 | 0 | 7 |
| R500 | 7 | 0 | 7 |
| R600 | 31 | 8 | 6 |

The two runs each recorded 11 transitions from positive HP to zero,
including R806 and R801. Removing 37 pre-defeats let us exercise enemy
updates and room cleanup. It does not establish 37 more combat victories.
The replay still used warps, HP changes and event shortcuts without graphics.
The earlier New Game and clear-save graphics runs are documented below.

Focused tests loaded 43 Stage 6 entries and checked 129 home movement
cases and 43 decisions. In R400, injected contacts on a registered actor
reduced 148 HP to 145 and exhausted each of 1, 2 and 3 HP.

本次在 `4647061d` 上通过了 549 项常规测试和 23 项可选测试，核验了 11 个 Windows
构建目标。另一次无画面的辅助回放从 R200 检查点出发，到达结局后在第 37,690 次
更新时已回到 R100。两次回放都记录到 11 次血量从正数降至零，包括 R806 和 R801。
减少 37 条预设击败记录，让更多敌人参与更新和切房清理。实际击败数没有相应增加。
测试仍使用传送、修改血量和跳过事件。下方保留早前从新游戏开始及图形读档的记录。

专项测试载入了第六关 43 条敌人配置，检查 129 个驻点动作和 43 次行动选择。
R400 测试向已注册敌人注入碰撞记录，确认 148 血降到 145，剩余 1、2、3 血时均归零。

<a id="campaign-clear"></a>
## 2026-12-22 · New Game through the clear save / 新游戏到通关存档

A Windows CPU test based on `ddea9d2b` started New Game without an existing
profile. We inserted an empty test card in Stage 2. One process followed the
route through the final fights, saved in R022, reset using a live Windows
display sample and ran another 3,537 active updates in R100. The run used
no checkpoint restore. Native state logging covers updates 35,500 to 97,994.
Earlier room and input observations cover startup. Graphics were off.

基于 `ddea9d2b` 的 Windows CPU 测试从无存档的新游戏开始，第二关插入空测试卡。
同一进程经过最终两场战斗，在 R022 存档，使用 Windows 实时显示计数完成重启，
随后在 R100 又运行了 3,537 次有效更新。全程没有从检查点恢复，关闭画面显示。
第 35,500 至 97,994 次更新有连续状态记录，更早的启动过程以房间和输入记录核对。

| Event / 事件 | Update / 更新序号 |
| --- | --- |
| R200 / 第二关 | 60991 |
| Final two HP transitions / 最后两场首领体力归零 | 90557, 93680 |
| Slot 20 write verified / 第 20 格写入校验完成 | 93987 |
| Soft reset / 软重启 | 94030 |
| R100 / 回到开场 | 94431 |

The private harness positioned the player, prevented lethal damage, lowered
enemy HP and rank, controlled some enemy decisions and skipped encounters,
gates, bombs, selected effects and sounds, and the credits. It supplied a
separate recorded controller poll during reset. The trace contains 20
consecutive positive-to-zero HP transitions. The harness pre-marked 344
placement rows as defeated. Some placements are conditional. These counts
cannot establish how many fights are playable without assistance.

私有测试工具调整站位、锁血、降低敌人体力和难度，控制部分敌人决策，并跳过部分
战斗、门锁、炸弹、音效、特效和片尾。重启时单独提供了一次录制的手柄采样。
日志中有 20 次连续更新间从正体力到零的变化。工具提前将 344 条配置记录标成已击败，
其中有条件触发的配置。仅凭这些数字无法判断普通玩法可以打完多少场战斗。

The 46,080-byte record passed the original format and checksum checks and
points from R022 to R100. An earlier run on `8ef63ad9` created a valid
record before a discontinuous desktop refresh counter interrupted its reset.
In a separate, hidden and muted Windows graphics test on `ddea9d2b`, the
only slot was a copy of the new record from the completed run. R100 loaded at update 519.
By the cap of 1,720 updates, the program had presented 1,421 scene frames.

通关记录共 46,080 字节，原格式和校验和均通过，记录从 R022 指向 R100。
前一版 `8ef63ad9` 也写出了有效记录，随后因桌面刷新计数跳变在重启时中断。
本次测试用 `ddea9d2b` 的 Windows 图形程序，只放入最新通关档的副本，隐藏窗口并静音，
第 519 次更新进入 R100，到第 1,720 次更新共呈现 1,421 帧场景画面。

Full regression on `8ef63ad9` covered 549 default and 23 additional native
tests plus 11 Windows build targets. The changes in `ddea9d2b` passed four
focused card and display checks. All 11 Windows targets were also rebuilt
and verified on `ddea9d2b`. The public executable omits private route
controls. Normal combat and continuous rendered play still need work.

全量回归以 `8ef63ad9` 为准，覆盖常规 549 项、附加 23 项和 11 个 Windows
构建目标。`ddea9d2b` 的记忆卡与显示改动另通过四项定向测试，11 个 Windows 目标也已重新构建并核验。
公开程序不含私有路线控制，普通战斗和连续画面仍需完善。

<a id="new-game-stage-two"></a>
## 2026-12-22 · New Game to Stage 2 / 从新游戏进入第二关

A Windows CPU replay based on `62940d1f` started without a card profile.
At update 37815 it switched to a recorded R102 input sequence. The six
enemy deaths opened the exit. After the twins fell, the room script
enabled the return to R102. The player went back through R101 and used
the gate to R104. A Square attack ended the boss fight.

Windows CPU 回放以 `62940d1f` 为基础，从没有记忆卡存档的新游戏开始。
第 37815 次更新切换到录制的 R102 操作，六名敌人阵亡后出口开启。
双首领倒下后，房间脚本允许玩家返回 R102，经 R101 开门进入 R104，
最后用方块键出拳击倒首领。

| Event / 事件 | Update / 更新序号 |
| --- | --- |
| R102 enemies reach zero HP / 六名敌人体力归零 | 38451, 41256, 41422, 41502, 41582, 41662 |
| R103 twins reach zero HP / 双首领体力归零 | 44865, 44945 |
| R104 boss reaches zero HP / 首领体力归零 | 48207 |
| R021 → R002 → R021 → R003 | 49986, 54238, 57829, 59250 |
| R200 load and active play / 开始加载与进入场景 | 60985, 61022 |
| Scheduled stop in R200 / 按计划停止 | 61337 |

The private test controls protected the player from lethal hits,
positioned attacks, lowered HP and rank, skipped the supporting waves
in R103 and supplied gate cards. The R104 boss chose its own attack.
The CPU run stopped at its input limit with no unresolved call.
It ran with presentation off. Other routes still stop during combat
and object breakage. Ordinary play through Stage 2 remains unverified.

测试工具会锁血、调整站位、降低敌人体力与难度等级、跳过 R103 的小怪并补门卡。
R104 首领自行选招。CPU 回放关闭画面显示，到达输入上限时没有未处理的调用。
其他路线仍会在战斗和物件破碎时中断，普通玩法能否完整通过第二关还有待验证。

An earlier private Windows build based on `ca2c3f1a` included additional
combat fixes and checkpoint controls. Starting in R103, it presented
16,008 frames and captured four R200 frames. From updates 719 through
19515, room, game state, RNG, player state, position, input and stop
address matched the CPU reference at every update. The hidden, muted
run skipped 3,108 draws in two intervals. The comparison covers game
state only. Image fidelity and real-time performance require further checks.

另一条 Windows 图形回放从 R103 检查点开始，使用基于 `ca2c3f1a` 并加上
战斗修复和回放控制的早期测试版本。共显示 16,008 帧，在 R200 截取四帧。
第 719 到 19515 次更新的房间、游戏状态、随机数、玩家状态、位置、输入和
停机地址均与 CPU 回放一致。测试隐藏窗口并静音，两段共跳过 3,108 次绘制。
这次对照验证了游戏状态，画面还原度和实时性能仍需另测。

The frozen source passed 549 standard and 23 optional tests and built
all 11 Windows targets. The private replay controls are excluded from
the distributed program.

冻结源码通过 549 项常规测试与 23 项可选测试，11 个 Windows 目标全部构建成功。
公开程序不包含本次自动回放的私有控制代码。

<a id="final-fights"></a>
## 2026-12-22 · Final hits and clear saves / 最后两场战斗与通关存档

The Windows CPU harness on `a4c65f77` entered R806 before EV32. After
the arena loaded, it reduced the boss to 1700 HP to start the phase change.
For each finishing blow the harness placed the player in range, set
the opponent to 1 HP and pressed Square. The game processed the hit
11 updates later. In R801 the target was the new actor created after
EV33. That attack led into EV34 and the credits.

在 `a4c65f77` 的 Windows CPU 回放中，测试工具从 EV32 之前进入 R806，
把首领体力降到 1700 以触发阶段切换。最后两场战斗都将玩家移到攻击范围内，
把对手体力调至 1，再按方块键。两次命中都在按键后第 11 次更新发生。
R801 命中的是 EV33 结束后新建的首领，战后进入 EV34 和片尾。

| Run / 回放 | R806 HP 0 | R801 HP 0 | Staff updates / 片尾更新 | Slot 20 write / 写档 | R100 updates / 返回后运行 |
| --- | ---: | ---: | ---: | ---: | ---: |
| Skip / 跳过 | 40821 | 43942 | 19 | 44272 | 3472 |
| Full / 完整 | 40780 | 43901 | 5280 | 52540 | 3404 |
| Reverse / 逆序 | 40869 | 43990 | 19 | 44320 | 3424 |

The hit and save columns use each replay's own update counter. All three
long runs visited 62 distinct room and menu IDs in the same 86 visits.
The middle run played EV34 and decoded 5350 movie frames in total.
The other two used Start to skip EV34 and skipped the staff roll.
The third run reversed the order of the two R202 escort defeats.

表内命中和写档数字是各次回放的更新序号。三条长回放均经过 86 段房间和菜单，
涵盖 62 个编号。第二条完整播放 EV34 和片尾，全程解码 5350 帧视频。
另两条用 Start 跳过 EV34，并跳过片尾。第三条调换了 R202 两名随从的击败顺序。

Each run wrote a checksummed 46,080-byte save to slot 20, preserved
the three existing slots and recorded 49 kills. The recorded stage clocks
were 51406, 54454, 51406. The game then returned through the title screen.
All three saves held 368650 in currency. The full ending added 3048
updates. Only the recorded clock, an inactive item slot, the calendar
timestamp and the checksum differed from the two shorter runs.

One additional reverse-order attempt stopped in R806 at 20A178.
The boss had selected an attack while the idle animation was still
active. Replaying the same input script succeeded with different timing.
The table covers the three completed runs.

三次都在第 20 格写入 46,080 字节，校验通过，原有三格存档不变。
存档均记录 49 次击杀，累计关卡时间分别为 51406, 54454, 51406 次更新，随后经标题画面回到 R100。
三份存档的金币均为 368650。完整结局多计 3048 次更新。
与两次短回放相比，差异仅在计时、未使用的道具格、存档日期时间和校验值。

另一次逆序测试在 R806 的 20A178 停下。当时首领已选好招式，待机动画还未切换。
重放同一套输入时命中时机发生变化，成功走完全程。表格只列出三次完成的回放。

This build passed 549 standard and 23 optional native checks across
402 modules. All 11 Windows targets matched the frozen source.
The diagnostic controls run separately from the game. They protect
player HP, set positions, automate input, change encounter and puzzle
flags, jump from R101 to R104 and skip other fights. These tests ran
without graphics presentation. An ordinary New Game replay on
`7d144dd3` reached R102. The player regained control three updates earlier
than in the previous R103 recording and died before reaching the gate.
Ordinary progression, full-health fights, and continuous graphics and
sound remain open.

此版本的 402 个模块通过 549 项常规检查和 23 项可选检查，
11 个 Windows 目标均与同一份源码快照一致。独立测试工具使用锁血、
定位、自动输入和机关与敌人标记，从 R101 跳到 R104，并跳过部分其他战斗。
这些测试关闭了画面显示。使用旧版曾到达 R103 的输入在 `7d144dd3` 上
重放普通新游戏时，玩家在 R102 提前三次更新恢复操作，随后在开门前阵亡。
普通流程、满血战斗、连续画面与声音仍待验证。

<a id="late-boss-exits"></a>
## 2026-12-22 · Stage 5 and 6 boss exits / 第五、六章首领战结算

The build passed 549 standard and 23 optional native tests for 402 modules.
All 11 Windows targets built and matched the same source snapshot.

Windows CPU replays on `726817a5` used a private controller harness with
graphics presentation disabled. Each short test loaded the room from a
shortcut, moved the player into range and reduced the boss to 1 HP. The
game processed the Square attack, the death effects and the exit scene.

| Room | Entry | HP reached zero | Death state [2, 2, 6] | First R021 update |
| --- | --- | ---: | ---: | ---: |
| R504 | Entrance marked seen | 898 | 979 | 2342 |
| R602 | EV25 played | 2763 | 2864 | 4135 |

The R602 actor changed after EV25. The replacement entered with 3718 HP.
It took the hit and remained present through tick 2882. Both exit scenes
played to the end. Two attacks with equal power can give different pressure
at ranks one and two. The native tests cover both ranks, lethal and
surviving hits, and retries.

两次短测都使用房间跳转、自动定位和降血，方块键触发原游戏的伤害、
死亡特效和退场流程。第五章标记开场已看，完整播放 EV22。第六章完整播放 EV25
和 EV26。EV25 后重新生成的首领原有 3718 点体力，测试将其降至 1 点后再出拳。
表中数字均为各自回放的更新帧。测试没有显示游戏画面。

Three longer runs used the same 86 visits across 62 room and menu IDs.
They included the R101 to R104 shortcut, protected player HP, scripted
placement and inputs, puzzle and enemy flags, and shortcuts through the
last battles. They reduced both bosses to 1 HP and used Start to skip
the exit scenes. Two runs defeated the R202 escorts in order 1, 2. The
third reversed them. All three wrote a checksummed 46,080-byte slot 20,
preserved the three existing slots, and ran for 3368, 3368 and 3337
updates in R100 after the credits. The middle run decoded 5350 movie
frames and processed 5278 staff updates.

All three saves recorded 48 kills and 45692 accumulated stage ticks.
Apart from timestamps and checksums, the only differences were in an
inactive item record. Removing the pickup writes 0xFFFF to its room
field and leaves the previous payload in place. Active records matched.

三条长回放均经过 86 段房间和菜单，涵盖 62 个不同编号。测试使用保血、定位、
自动输入、机关和敌人标记，从 R101 跳到 R104，跳过部分战斗和最终战。
第五、六章用 1 点体力测试最后一击，随后用 Start 跳过战后过场。
第二章两名随从的两种击杀顺序均已测试。三次均在第 20 格写入 46,080 字节，
通过校验且保留原有三个存档。片尾后返回 R100，又分别运行 3368、3368 和
3337 帧。三份存档均记录 48 次击杀，累计关卡计时 45692。
除时间戳与校验值外，差异仅在一条已标为无效的道具记录中。

R806 and R801 still stop during combat or scripted transitions. Full
enemy health, unassisted progression beyond R103 and continuous graphics
and audio remain unverified. These tests do not establish a playable
campaign.

R806 和 R801 仍有战斗或过场中断。满血首领战、R103 之后的普通操作流程、
连续画面和声音仍待验证。目前不能从头正常玩到通关。

<a id="chapter1-defeats"></a>
## 2026-12-21 · Stage 1 defeats and later boss openings / 第一章击杀与后期首领开场

At `99a6b5ea`, 547 standard and 23 optional native tests passed across
402 modules. The Windows build verified 11 targets. The replays below ran
on `42aad321` with private test controls and no graphics presentation.
Only two tests changed between these revisions.

* From a checkpoint in R103 the twins reappeared with 621 HP each.
  After the harness lowered both to 12 HP, the game registered the two
  defeats at ticks 2582 and 2676. The run continued through R102 and
  R101. In R104, Square took a 1 HP boss through the standing death
  sequence, EV06 and results. R200 ran for 458 updates. The harness
  protected the player, positioned actors and skipped minor encounters.
* Three separate runs used a shortcut from R101 to R104. They visited
  the same 86 rooms in order, counting repeat visits and menus, across
  62 distinct IDs. The runs tested both escort orders in R202, the
  finishing punch after R302's intro and the R406 phase change at
  1700 HP. One run held the ranged attack cooldown and played the full
  credits. The other two skipped the credits. All three wrote a valid
  46,080-byte save to slot 20, preserved the three existing slots and
  returned to R100 for at least 2436 updates.
* Separate tests ran over 2100 active updates each in R504 and R602.
  R801 reached its first attack choice with the intro marked seen.
  Late boss defeats, the final battle and uninterrupted play remain
  open. Ordinary New Game is verified through the R103 twins.

Windows 已构建并核验 11 个目标。402 个模块参与验证，547 项常规测试和
23 项可选测试通过。以下辅助回放均未显示画面。

* 从 R103 检查点进入，双首领重新出现时各有 621 点血。测试将两人调到
  12 点血，游戏先后判定击倒。经 R102、R101 进入 R104 后，用方块键打掉
  首领最后 1 点血，走完站立死亡、EV06 和结算流程，进入 R200 后又运行了
  458 次更新。测试使用了锁血、调整站位和跳过部分小战斗的辅助。
* 另三次回放从 R101 抄近路进入 R104。含菜单和重复进出共经过 86 个房间，
  涉及 62 个不同编号。测试覆盖 R202 两种护卫击倒顺序、R302 过场后的
  最后一拳和 R406 调至 1700 血后的阶段切换。一次延长了远程攻击冷却并
  播完片尾，另两次跳过片尾。三次均向 20 号槽写入 46,080 字节并通过校验，
  原有三份存档未变。回到 R100 后至少又运行了 2436 次更新。
* 分开测试时，R504 和 R602 的战斗各运行超过 2100 次更新。R801 将开场标为
  已看后，首领走到首次攻击选择。后期首领击杀、最终战和连续游玩仍需验证。
  普通新游戏仍只验证到 R103 双首领战。

<a id="stage4-transition"></a>
## 2026-12-21 · R302 and R406 / 第三章过场与第四章半血演出

At `f4582f07`, 544 standard tests and 20 optional tests passed.
The clean Windows build covered 11 targets. Three assisted CPU runs visited
86 rooms across 62 room IDs. Each checked 91 object placements, completed
the credits route and wrote 46,080 bytes to slot 20. Three existing slots
were unchanged. The runs returned to R100 for at least 2436 updates.

* R302's intro removed the original boss, then a different handle returned
  with the same 2021 HP. The harness set that actor to 1 HP and positioned
  the player. Square took it to zero at tick 23013. After the unskipped
  outro, the player returned to idle for 29 updates before teardown.
* In R406 the intro was marked seen. At tick 27422 the harness reduced
  the boss from 4142 to 1700 HP. The original threshold check triggered
  the slowdown and EV18. After the slopes reversed, a timed exit and
  scripted input took the player to R407. R401's boss entered with
  2171 HP. Its fight was skipped after a brief live interval.
* The route still shortcuts R101 to R104, uses player health protection
  and skips other encounters including the final battles. In a separate
  R801 test the boss entered with 12,000 HP. Its AI stopped at 23B968.
  Ordinary New Game is still verified through R103. These CPU checks
  do not assess rendering or the balance of a full fight.

`f4582f07` 通过 544 项常规检查和 20 项可选检查，干净构建覆盖 11 个
Windows 目标。三次辅助测试各经历 86 次房间访问，覆盖 62 个房间编号，
核对 91 个物件。每次片尾后均向第 20 槽写入 46,080 字节，原有三个存档
未改变，回到 R100 后至少继续运行 2436 帧。

* 第三章 R302 的开场收走旧首领，过场后重新生成的首领仍有 2021 点血。
  测试调整站位和血量后，玩家一拳击倒首领，完整播放战后过场。
  玩家恢复待机 29 帧后开始切换到结算场景。
* 第四章 R406 的开场标为已看。测试把首领从 4142 调至 1700 点血，
  游戏自行判断阈值，触发慢动作和 EV18。坡道反转后，定时出口和脚本输入
  让玩家进入 R407。R401 首领以 2171 点血登场，短暂运行后跳过战斗。
* 测试使用锁血，从 R101 直接跳至 R104，还跳过部分战斗和最终决战。
  单独进入 R801 时，首领以 12000 点血登场，停在 23B968 的 AI。
  普通新游戏仍只验证到 R103。本轮没有评估画面和完整战斗难度。

<a id="stage3-contact"></a>
## 2026-12-21 · R302 combat and results / 第三章首领战与结算

At `70d25526`, 536 standard and 20 optional tests passed.
All 11 Windows targets built. Three assisted CPU replays completed
86 room visits across 62 room IDs. They used the earlier shortcuts
and skips, including a shortcut from R101 to R104 and skipped final
battles. They produced no displayed frames.

* Each run defeated all three opponents in R202. In R302, the intro
  was marked viewed. The test moved the player and set the boss to
  1 HP at tick 21311. Square started at 21317. The same enemy reached
  zero at 21328. The test requested a skip in the outro.
* The player resumed idle at 21467, stayed active for 29 updates
  and entered R021 at 21514. The first check expected 50 live
  updates. The kill came after 32. Rechecking the full logs verified
  the HP transition, callback pause, recovery, teardown and arrival.
* The routes ended at R100 after 37,093 or 42,373 ticks, including
  one full credits playback. Slot 20 held 46,080 bytes with the same
  stage time on all three runs. Only clock and checksum bytes differed.
  The three pre-existing slots stayed unchanged.
* A separate 2112 HP test landed a 3 HP hit. A run that skipped the
  intro during playback reached results without an observed kill.
  That transfer needs investigation. Uninterrupted intro and outro
  playback still stop at `002E9BA0` and `002B61B0`. A second punch
  can reach `0020A178`. Five direct room entries in later chapters
  stop while spawning enemies at `002905D0`.

三条 Windows 辅助测试都完成第二章三人战，接着在第三章将首领调到
1 点血，自动走位并出拳，确认同一名敌人的血量归零。过场结束后玩家恢复
29 帧，随后进入结算。三次都在片尾后存入第 20 槽并返回 R100，原有三份
存档未变。另一次满血短测中，首领从 2112 降至 2109 点血。

辅助路线共访问 86 次房间，涉及 62 个房间编号。途中多次跳关、跳战，
包括最终战，本轮未显示画面。播放中跳过第三章开场的另一条短测直接
进入结算，未观察到击杀，已单独列入待查项。完整过场、连续出拳及后续
章节的部分敌人创建仍有缺口。普通新游戏只验证到 R103 双首领战。

<a id="stage2-trio"></a>
## 2026-12-21 · R202 escorts and direct exit / 第二章末战与结算

The Windows CPU replay at `0e96a517` kept both escorts. The runtime
is identical at `3f62291b`, which separates two audio test fixtures
and adds a direct exit check. 528 default and 20 optional checks passed.
All 11 Windows targets built. The runs below used private controls
without rendering.

| Test / 测试 | Verified observations / 验证结果 |
| --- | --- |
| R203 → R206 → R202 | Three R203 defeats, the stone and lever puzzle, the R202 intro, both escorts and the leader / 三人战、石块和拉杆、末战开场及三名敌人 |
| R202 → R021 | Escort HP reached zero at 17,924 and 17,976 in either order. The leader's HP reached zero at 18,035. Player updates paused for 886 ticks and R021 loaded at 19,020. / 两种随从击杀顺序都进入结算 |
| Knockdown / 重击 | At tick 1,931 a 51 HP player dropped to 43, then 40 on landing. With 1 HP, retry became available at tick 2,005. / 51 点血时倒地后继续，1 点血则进入重试 |
| Credits / 片尾 | Two skips at 36,964 ticks and one full playback at 42,225. All three visited 86 rooms counting returns, covering 62 distinct IDs. / 三次均存档并返回 R100 |

The three slot 20 saves were 46,080 bytes each. The existing slots
were unchanged. The two skip runs differed only in clock and checksum.
The playback save also differed by six accumulated stage ticks at
`0xBDC`. The R100 return previously hit the native decoded material
limit at 1,024. The cache now keeps borrowed views stable as it grows.
The 1,050-view test covers reuse and range release. Owner lifetime
across object unloading still needs review.

Seven direct exits passed, including four shorter routes. The longer
runs retained checkpoint input, 1 HP targets, scripted positioning,
a health floor, a held leader decision, supplied keys, enemy skips and
other route assists. No escort removal or extended fade was used in
these victories. Two further R202 probes stopped on a knife warning
response and a second throw. R302 with the intro marked seen and
the boss held reached its planned end. Restoring movement stopped on
a walk, and restoring the intro stopped on an effect.

本轮只测 Windows 逻辑，未显示画面。两名随从按原时序退场，首领接着下场。
共核过七次 R202 战后进入结算，其中三次沿辅助路线到片尾。测试使用存档起点、
调血、自动走位与出拳、暂缓首领行动、预置钥匙和部分跳战。三次均写入第 20 槽，
原有存档未变。完整播放和跳过片尾的存档除时钟与校验值外，累计关卡时间相差
6 个计时单位。返回 R100 时曾用满 1,024 项材质缓存，现已通过 1,050 项测试。
飞刀避让、再次投掷及第三章首领移动和入场演出仍有缺口。
普通新游戏无辅助路线仍验证到 R103 双首领战。

<a id="stage2-hold"></a>
## 2026-12-21 · R202 grab, escape and retry / R202 抓取、挣脱与重试

Revision `70881a20` passed 522 default and 20 optional native tests.
All 11 Windows targets built. Of 22 assisted CPU runs, 17 reached
their planned endpoints. Five stopped at four unhandled calls.
No graphics were presented. The ordinary New Game record is still
the R103 twin fight.

The short test enters R202 with the intro marked viewed. It omits
the escorts to isolate the leader. With player health protection off,
the first fight ends at tick 1,413 and retry becomes available at 1,577.
After the reload, four runs start the same grab at tick 1,849 with 100 HP.

| Input after the grab / 被抓后的操作 | Observed result / 结果 |
| --- | --- |
| No escape / 不挣脱 | 77 HP at 1,955. Idle at 2,138 / 第 1,955 帧剩 77 点血，第 2,138 帧恢复待机 |
| Set 1 HP before damage / 受击前调至 1 点血 | 0 HP at 1,955. Retry ready at 2,091 / 第 1,955 帧死亡，第 2,091 帧可再次重试 |
| Alternate buttons and sticks / 交替按键并拨动摇杆 | Escape starts at 1,853. Idle at 1,938 with 100 HP / 第 1,853 帧开始挣脱，第 1,938 帧满血恢复待机 |
| Escape and press Square / 挣脱后按方块 | New punch at 1,944 and idle at 1,976 / 第 1,944 帧出拳，第 1,976 帧回到待机 |

All four replays ran through tick 2,349. A separate close-range
counter reduced HP from 51 through 37, 23 and 9 to zero on tick 1,016.
The menu was ready at 1,180. The same sequence with a private health
floor remained at 1 HP. A 1 HP setup instead reached zero at 987 and
retry at 1,151.

Square can now interrupt an active attack on tick 954. With 1 or
3 HP the leader fell and R021 began at 1,939. With 4 or 1,583 HP
he lost three points, resumed fighting and reached ranged action
`002269F0` at 3,484. The player had a health floor for these longer
checks. Another run hit breakable object `001C2DA0`. With both escorts
enabled the remaining stops were `0014FB48` and `00216760`.

本次 22 条辅助路线中，17 条达到预定终点，另外 5 条停在远程攻击、
场景物件破坏、随从特效或随从进攻。短路线标记开场已看，单测首领时省去两名随从。
自然反击测试中，玩家血量从 51 依次降至 37、23、9 和 0，第 1,180 帧可重试。
开启测试锁血则保留 1 点。两组测试分别验证死亡与后续动作。
第 954 帧命中正在攻击的首领时，剩 1 或 3 点血可击倒并于第 1,939 帧进入 R021，
剩 4 或 1,583 点血会扣 3 点后继续作战。

Both longer [assisted routes](#stage2-contact) repeated the 86 visits
and returned to R100 after 36,629 and 41,890 ticks. The two 46,080-byte
slot 20 saves differed only in clock and checksum fields.
两条长路线都重走了 86 次房间访问，片尾后返回 R100。仍使用调血、跳战和自动输入，
未显示画面。普通新游戏无辅助路线仍验证到 R103 双首领战。

<a id="stage2-contact"></a>
## 2026-12-21 · R202 combat and the return to R100 / R202 战斗与返回 R100

Revision `2238a44f` passed 517 default and 20 optional native tests.
All 11 Windows targets built. Two assisted Windows CPU replays now
include three lethal hits in R203, the 1,700 reward, both stone
switches, the climb and lever in R206 and the R202 fight exit.
The leader lands after EV09. A frontal Square hit on tick 17,705
reduces his last HP to zero. EV10 plays and R021 starts on tick 18,685.

| Test / 测试 | Skip credits movie / 跳片尾 | Play movie / 播放片尾 |
| --- | ---: | ---: |
| Total ticks / 总帧数 | 36,629 | 41,890 |
| Room visits / 访问次数 | 86 | 86 |
| Unique rooms / 不同房间 | 62 | 62 |
| Final R100 updates / 返回后运行帧数 | 2,520 | 2,519 |

Slot 20 held a 46,080-byte R100 save in each isolated profile.
Only the clock and checksum differed. Three other slots stayed unchanged.
Both runs used private placement, input and health controls, a matched
R203 random state, delayed attacks and 1 HP targets. They omitted
R206 enemies and the R202 escorts, held the leader's idle decision
and bypassed other encounters including the final fights. The runs
did not present graphics. Ordinary New Game remains verified to R103.

A short replay from R101 with EV09 marked viewed reached R021 at
tick 1,934. Repeating the intro took 3,834 ticks. Entering through
R203 and R206 took 7,210 ticks. Separate real-resource checks exercised
the run effects, recoil, both death motions and PCM cues. The new
regression test checks sprite ownership before reading a retired
effect bank. An earlier unrelated R100 material failure at `00151398`
did not recur in the paired runs. Its cause remains unknown.

| R202 contact at tick 954 / 第 954 帧正面出拳 | Result / 结果 |
| --- | --- |
| 1, 2 or 3 HP / 剩 1、2 或 3 点 | Defeat and R021 at tick 1,934 / 击倒并进入 R021 |
| 4 or 1,583 HP / 剩 4 点或满血 | 1 or 1,580 HP, counter at `0021FD50` / 扣 3 点后停在反击动作入口 |
| 1,583 HP, retreat / 满血受击后拉开距离 | Idle by tick 975 / 第 975 帧恢复待机 |
| No attack / 不出拳 | 1,583 HP unchanged / 血量不变 |

两组辅助测试均击倒 R203 三名敌人并获得 1,700 奖励，操作 R206 双石机关，
爬上平台拉动拉杆。R202 播完开场后，玩家在第 17,705 帧正面击倒首领，
离场事件结束后于第 18,685 帧进入 R021。两份独立存档的第 20 槽均指向
R100，只有时钟和校验值不同，另外三槽保持不变。

测试使用定位、按键、保血、固定随机状态、延迟行动和降血等辅助。省去了
R206 敌人和 R202 随从，短暂延迟首领待机决策，跳过了包括最终战在内的
部分战斗。没有显示画面。普通新游戏仍只验证到 R103。这个版本在首领主动
近战、随从选择攻击和背后受击处仍会停住。另有一次 R100 材质解析失败，
本轮两条路线未复现，原因未定。

<a id="stage2-entrance"></a>
## 2026-12-21 · R202 entrance and exit / R202 登场和离场

Revision `206d2281` passed 514 default and 20 optional native tests.
All 11 Windows targets built. Four Windows CPU runs repeated the
[assisted trio and puzzle route](#stage2-switches). All finished EV09
with the R202 effects enabled and three live enemies. Stamp 1 stopped at
`0020FBB8` on tick 6,142. Entering from R101 reached the same actor and
decision on tick 2,766.

| R202 test / 测试 | Result / 结果 |
| --- | --- |
| Omit both escorts / 仅保留首领 | The leader ran 77 → 75 → idle and reached `00262AA8` on tick 6,218 after the lever, 2,842 with direct entry, or 947 with EV09 marked viewed. / 三种入口均到达落地后的同一决策点 |
| Hold the idle decision and place the player / 暂停决策并定位玩家 | Square reached `0020A178` on tick 954 with either 1 or 1,583 HP. Damage remained unverified at this revision. / 两种血量都能命中，扣血待验证 |
| Skip the fight and mark EV09 viewed / 跳过战斗和开场 | EV10 completed with event effects enabled. R021 began at tick 2,237. / 离场事件结束并进入 R021 |

Separate checks covered the entry sounds, camera lock and projected
effect quads. The CPU routes ran without presentation. Two assisted
campaign runs again visited 86 rooms (62 distinct), then ran 2,472
and 2,473 live updates in R100. Slot 20 differed only in its clock
and checksum. Three other slots stayed intact.

四次辅助测试沿用上次的三人战和机关路线，完整运行 R202 开场特效并生成
三名敌人，停在第一名随从的行动判断。直达测试复现了同一处停顿。
登场音效、镜头锁定和特效投影分别经过检查。两条辅助长路线均访问 86 次
房间，覆盖 62 个不同房间，回到 R100。第 20 槽存档仅时钟和校验字段不同，
其余三个存档保持原样。逻辑测试未显示画面，普通新游戏仍验证到 R103 双首领战。

<a id="stage2-switches"></a>
## Stage 2 stones, ledges and lever / 第二章压板、平台与拉杆

Source `bdaaac23` passed 511 default and 20 optional native tests.
All 11 Windows targets built. Four assisted CPU runs linked the R203
fight, EV2B, the save menu, R206 and the R202 intro. Each run placed
the bosses at 1 HP, skipped the R203 intro, delayed one attack, and
suppressed selected projectiles, effects, sounds and reverb. We placed
the player near each interaction and disabled R206 enemy spawns.
The puzzle flags came from the game.

| Check / 测试 | Observation / 观察 |
| --- | --- |
| Two pressure plates / 两块压板 | Each stone started 3.375 units from the target. Punches moved them by −0.24 and +0.24 on X in their first steps. Both triggered A01. / 两次出拳分别推动石头，随后触发 A01 |
| Controls / 对照 | No punch left both plates off. One punch activated only the corresponding plate. / 不出拳时均未触发，单独出拳时仅触发对应压板 |
| Two ledges / 两层平台 | Both step-ups ran phases 1–3. Final heights were 4.40 and 9.34. / 两次上台均经过完整的三个动作阶段 |
| Lever / 拉杆 | Both approaches triggered the switch, temporary camera, door and A02. Walk or punch returned to idle. With no button the lever stayed idle. / 两侧均能触发机关并恢复操控，不按键时拉杆保持原位 |
| Next room / 下一房间 | Entered R202 at tick 4,225. EV09 stopped at tick 4,677 in the nested room effect at `003066D0`. / 四次均进入 R202，停在开场的嵌套特效 |

Separate tests covered a shield grab, five R206 recovery selectors
and 69 EV09 particles across six records. The two longer eight-stage
routes still skip fights and events. Each checked 86 visits, 91 objects,
five enemies and a 46,080-byte slot 20 save while preserving the other
three slots. After reload, R100 ran for 2,449 and 2,448 updates.
No graphics were presented. Ordinary New Game remains verified through
the R103 twin fight.

源码 `bdaaac23` 已通过 511 项常规和 20 项可选测试，11 个 Windows
目标构建成功。四组短测从 R101 直达 R203，跳过开场，将三名首领的血量
各设为 1 点，延后一次攻击，并关闭部分远程弹、声音、混响和特效。
击倒三名首领后，游戏播放 EV2B，玩家通过存档菜单进入 R206。
测试程序关闭该房间的敌人，把玩家放到交互点附近，把石头放在压板范围外。
压板、拉杆、开门和换房均由游戏逻辑处理。

独立测试覆盖了持盾抓技、五名初始敌人的恢复动作，以及 EV09 中六条记录的
69 个粒子。另两条八章辅助路线保留了部分跳关和跳过战斗的操作。两次均访问
场景 86 次，检查 91 件物件和五名敌人，写入第 20 槽并保留其他三个存档。
读回 R100 后分别运行 2,449 和 2,448 帧。本轮没有显示画面。
普通新游戏无辅助路线仍验证到 R103 双首领战。

<a id="boss-exit"></a>
## Stage 2 trio, outro and exit / 第二章三人战、过场与出口

Source `0c80c39f` passed 509 default and 20 optional native tests.
All 11 Windows targets built. The private CPU tests below ran without
graphics. Ordinary New Game remains verified through the R103 twin fight.

| Check / 测试 | Observation / 观察 |
| --- | --- |
| Three punches / 三次出拳 | HP reached zero at ticks 1,134, 1,354 and 1,617 / 三名首领依次倒下 |
| Drops / 掉落 | 3,300 → 3,500 → 4,000 → 5,000 gold / 共增加 1,700 金币 |
| First EV2B / 首次结尾过场 | Player updates paused at 1,704 and idle resumed at 2,688 with 51 HP / 生命值 51，恢复待机 |
| JMP1 / 出口 | Circle, Down, Cross / 圆圈开门，向下选择继续，叉键确认 |
| R206 / 下一房间 | 950 idle, 948 punch, 950 walk test ticks / 三组均返回待机 |
| Grab / 抓取 | 51 → 19, 1 → 1 with floor, 1 → 0 without / 正常扣血、锁血、死亡 |
| Retry / 重试 | 100 HP after reload, neutral, walk and punch verified / 回满血后分别待机、走动和出拳 |

The test jumped from R101 to R203 and marked the intro as viewed.
We set each boss to 1 HP, held back the third attack, disabled some
sounds, effects and reverb, and suppressed projectiles for melee.
Controller input triggered the three kills. We tested both first and
repeat visits to the outro. After control returned on a first visit,
the harness placed the player by the exit. The game processed the
interaction, save prompt and transfer to R206. A separate projectile
test reached death, retry, movement and a second grab at 100 → 68 HP.
A punch against the first stone in R206 stopped at `0x001B0860`.

The two [assisted routes](#eight-stage-route) still take shortcuts
through R203 and other fights. Both retained 86 visits, [91 tracked
objects](#room-objects) and [five enemies](#live-bosses), wrote slot 20,
preserved three other slots and returned to R100 for 2,437 and 2,438
gameplay updates. These visits do not establish ordinary campaign play.

源码 `0c80c39f` 通过 509 项常规测试和 20 项可选测试，11 个 Windows 目标
都已构建。短测从 R101 直达 R203，跳过开场，将三名首领各设为 1 点血，
延后第三名出手，并关闭部分声音、特效和混响。近战测试还关闭了远程弹。
三次击杀都来自手柄输入。结尾过场分别测了首次观看和已看过两种情况。
首看结束后，测试程序把玩家放到出口前，由游戏处理交互、存档菜单和换房。
独立的中弹测试跑过了死亡、重试和移动，随后再次被抓，生命值从 100 降到 68。
出拳击打 R206 第一块机关石时，程序停在 `0x001B0860`。

两条八章辅助路线仍会跳过部分战斗，包括 R203。两次都访问场景 86 次，
核对了 91 件物件和五名敌人，写入第 20 槽并保留其他三槽。读回 R100 后
分别持续运行 2,437 和 2,438 帧。本轮没有显示画面。普通新游戏无辅助路线
仍验证到 R103 双首领战。

<a id="boss-relay"></a>
## Stage 2 boss relay and player retry / 第二章首领接战与玩家重试

Source `7c2ce1f8` passed 509 default and 20 optional native tests.
All 11 Windows targets built. A private CPU harness replayed short
encounters from the same build with different inputs and HP settings.

| R203 test / 测试 | Result / 结果 |
| --- | --- |
| Leader at full HP / 首领满血 | 861 → 858, hit reaction and counterattack / 受击后反击 |
| Leader at 1 HP / 首领残血 | Death at tick 1,134 or 1,142, one drop per run / 两次击杀各掉落一次 |
| Partner / 第二名 | Jump +60, idle +125, pursuit +127 / 击杀后第 60 帧起跳，第 125 帧待机，第 127 帧追击 |
| Player hit at tick 1,145 / 玩家受击 | 51 → 29, 1 → 1 with floor, 1 → 0 without / 正常扣血、锁血、死亡 |
| Retry / 重试 | 100 HP, 165 updates each with neutral, walk or punch input / 回满血后分三次验证待机、走路和出拳 |

The lethal punches came from controller input. Both runs kept the first
body and the third boss in the room. The partner's timing shifted by the
same eight ticks as the hit. The player tests used the original continue
menu with scripted confirmation. In R604 the boss now performs the wall
jump and lands. The next movement decision remains open.

The tests bypassed the introduction, selected effects, some audio and
the leader's projectile in the melee cases. An assisted transfer ended
the encounter early. Separate longer tests stopped on the partner's grab
and on player damage from a live projectile. The three-boss fight is
unfinished. Both [assisted routes](#eight-stage-route) kept the
[91 objects](#room-objects) and [five tracked enemies](#live-bosses)
across 86 visits. Both saved to slot 20, preserved three other slots
and returned to R100 for 2,450 and 2,485 gameplay updates. No graphics
were presented. Ordinary New Game still reaches the R103 twin fight.

源码 `7c2ce1f8` 通过 509 项常规测试和 20 项可选测试，11 个 Windows 目标
均构建成功。表中短测使用同一个测试程序。首领残血后由手柄输入出拳，
两次命中相差 8 帧，第二名的动作也相应推迟 8 帧。首领遗体和第三名首领
都留在房内。玩家死亡后，由测试脚本在原继续菜单确认重试。另测的 R604
首领已完成墙跳和落地，后续移动选择待接入。

近战测试跳过开场、部分特效与声音，关闭了首领的远程弹，并提前触发转场。
延长战斗和开启远程弹的独立测试分别停在第二名抓人和玩家中弹处。
三人战尚未打完。两条八章辅助路线均访问场景 86 次，核对了 91 件物件和
五名敌人。两次都写入第 20 槽，保留其他三槽，读回 R100 后分别持续运行
2,450 和 2,485 帧。本轮没有显示游戏画面。普通新游戏仍验证到 R103 双首领战。

<a id="live-bosses"></a>
## Live bosses on the assisted route / 辅助路线中的首领

Source `cf535bcc` passed 509 default and 20 optional native tests.
All 11 Windows targets built. Two private CPU runs followed the same
[86 visits](#eight-stage-route). We checked enemy identity and positive
HP on successive gameplay updates. A gap, a different handle or a room
reload breaks the count. These are logic updates, independent of display
refresh. Both runs also retained [91 placed objects](#room-objects).

| Room / 房间 | Enemy / 敌人 | Stamp | Kind / Dependency | Consecutive updates in each run / 每次连续更新 |
| --- | --- | ---: | --- | ---: |
| R203 | Leader / 首领 | 0 | 0206 / 020B | 64 |
| R203 | Second arrival / 同伴 | 1 | 0206 / 0208 | 64 |
| R203 | Shield bearer / 持盾同伴 | 2 | 0206 / 021C | 64 |
| R608 | Bridge enemy / 桥上敌人 | 0 | 0214 / 020A | 127 |
| R604 | Boss / 首领 | 0 | 0225 / 0204 | 90 |

The shorter run used 30,494 ticks. The other decoded all 5,260 staff
movie frames and used 35,755 ticks. Both saved in slot 20. Only the
timestamp and checksum differed in the 46,080 byte records. Three older
slots stayed unchanged. After loading R100 the runs stayed in gameplay
for 2,460 and 2,438 consecutive updates respectively.

Separate tests covered the three R203 health bars, the two arrivals, the
shield and cloth, the leader's charge and the start of its ranged attack.
The evade effect creates ten emitters. Updating a collision particle still
stops at `002E2800`. In R604 a test moved the player into the original
trigger. The boss walked and selected a wall jump, stopping at `00240548`.
The R601 moving object now issues its PCM and ADX cues. Some reverb paths
remain incomplete.

These runs used a checkpoint, health assistance, a weakened boss, scripted
transitions and encounter skips. The R203 intro was marked watched and the
test left before finishing the fight. The R604 entrance and wall test was
separate from the traversal. The route still bypasses R102, R103, some
puzzles, the gondola and the final battles. No images were presented.
The unassisted New Game record remains the R103 twin fight.

源码 `cf535bcc` 通过 509 项常规测试和 20 项可选测试，11 个 Windows 目标均构建
成功。两次辅助测试都按相同顺序访问场景 86 次，保留六间房的 91 件
场景物件。表中统计的是同一敌人在游戏逻辑中连续存活的帧数。中断、
换对象或重新进房都会重新计数。两次分别运行 30,494 和 35,755 帧，
后者解码全部 5,260 帧片尾。第 20 槽两份 46,080 字节的存档仅时间戳和
校验值不同，原有三槽未变。读档回到 R100 后又分别运行 2,460 和 2,438 帧。

独立测试覆盖了 R203 三条血条、两名同伴入场、盾牌与布料、首领冲刺和
远程起手。闪避特效可创建十个发射器，粒子碰撞更新仍待接入。R604 单测和
传送到原触发区的测试都走到了首领选中墙跳的时刻，跳跃本身待接入。
R601 移动物件已有 PCM 与 ADX 音效，部分混响仍待处理。

辅助路线使用检查点、保命、削弱首领、定时转场和跳事件。R203 开场设为
已看，战斗结束前就离场。路线仍跳过 R102、R103、部分机关、缆车和最终战。
本轮没有显示游戏画面。普通新游戏无辅助路线仍验证到 R103 双首领战。

<a id="room-objects"></a>
## Six rooms with all placed objects / 六间房保留全部场景物件

Source `e7d1ebfd` passed 506 default and 20 optional native tests. All 11
Windows targets built. Two private Windows CPU runs visited the same 86
scenes in the [eight-stage route](#eight-stage-route). Neither run filtered
individual object types in these six rooms. We compared the original
placement counts by type with distinct live handles observed in each room.
The two runs both accounted for all 91 objects. This checks presence during a visit.
Breaking, picking up or using every object still needs play testing.

| Room / 房间 | Objects / 物件数 | Observed behavior / 验证内容 |
| --- | ---: | --- |
| R203 | 17 | Original room setup with the intro marked watched and three enemies cleared / 使用已看剧情、已清敌状态，执行原房间初始化 |
| R206 | 18 | Original setup with live enemies and puzzle pieces / 保留敌人和机关 |
| R608 | 13 | Bridge participant retained, three moving platforms and 27 collision quads / 保留桥上角色和三座浮台，离场释放 27 个碰撞面 |
| R601 | 13 | Cart and five doors present, door callback at tick 31 / 保留手推车和五扇门，第 31 帧调用门回调 |
| R604 | 20 | Arm and lighter present, early exit through the door callback / 保留机械臂和打火机，通过门回调提前离开 |
| R703 | 10 | Eight drums, chair and umbrella / 八个油桶、椅子和伞 |

| Run / 路线 | Total ticks / 总逻辑帧 | Staff movie frames / 片尾视频帧 | Final R100 updates / 读档后连续逻辑帧 |
| --- | ---: | ---: | ---: |
| Skip staff roll / 跳过片尾 | 30,494 | 0 | 2,474 |
| Decode staff roll / 解码片尾 | 35,755 | 5,260 | 2,533 |

Both runs wrote 46,080 bytes in isolated slot 20, preserving the three
existing saves. The files differed only in the real-time clock, accumulated
gameplay time (six ticks at 30 Hz) and checksum. The route still uses
checkpoint input, a health floor, reduced boss HP, forced doors, inventory
and event or encounter skips. It bypasses R102 and R103, some puzzles,
ambient effects, reverb, the gondola and the final fights. Longer holds
still stop at a sound request in R601 and the required boss in R604.
These runs had no graphics presentation. The unassisted New Game record
remains the R103 twins.

本次通过 506 项常规测试、20 项可选测试，11 个 Windows 目标均构建成功。
两次测试都在隔离存档中写入第 20 槽，原有三个存档未变。两份文件均为
46,080 字节，差异仅有存档时间、累计游戏时间（相差 0.2 秒）和校验值。
按镜像中的物件类型逐间核对独立编号，六间房合计 91 件全部在场。
物件的破坏、拾取和使用仍需逐项实测。路线使用检查点输入、锁血、
削弱首领、补给、开门和跳事件，仍跳过 R102、R103、部分机关与环境效果、
混响、缆车和最终战。延长停留时，R601 仍会停在声音请求，R604 仍需要
首领在场。此次测试没有显示画面，普通新游戏最远仍验证到 R103 双首领战。

<a id="eight-stage-route"></a>
## One assisted route across eight stages / 八章连续辅助测试

Source `ed73c6e1` passed 499 standard native tests and 20 opt-in checks.
All 11 Windows targets built. A separate Windows CPU probe followed the
same 86 visits to 62 distinct room IDs twice, with no terminal stop. Each
visit had at least one live update. The probe ran the native scheduler and
packet builders without displaying the game.

| Run / 测试 | Native ticks / 逻辑帧 | Staff video frames / 片尾视频帧 | Final live R100 updates / 读档后连续运行 | Wall time / 实测耗时 |
| --- | ---: | ---: | ---: | ---: |
| Skip staff roll / 跳过片尾 | 30,238 | 0 | 2,363 | 41.94 s |
| Decode staff roll / 解码片尾 | 35,499 | 5,260 | 2,351 | 46.56 s |

The runs match in room order and state transitions. Timing differs in
several rooms. Visit 83 (R023) ran for 4 or 5,265 live updates. Both
profiles added a 46,080-byte clear save to slot 20, preserved the three
existing saves and reloaded R100. Only the clock and checksum differed
between the new records.

**Test controls.** The route uses private checkpoint input, a health floor,
lower boss HP, supplied inventory, scripted movement, door timers and
defeated enemy masks. It goes from R101 to R104, then through selected
Stage 2 rooms to the Stage 3 map. Stage 6 visits R600 → R606 → R607 →
R608 → R603 → R601 → R605 → R604 → R602. The test bypasses the R608
bridge and floats, six R601 objects and two R604 objects. It leaves R601
before its timed spawn and requests the R604 exit on the first update.
Other shortcuts include puzzle flags, selected ambient and reverb bypasses,
story skips, R800's final exit without the gondola and the final battles.

**Independent checks.** With their real reverb tables, R803, R804 and
R805 each ran 2,458 consecutive updates on separate assisted entry tests.
The R604 chest checks reject swapped rewards. Its segment sound test covers
the authored row and strict boundary cases using direct projection.
Near-boundary rounding has not been compared to the original matrix path.
Without the early exit, the R604 task stops at REL `0x8D4`. The R608
area query continues on a miss and stops at `0x002DBE98` on a trigger.

**验证范围。** 同一套 Windows 原生代码完成了 499 项常规测试、20 项可选测试和
11 个 Windows 目标构建。两条私有测试路线都从标题出发，经过八章中选定的房间，
进入片尾、通关存档和标题，再读入 R100。两次都访问 62 个不同的房间编号，
共 86 次，每次至少有一帧实际更新。房间顺序与状态转换一致，部分等待时间不同。
两份第 20 槽存档均为 46,080 字节，仅时钟和校验值不同，原有三个存档保持不变。

**辅助条件。** 测试使用检查点输入、锁血、降低首领血量、补给、移动角色、
定时触发门、清敌和设置机关状态。第一章从 R101 跳到 R104，经过第二章的选定
房间和地图进入第三章。第六章沿上列九间房推进，跳过 R608 的桥与浮台、
R601 的六件物件和 R604 的两件物件。R601 在定时生成物件前离开，R604 在
第一帧申请出门。部分环境特效、混响、事件、缆车和最终战也被跳过。

**单独验证。** 保留真实混响表的 R803、R804、R805 开场各连续运行了 2,458 帧。
R604 能识别两个宝箱被调换的奖励。线段音源用直接投影计算，临界点舍入仍待与
原矩阵计算比对。取消提前离开时，R604 的任务停在 REL `0x8D4`。
R608 区域判定未命中可继续，命中后停在 `0x002DBE98`。以上长路线没有验证
画面、完整战斗或无辅助通关。普通新游戏仍验证到 R103 双首领战。

<a id="boss-returns"></a>
## Three arena returns and the R608 approach / 三座战斗房间与 R608 入口

Source `7eab6b3c` passed 490 standard and 20 opt-in native tests. All 11
Windows targets built. The following runs used a separate, assisted CPU
probe. They checked state and packets without presenting graphics.

* **Three doors and a clear save.** Starting at the title, the probe took
  a shortcut from R101 to R602. It passed through the Stage 7 rooms and
  R802, then went from R800 to R804, R805 and R803 in turn. Each branch
  used the post-introduction flag with enemies suppressed. The room tasks
  locked the exit, processed the no-live-enemy path, created message 1000
  and reopened JMP1. The authored doors returned to points 2, 4 and 6 in
  R800. The R803 object remained present. The probe used JMP7 directly
  instead of running the gondola event and skipped the final fights and story.
* **Two movie schedules.** Both runs wrote slot 20 and reloaded it from
  the title. The longer run decoded all 5,260 staff movie frames on an
  accelerated schedule. Its 12,654 ticks included 2,546 R100 updates.
  Skipping the roll gave 7,393 ticks with 2,571 R100 updates. The 27 room
  visits matched after allowing for variable exit waits, a difference of
  5,261 R023 updates and a common final window of 2,500 updates.
  Both 46,080-byte records passed validation and differed only at the
  timestamp and checksum. Three earlier slots were unchanged.
* **Stage 6.** A separate 41-visit route jumped from R101 to R300 and
  later ran R600, R606 and R607. The R600 pods released their own lights
  on exit. R607 loaded all 14 objects including both OL20 doors. With
  the bridge and floats suppressed, R608 stopped during loading at
  `0x002C3440`, tick 11,035. With the bridge present, object creation
  stopped at `0x0030FE68`. R608 had no playable updates.
* **Scope.** These routes use a health floor, enemy masks, event flags,
  timed interactions and door requests, result confirmations and selected
  audio, object and effect omissions. The long route skips the R600 exit
  scene, uses completed gates in R606 and R607, and omits R607 ambience.
  The arena route also omits three R703 prop types, selected ambience and
  reverb. A neutral extra poll followed the actual title reset and the
  display sampler used live DWM counters. The campaigns are separate.
  Ordinary New Game play is still verified only through the R103 twins.

### 中文记录

源码 `7eab6b3c` 通过 490 项常规和 20 项可选原生测试，11 个 Windows 目标
均构建成功。以下两条路线使用私有 CPU 测试程序，未显示游戏画面。

* 第一条从 R101 跳至 R602，经第七关和 R802 抵达 R800。依次进入 R804、
  R805 和 R803，使用演出后标记并清敌。脚本锁门、生成 1000 号提示、撤去
  遮挡层，再通过原门回到 R800 的 2、4、6 号点。R803 的物件完整保留。
  测试直接请求 7 号出口，跳过缆车演出、最终战及剧情。
* 两次测试均写入第 20 槽，返回标题后读回 R100。加速解码全部 5,260 帧片尾
  时共运行 12,654 帧，跳过时共 7,393 帧。逐次对照 27 次房间访问，扣除
  退出等待差异、片尾的 5,261 次更新，并取读档后共同的前 2,500 次更新，
  房间顺序与更新时长一致。两份 46,080 字节通关档均通过校验，仅时间与
  校验字段不同。原有三份存档未改动。
* 另一条从 R101 跳至 R300，累计访问 41 次房间。R600 的同类物件可独立
  释放各自的灯光。R607 的 14 个物件全部加载，包括两扇门。测试跳过 R600
  出口演出、预设 R606 和 R607 机关状态、关闭 R607 环境特效。R608 保留桥
  时停在物件创建，跳过桥与浮台后停在初始化，尚未进入可操作状态。
* 两条路线还使用锁血、清敌、事件标记、定时交互和门请求、自动确认以及部分
  音效和物件跳过。重置时根据实际请求补一次中立输入并采样桌面刷新。普通新
  游戏无辅助路线的验证点仍在 R103 双首领战。

<a id="clear-save"></a>
## Clear saves and reloads / 通关存档与重新读档

Source `fa25cfd4` passed 480 standard and 20 optional native tests. All
11 Windows targets built. The independent R407 shutter test also passed.
These are CPU replay results. No frames were presented to a player.

| Check | Full staff roll | Staff roll skipped | Result |
| --- | --- | --- | --- |
| Write, return to title, load | 8,954 ticks | 3,693 ticks | 1,963 active updates in R100 |
| Decline the save, return to title | 9,354 ticks | 4,093 ticks | 2,974 active title updates, no new record |

Both pairs had the same order of rooms, states and update counts after
accounting for 5,261 extra R023 updates. The test traveled from R101 to
R806, passed through R801, R023 and R022, then returned to R020. Private
controls skipped the bosses and story events, set triggers and checkpoints,
disabled selected ambient effects and confirmed prompts. The reset included an
explicit neutral pad poll and a Windows display field. Timed controller input
selected the new save from the title screen.

The two 46,080-byte records passed their individual checksums. Only the RTC
and checksum differed. Both have mode 1, one clear, R022 as the prior room,
R100 as the destination, reset timers and the disc's R100 starting pose.
The test wrote to empty slot 20 in a private copy. The three existing records
were unchanged. Separate runs of the stock CPU test each used one record and
timed inputs. Slot 20 entered R100 for 1,967 active updates. An ordinary
slot 1 control entered R102 for 1,355. Both runs reached their tick limits
with the host still running.

A different assisted run started at R602 after a direct jump. It continued
through R021, R002, R021, R004, R700, R702, R703, R701, R704 and R021
to R802 loading. Controls included enemy masks, tower and wave skips,
scripted exits, prompt confirmations and suppression of selected props,
effects and reverb. R700 and R702 still stop at effect drawing 2F3090
with ambient effects enabled. R700 reaches reinforcement 1ED8 with them
disabled. R704 with reverb stops at 2CE588. R802 with live enemies stops
during 23A creation at 2905D0. R600's pan and both gate types now initialize,
with the room script still pending in this build.

### 中文记录

在隔离存档目录中，R022 的结算分别走了保存和不保存两条分支。两条分支都经过
原生资源释放、返回标题和输入轮询。播放完整片尾与快跳相比，只有 R023 多了
5,261 次更新。第 20 槽的通关档通过校验，三个原有存档内容未变。选择不保存时没有
新增存档。同进程读回通关档后在 R100 连续运行 1,963 次更新。另起进程只保留一个
存档并关闭跳关辅助，通关档进入 R100，原普通档进入 R102。

片尾测试直达 R806，跳过最终战及剧情，并自动确认结算。另一条测试从 R602 经
第七关抵达 R802 加载，使用了跳过战斗、机关和部分特效、关闭混响等辅助。
这些结果验证了特定流程的衔接，完整战斗、连续通关与画面仍待验证。

<a id="staff-roll"></a>
## Staff roll and late stages / 片尾与后期关卡

Source `19af47df` passed 471 standard and 20 optional native tests.
All 11 Windows targets built. The runs below used private developer controls,
a local disc and the Windows CPU replay harness. No graphics were presented.

* **Ending.** Direct travel to R806, force the trigger and skip the first fight.
  Take the native transition to R801, suppress ambient effects, start with its
  checkpoint set, mark placements defeated and skip the closing event. R023
  selected the staff movie, waited for EOF, faded and handed off to R022.
  The test decoded 90 logo frames and 5,260 staff frames in 6.11 s. A second
  run skipped the reel and reached the same stop in 1.04 s. Both stop at
  R022 initialization (0x002C3440). CPU timing excludes actual playback.
* **Playback.** On `efe59ebe` the muted US staff reel delivered 5,260
  pictures to a test callback and 8,249,504 stereo sample frames to waveOut
  in 175.44 s. Video EOF and device completion were both observed.
* **Stage 5.** The R101 to R600 route now covers 36 completed visits,
  including repeated results rooms. It bypasses the cannon and rolling-ball
  sequences, selects doors and suppresses an R504 reverb request. Restoring
  that request can stop at 0x002CE588. R600 stops on object 41D.
  A separate R500 run kept all seven enemy rows for 759 room updates.
* **Stage 6 and 7 exits.** From an R602 checkpoint, the results and map
  path reaches R700. From R704 the short results path reaches R802 through
  the preload state. Both use defeated placements and skip story events.
  Keeping R802 enemies stops at type 23A.
* **Battle controls.** R806 waited 979 room updates for its trigger.
  Active enemy creation still stops at type 256 in R806 and 26A in R801.
  These tests establish neither playable final fights nor a continuous clear.

在 Windows 无画面回放中，测试从 R806 直达终盘，跳过两场战斗和剧情，
预置 R801 检查点并关闭该房间环境效果。R023 完整解码片尾后淡出，进入
R022 的初始化入口。完整解码用时 6.11 秒，跳过影片用时 1.04 秒。独立的
美版静音播放耗时 175.44 秒，视频与音频均正常结束。

第五关长路线跳过大炮、滚石和一次混响请求，在 R600 物件 41D 处停止。
第六、七关的独立检查点分别经结算进入 R700 和 R802。恢复敌人后仍有
创建缺口，尚未验证正常 Boss 战、连续通关或通关存档。详细条件和逐房间
更新次数见 [progress.json](progress.json)。

<a id="stage5-routes"></a>
## Stage 5 routes and Stage 6 loading / 第五关路线与第六关加载

Source `7d6c77d8` passed 463 standard and 20 optional tests. All 11 Windows
targets built. Each row below is a separate Windows CPU run using private
test controls. None presented graphics. See [the run records](progress.json)
for the complete room order, counts and stop addresses.

版本 `7d6c77d8` 已通过 463 项常规测试与 20 项可选测试，11 个 Windows
目标均构建成功。下表每行都是独立的辅助测试，未显示画面。

| Route / 路线 | Last verified result / 最后验证结果 |
| --- | --- |
| R101 → R300 → Stage 4 → R500 → R507 → R508 → R501 | 27 visits completed from R101. R501 Init stopped at tick 9,311 / 从 R101 起完成 27 次进出，停在 R501 初始化 |
| R101 → R503 → R506 → R505 | R503 and R506 ran 226 updates each. R505 Init stopped at tick 1,364 / 两个房间各更新 226 帧 |
| R101 → R509 → R506 → R505 | Same stop at tick 1,339 / 同样停在 R505 初始化 |
| R101 → R504 → R021 → R002 → R021 → R004 → R600 | Results and map ran. R600 stopped at object 3AE on tick 2,477 / 结算和地图已运行，停在 R600 物件 3AE |

The long route protected HP, supplied keys, marked enemies defeated, set
puzzle flags and triggered doors. The R407 shutter ran with attached audio.
The R508 bridge was preset for boarding. The shorter routes used a room
jump from R101. R506 used a progression preset. The R504 run started at
a checkpoint with the fight marked complete and skipped events 22–24.
Allowing R600 enemies stopped earlier at enemy 20D.

长路线使用了锁血、补钥匙、标记敌人已击败、预设机关和触发门等辅助。
R407 卷帘门运行了自身动作与声音，R508 预设了可登船状态。短路线从
R101 跳转，R506 预设进度。R504 从检查点起跑，标记战斗胜利并跳过
剧情 22–24。保留 R600 敌人时会更早停在敌人 20D。

R500 ran 763 updates with six attackers. Adding the hostage now reaches
the first attached effect on part 10. R507 ran 782 updates with enemies
cleared. With enemy placements enabled it stopped at 21A. These tests do
not establish a playable campaign or a continuous Stage 5 clear.

R500 保留六名敌人时更新了 763 帧，加入人质后停在部位 10 的附着特效。
R507 清场时更新了 782 帧，保留敌人时停在 21A。第五关连续通关和完整
游戏的可玩性仍待验证。

<a id="stage5-entry"></a>
## Assisted route to Stage 5 / 辅助路线进入第五关

Source `091c5333` passed 459 standard and 20 optional tests. All eleven
Windows targets built. The following CPU runs had no graphics presentation.

**Route** / **路线**

R101 → R300 → R303 → R304 → R305 → R302 → R021 → R002 → R021 → R004
→ R400 → R402 → R408 → R403 → R404 → R405 → R409 → R406 → R407 → R401
→ R021 → R002 → R021 → R008 → R500 → R507.

All 25 visits before R507 loaded, updated and exited in order. Both R002
visits also preloaded. The five R404 presses and R405 and R409 room
initializers ran. R500 placed all 16 objects and ran the opening tasks.

| Test / 测试 | Result / 结果 |
| --- | --- |
| R500 cleared, exit confirmed / 清场后确认出门 | 367 updates, then R507 object 430 at tick 8,671 / 更新后停在 R507 物件 430 |
| R500 cleared, stay / 清场后停留 | 1,530 updates, ticks 8,264–9,793 / 连续更新 |
| Six attackers / 仅保留六名敌人 | All six entered, first Move stopped at 20FBB8 / 生成成功，首次更新受阻 |
| All seven actors / 七名角色全开 | EMA2 hostage setup at 2905D0 / 人质初始化受阻 |

Private test controls traveled from R101 to R300, reset placement pages in
memory, protected HP, supplied keys, triggered actions and confirmed menus.
They skipped selected story events, held or marked encounters as won and
preset switches and lifts. R405 used the indexed exit before its story
event. R407 bypassed shutter movement. The tests establish room transfers
and lifecycle handling. Normal play through those chapters is still open.

The object dispatch audit caught incorrect creator bindings. After these
corrections, the old New Game recording ended at tick 49,928 in R102
with 0 HP, one defeat credited, retry ready and zero continues. The
old exit schedule matched 53 of 66 entries. Its last 13 assume entry to
R103, so cleanup failed. Replaying only the schedule through R102 consumed
53 of 53 entries and cleaned up successfully. All 49,928 logged native
states matched the first run. Neither replay completed the gameplay probe.

`091c5333` 通过 459 项常规和 20 项可选检查，11 个 Windows 目标构建成功。
上述路线在进入 R507 前逐一核对了 25 次加载、更新和退出，两次 R002 均预载。
R404 的五台压力机、R405 与 R409 的房间初始化均已执行。R500 完成全部 16 个
物件的生成并调度开场任务。

测试从 R101 直达 R300，重置内存中的放置记录，锁血、补钥匙、自动触发门并
确认菜单。部分剧情、战斗和机关用了预设状态。R405 直接调用出口，R407
跳过卷闸门运动。结果只验证房间切换与资源生命周期，未显示画面，未验证正常通关。

核对原版物件分派表并纠正绑定后，旧的新游戏输入在第 49,928 帧停在 R102，
玩家生命为零，击倒一人，可以重试，未续关。原声音时序表只匹配 53/66 条，
后 13 条依赖进入 R103，退出校验失败。仅保留到 R102 为止的声音时序后，
53 条全部匹配，清理成功。两次全部 49,928 条逐帧状态一致，均未完成原测试目标。

<a id="stage4-approach"></a>
## Stage 3 results and the factory approach / 第三关结算与第四关入口

Source `8625d4d7` passed 454 standard and 20 optional tests across
400 native modules. All eleven Windows targets built. These were Windows
CPU replays with private controls and no graphics presentation.

| Route / 路线 | Verified result / 验证结果 |
| --- | --- |
| R300 → R303 → R304 → R305 → R302 → R021 | 3,217 consecutive updates in results / 结算连续更新 3,217 帧 |
| Same route, then / 续接 R002 → R021 → R004 → R400 → R402 → R408 | R400 × 367, R402 × 360, R408 loading / 加载 3,945–3,956 |
| R402 → R408 | R402 × 361, same loading stop / 同一加载停点 |
| Direct / 直达 R400, R402, R404 | 2,037 / 838 / 912 updates respectively / 分别连续更新 |

The long route traveled from R101 to R300, reset destination placement
pages in memory, protected player HP and supplied keys. It invoked gate
and door actions with scripted confirmations. R303 skipped the intro.
R302 kept the boss registered, held its movement, marked the boss dead
and treated the two events as seen. The next two interludes and R400
intro were skipped. The test marked the R400, R402 and R408 enemy rows
defeated. R408 loaded its 16 object placements and stopped at room init
`002C3440`. No normal boss victory or persistent save was verified.

The direct R404 run kept its enemies and ambient effects. Its press
tests also exercised impact particles, sound and recovery. With R302
boss movement enabled and the intro skipped, the first hit reached
the player damage routine at `0012C0F8`. Playing the intro instead
reached an unfinished effect at `002FACA8`. R400 still needs EV40
and enemy 210. R402 and R408 still need their 20A groups.

长路线从 R101 跳到 R300，在内存中重置目标房间的布置，保护玩家生命值，
提供钥匙，调用门的原始回调并输入确认。R303 跳过开场。R302 保留 Boss
实体，暂停其移动，再设置死亡与两段剧情已看标记。随后跳过两段过场和
R400 开场，将 R400、R402 和 R408 的敌人标为已击败。R408 已处理全部
16 个物件，停在房间初始化 `002C3440`。尚未验证正常击败 Boss 和存档衔接。

直接进入 R404 时保留了敌人和环境特效。独立测试还覆盖压力机撞击、粒子、
声音和复位。R302 跳过开场、开启 Boss 行动后，第一次命中到达玩家受击逻辑
`0012C0F8`。正常播放开场则停在特效 `002FACA8`。R400 的 EV40 和 210
敌人，以及 R402 和 R408 的 20A 敌人仍待接入。

<a id="stage3-doors"></a>
## Four Stage 3 doors / 第三关连续通过四道门

Source `b898f707` passed 449 standard and 20 optional checks across 400
native modules. All 11 Windows targets built. The private CPU tests used
that source with an assistance and logging overlay. They started from
R101 via direct travel, initialized fresh destination placements in RAM,
and used developer health and inventory controls. The long route skipped
the R303 intro, enemies and boss tasks. The test invoked gate and door
callbacks and supplied confirmation input. The game handled the key
deductions, loading, updates and exits.

| Room / 房间 | First load tick / 加载起始帧 | Updates before exit / 退出前更新帧数 |
|---|---|---|
| R300 | 849 | 376 |
| R303 | 1,290 | 376 |
| R304 | 1,702 | 382 |
| R305 | 2,144 | 376 |
| R302 | 2,557 | Loading stopped at tick 2,578 / 加载停在第 2,578 帧 |

The last stop was the first R302 enemy, kind `0x252` at `0x002905D0`.
A separate pass ended in R305 with 1,331 consecutive updates. Direct R304
and R305 tests completed 903 and 2,276 updates. Starting in R304 with
enemy movement enabled, an assisted door test ran 1,435 updates in R305.
The room logic now drives 27 Chihuahua actors with separate frame-byte
and MT random draws, including waiting, turning, running and returning.
These CPU runs leave graphics, player-controlled clears and ordinary
save continuity through these rooms unverified.

源码 `b898f707` 的 400 个原生模块通过了 449 项常规检查和 20 项可选检查，
11 个 Windows 目标均构建成功。私有测试从 R101 跳到指定房间，在内存中
初始化目标房间的布置，使用生命值保护和道具补给。长路线跳过了 R303
开场、敌人和 Boss 任务。测试主动触发门的回调并输入确认，游戏执行扣钥匙、
加载、更新与退出。R302 首个敌人 `0x252` 在 `0x002905D0` 停住。

另一次长路线停留在 R305 连续运行了 1,331 帧。直接进入 R304、R305 分别
运行了 903 和 2,276 帧。从 R304 带正常行动的敌人过门后，R305 连续运行
1,435 帧。房间逻辑已驱动 27 只小狗的等待、转向、奔跑与返回动作。
这批测试尚未验证画面、玩家自主过关或连续存档的正确性。

<a id="stage3-updates"></a>
## Live room updates in Stage 3 / 第三关房间持续运行

Source `7aac483d` passed 447 standard and 20 optional tests. All eleven
Windows targets built. Separate Windows CPU runs used private diagnostic
overlays on the same game code. Each interval below contains consecutive
state 4 ticks with no reported stop. All three ran to the prescribed limit.

| Arrival | Room | Inclusive ticks | Updates |
| --- | --- | --- | ---: |
| Stage 2 results, save, results and map | R300 | 13152–14593 | 1,442 |
| Direct jump from the R101 test capture | R300 | 896–1793 | 898 |
| Direct jump from the R101 test capture | R206 | 880–1793 | 914 |

The long route supplied inventory, protected the last HP, reduced boss HP,
moved the player and skipped objectives, room tasks, encounters and selected
event playback. The direct route reset the destination's placement page in
memory. Both kept R300's initial enemy and object placement enabled. The
room installed its door, roof and defeat-count tasks, and the EMAD actor
played its room cue. Separate R304 and R305 runs completed placement and
stopped at scenario initialization. The tests did not check presentation,
ordinary combat completion or an unassisted route through Stage 2.

第三关首间的两次测试均保留初始敌人和场景物件。长路线使用锁血、补给、
降低首领血量、传送和跳过部分目标、战斗及剧情等辅助，短路线只在内存中重置
目标房间的数据。R206 单独跑了 914 帧。R304 和 R305 已完成初始配置，停在
场景脚本入口。以上记录只验证了逻辑运行，画面和无辅助通关仍待验证。

<a id="stage3-loading"></a>
## First Stage 3 load / 首次进入第三关加载流程

Source `9e745d56` passed 446 standard and 20 opt-in tests. All eleven
Windows targets built. The following Windows CPU runs used separate private
test setups without graphics presentation.

* On `11bb3352`, the test held the player's last HP, reduced boss HP,
  moved the player and bypassed objectives, selected room tasks and enemy
  groups. It skipped EV09 through EV12 playback. From the Stage 2 results
  it followed R021 → R002 → R021 → R003 → R300. The Stage 3 room module
  loaded and ran pre-initialization. Mesh setup stopped at `0x0031D3D0`.
* On `1d4aa16e`, a direct exit from R205 kept R203 object and enemy
  placement active. It initialized 17 objects and three enemies, then
  stopped on the first 0x20B enemy's movement. Ambient effects were disabled.
* On `9e745d56`, the R205 gate callbacks consumed two supplied keys.
  The exit led to R110 and stopped at the EV03 callback `0x00296CFC`.
  A separate Windows rendering check confirmed that the R110 depth clear
  preserves color and alpha.

The new `tools/room-profiles.py` checks overlay identities against the
main executable. A match establishes which module to load. Each room's
behavior still needs native code and runtime verification. The last
unassisted New Game record remains the R103 twin fight.

`9e745d56` 通过 446 项常规测试、20 项可选测试和 11 个 Windows 构建。
以下是分别执行的 Windows CPU 测试，均使用本地辅助，未输出新关卡画面。

* `11bb3352` 保留玩家最后一点体力，调低首领体力，移动玩家并跳过部分目标、
  房间任务、敌人和 EV09 至 EV12 的播放。第二关结算后，游戏经 R021 → R002 →
  R021 → R003 到达 R300。第三关模块加载和预初始化通过，网格设置停在 `0x0031D3D0`。
* `1d4aa16e` 从 R205 快速进入 R203，关闭环境特效，保留物件和敌人配置。
  17 件物件与 3 名敌人完成初始化，停在首名 0x20B 敌人的移动逻辑。
* `9e745d56` 在 R205 为玩家提供两把钥匙，原门锁回调将它们用完。出门后到达
  R110，停在 EV03 回调 `0x00296CFC`。单独的 Windows 渲染测试确认清除深度后
  颜色和透明度保持不变。

新工具 `tools/room-profiles.py` 用主程序核对房间模块身份。房间逻辑仍需分别恢复
和验证。无辅助新游戏最远实测为 R103 双人战。

<a id="stage2-branches"></a>
## Stage 2 bomb encounter and room exits / 第二关炸弹战和房间切换

Source `7c77719b` passed 446 native tests and all 20 opt-in checks.
The Windows program and ten diagnostic targets built from the same source.
Separate Windows CPU runs used private development assists and no graphics
presentation. They cover two branches of Stage 2.

* **R204 encounter.** With both R200 catapults present, the room unloaded
  and the next room started. The EV2C introduction played through actor
  cleanup. The encounter spawned six enemies and ignited the bombs. The run
  stopped during the first armed enemy's movement before the fight was over.
* **R204 → R201 → R205.** Skipping the bomb objective and intermediate
  triggers, a test supplied a key and positioned the player at the gate.
  The game consumed the key and entered R201 with five enemies and 30 room
  objects. With R201 machinery and area setup bypassed, a direct call to
  the original exit handler unloaded R201 and reached the first enemy
  placement in R205. The route still needs the machinery, objective and
  ordinary player-driven transitions.

The unaided New Game record remains [the R103 twins](#stage2-gates).
Test-only warps, inventory edits, damage limits and encounter skips stay
outside the public executable.

源码 `7c77719b` 通过 446 项原生测试和全部 20 项附加检查，同一份源码构建了
Windows 主程序和 10 个诊断目标。两条路线分别在 Windows 上用 CPU 测试，
使用了开发辅助，未验证画面。

* **R204 炸弹战**　R200 的两台投石器都在场时已能完成卸载。R204 开场事件
  EV2C 播放完毕并清理了演员，随后生成 6 名敌人并点燃炸弹。测试停在第一名
  持武器敌人的动作中，战斗尚未结束。
* **R204 → R201 → R205**　跳过炸弹任务和中间触发区、给钥匙并传送到门口后，
  游戏扣除钥匙并进入 R201，加载了 5 名敌人和 30 个场景物件。测试跳过 R201
  机械装置和区域触发设置，直接调用原版出口逻辑，完成卸载并开始加载 R205
  的首名敌人。仍需补齐装置、任务和正常操作下的切换。

无辅助新游戏仍以 R103 双头目战为已验证进度。传送、修改道具、限制伤害和
跳过战斗均只用于私有测试。

<a id="stage2-gates"></a>
## Stage 1 results and the Stage 2 gates / 第一关结算和第二关的两道门

The ordinary Windows build and the development route have different limits.
The clean source snapshot `558a6b04` passed 446 native tests and 20 additional
checks. All 11 Windows targets built. The following runs identify the tested
branches separately.

* **New Game, no assists.** In addition to the CPU runs below, a muted
  Direct3D 11 replay on `83489db6` matched the player state for 49,928 ticks
  and 233,253 enemy records. Fifteen selected frames had world and presentation
  readbacks. The camera was obstructed in two knockdown views. The R103 twins
  were still alive. Audio output and a continuous clear remain unverified.
* **Save and load.** An assisted route wrote an isolated slot. The ordinary
  executable loaded a copy through the title screen and reached the R104
  introduction at 51 HP and 3,300 G. This did not test regaining control.
* **Development route.** Separate local runs used a survivable damage floor,
  supplied keys, repositioning and a shortened boss fight. The R104 hit,
  prop destruction and reward ran through the game's own logic. From R104
  the route ran R021 → R002 → R021 → R003 → R200. A build based on
  `12a60223` reached R200 State 4 at local tick 11,316.
* **Gates.** The first R200 gate spent two keys. The second kept two keys
  and stayed locked. With three keys it consumed them and requested R204.
  The two-catapult run stopped during effect cleanup. Suppressing the second
  catapult in an isolated diagnostic reached R204 loading, before control.
  The test assists are absent from the published program.

普通版与辅助测试的进度分开记录。干净快照 `558a6b04` 通过 446 项原生测试和
20 项附加检查，11 个 Windows 目标均构建成功。各段实测使用的版本和条件如下。

* **无辅助新游戏。** 除下文的 CPU 回放外，`83489db6` 的静音 Direct3D 11 回放
  核对了 49,928 步玩家状态和 233,253 条敌人记录。抽查了 15 帧的场景和呈现画面。
  两处倒地镜头有遮挡。R103 两名头目仍存活，实际声音和连续通关仍待验证。
* **存取档。** 辅助路线写入独立存档。普通程序从标题界面读取副本，进入 R104
  开场，生命 51，持有 3,300 G。该检查截止时尚未验证恢复操控。
* **开发路线。** 分段使用保留最后一点生命、补钥匙、调整站位和缩短头目战等手段。
  R104 的命中、物件破坏和掉落仍走游戏逻辑。之后依次经过 R021、R002、R021、
  R003，进入 R200。基于 `12a60223` 的测试在局部第 11,316 步进入 R200 状态 4。
* **两道门。** R200 第一道门消耗两把钥匙。第二道门在只有两把时保持上锁且不扣除，
  三把时全部扣除并请求进入 R204。两台投石器都在时，退场卡在特效清理。
  单独跳过第二台的诊断进入了 R204 加载阶段，尚未验证操作。公开程序不含上述辅助。

<a id="r103-eight-twins"></a>
## Eight defeats and the twin fight / 八名敌人退场，进入双头目战

Two clean Windows CPU runs on `83489db6` started from New Game without a
memory card. They reached R103 at tick 43,416 with 1 HP and no continues.
Both stopped at the selected bound of 49,928 with 31 HP and 2,900 G.
The bosses started at 621 HP each. Enemy 0 had 376 HP left and enemy 1
had 352. This route has yet to finish the fight or verify the exit.

在 `83489db6` 上，两次 Windows CPU 回放均从无记忆卡的新游戏开始，
全程未续关。主角以 1 点生命在第 43,416 步进入 R103，到预定终点
49,928 步时剩 31 点生命，持有 2,900 G。两名头目初始生命均为 621 点，
此时 0 号剩 376 点，1 号剩 352 点。这条路线还需打完双头目战并验证出口。

| Enemy / 敌人编号 | Zero HP / 生命归零 | First positive script check / 剧情首次确认 | First absent / 首次退场 |
| --- | ---: | ---: | ---: |
| 2 | 44,655 | 44,786 | 44,828 |
| 3 | 44,655 | 44,774 | 44,816 |
| 6 | 45,082 | 45,204 | 45,246 |
| 7 | 45,082 | 45,214 | 45,256 |
| 5 | 45,920 | 46,299 | 46,078 |
| 4 | 46,202 | 46,299 | 46,458 |
| 9 | 47,877 | 48,530 | 48,015 |
| 8 | 48,472 | 48,530 | 48,631 |

The script marked the reinforcements ready at 46,416 and the bosses
ready at 48,589. The last reinforcement stayed in the roster for another
42 ticks. The two healing pickups raised HP from 1 to 21 at 46,501 and
from 1 to 31 at 48,614.

剧情在第 46,416 步确认增援就绪，第 48,589 步确认两名头目就绪。
此时最后一名增援仍在角色列表中，42 步后才退场。主角两次拾取回血道具，
在第 46,501 步从 1 点回到 21 点，又在第 48,614 步从 1 点回到 31 点。

Each run matched the diagnostic replay from 36,470 through 49,928 across
13,459 complete states, 82,690 enemy records and 13,458 input intervals.
All 21 observed R103 script callbacks matched between boots. Device
queue counts differed while the sound readiness values seen by the game
agreed. The 446 standard and 20 optional tests passed. The Windows game
and ten tools built from that revision. Graphics, audible playback,
persistent saves and later play still need verification on this route.

两次回放分别与诊断回放逐步比对，范围为第 36,470 至 49,928 步，每次覆盖
13,459 个完整状态、82,690 条敌人记录和 13,458 个输入区间。两次从启动开始的
回放中，R103 的 21 次剧情回调一致。音效队列数量有差异，游戏读取到的就绪
结果一致。446 项常规测试和 20 项可选测试均通过。Windows 主程序和十项工具
由同一版源码构建。这条路线仍需验证画面、实际播放的声音、持久化存读档及后续流程。

<a id="r103-six-no-continue"></a>
## No continues through six defeats in each room / 未续关打倒 R102、R103 各六名敌人

Two Windows CPU runs started from New Game without a memory card on
`1ace940b`. Restoring both original stun tables changed later random
draws. The earlier R101 card route remains evidence for its listed
builds. We rebuilt the controls through R102 and R103 and checked the
new route from boot.

在 `1ace940b` 上，两次 Windows CPU 回放均从无记忆卡的新游戏开始。
恢复原版两张眩晕判定表后，后续随机数序列发生了变化。旧版 R101 收集钥匙卡的
记录仍对应各自的版本。本轮重新规划了 R102 和 R103 的操作，并从启动开始复验。

R102 registered the sixth required defeat at tick 42,127. Money rose
from 1,300 to 1,800 at 42,152 and to 2,000 at 42,414. The player entered
R103 at 43,416 with 1 HP. Two roulette attacks took down the first two
pairs. Heat and ordinary kicks finished the third pair.

R102 在第 42,127 步登记了第六次目标击倒。第 42,152 步和第 42,414 步，
持有金钱从 1,300 增至 1,800，再增至 2,000。玩家带着 1 点生命在第 43,416 步
进入 R103。两次轮盘技分别打倒前两组敌人，随后用爆气和普通踢击打倒第三组。

| R103 enemy / 敌人编号 | Zero HP / 生命归零 | First positive defeat check / 剧情首次确认 | First absent / 首次退场 |
| --- | ---: | ---: | ---: |
| 2 | 44,655 | 44,786 | 44,828 |
| 3 | 44,655 | 44,774 | 44,816 |
| 6 | 45,082 | 45,204 | 45,246 |
| 7 | 45,082 | 45,214 | 45,256 |
| 5 | 45,920 | 46,271 | 46,078 |
| 4 | 46,174 | 46,271 | 46,430 |

The script counted six defeats at 46,271. Both reinforcements were
ready at 46,388, before enemy 4 left the roster. At the chosen end
tick of 46,482 the player still had 1 HP, enemies 8 and 9 had 322 HP
each, and the two bosses had 621 HP each. The fight remains open.

剧情在第 46,271 步确认六人均已被打倒。第 46,388 步两名援兵就绪时，4 号仍在
敌人名单中。验证主动截止于第 46,482 步。此时玩家剩 1 点生命，8、9 号援兵
各有 322 点生命，两名首领各有 621 点生命，战斗尚未结束。

Each run matched the diagnostic replay across 10,013 complete snapshots
from 36,470 through 46,482, including 72,146 individual enemy records.
Both boot runs produced identical room script callbacks. Audio queue
depth varied while the game saw the same readiness results. All 446 default
and 20 optional native tests passed. The Windows program and ten tools
built on the same source. Rendering, live audio, persistent save and load,
and the rest of this route still need verification.

每次从启动开始的回放都与诊断回放逐步比对了第 36,470 至 46,482 步的
10,013 个完整状态，包含 72,146 条敌人记录。两次从启动开始的回放中，剧情回调一致。
音频队列长度有差异，游戏读取到的就绪结果一致。
446 项常规测试和 20 项可选测试均通过，Windows 主程序与十项工具来自同一版源码。
本版仍需验证画面、实际播放的声音、持久化存读档和后续流程。

<a id="r101-wave-three"></a>
## All eight enemies retired in wave three / R101 第三波八名敌人均已退场

Two Windows CPU replays on `036a6119` started from New Game without
a memory card. Both reached the third wave at tick 66,785 with two
keycards and 7 HP. A pickup restored 20 HP at 67,160. At 67,589 the
player dropped to 1 HP. Both routes reached the fourth wave without
a continue. The last enemy in wave three fell to a blast on route A
and a kick on route B. The table separates zero HP from the first
complete roster that no longer includes the actor.

两次 Windows CPU 回放使用 `036a6119`，均从新游戏开始，未加载记忆卡。
第 66,785 步进入第三波，玩家持有两张钥匙卡，剩 7 点生命。第 67,160 步
拾取道具后恢复至 27 点，第 67,589 步受伤后剩 1 点。两次都未续关。
第三波最后一人分别死于爆炸和踢击。下表区分生命归零和首次从完整名单消失的时间。

| Enemy / 敌人 | Zero HP / 生命归零 | First absent / 首次退场 |
| --- | ---: | ---: |
| 28 | 66,944 | 67,113 |
| 29 | 66,996 | 67,174 |
| 26 | 67,048 | 67,170 |
| 36 | 67,266 | 67,411 |
| 35 | 67,484 | 67,714 |
| 34 | 67,588 | 67,717 |
| 27 | 67,589 | 67,734 |
| 37 · A | 67,845 | 67,981 |
| 37 · B | 68,067 | 68,196 |

All three equipped placements (30, 31 and 38) entered with 322 HP each,
landed and pursued the player. The higher difficulty adds 31. Both runs
stopped at `002311A8` when 30 started a partner response. From tick
66,877 the two runs matched their respective diagnostic traces for
player state, random state, roster and individual enemies.

第四波 30、31、38 号各有 322 点生命，均已落地并追击玩家。31 号在较高难度下
加入。两次回放都在 30 号开始响应同伴时停在 `002311A8`。从第 66,877 步起，
玩家状态、随机数、敌人名单和单个敌人的记录均与各自的短回放逐步吻合。

| Route / 路线 | Wave four / 第四波登场 | First stop / 停止步 | Matched steps / 比对步数 | Enemy records / 敌人记录 |
| --- | ---: | ---: | ---: | ---: |
| A | 68,008 | 68,134 | 1,258 | 5,376 |
| B | 68,214 | 68,335 | 1,459 | 5,576 |

The native test suite passed 446 standard and 20 optional tests. The
Windows program and ten tools built from the same source. Graphics on
this route were last checked through tick 51,458 on `78740e1f`.
The fourth fight, third card, gate, live presentation and persistent
save and load need further verification.

446 项常规测试和 20 项可选测试均通过。Windows 主程序及十项工具使用同一版源码构建。
这条路线的图形验证仍停在 `78740e1f` 的第 51,458 步。第四波战斗、第三张卡、
开门、实时画面和声音、存档读取仍待验证。

<a id="r101-wave-two"></a>
## R101 second wave cleared / R101 第二波战斗结束

Two Windows CPU runs on `2747f475` started from New Game without
a memory card. Both collected the second card at tick 62,793 and entered
wave two at 65,862. The player retained 7 HP without a continue.
The last enemy reached zero HP at the same tick in both runs.
Different follow-up inputs changed when the actor left the roster.

两次原生 Windows CPU 回放均从新游戏开始，未加载记忆卡，全程未续关。两次都在
第 62,793 步拿到第二张卡，第 65,862 步进入第二波。玩家剩余 7 点生命。
最后一名敌人生命归零的时间相同，后续输入不同，敌人实际退场的时间也不同。

| Enemy / 敌人 | Initial HP / 初始生命 | Zero HP / 生命归零 | First absent / 首次离场 |
| --- | ---: | ---: | ---: |
| 25 | 74 | 66,153 | 66,293 |
| 24 | 74 | 66,244 | 66,395 |
| 33 | 148 | 66,576 | 66,767 or 66,914 |

Wave three placed eight MD3 actors with 37 HP each. Each had a
distinct handle and passed all four entrance phases. From tick 65,837,
each run matched its own diagnostic replay for player state, random
state, roster and individual enemy records.

第三波同时出现八名敌人，每名 37 点生命，八个对象的句柄互不重复，均经历了
四个登场阶段。从第 65,837 步起，两条路线分别与对应的短回放逐步比对，
玩家状态、随机数状态、敌人名单与逐个敌人的记录均一致。

| Route / 路线 | Third wave / 第三波登场 | Matched steps / 匹配步数 | Enemy records / 敌人记录 | First unhandled action / 首个未处理动作 |
| --- | ---: | ---: | ---: | --- |
| Lunge / 冲刺 | 66,785 | 1,053 | 2,708 | 66,889 · `0020A178` · player kick against enemy 26 / 玩家踢中 26 号 |
| Grab / 抓取 | 66,941 | 1,163 | 2,487 | 66,999 · `0026F1D8` · enemy 29 checks a follow-up / 29 号检查后续动作 |

All 446 standard and 20 additional native tests passed. The main
executable and ten Windows tools were checked against the same source.
These runs generated drawing commands without presenting graphics.
The fight, third card, gate, later progression, displayed output,
live audio and persistent saves still need verification.

同一版源码的 446 项常规测试、20 项附加测试全部通过，主程序与十个 Windows
工具均已核验。回放生成了绘制指令，未显示图像。余下战斗、第三张卡、大门、
后续流程、实际画面、实机声音与存读档仍待验证。

<a id="r101-wave-one"></a>
## R101 first wave cleared / R101 第一波战斗结束

Two independent Windows CPU replays on `558891fd` started from New Game
with identical controls, no memory card and no continues. Both collected
two cards at ticks 59,526 and 62,793. A detour restored 60 HP before the door.
The runs agreed through the stop. A separate diagnostic replay matched
1,124 consecutive player states and rosters and 2,529 enemy records in
each run from tick 64,747 through 65,870.

两次独立的 Windows CPU 回放均从新游戏开始，使用同一组输入，全程未使用
记忆卡或续关。玩家在第 59,526 步和第 62,793 步分别取得一张钥匙卡，进门前
绕路回复了 60 点生命。两次回放的状态记录一致。另一次短回放与两次完整回放
分别核对，第 64,747 至 65,870 步的 1,124 组玩家状态、敌人名单以及 2,529 条
敌人记录均吻合。

| Tick / 步 | Event / 事件 |
| ---: | --- |
| 64,381 / 64,390 | Two pickups restore HP from 1 to 31 to 61 / 两次拾取后，生命从 1 升至 31，再升至 61 |
| 64,661 / 64,663 | Side door opens and nine street actors leave / 通过侧门，街上九个对象退场 |
| 64,678 | First wave enters with 74 HP each / 第一波三人登场，各有 74 点生命 |
| 65,249 / 65,377 | Enemy 23 reaches zero HP and leaves / 23 号生命归零，随后退场 |
| 65,397 / 65,525 | Enemy 22 reaches zero HP and leaves / 22 号生命归零，随后退场 |
| 65,716 / 65,844 | Enemy 32 reaches zero HP and leaves / 32 号生命归零，随后退场 |
| 65,862 | Second wave enters with 74, 74 and 148 HP / 第二波三人登场，生命分别为 74、74、148 |
| 65,870 | Enemy 33 requests bank 7, program 6 at `002CBF78` / 33 号请求登场语音，回放在此暂停 |

The same source passed 446 standard and 20 optional native tests. The
main Windows program and ten tools were built and checked. The remaining
three waves, third card, main gate, rendered and audible output here,
persistent saves and later gameplay still need verification.

同一版源码通过了 446 项常规测试和 20 项可选测试。已构建并核对 Windows 主程序
和 10 个工具。其余三波战斗、第三张卡、主门、这一段的画面和声音、持久存读档及
后续流程仍待验证。

<a id="r101-side-arena"></a>
## R101 side arena / R101 侧门战斗区

Two independent Windows CPU runs on `1dcab74f` used identical inputs
from New Game without a memory card. Both collected cards at 59,526 and
62,793 and reached the side arena with 1 HP, two cards and no continues.
The two runs agreed through the stop. For each run, a shorter diagnostic
replay also matched all 177 player states, 177 rosters and 747 individual
enemy records from 64,277 through 64,453.

| Tick / 步 | Observation / 观测结果 |
| ---: | --- |
| 64,319 | Player reaches the side door / 吉恩进入侧门，位置约为 (−9.38, 0, −32.22) |
| 64,320 | Nine street actors remain, including the 330 HP demon / 街上还有 9 个对象，恶魔剩 330 点生命 |
| 64,321 | Street roster clears / 原有对象全部退场 |
| 64,336 | First wave appears, three enemies at 74 HP each / 第一波 3 名敌人登场，各有 74 点生命 |
| 64,453 | Pursuit to partner action stops at `002311A8` / 追赶转配合攻击的动作切换尚未完成 |

两次 Windows CPU 回放都从无记忆卡的新游戏开始，使用相同输入，未续关。
第 59,526 和 62,793 步各拿到一张卡。进入侧门后仍有两张卡和 1 点生命。
两次回放到停止位置的记录一致。过门前后另用短回放逐帧核对了 177 帧玩家状态、
177 份对象名单及 747 条敌人状态。

The same source passed 446 standard and 20 optional tests. The main program
and ten Windows tools were built and checked. The third card, the main gate,
rendering and audio here, persistent saves and later play remain unverified.

同一版源码通过了 446 项常规测试和 20 项可选测试。已构建并核对主程序和 10 个
Windows 工具。第三张卡、主门、这一段的画面和声音、持久存读档及后续流程仍待验证。

<a id="r101-cards"></a>
## R101 second keycard / R101 第二张钥匙卡

Two Windows CPU replays on `5bce1db6` used identical inputs from New Game
with no memory card and no continues. The first keycard entered the
inventory at tick 59,526. The second carrier's landing triggered a demon
spawn before the carrier left the roster. The card count changed during
that overlap and stayed at two through the stop.

| Tick / 步 | Observed change / 观测结果 | HP / 玩家生命 | Cards / 卡数 |
| ---: | --- | ---: | ---: |
| 62,729 | Carrier has 4 HP left / 持卡敌人剩 4 点生命 | 11 | 1 |
| 62,732 | Carrier reaches zero HP / 持卡敌人生命归零 | 11 | 1 |
| 62,746 | Player takes damage / 玩家受击 | 1 | 1 |
| 62,767 | One 330 HP demon appears / 一只 330 点生命的恶魔登场 | 1 | 1 |
| 62,793 | Second award and inventory change / 第二次拾卡，背包数量同步增加 | 1 | 2 |
| 62,810 | Carrier leaves the roster / 持卡敌人退场 | 1 | 2 |
| 62,886 | Unfinished retreat at `00217980` / 恶魔后撤逻辑尚未完成 | 1 | 2 |

The same source passed 446 standard and 20 opt-in native tests. The main
Windows executable and ten tools were built and checked. Gate use, rendering
and audible output here, persistent save/load and later play remain unverified.

两次 Windows CPU 回放都以相同操作从无记忆卡的新游戏开始，全程未续关。第 59,526 步
拿到第一张卡。持卡敌人倒地后，恶魔先登场，玩家随后拿到第二张卡，最后持卡敌人才退场。
直到停止，背包里一直有两张卡。同一版本通过 446 项常规测试与 20 项可选测试，
并核对了 Windows 主程序和 10 个工具的构建结果。仍需验证开门、这段的画面与可听声音、
存读档以及后续流程。

<a id="r101-upper"></a>
## R101 upper room / R101 楼上区域

On `04d17a61`, two Windows CPU replays started from New Game without
a memory card. Both reached R101 after the twin fight. The player
hit the same enemy twice, then escaped a grab while that
enemy's death animation was finishing. Both runs retained one keycard
and used no continues.

| Tick / 步 | Event / 事件 | Player HP / 玩家生命 | Target HP / 敌人生命 |
| ---: | --- | ---: | ---: |
| 62,017 | Before the kick / 踢击前 | 29 | 26 |
| 62,018 | First kick / 第一脚 | 29 | 2 |
| 62,021 | Hit during the fall / 倒地中再次受击 | 29 | 0 |
| 62,050 | Carrier grabs the player / 持卡敌人抓住玩家 | 29 | 0 |
| 62,146 | Player free, roster drops from ten to nine / 玩家已挣脱，场上角色从十个减至九个 | 29 | — |

All 446 standard and 20 opt-in native checks passed on the same source.
The Windows build checks covered the main executable and ten tools.

The roster includes two fleeing characters. The carrier still had 148 HP.
One run stopped at tick 62,208 on a hit against the carrier. The other
stopped at 62,224 before applying a gate guard's attack to the player.
The latter still showed 29 HP with damage pending.

同一版本通过了 446 项常规测试和 20 项可选测试，并核对了 Windows 主程序与
10 个工具的构建结果。两次回放都没有续关，楼上两名逃跑的角色也计入场上人数。持卡敌人仍有
148 点生命。第一条路线在第 62,208 步打中持卡敌人时停下。另一条在第
62,224 步停在守卫攻击的扣血判定前，显示的 29 点生命尚未扣除本次伤害。
当时还未拿到第二张卡。后续回放见[第二张钥匙卡](#r101-cards)。

These earlier checks covered native state and replay timing up to the
carrier fight. The [next replay](#r101-cards) verifies the second pickup.

<a id="twin-exit"></a>
## R103 twin fight and exit / R103 双首领战与出口

Two Windows CPU runs on `fe0d8c0f` started from New Game without
a memory card. One also recorded the arena script's death checks.
The runs matched on all 54,450 player states, 171,854 enemy records
and 66 audio waits. A separate street replay matched the final 16,302
updates. A shorter arena replay also matched both bosses' positions,
facing, actions and health from tick 50,824 through 54,450.

| Tick / 步 | Event / 事件 | EM14 HP | EM15 HP |
| ---: | --- | ---: | ---: |
| 54,092 | Before the grab / 抓取受击前 | 40 | 11 |
| 54,093 | Fast grab interrupted / 高速抓取中断 | 16 | 0 |
| 54,096 | Second contact / 追击 | 4 | 0 |
| 54,145 | Kick during get-up / 起身时被踢中 | 0 | 0 |
| 54,335 | Both deaths confirmed / 脚本确认两人死亡 | 0 | 0 |
| 54,411 | Exit enabled / 出口启用 | 0 | 0 |

EM15 reached the final pose at tick 54,179. Two more hits restarted
EM14's fall after its HP reached zero. The script waited for EM14
before checking EM15, so both death checks succeeded on the same update.

Two longer New Game runs followed the same controls through the exit.
The return to R102 began at tick 54,624. The room changed at 54,642
and player updates resumed at 54,698. At tick 54,804 Gene had 3 HP
and 1,900 G. Both runs matched on 54,804 player states, 173,333 enemy
records and all 79 audio waits. The street replay also matched the
last 16,656 updates, including the nine actors present on return.
Starting directly in the arena left different street actors after the
return. That shortcut only verifies the fight.

An earlier CPU run on `901a7eb9` reproduced a 2,000 G drop from a
broken prop at tick 53,355. That recording ended before collection.

The build passed 446 tests across 395 modules and linked all eleven
Windows targets. Twenty optional checks were skipped. The last verified
Direct3D 11 run on this route ended at tick 51,458 on an older build.
Rendering, audible playback and a save/load round trip after this fight
still need verification.

在 `fe0d8c0f` 上，两次 Windows CPU 回放都从无记忆卡的新游戏开始。其中一次
还记录了房间脚本的死亡判定。两次回放的 54,450 条玩家状态、171,854 条敌人记录
和 66 次音频等待全部一致。从街道开始的回放匹配了最后 16,302 步。从竞技场
开始的短回放也核对了第 50,824 至 54,450 步两名首领的位置、朝向、动作和生命值。

EM15 在第 54,179 步进入最终姿势。EM14 生命值归零后又被击中两次，倒地动作
重新开始。脚本等到 EM14 死亡后才检查 EM15，因此在同一步确认了两人死亡。

两次延长回放都从新游戏开始，沿用同一套操作。第 54,624 步开始过门，第 54,642 步
回到 R102，第 54,698 步恢复玩家更新。第 54,804 步吉恩还有 3 点生命和 1,900 G。
两次回放的 54,804 条玩家状态、173,333 条敌人记录和 79 次音频等待全部匹配。
从街道开始的对照回放也匹配了最后 16,656 步，包括返回街道后的 9 名角色。
直接从竞技场开始会改变返回后出现的角色，因此这种短回放只用于验证战斗。

此前在 `901a7eb9` 上，第 53,355 步一个物件被打破，掉出 2,000 G 的钱袋。
那次回放结束时还没有拾取钱袋。

完整构建通过了 395 个模块的 446 项测试，11 个 Windows 目标均链接成功，另有
20 项可选检查未运行。这条路线最近一次通过验证的 Direct3D 11 画面来自旧版，
止于第 51,458 步。后续画面、实际声音播放和战后存读档仍需验证。

<a id="twin-kicks"></a>
## R103 on Direct3D 11 and the next kicks / R103 实机画面与后续踢击

The muted Direct3D 11 run on `78740e1f` reached tick 51,458 from New
Game. Windows presented 51,303 scene frames and 90 movie frames. The
renderer, GPU, postprocessing and window reported no errors. The verifier
checked 50 capture pairs and matched 21,837 shared R100 updates and 66
audio waits. Nine selected composites were inspected for the shockwave,
partner hit, wall dust and pursuit.

Two CPU runs on `7da4cb0e` reproduced the route from an empty card
through eight R103 defeats and continued for 446 more ticks. The player
dodged four times and dealt 60 more damage. Both runs ended at the input
limit with 1 HP, 1,900 G and both bosses attacking.

| Tick / 步 | Event / 事件 | EM14 HP | EM15 HP |
| ---: | --- | ---: | ---: |
| 51,585 | Before kicks / 踢击前 | 412 | 331 |
| 51,586 | First hit / 第一次命中 | 400 | 319 |
| 51,589 | Second hit / 第二次命中 | 388 | 307 |
| 51,862 | Follow-up / 追击 | 388 | 295 |

The CPU runs matched on 51,904 states, 166,762 enemy records and 66
audio waits. The build passed 446 tests across 395 modules and built
all 11 Windows targets. Twenty optional checks were skipped. The last
446 ticks still need a graphics check. The current collision model
still needs both defeats, the arena exit and a save/load round trip.
Audible playback, transparency and motion blur need separate review.

`78740e1f` 的静音 Direct3D 11 回放从新游戏运行到第 51,458 步。Windows 显示了
51,303 帧场景和 90 帧过场，渲染、显卡、后处理和窗口均未报错。验证工具核对了
50 组画面，R100 的 21,837 次共同更新和 66 次音频等待均匹配。另抽看了 9 张合成图，
核对冲击波、同伴受击、撞墙烟尘和追击。

`7da4cb0e` 的两次 CPU 回放均从无存档的新游戏开始，在 R103 击败八名对手后继续
战斗。比显卡回放多跑的 446 步中，玩家闪避四次，追加 60 点伤害。输入结束时玩家
剩 1 点生命和 1,900 G，两名首领仍在进攻。两次回放的 51,904 条状态、166,762 条
敌人记录和 66 次音频等待一致。395 个模块的 446 项测试通过，11 个 Windows 目标
均构建成功，跳过 20 项可选检查。最后 446 步仍需验证画面。碰撞修正后还需重新验证
击败两名首领、离场和存读档。实际听感、透明效果和动态模糊也待核对。

<a id="twin-contact"></a>
## R103 partner collision and follow-up attacks / R103 同伴碰撞和追击

Two Windows CPU runs on `78740e1f` started from New Game without a memory
card. They reproduced the R105 clear, Continue in R002, six R102 defeats
and eight R103 defeats. Both bosses were still alive at the input limit.

| Tick / 步 | Event / 事件 | EM14 HP | EM15 HP |
| ---: | --- | ---: | ---: |
| 50,794 | Paired charge / 夹击 | 562 | 485 |
| 50,795 | Shockwave / 冲击波 | 482 | 485 |
| 50,796 | Body collision / 撞上同伴 | 482 | 475 |
| 50,806 | Wall impact / 撞墙 | 472 | 475 |
| 51,458 | After follow-up attacks / 追击后 | 412 | 331 |

The player had 1 HP left. The two runs matched on 51,458 game state
samples, 165,870 enemy records and 66 audio waits. The shorter diagnostic
runs also matched on the overlapping 13,310 states and 76,559 enemy records.
The build passed 446 tests across 395 modules and built all 11 Windows
targets. Twenty optional checks were skipped. The [Direct3D 11 replay](#twin-kicks)
now covers this route through tick 51,458.

`78740e1f` 的两次 Windows CPU 回放均从无记忆卡的新游戏开始，完成 R105，
在 R002 选择继续，随后在 R102 击败六人，在 R103 击败八人。到输入结束时，
玩家剩 1 点生命，双首领仍在场。两次回放的 51,458 条游戏状态、165,870 条
敌人记录和 66 次音频等待一致。短回放在重叠区间的 13,310 条状态和 76,559 条
敌人记录也一致。395 个模块的 446 项测试通过，11 个 Windows 目标均构建成功，
跳过了 20 项可选检查。[Direct3D 11 回放](#twin-kicks)现已覆盖这条路线至第 51,458 步。

<a id="twin-wall"></a>
## One shockwave hits both R103 bosses / R103 双首领同时撞墙

Two native Windows CPU runs on `2e39535e` followed the same controller
inputs from New Game with no card. After R105, the player selected
Continue in R002 and cleared the R102 gate. In R103 the eighth opponent
left at tick 49,820. The player still had 60 HP and had collected 500 G.
The two bosses started with 621 HP each.

| Tick / 步数 | Event / 事件 | Player / 玩家 | EM14 | EM15 |
| ---: | --- | ---: | ---: | ---: |
| 49,820 | Eight defeats / 八名对手退场 | 60 | 621 | 621 |
| 50,903 | Before the hit / 冲击波命中前 | 10 | 562 | 461 |
| 50,904 | Shared hit / 同时受击 | 10 | 482 | 381 |
| 50,930 | Wall impact / 撞墙 | 10 | 472 | 371 |
| 51,254 | Replay limit / 回放上限 | 10 | 472 | 371 |

The two runs matched on 51,254 state records, 165,462 enemy records
and all 66 audio waits. Shorter probes matched 13,106 state records
and 76,151 enemy records. All 446 selected tests passed and the 11
Windows builds were verified. The graphical replay below uses the
earlier inputs. The new route has yet to clear the fight or verify
rendering and audible playback.

在 `2e39535e` 上，两次 Windows CPU 回放均从无记忆卡的新游戏开始，
打通 R105，在 R002 选择“继续”，随后打开 R102 大门。进入 R103 后，
第八名对手退场时玩家仍有 60 点生命，已经拾取 500 G。两名首领初始生命
各为 621 点。冲击波各扣 80 点，撞墙再各扣 10 点。

两次回放的 51,254 条游戏状态、165,462 条敌人记录和 66 次音频等待均吻合。
分段验证另核对了 13,106 条游戏状态和 76,151 条敌人记录。
446 项测试通过，11 个 Windows 构建已校验。下方图形验证对应较早的路线。
新路线仍需打完这场战斗并验证画面和实际声音。

<a id="opening-replay"></a>
## Eight R103 opponents defeated / R103 擂台八名对手退场

**Windows CPU.** On `b98c8081` an empty-card New Game run cleared R105,
selected Continue in R002 and opened the R102 gate with 41 HP. Control
passed to R103 at tick 44,448. The opening event unloaded all eight
actors at 44,452 and restored them with new handles at 45,334.
The table counts only the subsequent fight. Times are input ticks.

| R103 stamp / 编号 | Zero HP / 生命归零 | First absent / 首次离场 |
| ---: | ---: | ---: |
| 2 | 45,650 | 45,821 |
| 3 | 45,650 | 45,822 |
| 6 | 46,514 | 46,642 |
| 7 | 46,692 | 46,921 |
| 5 | 47,552 | 47,659 |
| 4 | 47,890 | 48,146 |
| 9 | 49,078 | 49,320 |
| 8 | 49,902 | 50,089 |

During the first 117-update hold on the player clock, reinforcements
8 and 9 arrived at 48,046 and 48,075 with 322 HP each. The clock held
again for 59 updates from 49,989 through 50,047. The input timeline
continued through both intervals.

| Pickup / 拾取 | Tick / 更新 | Change / 变化 |
| --- | ---: | --- |
| `03C8` | 48,129 | HP 10 → 40 |
| `03C1` | 49,312 | HP 6 → 26 |
| `03C3` | 50,072 | Money / 金钱 1,400 → 1,900 |

At 50,109 the player had 10 HP and opponents 0 and 1 each had 621 HP.
An independent run reproduced 50,109 states and 163,555 enemy records.
A diagnostic starting in R102 matched 11,961 states and 74,244 enemy
records after aligning clocks and handles and excluding the diagnostic
card. A shorter arena probe showed a different random cursor for one
loading update. The comparison uses the longer probe, which includes
that update. All 446 requested native tests passed and the 11 Windows
targets built. The 20 optional checks are outside these totals.

**Direct3D 11.** The muted replay on `b98c8081` reached the same limit
of 50,109 ticks. The paired CPU trace supplies the removal times above.
The renderer presented 49,954 scene frames and 90 movie frames and
submitted 43,802,597 world packets. We checked 58 pairs of world and
composite images, 21,837 opening updates, 17,313 later input samples
and 66 sound waits. Scene 49,747 shows the kick, 49,851 shows the
two remaining opponents on the balcony and 49,917 shows the cash award.
The foreground silhouette in street frame 43,470 and motion blur in
arena frame 45,971 still need comparison with original footage.
The remaining fight, arena exit, audible playback and persistent
save/load still need verification.

**Windows CPU。** `b98c8081` 从空卡槽开始新游戏，打通 R105，在 R002
选择“继续”，以 41 点生命打开 R102 的大门。第 44,448 次更新进入 R103。
开场事件在 44,452 卸载了全部八人，又在 45,334 以新对象编号重新加载。
表中只统计之后实战的生命归零和退场时间。

主角计时第一次暂停了 117 次更新。8 号和 9 号增援分别在 48,046 和 48,075
登场，各有 322 点生命。第二次从 49,989 暂停至 50,047，共 59 次更新。
两段期间输入仍在推进。上表列出了两次回血和一次金钱拾取。第 50,109 次
更新时主角剩 10 点生命，场上只剩 0 号和 1 号，两人各有 621 点生命。

独立回放复现了全部 50,109 条游戏状态和 163,555 条敌人记录。对齐时钟和
对象编号、排除诊断卡槽后，从 R102 开始的诊断与完整回放的 11,961 条状态
和 74,244 条敌人记录一致。仅从擂台开始的短回放在加载时有一次随机数位置
不同，因此这里使用覆盖整个加载过程的较长记录核对。446 项原生测试全部
通过，11 个 Windows 目标构建成功，另有 20 项可选检查未运行。

**Direct3D 11。** `b98c8081` 的静音图形回放也到达了第 50,109 次更新。
上表的退场时间来自配对 CPU 记录。程序呈现 49,954 帧场景和 90 帧影片，
提交 43,802,597 个场景绘制包。检查了 58 组场景和合成画面，核对了 21,837 次
开局更新、17,313 次后续输入和 66 次声音等待。第 49,747 帧能看到踢击，
第 49,851 帧出现阳台上的两名对手，第 49,917 帧显示金钱奖励。
街区第 43,470 帧的半透明前景人影和擂台第 45,971 帧的动态模糊仍需与原版对照。
后续战斗、擂台出口、实际听感和存读档仍需单独验证。

<a id="r102-gate-41"></a>
## R102 gate with 41 HP / 剩余 41 点生命打开 R102 大门

**Windows CPU.** The `fc6ee62a` run started New Game with an empty
card slot, cleared R105 and selected Continue in R002. It reached R102
at tick 36,742. After the sixth defeat the room disabled gate collision
and added five actors at tick 43,336. The player clock held for 44 updates
while the game kept reading inputs. The two panels moved apart for 50
steps and finished at 43,386. The run ended at 43,518 with 41 HP.

| R102 stamp / 编号 | Zero HP / 生命归零 | Room credit / 房间计数 | First absent / 首次离场 |
| ---: | ---: | ---: | ---: |
| 11 | 38,427 | 38,523 | 38,556 |
| 16 | 39,614 | 39,697 | 39,739 |
| 2 | 40,156 | 40,250 | 40,292 |
| 8 | 41,018 | 41,114 | 41,156 |
| 3 | 41,677 | 41,773 | 41,815 |
| 4 | 42,934 | 43,020 | 43,062 |

The full run consumed 5,735 R102 input samples and matched 53 sound
waits. Clock and handle alignment with the short diagnostic matched
5,370 states and 43,491 enemy records, excluding the diagnostic card
state. All 446 native tests passed and 11 Windows targets built.
The route exercises the interrupted plank swing, dropped weapon trail,
midair recovery and the direct money drop.

**Windows graphics.** The muted Direct3D 11 replay on `456b033e` and
its paired CPU reference reached the first five removals and ended at
tick 42,570 with 41 HP. The final frame shows the suplex prompt and the
plank still in the opponent's hand. The renderer presented 42,416 scene
frames and 90 movie frames and submitted 37,937,953 world packets.
The comparison covered 21,837 opening updates, 10,889 later input
samples, nine menu changes and 53 sound waits. All 118 world and
composite pairs passed integrity checks. This graphics run stops before
the gate. Visual parity, listening tests and save persistence remain open.

**Windows CPU。** `fc6ee62a` 从空卡槽开始新游戏，打通 R105，在 R002
选择“继续”，第 36,742 次更新进入 R102。上表记录六名敌人生命归零、房间
计数和离场的时刻。第 43,336 次更新，大门碰撞解除，五个角色生成。玩家
动作计时暂停了 44 次更新，期间游戏仍继续读取输入。两扇门连续移动 50 步，
第 43,386 次更新完成开启。回放到第 43,518 次更新时，玩家还剩 41 点生命。

程序读取了 5,735 次 R102 输入，匹配全部 53 次声音等待。对齐时钟和对象
编号并排除短回放的卡槽状态后，5,370 条状态和 43,491 条敌人记录均相符。
446 项原生测试全部通过，11 个 Windows 目标均构建成功。这条路线覆盖了
持木板攻击被打断、武器脱手后的轨迹、空中受身和直接掉落钱袋。

**Windows 画面。** `456b033e` 的 Direct3D 11 静音回放及配对 CPU 记录
验证到第五名敌人离场，第 42,570 次更新结束时剩余 41 点生命。最后一帧
出现摔投提示，对手仍手持木板。程序呈现了 42,416 帧场景和 90 帧过场
视频，提交了 37,937,953 个场景绘制包。两端核对了开局 21,837 次更新、
后续 10,889 次输入采样、9 次菜单变化和 53 次声音等待。118 对场景图和
合成图均通过文件校验。这次显卡回放尚未到达大门。画面对照、实际听感和
存读档仍需单独验证。

## R102 with 21 HP / 带着 21 点生命进入 R102

Two runs started New Game with an empty card slot, cleared R105 and
chose Continue in R002. Both reached R102 at tick 36,742. Their inputs
diverge in R102. Neither run tested a save or a reload.

**Windows graphics.** The muted Direct3D 11 replay on `e84d27fd` ended
at tick 40,408 with 21 HP. Its CPU reference recorded two defeats in
R102, stamps 11 and 16. The comparison covered 21,837 opening updates,
8,727 later input samples, nine menu changes and 53 sound waits.
The renderer presented 40,254 scene frames and 90 movie frames and
submitted 36,073,017 world packets. All 75 world and composite pairs
passed file integrity checks. Some views are partially obscured by
nearby walls. The captures do not establish visual parity with PS2.

**Windows CPU.** On `cf3e5299` the run ended at tick 41,018 with
21 HP after 3,235 R102 input samples. The room credited three defeats.
The finishing kick, the credit and the guard's removal occurred on
different updates. Comparing the common portion of the short diagnostic with the
full replay matched 2,870 states and 27,100 enemy records after aligning
clocks and identifiers and excluding the diagnostic card state.

| R102 stamp / 编号 | Zero HP / 生命归零 | Room credit / 房间计数 | First absent / 首次离场 |
| ---: | ---: | ---: | ---: |
| 11 | 38,427 | 38,523 | 38,556 |
| 16 | 39,614 | 39,697 | 39,739 |
| 2 | 40,156 | 40,250 | 40,292 |

All 446 native tests passed and 11 Windows targets built. The gate is
still closed here. Earlier routes below used different inputs and builds.

两次回放均从空卡槽开始新游戏，打通 R105 后在 R002 选择“继续”，
第 36,742 次更新进入 R102。进入街区后两次回放的操作不同，均未验证存读档。

**Windows 画面。** `e84d27fd` 的 Direct3D 11 静音回放运行到第 40,408 次更新，
玩家剩余 21 点生命。配对的 CPU 记录显示编号 11 和 16 的敌人离场。
两端核对了开局 21,837 次更新、后续 8,727 次输入采样、9 次菜单变化和
53 次声音等待。程序呈现 40,254 帧场景和 90 帧过场视频，提交 36,073,017 个
场景绘制包。75 对场景图与合成图均通过文件校验。部分视角会被近处的墙遮挡，
这些截图还不足以确认画面与 PS2 一致。

**Windows CPU。** `cf3e5299` 在 R102 记录了 3,235 次输入采样。
第 41,018 次更新结束时，玩家还有 21 点生命，房间已计入三次击败。
上表分别列出每名敌人生命归零、房间计数和离场的时刻。对齐时间和对象编号，
排除短回放的卡槽状态后，两次回放中的 2,870 条状态和 27,100 条敌人记录相符。
446 项原生测试全部通过，11 个 Windows 目标均构建成功。这条路线尚未开门。
下方历史记录使用了不同的构建和操作。

<a id="r105-continue"></a>
## R105 exit and R002 Continue / R105 出口与 R002 继续游戏

On `8d6e648c` a Windows CPU run started New Game with an empty card slot
and fought through the street. Six opponents started with positive HP.
Two more entered at tick 31,808. The table counts each by its room stamp
and checks both zero HP and removal. Stamp 63 had zero HP on entry and
stayed in the roster. It is excluded.

| Stamp / 编号 | Starting HP / 初始生命 | Zero HP at tick / 生命归零 | First absent tick / 首次离场 |
| ---: | ---: | ---: | ---: |
| 0 | 74 | 27,610 | 27,688 |
| 2 | 322 | 28,915 | 28,996 |
| 1 | 74 | 29,618 | 29,699 |
| 6 | 74 | 31,229 | 31,312 |
| 5 | 148 | 31,711 | 31,969 |
| 7 | 74 | 32,347 | 32,475 |
| 3 | 148 | 32,522 | 32,661 |
| 8 | 74 | 32,619 | 32,757 |

The controller sampled 6,099 times across 5,980 player updates. A single
update spanned 120 samples during the reinforcement event. The player
went from 13 HP to 1, recovered to 21 and reached R002 at tick 33,326.
All 40 sound waits matched through tick 33,673. From R105 entry onward,
6,507 native states and 26,867 enemy records matched the short diagnostic
after aligning clocks and identifiers.

A longer replay matched the first 33,673 states, selected Continue and
entered R102 at tick 36,742. All 53 scheduled sound waits matched.
After 434 R102 input samples, a hit on stamp 11 stopped at `0020A178`
on tick 38,217. Continue leaves the save menu without writing a save.
The full build passed 446 native tests and built 11 Windows targets.

The separate muted Direct3D 11 replay on `bb0336a9` reached tick 29,790,
with 29,638 scene frames, 90 movie frames and 27,677,957 world packets.
All 87 pairs of captured world and composite files passed integrity checks.
This covers the camera cut at scene 27,912 and the first part of the fight.
Some fence pixels still vary between runs.

`8d6e648c` 的 Windows CPU 回放从空卡槽开始新游戏。街上最初有六名
生命值大于零的敌人，第 31,808 次更新又来了两名增援。上表分别记录
每名敌人生命归零和离场的时间。编号 63 入场时生命值就是零，始终留在
列表中，未计入战果。

增援登场时，一次玩家更新跨了 120 次手柄采样。全段共 6,099 次采样，
对应 5,980 次玩家更新。玩家从 13 点生命降到 1 点，恢复到 21 点后开门，
在第 33,326 次更新进入 R002。到第 33,673 次更新，40 次声音等待全部匹配。
从进入 R105 起，对齐计时和对象编号后，6,507 条游戏状态和 26,867 条
敌人记录均与短回放一致。

更长的回放逐条复现了前 33,673 次更新，在存档菜单选择“继续”，
第 36,742 次更新进入 R102。53 次声音等待全部匹配。进入 R102 后记录到
434 次手柄采样，第 38,217 次更新击中编号 11 的敌人时停在 `0020A178`。
选择“继续”会直接离开菜单，本次未验证写入存档。完整构建通过 446 项
原生测试，11 个 Windows 目标均构建成功。

`bb0336a9` 的独立 Direct3D 11 静音回放运行到第 29,790 次更新，呈现
29,638 帧场景和 90 帧过场视频，提交 27,677,957 个场景绘制包。
87 对场景和合成图像均通过文件校验，覆盖第 27,912 帧的镜头切换与
前段战斗。部分栅栏像素在重复运行时仍有差异。

## R105 camera cut and two tracked opponents / R105 镜头切换与两名敌人的退场

On `bb0336a9` the Windows CPU replay ran from New Game to tick 30,403.
The player entered R105 with 13 HP and still had 13 HP at the last input.
The replay matched the shorter test over 3,237 room updates, 3,194 inputs
and 17,613 enemy records. All 27 scheduled sound waits matched.
The full build passed 446 native tests and built 11 Windows targets.

| Opponent / 敌人 | Starting HP / 初始生命 | Zero HP at tick / 生命归零 | Gone from roster / 从列表移除 |
| --- | ---: | ---: | ---: |
| EM27, stamp 2 | 322 | 28,915 | 28,996 |
| EM03, stamp 1 | 74 | 29,618 | 29,699 |

The EM27 death sequence keeps the final stun marker bound to the correct
model. Unlinked dust can finish after the enemy leaves. The player can
dodge the next opponent's counters and land the final punch.
Three of the six initial opponents remain. Stamp 0 had already left at tick 27,688.

On `07d78457` a separate muted Direct3D 11 replay presented 28,113 scene
frames and 90 movie frames through tick 28,265. It submitted 26,279,016
world packets. All 45 pairs of world and composite files passed integrity
checks. In scene 27,912 the stage now uses the camera selected during
the update. The surface that covered the fighters is gone. Some sampled
fence pixels still differ across runs. This render ends before the two
defeats in the longer CPU test.

`bb0336a9` 的 Windows CPU 回放从新游戏运行到第 30,403 次更新。进入
R105 和最后一次操作时，玩家均有 13 点生命。与短回放逐条比对，3,237 次
房间更新、3,194 次操作和 17,613 条敌人记录均一致。27 次音频等待全部匹配。
446 项原生测试通过，11 个 Windows 目标构建成功。

EM27 倒地时，眩晕标记仍跟随原模型。敌人移除后，已经脱离模型的扬尘
能自然消散。玩家接着避开 EM03 的反击并将其击倒。最初六名敌人中还剩三名，编号 0 已在第 27,688 次更新离场。

`07d78457` 的独立 Direct3D 11 静音回放运行到第 28,265 次更新，呈现
28,113 帧场景和 90 帧过场视频，提交 26,279,016 个场景绘制包。
45 对场景和合成图像均通过文件校验。第 27,912 帧场景已改用本次更新
中切换的新相机，遮挡角色的平面消失了。部分栅栏像素在重复运行时仍有差异。
这次画面验证结束时，两名敌人尚未退场。

### Earlier grab escape and counterattack / 先前的挣脱与反击

On `2b74a64d` a muted Windows Direct3D 11 replay ran from New Game with
an empty card slot through tick 28,265. It presented 28,113 scene frames
and 90 movie frames, submitted 26,277,366 world packets and matched
the CPU reference over 21,837 opening updates and 27 sound waits.
R105 consumed 1,056 inputs. The last one was at tick 28,264 with 13 HP.
All 27 pairs of world and composite captures passed file checks.

| Scene / 场景画面 | Observation / 观察结果 |
| ---: | --- |
| 24,007 | Next Area prompt / 换区提示 |
| 27,238 | Arm effect at Heat activation / 发动神之手时的手臂特效 |
| 27,722 | Left-stick escape prompt / 左摇杆挣脱提示 |
| 27,765 | Attacker flips after the escape / 挣脱后对手翻倒 |
| 27,912 | A horizontal surface cuts across both actors in the world and composite images / 场景层和合成画面均有横向几何体遮挡两名角色 |
| 27,954 | Both actors visible again / 两名角色重新可见 |
| 28,052 | Another grab prompt / 再次出现抓取提示 |

The renderer, world GPU, post-processing and window counters stayed
clear. The later camera fix is described above. Audible playback and
pixel equivalence to the console remain unverified.

On `5ee4400c` all 446 native tests passed and all 11 Windows targets
built. A CPU repeat matched all 21,837 opening and 1,056 street input
records and 27 sound waits on the same route. A separate controller
sequence continued to tick 29,363. Its 1,750 R105 inputs ended at
28,958 with 3 HP. The player reached zero HP at 28,959. The street
fight remains unfinished. The R101 recordings below use earlier builds.

在 `2b74a64d` 上，Windows 从无存档的新游戏静音回放到第 28,265 次更新。
共呈现 28,113 帧场景和 90 帧过场视频，提交 26,277,366 个场景绘制包。
27 对场景和合成画面通过文件校验。尽管渲染相关错误计数均为零，画面
27,912 仍有遮挡。实际听感和原机画面一致性还需核对。

在 `5ee4400c` 上，446 项原生测试通过，11 个 Windows 目标构建成功。
CPU 重放与原记录的 21,837 条开场操作、1,056 条街头操作和 27 次音频等待
逐条一致。另一条路线延长到第 29,363 次更新。玩家在 R105 完成 1,750 次
操作后剩余 3 点生命，在第 28,959 次更新时战败。当前路线尚未打通街头战。
下文到达 R101 的记录仅适用于各自版本。

### Earlier opening route / 早期路线

Correcting the landing mirror and random draws changed the opening fight.
The old controls now lead to a different outcome. The previous R101
recordings remain evidence for the builds named below.

On `cbac7f27`, a new controller recording with no starting card left
R100 after 21,837 live updates, 307 fewer than the earlier route.
The last live input was at tick 24,188 with 13 HP. The recording kept
the repeated controller samples during the door pause. R003 began at
24,358 and R105 at 27,167. The first R105 input arrived at 27,209.

The muted Windows Direct3D 11 run ended at the requested tick 27,500.
It matched all 21,837 R100 updates and 27 audio waits against the CPU
reference, then also accounted for 291 R105 controller samples. It
presented 27,348 scene frames and 90 movie frames and submitted
25,544,637 world packets. The renderer, GPU, post-processing and window
error counters stayed clear. All 18 pairs of world and composite
captures passed file checks. Selected composite frames were inspected.

| Scene | Visible event / 画面 |
| ---: | --- |
| 14,610 | Indoor fight / 室内战斗 |
| 22,938 | Impact particles and 400 G / 冲击粒子与 400 G |
| 24,007 | Next Area prompt at the exit / 换区门前的操作提示 |
| 27,205 | Street fight / 街头近战 |
| 27,314 | Left-stick escape prompt / 被抓取后的左摇杆提示 |

A longer CPU run recorded 530 R105 inputs. HP fell to 1 at tick 27,518
and to 0 at 27,739. The recording does not establish a win, accurate
sound output or pixel equivalence to a PS2. The earlier wall, reward
and arena rendering differences remain open.

修正落地动画的镜像与随机数调用后，原来的按键记录会导向不同的战斗结果。
在 `cbac7f27` 上，新路线保留了换区暂停期间的重复输入，比之前少用
307 次开场操作。Windows 从无存档的新游戏连续运行到第 27,500 个更新周期。
开场 21,837 次更新与 27 次音频等待均和 CPU 记录一致。18 组场景和合成画面
通过文件校验，抽查画面可见换区提示、街头战斗和被抓后的挣脱提示。延长
CPU 回放后，玩家在第 27,739 个更新周期战败。实机回放使用静音模式，
尚未验证听感与原版画面的一致性。下文到达 R101 的记录仅适用于各自版本。

### Verification on `072b539e`

The follow-up fixes cover counter retakes, a deflection into a rear
evade, side steps and two interrupted motions. All 446 native tests
passed and all 11 Windows targets built. Repeating the 27,500-tick
recording on the new CPU build matched each of the 21,837 R100 and
291 R105 controller records and all 27 audio waits. This comparison
does not cover the later fight or a new device render.

后续修复覆盖连续反击、格挡后撤、侧移与两种动作被打断的情况。该版本的 CPU
构建沿相同输入跑到第 27,500 个更新周期，两个房间的操作记录和音频等待
全部一致。446 项原生测试通过，11 个 Windows 目标均构建成功。上面的
实机画面来自此前的 `cbac7f27`。

<a id="r101-street-transform"></a>
## R101 transformation and recovery / 街道变身与起身

### Direct3D 11 on Windows

The replay on `7d545f33` starts at New Game and ends in R101 at tick
66,468. It presents 66,311 scenes and 90 movie frames. All 32,966 room
inputs were consumed, all 92 audio waits matched and the device submitted
56,263,782 world packets. The renderer, GPU, post-effect and window error
counters stayed at zero.

| Scene / 画面编号 | Visible on screen / 画面核对 |
| ---: | --- |
| 65,090 | Keycard on the ground, 6,400 G / 门卡在地上，持有 6,400 G |
| 65,642 | One keycard in the HUD / 界面显示一张门卡 |
| 66,266 | Shockwave during the fight / 战斗中的冲击波 |
| 66,269 | Two enemies reacting to the hit / 两名敌人同时受击 |
| 66,311 | Purple-clad enemy down / 紫衣敌人倒地 |

All 117 pairs of world and composite captures passed manifest checks.
Of 22 scenes shared with `e8487287`, 20 match byte for byte on both
surfaces. At scene 64,025 the previous tape moves the right stick and the new tape
leaves it centered. Scene 64,043 therefore compares different camera inputs.
At scene 59,587, before that change, 1,533 pixels differ on each surface.
The reward scene and earlier wall and arena rendering issues remain open.

本次 Windows 实机回放从新游戏推进到第 66,468 个更新周期。117 组场景与合成
画面均通过文件校验。与上一版本共有的 22 组画面中，20 组逐字节一致。第
64,025 帧开始右摇杆输入已不同，因此第 64,043 帧的镜头不能直接比较。
第 59,587 帧的场景与合成画面各有 1,533 个像素不同，发生在输入分叉之前。
奖励画面和此前的墙体、竞技场显示问题仍待检查。

### Windows CPU replay on `17f42c85`

A separate continuous run started at New Game with an empty card.
The following numbers are gameplay ticks. The diagnostic starts inside
the street and is checked against the longer run. All 33,700 room inputs
were consumed. The two runs agree across 5,333 player updates, 5,333
rosters, 18,515 enemy records and 5,273 input rows. The build passed
446 native checks and built all 11 Windows targets.

| Tick / 更新周期 | Verified event / 已验证事件 |
| ---: | --- |
| 67,002 | Heat defeats enemy 20 and leaves enemy 21 at 161 HP / 爆气同时击倒 20 号敌人、将 21 号敌人的血量降至 161 |
| 67,038 | A 330 HP enemy appears using the alternate EM20 model / 变身敌人使用另一套 EM20 模型登场，生命值 330 |
| 67,076 | A kick leaves the new enemy at 312 HP / 踢击后新敌人剩 312 点血 |
| 67,081 | Enemy 20 leaves the roster after a 43-tick overlap / 两者共存 43 个周期后，20 号敌人退场 |
| 67,138 | The new enemy selects a ranged attack / 新敌人选择远程攻击 |
| 67,158 | A critical Heat kick takes enemy 21 from 161 to 113 HP / 爆气暴击使 21 号敌人从 161 血降至 113 |
| 67,171–67,202 | Enemy 21 flips up and starts another combo / 21 号敌人翻身起立并开始下一套连招 |

An earlier continuous run stopped at 67,119. The R103 bosses had left
a turn request in the enemy manager. The original attack selector does
not read that request. The regression keeps it set and checks the chosen
action, timers and random stream across 1,536 idle decisions.

The run ends with 1 HP, one keycard and 6,400 G. The next exchange and
the rest of the route remain unverified. No pictures from the CPU replay
are counted as device evidence.

早先的整段回放在第 67,119 个周期停止。双头目退场后保留了转向请求，原版的
选招逻辑不会读取它。回归测试保留该值，核对 1,536 组选招、计时和随机数。
两条路径的 5,333 帧玩家状态、5,333 份名单、18,515 条敌人记录和 5,273 条输入均一致。
本次 CPU 回放结束时玩家剩 1 点血、持有一张门卡和 6,400 G。后续交战和剩余
流程仍待验证。变身段目前只验证了游戏状态，画面验证止于上表中的最后一张。

<a id="r101-key-and-reinforcements"></a>
## R101 hall, keycard and reinforcements / 大厅战、门卡与增援

### Windows Direct3D 11

On `e8487287`, a continuous New Game replay reached tick 64,200.
The device presented 64,043 scenes and 90 movie frames, submitted
53,955,904 world packets and consumed 30,698 room inputs. All 92
audio waits matched. Renderer, world GPU, post-effect and window
errors stayed at zero. The scene numbers below count presentations.
Gameplay ticks include updates without scene presentation.

| Scene / 场景画面 | Visible on screen / 画面核对 |
| ---: | --- |
| 61,993 | Fight by the statue in the hall / 大厅雕像旁交战 |
| 62,235 | Fallen enemy and hammer / 倒地的敌人和锤子 |
| 62,850 | Second pair in the corner / 墙角的另一组敌人 |
| 63,996 | Health pickup by a barrel / 木桶旁的回血道具 |
| 64,043 | Carrier facing Gene after the pickup / 回血后与持卡人交战 |

All 120 world and composite capture pairs passed manifest checks.
Of 13 shared scenes with `a3681c4c`, 11 match byte for byte in both
planes. Scene 59,587 has 1,533 differing pixels per plane in the reward
shot. The cause is unresolved. By 62,041 the new recording has already
started the hall fight. The old run ended at the entrance. Earlier
camera occlusion and stretched geometry remain open.

### Windows CPU

Three longer runs started from New Game without a memory card. All
matched the initial 66 sound waits and observed 26 more. The key route
on `9c02f883` consumed 32,003 inputs over 65,505 ticks. Use
`tools/verify-r105-battle.py CASE --r101-street-keycard` to check this
specific endpoint. Each historical profile has its own stop condition.

| Tick / 游戏更新 | Event / 事件 |
| ---: | --- |
| 62,233, 62,471, 63,193, 63,712 | Four enemies retired / 四名敌人退场 |
| 64,153 | HP 1 → 31 / 回血 |
| 64,179, 64,182 | Carrier HP 322 → 310 → 298 / 持卡人两次受击 |
| 64,438 | Gene HP 31 → 11 / 玩家受伤 |
| 65,139 | Carrier HP reached zero / 持卡人生命归零 |
| 65,247 | Keycard count 0 → 1, money 6,400 G / 获得第一张门卡，金钱不变 |
| 65,264 | Carrier retired / 持卡人退场 |

The northern route on `3d75f5cd` consumed 32,652 inputs over 66,154
ticks. Four more actors appeared at 65,799. The largest grabbed Gene
at 65,896 and reduced HP from 11 to 1 at 65,973. Gene was released at
66,088 and kept his keycard. The local comparison covered 4,285 player
states, 4,285 rosters, 13,232 actor samples and 4,225 controls.

With a different input sequence on `7d545f33`, the grab, damage and
release occurred at 66,153, 66,230 and 66,345. Two attacks hit the
same two reinforcements at 66,423 and 66,426. Their HP fell from
148 to 124 to 112 and from 274 to 250 to 238. The first began to
recover at 66,435. The second was still down at the last tick, 66,468.
Only the extended diagnostic replay shows that actor starting to roll
two updates later. Of 32,966 inputs consumed from New Game, the last
4,539 were checked against that replay, along with 4,599 player states,
4,599 rosters and 14,802 enemy samples.

The next exit, the rest of the campaign and save compatibility remain
unverified. The full build on that revision
passed 446 native tests and verified 11 Windows targets.

### 中文

`e8487287` 从新游戏连续运行 64,200 次更新，显卡实际输出 64,043 帧场景
和 90 帧影片，提交 53,955,904 个场景绘制包，消耗 30,698 条房间输入。
92 次音频等待全部匹配，四项渲染和窗口错误计数均为零。场景画面编号
只统计实际显示的场景，游戏更新编号还包括没有显示场景的时刻。

120 组场景层和最终画面通过清单核验。与上版重合的 13 组画面中，11 组
两层完全相同。第 59,587 帧奖励画面的每层各有 1,533 个像素不同，原因待查。
第 62,041 帧新路线已在交战，旧路线停在入口。之前的镜头遮挡和几何拉伸仍待修复。
早期文档和检查工具用 street 标记这段路线，画面显示战斗发生在大厅内。

三条更长的 CPU 路线均从无记忆卡的新游戏开始。`9c02f883` 在 65,505 次
更新中消耗 32,003 条输入，验证了拾卡和持卡人退场。`3d75f5cd` 继续到
第 66,154 次更新，完整消耗 32,652 条输入。第 65,799 次更新出现四名增援，
第 65,896 次更新玩家被抓，生命随后从 11 降至 1，第 66,088 次更新脱离抓取，
门卡仍在。玩家状态和敌人名单各 4,285 份、敌人状态 13,232 条、
操作 4,225 条均与短回放一致。

`7d545f33` 改用另一组操作，抓取、受伤和脱离分别发生在第 66,153、
66,230、66,345 次更新。第 66,423 和 66,426 次更新，两次攻击均同时命中
两名增援，生命值分别从 148 降至 124、112 和从 274 降至 250、238。
第一人在第 66,435 次更新开始翻身。连续回放结束于第 66,468 次更新，
第二人仍倒地。只有延长的短回放记录到他在两次更新后开始翻身。
连续回放共消耗 32,966 条操作，最后 4,539 条操作、4,599 份玩家状态、
4,599 份敌人名单和 14,802 条敌人状态均与短回放一致。

该版本通过 446 项原生测试和 11 个 Windows 目标检查。下一处出口、
后续主线和存档兼容性尚未完成验证。

<a id="street-pair"></a>
## R101 street fight / 返回 R101 后的街战

### Windows Direct3D 11

The [arena return](#standing-arena-return) now has a continuous GPU recording
from New Game on `a3681c4c`. The run presented 62,041 scenes and 90 movie
frames over 62,198 ticks. It submitted 52,383,533 world packets, consumed
28,427 recorded inputs and matched 92 audio waits. The renderer, world GPU,
post-effect and window error counters stayed at zero.

We compared all 120 sampled scene pairs with their capture manifests.
Eleven scenes overlap the previous run on `f09eb8f1`. Both planes match
byte for byte in all eleven, including the wall at 40,720, stretched
geometry at 50,344 and floor occlusion at 52,475 and 52,534. Those
problems remain open. A capture during a room transition aborted an
earlier attempt. The replay tool now checks the scene list against the
matching CPU trace before launching.

| Scene / 画面序号 | Visible in the final frame / 实际画面 |
| ---: | --- |
| 57,974 | Both bosses and Gene / 两名头目和玩家同框 |
| 59,587 | Fallen boss and 1,000 G reward / 头目倒下，显示 1,000 G 奖励 |
| 59,645 | Wallet at 6,400 G / 金钱已增至 6,400 G |
| 61,180 | Approaching the door in R102 / 接近 R102 的门 |
| 61,630 | Continue selected / 地图选中继续 |
| 62,041 | Gene facing the R101 statue and two opponents / 玩家面对 R101 雕像和两名敌人 |

### Street combat on CPU

A separate no-card New Game replay on `dcf39baa` ran for 62,810 ticks
without Retry. It used all 29,308 recorded room inputs. On returning to
R101, the first 941 player samples, 941 rosters, 4,728 enemy rows and
881 controls agreed with a short diagnostic run. These counts include
the arrival sample. The room's first two opponents reached zero HP at
62,108 and 62,343 and left the roster at 62,233 and 62,471. At 62,803
one attack reduced two other enemies from 50 to 38 and from 74 to 50 HP.
The remaining four included the card carrier at 322 HP. The player still
had 1 HP and 6,400 G. The card pickup and the next exit remain unverified.

Use `python tools/verify-r105-battle.py CASE --r101-street-pair` for this
longer recording. The earlier return check retains its original endpoint.
Revision `59844b02` passed 446 native tests, 11 Windows build checks and
63 targeted tests of the battle verifier and capture tools.

### 中文

`a3681c4c` 从新游戏连续运行到第 62,198 帧，实际显示 62,041 帧场景和
90 帧影片，提交 52,383,533 个场景绘制包，消耗 28,427 条房间输入，
92 次音频等待全部匹配。四项渲染和窗口错误计数均为零。
120 组采样已按清单核验。与上次重合的 11 组采样中，场景层和最终画面
逐字节相同。第 40,720 帧的墙面遮挡、第 50,344 帧的几何拉伸，
以及第 52,475 和 52,534 帧的地面遮挡仍需修复。
先前一次采样落在切换房间期间，导致回放中止。工具现在会先根据
对应 CPU 记录检查采样时点。

另一条 CPU 回放在 `dcf39baa` 上从无记忆卡的新游戏运行到第 62,810 帧，
没有重试，完整消耗 29,308 条房间输入。返回 R101 后，包含入场采样在内，
941 条玩家记录、941 份敌人名单、4,728 条敌人状态和 881 条操作均与短回放一致。
前两名敌人在第 62,108 和 62,343 帧生命归零，分别在第 62,233 和 62,471 帧退场。
第 62,803 帧的一次攻击同时把两名敌人的生命从 50 降到 38、从 74 降到 50。
场上还有四名敌人，持卡人仍有 322 点血。玩家剩 1 点血，持有 6,400 G。
拾卡和后续出口尚未验证。`59844b02` 通过 446 项原生测试、11 个 Windows
构建检查和 63 项战斗与采样工具测试。

<a id="standing-arena-return"></a>
## Arena victory and return to R101 / 竞技场获胜并返回 R101

The CPU replay on `a3681c4c` starts at New Game without a card or Retry.
It follows the revised R102 street fight. Gene entered R103 with 3 HP,
survived eight removals and used the God Hand twice against the two bosses.

| Event / 事件 | Tick / 帧 |
| --- | ---: |
| First activation / 第一次发动神之手 | 54,538 |
| Second activation / 第二次发动 | 57,747 |
| First boss at zero HP / 第一名头目生命归零 | 58,129 |
| First defeat credited / 脚本确认第一次击败 | 58,215 |
| Recovery from 9 to 59 HP / 生命从 9 恢复到 59 | 58,272 |
| Player down to 1 HP / 玩家降至 1 点血 | 58,716 |
| Second boss at zero HP / 第二名头目生命归零 | 59,631 |
| All ten defeats credited / 脚本确认十名对手全部击败 | 59,717 |
| Reward, 5,400 to 6,400 G / 金钱从 5,400 增至 6,400 G | 59,742 |
| Return door enabled / 返回门开放 | 59,793 |
| R102 active again / 回到 R102 | 60,897 |
| Continue confirmed / 确认继续 | 61,781 |
| R101 active again / 回到 R101 | 61,870 |

Both defeated bosses remain registered for the outro. The check follows
their final poses and the room script's death credits. The replay consumed
all 28,427 room inputs through tick 62,198, including a single Move held
across 401 map samples. It matched 66 recorded audio waits and observed
26 additional waits during the return. Control resumed for 328 updates in
R101 with 1 HP and 6,400 G. Use
`python tools/verify-r105-battle.py CASE --r103-standing-return` on a local
recording. The shorter `--r103-standing-clear` check ends in the arena.

An independent arena trial and a full replay on `d975a155` agreed on 13,446
player rows, 36,631 enemy rows and 12,378 input rows through tick 60,731.
After leaving the arena the trial spawned ten actors in R102, while the
full route spawned nine. The full run exposed an unhandled animation start
on the exchanged MD0 actor. The fix uses the original unsigned remainder,
the actor's own clip and the mirror selected by the original caller.
The full build passed 446 native tests and verified 11 Windows targets.
The combat verifier passed 34 tests.

This is CPU evidence. The [earlier Windows run](#standing-arena-heat) for this route
ends during the boss fight. Its camera and wall defects remain open.
The R101 card pickup and later progression still need verification.

### 中文

本次在 `a3681c4c` 上从无记忆卡的新游戏开始，沿修订后的 R102 街战路线
连续运行，全程没有重试。玩家以 3 点血进入竞技场，八名敌人退场后，
两次发动神之手。两名头目倒下后仍保留在场景内。验证器分别核对了
生命归零、最后姿势、房间脚本确认、拾取奖励和开门。

连续回放运行到第 62,198 帧，完整消耗 28,427 条房间输入。
地图菜单期间同一个动作计数对应 401 次采样。前 66 次音频等待与记录一致，
返回途中另有 26 次。进入 R101 后继续运行了 328 帧，玩家剩 1 点血，
持有 6,400 G。完整构建通过 446 项原生测试和 11 个 Windows 目标检查，
战斗验证器通过 34 项测试。

在 `d975a155` 上，短回放与连续流程到第 60,731 帧为止的竞技场记录一致。
回到 R102 后，短回放生成十个角色，连续流程生成九个。
这暴露了换装敌人从非零帧开始播放动作的缺口。新版本按原版的无符号余数
选择起始帧，并核对动作资源与镜像方向。这条路线的图形验证范围仍以
[先前的 Windows 回放](#standing-arena-heat) 为准。镜头、墙面、R101 卡片拾取
和后续流程仍待验证。

<a id="standing-arena-heat"></a>
## R103 twin bosses / 双头目战

The Windows replay and CPU replay use separate builds. Both start at New Game
without a memory card. Neither uses Retry. Both bosses are still alive when each recording ends.

| Check | Direct3D 11 | CPU |
| --- | --- | --- |
| Revision | `f09eb8f1` | `05a001ba` |
| Final tick | 53,177 | 55,010 |
| Room input rows consumed | 19,937 | 21,770 |
| Matched audio waits | 66 | 66 |
| Player HP at cutoff | 15 | 9 |
| Boss HP at cutoff | 591 and 603 | 383 and 435 |

### Windows

The hidden, muted device run presented 53,022 scene frames and 90 movie
frames. All four graphics error counters stayed at zero. We checked 120 pairs
of world and composite captures. 37 of 63 shared capture pairs matched
the previous run byte for byte. At scene 48,810 the camera and visible
opponent differ. The longer tape added right-stick input at 48,780 after
the old tape ended. At each of the other 25 differing sample points, at
most 5,363 of 229,376 pixels differ per image. The cause of the local
differences remains unresolved. The wall defect at scene 40,720 remains.
There are also visible problems in the arena. A stretched texture fills the
view at scene 50,344. At 52,475 the camera appears to look up from below
the floor, and at 52,534 the floor obscures the action. The graphics
counters did not detect these problems.
The comparison checks consistency between builds. PS2 image accuracy remains unverified.

### CPU

The room credited the last two reinforcements at tick 52,630. It released
the bosses at 52,689. The last reinforcement left at 52,731, between two
health pickups. Both bosses first lost HP at 53,171. The player recovered
from 4 to 24 HP at 54,343 and took another hit at 54,354.

Heat began at 54,538. The activation hit both opponents for five HP on
the next tick. The same kick at 54,613 cost them 18 and 36 HP. The meter
emptied at 54,838. Two ticks later the exhaustion hit cost the first boss
another five HP. The replay ended during live combat.

Run `tools/verify-r105-battle.py CASE --r103-standing-heat` on the CPU
recording. It verifies the eight removals, recovery items, hit order,
input and meter duration. An independent short replay matched 7,725 player
rows, 25,189 enemy rows and 6,657 arena inputs. The full build at `1dc925a8` passed 446
native checks and verified 11 Windows targets. We also ran 30 verifier tests.

A different input sequence on the same CPU build reached tick 56,183
from New Game with 9 HP left. Both bosses survived with 239 and 338 HP.
This recording consumed 22,943 input rows and matched all 66 audio waits.

### 中文

两次验证分别使用上表中的版本，从无记忆卡的新游戏开始，全程没有重试。
Windows 隐藏静音回放检查了 120 组场景层和合成画面。与上一版重叠的 63 组里，
37 组逐字节一致。新路线在第 48,780 帧追加了右摇杆输入，
第 48,810 帧的镜头与可见敌人位置已不同。其余 25 组画面存在局部差异，
每张图最多有 5,363 个像素不同，原因待查。第 40,720 帧的墙面仍有显示问题。
竞技场第 50,344 帧有拉伸的贴图铺满画面，第 52,475 帧的视角疑似在地板下方，
第 52,534 帧地板挡住了战斗画面。四个图形错误计数器均为零，未能发现这些问题。
这些对照只能检查版本之间的一致性，尚未验证与 PS2 原画面完全相同。

CPU 回放中，房间脚本在第 52,630 帧确认最后两名增援被击败，
第 52,689 帧放行头目，最后一名增援在第 52,731 帧退场。
第 53,171 帧两名头目同时受击。玩家随后从 4 点血回复至 24 点，再次受击后剩 9 点。
第 54,538 帧发动神之手，下一帧两名头目各掉 5 点血。第 54,613 帧的同一次踢击
分别造成 18 和 36 点伤害。第 54,838 帧能量耗尽，两帧后第一名头目再掉 5 点血。
另一条 CPU 路线从新游戏开始，消耗 22,943 行输入，66 次音频等待全部匹配。
第 56,183 帧玩家剩 9 点血，两名头目分别剩 239 和 338 点血。两条路线都还没清场。
`1dc925a8` 完整回归通过了 446 项原生测试和 11 个 Windows 目标的验证。

<a id="standing-arena-seven"></a>
## Arena reinforcements / 竞技场增援

### Direct3D 11 on Windows / Windows 显卡实测

A muted replay of `9db48c9b` went from New Game to R103 tick 48,967.
It matched 22,144 R100 updates, 15,464 later input rows and 66 audio
waits against the CPU recording. The device presented 48,812 scene
frames and 90 movie frames. All four graphics error counters stayed at
zero. We checked 63 pairs of world and composite images.

Our first capture request failed at scene 47,096 during room teardown.
The next run kept the same controls and played the full transition.
We sampled gameplay on either side of it. Scene 48,019 contains the
arena beneath a black fade. The room is visible at 48,058. The wheel
highlights Shockwave at 48,256. The recording runs past the first two
removals. The wall defect at 40,720 still reproduces in both layers.

在 `9db48c9b` 上从新游戏连续运行到竞技场第 48,967 步。显卡回放与
CPU 记录对齐了 R100 的 22,144 次更新、后续 15,464 条输入和 66 次声音等待。
静音测试呈现了 48,812 帧场景和 90 帧影片，四项绘制错误计数均为零，
核对了 63 组场景层与合成画面。

第一次取图在旧房间卸载中的第 47,096 帧失败。复测保留了相同操作和整个
转场，在转场前后取图。第 48,019 帧的场景层已有竞技场，合成画面仍为
黑屏。第 48,058 帧已可见室内，第 48,256 帧轮盘选中 Shockwave。
显卡回放覆盖前两名敌人退场。第 40,720 帧的墙面缺失仍可复现。

### No-card CPU replay / 无记忆卡 CPU 回放

From New Game, `f09eb8f1` reached tick 51,897 without a retry. It consumed
18,657 input rows and matched all 66 audio waits. A separate short run
agreed across 4,612 player updates, 18,130 enemy records, 3,544 arena
controls and 38 roulette transitions. Use `tools/verify-r105-battle.py`
with `--r103-standing-wave 7` to check a recording of this route.

The first six opponents reached zero in the order 2, 6, 3, 7, 5, 4.
The script registered six at tick 50,499. A pickup restored HP from
3 to 33 at 50,641. Both reinforcements took damage at 50,806. Fighter 9
went from 10 HP to zero during a get-up at 51,656 and left the roster
at 51,784. Gene survived with 1 HP and kept fighting. Fighter 8 had
190 HP and both bosses had 615 HP each at the end.

This verifies seven physical removals. Script credit for the last pair
and an arena clear remain unverified on this route. The older clear
recording used a different build. Its controls diverge before the second
roulette confirmation on the current build.

The full run on `f09eb8f1` passed 446 tests across 395 prepared modules
and verified 11 Windows targets. It left 20 optional checks unselected.

`f09eb8f1` 从新游戏连续运行到第 51,897 步，全程未重试，执行了
18,657 条输入，66 次声音等待全部一致。与独立短回放逐项对照，
4,612 条玩家状态、18,130 条敌人状态、3,544 条竞技场输入及 38 次轮盘变化
均一致。用 `tools/verify-r105-battle.py` 的 `--r103-standing-wave 7`
选项可以复核这条路线。

前六名敌人的血量依次归零，编号为 2、6、3、7、5、4。第 50,499 步
脚本确认六人被击败，第 50,641 步拾取道具，生命从 3 恢复到 33。
第 50,806 步两名增援同时受击。第 51,656 步，9 号起身时从 10 血降到零，
第 51,784 步退场。主角剩 1 血，仍能继续攻击。结束时 8 号剩 190 血，
两名首领各剩 615 血。

本次确认七名敌人退场。最后一对敌人的脚本计数和本路线清场仍待验证。
旧版清场回放的输入在当前版本第二次确认轮盘招式之前已经出现分歧。

`f09eb8f1` 的完整回归准备了 395 个模块，通过 446 项测试并核验
11 个 Windows 构建目标。另有 20 项可选检查未运行。

<a id="standing-gate-arena"></a>
## Street gate to arena opening / 街区开门与竞技场开局

### Windows graphics / Windows 画面

A muted Direct3D 11 replay on `b1c5c810` reached tick 46,350 from
New Game. It presented 46,196 scene frames and 90 movie frames. All
four graphics error counters stayed at zero. The paired replay matched
22,144 R100 updates, 53 audio waits and 14,226 later inputs. We captured
both the world and final composite for 56 scenes.

The HUD shows 5,400 G at scene 46,016. The gate starts to part by 46,021.
Two approaching fighters are visible through the gate at 46,048 and
reach Gene by 46,184. Both image layers at 34,519, 40,719 and 40,720
match the previous replay byte for byte. The opponent still has visible
holes against the wall at 40,720. The input tapes diverge at Move 34,861,
so later camera angles differ. This graphics run ends in R102.

静音 Direct3D 11 回放从新游戏运行到第 46,350 次更新，呈现了 46,196 帧场景
和 90 帧过场视频，四项图形错误计数均为零。配对回放核对了 R100 的 22,144 次
更新、53 次声音等待和后续 14,226 条输入，另保存了 56 组世界层与合成层画面。

场景帧 46,016 显示 5,400 G，46,021 可见门缝，46,048 可见两名敌人穿过大门，
46,184 两人已接近主角。34,519、40,719 和 40,720 的两层画面与上次逐字节一致。
40,720 仍有部分敌人身体被墙面穿透的现象。两条输入从 Move 34,861 起不同，
之后的镜头也有差异。这次绘制验证止于 R102。

### CPU gameplay / CPU 玩法

On the standing transformation route, seven removals yield six net
defeats. The transformation added an enemy. The fourth stamp reached
zero HP at 45,939, earned credit at 46,035 and disappeared at 46,077.
The 300 G pickup brought the wallet to 5,400 G at 46,060. Area 15
triggered the gate at 46,174, with collision and both panels changing
on that update. Panel motion finished at 46,224. The
`--r102-standing 7` and `--r103-standing-entry` profiles check the
street and the subsequent menu transfer separately.

A fresh no-card replay on `9db48c9b` reached R103 at 47,286. It used
15,464 inputs and matched 66 sound waits through tick 48,967. Roulette
command 14 at 48,408 and 48,702 defeated fighters 2 and 6. The first
wall impact uses the actor's own animation sequence after the wait
resource is released. A fast diagnostic matched all 1,682 player rows,
6,003 enemy rows, 351 arena inputs and 38 wheel transitions in this
interval. Six fighters remain, and Gene still has 3 HP. This route has
no verified arena victory or graphics replay beyond the street gate.

站立变身增加了一名敌人，七次退场净计六人。4 号敌人在 45,939 生命归零，
46,035 计入击倒数，46,077 从场上消失。46,060 拾取 300 G 后持有 5,400 G。
46,174 触发区域 15，同次更新中碰撞关闭，两扇门开始移动，46,224 移动完成。
街区与后续选关分别由 `--r102-standing 7` 和 `--r103-standing-entry` 校验。

另一次无记忆卡的完整 CPU 回放从新游戏开始，在 47,286 进入 R103，跑到 48,967，
消耗 15,464 条输入，匹配 66 次声音等待。48,408 与 48,702 两次确认轮盘指令 14，
先后击倒 2 号和 6 号敌人。首次撞墙时，等待资源已释放，特效从敌人自身的动作序列触发。
快速测试与完整回放在这段的 1,682 条主角记录、6,003 条敌人记录、351 条竞技场输入
和 38 次轮盘变化上完全一致。场上还剩六名敌人，主角剩 3 点生命。这条路线尚未验证
竞技场胜利，也未验证离开街区后的实际绘制。

<a id="r102-street-armed"></a>
## Continuous pickup replay and armed counters / 连续绘制与持械反制

On `b0e5e1be`, a hidden, muted Direct3D 11 replay ran continuously from
New Game to tick 44,960. The verifier matched 22,144 R100 updates, 53
audio waits and the later input schedule. The run consumed 12,836 input
rows. It presented 44,806 scene frames and 90 movie frames with all four
graphics error counters at zero. The 39 sampled scenes have both world
and composite captures. Both layers at 34,518–34,520 matched the shorter
corrected run byte for byte.

An opponent partially disappears against a wall at scene 40,720. The
defect is visible in the world layer. Scene 44,776 shows the 2,000 G
award. At 44,804 the HUD still shows 4,900 G while the observed CPU
wallet already holds 5,100 G. This comparison covers the input schedule
in R102. The detailed enemy and wallet history comes from CPU traces.

The separate New Game CPU run on `80e3cd32` used 13,066 inputs and matched
53 audio waits. Run `tools/verify-r105-battle.py --r102-armed` on that case
to check the six removals, pickups and continuing fight. The same opponent
(stamp 4, dependency 0x227) went from 322 to 284 HP, countered at ticks
45,021 and 45,157, parried at 45,175 and began a sweep at 45,185. The
recording ends at 45,190 with Gene at 3 HP, the room count at five and
the gate closed. Surviving the sweep remains unverified.

`b0e5e1be` 的隐藏窗口静音 Direct3D 11 回放从新游戏连续绘制到 44,960。
验证器比对了 R100 的 22,144 次更新、53 次声音等待和后续操作时序。
全程消费 12,836 条输入，呈现 44,806 帧场景与 90 帧过场，四项图形错误计数
均为零。39 个采样场景均保留世界层和合成画面。其中 34,518 至 34,520 两层数据
与修正后的短回放逐字节一致。场景 40,720 中靠墙敌人的部分身体在世界层就已缺失。
44,776 能看到 2,000 G 奖励，44,804 的界面仍显示 4,900 G。同期 CPU 记录的钱包
已为 5,100 G。R102 比对的是操作时序，敌人和钱包的逐步记录来自 CPU。

另一次 `80e3cd32` 无画面回放从新游戏用完 13,066 条输入，匹配 53 次声音等待。
用 `tools/verify-r105-battle.py --r102-armed` 可复核六人退场、拾取和后续交手。
编号 4 的敌人从 322 点血降到 284 点，在 45,021 和 45,157 两次反制，45,175 格挡，
45,185 开始横扫。回放在 45,190 结束，主角剩 3 点血，关卡净计五人，出口仍关闭。
尚未验证主角能否躲过这次横扫。

<a id="r102-street-six"></a>
## Six removals and a 2,000 G pickup / 六人退场与 2,000 G 拾取

The native CPU replay on `b0e5e1be` started from New Game with an absent
card and no retry. It cleared R105, selected Continue and entered R102
at tick 38,681. It consumed all 12,836 recorded inputs and matched 53 audio
waits through tick 44,960. The transformed enemy interrupted an earlier
sweep. Gene recovered from 1 HP to 21, activated God Hand at tick 44,166
and took a hit that left him with 3 HP at tick 44,667.

| Event / 事件 | Tick / 更新点 |
| --- | ---: |
| Transformed enemy reaches zero HP / 变身敌人生命归零 | 44,829 |
| Net count becomes five / 关卡净计五人 | 44,905 |
| Actor leaves the roster / 敌人从名单移除 | 44,907 |
| Wallet rises from 3,100 G to 5,100 G / 拾取 2,000 G | 44,930 |

Use `tools/verify-r105-battle.py --r102-standing 6` with the observed CPU
case. The room debits one registration when the child appears. Six
removals leave the gate closed. On a separate branch, `04088b12` verified
a guard and evade with the transformed enemy still at 194 HP.

A hidden Direct3D 11 comparison on `0a687c32` corrected the destination
of the 512 × 448 screen copy to 256 × 224. The baseline and correction
matched across 42,400 input records. The world and composite changed at
scenes 34,519 and 34,520 only, among seven samples. Each run skipped
23,605 earlier draws. This comparison covers the effect before the sixth
removal. HUD echoes and the partial disappearance of an opponent at
scene 40,720 still need investigation.

`b0e5e1be` 的原生 CPU 回放从无存档新游戏开始，打通 R105，在地图上选择继续，
于第 38,681 个更新点进入 R102。全程未重试，至 44,960 用完 12,836 条操作，
53 次声音等待均匹配。主角从 1 点生命恢复至 21 点，在 44,166 发动神之手，
44,667 受击后剩 3 点。变身时新增一名敌人，六次退场后关卡净计五人，门仍关闭。
另一路线 `04088b12` 验证了变身敌人防御和闪避，当时它还剩 194 点生命。

另一次隐藏窗口的 Direct3D 11 对照在 `0a687c32` 上验证了屏幕复制目标尺寸
修正为 256 × 224。两次回放均跳过前段 23,605 次绘制，42,400 条输入记录一致。
七个取样场景中仅 34,519、34,520 两处的世界层和合成画面改变。此对照没有覆盖
第六人退场。界面残影和 40,720 处对手身体局部消失仍需查证。

<a id="r102-street-five"></a>
## R102 combat on Windows and five CPU removals / Windows 街区战斗和 CPU 五人退场

Both runs started from New Game with an empty card, cleared R105 and chose
Continue at the save map. Gene entered R102 at tick 38,681 with 1 HP and
2,700 G. Both matched all 53 recorded sound waits without a retry.

* **Windows, `d51e34d0`.** The muted Direct3D 11 run completed 42,400 ticks,
  presented 42,246 scene frames and 90 movie frames without skipping draws,
  and reached the fourth removal with 1 HP and 3,100 G. The CPU comparison
  covered 22,144 opening updates and 10,276 subsequent input rows. The run
  recorded 32 selected presentations. At scene 34,519 an earlier HUD image
  is visible in the world layer under the current overlay. Part of a fighter
  becomes translucent between scenes 40,719 and 40,720. Both effects need
  comparison with the original game.
* **CPU, `0f83b611`.** The replay consumed all 11,226 input rows through
  tick 43,350. The second opponent spawned a replacement at 40,874,
  before the parent received credit at 40,913. The replacement still had
  259 HP at the end. The fifth opponent reached zero HP at 42,951, counted
  at 43,047 and disappeared at 43,089. Gene recovered to 21 HP at 43,260.
  The net count is four. The exit requires six and additional room conditions.
  This build passed 446 native tests and verified 11 Windows targets.

两次回放均从无记忆卡的新游戏出发，打通 R105，在存档地图选择继续。
主角在第 38,681 次更新时以 1 点生命和 2,700 G 进入 R102。两次都没有重试，
53 次声音等待均匹配。静音回放无法验证听感。

* **Windows，`d51e34d0`。** Direct3D 11 静音回放完成 42,400 次更新，
  连续呈现 42,246 帧场景和 90 帧过场，无跳绘。第四名敌人退场后，主角剩
  1 点生命和 3,100 G。与 CPU 回放核对了开头 22,144 次更新和后续 10,276 条
  操作，另保留了 32 帧采样。场景帧 34,519 的世界图层里能看到上一层界面残影。
  从场景帧 40,719 到 40,720，角色身体局部变为半透明。这两处仍需和原版比对。
* **CPU，`0f83b611`。** 回放完成 43,350 次更新，11,226 条操作全部用完。
  第二名敌人在 40,874 生成变身敌人，原敌人到 40,913 才计入击败数。变身敌人
  结束时还剩 259 点生命。第五名敌人在 42,951 生命归零，43,047 计数，
  43,089 退场。主角在 43,260 回到 21 点生命。关卡净计击败四人，
  开门需要净计六人并满足其他房间条件。此版本通过 446 项原生测试，核验了
  11 个 Windows 构建目标。第五人退场和回血仍待图形回放验证。

<a id="r102-transform"></a>
## R102 street transformations / R102 街区变身战斗

Both CPU replays start at New Game with an empty profile. They clear
R105, leave by the original door, select Continue in R002 and enter
R102 at tick 38,681. They use the recorded controller, with no Retry
or forced entry. Both matched 53 sound waits and consumed all recorded
inputs. Each route crosses the Heat hit that stopped the earlier run at
40,101. The first opponent leaves at 40,428 in both runs.

两次 CPU 回放都从无存档的新游戏开始，打通 R105，经原版出口进入 R002，
在地图选继续，于第 38,681 个更新点进入 R102。全程使用录制的手柄输入，无续关、
无强制换房。两条路线都匹配了 53 次音频等待，输入全部用完，均通过了此前
在 40,101 处中断的神之手发动判定。第一名敌人均在 40,428 退场。

| Build / 版本 | Profile / 验证参数 | Rows / 后续输入数 | Spawn / 生成 | Last tick / 终点 | Child HP / 变身敌人血量 |
| --- | --- | ---: | ---: | ---: | --- |
| `aaf30e02` | `--r102-escape` | 9,046 | 40,840 | 41,170 | 330 → 318 → 306 |
| `ed5f6a27` | `--r102-air` | 9,336 | 41,194 | 41,460 | 330 → 318 → 294 |

The room counts live registrations. A spawn subtracts one from the
defeat count before the parent is credited on the next tick. Both
runs end at one net defeat. The escape route checks the wait, fall
and flip. The other route checks the lift at 41,215, landing at 41,234,
an interrupted attack and a second strike. Player HP went from 1 to
21 at 41,220, then back to 1 at 41,363. The collision test separately
checks the two damage splits, 30 + 10 and 45 + 15, after the attack
timer expires. Use `tools/verify-r105-battle.py` with the corresponding
profile and a complete local replay folder.

关卡按存活登记数计算击败数。变身敌人生成时先扣一次，下一次更新才计入原敌人的退场，
所以两次回放都只净计击败一人。第一条路线验证了等待、倒地和翻身。第二条路线验证了
第 41,215 次更新时起跳、第 41,234 次更新时落地，以及首击被打断后的第二次出招。
主角在 41,220 从 1 点血恢复至 21 点，在 41,363 回落至 1 点。独立碰撞测试还检查了
攻击加成失效后已经发出的两种伤害分配，分别是 30 加 10 和 45 加 15。
可用 `tools/verify-r105-battle.py` 配合上表参数和完整本地回放目录复验。

**Graphics scope / 画面范围**

A separate Direct3D 11 run of `2c707624` reached R102 at tick 38,860
without skipping draws. It presented 38,706 scene frames and 90 movie
frames. The CPU and device runs matched all 22,144 opening updates,
7,558 later controller rows and 53 audio waits. The renderer, world,
post-effect and window error counters stayed at zero. One of 28 captures
shows a doubled HUD during the R105 defeat effect. The cause is open.
Neither of the later street fights has been verified on the GPU.

另一次 `2c707624` 的 Direct3D 11 回放全程绘制，运行至 R102 的第 38,860 个更新点，
显示了 38,706 帧场景和 90 帧过场视频。设备与 CPU 回放的开场 22,144 次更新、
后续 7,558 条输入和 53 次音频等待均匹配。渲染器、场景、后处理和窗口均未报告错误。
28 张抽帧中有一张在 R105 击败特效期间出现界面重影，原因待查。两条街区战斗路线仍待 GPU 验证。

The full `ed5f6a27` build prepared 395 modules and passed 446 native
tests. Twenty optional checks were skipped. The reports and executables
for all 11 Windows targets matched their recorded hashes.

`ed5f6a27` 完整构建准备了 395 个模块，通过 446 项原生测试，跳过了 20 项可选检查。
11 个 Windows 目标的报告和程序均与记录的哈希一致。

<a id="r105-to-r102"></a>
## New Game through R105 and R002 to R102 / 从新游戏经 R105、R002 进入 R102

Revision `2c707624` fixes the return from heavy recoil, preserves the
original wall test for transformed enemies and restores melee after
successive guards. Earlier inputs can now change the order of attacks,
drops and random draws. This route starts from New Game with an empty
profile and uses only physical controller inputs. No Retry, preset gate,
exit pose or controlled room handoff was enabled.

版本 `2c707624` 修正了重受击后的返回流程，恢复了变身敌人的原版墙面判断，以及
连续防御后转入近战的动作。攻击、掉落和随机数调用顺序都可能随之改变。本次回放从
空白档案开始新游戏，只使用手柄输入，全程没有续关、预开门、预设站位或强制换房。

| Native tick / 更新点 | Verified event / 已核实事件 |
| --- | --- |
| 27,516 | First R105 input with 18 HP / 首次在 R105 接受输入，剩 18 点血 |
| 31,186 | Healing pickup restored HP from 4 to 100 / 拾取回复道具，血量从 4 恢复到 100 |
| 34,671 | The ninth opponent reached zero HP. Gene had 1 HP / 第九名敌人血量归零，主角剩 1 点血 |
| 34,748–34,772 | Last enemy left the roster, then money rose from 700 to 2,700 G / 最后一名敌人移除，金钱从 700 增至 2,700 G |
| 35,215 | The original exit led to R002 / 通过原版出口进入 R002 |
| 38,584–38,586 | Down, release and Cross selected Continue / 按下方向下键、松开、按叉键选择继续 |
| 38,681–38,860 | R102 entered gameplay and issued 179 frames of render commands / R102 进入游戏状态，生成 179 帧渲染指令 |

The native combat verifier checked nine distinct actors through defeat
and removal, the transform request, the reward and the complete menu
sequence. All 7,558 R105 and menu input rows were consumed. Two normal
boots agreed through tick 38,583, just before the menu inputs diverged.
The CPU checks do not establish pixel fidelity or a full playthrough.
The build prepared 395 native modules, passed 446 tests and skipped
20 optional checks. All eleven Windows target reports and executable
hashes were checked. A second CPU run without the extra observers
repeated all 53 audio waits. Extending the route into R102 combat
stopped at `0x0020A178` on tick 40,101 when the activation wave
reached an enemy during a melee attack.

原生战斗校验覆盖 9 名敌人的出场、击倒和移除，变身请求、奖励入账以及完整的菜单操作。
R105 和菜单的 7,558 条输入全部用上。两次正常启动的状态逐帧一致，直至第 38,583 个
更新点，随后菜单输入分开。CPU 验证范围不含画面准确性或完整通关。构建准备了 395 个
原生模块，446 项测试通过，另有 20 项可选检查跳过。11 个 Windows 构建目标的报告
和可执行文件哈希均已核对。去掉额外观察器的复跑也匹配了全部 53 次音频等待。继续进入
R102 战斗后，神之手发动波命中正在近战攻击的敌人，第 40,101 个更新点停在 `0x0020A178`。

## R102 exit, R103 Retry and arena contacts / R102 出口、R103 重试与命中

These runs start from a prepared R102 save with no defeats credited
toward its gate. The six defeats, area entry, interaction, save map,
transition and Retry all used normal controller input.

| Source | Verified scope |
| --- | --- |
| `6b6a8043` | Circle 17391, Down 17721, Cross 17731. R103 load at 17775, gameplay state at 17805 and player updates after the cutscene at 18692. CPU and Direct3D each matched 18821 pairs. The device presented 2797 scene frames and matched 46 audio waits with no renderer errors. Draw skips used [800,5824) and [5931,16630). |
| `c7406960` | The later Circle at 17423 also crosses the exit. The corrected CORE 1E variation retains program 1F through fade. A fresh CPU replay matched 18853 pairs and ended in R103 with 1 HP. |
| `7338623b` | Death at 18931, Retry ready at 19095, Cross at 19201. R103 returned to gameplay with 100 HP at 19279. All 19388 CPU pairs and 58 audio waits matched. The same input on Direct3D matched all 19388 pairs and 58 waits, with 3363 scene frames, the same two draw skips and zero renderer errors. Three card files stayed unchanged. Windows main and both QA executables built. The full native run passed 445 tests in 1314 steps, with 20 optional checks unrequested. |
| `7338623b` | Separate reset branch matched 21490 pairs. A newly authored neutral sample for the independent poll at 21491 and native display synchronization allowed two further updates into room 0020 state 1. These two ticks have no historical comparison. |
| `8c6db9dc` | Both first-wave targets took the equipped skill 37 contact. The original room poll registered stamp 3 and began wave two at 20317. A fresh CPU replay matched 21254 pairs, with 40 HP left. The 38 focused native tests passed. No arena clear is claimed. |

An earlier device run requested a world capture on a loading update
with no pre-UI frame. It ended at 17775 and is excluded from acceptance.
The capture schedule is independent of the controller and wait tapes.

### Repeated CPU measurements / 重复 CPU 计时

The PSMT8 and PSMT4 pitch check now compares page strides once.
The original per-pixel loop served as the oracle for 82960 checks.
Alternating `475a4c6e` and `0c3556ff` in ABBA and BAAB order gave
eight runs of the same 4399 updates. Inputs and states matched in all
eight. The physical sound-node count yielded two full observation
digests. `tools/compare-cpu-replay-timing-batch.py` kept all eight logs,
refused eight cross-group pairs and found mean replay time fell from
16.760 to 13.870 seconds in one group and 16.228 to 14.739 in the other.
Run counts were 2 vs 1 and 2 vs 3 respectively. Wall time includes
scheduling. This comparison covers that CPU replay only.

从预备存档开始，六次击破、开门、选择继续和重试都由手柄输入推动。
两种离开 R102 的时机均已进入 R103。重试分支从 1 点生命战败后恢复到 100 点。
同一版本的图形回放匹配 19,388 组输入与状态。
后续 CPU 版本在第 20,317 步登记了竞技场的一次击破并启动第二波，尚未清场。
另一条重置分支在第 21,491 步补了一次独立的中性手柄采样并使用本机显示同步，
随后进入房间 0020 的状态 1。末两步是新执行结果。此前一次图形回放在加载时
请求没有世界画面的截图而中止，未计为通过。

纹理行距校验已改为按页跨度判断，82,960 组对照均与逐像素算法一致。
八次交替测试中，音频结点计数产生了两组完整观测记录。只在各组内部比较，
两组回放的平均耗时均下降。该测量范围限于这条 4,399 步的 CPU 回放。

## R102 double gate and R100 street / R102 双扇门与 R100 街道

A prepared-save route carried Gene through the R102 gate with 1 HP.
The original camera event starts when the player enters area 15 with
the required room and actor flags. The panel task and the camera have
different end times. The player crosses the old collision plane later.

| Event / 事件 | Native update / 步数 |
| --- | ---: |
| Fourth, fifth and sixth defeats / 第四、第五、第六次击破登记 | 14,208 / 15,045 / 16,032 |
| Area 15 entered, gate bit set, five actors added / 进入 15 号区域，开门标志置位，新增五个角色 | 16,721 |
| One collision triangle disabled / 关闭一片门碰撞面 | 16,722 |
| Camera event ends / 过场镜头结束 | 16,765 |
| Panel task finishes after 50 moves / 两扇门移动 50 次，任务结束 | 16,772 |
| Player crosses the former gate plane / 玩家跨过原门碰撞面 | 16,975 |

On `0152ab9f`, the full build selected 444 native tests across 1,316
steps. They passed. Twenty optional hardware or codec checks were
excluded. Two Direct3D runs matched the CPU input and state pairs through
16,522 and 16,781 respectively. Each skipped drawing from tick 800 through 5,823. The other omission ran from 5,931 through 14,059 for the
combat run and through 16,629 for the gate run. They presented 3,069
and 758 scene frames. Neither run claims an uninterrupted framebuffer
history before the final drawing interval.

On `86fe4334`, a single forward-only session combined six controller
segments with three walks. A fresh run without navigation matched all
16,781 inputs and states. On `7993b4fa`, a stock CPU replay went on to
cross the gate. The last completed update was 17,004. Update 17,005
stopped at `0021151C` while a returning enemy selected its idle motion.
That terminal observation is included in the 17,005 matched pairs.
A separate Direct3D replay of the 17,004 completed ticks matched all
inputs and states and presented 3,551 frames with zero renderer errors.
It used the same two draw omissions as the combat run.

On `41954766`, the idle and turn selection used the retained home object.
A fresh CPU replay matched 17,422 pairs with 1 HP left. A continuation
pressed Circle at 17,423 and stopped at the audio service `002CE588`
at 17,454 in R102. Only the prefix through 17,422 was compared on
that continuation.

在 R102 预备存档路线中，Gene 剩余 1 点生命。开门镜头结束后，门扇又继续移动了一段时间。
上表分别记录了触发、碰撞变化、门扇移除及实际通行。两次 Direct3D 回放分别用于检查战斗
和开门过场，前段各跳过两段绘制。分段选路工具只生成手柄输入，关闭导航后从头重放了全部
16,781 步。后续版本已验证穿过大门，正常更新至第 17,004 步。第 17,005 步的停止状态
也匹配，但这一步没有完成。独立的 Direct3D 回放核对了已完成的 17,004 步，沿用战斗回放的
两段跳绘范围，共呈现 3,551 帧，渲染错误为零。

修复追兵的待机和转向动作后，CPU 回放已匹配 17,422 步，Gene 剩余 1 点生命。
续跑在第 17,423 步按下圆圈键，第 17,454 步停在音频调用 `002CE588`，尚未离开 R102。
此次续跑的比对范围截至第 17,422 步。

On the separate R100 New Game run, `9c233e4f` presented 10,850 scene
frames and 90 movie frames over 11,000 ticks. The device and CPU agreed
on all 9,135 player updates. The eighth defeat registered at 9,448.
Four enemies remained active at the last gate observation and both
gates were closed.

在独立的 R100 新游戏路线中，Direct3D 运行 11,000 步，呈现 10,850 帧场景及 90 帧过场影像，
9,135 次主角更新与 CPU 记录一致。第 9,448 步登记第 8 次击破。最后一次检查门状态时仍有
4 名活跃敌人，两扇门均未打开。

## R102 second defeat and Direct3D replay / 第二次击破与图形复核

On the prepared R102 save, CPU QA matched the retained input through tick
11,641. Releasing Triangle allowed the original landing wait to finish.
The completed room update changed the defeat count from one to two at
11,738, and stamp 2 left the roster at 11,780. Gene had 36 HP at the
12,991 cap. A zero-HP contact alone does not establish a defeat.

At scene 11,044 (tick 11,194) a 2EC398 trail vertex had Z 67,112. The
old consumer rejected values above 65,535 before interpolation. Source
`096e6739` admits the 24-bit field and retains the renderer's Z16 pixel
conversion. The renderer test compares full color and depth surfaces with
an independent calculation, including a triangle that crosses this limit.
The Direct3D replay then matched 12,991 native input and state pairs with
no ignored fields. It skipped drawing in [800, 5824) and [5931, 9185),
presented 4,413 scene frames and captured 18 world/composite pairs.

R102 预备存档路线在第 11,641 步后松开三角键。落地等待结束后，第 11,738 步
房间计数从 1 变成 2，第 11,780 步编号 2 的敌人离场。第 12,991 步 Gene 剩
36 点生命，门仍关闭。单次攻击把生命扣到零时尚不能确认房间计数。

第 11,044 个场景帧的拖尾顶点深度为 67,112。修正后保留 24 位深度参与插值，
再在像素阶段处理 16 位深度。渲染测试逐像素核验颜色与深度，图形回放匹配
12,991 组原生输入和状态，实际呈现 4,413 帧场景并采集 18 对画面。两段早期绘制
已跳过。此次验证不涵盖 PS2 实机画面对比、全房间清场或跨关连续游玩。

## Transform lifecycle, Retry and original E2 benefit / 变身生命周期、重试与原E2收益

Frozen source `eafbfcbf` passes441 actually executed native tests /1305 steps;
1725 authored files /1399 native compile inputs are authenticated. Main, CPU and
Direct3D QA build from this source. Five distinct native route references match:
R10015001 Move observations/cap17500; R101getup18929; Retry20500 including fresh
room reentry; R102 prior9257/9240 pairs, then complete frames9282/9283. The next
R102 frames9283/9284 still stop at300628 effect cleanup. No room clear is inferred.

At9265 the original E2 benefit completes, proved by Work610=3E2 afterFFFF;
Heat fills, player4F0 gets01000000, and actual0:DE prepares1422/queues native890.
Money200 is unchanged because Heat was not full before collection. The unrelated
2:C8 NULL branch is component evidence, not this run's selected sound. Exact OM
handle and complete item retirement are not measured by the enemy observer.

Same-source GPU repeats9282 input/state pairs,704 scene+186 card Presents and
zero renderer/world/effect/window errors. Five world/composite pairs end at the
actually presented9132. Body/legs are visible and opaque; a card obscures the
head, so complete mesh appearance remains unverified. Audio is software-muted,
with10% per-process volume readback, not an audible-playback claim.

A separate failed schedule skips across the transform and stops at9203/scene9053
with an OT effect preparation failure. Same EXE/input with drawing retained from
9185 passes. Failed evidence remains failed; the planner now accepts explicit
retained drawing intervals. Recorded summaries and source identities have
separate scopes. Comparisons repeat retained native recordings, not PS2 hardware.

本节点完成原生起身／后续AI、Retry确认后重进房间、变身后续与E2实际收益；441项原生测试通过。
同源GPU验证9,282条输入／状态、704场景帧；保留失败跳绘安排并修复计划方法，不修改绘制历史证书。
新敌人头部仍被卡片遮挡，完整外观未验收；效果清理、更多动作与完整游戏流程继续开发。

## Registered transform and paired-death integration / 变身构造与配对死亡整合

Frozen source `b79dd46` passes439 actually executed native tests /1300 steps;
20 optional checks are unrequested. The source and all1385 native inputs are
authenticated across1708 authored files. Main, CPU and waypoint builds pass.
CPU SHA256 `c91366eff10065edaf2e7185e8d922e359adae62960f8c2f3fa0df2bae83b09d`
and its827-file compile-source map equal executed source `1145506`. Final
fixture correction and evidence-tool additions do not relabel the old launches.
The first full run remains failed under its own revision: the legacy direct
CORE5 test still expected placeholder ADPCM and lacked external ADX config.
The corrected fixture verifies actual AFD0 stereo24k/71689 PCM, native gain and
missing-key/AFD retry; all439 tests then execute and pass in a new report.

R100 matches15001 Move observations through tick17500/frontier0, natural defeat.
R101's paired-grab/death recording matches all19200 raw/state pairs and reaches
Retry readiness with Gene0/key1. D6 and two distinct B4 events reach actual native
submission. This does not establish a completed Retry/reentry. A separate original
counter tape matches18831 pairs; MD0 CORE7 is prepared at18832, then CORE134 stops
that same frame before its voice update. Old exchanged227 CORE7 retains its own
runtime dispatch. No R101 exit or second-key claim follows from either tape.

Both actual R102 flags0/02000000 requests complete original330HP initialization,
correct1BC0/1CE8 motions, shadow, collision, CORE58:3 effects, original behavior,
six hitarea units and final factory return. Their complete9199/9240 prefixes match,
then stop291D48 at9200/9241. Original room logic counts live actors, so the new
child changes1->0 rather than establishing another defeat. Door remains closed.
CPU cards and13/27/26 game-visible audio release waits remain verified; CPU output
is software-muted with per-process10% volume readback.

Original CORE5 flag8/+28=0 selects AFD0/member0 rather than the SPU placeholder;
the24k decoder matches an independent complete reference. Registered finite
SEQ sources and CORE5/7 pending voices retain their issued source epoch. Real
same-address valid replacements reject stale pending requests; detached voices
keep the separately verified independent playback behavior. The entire constructor
is checked against its original source before new typed ownership is admitted.
Wrapper invalid-source checks precede node writes and the three timer draws.

Separate c6d11e5 GPU evidence matches9199 raw/state pairs,646 scene Presents and
186 card Presents. Scenes9047/9048/9049 have world/composite captures; a separately
versioned bounded QA observer experiment preserves all six hashes while recording
actual submissions. That observer is not part of this milestone's default program.
The newborn's alpha0 and the parent's submission are observed. Body gaps/dark
triangles remain visually unresolved, so complete220 appearance is not accepted.
No later source receives these pixels as a new run.

快照b79dd46实际执行439项／1300步骤全部通过，主程序、CPU及航点构建和源码身份已核验。
CPU与原1145506实跑字节和全部编译输入相同，旧失败的全套回归及旧进程身份均保留。R100自然
死亡、R101配对抓取后死亡／Retry准备、R102两种正确变身构造均有实际记录；仍未清场或打通出口。
另一条原反击录带的新CORE7仅完成准备，随后CORE134阻塞，不能声称已播放。R102下一帧仍停291D48，
生成使原存活计数1→0。独立c6图形有真实呈现和六张捕获，出生外观存在未解决缺口，不等同完整可见
验收。具体限度与下一入口见[当前README](../README.md)及[进度数据](progress.json)。

Build reuse453/rebuilt6 counts programs, including optional targets; all439 selected
tests still execute. The strict early-freezer check preserves validation while
rejecting a real incompatible snapshot in0.0054s vs3.852s in a bounded A/B. This is
not a whole-project speedup claim. The read-only CPU frontier summary tool replaces
repeated manual log extraction and preserves missing/malformed observations.

## Upper route and original reactions / 上层路线与原受击

Source98e7288 passes438 actual native tests/1298 steps, with1687 frozen authored
files and1367 native compile inputs unchanged. Main/CPU/waypoint builds and
source/EXE/launch identities pass. That CPU reproduces15001 R100 Move records
through15635/tick17500,18740 R101 raw/state pairs at11HP/key1, and15959 R102
pairs after the corrected hurt/recovery. R102's counter restores43->46HP,
preserves173C and consumes its two local draws in order; later frame work has
separate draws. Gene naturally dies9562 on that tape. A same-EXE R101 extension
matches18849 observations, passing234D30 grab and236190 short-hold before the
next CORE B2 request stops2CBF78. Card hashes,13/27/26 WAITs and cleanup pass.
An ordinary stick variation reaches the original escape callback, whose next
consumer is separate work. No room clear or second key is claimed.

Actual ELF/C dispatch selects EM0A front9B0/9B8/9C0 with one unsigned MT%3;
real clips have21/21/24frames rather than the old wrong774/11frame selection.
Same4389 hit/draw first changes the pose, then later state/RNG. The original
timer600/recovery services retain the actual bound clip and typed MD2 owner.
Independent ELF/asset/gate review agrees. Appearance1 entry usesBD8/BDC rather
than appearance0's828/82C; actor7 first changes position18677 without another
draw. Earlier five-defeat results keep their own source. Original R101 REL
confirms entry7 as a3E3 drop source; its death/pickup remains unverified.

Separate7098e57 Direct3D tail replay matches18740 raw/state pairs and records
1029 actual scene Presents plus186 MC Presents,17410 omitted drawing ticks,
and world/composite captures18587..18589. Renderer/window/world errors are0;
Movie91/WAIT27/card3 match; three backend session volumes read10% while muted.
Both non-gameplay card windows are drawn. This precedes the later entry-row
fix and does not establish latest-source pixels or full-route rendering.

Same-source CPU/pilot targets share production objects. Waypoint generation
exports normal input and auto-validates stock raw/state; retained captures can
be revalidated without generation. WAIT checks preserve game-visible releases
while recording physical differences. Raw native output is archived under the
writer lock. Exact CPU equivalence checks preserve old launch identities.
The draw planner retains actual menu/card windows plus surrounding drawn ticks;
the existing device verifier still checks presentation/history/media. CPU replay
rejects shared linker output. Canonical builds and shipping behavior are unchanged.

快照98e7288实际执行438项原生测试、1298步骤全部通过，三种程序同源构建。R100自然死亡、
R101上层18740步和R102修正受击后的15959步均复跑；R101仍11HP／钥匙1，后续18849步原
音效停点保留。新原动作行改变旧战斗过程，较早五人结果保留原源身份，第二把钥匙尚未取得。
独立7098图形尾段呈现1029场景帧／186读卡帧，输入、状态、媒体及卡一致，三个世界／合成
捕获有实际Present记录；后续登场修正另有CPU证据。本轮工具减少重复生成和手工猜边界，
并防止测试占用共享链接文件；仍保留原输入、状态和独立设备验收。

## Original C, deferred construction and Retry, December7 / 12月7日原C、延后生成与重试

Frozen `33dbd20` passes437 actually executed native tests /1296 steps,20 optional
checks unrequested.1671 authored files and1358 compile inputs are unchanged;
main/CPU builds pass. One initial full run found a missing Take-contract check
on the original-C entry. That check was restored without changing its negative
test. A later sound fixture also needed its genuine resource binding supplied.
Failed reports retain their original status. The final full run passes all437.

Its CPU EXE SHA-256 is
`1c4006e01019d42c7e3e5f83b592d9678530ce51ac2b54c8c47f8dd9401b07dd`,
identical to the actually executed `fddb0d3` build. Their entire CPU compile-source
maps and production sources match; the only authored difference is that test
fixture. The retained processes reproduce15001 R100 Move observations through
15635/tick17500,18480 complete R101 raw/state pairs, and6400 R102 pairs. This
is explicit executable equivalence, not relabelling those processes as new runs.

Original D140 C is integrated for certified published Take/default owner/rank1/
finite frontal inputs. Native task stacks retain its locals across a real
274238 sound failure; its caller reset suffix executes once. Cleanup cancels
those stacks before sound/resource abort. Pure274238 supports the original
default ranks1..5/kind1 arm, with actual MD0/MD1 timer/PCM retry vectors; higher-rank
gameplay and other species remain separately scoped.

R101's original17B8 loop retains each2952D0 invocation and increments the work
counter after the original return. The actual room's18/20/19/21 packets exercise
the existing constructors and MD0/2/1/0, including original227 texture exchange.
At18444 the actual route creates only stamp18/handle876/HP74;18480 is Gene3/key1,
frontier0. Same-numbered placements from other rooms are not substituted.

The amplified Square post restores original CORE40/121 even outside active Heat.
At R1023475, a bounded read-only QA run matches3476 complete input/state pairs
and correlates the actual actor/SEQ100/manager with all six EST instances.
Five emitter plus nine ESP global draws explain363 ->377; one other ESP uses
the original local LCG. Existing interleaved effects are counted separately.
No MT compensation or fixed later offset is applied. Older2/6 and5/6 routes keep
their source labels. The corrected current route completes original lethal0801
motion, death audio/fade/rank tail and Retry: first ready4742, Cross5809,
100HP5865, battle reentry5915, epoch3/count0/Gene100 at6400. Card hashes,
13/27/26 sound waits and cleanup pass. No room clear is established.

完整快照 `33dbd20` 的437项实际测试、1296步骤通过；20项可选检查未启用，普通程序与CPU
构建成功。最终CPU与实跑 `fddb0d3` 字节相同，生产源码及CPU编译输入相同，明确复用这三条
实跑记录。原C入口参数漏洞及声音夹具初始化问题分别修复，失败报告仍保留，未改负例迁就实现。
R101已实际完成原区域触发后的生成，R102按修正后的原版效果／随机数顺序走通死亡与重试，
6400步100HP、计数0。旧版本的战斗计数保留其自身范围；新版本尚未证明清场。

Build turnaround now uses opt-in authenticated cross-freeze executable reuse.
The final full run reuses456 test executables and rebuilds1, while all437
selected tests still execute. The20 unrequested optional checks are not counted
as executed. Both clean freezes, dependencies, include catalog, toolchain,
recipe and EXE bytes are authenticated. GPU scope remains the earlier C2/2714
bounded tails; no new GPU or audible-playback run belongs to this milestone.

## Counter completion and original item lifecycle, December6 / 12月6日反击结束与原物件生命周期

Full source `b36bf58` passes436 actually executed native tests /1294 steps,
with20 optional checks unrequested. Its1349 compiled inputs and1661 frozen
authored files are unchanged. Main/CPU/device `2714cca` has identical production
source; later changes concern tests and tooling. Direct finite CORE requests are
independent of AI phase, while unsupported descriptor domains and malformed
claimed SEQ origins keep their rejection checks.

Later main/CPU `9c09730` adds typed canonical MD0 four/six-row attack effects,
with three affected native checks,8 diagnostic tool tests and27 wrapper tests
passing. That same CPU reproduces15001 R100 Move observations to17500/frontier0;
Gene is defeated by original damage at17458, without clearing the room.
R101 on that same CPU reproduces16967 complete input/state pairs: key1 at16799,
Gene19, then original counter completion/player state0/frontier0. Separate
`c2aabf6` actual D3D confirms all16967 pairs and980 scene Presents, with15686
omitted middle ticks. The original playing resource survives enemy retirement;
neither actor resurrection nor a replacement player animation is used.

R102 on that same `9c09730` CPU reproduces5758 pairs and2132 room observations. Original
count remains2/6 and the door closed; Gene has9HP. The original OM331 drop
creates3E0, full roulette slots convert its pickup to300 gold at5755, and its
instance leaves the complete roster at5758. Separate `2714cca` D3D matches all5758 pairs,
659 scene Presents/4800 omitted ticks; captures show the300-gold award indicator
(the animated total still reads0G). Inventory0->300 is observed separately. Renderer
errors are0. Both GPU runs separately count186 MC Presents and retain the
recorded release waits; physical audio polls differ but required releases clear.
These are bounded tail presentations, not full-route rendering or room clears.

完整快照 `b36bf58` 的436项实际测试、1294步骤通过，20项可选检查未启用；1349份编译输入及
1661份冻结文件未变。后续 `9c09730` 的普通程序与CPU已构建，三项攻击效果专项通过，
同一CPU完成三条路线复验；R100到17500步无未实现调用停点，但玩家自然死亡。R101原钥匙入库后的
反击已正常结束，16967步Gene19血、钥匙1、普通状态；实际D3D也复现完整记录。R102原掉落物
已完成创建、满轮盘转300金币及名册回收，5758步Gene9血、房间2／6、门关闭，CPU和实际D3D
均对齐。GPU中段省略绘制，不能据此认定全路线画面或通关；具体版本、计数及范围见[README](../README.md)。

The new read-only source/build/launch checker passes6 regression groups and
validates the real native/main/CPU/device receipts, including legacy launches.
The canonical build wrapper now exposes the existing `--keep-going` policy:
independent test failures are collected while the final run still fails.
The wrapper exposes explicit test executable reuse too;27 tool tests pass.
Two runs of the same frozen source demonstrate compile reuse while the test
still executes. A second snapshot still rebuilds because of root identity;
cross-snapshot normalization is not implemented yet.

## Earlier default fall services / 较早倒地服务节点

The earlier full native snapshot is `61ac9be`:436 actual tests /1294 steps pass,
20 optional hardware/codec checks unrequested,1654 frozen authored files unchanged.
Its ordinary Windows and CPU builds pass. Its CPU reproduces R10014680 shared
Move observations to17179/CORE58:2 FX and R1024222 full input/state pairs.

Later integration `b600075` passes four affected native checks and builds both
ordinary main and CPU. R100 now matches14702 shared Move records through17201,
next original death-dispatch25E600 partial. R102 matches4222 full pairs to2FBE50;
stamp16 reachesHP0 at3589. Independent original-room observations at e49 show
one registered death at3628, with the door closed; these are separate read-only
receipts, not counts inferred from an empty roster.

The phase0 heading correction `4d24430` passes its real registered-player,
Give/collision/Take/native-motion fixture. Frontal yaw chooses original2E0/2E8
with one draw; rear yaw chooses540/544 with none. The same source's CPU matches
all16774 R101 inputs/states. Six legal grab escapes culminate at16716 in carrier
42 ->0HP/Gene19. Tick16774 stops at original25E600, key count remains0. The
[README](../README.md) separates these source/executable scopes.

The next combined checkpoint `bc93c68` includes common registered default
death dispatch and the bounded room observer. Five affected native checks pass;
ordinary main and CPU build. Its one CPU executable independently reproduces
R10014702 shared Move records through17201, now in direct local sound7/8 after
binding the original death motion. R101 matches all16815 inputs/states, with
inventory0 ->1 at16799/Gene19. The partial16815 counter continuation117600
concerns a still-playing player clip after enemy unlink; it is not a pickup
animation. The inventory value does not establish complete item/native-object
release or campaign acceptance.

The same CPU also reproduces4417 R102 inputs/states with the new bounded
room observer enabled. Complete epoch2 frames show original death count0 ->1
at3628 and1 ->2 at4298;4416 remains2 with the door closed. Partial4417 returns
null room fields and stops at another enemy's20A7E0. The observer is read-only,
defaults off, and its related seven-file Python checks execute207 tests.

下一整合节点 `bc93c68` 已含共享死亡分派与有界房间观察器，五项相关原生检查通过，普通程序与
CPU构建成功。同一CPU独立复现R10014702条Move，到17201原死亡动作后的直接声音7/8；
R101全部16815步输入、状态一致，16799步库存0→1，Gene19血。16815是敌人unlink后的反击
动画续接停点，不是拾取动画；库存值不能证明道具内存释放或完整游戏流程通过。

同一CPU也对齐R102的4417步，并实际使用新有界房间观察器：epoch2完整帧的原死亡累计在3628步
从0→1、4298步从1→2，4416步仍为2且门关闭；4417部分帧的房间字段为null，停在另一名敌人的
20A7E0。观察器默认关闭且只读，相关七份Python测试文件实际执行207项检查。

Retained original B4 SEQ ownership authenticates actual MD0/MD1 resources and
deferred PCM without room/stamp/AI exceptions. The route proves preparation,
while the recording-transport component independently proves submission. Native
playback remains separate. The exact authored CORE58:2 part0 row now reuses
existing node/ESP1A consumers through actor state changes; HP0 does not retire it.

较早完整原生快照 `61ac9be` 的436项实际测试、1294个步骤全部通过，20项硬件／codec检查未启用，
1654份冻结文件未变；普通Windows和CPU构建成功。后续 `b600075` 四项相关专项通过，R100复现
14702条Move并到17201步死亡入口，R102复现4222步。独立e49只读房间观察在3628步确认一名
敌人的死亡登记、门仍关闭，不能从空roster推算这个数字。

`4d24430` 的真实玩家构造、Give／碰撞／Take专项确认原phase0前后向选择及各自随机数；
同源码CPU全部16774步输入、状态一致，第六次合法挣脱反击把持钥匙敌人42→0血，但仍停死亡
入口，钥匙为零。B4证明区分路线中的准备、组件中的记录提交与硬件播放；倒地part0效果复用
既有node／ESP1A服务，不用HP0提前销毁。完整版本与停点见[README](../README.md)。

Clean main `da0ea20` separately passes two same-source/device R101 tail replays,
each matching14760 raw/state samples. Actual Presents793/921 and omitted ticks
13666/13538 are independently audited;128 additional actual tail frames preserve
all four selected raw world/composite planes. Renderer/world/effect/window errors
are zero. Transition/media states remain drawn and CPU Draw/packets continue.
Wood occludes the selected view: this is bounded tail submission evidence,
not full-route pixel equivalence or complete counter-pose quality acceptance.
独立主线 `da0ea20` 两次GPU尾段验证各对齐14760步，实际呈现793／921帧、省略13666／13538次
中段提交；增加128尾帧后四张所选像素平面一致，渲染相关错误均为零。保留过渡绘制和CPU图形包，
但截图被木障碍遮挡，不代表全路线像素或完整动作画质通过，也不覆盖后续源码改动。

The [route history](route-verification-history.md) retains older original-call
checkpoints. Source-proven counter-probe/SEQ100 ordering and the runtime227
rear-evade MT-tail correction supersede faulty old recordings.
[历史记录](route-verification-history.md)保留旧版节点；反击探测／SEQ100顺序及runtime227后撤末尾
随机抽样的源码修正，不能被旧宿主错误录带反向约束。

## Ordinary R100 on Windows and R102 Retry / Windows 普通开局与 R102 重试

| Run / 测试 | Observed / 实测 |
| --- | --- |
| `f8c9834` ordinary R100 Retry / 普通键盘重试 | Death at tick 3,313, Z at 3,503, control with 100 HP at 3,586, W movement of 2.828 units and a C/Square attack at 3,616. 3,473 scene presentations. Process exit 0 at tick 3,642. / 第 3,313 步死亡，按 Z 重试，第 3,586 步以 100 HP 恢复控制，随后 W 移动、C 攻击生效，窗口正常关闭。 |
| Same `f8c9834` recording on CPU / 同版 CPU 回放 | Full pacing reproduced 3,642 inputs and states and both audio releases. The CPU ended at its recording cap. A title-only accelerated attempt reproduced 3,537 states before the retry audio release was still busy. / 按窗口节拍对齐全部 3,642 步及两次声音放行。单独加速标题阶段的回放在重试退场时遇到音源尚忙，已保留首次差异。 |
| `dd2a147` ordinary Windows R100 / 普通 Windows 键盘开局 | 3,301 Direct3D scene frames, 1,744 player updates, zero renderer, world, effect and window errors. Two grabs returned to idle. Gene reached 0 HP at tick 3,469. The process exited with code 4 at the death BGM call `002CA718`. / 呈现 3,301 个场景帧，完成 1,744 次玩家更新。两次抓取结束后均回到待机。第 3,469 步 HP 降到 0，程序停在死亡音乐调用，退出码 4。 |
| Same Windows recording on CPU / 同一窗口录像的 CPU 回放 | Every raw input and state field matched from tick 1 through 3,469, including RNG and the terminal frame. Five finite title-audio sources drained at tick 446. The recorded release occurred at tick 449. / 从第 1 至 3,469 步，原始输入与状态逐项一致，包含随机数和终态。第 446 步等待五个真实音源排空，复现第 449 步的音频放行。 |
| `e171a69` R102 Retry, CPU / 存档重试 | The saved game reached 0 HP at 4,627. Retry was triggered at 10,732. R102 gameplay resumed at 10,826 and finished the tape with 100 HP. All 11,786 recorded input/state pairs and 14 audio waits matched. Three save files retained their SHA-256. / 从存档开始，第 4,627 步 HP 归零，第 10,732 步触发重试，第 10,826 步恢复 R102 游戏状态。所有输入、状态以及 14 次音频等待对齐，三个存档文件保持一致。 |
| Same `e171a69` CPU executable, west street / 同版西街 | All 4,089 player updates matched with zero tick and scene offset. At tick 5,895 a damageable prop created five effect emitters and reached its next sound request at `002CE588`. / 4,089 次玩家更新的步数和场景序号均无偏移。第 5,895 步受击物件创建了五个效果发射器，随后在声音请求处停住。 |

The `e171a69` snapshot passed 428 native tests. The Windows capture and the
two integrated CPU routes above use the revisions and inputs shown in the table.
Full campaign progression remains unverified.

整合快照通过 428 项原生测试。上表分别列出普通窗口和两条 CPU 路线各自的构建与输入。
全流程通关仍待验证。

## Earlier six-route baseline, December 3 / 12 月 3 日六条路线基准

The clean gameplay snapshot `de72bd2` passes **428 native tests**, with no failed
steps. Its one CPU executable passes all six recordings below. Counts retain
the archive's unit: player updates and raw/state pairs are not interchangeable.

干净玩法快照 `de72bd2` 通过 **428 项原生测试**，没有失败步骤。同一 CPU 程序通过
下列六条录像。计数沿用各档案的单位，玩家更新次数与原始输入／状态对不能混用。

| CPU recording / CPU 录像 | Matched records / 对齐记录 | Terminal tick / 终止步 | Endpoint / 停点 |
| --- | --- | --- | --- |
| West EM03 recovery / 西街 EM03 恢复 | 4,089 player updates / 玩家更新 | 5,895 | R100 `001C6898` |
| R102 registered drop / R102 登记掉落 | 4,216 raw/state pairs / 输入状态对 | 4,216 | R102 `00306528` |
| R101 Game Over No / R101 死亡菜单 No | 10,801 raw/state pairs / 输入状态对 | 10,801 | R020 `0030B420`, original scene-exit/soft-reset boundary / 原版场景退出与软复位边界 |
| New Game neutral / 中立新游戏 | 2,617 player updates / 玩家更新 | 20,500 | R100, frontier 0 / 边界 0 |
| West nonlethal input / 西街非致命输入 | 2,710 player updates / 玩家更新 | 4,516 | R100 `0020A178` |
| R101 Continue / R101 续关 | 4,793 raw/state pairs / 输入状态对 | 6,500 | R101, frontier 0 / 边界 0 |

The Continue comparison ends at reference tick 4,793; the same run continues at
window cadence to 6,500. Each route matches its own measured sound-exit schedule:
13 polls for the west, R102 and neutral cases, 27 for No, and 34 for Continue.
The No result exposes the unfinished soft-reset operation; it does not prove a
completed return to a usable title or a second New Game.

Continue 的参考比较截至第 4,793 步，同次运行按窗口节拍继续到 6,500。各路线复现
各自实测的音频退场等待：西街、R102 与中立路线为 13 次，No 为 27 次，Continue 为
34 次。No 的结果是显露尚未完成的软复位操作，不能据此宣称已回到可操作标题或开始第二局。

Separate Windows evidence must retain its revision and input. The `4c21dc5`
west device replay presented 5,660 scene frames, matched all 4,005 recorded
player updates with zero tick/scene offset, and stopped at tick 5,811 at
`00234D30`. The terminal counter is 4,006 completed player updates; 4,005 is
the recorded comparison count. Renderer, world, effect and window errors were
zero. This is an older device receipt, not a `de72bd2` device test.

独立窗口证据保留各自的版本与输入。`4c21dc5` 西街设备回放呈现 5,660 个场景帧，
4,005 条已记录玩家更新全部对齐，步数和场景偏移均为零；第 5,811 步停在 `00234D30`。
终态计数器为完成 4,006 次玩家更新，4,005 是实际记录比较数。渲染器、世界、特效与窗口
错误均为零。这是较早版本的设备实测，不能标成 `de72bd2` 的窗口测试。

The separate ordinary R100 keyboard trial reaches tick 2,115, presents 1,947
scene frames and has 78 HP when `002CBF78` rejects a sound request. Its process
returns 4 despite the driver posting a close message. The stop log records a
player sound request 208 and an attached-voice failure on effective program 207;
these are distinct diagnostic fields, not evidence of normal shutdown.

独立普通版 R100 键盘测试推进到第 2,115 步，呈现 1,947 个场景帧，在 78 HP 时被
声音请求边界 `002CBF78` 拦住。尽管驱动发出了关窗消息，进程返回值仍为 4。停点日志
分别记录玩家声音请求 208 和附着声音有效程序 207 的失败；这是不同诊断字段，不能
把它们合并或写成正常退出。

R100 Retry uses another CPU recording: gameplay source `2e637d2` plus `7fdc52f`,
QA tool snapshot `44cb754`. The original menu becomes ready at 4,246; a real
confirm edge changes Continue from 0 to 1 at 4,247, and the first fresh scene
at 4,342 has 100 HP. The 106-sample post-reload suffix accepts movement and two
Square actions, returns to idle at 4,417 and ends at 4,448 with 100 HP and
3.870952 units of observed XZ displacement. It exits 0 with frontier 0. There
is no evidenced hit, retirement, new room or GPU presentation. Retry contributes
13 newly observed sound-exit polls in addition to the original 13; those extra
polls are not relabelled as old measurements. All R100 Retry variants use private absent-card paths.

R100 Retry 来自另一条 CPU 录像：玩法源码为 `2e637d2` 加 `7fdc52f`，QA 工具快照为
`44cb754`。原版菜单在第 4,246 步就绪，真实确认边沿在 4,247 把 Continue 从 0 改为
1，第 4,342 步的新场景为 100 HP。重载后的 106 次输入接受移动和两次方块攻击，
4,417 回到待机，4,448 结束时仍为 100 HP，实测 XZ 位移 3.870952 单位，退出值和
边界均为 0。没有命中、退役、进入新房间或 GPU 呈现的实证。Retry 在原有 13 次等待之外
新增实测 13 次声音退场轮询，新增部分不冒充旧档测量。R100 Retry 的各个变体均使用私有空卡路径。

Evidence: private `game-over-no-and-r102-drop-dec03/replay/results.json` and
`native.json`; `registered-grab-continue-windows-dec03/western-window` and
`ordinary-r100/trial`; `r100-original-death-menu-dec03/HANDOFF.md`.
The older R105 routes below remain historical and use different inputs and
revisions; they do not establish current continuous R100-to-R105 progression.

证据位于上述私有档案。下方较早的 R105 路线保留为历史，使用不同输入与版本，不能
据此认定当前版本已连续完成 R100 到 R105 的推进。

## Earlier west fight and R102 receipts / 较早西街战斗与 R102 档案

Build `5f33ca1` reproduced four controller recordings on one CPU executable.
On the west street it matched 3,823 player updates. Gene's HP dropped to 21
at tick 5016 and to 12 at 5450. The registered EM03 opponent resumed movement
at 5513. The run stopped at a sound request at 5629 with three defeats and
seven enemies alive. The alternate street recording matched 2,710 updates.
R102 matched 3,412 inputs and states and reached the sound request after the
forward evade. R101 matched 4,794 inputs and states on Continue, including
34 measured sound-exit polls. Build `d2e2401` passed 427 native tests.

整合版本 `5f33ca1` 用同一 CPU 程序复现四段手柄录像。西街对齐了 3,823 次玩家更新。
Gene 在第 5016 步受击后剩 21 HP，在第 5450 步剩 12 HP。EM03 敌人在第 5513 步恢复
移动，游戏在第 5629 步的音效请求处停下。此时已击倒 3 名，仍有 7 名敌人存活。
另一条西街路线对齐 2,710 次玩家更新。R102 对齐 3,412 步输入和状态，已走到向前闪避以后的
音效请求。R101 续关对齐 4,794 步，并复现了退场音频的 34 次等待。版本 `d2e2401`
通过 427 项原生测试。

Integration build `55224bf` matched four recordings. In the R100 roulette
fight it reached tick 5016 after 3,210 recorded player updates. Gene had
41 HP when a 60-power contact reached the player's damage handler. The next
HP change is unverified. In R102, the integration CPU run matched every
field of the 3,261 inputs and states from the `78d1aa2` Direct3D recording.
The window presented 2,961 frames. The final scene (serial 3111) was shown
at tick 3260, immediately before the second upward stick movement.

整合版本 `55224bf` 通过了四条回放。西街轮盘战记录了 3,210 次玩家更新，在第 5016 步
进入玩家受击处理。接触威力为 60，此时 Gene 仍有 41 HP，之后的扣血结果待验证。
R102 的整合 CPU 回放与 `78d1aa2` 的真实窗口录像逐字段对齐了全部 3,261 步输入和状态。
窗口呈现 2,961 个场景帧，最后的场景 3111 出现在第 3260 步，随后是第二次向上推杆。

On the recorded New Game roulette route, the west street still counted eight
live enemies at tick 4342. At tick 4361 the room counted seven live enemies and
three defeats. Both gate panels remained closed. CPU and Direct3D agreed on
all 2,750 recorded player updates, including tick and scene numbers and all 13
recorded waits for title audio. The window presented 4,405 scene frames. This
route stopped at tick 4556 during the next opponent's update. The earlier route
to R105 used a different input recording.

在空卡新游戏的轮盘录像中，西街在第 4342 步仍有 8 名敌人存活，第 4361 步记录为
7 名存活、3 名已击倒。两扇西门均保持关闭。CPU 和 Direct3D 在 2,750 次玩家更新中
逐项一致，步数、场景编号和标题音频的 13 次等待也吻合。窗口呈现了 4,405 个场景帧。
这条路线在第 4556 步更新下一名敌人时停下。此前到达 R105 使用的是另一段输入录像。

The same CPU executable passed eight recorded regression cases across R100,
R101 and R102. A separate R102 window run matched 3,219 inputs and presented
2,919 scene frames. The ordinary Windows program accepted keyboard movement
and attacks and exited normally at tick 1867 after presenting 1,699 scene frames.
The native suite passed 425 tests and the Python suite passed 540.

同一个 CPU 可执行文件通过了 R100、R101 和 R102 的八条输入回放。独立的 R102 窗口
回放对齐了 3,219 个输入，呈现 2,919 个场景帧。普通 Windows 程序接受键盘移动和攻击，
呈现 1,699 个场景帧后在第 1867 步正常退出。425 项原生测试与 540 项 Python 测试均通过。

## Windows audio and recorded inputs / Windows 音量与输入回放

The ordinary program built from `4316251` accepted 34 keyboard events, presented
1,699 scene frames and closed normally at tick 1867. Before playback its three
Windows audio paths read back 10% from the game's own mixer session. The run
recorded one XAudio2 check, four music-stream checks and one movie check.

同一普通程序从空卡开局，接受 34 次键盘事件并呈现 1,699 个场景帧，在第 1867 步
正常关窗。播放前，音效、音乐和过场各自从游戏进程的 Windows 音量会话读回 10%。
记录中有一次音效检查、四次音乐流检查和一次过场检查。

Three CPU regressions used the same executable. R100 matched 11,071 player
updates through tick 12877. R101 matched all 4,794 controller and state records
through Continue. R102 matched the first 2,533 records and ran to tick 3013.
In the first R101 attempt the movie ended one poll early and the game-state
change moved from tick 143 to 142. Replaying the 91 movie reads measured in
that same recording reproduced the full input and state history. All 426
native tests and 556 Python tests passed.

三条 CPU 回放共用一个可执行文件。R100 对齐 11,071 次玩家更新，跑到第 12877 步。
R101 包括死亡重试在内的 4,794 步输入和状态全部一致。R102 核对了前 2,533 步，
运行到第 3013 步。首次 R101 回放的片尾提前一次轮询，游戏状态在第 142 步切换；
按同一份录像实测的 91 次读取时机复跑后，切换回到第 143 步，全程输入和状态一致。
426 项原生测试和 556 项 Python 测试全部通过。

This public build carries the platform and verification updates on the
`7aaa469` gameplay baseline. Separate integration builds cover later combat
branches. 本次公开构建在 `7aaa469` 玩法基线上更新了 Windows 平台和验证工具。
更远的战斗分支在独立的本地整合构建中验证。

## Windows keyboard combat and Continue / Windows 键盘战斗与死亡重试

| Route and build / 路线与构建 | Observed endpoint / 实测结果 |
| --- | --- |
| Ordinary keyboard New Game / 普通版空卡键盘开局 · `27bdae4` | The zero-argument program received movement, Triangle and Square, presented 1,699 scene frames, and closed normally at the planned tick 1867 with 100 HP. / 无启动参数，窗口收到移动、三角和方块输入，呈现 1,699 个场景帧后在预定第 1867 步正常退出，Gene 剩 100 HP。 |
| R100 recorded combat / R100 手柄战斗 · `ebaca64` | After the opening pair retired, the next opponent damaged Gene. CPU and Direct3D matched all 2,675 player updates with zero tick or scene offset. Direct3D presented 4,330 scene frames. Gene had 54 HP at tick 4481. A contact frame showed visible ghosting. / 开场两敌退场后，下一名敌人击中 Gene。CPU 与 Direct3D 的 2,675 次玩家更新逐项一致，步数和场景编号偏差均为零。实机呈现 4,330 个场景帧，到第 4481 步 Gene 剩 54 HP。命中当帧有可见重影。 |
| R101 second Continue / R101 第二次死亡重试 · `01ab300` | From a copied zero-keycard save, Gene reached 0 HP at tick 2862. The original pad input confirmed Yes at 4230. Player updates resumed at 4319 with 100 HP. Direct3D presented 4,492 scene frames and matched 4,794 inputs and 4,170 gameplay states with a nine-scene offset. Three save files retained their hashes. A wall obstructed the camera after reload. / 从零卡存档副本出发，第 2862 步生命归零，第 4230 步的手柄输入确认继续，第 4319 步以 100 HP 恢复玩家更新。实机呈现 4,492 个场景帧，4,794 次输入和 4,170 个游戏状态与 CPU 对齐，场景编号相差九帧。三个存档文件哈希相同，重载后门墙遮挡镜头。 |

The recorded empty-card combat routes still leave the west gate closed.
R101 uses a copied save and can be replayed independently.

上述空卡战斗路线的西门仍关闭。R101 使用已有存档副本，两条路线可分别复测。

CPU build `b2fa03a` also matched 11,071 R100 player updates and reached
tick 12877 during a wall contact. R102 reached tick 3013, with all 3,013
inputs and the first 2,533 states checked against the prior route. The native
suite passed all 423 tests with real hardware audio, movie decoding and two
independent ADX references. During one concurrent test run, the R101 reload
changed timing at tick 4265. The same executable completed the full R101 route
twice, including an isolated run.

CPU 整合版 `b2fa03a` 在 R100 对齐了 11,071 次玩家更新，第 12877 步处理敌人撞墙时停止。
R102 到达第 3013 步，3,013 次输入与前 2,533 个状态均已对照。423 项原生测试全部通过，
包含实际硬件音频、过场解码和两份独立的 ADX 音频参考。一次高并发测试中，R101 重载
在第 4265 步出现时序差异。同一程序另外两次成功复现完整路线，其中一次为单独运行。

## Opening pair defeated / 开场两敌退场

On `f5b8d3a`, the recorded New Game input defeated the first opponent at tick
2581 and the second at 2742. The CPU and Direct3D runs matched through all
1,334 player updates. Direct3D presented 2,989 scene frames, including 397
after the pair fell. The camera cut to the pub door, control returned and an
existing enemy approached. Gene had 78 HP. At the last gate sample, eight
enemies were alive and both west gate panels were closed. The run stopped on
that enemy's attack sound at tick 3140.

在 `f5b8d3a` 的相同新游戏输入下，两名敌人分别在第 2581、2742 步登记退场。
CPU 和 Direct3D 的 1,334 次玩家更新全部一致。实机呈现 2,989 个场景帧，其中 397 帧发生在
两敌退场之后。原镜头转向酒馆门口，剧情交还控制后，下一名敌人走近。Gene 剩 78 HP。
最后一次西门检查仍有八名敌人存活，两扇门都关着。第 3140 步停止在该敌人的攻击音效。

The integrated `c7dcec0` CPU build reproduced the same opening fight. In R101
the keycard carrier's local sample reached XAudio2, then another attack sound
stopped the run at tick 2214 with zero keycards. In R102 the queued effects
completed and the charge reached a breakable object at tick 2316. This build
passed 417 native checks with hardware audio and media enabled, and 476 Python
tests. Its ordinary Windows executable also reached R100 from a fresh empty
card. On a separate keyboard route, Gene moved for 26 updates; after a later
Square input, the run stopped at tick 1855 in hit handling.

整合构建 `c7dcec0` 在 CPU 上复现了同一场开场战斗。R101 携卡敌人的本地声音样本
已送入 XAudio2，另一段攻击音效在第 2214 步停止，仍为零卡。R102 冲锋时的特效已执行，
第 2316 步接触到可破坏物体。该版通过含硬件音频、媒体解码在内的 417 项原生检查，
以及 476 项 Python 测试。该版普通 Windows 主程序已从空卡进入 R100；单独的键盘路线中，
Gene 连续移动了 26 次更新，随后按下方块键，在第 1855 步停在命中处理。

## Three-room integration / 三房间整合实测

On CPU build `b30cd58`, the opening R100 opponent entered its counter motion.
Seventeen further player updates completed before combat reached an unfinished
hit response at tick 2353. The latest Direct3D run used `945703c` and matched
that build's 589 CPU player updates through the start of the counter. It
presented 2,195 scene frames and kept the west gate closed. In R101, the
carrier completed its turn and voice request and selected its next action
before stopping at tick 2196 with zero keycards. The R102 charge advanced from
tick 2281 to a pair of queued effects at 2315. All 2,315 inputs and states
matched the independent fixed-movie-poll recording. The integrated source passed
417 native checks (including hardware audio, movies and ADX comparisons) and
473 Python tests. The campaign remains incomplete.

CPU 构建 `b30cd58` 中，R100 敌人进入反击动作，随后又完成了 17 次玩家更新，
第 2,353 步到达尚待接通的受击反应。最近一次 Direct3D 实测使用 `945703c`，
与该版本 CPU 的 589 次更新逐项一致，实际呈现 2,195 个场景帧，西门仍关闭。
R101 携卡敌人已完成转身、启动语音并选出下一动作，第 2,196 步停止，仍为零卡。
R102 敌人的冲撞从第 2,281 步推进到第 2,315 步的两条待处理效果。固定片头
轮询后，全部 2,315 条输入与状态均和独立录制一致。整合源码通过 417 项原生
检查（含设备音频、影片和 ADX 对照）及 473 项 Python 测试。连续通关仍待验证。

## R100 combat on CPU and Direct3D / R100 开场战斗实测

On `bfedbaf`, both builds entered R100 at tick 475. All 552 sampled player updates
matched on inputs, position, yaw, HP and actor states. At tick 2251 the previous
blocker cleared and the first opponent went from 41 to 38 HP. The next opponent
reached 40 HP during tick 2299, where both builds stopped in the same counter
handler (`0020D2A0`). Gene had 78 HP and the west gate was closed. The device
presented 2,158 scene frames. Its movie timing differed during boot. A QA-only
audio setting exposed actual device readiness at tick 471 after it first signalled
at 459. The ordinary executable uses the device clock.

`bfedbaf` 的 CPU 和 Direct3D 构建均在第 475 步进入 R100。552 次玩家更新的
输入、位置、朝向、血量和角色状态逐条一致。第 2,251 步第一名敌人从 41 HP 降到
38 HP，越过旧阻塞。第 2,299 步另一名敌人降到 40 HP 时，两端停在同一反击处理
`0020D2A0`。Gene 剩 78 HP，西门仍关闭。设备实际呈现 2,158 个场景帧。启动时
两端的电影解码节奏有差异。设备在第 459 步报告音频就绪，验证程序在第 471 步将
就绪状态交给游戏，普通程序使用设备自身的时序。

On the same CPU build the R101 carrier completed its turn and reached voice
playback at tick 2178. Gene had 100 HP and zero cards. A separate zero-card
Retry matched all 1,943 controller samples and 1,319 gameplay states. In R102
this build and `82007c3` produced identical state through tick 2281, where both
stopped in the enemy update. The R103 transition recorded on an earlier build
has yet to be reproduced after the collision corrections. R200 reproduced
1,979 controller samples to its earlier enemy-hit boundary. These save-based
replays preserved all three files in each copied save.

同一 CPU 版本中，R101 携卡敌人完成转身，第 2,178 步停在播放语音的调用，Gene
有 100 HP、零张卡。独立的零卡死亡重试回放匹配全部 1,943 次输入和 1,319 条
玩法状态。R102 与上版 `82007c3` 的记录一致到第 2,281 步，两版均停在敌人更新。
较早版本曾走到 R103，碰撞修正后尚待重现。R200 按原输入跑到第 1,979 步的敌人
受击处理。每份参与验证的存档副本均保持原有三个文件的哈希。

## Earlier integrated combat routes / 较早版本的战斗路线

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

## R100 opening battle and R101 Retry on one build / 同一构建的 R100 开场战斗与 R101 重试

One build now includes the R100 opening battle and the R101 item restoration.
On the CPU run, the second R100 defeat counted at update 2,614 with 85 HP.
A Direct3D run of the same controller route selected a different enemy action
and reached `0023D7D0` before the second defeat. The gate is still closed on
both recordings. On this build the ordinary Windows R101 keyboard run again
restored 100 HP and moved Gene 4.00 units after Retry.

同一版本已合入 R100 开场战斗和 R101 物品恢复。CPU 回放中，门禁在第 2,614
步记下第二次击倒，此时 Gene 有 85 HP。同一份输入在 Direct3D 实机上引出了
另一种敌人动作，在第二次击倒前到达 `0023D7D0`。两次验证的门均仍关闭。
该版普通 Windows 主程序也复现了 R101 重试后恢复 100 HP 并移动 4.00 个单位。

## R101 Retry with the ordinary Windows executable / 普通 Windows 主程序的 R101 重试

The ordinary executable at `bf46a11` started without arguments and loaded a
copied zero-keycard save. With keyboard messages sent to the game window,
Gene reached 0 HP at tick 1,682. The game consumed Z at 1,923, restored
100 HP at 2,011 and accepted 26 W-key updates. Gene moved 4.00 units.
The game presented 1,740 scene frames and exited normally with all three
save-file hashes unchanged.

构建 `bf46a11` 的普通主程序无参数启动，读取了零卡存档副本。测试向游戏窗口
发送键盘消息，Gene 在第 1,682 步自然死亡，第 1,923 步接受 Z 键确认，第 2,011 步
恢复 100 HP。随后连续 26 步的 W 键输入让 Gene 移动 4.00 个单位。Windows 实际
呈现 1,740 个场景帧，正常退出后，三个存档文件的哈希均与开局时一致。

## R101 item restoration on Retry / R101 重试后的房间物品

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

## Earlier first-keycard build / 旧版首卡记录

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

## First keycard at 2c3eea0 / 构建 2c3eea0 的首卡记录

At commit `2c3eea0`, a different controller route cleared the R101
fight and collected the first keycard. Gene turned toward the dropped key
and walked over it. Inventory changed from 0 to 1 at tick 13,264 and held
through tick 13,299 with 4 HP. The CPU replay began from a zero-card save
copy and preserved all three save files.

构建 `2c3eea0` 在另一条手柄路线上打完了这场战斗。Gene 转身走向敌人掉落的钥匙，
在第 13,264 步取得首张卡，到第 13,299 步仍有 4 HP、1 张卡。此次 CPU 回放
从零卡存档副本开始，三个存档文件的哈希与开局一致。

When the room registry reported no ready enemies, the drop was still present
6.3 units from the player. Calibrating the analog turn and forward movement
against observed positions let the player reach it with controller input.
The three placed items use the same interaction prompt; their base gold
values are 200, 200 and 1,000. Those items are separate from the dropped key.

只读查询已找不到活动敌人时，钥匙仍在场上，距 Gene 约 6.3 个单位。用实测位置校准摇杆的
转向和前进后，玩家能走到落点。房内另有三个预放物件，共用交互提示，基础
金币数依次为 200、200 和 1,000。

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

The side-door route triggered the authored transfer to point 2 on tick
13,305 and reached the other side by tick 13,588. On the currency route,
the interaction credited placed object 03D5 on tick 13,382. Holding neutral
then reached its unfinished removal at tick 13,427 with the same balance.

侧门路线于第 13,305 步触发原版转场点 2，到第 13,588 步已在门的另一侧。金币
路线于第 13,382 步领取场景物件 03D5，接着保持中立输入，在第 13,427 步遇到
尚待接入的物件退场处理，此时钱包仍为 2,200。

## First R101 keycard on Direct3D / R101 首张钥匙卡的实机呈现 · 2026-12-02

An earlier R101 combat build and its matching native CPU reference consumed
all 12,700 original controller samples. The 12,076 gameplay states from
room control to the end matched with a constant scene-serial offset of 11.
Inventory changed from zero at tick 12,604 to one at 12,605 and held through
the end. The composed frame at scene 12,460 (tick 12,609) showed the door
prompt and keycard ×1. Direct3D presented 12,400 scene frames; the player
had 3 HP. The device signalled title audio completion at the recorded tick.

The renderer previously stopped at tick 6,744 on a flat-shaded effect.
A one-frame hardware test compared 15 captured quads against pairs of
uniformly shaded reference triangles. Both strip windings, reflection and
both texture filters produced matching color and depth. Each triangle uses the
color of its last submitted vertex, captured before winding normalization.
[Independent GS implementation reference](https://github.com/PCSX2/pcsx2/blob/3428caf4004baaba2563d28d4e48b17d87877d3a/pcsx2/GS/Renderers/HW/GSRendererHW.cpp#L5098-L5145)

较早的 R101 战斗构建和配套 CPU 基准都消费了同一份录带中的 12,700 次手柄输入。
从可以操作到结束，12,076 条玩法状态逐条吻合，场景序号始终相差 11。第 12,604 步
库存为零，下一步变为一张并保持到结束。第 12,609 步实际呈现的画面能看到门前提示和
钥匙卡 ×1。Direct3D 共呈现 12,400 个场景帧，玩家剩 3 HP。标题音频完成通知按录带
的节拍交付。图形故障原先发生在第 6,744 步；逐帧取出该帧的 15 个四边形，比对颜色
和深度，验证了每个三角形的平面着色取值，以及绕序、镜像、纹理过滤的处理。

## R101 healing and R200 combat / R101 回复道具与 R200 战斗 · 2026-12-02

The updated native CPU build replayed seven recorded controller routes from
copies of their original saves. In R101 an enemy dropped a healing item;
Gene collected it at tick 11,858 and his HP rose from 3 to 23. The inventory
observer read zero keycards on all 11,701 consecutive ticks from 572 to
12,272. The fight stopped at an enemy’s hit handler with 4 player HP and
19 enemy HP. An older CPU build picked up a keycard at tick 12,605 on the
same inputs. Restoring a random draw changes the fight from tick 11,778.

Integrated Windows Direct3D build `85f6a8e7…` repeated this corrected-RNG R101
route from the unchanged zero-card save copy. HP rose from 3 to 23 at tick
11,858; at 12,272 it reached the same `0020A7E0` frontier with 4 HP and zero
keycards. All 12,272 consumed raw controller samples matched the original tape,
and all 11,648 gameplay states from tick 625 matched the current CPU reference
except for a constant scene-serial offset of 5. Direct3D presented 11,972 scene
frames with zero renderer, world-GPU, effect-post and window errors; the three
save files were unchanged. Frames 11,708 (tick 11,857, 3 HP) and 11,712 (tick
11,861, 23 HP) have actual presentation markers and losslessly encoded captures.
The hidden, muted device-QA replay held only genuinely completed title audio
ready until tick 568 for R101. It ended at the existing frontier, leaving 428
tape samples unconsumed. Evidence: `.work/verification/r101-current-rng-d3d-20261202`
(verification SHA-256 `97a1775db039589a6c752c526a377e11a9ca8a8575f527958a28bd68325df62e`).

In R200 two hits took Gene from 65 HP to 54 and then 43. A separate Start
input opened the pause manager, which stopped before drawing the menu. In
R102 the ordinary Windows build presented 2,190 scene frames and reproduced
1,904 consecutive keyboard and gameplay records through an enemy attack at
tick 2,489. The recorded controller route from R102 to R103 also passed,
entering R103 with 9 HP.

原生 CPU 构建从各自的存档副本回放了七条手柄路线。R101 的敌人掉落回复道具，Gene
在第 11,858 步拾取，生命从 3 回到 23。第 572 至 12,272 步共有 11,701 次连续库存
观测，钥匙卡始终为零。中断时 Gene 剩 4 HP，受击的敌人剩 19 HP。旧 CPU 构建用
同一份输入在第 12,605 步取得过一张卡；恢复原版一次随机取值后，两场战斗从第
11,778 步开始出现差异。

整合后的 Windows Direct3D 构建 `85f6a8e7…` 从未修改的零卡存档副本复现了这条修正
RNG 后的 R101 路线。第 11,858 步生命从 3 回到 23；第 12,272 步以 4 HP、0 张卡
到达同一个 `0020A7E0` 前沿。实际消费的 12,272 条原始手柄样本逐条符合原录带，从
第 625 步起的 11,648 条玩法状态与当前 CPU 基准吻合，仅场景序号固定相差 5。
Direct3D 呈现 11,972 个场景帧，renderer、world-GPU、effect-post 和 window 四类
错误均为零，三份存档文件未变。场景 11,708（第 11,857 步、3 HP）和 11,712
（第 11,861 步、23 HP）均有实际呈现标记及无损编码截图。这是隐藏、静音的设备
QA 回放，仅将已经真正完成的标题音频通知延后至 R101 的第 568 步；在既有前沿
结束，余下 428 条录带样本未消费。回执位于上述独立目录，与历史拿卡结果分开记录。

R200 的两次攻击把 Gene 的生命从 65 先后打到 54 和 43。另一条路线按 Start 打开了
暂停菜单管理器，流程在绘制菜单前中断。R102 的普通 Windows 主程序呈现了 2,190 个
场景帧，并连续复现了 1,904 条键盘输入和玩法记录，直到第 2,489 步的敌人攻击。
单独的 R102 至 R103 手柄回放也通过，到达 R103 时生命为 9。

## R104 boss contact and device audio / R104 首领受击与设备音频 — 2026-12-02

| Windows run / Windows 实测 | Observed result / 结果 |
| --- | --- |
| Normal launch and a matching read-only observer / 普通启动及对应只读观测 | All 2,102 input and gameplay records matched from ticks 555–2656. At tick 2616, the boss took 3 damage and XAudio2 started sample 31 (16 kHz, 125,221 submitted frames). The second contact stopped at `0020A178`. / 第 555–2656 步逐条一致。第 2616 步首领损失 3 HP，XAudio2 启动了采样 31。第二次接触停于 `0020A178`。 |
| Integrated executable, normal launch / 整合版普通启动 | With the same six save files, control returned at tick 2569. Two C keydowns reached `0020D2A0` at tick 2657, after 2,333 scene presentations. Gene retained 100 HP. / 同一组六个存档文件，控制权在第 2569 步返回。两次按 C 后，第 2657 步进入 `0020D2A0`，已呈现 2,333 个场景帧，Gene 保持 100 HP。 |

The device trace identified the voice and its start. The playback cursor at
close was unavailable. Both ordinary runs closed through their own windows
and preserved every save file. The integrated build passed 410 native checks
across 384 modules, 319 Python tests and ten Windows build targets.

设备记录确认了音源和启动事件，关窗时该音源的播放游标未记录。两个普通程序均通过
自己的窗口关闭，所有存档文件校验一致。整合构建通过了 384 个模块的 410 项原生检查、
319 项 Python 测试及十个 Windows 构建目标。

## R102 recorded route into R103 / R102 手柄回放进入 R103 — 2026-12-02

The CPU replay loaded a copy of the R102 record written by the original save
menu on the controlled R105 exit route. It applied all 11,786 recorded pad
samples, crossed into R103 at tick 10,824 and kept 9 HP. After the intro,
16 updates of stick input moved the player 0.505 units sideways and 0.042
units along the other horizontal axis. All three card files retained their
hashes. The replay stopped at its tick limit with no unfinished game call.

The regression came from one extra random draw at close range. With the same
input and card, it first changed the random index at tick 7,881, the player
position at 8,001, and stopped R102 at 8,656. The distance branch at
`0021AC98` in the supplied ELF skips the extra draw at and below 4.0. The
native test checks the threshold and its immediate floating-point neighbors.

The first full-time Direct3D attempt used the same first 10,866 scheduled
inputs with ordinary device timing. The load menu agreed from tick 347 through 554,
then R102 became ready at 619, twelve updates earlier than in the CPU replay.
The 2,160 applied inputs matched the tape before a different enemy reached
`0023B968` in R102. Direct3D presented 1,859 scene frames on this run.

A second Direct3D run waited for the real title audio to finish and exposed
its completion at the observed CPU timing. All 10,866 pad samples matched.
From tick 631 to 10,866 every gameplay field matched the CPU, with a constant
difference of 11 in the scene serial. R103 reached state 4 at tick 10,854.
Its presentation counter rose from 10,554 to 10,565, with 9 HP and zero host,
renderer, GPU, effect or window errors at the limit. The saved composite at
tick 10,856 shows the loading logo over black during the transition.

The longer run used the integrated Direct3D QA executable. It waited for the
real audio device, reported completion to the title at tick 568, then used all
11,786 input samples. All recorded gameplay fields matched the CPU for 11,156
consecutive updates starting at tick 631. The scene serial was consistently
9 higher on this run. From R103 ready to the tick limit, its presentation
counter rose from 10,554 to 11,485. Event 26 finished and 16 stick updates
moved the player 0.506478 world units with 9 HP. The three card files kept
their hashes. The milestone build passed 409 native checks across 384 modules
and 303 Python tests. All ten Windows targets built.

At tick 11,768 the presented composite shows the player in the arena, with
spectators, the radar and the 800 G counter visible. Event 26 had ended and
the screen fade was off. The last 16 stick updates started three ticks later.

To reproduce the earlier Windows stop on the CPU, the probe waited for the
seven real finite title-audio queues at tick 553. The gameplay fields then
agreed from R102 entry through tick 2,160 in 11–13.3 seconds, compared with
190 seconds on Direct3D. The unarmed enemy at that stop uses the original
default recovery animation. The native path now releases its previous
sequence, binds the new motion, and lets the existing follow-up selector
run. On that timing the CPU reaches a player-damage check at `0012C0F8`
at tick 2,264 with 100 HP.

CPU 验证从 R105 出口受控流程经原存档菜单写出的 R102 存档副本开始。11,786 次手柄
输入逐条吻合，第 10,824 个节拍进入 R103，玩家剩余 9 HP。过场后，16 次摇杆输入
使角色沿两个水平轴分别移动 0.505 和 0.042 单位。三份存档文件的哈希都保持一致。

修复前，近距离攻击选择会多取一次随机数。第 7,881 个节拍的随机数索引先出现差异，
第 8,001 个节拍玩家位置开始偏离，到 8,656 停在 R102。用户镜像中的分支
`0021AC98` 表明，距离小于或等于 4.0 时会跳过这次抽取。

全程 Direct3D 首轮采用普通设备时序。读档菜单从第 347 到 554 个节拍状态一致，R102 准备
完成却比 CPU 早 12 个节拍。程序实际使用的 2,160 次输入均吻合，随后另一名敌人
在 R102 的 `0023B968` 中断。这一轮共呈现 1,859 个场景帧。

第二次 Direct3D 验证在标题音频实际结束后，按 CPU 记录的节拍让游戏继续。10,866 次
手柄输入均吻合。从第 631 到 10,866 步，所有玩法字段逐条一致，累计场景序号恒差 11。
第 10,854 步 R103 就绪，随后实际呈现计数从 10,554 增至 10,565，玩家剩余 9 HP，
各项渲染及平台错误为零。第 10,856 步的最终合成画面仍处在黑底标志的转场阶段。

集成后的 Direct3D 验证程序等到音频设备实际播完，在第 568 步通知标题流程，然后跑完
11,786 次输入。从第 631 步起，连续 11,156 次更新的玩法字段全部与 CPU 一致。这一轮
的场景序号始终比 CPU 高 9。R103 就绪后，呈现计数从 10,554 增至 11,485。演出 26
结束后，玩家剩余 9 HP，16 次摇杆输入实际移动了 0.506478 个世界单位。三份存档文件
哈希未变。本次构建通过 384 个模块的 409 项原生检查和 303 项 Python 测试，全部
10 个 Windows 目标构建成功。

第 11,768 步的最终合成帧可以看到场内的玩家、看台、雷达和 800 G 计数。此时演出已
结束，转场遮罩已消失。上述 16 次摇杆输入从三步之后开始。

为复现普通设备时序下的中断，CPU 工具在第 553 步等待七个真实的标题音频队列播完。
11 至 13.3 秒即可复现 Direct3D 用 190 秒走过的路线。从 R102 就绪至第 2,160 步，
所有玩法字段均吻合。修复后，这名徒手敌人能释放旧动作序列、开始新的收招动作并进入
后续选择。在这一时序下，CPU 现已推进至第 2,264 步的玩家受伤处理 `0012C0F8`，
当时玩家仍有 100 HP。

## Ordinary R104 defeat, Retry and close / 普通 R104 受击、死亡、重试与退出 — 2026-12-02

These no-argument Windows runs used fresh copies of slot 1 actually written
through the ordinary save menu. That record originated from the prepared
three-keycard R101 gate save; collecting those cards during ordinary play was
not part of this test. All six card files and their source copies retained
their hashes. Ordinary key messages targeted only each run's own window on
an inactive private desktop, without elevation or gameplay state injection.

| Ordinary action | Observed result |
| --- | --- |
| Load slot 1 and remain neutral after EV05 | EV05 ended; HP fell naturally through 100, 86, 72, 58, 44, 30, 25, 11 and 1 to 0 at tick 2984. No movement or attack was sent before death. |
| Confirm the original Retry menu | Z at tick 3224 was consumed; Main state 5 followed at 3256. R104 regained 100 HP at 3279. Twenty-six W-key ticks then moved Gene 3.071719 units. |
| Close build `7e0a86f5…` after the retry movement | At tick 3305, Direct3D had presented 2,980 scene frames. WM_CLOSE was followed by natural exit 0 after 0.203 seconds, without forced cleanup. Host, renderer, world GPU and effect errors were zero. |
| First ordinary Square attack on `65544f6f…` | After EV05 and forward movement, C/Square was consumed and execution stopped at `0020A178`, tick 2616. Gene still had 100 HP. Game Over and Retry were not reached on this separate attack route. |

The earlier neutral `65544f6f…` run also proved death, Retry and movement, but
did not exit within the driver's 20-second close deadline. Its own process
was then terminated, leaving no terminal stdout report. The newer candidate
reproduced every shared R104 ready-state sample and the same route milestones;
four earlier startup samples differed only in input. Its natural exit occurred
before the first planned five-second wait-chain capture. A pre-close wait-chain
sample was retained, but no blocked close phase was observed. This does not
identify or prove a fix for the old timeout.

本轮普通 Windows 无参程序使用全新的槽 1 副本；该槽由普通存档菜单真实写入，
其起点仍是预置三张钥匙卡的 R101 门前档。本轮没有验证正常游玩集齐这三张卡。
六个存档文件及其来源副本的哈希均保持一致。按键仅发送给各轮私有非活动桌面上
的自有窗口，没有提权，也没有注入游戏状态。

| 普通操作 | 实测结果 |
| --- | --- |
| 读取槽 1，EV05 后保持中立 | 演出自然结束；HP 从 100 依次降至 86、72、58、44、30、25、11、1，并在第 2984 个节拍降至 0。死亡前没有移动或攻击输入。 |
| 原版 Retry 菜单确认 | 第 3224 个节拍发送 Z，实际输入被消费；第 3256 个节拍进入 Main 状态 5，第 3279 个节拍在 R104 恢复 100 HP。随后连续 26 次 W 输入移动了 3.071719 单位。 |
| Retry 后关闭 `7e0a86f5…` | 第 3305 个节拍时已呈现 2,980 个 Direct3D 场景帧；发送 WM_CLOSE 后 0.203 秒自然退出 0，没有强制清理，host、renderer、world GPU 和 effect 错误均为零。 |
| `65544f6f…` 首次普通方块攻击 | EV05 后移动，再发送 C／方块；输入实际被消费，但在第 2616 个节拍停于 `0020A178`，玩家仍为 100 HP。该独立攻击路线未到达 Game Over 或 Retry。 |

较早的 `65544f6f…` 中立路线也完成了死亡、Retry 与移动，但关窗后未在驱动的
20 秒期限内退出，随后仅清理了其自有进程，未留下终态 stdout。新候选与其共享的
R104 可观测状态逐条一致，路线里程碑相同；此前四条启动记录仅输入不同。新候选
在计划的首次五秒等待链采样之前就已退出。关闭前等待链已保留，但本轮没有观察到
阻塞中的关闭阶段，不能据此确定旧超时原因或宣称已修复它。

An instrumented run matched all 2,062 ordinary input and state records from
R104 entry through the first Square stop (ticks 555–2616). The player contact
reached the standard enemy receiver with effect 7 and boss HP 1,000. The
phase-zero validation in `gh_enemy202_hit_0020a178` stopped it. The earlier
R200 shockwave reached a different function at the same reported address.
A second run recorded the individual checks. The attack's power was 3 and
the receiver flags were `0x10`. The host found no supported reaction for
that combination. The health and cooldown checks passed.

诊断版逐条匹配了进入 R104 至首次方块攻击中断的全部 2,062 条输入与状态记录。
玩家攻击已抵达标准敌人受击处理，效果编号为 7，首领当时为 1,000 HP。
中断发生在 `gh_enemy202_hit_0020a178` 的初始阶段检查。此前 R200 冲击波虽然
报告同一地址，实际停在另一个函数。
第二次回放记录了各项检查。攻击威力为 3，首领的标志位为 `0x10`。
目前的移植代码没有覆盖这个受击组合，血量及冷却检查均已通过。

Private evidence receipts / 私有证据回执 SHA-256:

- First Square boundary / 首次方块边界: `a29b4589e52de1a7f1b715354c11ab5e40ee52f988e00be576fd193cb99ae92f`
- Earlier neutral Retry and close timeout / 旧中立重试与关闭超时: `8d7813f9dc214bc12297729765f7471a3bd70e074baf9fa8766dbd2568801f17`
- Candidate close and old/new comparison / 新候选关闭与新旧对照: `1400eaa6f7cef1bc1ef727c5956b59103fcb6e547ec4dc6f40f90f430fa84ee1`

## Minimize and resume on Windows / Windows 窗口最小化与恢复 — 2026-12-02

Build `b21d3df9…` also pauses the opening movie's Windows audio device
and playback clock. The ordinary run minimized at tick 48 for 2.5 seconds.
After restore, playback continued for 2.5 seconds before Windows reported
the buffer complete at tick 123. The movie presented 90 frames and the title
accepted Z. Closing during a separate paused movie exited normally.
A device-level test measured the same PCM cursor before and after a
2.7-second pause. In-game BGM and effects use separate devices.

构建 `b21d3df9…` 在最小化时暂停片头的 Windows 音频设备与播放时钟。
普通主程序在第 48 个节拍最小化 2.5 秒，恢复后又播放 2.5 秒，
Windows 在第 123 个节拍确认音频完成。片头共呈现 90 帧，标题响应 Z 键。
另一次运行在片头暂停期间关窗，程序正常退出。设备级测试另行验证了
播放游标在 2.7 秒暂停前后一致。游戏背景音乐和音效各自使用独立设备。

The ordinary executable previously exited with code 1 when Windows minimized
the title window. Build `7e0a86f5…` waited through a two-second minimize at
the title and in R102. The game tick, scene presentations and R102 player
position stayed constant. After restoring R102, 24 W-key samples moved the
player 2.828 units at 100 HP. Closing directly from the minimized title also
exited normally. The test card retained its contents throughout.

旧版在标题画面最小化时会以退出码 1 关闭。构建 `7e0a86f5…` 分别在标题画面和
R102 中最小化两秒，期间游戏节拍、场景呈现数和 R102 玩家位置保持稳定。恢复 R102
以后，24 次 W 键输入让角色移动了 2.828 个单位，生命值为 100。在最小化的标题画面
直接关窗也能正常退出。整个测试中存档内容保持一致。

During the opening movie, minimizing for 2.5 seconds also held the game tick.
After restore, the movie completed all 90 frames and the title accepted input.
Windows reported audio completion at the first poll after restore. This run
did not establish synchronized audio and video through the pause.

片头播放时最小化 2.5 秒，游戏节拍也保持不变。恢复后片头共呈现 90 帧，标题菜单
响应按键。恢复后的第一次轮询就收到了音频完成通知，音画能否同步暂停仍待验证。

## Ordinary Windows no-argument launch / 普通 Windows 无参启动 — 2026-12-02

The ordinary executable (`23a32884…`) now uses the free-space result from
the card scan. Previously, a writable volume with hundreds of gigabytes free
could show the original insufficient-space prompt. Both tests reached the title
without that prompt.

| Ordinary startup | Observed result |
| --- | --- |
| Project layout, empty card | Created `saves/slot0` and reached R100 through New Game. After the opening event, 26 movement ticks moved the player 3.069 units. The next key entered action 0010D3A8. Direct3D presented 1,603 scene frames. |
| Portable folder, existing card | The original Load menu opened R102. Direct3D presented 340 scene frames. The player moved 2.829 units over 24 input ticks. Both the source card and its test copy retained their original bytes. |

Each launch used ordinary key messages addressed to the program's own window on
an inactive Windows desktop. Both exited normally when the window closed.
The presentation counts come from Direct3D. The same executable passed an
explicit-argument R102 run with 551 scene frames in 850 ticks. All 407 native
checks, 244 tool tests and nine Windows build targets passed.

普通主程序（`23a32884…`）现在会使用记忆卡扫描取得的可用容量。此前磁盘还有数百 GB
空间也可能提示容量不足。修正后，两条路线均直接到达标题菜单。

| 普通启动方式 | 实测结果 |
| --- | --- |
| 项目目录、空卡 | 自动创建 `saves/slot0`，从新游戏进入 R100。开场剧情结束后，连续 26 次输入移动了 3.069 单位，下一次按键进入动作 0010D3A8。显卡呈现 1,603 个场景帧。 |
| 便携目录、已有存档 | 经原版读档菜单进入 R102。显卡呈现 340 个场景帧，连续 24 次输入移动了 2.829 单位。原卡和测试副本内容均保持一致。 |

按键仅发送给非活动 Windows 桌面上的游戏窗口，两轮关窗后均正常退出。显式指定镜像
和存档的同一主程序也通过了 R102 路线，在 850 个节拍内呈现 551 个场景帧。
407 项原生检查、244 项工具测试和九个 Windows 构建目标全部通过。

## Ordinary R101 save and R104 cold load / 在 R101 存档，重启读入 R104 — 2026-12-02

All runs used ordinary keyboard input and a copy of a three-keycard save at the
R101 gate. The keys were present when each test began. Each reload started a new
Windows process from the title menu.

| Build and action | Observed result |
| --- | --- |
| `23a32884…`, wait before entering the save map | Overwrote the occupied slot. The record checksum passed, the two icon files stayed unchanged and a new process loaded R104. Immediate entry on this build stopped at `002CE588` while a player sound was still queued. |
| `d95ca16b…`, enter immediately | Confirmed the overwrite at tick 929 and returned to the map at 1055. R101 trace rows 580–820 matched the earlier run. The audio update completed at tick 821 during the menu fade. A new process loaded R104 at tick 538. |
| `d95ca16b…`, resume from the new record | EV05 finished at tick 2536. The next 26 forward samples in the movement check moved Gene 3.074 world units at 100 HP. The run presented 2,276 Direct3D scene frames, closed normally and kept the card unchanged. |
| `d95ca16b…`, create a save in an empty slot | Wrote a new 46,080-byte record for slot 1. The source was R101 and the destination was R104. All three existing slot 0 files retained their hashes. A new process selected slot 1 and entered R104 at tick 555. |
| `65544f6f…`, release build | Repeated the empty-slot test from a fresh copy of the original R101 record. A second process selected the new slot and reached R104 at tick 556. All six files were unchanged after loading. |

On this release build, a separate R104 load completed EV05 and recorded 22
forward samples with 2.580 units of movement. The test driver's timer closed
the window before key release. The full 26-sample run above used `d95ca16b…`.
All 408 native checks, 260 Python tool tests and nine Windows build targets passed.

测试使用普通键盘和 R101 门前的三卡存档副本。开始时三张钥匙卡已经在档内。每次读回均先关窗，再启动新进程，从标题菜单选档。

| 版本与操作 | 实测结果 |
| --- | --- |
| `23a32884…`，进门前稍等 | 成功覆盖旧槽，记录校验和正确，两份图标保持原样，重启后读入 R104。若立即进门，该版本会在玩家声音尚未播完时停于 `002CE588`。 |
| `d95ca16b…`，立即进门 | 第 929 个节拍确认覆盖成功，第 1055 个节拍返回地图。第 580–820 个节拍的 R101 记录与旧版一致，第 821 个节拍顺利进入菜单淡出。新进程在第 538 个节拍读入 R104。 |
| `d95ca16b…`，读档后继续操作 | 第 2536 个节拍播完 EV05。随后测得连续 26 次向前输入让 Gene 移动 3.074 个单位，生命值为 100。共呈现 2,276 个 Direct3D 场景帧，关窗后正常退出，存档内容保持一致。 |
| `d95ca16b…`，选择空槽新建存档 | 槽 1 新写入 46,080 字节记录，来源为 R101，目标为 R104。槽 0 原有三个文件的哈希均未改变。重新启动后选中槽 1，在第 555 个节拍进入 R104。 |
| `65544f6f…`，最终构建 | 另取原 R101 存档副本，重复在空槽保存。第二个进程选中新槽，在第 556 个节拍进入 R104。读取前后六个文件的哈希一致。 |

最终构建另一次冷读 R104 播完了 EV05，记录到连续 22 次向前输入、移动 2.580 个单位。
测试驱动到达时间上限，在松键前关闭了窗口。上表完整的 26 次输入来自 `d95ca16b…`。
408 项原生检查、260 项 Python 工具测试和九个 Windows 构建目标全部通过。

## R200 zero-key replay / R200 零钥匙回放 — 2026-12-02

Both current validation builds read the same direct-R200 diagnostic save and
1,420-sample input tape. Both stopped at the Roulette command entry 00125F38
at tick 1017 with 100 HP. Every consumed sample matched, the card stayed
byte-identical, and the Direct3D build presented 717 scene frames. The first
key on this route remains unverified on the current implementation.

| Observed tick | CPU | Direct3D | Earlier Windows first-key run |
| --- | ---: | ---: | ---: |
| Title exit begins | 554 | 554 | 554 |
| R200 setup begins | 572 | 560 | 560 |
| R200 gameplay begins | 611 | 599 | 599 |
| RNG index at entry | 606 | 582 | 582 |

The earlier Windows build still picks up the key at tick 1221. The current
Direct3D run reproduced its room-entry timing and RNG index, then took a
different path. At the first player update (tick 600), its RNG index was 44
and the historical value was 43. The first player position difference came
at tick 824. This card starts in R200 at a fixed location and bypasses EV08.
A full route from the preceding room remains open.

On the current CPU build, waiting for title audio at tick 553 reproduces the
recorded Direct3D gameplay fields from R200 entry at 599 through 1017. Tracing the
generator on tick 600 located the first historical difference. The earlier
Windows build made 85 draws and the current build made 86. The 49th current
draw selects loot for an enemy with an exchanged resource. The supplied ELF
dispatches runtime dependencies 0x227–0x229 to this draw at `00207D90`.
The older tape's first-key timing therefore belongs to the older build.

当前 CPU 构建在第 553 步等候标题音频后，可以复现普通 Direct3D 从 R200 就绪（第
599 步）到第 1017 步记录的玩法字段（画面序号单独核对）。第 600 步的调用记录显示，旧构建取了 85 个随机数，
当前构建取了 86 个。其中第 49 次用于决定资源替换后敌人的掉落物。用户镜像里
0x227 至 0x229 三种运行时资源都在 `00207D90` 调用这次抽取。旧回放捡到第一把
钥匙的时间仅适用于旧构建。

CPU 和 Direct3D 两个验证程序使用同一零钥匙直达档和 1,420 条输入。两者都在第 1017 步
停于轮盘命令入口 00125F38，玩家 HP 为 100。实际使用的每条输入都能对上，存档字节未变，
显卡呈现了 717 个场景帧。表中可见，12 步差异出现在标题退出与房间初始化之间。
当前显卡版与旧版进入 R200 的时间和随机数索引相同，后续仍然走上不同路线。第一次玩家更新时（第 600 步），随机数索引已变为 44 和 43，
玩家位置直到第 824 步才出现差异。旧版能在
第 1221 步取得第一把钥匙，当前版本尚待验证。该诊断档跳过 EV08，从前房间自然进入
R200 的路线还需要单独验证。

## Historical controlled R200 player damage / 历史受控 R200 玩家受击 — 2026-12-02

In an earlier controlled R200 replay the enemy hit the player three times. HP went
from 100 to 92, 84 and 72 at ticks 1568, 1577 and 1584. CPU and Direct3D
agreed on all 1,620 input and state/RNG records. Direct3D presented 1,316
scene frames. The renderer, graphics device, post-processing and window
reported zero errors. Both runs reached enemy recovery at 0023C620 and left
the original-format test card unchanged. This card begins with two keys. This historical CPU/Direct3D result was not
rerun on the current MC-corrected build.

A separate earlier CPU replay used a direct R200 diagnostic card with zero starting
keys and its archived controller tape. It entered gameplay at tick 611 and
stopped at the Roulette command entry (00125F38) at tick 1017. All 1,017
applied input samples matched the tape. The run ended before a key pickup.

较早的一份 R200 受控存档中，敌人三次命中玩家。在第 1568、1577 和 1584 个节拍，
HP 从 100 依次降至 92、84、72。CPU 与 Direct3D 的 1,620 条输入及状态、随机数
记录逐条一致。显卡实际呈现 1,316 个场景帧，渲染、显卡、后处理和窗口错误均为零。
两条回放都停在敌人收招入口 0023C620，存档字节未变。本条路线起始已有两把钥匙。

另一次较早的零钥匙 R200 直达诊断档使用原手柄录像做了 CPU 回放。第 611 步进入可操作场景，
第 1017 步停在轮盘命令入口 00125F38。实际消费的 1,017 条手柄输入与录像相同，
这轮尚未走到拾钥匙事件。

## R200 ESP24 continuation — 2026-12-01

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

较早的修正基线 Windows 回放对上 1,540 条状态、随机数和输入，实际呈现 1,236 帧，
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

## Previous R200 constructor and lifecycle cohort — 2026-12-01

Original texture exchange now preserves the authored resource identity while
selecting the correct elite HP, scale, motion and equipment. Three genuine
original-disc constructor cases complete at 388 HP at the tested rank. Tests
cover the held weapon, manager unlink, deferred destruction and failed-resource
retry. The combined suite passes 405 native checks, including device audio,
Movie0 and two independent ADX sample comparisons. The main Windows executable
and all eight inspection targets build in the two shared build directories.
Two restricted numerical models pass 41,078 exact comparisons; this is modeled
verification, without a PS2 hardware capture.

The corrected controlled Direct3D replay matches 1,540 CPU state/RNG records
and input samples, presents 1,236 scene frames with zero graphics errors, and
captures four consecutive frames showing the original attack trails. Its
EM0C approach decision stopped at tick 1540. A later canonical CPU check crosses
that decision and reaches the unfinished EM0C attack at tick 1544. Earlier
R200 key/gate observations used the incomplete
texture-exchange implementation and remain historical results; progression
on the corrected baseline still needs verification.

原版换贴图现在保留最初的资源身份，并正确选择精英敌人的血量、体型、动作和装备。
三条真实光盘构造测试在当前等级下均以 388 HP 完成，另有手持武器、管理器移除、延后
销毁及资源错误重试的检查。整合版通过 405 项原生检查，包含设备音频、片头影片及两组
独立 ADX 样本比对；主程序和八个检查目标均已在两个共用构建目录中构建成功。
两种受限数值模型合计通过 41,078 次精确比对，这些验证未使用 PS2 硬件采样。

修正后的受控 Direct3D 回放对上 1,540 条 CPU 状态／随机数记录和输入，实际呈现 1,236 帧，
图形错误为零；连续四帧捕获画面显示了原版攻击轨迹。Windows 回放停在第 1540 个节拍的
EM0C 接近决策，后续整合版 CPU 检查越过该决策，到达第 1544 个节拍的攻击处理边界。
此前 R200 钥匙和门的验证采用尚不完整的换贴图实现，作为历史结果
保留；修正后基线的流程推进仍需重新验证。

## Windows graphics adapters and native audio

The native Windows renderers share one hardware adapter selection. The same
integrated QA executable loaded an original-format R102 card and walked in the
scene on an RTX 4080 SUPER and an AMD Radeon integrated GPU. Both runs presented
36 scene frames, reached the same player position and left the card bytes
unchanged. About 1.1% of composed RGB pixels differed across the two GPUs. The
largest per-channel difference was 6 on an 8-bit scale.

The standard Windows executable also reaches R100 from New Game using its
ordinary window keyboard path. A hidden-window test posted key messages to
that process and reached tick 700 with 90 opening movie frames, 539 scene
presents and zero graphics errors. The run used the production executable.

In a later standard-executable test, the original R100 opening event completes
and the player accepts normal keyboard input. Holding W triggers a run and
moves the player 2.06 world units over 18 ticks. The same interval in a neutral
run accounts for 0.05 units. C triggers the mapped Square attack and 18 attack
samples are observed. The test reaches tick 1,930 with 225 player updates.
Enemy HP stays at 74 for both enemies.

A follow-up on the standard executable approaches the first enemy and starts
the original Triangle attack with a single Escape key press. Two contacts
attributed to the player deal 12 damage each, dropping the enemy's HP from
74 to 50. The run reaches tick 1,900 in R100 with no unfinished entry.

An opt-in trace on a standard executable exposes input and the resulting
state after each tick. A keyboard test uses the trace to wait for the original
menus and opening event, then moves the player 3.18 world units and starts the
Triangle attack. It records 1,900 consecutive state samples and 1,751 actual
scene presents, with zero graphics errors.

A separate visible standard-executable run reads the R102 card via the title
menu and confirms Continue on the map. Pressing W in R102 moves the player in
the captured client window. It reaches tick 3,000 with 2,223 scene presents and
no graphics errors. The original card and isolated copy have matching bytes.

In a separate controlled scenario, the integrated runtime writes a new
original-format card into an empty profile. A new Direct3D process opens
that card, loads R102, and presents 36 frames during the walk check.

The standard Windows and Direct3D QA executables accept Unicode paths. A native
boot uses an ISO path with Chinese characters and an emoji. A replay decodes the opening
movie, reads a controller tape and writes its capture using similarly named
paths. The R102 card also reopens from a Unicode profile path without changing
the card bytes.

A separate muted WinMM test submitted original ADX audio to a real Windows
output device. The device consumed all 4,800 frames. The test also exercised
pause, loop, seek, stop and end of stream.

The standard Windows R100 run also submits 86 finite nonzero sound-effect
sources to XAudio2. Each source records positive playback progress and a
completed device queue. The observable master gain is zero throughout this
run. Its terminal game report matches the earlier keyboard run byte for byte.

Two focused WinMM tests submit nonzero PCM from the original disc. A
low-gain ADX test completes 48,000 frames. The Movie0 test decodes 90
video frames and completes 123,328 audio frames with its own open device
handle at zero volume. The test restores the handle volume before closing.

A separate muted standard Windows run plays Movie0, loads the R102 card
and walks through ordinary input. WinMM finishes the movie buffer and 313
ADX buffers. Decoding produces nonzero PCM in these completed buffers,
and the application's mute sends zero-valued PCM.

Windows 原生渲染路径统一选卡。同一集成版 QA 程序在 RTX 4080 SUPER 和 AMD Radeon 核显上读取
原版格式的 R102 存档并完成行走。两张显卡各呈现 36 个场景帧，角色位置一致，存档文件未变化。
跨显卡对照中约 1.1% 的合成像素有 RGB 差异，8 位单通道最大差值为 6。

标准 Windows 可执行文件也通过普通窗口键盘处理进入了 R100。测试只向同一进程的隐藏窗口发送
按键消息，从新游戏运行到第 700 个 tick，呈现 90 帧开场影片和 539 个场景帧，图形错误为零。

随后标准程序在 R100 播完开场事件并接收键盘操作。按住 W 触发跑动，18 个 tick 内移动 2.06
个世界单位，无操作对照同期移动 0.05。按 C 触发原版方块攻击，采到 18 个攻击状态样本。测试跑到
第 1,930 个 tick，完成 225 次角色更新，两名敌人的 HP 均保持 74。

随后用标准程序接近第一名敌人，按一次 Esc 触发原版三角攻击。两次归属于玩家的命中各造成
12 点伤害，敌人 HP 从 74 降到 50。回放在 R100 运行到第 1,900 个 tick，无未实现入口。

标准程序增加了按需开启的状态追踪。键盘测试通过日志等待原版菜单和开场事件就绪，随后移动
3.18 个世界单位并触发三角攻击。连续记录 1,900 条状态，实际呈现 1,751 帧，图形错误为零。

另一轮标准程序在实际窗口通过标题读档，确认地图中的 Continue 后进入 R102。按 W 后窗口画面
显示角色前移。测试到第 3,000 个 tick，呈现 2,223 帧，图形错误为零。原档与隔离副本内容一致。

独立受控测试从空白存档目录写出原版格式存档。新启动的 Direct3D 进程读取该存档进入 R102，
在行走验证中呈现 36 帧。

标准 Windows 程序和 Direct3D 验证程序支持 Unicode 路径。标准程序从包含中文和表情符号的路径
读取 ISO。图形回放使用同类路径调用 FFmpeg、读取手柄记录并写出截图。R102 存档也从这样的路径
成功读回，内容未变化。

独立的静音 WinMM 测试将原版 ADX 音频送到实际 Windows 输出设备。设备消费了全部 4,800 帧，
暂停、循环、定位、停止和流结束检查均通过。

标准 Windows 程序在 R100 运行时向 XAudio2 提交了 86 个含非零样本的有限声部，每个都记录到
播放进度和设备队列清空。测试期间主音量为零，终止游戏报告与此前键盘测试逐字节一致。

两个独立 WinMM 测试向设备提交了原盘解码出的非零 PCM。低增益的 ADX 测试完成 48,000 帧。
Movie0 解码了 90 帧影片，123,328 帧音频全部完成。影片测试只将本次打开的音频句柄音量设为
零，结束后恢复原值。

标准 Windows 程序在静音模式下播放 Movie0，通过标题读档进入 R102，并通过普通按键完成行走。
WinMM 确认完成影片缓冲区和 313 个 ADX 缓冲区。完成的缓冲区在解码时含非零 PCM，应用静音
后向设备提交的是零值 PCM。

## Windows save-file replacement

The card backend stages the record and each icon file in the slot directory.
An explicit close after a full write flushes and publishes the staged file.
The file regression verifies that the previous record and its trailing bytes
survive cancellation, shutdown and a blocked replacement. It also verifies
that a second card cannot stage writes to the same slot until the first
releases it, and that retry and reopen succeed.

A controlled R021 replay confirms overwrite in the original Save Map.
The selected 46,080-byte record changes. The other slot and all four
icons match their starting bytes, and the profile contains only the six
expected files. A separate standard Windows executable run reads the
tested R102 card from the title menu, presents 539 scene frames and moves
Gene 2.95 world units through ordinary keyboard input.

The game still issues the original sequence of separate record and icon
operations. Verification covers individual files. Interruption between the
original icon deletion and its later rewrite can hide the slot from the title
menu.

Windows 存档后端在槽目录暂存记录和各图标文件。写完整后，显式关闭会刷新并提交该文件。
回归验证了取消、退出和替换受阻时旧记录及尾部字节保留。同槽的第二个写入会等待第一次
释放槽位后才可重新发起，重试保存和重新打开均通过。

一轮受控的 R021 回放在原版存档地图确认覆盖。选中的 46,080 字节记录发生变化，另一槽及
四个图标的内容均保持原样，目录中只有预期的六个文件。另一轮标准 Windows 程序从标题读档
进入 R102，实际呈现 539 个场景帧，普通键盘输入使 Gene 移动 2.95 个世界单位。

原版记录和图标仍分步更新。目前验证范围是单文件。游戏删除旧图标后若在写回前中断，
标题菜单仍可能暂时找不到该槽。

## West route from New Game to R105

An internal native CPU integration run replays the controller recording from
New Game through the West encounter, all 28 R003 EV02 cuts and entry into R105.
It matches 1,750 archived startup records and 14,257 archived gameplay records.
The event clears at tick 20,046, R105 loads at 20,053, and an unfinished enemy
attack branch stops the run at 20,265.

The continuous Direct3D replay reaches the same R105 stop at tick 20,265.
It matches all 14,257 archived gameplay records, presents 20,122 scene frames,
and reports zero graphics errors. Scene 20,050 is captured and confirmed
presented. A separate run starts at R003, plays all 28 cuts and verifies the
visible R105 window by reading it back after presentation.

A follow-up CPU replay matches all 16,007 prior startup and gameplay records
and applies new controller inputs only after natural entry into R105.
Retreating triggers the original dodge and Gene stays at 1 HP. The altered
enemy encounter ends at an unfinished effect path at tick 20,160.
The diagnostic replay reproduces that endpoint and locates the rejection
in the enemy's effect request constructor, before resource lookup. The
exact request was subsequently captured. A private native build admits the
original R105 actor to the already implemented CORE 58:46 effect and the
existing post-attack path. The same retreat tape reaches the original
grab, then the player death voice and music fade. After the grab clip,
the original Game Over menu offers Retry. One ordinary confirmation and
release returns to active R105 at tick 20,556 with 100 HP. The next
combat stop is an EM27 follow-up at tick 20,662.

The original neutral tape reaches tick 20,500 on the private CPU build
without hitting an unfinished entry. Direct3D on the same authored source
presents 20,139 scene frames, 17 beyond the previous stop. It then stops
while preparing scene 20,140. A world marker follows a UI item in the
original ordering table. The earlier renderer stopped before drawing it.

The renderer now preserves the order of this UI and world-marker
combination by passing the live color and depth surfaces between its
existing drawing paths. A Direct3D replay matches all 16,007 archived
startup and gameplay records, then restores display history from a
previously presented scene 20,050. It presents 307 further scene frames
and captures the actual window after presenting scene 20,140. It reaches
the tick 20,500 limit with zero rendering errors. The test covers a
bounded interval of actual presentation after the archived surface.

内部原生 CPU 集成回放从新游戏出发，通过手柄录像完成西区战斗、R003 的 EV02 全部 28 个镜头，
随后进入 R105。回放与归档中的 1,750 条启动记录和 14,257 条游戏记录一致。事件在第 20,046 个
tick 结束，第 20,053 个 tick 进入 R105，第 20,265 个 tick 停在敌人一个尚未覆盖的攻击分支。

连续 Direct3D 回放同样在第 20,265 个 tick 到达 R105 的停止点。14,257 条已归档玩法记录全部
匹配，实际呈现 20,122 个场景帧，图形错误为零。第 20,050 个场景帧已捕获并确认呈现。另一轮
测试从 R003 开始，播完全部 28 个镜头后进入 R105，并在画面提交后读取实际窗口像素。

后续 CPU 回放与此前 16,007 条启动及游戏记录全数一致，自然进入 R105 后才接入新的手柄输入。
后撤触发原版闪避，Gene 仍有 1 点生命值。敌人随后走到另一条分支，回放在第 20,160 个 tick
停在尚未覆盖的特效路径。
诊断回放捕获了构造检查拒绝的实际请求。私有原生构建让 R105 的这名敌人复用已有的 CORE
58:46 特效和攻击收尾。同一条后撤回放进入原版抓取，再运行角色死亡语音和音乐淡出。抓取动作
结束后出现原版 Game Over。一次普通确认和释放触发 Retry，第 20,556 个 tick 恢复 R105 操作，
Gene 回到 100 HP。第 20,662 个 tick 停在 EM27 另一条攻击后续分支。

原版中立回放在私有 CPU 构建跑到第 20,500 个 tick，期间没有新的未完成入口。同一份源码的
Direct3D 验证实际呈现 20,139 帧，比旧停点多 17 帧。第 20,140 帧的原版排序表中，世界标记
排在 UI 项之后。当时的渲染器在绘制标记前停止。

新版渲染器在两个已有绘制路径间交接实时颜色和深度，保留该 UI 和世界标记的原排序。Direct3D
验证匹配了全部 16,007 条归档启动和玩法记录，并由此前实际呈现的第 20,050 帧恢复显示历史。此后
实际呈现 307 帧，在第 20,140 帧完成窗口读回，到第 20,500 个 tick 上限时图形错误为零。
这次验证覆盖从归档画面恢复后的连续呈现区间。

## R104 victory event and R021 Stage Clear

The R104 victory replay now presents the original Stage Clear screen in R021.
The test lowers the boss to 60 HP immediately before an original 80-point
Shockwave. Native code applies the hit, plays all 14 EV06 shots and releases
the arena before entering R021. Direct3D presents the clear time, Continue,
villager and enemy tallies through the planned stop at tick 4,710. A separate
CPU replay verifies all 4,712 controller samples and reaches the original total
payout routine. A full-health boss victory and the complete confirmation and
save flow remain in development.

The Direct3D replay presents 725 scene frames overall. Captured R021 frames at
4,615, 4,650 and 4,705 show the original result interface and its tally
animation. The renderer, world GPU, effect post-processing and window each
report zero errors through tick 4,710.

R104 的胜利回放已在 R021 呈现原版结算画面。测试在原版 80 点冲击波命中前将头目血量
调到 60 HP。原生程序处理命中，播放 EV06 全部 14 个镜头，清理竞技场并进入 R021。
Direct3D 呈现结算时间、继续次数、村民和敌人击杀统计，到第 4,710 帧按计划结束。
独立的 CPU 回放核对全部 4,712 个手柄采样，并到达原版总奖金流程。满血头目战的完整
胜利路线、确认和保存流程仍在开发。

## R104 hold, escape and New Game equipment

Two native CPU replays continue the original R104 boss fight after Retry.
Alternating Cross and Triangle triggers the paired escape at tick 4,018.
Gene returns to his normal stance at tick 4,104 with 100 HP. A subsequent
left-stick interval moves him and Triangle starts another attack. The replay
runs through tick 4,250 with every controller sample verified.

With no escape input, the original A8:19 distortion and debris run during
the hold. Gene takes 23 HP of damage at tick 4,108 and stands again at tick
4,292 with 77 HP. This replay verifies all 4,350 samples. A separate Direct3D
replay shows Gene being held at tick 3,252 and the distortion effect at 3,256,
when his HP has dropped to 77. It presents 2,967 scene frames through tick
3,280 with zero renderer or window errors.

A separate original-format test save uses the authored New Game equipment
and health scaling. One Triangle press at tick 2,627 produces two 12-point
hits at ticks 2,656 and 2,659. The boss drops from 1,070 to 1,046 HP. The
replay reaches tick 3,100 with every applied sample verified.

R104 重试后的两条原生 CPU 回放验证了头目的抱摔。交替按叉键和三角键后，第 4,018 帧
触发挣脱。Gene 在第 4,104 帧以 100 HP 回到站立，随后能用左摇杆移动，并再次发动
三角攻击。回放逐条核对了 4,250 个手柄采样。保持无输入时，会生成原版抱摔特效包，
并在第 4,108 帧扣除 23 HP，Gene 于第 4,292 帧以 77 HP 站起。第二条回放核对了
全部 4,350 个采样。独立的 Direct3D 回放在第 3,252 帧呈现抱摔，第 3,256 帧
呈现画面扭曲，Gene 已降到 77 HP。回放到第 3,280 帧共呈现 2,967 个场景帧，
渲染和窗口均无报错。

使用原版新游戏默认装备的独立测试档中，第 2,627 帧按一次三角键，在第 2,656 帧和
第 2,659 帧各造成 12 点伤害，头目血量由 1,070 降到 1,046 HP。3,100 个手柄采样逐条一致。

## R104 Retry and ten R100 west defeats

An original-format three-card R101 test save reaches R104 through the keycard
gate. Recorded inputs exercise the boss's projectile, melee attacks, and Gene's
lethal fall. The original Retry menu becomes actionable at tick 3,728. The
recorded Cross input increments the Continue count, retires the old room and
reloads the checkpoint. The replay returns to the fight with Gene at 100 HP
and the boss at 1,000 HP. All 4,002 applied controller samples match the tape.
A separate Direct3D replay presents the second hit on the boss with 991 HP.

The fixed R100 west replay earns and activates Heat through the original
controller input. The tenth defeat is recorded at tick 12,656 with Gene at
12 HP. The original gate requires twelve defeats.

一条原版格式的 R101 三钥匙卡测试档回放经钥匙卡门进入 R104，验证头目的发射、
近身攻击和 Gene 的死亡动作。原版重试菜单在第 3,728 帧可以操作。回放中的叉键
增加继续次数，触发旧场景清理，再加载检查点。Gene 以 100 HP 回到战斗，头目
重新加载为 1,000 HP。4,002 条实际读取的手柄采样与回放一致。另一条 Direct3D
回放呈现了第二次命中，头目血量降到 991。

R100 西区的固定回放用原版手柄输入积攒并激活热血。第 12,656 帧记入第十次击倒，
此时 Gene 保有 12 HP。原版门需要十二次击倒。

## R104 boss combat and R101 side arena

Direct3D presents the boss taking a Triangle hit after R104's original intro.
In a separate CPU replay, the original-format three-card R101 test save reaches
R104 through JMP1 and the save map. The boss launches its first projectile at
tick 3,097. The native collision and damage handlers take Gene from 100 to 80 HP
at tick 3,108, play his original fall and retire the projectile and its effects.
All 3,156 applied input samples match the tape. An otherwise matching run with
a right-stick input at tick 3,100 evades the projectile and keeps Gene at 100 HP.

The zero-card R101 save reaches the side arena through the original JMP2
transition. Direct3D shows the first attack and the enemy's reduced HP bar.
The longer CPU replay keeps Gene at 100 HP and reduces the two active enemies
from 74 HP each to 26 and 71.

The same revision also reproduces four original forward-evade rewards in R103.
All 9,900 input samples match and Gene retains 25 HP at each reward.

Direct3D 已呈现 R104 原版过场后的三角键命中。另一条 CPU 回放从有三张钥匙卡的 R101
原版格式测试档出发，经 JMP1 和保存地图进入 R104。头目在第 3,097 帧发射普通弹，原版
碰撞和受伤流程在第 3,108 帧让 Gene 从 100 HP 降至 80 HP，并播放击倒动作、清理发射物
和附着特效。3,156 条实际读取的手柄采样与回放逐条一致。对照回放在第 3,100 帧加入右摇杆
侧闪，Gene 保持 100 HP。

未编辑的 R101 零钥匙卡存档也走通了原版 JMP2 转场。Direct3D 画面可见第一次攻击和敌方
血条下降。较长的 CPU 回放中，Gene 保持 100 HP，两名出场敌人从各 74 HP 降到 26 和 71。

同一版本复现了 R103 的四次原版前闪奖励。9,900 条手柄采样逐条匹配，每次获得奖励时
Gene 都保有 25 HP。

## R104 post-intro movement and R103 forward evade

The original-format R101 test save contains three keycards and a door-side
landing position. One native replay opens the original gate, enters R104,
finishes EV05, and moves Gene with recorded left-stick input. All 3,041
applied controller samples match the tape. At tick 3,041 Gene has 100 HP
and is in the original walk state. The boss has 1,000 HP and attempts its
next distinct attack. A separate Direct3D replay from the R104 test save
shows the same walk state after the fade clears. The earlier caption
capture remains pixel-identical, and the Direct3D replay reports zero
graphics errors through its deliberate stop at tick 2,606.
The extended Direct3D replay from the R101 test save presents 2,709 scene
frames before an unported EM03 move at tick 3,022.

In the R103 twin-boss fight, forward evades at ticks 9,496 and 9,546
preserve Gene's 25 HP and award original Heat and level points. The first
adds 1.5 Heat and raises level points from 582 to 657. The control run
without the first evade drops to 16 HP and has no evade award. The
two-evade run eventually ends in defeat.

R101 原版格式测试档预置三张钥匙卡与门边落点。一条原生回放打开原版门，进入 R104，
播完 EV05，并用左摇杆让 Gene 走动。实际读取的 3,041 条手柄采样逐条匹配。第 3,041 帧时
Gene 保持 100 HP，处于原版行走状态。头目有 1,000 HP，准备下一招。另一条从 R104
测试档开始的 Direct3D 回放呈现了淡出结束后的行走，字幕画面与此前逐像素相同，并且
到第 2,606 帧主动停止时，所有图形错误计数为零。
R101 测试档的跨房间 Direct3D 延长回放呈现了 2,709 个场景帧，在第 3,022 帧遇到一段待恢复的 EM03 动作。

R103 双头目战里，第 9,496 和 9,546 帧的前闪都保住了 Gene 的 25 HP，并获得原版 Heat
和段位分。第一次增加 1.5 点 Heat，段位分从 582 升到 657。省略第一次前闪的对照回放中
Gene 掉到 16 HP，未触发奖励。两次前闪的回放最终战败。

## R101 gate and Windows R104 handoff

The original-format R101 test save contains three keycards and a landing
position prepared before launch. The recorded controller opens JMP1 and
selects Continue on the save map. The port retires the original R101 objects
and loads R104. Direct3D plays the R104 boss intro by tick 1,475 and presents
1,170 scene frames across the run with zero renderer, GPU, effect or window
errors. The matching native CPU run reaches R104 tick 1,950. Another native
replay verifies complete EV05 playback and reaches the original boss setup.
Collecting all three cards during play remains a verification point.

R101 原版格式测试档在启动前预置了三张钥匙卡和测试落点。固定手柄输入打开 JMP1，
在保存地图选择「继续」。移植版清理原版 R101 物件并载入 R104。到第 1,475 帧，
Direct3D 正在播放 R104 头目过场，整个回放呈现 1,170 个场景帧，渲染器、GPU、
特效和窗口均无报错。同一条原生 CPU 回放在 R104 运行到第 1,950 帧。另一条原生
回放播完 EV05，进入头目初始化。实战获取三张卡仍在验证。

## R104 intro presentation and later combat

The Direct3D 11 replay loads an original-format R104 test save prepared
before launch. The original fade clears at tick 607, and camera cut 9 is
still playing at tick 1,630. The graphics replay presents 1,326 scene
frames across the run with zero renderer, GPU, effect and window errors.
The CPU replay enters original EV05 cut 10 at tick 1,664. Player control
after the intro and the natural R101 gate into R104 remain in development.

The R103 replay starts with both bosses at 597 HP. After two Shockwaves,
Heat activates and its expiry hits both bosses. A Triangle follow-up
hits each twice. The run reaches tick 9,650 with Gene at 7 HP and the
bosses at 450 and 383 HP. The fixed R100 West route independently shows
nine credited defeats by tick 10,208, with Gene alive at 1 HP. The active
gate requires twelve defeats.

Direct3D 11 回放从标题读取启动前准备的 R104 原版格式测试存档。第 607 帧淡入结束，
到第 1,630 帧仍在播放原版编号 9 的镜头。整个回放共呈现 1,326 个场景帧，渲染器、
GPU、特效和窗口均无报错。CPU 回放在第 1,664 帧进入 EV05 编号 10 的镜头。
过场后的玩家操作与从 R101 自然进入 R104 仍在开发。

R103 回放从两名 597 HP 的头目开始。两发冲击波之后启动强化，强化耗尽时命中两名头目。
随后的三角键各命中两次。回放到第 9,650 帧，Gene 剩余 7 HP，两名头目分别剩余
450 和 383 HP。独立的 R100 西区固定回放在第 10,208 帧已经登记九次击倒，Gene 仍有
1 HP。当前出口条件要求十二次击倒。

## Joint R100 west and R103 combat

The merged source passes the fixed original R100 west route and records an
eighth defeat at tick 9,296 with Gene alive at 1 HP. The run reaches tick
9,775 without an unsupported call. R103 raw controller input starts with two
full-HP bosses, lands Back + Circle, and uses the original wheel to select
Shockwave twice. The later replay reaches tick 9,000 with Gene at 2 HP and the
bosses at 412 and 487. A separate Direct3D replay presents the first two moves
over 462 frames. The existing controlled R103 victory-return proof still
presents R102 at scene 8,241 on the merged runtime.

合并源码通过了 R100 西区固定手柄回放，第 9,296 帧登记第八次击倒，Gene 剩余 1 HP。
回放到第 9,775 帧没有遇到未实现调用。R103 的原始手柄回放从两名完整血量的头目开始，
命中后＋圆圈，再从原版轮盘两次选中冲击波。到第 9,000 帧，Gene 剩余 2 HP，两名头目
各剩余 412 和 487 HP。独立 Direct3D 回放呈现了前两招的 462 帧。合并构建也通过了
受控的 R103 胜利返回验证，在第 8,241 个场景帧显示 R102。

## New Game Retry and original arena combat

On the east route from New Game, the recorded controller input wins the
opening fight, breaks the original door and reaches an armed enemy. Its
OM363 hit drops Gene from 1 HP to zero. The Game Over menu accepts Cross
at tick 5063. Continue advances from zero to one and R100 reloads with
Gene at 100 HP. A Windows Direct3D replay presents the original menu
and the reloaded arena. A west route separately reaches the original
reinforcement area with the Devil encounter active.

An unchanged zero-defeat R102 card yields the first of the six qualifying
defeats at tick 2804. Original effect retirement clears the defeated actor.
The same replay damages a second enemy, escapes an EM0A grab and continues
to 2,920 native R102 room frames. The remaining gate condition is five
further qualifying defeats.

A controller replay through the original R102 door uses the gate-ready
fixture and reaches 1,800 R103 room frames. Ten face-button edges drive
the original escape counter and Gene returns to neutral. The direct
R103 fight replay drops the first attacker on its second successful
counter. The original second wave enters and lands a hit on Gene. Direct3D presents 1,623
consecutive R103 frames on the original door route. The escape counter
appears at scene 2743, followed by 0.167230 m of observed movement after
stick input at scene 2921. The renderer, world GPU, effects and window
report zero errors.

从新游戏开始的东侧回放赢下开场战斗、打破原版门，随后 Gene 被持械敌人击倒。在第 5063 tick
按叉确认重试，原版继续次数从零增加到一，Gene 以 100 HP 回到 R100。Windows Direct3D 回放
呈现了原版重试菜单和重载后的关卡。另一条西侧路线触发了原版恶魔遭遇，并抵达增援区域。

R102 从零击败存档开始，于第 2804 tick 记录六个所需击败中的第一个。原版流程清理已击败的敌人。
同一回放打伤第二个敌人、挣脱 EM0A 擒抱并运行到 2,920 个 R102 原生房间帧。开门还需五个有效击败。

预置开门条件的测试存档可用手柄走过 R102 原版门，进入 R103 并跑到第 1,800 个房间帧。
十次按键触发原版挣脱反击，Gene 随后回到待机。直接进入 R103 的战斗回放验证第二次反击击倒敌人，
原版第二波入场并命中 Gene。Direct3D 在原版门路线连续呈现 1,623 个 R103 帧，涵盖第 2743
场景帧的挣脱反击和第 2921 场景帧由摇杆输入带来的 0.167230 米位移。渲染器、场景 GPU、
特效和窗口无报错。

## Later R102 combat and mid-room gate

An original save and mapped controller input reach a later R102 encounter.
The hidden, muted Windows run presents 88 consecutive Direct3D frames. The
attack starts at tick 1874, Gene drops from 45 to 36 HP at tick 1907, and the
enemy begins its original recovery at tick 1938. The 64 captured pairs of
pre-UI and composited frames match the earlier independent build byte for
byte. The renderer, GPU and window report zero errors.

A separate title-load fixture supplies the original six-defeat count and a
qualifying defeated enemy. The original script creates five reinforcements,
ends the camera event, clears gate collision, moves the panels and retires
the gate object. The integrated CPU replay completes 120 room frames on
this fixture and reaches 1,113 R102 room frames in the New Game regression.

原版存档和手柄回放进入 R102 后续交战。Windows 隐藏、静音测试呈现 88 个连续的 Direct3D 帧。
敌人在第 1874 tick 出招，第 1907 tick 命中，Gene 从 45 HP 降到 36 HP。第 1938 tick 敌人
进入原版收招。64 组场景和最终合成图与早期独立构建逐帧一致，渲染、GPU 和窗口均无报错。

独立读档测试预置了六次击败计数和一名符合条件的已击败敌人。原版脚本生成五个增援，结束镜头，
解除门碰撞，移动门扇并清理门物件。合并版本通过了 120 个房间帧的门测试，新游戏 CPU 回放则
推进了 1,113 个 R102 房间帧。

## R102 save, reload and movement on Windows

The original Event 04 save prompt writes the R102 checkpoint to a fresh
native card profile and reads it back through the original verification
phase. A separate Direct3D process selects the saved slot at the title
screen and confirms Continue. It presents 36 consecutive R102 frames and
records 27 frames with position changes around 24 forward stick samples.
The player remains at 100 HP. The renderer, GPU, effects and window report
zero errors.

EV04 结尾的原版保存菜单将 R102 存档写入空白记忆卡目录，并经过原版回读校验。
独立启动的 Direct3D 回放在标题菜单选择存档，再确认继续。R102 连续呈现 36 帧，
其中 27 帧的玩家位置发生变化，回放共输入 24 次向前摇杆。角色生命值保持 100。
渲染、GPU、特效和窗口均无报错。

The same production source passes the original R100 Retry and R101 box replays
in the CPU scheduler. R100 accepts Cross from the original Game Over menu,
reloads Gene with 100 HP and advances another 120 frames. In R101, Circle
lifts the box and Square throws it. The native game shatters the box, awards
200 G when Gene collects the drop, plays its pickup sound, and releases the
box and item.

同一份生产源码也通过了 R100 重试和 R101 箱子的 CPU 回放。R100 在原版 Game Over 菜单
接受叉键，重载 Gene 的 100 点生命值，再推进 120 帧。R101 以圆圈键举箱、方块键投掷，
游戏处理箱子碎裂、掉落与拾取，增加 200 金币，播放拾取音效并释放箱子和掉落物。

## First R102 frames presented on Windows

The controlled original-disc replay selects Continue after R002 Event 04.
R102 initializes its stage, player, enemies and room objects. Direct3D presents
16 consecutive R102 frames with the HUD, and the run captures the matching
pre-UI world and final composite. The renderer, effects, GPU and window report
zero errors. The next original operation is an enemy attached sound request.
R102 movement and combat remain to be verified.

受控实盘回放在 R002 的 EV04 播完后选择继续。R102 初始化原版场景、玩家、敌人和房间物件。
Direct3D 连续呈现 16 帧，并保存对应的 HUD 合成画面和合成前的场景画面。渲染、特效、GPU
和窗口均无报错。下一处待恢复调用是敌人的附属音效，R102 的移动和战斗仍待验证。

## Complete R002 Event 04 on Windows and enter R102 initialization

The controlled Windows replay presents 3,390 consecutive frames in R002 and
starts and completes all 24 shots of Event 04. It finishes the original
event cleanup, presents the original save prompt, and selects Continue
using D-pad Down and Cross. The game enters R102 initialization at tick 6823
and reaches the original positional sound table. The renderer, effect layer,
GPU, and window report zero errors.

受控 Windows 回放在 R002 连续呈现了 3,390 帧，完整播放 EV04 的 24 个镜头并执行片尾清理。
画面显示原版保存界面，回放用方向键下和叉键选择继续。第 6823 tick 进入 R102 初始化，推进到
原版声音定位表。渲染、特效、GPU 和窗口均无报错，R102 的首帧游戏画面仍待验证。

## Four R002 cutscene shots presented on Windows

A controlled Windows run takes the original R105 exit and presents 725
consecutive R002 frames. It completes shots 1–4 of Event 04 and captures
16 final and pre-UI world frames from shot 2. The renderer, GPU, and window
report zero errors. The run stops at the next original effect callback.

A separate original-disc CPU replay completes shots 1–20 and reaches shot 21
at tick 6250. It exercises original camera roll, lighting, prop and character
updates, and effect trails with up to 29 segments. It stops at the next
original effect update. In a separate controlled R105 battle, the native
logic runs the original EM27 attack, attached sound, and Gene's minor hit
reaction. The replay reaches a new enemy attack decision at tick 4048.

受控 Windows 回放沿 R105 原版出口进入 R002，连续呈现 725 帧，播完 EV04 前四个镜头。
第二个镜头保留了 16 组最终画面和 UI 合成前的世界层画面。渲染、GPU 和窗口无报错，
回放在下一处原版特效回调停下。

另一轮原盘 CPU 回放经过原版相机横滚、灯光、场景物件、角色和最多 29 段的拖尾特效，
走完前 20 个镜头，在第 6250 tick 进入第 21 个镜头，并停在下一处原版特效更新。
独立的 R105 受控战斗回放跑过了原版 EM27 攻击、附着音效和 Gene 的小受击动作，
在第 4048 tick 到达下一处敌人攻击选择。

## First R002 cutscene shot presented on Windows

The Windows replay enters R002 through the original R105 exit. Its controlled
setup supplies the existing open-gate save bit and places Gene at the original
exit, where the replay presses Circle. The event initializes all 17 original
actors. The Direct3D renderer uploads the original 1024×128 sprite atlas and
presents 102 R002 frames, with 16 captured frames from Event 04's first shot.
The replay reaches the beginning of the second shot at tick 3522 and stops
at original actor update `0x002DF860`. Renderer and window errors remain zero.

A separate disc replay uses recorded controller samples from New Game to
reach R100's AT10 area with Gene alive at tick 4730. The original area records
the hit. The battle counter is 2, and the normal door flow is still in development.

Windows 回放从 R105 原版出口进入 R002。受控测试给定原版已开门存档位和出口处的 Gene 位置，
回放按圆圈触发切换。过场初始化 17 个原版角色。Direct3D 上传原盘的 1024×128 特效贴图，
呈现 R002 的 102 帧，从 EV04 首个镜头抓取 16 帧。回放到第 3522 tick，进入第二个镜头后
在原版角色更新 `0x002DF860` 停下。渲染和窗口均无报错。

另一轮原盘回放从新游戏开始，用录制的原版手柄输入到达 R100 的 AT10 区域。第 4730 tick
记录到原版区域触发，Gene 仍然存活。战斗计数为 2，正常门流程仍在开发。

## R101 gate on Windows and R002 event initialization

The Windows title-load replay confirms the chapter map and uses original mapped
pad input to open the R101 gate and enter the corridor. The bounded replay
finishes at tick 835 with 222 player updates and no renderer or window errors.

In an independent native CPU replay, the original R105 exit receives Circle
from a controlled saved-open state, with Gene placed at the authored exit.
The real gate voice is queued on the native audio service. The original
transition loads R002 and starts reserved Event 04, whose disc audio and
camera track initialize. This earlier replay reaches the original actor load
callback at event overlay offset `0x04D0`.

Windows 从原版章节地图读档，按原版手柄映射打开 R101 的门并走进门后走廊。回放在预定的
第 835 tick 结束，完成 222 次玩家更新，渲染与窗口均无报错。

另一条原盘无画面回放从 R105 已开门的存档状态开始，将 Gene 放在原版出口并按圆圈。原生
音频服务接收开门声，原版房间切换载入 R002 并启动预定的 EV04。过场音频和镜头轨道完成
初始化，这轮较早的回放推进到过场模块原版角色载入回调 `0x04D0`。

## R100 post-battle event and saved R101 presented on Windows

The recorded New Game route presents 500 more native frames after both R100
opening enemies die. At scene 4232, Gene is alive with 1 HP, and the original
post-battle event has run. The test stops at tick 4372. A longer recorded
route presents 900 post-victory frames and reaches the original paired grab
escape at scene 4591. It exits at tick 4772 with Gene alive at 1 HP. The
normal room exit remains in development.

An isolated Windows title-load test confirms the original map with Cross.
The map uses the original clear depth, with sprite Z0 and glyph Z65535 carried
through the Fade pass. Scene 461 presents the loaded R101 with its HUD. At
the planned 800-tick limit the native run reports 187 player updates and
zero runtime, renderer, GPU or window errors.

Windows 用同一套原版输入打赢 R100 开场两名敌人后，又呈现 500 帧并执行原版战后事件。
第 4232 帧时 Gene 仍剩 1 HP，测试在第 4372 tick 结束。更长的回放在首战后呈现 900 帧，
在第 4591 帧进入原版抓技的挣脱动画，在第 4772 tick 正常结束，Gene 仍剩 1 HP。
房间原版出口仍在开发。

Windows 读档测试从原版章节地图按叉键确认。地图淡入沿用原版深度清除值，精灵深度为 0，
文字深度为 65535。第 461 帧呈现读档后的 R101 和 HUD。回放到预定的 800 tick 上限，
完成了 187 次玩家更新，运行、渲染、GPU 和窗口均无报错。

## Both R100 opening enemies defeated on Windows

The hidden, muted Windows New Game replay uses a recorded pad route and sends
the original difficulty confirmation on tick 312. This aligns startup timing
with the native CPU replay, including the original per-frame random draws.
The 2,125 shared player updates match for raw pad input, actor state, HP, and
positions. Both authored enemy deaths are recorded in the original room save,
and Gene has 1 HP. Windows presents scene 3732 and exits at tick 3872 with zero
renderer or runtime errors. The CPU replay continues for 500 game frames.
The normal exit from R100 is still in development.

An independent native CPU title-load replay confirms the map in an original-format
R101 test save. It completes 175 consecutive R101 scene frames through native
packet collection. A second replay uses original left-stick movement and a
Square attack.

隐藏、静音的 Windows 新游戏回放通过录制的原版手柄输入打赢首战。回放在第 312 tick
发送原版难度确认，与无画面回放对齐启动时机和原版随机数推进。两条回放的 2,125 次
玩家更新在输入、角色状态、血量和位置上一致。原版房间存档记录两名敌人的死亡，Gene
剩 1 HP。Windows 呈现第 3732 帧，在第 3872 tick 正常退出，运行和渲染均无报错。
无画面回放在胜利后又运行 500 帧，R100 原版房间出口仍在开发。

独立的无画面回放在原版章节地图确认 R101 测试档，连续完成了 175 帧原版场景的绘制指令。
另一轮验证了原版左摇杆移动和方块攻击。

## R105 Game Over and same-room Continue on Windows

A hidden, muted Windows replay selects R003 at the title handoff. It presents
all 28 original EV02 cuts and follows the room exit into R105. The original
Game Over menu is presented at scene 4399. Cross confirms Continue and advances
the continue counter from 0 to 1. Original GameMain State 5 reloads R105.
The first reloaded scene, 4491, is presented with Gene at 100 HP. The run exits
successfully at tick 4612. A separate native CPU replay completes 60 game frames
after the reload.

A recorded original pad route defeats both opening R100 enemies with Gene at
1 HP on the native CPU replay. The original room save records both deaths.
The later room-exit gate and Windows victory presentation were pending at this checkpoint.

隐藏、静音的 Windows 回放在标题交接处选入 R003，呈现 EV02 全部 28 个镜头，随后沿原版出口
进入 R105。第 4399 帧呈现原版 Game Over 菜单。按叉键确认继续，继续次数由 0 增至 1，原版
GameMain State 5 重载 R105。重载后的第一帧为 4491，Gene 恢复到 100 HP。回放在第 4612 tick
正常退出。另一次无画面的原盘回放在重载后完成了 60 帧。

无画面的 R100 手柄回放击败了开场的两名敌人，Gene 剩 1 HP。原版房间存档记录两名敌人的死亡。
这个节点当时仍待验证后续房间出口和 Windows 胜利画面。

## First tutorial presented and dismissed on Windows

A Windows New Game replay approaches the first R100 tutorial using the
original stick input. Circle opens the original tutorial, and frame 1655
presents its plaque, text and right-stick icon. Cross dismisses it, and frame
1682 presents the closed state. The merged tutorial and combat sources pass
371 native checks across 381 C modules. Eighteen opt-in checks were skipped.

A separate Windows pad replay shows the original escape counter. Stamp20
collides with stamp19 and the original contact reduces stamp19's HP from 26
to 16. The controlled R003 route presents 420 R105 frames, through Gene's
first two original damage reactions. The first encounter and its normal
room exit remain in development.

Windows 新游戏回放通过原版摇杆输入走到 R100 的第一个教程，按圆圈打开面板。第 1655 帧显示
原版提示框、文字和右摇杆图标。按叉键关闭后，第 1682 帧显示关闭状态。合并后的教程与战斗源码
编译 381 个 C 模块，通过 371 项原生检查，本次跳过 18 项需额外设备或工具的检查。

另一轮 Windows 手柄回放呈现了原版挣脱反击。被甩出的敌人撞到第一名对手，原版碰撞伤害把对手的
HP 从 26 降到 16。R003 受控路线进入 R105 后呈现了 420 帧，包括 Gene 的前两次原版受击反应。
完整首战及其正常房间出口仍在开发。

## First encounter grab and R105 enemy movement

The hidden, muted New Game replay presents 2,606 scene frames through Gene's
original grab and left-stick escape prompt. It also runs the original OM305
destructor. The next operation requests an attached CORE sound at
`0x002CBF78`. The first fight and its normal exit remain in development.

The controlled Windows route follows all 28 EV02 cuts into R105 and presents
183 R105 scene frames. The next operation creates an attached effect at
`0x00306528`. Both Windows runs report zero renderer, GPU, postprocess and
window errors. The combined source compiles 381 C modules and passes 371
native checks. Eighteen checks requiring additional tools or devices were skipped.

隐藏、静音的新游戏回放呈现 2,606 个场景帧，包括 Gene 的原版抓技和左摇杆挣脱提示，
并完成 OM305 的原版销毁流程。下一处调用是附着音效 `0x002CBF78`。完整首战及其正常出口仍在开发。

Windows 受控路线播完 EV02 的 28 个镜头后进入 R105，呈现 183 个 R105 场景帧。
下一处调用是附着特效 `0x00306528`。两次实跑的渲染、GPU、后处理和窗口错误均为 0。
合并源码编译 381 个 C 模块，通过 371 项原生检查，本次跳过 18 项需额外工具或设备的检查。

## All 28 R003 EV02 cuts presented on Windows

A hidden, muted Windows run uses the original A38 destination at title
handoff to isolate R003. It presents 2,785 R003 frames across all 28 EV02
cuts. Renderer, GPU, postprocess and window error counts are zero. Original
GameMain State5 selects R105 and reaches the Flag object's retirement at
`0x00312708` in R003. The regular Windows executable also builds. The frozen
native regression suite passes 366 checks across 379 C modules, with 18
device- or tool-dependent checks skipped.

A separate New Game run reaches 1,995 presented R100 scene frames, with
Gene's HP falling from 100 to 91, 81 and 78. The next enemy operation is
`0x00213EA8`. The full combat encounter, player-driven transition into R003,
and loading R105 after EV02 remain in development.

隐藏、静音的 Windows 回放在标题交接时通过原版 A38 目的地进入 R003，呈现 EV02 的
全部 28 个镜头，共 2,785 帧。渲染器、GPU、后处理和窗口错误数均为 0。原版
GameMain State5 选定 R105，停在 R003 的 Flag 对象清理 `0x00312708`。普通 Windows
可执行文件也已编译。冻结版编译 379 个 C 模块，通过 366 项原生检查，本次跳过
18 项需额外设备或工具的检查。

另一轮新游戏回放在 R100 呈现 1,995 个场景帧，Gene 的 HP 从 100 依次降到 91、81、78，
停在下一处敌人行为 `0x00213EA8`。完整首战、由玩家操作进入 R003，以及 EV02 后加载 R105
仍在开发。

## Two-way combat and a controlled R003 transition

A Windows New Game replay presents 1,816 original scene frames. Two Triangle
hits take the first enemy from HP 74 to 50. Enemy attacks take Gene from HP
100 to 91 and then to 81, with the original hit reaction and knockdown visible
in frames 1,797 and 1,812. The next enemy behavior is `0x0023C620`.

A separate packet test supplies the RoomSave and trigger prerequisites, uses
the original Door Continue and room teardown, and completes the first R003
frame. The native regression build passes 365 checks. The Windows route from
the start of the encounter through the door remains under development.

Windows 新游戏回放呈现 1,816 个原版场景帧。两次三角攻击把首名敌人的 HP 从 74 打到 50。
Gene 两次受击后 HP 从 100 降到 91，再降到 81。第 1,797 和 1,812 帧呈现原版受击和击倒。
下一处敌人行为是 `0x0023C620`。

独立测试设置 RoomSave 和触发点前置条件，走完原版 Door Continue 和旧房间清理，完成 R003
首帧。原生回归构建通过 365 项检查。从首战开始到开门的完整 Windows 流程仍在开发。

## Title Load restores and presents R100 on Windows

A hidden, muted Windows run restores slot 3 from a synthetic profile encoded
in the original save format. It completes the card read and checksum, exits
the title Load task, reloads the original player model and motions, and
presents R100 with Gene and the HUD at scene frame 1,634. The run reaches
tick 1,826 and 1,501 scene presents with 1,200,273 world packets. Renderer,
GPU, postprocess and window error counters are all zero. The next original
enemy Move is `0x002147D0`.

A separate New Game run reuses the same executable and presents the original
3-point player hit again. It reaches tick 1,810 and 1,669 scene presents.
The next original enemy scenery reaction is `0x0020B394`. The frozen
source builds 370 C modules and passes 351 native checks.

隐藏、静音的 Windows 实跑从原版格式的合成测试卡恢复 3 号档。原生版完成读档校验和标题
读档任务退出，重载原角色模型及动作，在第 1634 个场景帧呈现 Gene、R100 房间和 HUD。
运行到 tick 1826，共呈现 1501 个场景帧并提交 1200273 个世界绘制包。渲染器、GPU、后处理
及窗口错误均为 0。下一处原版敌人 Move 是 `0x002147D0`。

同一可执行文件的新游戏复跑再次呈现原版出拳及 3 点伤害，运行到 tick 1810 和 1669 个
场景呈现。下一处原版场景碰撞反应是 `0x0020B394`。冻结源码编译 370 个 C 模块，
通过 351 项原生检查。

## First presented player hit in R100

A hidden, muted Windows run uses synthetic gamepad input to approach an
original enemy and start Gene's Square attack. The original hit applies 3
damage to the selected enemy. Frame 1,637 records HP 74 and frame 1,638
records HP 71 and the matching Take event. Both frames reach the window
after the room fade. The run continues to tick 1,784 and scene frame 1,643,
with 1,320,495 world packets and zero renderer, GPU, postprocess or window errors.

The next original call is the OM324 actor destructor at `0x00198CE0`.
Continued combat, room transitions and full save/load remain under development.

隐藏、静音的 Windows 实跑通过合成手柄输入接近原版敌人，并让 Gene 按方块出拳。
第 1637 帧记录敌人 HP 为 74，第 1638 帧记录原版受击事件、3 点伤害和 HP 降到 71。
两帧均在房间淡入完成后呈现。运行继续到 1784 ticks 和第 1643 帧，共提交 1320495 个
世界绘制包，渲染器、GPU、后处理和窗口错误均为 0。

下一处原版调用是 OM324 物件析构 `0x00198CE0`。后续战斗、房间切换和完整存读档仍在开发。

## First visible R100 room frame and native player movement

A hidden, muted Windows run reaches tick 1,744 and presents scene frame
1,603. Synthetic gamepad input follows the original mapping into Gene's
run state. The first movement reaches the window submission at frame 1,599,
under the fade. At frame 1,603 the final displayed composite has visible
room geometry, Gene, nearby enemies and HUD. The original fade is still active.
The run submits 1,243,415 world packets with zero renderer, GPU, postprocess
and window errors.

Two enemy actors execute the original scenery-contact reaction. The next
unfinished call is attached enemy footstep playback at `0x002CBF78`.
Continuous gameplay, player combat, room transitions and save/load remain
under development. The screenshots and original assets remain local.

隐藏、静音的 Windows 运行到 tick 1744，并呈现第 1603 个场景帧。合成摇杆输入经原版
映射进入 Gene 的跑步状态。位移从第 1599 帧提交到窗口，第 1603 帧的最终画面开始显示
房间、Gene、附近敌人和 HUD，淡出仍在进行。共提交 1243415 个世界绘制包，渲染器、
GPU、后处理和窗口错误均为 0。

两名敌人执行了原版场景物件碰撞反应。当前停在敌人的脚步声请求 `0x002CBF78`。
连续操作、玩家战斗、房间切换和存读档仍在开发。截图与原始资源留在本地。

## Complete native R100 opening and return to the room

An immutable Windows build plays all ten original EV01 camera cuts from the
patched ISO. The recovered quit path retires the opening camera and event
actors, then returns to the R100 scene loop. The hidden, muted New Game run
reaches 1,735 ticks, presents 1,594 scene frames and submits 1,224,912 world
packets. Renderer, GPU, postprocess and window error counts are zero.
The matching native suite passes 355 C modules and 349 checks, with muted
audio devices, movie decoding, two ADX sample comparisons and both RNG suites.

The late opening includes the original costume meshes, animation, scene
lighting and attached effects. One EL31 stream keeps the original zero TEX0
write and samples the previous complete frame's GS display-copy texel. Its
texture color is modulated by the vertex color while alpha comes from the vertex.
Final composites at scene frames 1232 and 1238 show the original characters
and camera change. The native model test also checks this sampling path
against independent RGBA and depth calculations.

The run reaches R100 Scenario task registration `0x002C3890` after EV01 cleanup.
It used synthetic menu input. Continuous player control, combat, room
transitions and save/load still need verification.

固定 Windows 构建从补丁 ISO 播完 EV01 的十个原版镜头，清理开场相机与角色后回到
R100 场景循环。隐藏、静音的“新游戏”运行达到 1735 ticks，呈现 1594 个场景帧，
累计提交 1224912 个世界绘制包，渲染器、GPU、后处理和窗口错误均为 0。
对应原生回归通过 355 个 C 模块和 349 项检查，包含真实静音音频设备、片头解码、两组
ADX 逐样本对照和两组随机数验证。

开场后段包含原服装网格、动画、场景灯光及附属特效。EL31 的一条网格保留原始零值
TEX0 写入，从上一完整帧的 GS 显示拷贝取样。纹理 RGB 受顶点颜色调制，透明度
取自顶点。已检查场景帧 1232、1238 的最终画面，可见原角色和镜头变化。原生模型测试
用独立的 RGBA 和深度计算核对了该采样路径。

运行完成 EV01 清理后到达 R100 的 Scenario 任务注册 `0x002C3890`。菜单使用合成
输入，连续操作、战斗、房间切换和存读档仍待验证。

## Native opening through the first camera cut

The immutable source snapshot passes **316 C modules and 340 checks**, including
muted real audio devices, movie decoding and both independent ADX sample
comparisons. Both RNG suites pass against the same native DLL with 20,544 and
20,534 exact comparisons.

The matching native Windows New Game run reaches 632 ticks, completes the
first EV01 camera cut and enters cut1/frame0. It presents 512 scene frames,
including earlier title and room startup frames, and submits 134,036 world
packets. Renderer, GPU, postprocess and window errors are zero. Final composites
at scene408 and scene457 were visually inspected. The original fade reveals the
street and sky, and the effect moves between the captured frames.

Original model-backed effects use the room's existing model/registry owners,
nested emitters and ordered sound/model cleanup. Framebuffer warp validates
the texels consumed by covered, source-dependent fragments. The current camera
reaches actor drawing and attached lighting. Shadow alignment uses its
independent original Up vector.

The next original frontier is Event actor Move `0x002B6930`, state4 in the
second camera cut. Counters through that stop are player1, child141 and
object9654, with 14 active emitters and 102 particles. Physical gameplay input,
later Event cuts, combat, progression, transitions and save/load remain active
work. Captures and resource buffers stay in private local evidence.

固定源码副本通过 **316 个 C 模块和 340 项检查**，包含真实静音音频设备、片头解码及两组
独立 ADX 逐样本对照。同一原生 DLL 的两组随机数验证分别完成 20544 和 20534 次精确比较。

匹配的 Windows 原生“新游戏”运行达到 632 ticks，完成 EV01 第一个镜头，进入第二个
镜头第 0 帧。共提交 512 个场景帧，包含之前的标题和房间启动帧，累计 134036 个世界包。
渲染器、GPU、后处理及窗口错误均为 0。已检查场景帧 408 和 457 的最终合成画面，原版
淡入揭示街道与天空，两次捕获之间可见特效位移。

模型特效共用原房间的模型和注册表，保留嵌套发射器及声音、模型的有序销毁。
画面扭曲按实际覆盖且依赖纹理的像素验证采样，当前活动相机接入绘制和光照，
阴影仍读取其独立 Up 向量。

下一原调用为第二个镜头中的剧情角色更新 `0x002B6930`，状态 4。截至该处累计完成
玩家更新 1 次、附属模型更新 141 次和物件更新 9654 次，活动发射器 14 个、粒子 102 个。
后续镜头、物理输入、战斗、完整流程、场景切换和存读档仍待完成，截图与游戏资源保持本地私有。

## Previous native R100 world layer beneath the opening fade

An immutable source copy passes **288 C modules / 318 checks**, with muted real
audio, movie decoding, full independent ADX comparison and both same-DLL RNG
checks enabled. A matching actual New Game run reaches 490 ticks / R100 Main4.
The first original scene update/render cycle completes and submits 1,858 native
world geometry packets, with renderer/GPU/window errors all zero.

The world surface before UI was read back and visually inspected: Gene, R100's
street/buildings, sky, textures and shadows are present (228,967 nonblack pixels,
31,463 RGB colors at 512x448). The final composed frame is opaque black because
the original opening Fade is visible with RGBA `FF000000`; no visible interactive
window or continuous gameplay is claimed. The prior 369 title UI frames plus
this one R100 cycle give 370 presented scene frames. Image/resource buffers stay
private; public source contains no original game assets.

The next tick stops at original OM304 state1 `0x00188190`, SceneStage13. Counters
include that partial tick: player1 / child2 / OM81, four ambient emitters and
zero ESP slots. The first cycle included all69 cold objects and four runtime
3EB tutorial objects. Native walk/run animation and root displacement, original
ESP update/dispatch/lifetime, unlit material constants, signed-W clipping and
full packed16 XY raster coverage now have focused tests. Physical analog input,
positive effect postpasses, continuing actor/combat states and progression remain
active work; independent numerical profiles are not PS2 hardware traces.

固定源码副本通过 **288 个 C 模块／318 项检查**，含真实静音设备、片头解码、完整 ADX
独立对照和同 DLL 两组随机数验证。匹配运行进入 R100，完成一次原场景更新／绘制，
提交 1858 个世界包；渲染、GPU、窗口错误均为 0。合成前世界层已实际读回并检查，角色、
首关街道建筑、天空、纹理和阴影均已出现。最终帧仍被原开场 `FF000000` 淡入遮罩覆盖。

运行共 490 ticks，370 场景帧包括 369 个标题帧和一个 R100 周期；下一 tick 停在原物件
304 状态1 `0x00188190`。累计玩家／子模型／物件更新为 1／2／81，包含第二 tick 的部分
进度。尚不可玩，未验收连续动画、物理输入、战斗、切换和存读档；图像和游戏数据仍保留
本地私有，不进入公共 Git。原行走／跑步根位移、粒子生命周期、共享材质参数、裁剪和
完整 16 位坐标覆盖已有分项验证，不将这些数值参考称为 PS2 实机逐位证明。

## Previous milestone: SceneStage22 model-hide/reset frontier

An immutable source snapshot passes 270 C modules / 295 checks with hardware-muted
audio, movie decoding and the full independent ADX comparison enabled. The hidden,
muted synthetic New Game run completes 489 ticks and reaches R100/Main state4.
It completes one original player update, one child update and 73 original object
updates: all 69 cold OMS objects and four runtime tutorial objects from 3EB.
The first original FX call 0x30F228 completes and creates four ambient emitters
(bank3; no active ESP slots). Two RNG routines in the same DLL pass 20544 exact
state/float-bit comparisons across 10272 seeds against a restricted model of
the actual instructions.

The next actual frontier is 0x00308BC0 inside model-hide/reset call 0x00307B28,
SceneStage22. The run submits zero world packets. No world scene frame, playable
scene, continuous animation or combat has been verified. Hardware/device and
decoder checks are enabled; exit code 4 remains a normal unfinished frontier.

固定源码快照通过270个C模块／295项检查，启用硬件静音音频、片头解码和完整独立ADX对照。
隐藏、静音的合成“新游戏”运行完成489个tick，进入R100／Main state4。实际完成玩家更新1次、
子模型更新1次和原物件更新73次：包括全部69个冷启动OMS物件及来自3EB的4个运行时教程物件。
首个原始FX调用0x30F228完成，并创建4个环境发射器（bank3；ESP 活动槽为 0）。同一DLL中的两个
RNG函数对10272个种子完成20544次状态／浮点位精确比较，依据实际指令的受限模型验证。

下一实际边界为SceneStage22中模型隐藏／重置调用0x00307B28内的0x00308BC0。运行提交的世界
绘制包为0；尚未验证世界场景首帧、可玩场景、连续动画或战斗。已启用硬件／设备和解码器检查；
退出码4仍表示正常停在未完成边界。

## Previous milestone 67: complete first player and child updates

The immutable source copy passes 254 C modules / 273 checks, including real
muted audio, movie decoding and the full independent ADX comparison. Its
matching Windows run completes one original player108AB0 update and one
child100530 update. The actual counters show all child force, angle, distance
and finish stages completed. The next unresolved descriptor is the first
door's Move method `0x00186928` (handle159).

This connects the original motion/blend, interaction, solid/wall/floor collision,
ground pose, hierarchy/IK, opacity, position history and Save/Heat updates.
The child uses the same parent parts and persistent spring/template owners.
A real one-ULP acos input exposed an EE COP1 SQRT difference; its explicit
numeric reference follows the original operation, with no input clamp or
PS2 hardware-equivalence claim.

The run still submits zero world packets and stops during MoveObj. It is not
a complete scene frame, continuous animation, combat or a human playtest.
Focused attached-sound tests additionally verify real muted random-pitch ADPCM
voices; complete in-game audio remains unfinished.

固定源码副本通过 254 个 C 模块／273 项检查，含真实静音音频、片头解码和完整 ADX
独立对照。匹配的 Windows 程序实际完成玩家与附属子模型各一次完整更新，弹性骨骼
各阶段均完成；下一处为首扇门 Move `0x00186928`。世界绘制包仍为 0，尚无完整场景
首帧、连续动画或玩法验收。数值参考遵循原 CPU 运算语义，不以夹住输入掩盖差异，
也不声称 PS2 实机位精确。原声音、战斗、存读档和完整流程仍需继续恢复。

## Previous milestone: player first-update motion

An immutable source copy passes 221 C modules / 237 checks, including muted
hardware audio, the movie codec and the full independent ADX comparison. Its
matching Windows QA executes 489 updates: 6 MC, 90 movie and 369 title/menu
frames. Main state4 now completes original NearCheck, world lighting and
positive HitArea sorting, actor filtering, line-of-sight and hit publication.
It then enters the actual player Move method, selects idle motion, binds the
original 10-frame blend and samples its first pose. The next unresolved call
is idle input/interaction `0x00123938`.

Independent motion tests exercise 12 ticks and 32 original PL00 parts, actual
alternate-idle SEQ timing, old-sequence release and late-error resumption. This
is not continuous in-game animation or a human playtest. World packets remain
zero, so the original 3D scene, complete player frame and gameplay are pending.
Enemy initialization and effects work are being verified separately and are
not included in this integrated execution claim.

Self-built evidence tools check instruction bytes against the user's actual
ELF, classify direct calls/imports and summarize static memory operands. The
Ghidra exporter now records instruction limits and truncation explicitly.
See [tool documentation](EVIDENCE_TOOLS.md); raw reports stay private.

固定源码副本通过 221 个 C 模块／237 项检查，含真实静音音频设备、片头解码和完整
独立 ADX 对照。匹配的 Windows 验收完成 489 次更新：6 帧存储卡、90 帧片头和
369 帧标题／菜单。Main state4 已完成 NearCheck、光照和正碰撞排序／对象筛选／
视线／命中发布，真正进入玩家 Move，执行原待机选择、10 帧过渡绑定及首次姿态采样。
下一调用为输入／交互 `0x00123938`。世界绘制包仍为 0，没有完整首帧或可玩场景。
独立动作测试覆盖 32 个部件、12 次更新和失败续接，不能替代整合动画验收。自制工具
核对实际指令、调用／导入及访存操作；大函数截断会明确标出，原始报告不公开。

## Previous milestone: R100 Init and first update entry

An immutable source copy passes 212 C modules / 228 checks with muted hardware,
codec and the full independent ADX comparison. Its matching Windows QA completes
489 updates: 6 MC, 90 movie and 369 title/menu frames. Original R100 Init now
finishes, including all69 OMS objects and four real runtime tutorial objects;
Main state4 enters its first update and stops at NearCheck ray `0x00131E10`.
Roof/intro Scenario tasks are registered but have not been visited yet.

The native input sample now supplies original port0 readiness from the keyboard
adapter; losing focus releases keys without unplugging it. Collision dispatch,
dynamic boxes and shared static/dynamic ray queries pass real-resource tests.
Original room music selection independently reaches real muted PCM consumption;
it has not yet started in this bounded Windows run. No world packet is submitted,
so no original 3D frame or gameplay is claimed. Later updates, Event/actor logic,
continuous animation, combat and save/load remain unfinished.

固定源码副本通过212个C模块／228项检查；匹配的Windows程序完成489次更新，显示
6帧存储卡、90帧片头和369帧标题／菜单。R100初始化及69个OMS／4个教程物件完成，
Main state4首次进入更新，停在NearCheck射线入口0x00131E10；Scenario任务已注册，
尚未遍历。键盘适配器写入原输入连接状态；失焦与断开分开处理。碰撞／混合射线和
首关BGM正分支已分别测试，不能当成整合画面或玩法验收。世界绘制包仍为0。

## Previous milestone: original player and first-room objects

An immutable source copy passes 196 C modules / 207 checks with muted hardware,
codec and full independent ADX verification. Matching hidden Windows QA executes
the original Title/New Game transition into R100/Main3: 487 updates, 6 MC,
90 movie and 368 title/menu frames. All 69 original OMS object initializers
complete after 156 static constructors, full player/child construction, initial
motion sampling, terrain IK, matrix recovery, spawn and camera binding.

The next actual call is the R100 roof task at `r100.rel+0x2F30`. No world packet
is submitted, so there is still no original 3D game frame or playable game.
Separate palette/geometry tests transform 9573 original vertices with canonical
part matrices; this does not establish lighting, clipping or a rendered frame.
Collision dispatch and unequal cylinder argument regressions now inspect the
actual ELF call table. Positive queries outside the recovered domain stop.
Numerical reference profiles and modeled checks are not PS2 hardware captures.

固定源码副本通过 196 个 C 模块／207 项检查；匹配的隐藏静音 Windows 程序完成
487 次更新，显示 6 帧存储卡、90 帧片头和 368 帧标题／菜单。实际运行完成玩家及
子模型、初始动作采样、地面 IK、矩阵回写、出生／摄像机绑定，以及 156 个静态对象
和全部 69 个 OMS 物件初始化。下一边界为屋顶任务 `r100.rel+0x2F30`。
世界绘制包仍为 0，尚无首关 3D 画面；独立骨骼矩阵／几何检查不能代替实际绘制。

## Previous milestone: integrated original title scene

An immutable source copy passes 105 C modules and 111 checks, including muted
device/codec execution and the full independent ADX comparison. Its matching
Windows QA binary completes 600 updates: 6 MC frames, all90 Clover frames,
then481 original title scene frames with no unresolved consumer. A captured
frame shows GOD HAND / PRESS START. Original timers advance the logos; title
input is not injected in this bounded acceptance run.

The actual OT traversal now orders logical banks, depth buckets and LIFO packet
groups. Text stays one packet group; each numeric digit is separate. Completed
pixels are presented on the following update, before borrowed resources expire.
Canonical cameras, display state, object registries, scene updates and HUD
consumers share their owners. Explicit zero-memory and binary32 reference
policies remain separate from PS2 hardware validation.

A separate New Game QA reaches the difficulty menu and then the actual bank2
sound boundary2CB8A0. State5/SystemMenu/TitleEnd and sound release are covered by
bounded original-owner tests; the integrated first world scene is still pending.
No original combat, player animation, full progression or save/load is claimed.

当前固定源码副本通过105个C模块/111项检查；匹配的Windows程序完成600次更新，
显示6帧存储卡界面、90帧片头和481帧原标题场景。已捕获PRESS START画面。
另一“新游戏”验证到达难度菜单后停在真实bank2音效入口；第一关和可玩玩法仍未完成。
以下条目保留历史节点，最新范围以本节及progress.json为准。

## Milestone 1: original input and native foundation

- Indexed the user's patched NTSC-U disc: 1445 resources and 81 dynamic modules.
- Implemented native C read-only original-disc access and verified an actual
  room resource byte-for-byte without bulk extraction.
- Recovered two RNG functions, one boot dependency slice and six small room
  functions into native C, with explicit original addresses and provenance.
- Built native x86-64 code and passed RNG, boot, resource, room and C++ linkage
  checks. No missing platform operation silently returns success.
- Compared two RNG routines against a restricted model executing instructions
  read from the actual ELF: 10272 seeds, 20544 exact state/float-bit comparisons.
  This is modeled evidence, not PS2 hardware validation.

## Work still required

Complete the original frame loop, title/scene and model/animation consumers,
remaining audio/input/save services, then verify original combat, transitions
and progression. Native startup, MC and Movie0 integration are described below.
The current room slice covers its small allocation/init/move behavior only; it
does not render or enter a playable room.

The upstream project's PS2 matching percentage is not our Windows-port
completion percentage. The patched boot ELF differs from its retail target;
all claims must remain tied to the actual input and verification scope.

## Milestone 2: lifecycle and real host memory

- Recovered r207's three remaining lifecycle routines from its actual zero-count
  constructor table and empty destructor list. This exact module has no observed
  nonempty constructor/destructor sequence; no general CRT was invented.
- Added real native aligned allocation, bounded payload capacity, ownership and
  explicit error handling. The room initialization test allocates/writes/releases
  actual host memory. This does not claim complete original cHeap behavior.
- Recovered three task-manager functions: slot selection, attribute inheritance
  and filtered visitation, including changes to flags/count during traversal.
  This milestone did not yet connect thread step/start/wait/kill.
- Build evidence fingerprints the actual inputs; progress export rejects changed
  sources or a stale DLL differential result instead of reusing old pass labels.

## Milestone 3: native startup-task integration

- Real Windows fibers implement the observed serial task start/sleep/exit
  handshake. Unsupported EE kernel behavior remains explicit.
- DVD jobs read actual sectors into owned aligned allocations, including real
  sector padding. Priority selection, queue-pressure drain and the unconditional
  extra WaitFrame sleep are recovered from the actual executable.
- Recovered task `0x0030D358` runs with real native sound-bank, DVD, font, menu
  and ID adapters. An integration run reaches the next task request after five
  scheduler ticks; these are not timed video frames.
- Native sound startup owns program/sample tables and indexes actual external
  AFS directories, including BGM0. It does not synthesize RPC acknowledgments,
  execute voices or produce audio output.
- Default next entry `0x002AE8A8` is the memory-card boot task. A literal `jal 0`
  inside it is resolved by SNR2 relocation to `mcport.rel`'s `Main__7cMcBoot`;
  treating it as a no-op would skip original behavior. The host reports an
  explicit frontier instead of installing an empty task.
- Original texture RGBA passes native decoding and RTX offscreen upload/readback.
  GPU asset QA does not establish game rendering or gameplay.
- Restricted original font packets are decoded through CT32 upload storage to
  PSMT4 sampling. The original code's odd/even glyph CLUT selection is preserved;
  native glyph RGBA is distinct from final screen-space drawing and blending.
- The later `0x0030D5C8` loader separately passes real core, room-jump,41-object
  table and all eight player-costume read checks. The table is independently
  checked against the actual ELF; this is not full GameMain execution.
- Native memory-card queries and recovered slot/file checks run against an
  actual host profile directory. Localized/fallback idsavecore loads bind slot11
  without replacing slot1. Full MC Main still needs IDBase/UI and save semantics.

## Earlier local continuation: original GameMain case0

- The alternate original flags branch now registers the recovered GameMain and
  asset-loader tasks. Real no-draw gates and all eight case0 subsystem
  initializers run; the loader finishes concurrently before the host reports
  the next unavailable state1 handler (`0x002A5BB8`). This is a developer branch
  execution slice, not the default complete game startup.
- Original CoreSave system/game initialization preserves fields according to
  the actual writes. Enemy/object pool bounds, linked-head reset and the
  separate624-word random generator are explicitly recovered and tested.
- Actual67-entry MC IDBase initialization, typed pools, parent linking/reset
  and the packed-message consumer pass original-resource tests separately.

原 GameMain 的case0与并行资源任务已能在开发宿主中真实执行，接下来停在case1。
默认存档启动路径已连接真实模块核验、图标分配、67个ID初始化、packed环境和
初始DispInit，停在模块Control循环；仍未到达可玩场景。原T32存档素材已解码，
ID的实际移动、颜色动画、绘制顺序和受限纹理quad也已分别验证；完整窗口绘制待接。

The development host begins at the recovered startup task. Earlier boot
initialization, the complete main loop and the actual next tasks are still
required. No playable scene or controls have been demonstrated.

## Milestone 4: native Windows MC, movie and Main continuation

- A single hidden native HWND/D3D11 run presents six actual MC interface frames,
  executes normal MC cleanup and same-slot tail restart, then presents all90
  Clover movie frames. Real videoEOF and audioDONE complete before continuation.
- The run uses an explicit synthetic digital input fixture, through the original
  ELF table. It is not a human input/playability claim. QA output is muted while
  the decoder/device queues and completion tracking actually run.
- Original GameMain setup advances through states0/1/2 into3, using canonical
  save, camera, HUD, room and task owners. Actual r020 title-room resources and
  RHT-based pools load. The precise next frontier is main ELF002BE708, native
  room overlay binding; no title scene or combat is claimed.
- The MC GPU consumers preserve actual draw order, original palette, font
  nearest sampling and separate T32/TIM2 four-bit bilinear sprite math. Real
  cursor and window pixels match independent CPU equations. Reusing the common
  renderer preserves the initial MC frame's byte hash.
- All55 C modules and56 checks pass with hardware/codec opt-ins enabled. An
  independent clean staged-source foundation snapshot also passes55/56. Separate
  Windows targets rebuild every C module and fingerprint all consumed sources.
- The normal native target accepts actual window/device input. Synthetic keys
  exist only in the separately compiled startup-QA target. Unknown consumers
  remain explicit frontiers. Earlier boot and complete game frame timing remain
  unverified; the executable is not yet a playable game.

## 中文进展摘要

同一个 Windows 原生程序已串联原存储卡可见界面、正常退出、Clover 片头和主游戏初始化，
真实加载标题房间资源后停在002BE708模块绑定。隐藏静音验收显示6帧存档界面和90帧片头，
使用明确标注的合成按键；视频EOF及音频设备DONE均实际完成。55个C模块通过56项检查。
完整主循环、可玩场景、模型/动画、战斗和存档读写仍未完成，不以此宣称玩家实测或移植完成。
当前测试和限制以 [progress.json](progress.json) 为准。

## Local continuation: original scene setup and outer-frame leaves

The same hidden native startup now reaches002D6F40. It actually loads and
version-binds R020's module identity, performs the preceding Scenario leaf,
commits the real room SE bank, initializes collision records, effect resources
and room filter presets. R020's exported Init/Move have not been claimed as
executed.64 C modules/66 checks pass; Windows QA still presents6 MC/90 movie
frames before the precise new frontier.

Known outer-loop order now places Movie update before tasks and Fade after
tasks, ahead of DVD/audio. Recovered frame policy preserves the separate FPS
and mode bytes. The observed boot seed and two-word MT advance share the actual
GameInit MT owner. The finite conversions pass20534 comparisons across10267
supplied MT words against their actual restricted instructions. This reference
is independent of host rounding and remains distinct from hardware/full-boot
validation. New Fade GPU primitives are available; unknown frame surfaces remain
explicitly unsupported.


## Local continuation: scene setup, native ADX and direct title UI

84 C modules pass85 checks with device/codec/reference opt-ins. Hidden Windows
startup reaches002BF8F8 after native world-light defaults, model-packet reset,
Cockpit room reset, collision/table setup and the original title-player
constructor. Earlier boot, the rest of case3 and complete state4 remain pending.

Native encrypted ADX decoding matches all6369200 stereo sampleframes against an
independent vgmstream output. Bounded native streaming passes real muted device
consumption, pause, loop, seek, stop and EOF checks. Original BGM request Set,
Start and Stop execute supported actual paths; unsupported paths remain explicit.
The original logo SFX uses its real bank/program/sample and device lifetime.

A separate direct R020 Init/Move GPU fixture renders the original warning
screen using its actual IDD. It has an explicit512x448 black reference clear;
it does not bypass missing scene operations in production, establish final OT
order, or demonstrate a playable game. The earlier MC first-frame hash remains
unchanged after reusing the renderer and adding the rotated polygon backend.

本地检查点：84个C模块通过85项检查，隐藏Windows主流程到达002BF8F8。原加密ADX
逐样本验证和真实静音设备队列通过；原标题Init/Move的独立GPU验证已画出警告首屏。
完整case3/state4、最终绘制顺序、摄像机、模型/动画、玩法和存档仍需继续，不宣称可玩。

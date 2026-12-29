# Ordinary Windows keyboard verification / 普通键盘验证

### Quiet window runs / 静音窗口测试

A private desktop isolates keyboard focus. Its audio can still reach the
same speakers. Mute the application before startup. For explicit arguments
pass `--muted`. For a zero-argument Windows build with support verified
against its source and executable, set `GODHAND_TEST_MUTED=1` in the
child environment only. Preserve the one-element command line, record the
environment and check the program's final `muted` value. Use the explicit
flag for older builds. Keep the 10% per-process gain check independent.
Use `tools/export-ordinary-input-tape.py --require-muted` with the usual
process and destination paths. The tool checks both reports before writing.
Never change the device master gain or other sessions. A silent run can
verify input and scene transitions. It cannot establish audible output or
replace the separate unmuted save/reload check.

独立桌面只隔离输入。自动测试启动前就要静音。带参数时使用 `--muted`，
零参数启动前先核对构建版本，只在支持该功能的测试子进程中设置
`GODHAND_TEST_MUTED=1`。保留真实命令行和环境记录，检查退出报告中的
`muted`。静音测试可验证键盘和场景切换，不能替代有声测试。保留独立的
进程音量回读，不调整系统或其他应用的音量。导出零参数测试记录时给
`tools/export-ordinary-input-tape.py` 加上 `--require-muted`，同时核对启动
设置、进程记录和退出报告。

When the window boots from an existing save, compare the pre-run and post-run
card inventory. Clone the matching card into a fresh replay directory, then
verify both copies after the run. Replay the same physical inputs, window focus
and controller connection state from the first tick. A title-to-room load may
publish its destination before the card UI closes. To identify a bounded audio
wait, use the observed transition to teardown after that UI finishes and confirm
the actual finite sources drain without an engine tick advancing. Check the
whole prefix against a window-paced run before using this shortcut again.

### Retry timing / 重试时序

When a fast replay first differs during room teardown, compare the sound
exit polls at the same tick. A muted device can still have a queued voice.
If the reference has already drained it, rerun the same build and input
at window cadence over the lead-in to that poll. Record the interval and
compare every state and actor again. Preserve the failed run. Do not force
the device-ready flag or discard the mismatching updates.

For one R104 retry, a live voice extended the wait by 12 ticks. Setting
`GODHAND_QA_CPU_WINDOW_CADENCE_FROM_TICK=4034` and
`GODHAND_QA_CPU_WINDOW_CADENCE_THROUGH_TICK=4275` on the CPU test process
restored the recorded transition and all 4,578 updates. Derive the interval
from each recording and check the result.

快速回放在房间退出时首次出现差异，可以先对照同一帧的音频等待记录。
静音时音频队列仍会运行。若原记录中声音已结束而回放仍在等，用同一构建、
同一输入，只在退出前一段恢复窗口运行节奏。保留初次差异，重新逐帧比对。
不要强制设置设备就绪标志。上面的帧号只适用于该条记录。

For a rendered scene, retain the request and the actual swapchain readback.
Use the two adjacent input-trace rows around the capture marker to identify
the room and state. Input tick, scene presentation count and swapchain serial
can all differ.

When confirming a menu item, an accepted key can change the menu subphase on
that same tick. Match the pressed edge to the pending action before branching
on the post-tick menu state. Keep the first acknowledgment of each posted
action so that a later press of the same key has its own receipt. Replay the
captured input/state rows through the keyboard driver offline before spending
another full window run on a missing menu acknowledgment.

Use `scripts/win32_keyboard.py` to send timed key presses or schedule them
from a state reported by the ordinary application. Use
`HiddenWindowKeyboard.replay(events, started_at)` for a timed recording.
Use `AnchorKeyboard` and `post_state_plan` for a sequence triggered by game
state. Both use the same window ownership checks.

```python
from win32_keyboard import AnchorKeyboard

planner = AnchorKeyboard(plan)
for row in ordinary_native_snapshots:
    # The existing driver handles its real title/card menus before the anchor.
    actions = verified_owned_keyboard.post_state_plan(planner, row)
    record_posted_edges(row["tick"], actions)
    if planner.complete:
        break
planner.finish()  # Reject absent anchors or truncated full-plan traces.
```

This plan holds W (virtual key 87) after the player becomes ready.

```json
{
  "anchor": {"room": 258, "game_state": 4, "player.ready": 1, "player.updates": 0},
  "end_offset": 100,
  "events": [{"offset": 9, "keys": [87]}, {"offset": 90, "keys": []}]
}
```

The first snapshot with all expected values and types sets the anchor.
Use dots for nested fields. An integer field expecting 1 requires an integer.
Each event describes every key that should be held. Offset 1 sends keys
immediately after the anchor for the next update. Use strictly increasing
offsets below `end_offset`. At the end, the driver releases any held keys.
The planner checks that every intervening tick arrived exactly once.

Each send checks the process ID, window handle and class. The driver handles
the title and card menus, process cleanup and input errors. For a run that
ends at a room transition, record the transition as the stopping condition.

To check which inputs reached the game, compare the requested key edges
against the application's recorded buttons and axes. Verify partial analog
magnitudes with a device or recording that can produce them. Keep the
executable hash, a fresh copy of the starting save, input plan, actual game
trace and exit status. Verify the resulting movement or menu selection
separately.

在普通 Windows 主程序测试中，先匹配房间、玩家状态和更新次数，再从该帧起发送按键。
每次发送都校验目标进程和窗口。逐帧核对主程序实际读到的按键、摇杆和对应的游戏状态变化。
换房时若提前结束，记录停止条件和最后一帧。保存可执行文件哈希、初始存档副本、输入计划、
运行记录和退出状态，以便重跑。

Run the planner tests on a machine without a graphics device.

```text
python -B -m unittest tests.tools.test_win32_keyboard.StateAnchorKeyboard
```

## Offline ordinary-run acceptance / 普通单次运行离线验收

Reuse the existing checker after the process has ended; it never launches or
installs an executable and does not read the disc:

```text
python -B tools/check-ordinary-save-reload.py check-run --process CASE/trial/process.json --receipt CASE/main-build/native/receipt.json --profile CASE/portable/saves/slot0 --expected-close-tick 1867 --output FRESH.json
```

It binds the successful non-QA native build, archived EXE and actual logs;
checks continuous nonsynthetic input, owned-window key edges and the explicit
normal-close tick; and compares portable save contents before/after/on disk.
Creating an empty directory for a formerly absent card is recorded separately.
Existing overwrite/reload validation remains unchanged.

For an exact received-input comparison, add `--reference OLD/trial/process.json`.
The default compares from tick1. An explicit `--reference-from-tick 1726`
compares that inclusive window through the close tick, without shifting or
aligning either trace. The result still reports the first input difference
anywhere, including menu polling before the selected window. Identical posted
messages alone do not prove identical input polling ticks.

`--preservation FILE` additionally checks every explicit user-save root from
the existing preservation receipt format: `user_saves_before` maps absolute
root paths to `{"existed": true, "files": {"relative/path": "SHA256"}}`.
Empty/absent roots are supported; links/reparse points and disk changes are
rejected. Without this option, the result makes no user-save protection claim.
All receipts are trusted unsigned local evidence, not physical-HID or pixel
proof. No gameplay result is inferred from a successful host check.

普通单次运行复用已有工具的 `check-run`，不新建启动器。必须显式提供原定关闭节拍；
空卡新增空目录会单列记录，不冒充存档文件变化。可选参考录制只核对明确的相同节拍窗口，
保留窗口之前的首个实际输入差异；不会自动平移或用相同发键代替相同读入。
只有提供用户存档保护快照，才声称这些明确目录的存在状态和文件哈希未变。

The optional test-process environment key `GODHAND_TEST_VOLUME_PERCENT=10` is
compatible with host acceptance; it does not relax the unmuted/nonsynthetic
checks or permit QA injection. Only actual stderr `NATIVE_TEST_SESSION_VOLUME`
records with `status=applied`, the same PID, backend `xaudio2`/`adx`/`movie`,
complete session readback counts and actual gains near0.1
prove the setting. Windows session mute state is reported separately as
`unmuted`, `mixed` or `all-muted`: preserving an existing mute is not a gain
protection failure. Add `--require-unmuted-session` only for separate sound
acceptance requiring at least one actual unmuted session readback; this still
does not prove physical audibility, initial mute history or the endpoint's mute state. The ordinary
program's `muted=true` remains rejected. `status=error` or inconsistent readbacks fail. Missing
records in old logs are `not-recorded`, even if an environment request exists;
the checker never reports an unmeasured session gain. The existing save/reload
result includes the same volume facts for both processes.

测试进程的10%音量只认真实会话回读，不把环境请求当作生效证明；旧日志无回读行时
标为 `not-recorded`，其余退出、输入、存档检查照常进行。Windows原有会话静音必须保持，
其增益回读10%仍为成功；会话静音状态与程序 `--muted` 分开验收。

Offline volume-parser self-test (no game or audio is started):

```text
python -B -m unittest tests.tools.test_check_ordinary_save_reload.OrdinarySingleRunTests.test_test_volume_requires_actual_readback_not_an_environment_claim -v
```

The mixed/all-muted protocol fixture is also offline:

```text
python -B -m unittest tests.tools.test_check_ordinary_save_reload.OrdinarySingleRunTests.test_actual_readback_distinguishes_windows_mute_from_app_muted -v
```


## Pending input receipts across UI transitions

`AnchorKeyboard` plans and posts key messages; it does not prove they were
received. `PendingInputAction(posted_tick, mask, selection_before=...)` is an
independent read-only observer in the same helper. Supply the trace's actual
input mask (not a virtual-key code unless that trace uses those codes).

For every trace row, call the action's `observe(tick, pressed, released,
eligible=..., selection=...)` **before** branching on the current menu state.
Eligibility should describe the action's broad owning context. Do not gate the
observation on the pre-action subphase: the very row carrying the received edge
may already show the new subphase. After the strictly later actual pressed edge,
the helper preserves first `received_tick`, `released_tick` and optional
`selection_changed_tick`/`selection_after`. Releases remain observable when the
UI changed context. Repeated identical observations are idempotent; conflicting
or decreasing ticks fail. A post, missing edge, or unrelated context supplies no
receipt. Returned dictionaries are copies.

This helper does not select menus, retry inputs, schedule key releases, certify
that a screen was drawn, or turn an absent input into success. The driver still
owns keyup scheduling, timeouts, process/window ownership checks, and requiring
all action receipts before progressing. Omit selection arguments for actions
that do not change a selection. Existing planner/poster interfaces are unchanged.

Offline helper tests (no window or device):

```text
python -B -m unittest discover -s tests/tools -p test_pending_input_action.py
```


### Ordinary backbuffer check-run opt-in

For an ordinary run with the diagnostic capture enabled, add
`--capture-dir CAPTURE_DIR` to the existing `check-run` command. The process
receipt's capture environment, request token (LF or CRLF), exact metadata,
original RGBA dimensions/byte count/hash and one successful native capture log
must agree. The capture must be bracketed by consecutive actual input snapshots
after the driver's final observation. Only the existing swapchain-before-Present
source is accepted; this is not a desktop scanout or screenshot-content claim.

This explicit mode also accepts precisely the known two startup lines
`GAME INITIALIZE START` and `GAME START`, in that order, before the unique
terminal JSON object, or the older pure JSON stdout. Unknown text, duplicate
terminal objects and truncated output fail. Without this option the old pure
JSON/identical driver-and-terminal-tick contract is unchanged.

`--expected-close-tick` remains the driver-observed owned close tick, not an
adjusted terminal tick. Capture mode permits at most one additional actual
neutral input/state snapshot before terminal exit. Its entire original row is
retained in `capture_tail`, and it must contain no held/pressed/released input,
nonzero axes or port-state change. No extra posted action or received-input
match is inferred. An optional reference compares the driver-observed prefix;
its tail is preserved separately rather than treated as matched input.

The ordinary process, successful non-QA build, zero-argument invocation,
owned-window key timeline/normal close, volume readbacks, unchanged profile and
explicit user-profile preservation checks still apply. Captures do not imply a
particular gameplay outcome or all-frame image equivalence.

### Testing knockdowns and escapes / 击倒与脱身测试

Replay a single press and release against the same starting save. Delay
the press in a second run so a different animation frame or facing can
take effect. Record HP changes by source, the last airborne frame, the
landing, the get-up and the actor's next chosen action. A successful
landing can still leave the opposite facing unable to turn or attack.

Use the original random generator in the unit test. Find seeds just
below and at each threshold after all earlier draws. Compare the final
generator state, HP, cooldown and action. A separate diagnostic build
can force the rare outcome for an integration run. Keep its executable
hash and results separate. Run the normal build again against unchanged
input, including one previously verified route.

For delayed effects and sounds, check the original creator at emission.
Keep the creator handle, serial and resource generation for subsequent
updates. Check a queued effect after the actor has switched animations
and reject the same slot after it has been recycled.

同一个起点测两次点按，第二次错开几帧。按伤害来源分别核对血量，跟到
敌人起身后的下一次转身或攻击。用原随机数发生器选取刚好命中和刚好
落空的种子，核对抽数、血量、冷却和动作。诊断版可以强制触发罕见分支，
单独记录程序哈希和结果，正式版再用原输入跑一遍。特效和声音在创建时
核对来源，换动作后仍应继续，槽位回收后要拒绝旧引用。

### Testing a pause menu during play / 战斗中的暂停菜单测试

Send Start through the normal input device. Record the fade, resource
requests, initialization, first menu update, first visible draw, input
and return to play separately. A fully opaque fade can hide a missing
draw or a failed load.

When an original blocking read becomes asynchronous, suspend the caller
at that read. Let the outer scene advance the fade and pump I/O once.
Poll twice without pumping, cancel each read in a separate run, then
verify that a normal run still works. Check the job ID, backing bytes,
runtime owner and heap use. Ensure a retry cannot move a gauge twice,
spend another random draw or replace a live resource. Keep native
pointers outside 32-bit game fields. Check the real menu IDs and reject
a shared fallback before editing any entry.

用正常输入按 Start，分别记录淡出、资源读取、初始化、首次更新、首次绘制、
输入和返回游戏。全黑时也可能已经完成淡出，但菜单尚未显示。
把原来的阻塞读取接成异步时，外层每帧只推进一次淡出和读取。暂停推进后
连续轮询两次，再分别在每个读取点取消，最后检查正常加载。核对任务编号、
资源归属和堆用量，防止重入时重复偏移界面、消耗随机数或替换有效资源。
原生指针单独存放，修改界面元素前先排除共用的后备条目。

### Recover the rule behind repeat failures / 同类问题先还原规则

When the same hit fails on another spawn, compare the original dispatch
and the retained inputs before changing the admission test. A spawn index
can check identity against a live registry slot. It need not select the
damage algorithm. Match the issued animation and sequence through the
original resource table, including alternate sequences. Validate the
current source, receiver, ownership and the recorded payment separately.
At each later call, use what the game retained. The selected skill, action
and lifetime of the original hit area may have changed.

Share the owner check between the impact producer and audio consumer.
Keep different rules for equipment, reflected damage, refunds and actual
room scripts when the original branches on them. Exercise a whole action
family through one test, with corrupt bindings and stale HP as negative
controls. Compare existing replays and a new route that used to fail.
When inspecting a diff, look at newly added literal room and spawn checks
and locate the corresponding branch in the game before keeping one.

同一招换个敌人又停住时，先查原版到底按什么分派。出场编号可以核对对象身份，
伤害计算则按原版使用的动作、资源和命中信息分派。动作和序列要成对查询，
保留同一动作的不同序列。把命中来源、接收者和已扣血量分开校验，后续音效
与受击动作共用同一份依据。装备、格挡退款和关卡脚本有独立规则时分别处理。
测试按整组动作生成，另测失效对象、错配序列和错误血量。检查新增的房间号和
出场编号条件，确认原版在对应位置确实依赖这些值。

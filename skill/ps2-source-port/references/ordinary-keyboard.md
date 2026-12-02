# Ordinary Windows keyboard verification / 普通键盘验证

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

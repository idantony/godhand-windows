# Replaying ordinary Windows input

Start automated Windows tests with `GODHAND_TEST_MUTED=1` in the child
environment only. Use a build that supports this option for a zero-argument
launch. Verify the recorded request, driver and terminal report together
when exporting the input.

```powershell
python -B tools/export-ordinary-input-tape.py `
  --process E:/case/read/process.json --destination E:/case/export --require-muted
```

This check runs after recording. It cannot mute a running process. Historical
recordings without the setting can still be exported without `--require-muted`.
A successful silent run verifies the recorded input and provides no evidence
about audible playback.

Then run one CPU check.

```powershell
python -B tools/replay-ordinary-input-cpu.py `
  --reference E:/case/export `
  --cpu-receipt E:/case/cpu/startup-cpu-qa/receipt.json `
  --main-receipt E:/case/main/native/receipt.json `
  --snapshot E:/case/source/analysis/source-snapshot.json `
  --iso 'E:/godhand_windows/God Hand (USA)(Uncensor Patch v1.0).iso' `
  --ffmpeg E:/godhand_windows/.tools/ffmpeg-9.0.2-essentials_build/bin/ffmpeg.exe `
  --destination E:/case/cpu-parity --window-cadence
```

For combat checks, add `--observe-enemies FIRST_TICK LAST_TICK` to the same
command. The range is inclusive and starts at 1. Choose a short window
around the fight to keep logs small. For example, the R104 retry recording
used `--finite-title-audio-from-window --observe-enemies 2561 3565` in
place of `--window-cadence`. The title option waits for real audio to finish
at the recorded transition.

The replay writes the range to `launch.json` and checks the CPU roster after
each requested update. See `enemy_observation` in `verification.json` for the
observed range, completeness and counts. Read `NATIVE_ENEMY_STATE` in
`stderr.log` for HP, pose and position. Track actors by room epoch and handle
so a reload cannot be mistaken for a heal. The ordinary window supplies
the input and state comparison. Enemy samples come from the CPU run only.
Missing or inconsistent rosters invalidate the run even when the compared
inputs and states agree. Without this option the CPU skips roster logging.

The reference directory must contain `source.json`, `input.txt`,
`window-port.txt`, and `comparison-reference.log`. Its original process receipt,
ordinary EXE, stdout and stderr must still exist and match their recorded hashes.
The tool re-derives every export file from those logs. Old exports without real
window-port data are rejected. Both archived build receipts, reports and EXEs
must be successful and match the same frozen source manifest. The ordinary
process EXE hash must match the main receipt.

Resource selection mirrors `native_launch_paths.h`: first the executable's
canonical directory with exactly one top-level ISO and a nonempty `ffmpeg.exe`,
otherwise only the exact `.work/builds/main/build/windows-native` project layout
with one root ISO and one `.tools/ffmpeg-*/bin/ffmpeg.exe`. The recorded
`resource_root` must identify the selected root. Ambiguous or missing candidates
are rejected. CPU ISO/decoder parameters must identify the same files, or both
files must have independently equal SHA-256 content. `resource_binding` records
the layout, selected paths, resolved targets and identity/equality method.
Both sides are pinned during execution and resource selection is checked again
at exit. File links use standard strict path resolution.

For an initially absent card, the CPU child uses `--raw-new-game-tape` with the
private empty slot that the ordinary launcher would create. For a populated card,
the runner checks the window's before/after file hashes against its resolved
`saves/slot0` directory and copies it into the replay directory. It runs
`--raw-window-tape` against that copy with the recorded focus and connection
changes. It rechecks both inventories after execution. Linked card entries,
changed files and a replaced replay directory fail validation. Keep an ordinary
recording that writes its card for a separate save-operation check.

Movie0 timing and sound-exit waits come only
from this ordinary stderr. Other inherited QA/test settings are removed, and
test-process volume protection is set to10%; the CPU QA sink remains silent.
With `--window-cadence`, the child must confirm30000/1001 pacing and elapsed time.
`QA_WINDOW_PORT_TAPE` must occur exactly once, report the actual consumed sample
count, and match the number of focus/connection transitions from initial(1,1).
Sound waits require complete consumption and equal counts, including at exit.

`comparison.json` compares every raw/state field starting at tick1, including
RNG, scene, and input. No fields or starting ticks are ignored.
`verification.json` records the first difference, consumed input, terminal CPU
stdout, exit reason, empty-card directory identity, schedules, hashes, and validation errors.

* `matched`: every recorded raw/state field agrees.
* `old-terminal-changed`: only the last recorded state first differs and its
  old nonzero frontier changed. The exact first difference remains in the
  report; this is not a successful parity claim. The CPU may have passed the
  old frontier at the tape cap, without evidence for later inputs.
* `earlier-divergence`: first difference or invalid ordering occurs earlier,
  or the terminal changes without changing the old frontier.
* `validation-failed`: execution, input identity, profile, timing, port, stdout,
  or schedule checks failed. `comparison_classification` retains the comparison
  result independently.

Exit0 requires `matched` with no validation errors. Other results return1 and
leave evidence for inspection. Exit4 from the ordinary window is valid input;
CPU frontier4 and tick-cap3 are recorded separately. Python fixture tests are
protocol tests and do not claim actual game execution, rendering or device audio.

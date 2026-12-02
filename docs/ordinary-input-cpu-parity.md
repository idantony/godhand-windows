# Ordinary empty-card input parity

Export the actual zero-argument Windows recording with
`tools/export-ordinary-input-tape.py`. Then run one CPU check:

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

The reference directory must contain `source.json`, `input.txt`,
`window-port.txt`, and `comparison-reference.log`. Its original process receipt,
ordinary EXE, stdout and stderr must still exist and match their recorded hashes.
The tool re-derives every export file from those logs. Old exports without real
window-port data are rejected. Both archived build receipts, reports and EXEs
must be successful and match the same frozen source manifest. The ordinary
process EXE hash must match the main receipt.

The CPU child uses `--raw-new-game-tape` and a newly created private empty profile
directory, matching the ordinary launcher's pre-mount directory creation.
The source receipt's `profile_existed_before=false` describes the state before
the launcher started; the mounted card is present and empty. The runner rejects
reparse points, files or subdirectories, removal, and replacement of the directory,
and checks that the same directory remains empty after execution.
It cannot touch the original card. Movie0 timing and sound-exit waits come only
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

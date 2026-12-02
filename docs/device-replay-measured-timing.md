# Direct3D replay from measured CPU timing

`tools/replay-startup-device-case.py` retains its legacy `--device-launch`
entry, including its explicit `--qa-hold-title-audio-ready` contract.

For a verified physical-pad CPU load with actual Movie0 read observations and
scene-exit audio waits, use:

```powershell
python -B tools/replay-startup-device-case.py `
  --reference CASE/verified-cpu `
  --cpu-receipt CASE/cpu/startup-cpu-qa/receipt.json `
  --receipt CASE/device/startup-qa/receipt.json `
  --media-manifest CASE/media-launch.json `
  --match-movie-polls --from-tick 1 --destination CASE/device-replay
```

All paths are supplied by the caller. The media manifest must pin `iso_sha256`
and `ffmpeg_sha256` for the actual CPU argv resources; another room's timing
is never borrowed. The CPU trace must match its successful verification, and
its executable must match the archived CPU build receipt. Both executable
receipts and their archived build reports are checked. Default source checking
requires identical complete `src/` hash maps in the two build reports.

If the targets have different actual input sets (for example CPU does not
compile `src/main.cpp`, while a device QA presentation change does), supply
`--snapshot FROZEN_SOURCE_ROOT`. Each input in **both entire** build-report
`source_sha256` maps, including tools and target-only files, must match the
snapshot's `analysis/source-snapshot.json` and its current file bytes. Missing,
changed, or unlisted inputs fail. This is evidence of a common frozen source;
it does not imply that CPU tested a device-only translation unit. Receipt and
snapshot hashes and input counts are recorded in the new launch receipt.

Measured mode writes a fresh Movie0 schedule from this CPU stderr's one complete
91-value `QA_MOVIE0_READ_POLLS` observation. Any CPU launch schedule pin must
agree. It prepares the CPU's measured sound WAIT transcript with the shared
`sound_exit_schedule` implementation and `extend=False`, never a fixed room,
row count or digest. Missing observations fail. The child is hidden and muted,
receives test session protection at 10%, and receives no title-hold argument.
The device must reproduce every Movie0 read, all scheduled WAIT contexts and
completion counts (`verify(complete=True)`), the complete raw-input prefix, and
all requested gameplay fields including RNG and exact scene serials. An
unexpected title-hold marker fails. The comparison start remains explicit;
use `--from-tick 1` to compare all startup and gameplay states.

Success requires the exact CPU terminal/exit, unchanged original and copied card,
and no renderer/window errors. Optional `--capture-frame SCENE --capture-count N`
retains the existing capture/presentation checks. The QA capture source is the
existing renderer capture path; this tool does not assert final desktop scanout
or substitute a capture for a successful presentation. A CPU/device frontier
change or earlier mismatch is a failure, not a verified device replay. No GPU
process is launched by the offline unit tests.

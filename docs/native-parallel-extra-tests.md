# Reviewed native leaf and pixel fixtures

The exact `PARALLEL_EXTRA_TESTS` contracts admit three additional processes.
Default execution remains serial. `--test-jobs 2..4` still requires a full
`--keep-going` run. With `--private-independent-tests`, the existing private
EXE/CWD, evidence verification, output archival, cleanup and OS-lock handoff
apply without changes. No test, vector, diagnostic, link or assertion is removed.

| Test | Audited local dependencies and isolation |
| --- | --- |
| `game-scene-at-point` (`none`) | `test_game_scene_at_point.c` and `game_scene_at_geometry.c`: deterministic heap/stack numeric corpus, process-local x87/MXCSR/FEnv and stdout. QPC benchmark is opt-in, not added to the native command. Trap modes change only their own process error handler/MXCSR and exit; the fixture does not launch children or write files. No device, environment mutation, shared output path or adjacent executable lookup. |
| `game-heat-gain` (`none`) | `test_game_heat_gain.c`, `heat_full_gain_fixture.inc`, `game_init.c` heat leaf: caller-owned state/save/player byte arrays and MT snapshots. FEnv/errno are process-local and restored. No save-card/file service, audio device, input path or persistent environment access. |
| `game-stage-shadow` (`iso`) | `test_game_stage_shadow.c` includes `test_game_stage.c` and `game_stage_pitch_fixture.inc`, plus indexed-layout/font/texture functions. The absolute ISO argument is opened read-only through `gh_disc_open`; decoded/material-cache state, synthetic mutated textures, pitch oracle, timer and all buffers are process-local. No GPU/device/window, disk output, scratch protocol or persistent cache. |

The serial queue includes `game-enemy-actor` and `game-om33f`. Their included
audio fixtures can open output devices. Both tests still run in full verification.

The recursive test-source safety guard covers included `.inc` and `.c` files.
It rejects obvious file writers, process launches, audio-output constructors,
environment mutations and scratch helpers. This is a review alarm, not a sandbox:
changes in production callees still require review of external effects.

## Measured opportunity and limits

The retained `native144-full.json` reports 174.469 seconds overall, 161.672
seconds holding the shared lock, 101.638 summed test seconds and 12.547 seconds
of private-test wall time. Its longest test, `game-enemy-first-damage` (5.235s),
was eligible for parallel execution in that historical run. The three newly reviewed
tests ran serially under the lock for 1.515s, 0.766s and 0.438s respectively:
2.719s total. This is the measured work eligible to leave the lock, not a claim
of a measured full-suite speedup. Extra worker contention and private-tail
scheduling can reduce the elapsed-time benefit; compilation/linking remain
under the same lock and are unchanged.

The two voice fixtures in `game-enemy-first-damage` now open a real audio
device. Its test process runs under the shared lock. Precompiling its test
object while waiting for the lock remains safe because compilation does
not run the executable.

`game-enemy-first-damage` 的两个语音测试会打开音频设备，执行时必须独占构建锁。
等待锁时仍可预编译测试代码，这个阶段不会启动测试程序。

`game-om309`, `game-actor-attached-pitch`, `game-actor-attached-sound`,
`game-em27-retired-escape` and `r103-registered-take` remain serial because their
fixtures create real audio output, even when muted. Movie, card/scratch and
unknown contracts are not broadened. `game-stage` is a separately scheduled
base test and is not moved by adding the shadow fixture.

Validation uses only the three focused tests with the existing shared test
root, a fresh archive report and `--private-independent-tests --keep-going`,
plus the test-jobs/private-run Python regressions. A later full-suite report
must measure the actual lock-held and private-tail changes; focused execution
does not justify extrapolating a larger speedup.

The focused check is retained in `parallel-leaf-serial147.json` and
`parallel-leaf-private147.json`: all three children executed successfully in
both modes. Lock-held time was 6.547s versus 4.032s; the private run waited
14.984s for the same shared lock, then spent 1.344s outside it. These sequential
samples have different background load and are not a controlled full-suite A/B.
The private report records three authenticated EXE copies (877568 bytes), all
three removed and zero executable bytes retained. Its normal build/source
identity verifier accepts the archived report after cleanup. Test-jobs and
private-run regressions passed 8 and 10 tests respectively, including rejection,
serial-barrier, output/evidence and failure-cleanup coverage.

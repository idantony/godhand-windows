# God Hand checkpoint history through 2026-12-02

Updated 2026-12-02 local. Check live Git/reports/agents before acting. Changing
history was compacted; private receipts and Git preserve old checkpoints.

## Latest pause after the December 2 resumption

The lead worktree is `.work/worktrees/r200-entry-wave-checkpoint`. It contains
the completed dedicated R100 branch through ae4d34b, the original ordinary
sequence mask (040ce87), registered default response (240b0e3), and the inactive
Give initialization corrections for OM304 and six related classes (ca6bf32,
2264221). Contact fixtures explicitly activate the source when testing a hit
(1e42791). A QA-only title-readiness checkpoint can now accompany New Game
(d7dfc48). Check live Git for the final resume-document commit.

The initial integrated CPU replay reproduced all 1077 v48 player-update rows
and the two R101 references before those collision corrections. Evidence is
under `.work/verification/r100-r101-resume-dec02`. After correcting OM304, the
same R100 tape follows different original combat and stops at 20D2A0/t2337.
The R101 direct-carrier tape now hits stamp9, reducing its HP from 322 to 319,
then stops at 21FD50 on tick 2243 with player HP 100 and zero keycards. See
`.work/verification/r100-r101-collision-and-device-integration-dec02`.
The carrier diagnosis is in
`r101-stamp9-21fd50-readonly-paused-20261202/diagnosis.json`.

The same-source hidden, muted Direct3D test presented 2137 frames and stopped
at 20D2A0 on tick 2278 with zero graphics errors. A later trace review established that the audio signalled at 459, was exposed
at 474, and room 100 loaded at 478. Exposing it at 471 reproduced the CPU
entry at 475. See the [active checkpoint](resume.md) for the subsequent comparison.
The six additional OM corrections have component passes, and the repaired
contact fixture has its own pass. Their complete combined replay and full
native suite remain pending. No public push occurred during this resumption.

The corrected fixed-item placement restores the original identity before Init.
The verified short R101 zero-keycard route uses a natural defeat at 1597, one
confirm at 1677 and real control with 100 HP at 1784. Coin kinds D3/D4/D5 each
have one placed actor, no runtime copy and no saved row on both entry and reentry.
The 42 forward inputs moved Gene 5.54 units horizontally. See
`.work/verification/r101-fixed-room-items-and-census-20261202/fixed-retry-control.json`.
The Direct3D run reproduced all 1943 inputs, 1319 gameplay states and both item
censuses. See `.work/verification/r101-fixed-early-retry-direct3d-20261202`.
The ordinary no-argument executable at bf46a11 also accepted one Z confirmation
on a fresh zero-card save copy, restored 100 HP and moved 4.00 units on 26 W
updates. Its native keyboard trace and normal window close are under
`.work/verification/ordinary-r101-fixed-items-retry-ed3c96-20261202`.
Use the sparse `inventory.room_item_loads` receipt for future reload comparisons.
The old one-key route reaches a different enemy hit at 1509 on the corrected RNG.
Treat earlier upper-floor controller discoveries as navigation evidence until replayed.

At local commit 922fe68, the native CPU run from the zero-card R101 save survives the full death
and Retry cycle after the first pickup. The menu accepts confirm at 14132,
room setup restores the saved items, and the player returns to gameplay at
14231 with 100 HP and one keycard. The verified 42-update walk ends at 14598,
5.38 units from its starting point. Use the private
`.work/verification/r101-retry-and-restored-control-20261202` receipts.
The actor registry shows three placed currency actors before death and six after reload. Treat this run as controller and menu evidence only. Check the live registry and the saved dynamic item table after correcting fixed placement.
The earlier 30FA98 stop was the first saved currency row at room setup stage
26. The original initializer reads the saved serial, then the loader writes
extra, position, yaw and flags. The current upper-stair route is independent;
the SCA entry and the next carrier require their own run evidence.

The corrected R101 combat path now has a first-keycard CPU recording from
zero cards. The retreat avoids the dense-input hit limit, survives the
registered EM27 retirement, and passes placed 03D5. After enemies retire,
key 03E3 is at (−9.60, 0.50, −32.14), about 6.3 units away at tick 13200.
A calibrated left turn and forward walk give 0→1 at 13264, ending at 13299
with 4 HP and one card. Check
`.work/verification/r101-card-route-input-trials-20261202/approach` and
`.work/verification/r101-owner-gold-side-effects-20261202/r101-first-card`.
The integrated source has 397 default native passes and 415 tool tests.
The current device replay reproduced the same pickup at 13264; 13299 raw
samples and 12675 gameplay states agreed, with scene serial offset +7.
Direct3D presented 12999 scenes and all four error counters stayed zero.
The private `.work/verification/r101-current-first-card-direct3d-20261202`
holds the device verification and before/after display captures. Original
door point 2 activated at 13305 and the one-card CPU route reached the
other side by 13588. A different CPU route paid 03D5 gold at 13382
(1200→2200, one key) and reached the removal boundary at 13427. Historical
12605 still uses its own combat source and recording.

Public checkpoint `595cd92` includes the original recovery RNG path, field-item
lifecycle, registered audio, shared skill cases and the Windows flat-shading
fix. The 396 default native checks, 373 Python tool tests and ten Windows
targets passed. Seven physical input cases were verified on the integrated
CPU build. Ordinary R102 matched 1904 full keyboard/gameplay records and
presented 2190 scene frames. See
`.work/verification/native-registered-input-inventory-milestone-20261202`.
The historical Direct3D first card and the corrected-RNG trajectory are
separate receipts described below. The corrected-RNG Windows Direct3D trial
under `.work/verification/r101-current-rng-d3d-20261202` is now verified through
the same frontier at tick 12272; it confirms healing at 11858, not a keycard.

Previous public checkpoint `82b5d7d` includes the shared attack dispatch and audio
updates. Its ordinary R104 run reproduced death, Retry and movement from
`02d2385`. The checkpoint passed 414 native checks and 362 tool tests.
Local integration for this milestone used
`E:/godhand_windows/.work/worktrees/r200-entry-wave-checkpoint`. Locate the
current integration branch with `git worktree list` before editing. The
dedicated R100 west exit work has its own checkout.

The historical R101 zero-card controller tape acquired its first card at
tick 12605 in the CPU observer under
`.work/verification/r101-key-card-trace-proof-20261202`. Its Direct3D
replay aligned the title audio completion and matched input and gameplay
from tick 625 through 12700. Two earlier device runs failed at 6744.
The final renderer preserved each triangle's last submitted color before
winding normalization and passed the actual 15-quad fixture. In
`.work/verification/r101-windows-first-card-20261202/provoking-fixed12700`,
inventory changed 0 to 1 at tick 12605, and the final 3-HP run presented
12400 scene frames. `first-card.scene-12460.display.png` shows the first
keycard at tick 12609. Title audio completion was held to tick 568. Use
`tools/replay_inventory.py` on a finished trace to distinguish observed
zero cards, adjacent changes and a missing inventory channel.
After restoring the original 26F120 random draw, R101 first differs at tick
11778. At 11833 the live enemy requests item 03C1. The corrected CPU
run under `.work/verification/r101-room-audio-render-pause-integration-20261202`
records the item healing Gene from 3 to 23 at 11858, then disposal. It
reaches EM27 stamp 30 at 12272 with 4 HP and zero cards. Windows build
`85f6a8e7…` independently consumed the same 12272 original physical samples and
matched all 11648 gameplay states from tick 625, with scene serials constantly
+5 relative to the current CPU reference. At tick 11858, HP rose from 3 to 23.
It stopped at tick 12272 (0020A7E0) with 4 HP and zero cards. There were 11972
actual scene presents, zero renderer/world-GPU/effect-post/window errors and
three unchanged save files. This hidden, muted device-QA route held only
genuine title-audio readiness until tick 568 for R101; 428 original samples
remained unconsumed. Presented captures
`trial/healing.scene-11708.display.png` (11857/3HP) and
`trial/healing.scene-11712.display.png` (11861/23HP) are under the trial case;
RGBA originals and lossless RGBA PNGs are retained. Verification SHA-256 is
`97a1775db039589a6c752c526a377e11a9ca8a8575f527958a28bd68325df62e`;
`current-heal-and-frontier-acceptance.json` SHA-256 is
`71f7be4f9ca318afc79dce357634b494d84ea8aad63626825aee600bb38c699e`.
The older first card remains specific to its recorded source and title timing. The R200
step-back tape passes two registered EM02 hits (65, 54, 43 HP) and stops at
EM1A attack 00234D30 at 1335. The tested R102 long tape still enters R103
with 9 HP. The unmodified Windows keyboard comparison at R102 tick 2489
reaches 0024CCF0 after the verified recovery call.

The skill-switch tests cover 73 IDs in 48 readable case groups. The
observed saves do not exercise a newly added equipped ID. A normal Start
sample opens the pause manager at tick 830 and reaches 001601D8 before
the screen is drawn. The private proofs are
`.work/verification/pause-menu-dependency-review-20261202` and
`.work/verification/switch-expected-fixture-refactor-20261202`.

Local checkpoint `f943050` includes the registered R102 grab sound, R200
motion bindings, and the player combo dispatch shared across rooms. The
two-key CPU tape enters the Circle attack at tick 1957. Its old contact
at 1979 used a transposed shape and effect. The corrected build and an
independent read-only observer reproduce the contact on the same tick.
The registered receiver gets effect 25 and power 10 with 96 HP, then stops
before applying damage. See
`r200-circle-corrected-contact-observer-20261202/original-contact-verified.json`.

The zero-key Roulette recording reached the wall reaction at tick 1122 on
the older build. On the corrected build the early Triangle now reaches the
enemy's hit handler at tick 848. An alternate physical input route selects
command 14 via the actual menu and reaches a projectile contact at tick 1014.
The target still has 96 HP at that stop. Use
`r200-corrected-roulette-menu-observation-20261202` for the new route.
The two-key tape starts with a prepared card. Natural key collection is open.

On the integrated CPU build, the short R102 recording reaches tick 3145 with
41 HP. The long one reaches R103 with 9 HP on its recorded title schedule.
With the normal Windows executable on its own device clock, the room opened at
tick 598. All 2178 subsequent keyboard samples were checked against the plan
through tick 2775, where the player had 37 HP and input handling stopped.
The ordinary keyboard run and the CPU title-scheduled replay are recorded separately in
`r102-ordinary-shared-sequence-7c117f-20261202` and
`shared-skills-sequence-audio-integration-20261202`.

Keep the vendored source revision `eaae18d0` intact. The local Git object
database in `.work/verification/upstream-godhand-december-20261202` also
holds `0e4ab641`. The latter includes a readable definition of `001269E0`;
the old revision only declares it in the caller's C file. Use
`tools/frontier-evidence.py` with an explicit pin and the source snapshot for
the executable under test to check which definition a run reached.

The local Triangle skill 29 fixture and replay in
`triangle-skill29-start-blend-20261202` supersede older timing receipts.
The corrected motion starts on frame 5. The normal blend is 7 frames and
style 3 uses 5. Both sounds occur at authored frames 8 and 12. On the
R200 Triangle tape the first unsupported receiver now occurs at input 848.
West-exit runs using the old Triangle timing need a new ordinary input replay.

REA 7.0.0 passes its Windows Ghidra 12.2 provider check and analyzes the
known x64 PE fixture. The same provider rejected the real PS2 boot ELF
with `target_format_unsupported`. Keep using this project's standalone
Ghidra and EmotionEngine Reloaded for the game. The current machine's
package and provider checks are recorded in `analysis/rea-status.json`.

To compare a frozen source receipt against a candidate commit, run
`tools/compare-frozen-source.py --snapshot DIR --ref COMMIT`. The report
keeps byte differences, then separates changed text from line endings and
terminal empty lines. On the old R102 route, the authored source and tool
comparison against `158e5b2` identified four changed files in under three
seconds. See `.work/verification/r102-historical-raw-ab-20261202`.

## 2026-12-02 — two R104 hits, natural defeat and playable Retry

The integrated normal Windows binary and its source snapshot are under
`.work/verification/r104-r200-native-retry-integration-20261202`. The ordinary
run loaded slot 1, walked, took four Square presses, died at 3414, selected
Retry, regained 100 HP and moved another 3.07 units. Six card files stayed
byte-identical, and the device presented 3410 scene frames. Its normally logged
records match the clean candidate on every field for 555–3735. From 555 through
2656 they also match the separate read-only observer. That observer recorded
both hits and XAudio starts, at boss HP 997 and 994. Look in
`r104-second-braced-take-candidate-20261202/bounded-observer/run`. Keep the
556-entry high-counter route open. Its combat inputs align by player update,
but the logged player position diverges at the first event update.

For repeated CPU checks use `tools/replay-startup-cpu-case.py` with a copied
executable and its archived startup-cpu-qa link receipt. It verifies the card
copy and the physical input/observed state pairs through the entire run.
Select a reference prefix and assert the expected terminal PC, HP and exit
from each case's own acceptance criteria. Supply the recorded title movie
poll schedule when that reference used it. The integrated R102 long replay
still reaches R103 with 9 HP after 11,786 samples. In R200 the two-key replay
reaches 1651 with player HP 68 and the zero-key Triangle replay reaches 1060
with HP 57. The zero-key roulette hit takes its target from 96 HP to 16.
Natural key collection and campaign progression remain open.

## Focused native check timing

Use `tools/build-native.py --focus TEST --scratch E:/godhand_windows/.work/builds/test-tools`
with a fresh `--archive-report`. A focused run hashes the selected executables,
their linker inputs and its module objects. The full suite inventories the whole
build directory. The two R104/R200 contact checks read 42,574,178 bytes for the
final hashes, down from 1,635,112,065 bytes in the populated shared directory.
Three runs per version took medians of 2.49 and 3.98 seconds, respectively.
The comparison and both recording-transport checks are under
`.work/verification/focused-artifact-scope-20261202`.

## 2026-12-02 — R104 boss hit and R200 contact ownership

The R104 clean candidate and a read-only observer matched every normally
logged field on ticks 555–2656. The observer linked boss HP 1000 → 997 to an
XAudio2 start of the resolved bank 1 program 43, sample 31, at tick 2616.
The second contact stopped at 0020A178. The integrated ordinary executable
returned control at 2569 instead of 2568 and reached the 0020D2A0 counter
branch on 2657. Keep the two device schedules distinct. The integrated run's
own archive is `.work/verification/r104-native-ordinary-combat-release-20261202`.
The earlier companion observation is in
`.work/verification/r104-second-contact-audio-observer-20261202/observer-run`.
For R200 use `r200-registered-default-take-20261202` for the paired source
fixtures. Its zero-key Triangle route applied the two pending hits, leaving
89 and then 65 player HP, before the voice request at 1031.


## 2026-12-02 — R102 long-route regression

The original R102 slot SHA-256 starts `b41cdd95`. The 10,866-input recorded
route starts `39116eb3`. Compare the historical and current CPU traces from
tick 631 using `scripts/compare-replay-prefix.py --tag QA_NATIVE_STATE
--require-contiguous --from-tick 631 --before-tick 10867
--first-difference-per-field`. The scene counter already differed at room
entry. The first gameplay difference was the MT index at tick 7881, then
position at 8001 and an unfinished call at 8656. In the supplied ELF,
`0021AC98` skips both long-range draws at distance 4 and below. The old
vector generator shared the implementation's incorrect assumption. The
corrected CPU run reached R103 at tick 10824 and retained 9 HP through 10866.
See `.work/verification/r102-selector-distance-regression-20261202`.

With ordinary Windows timing, the same raw pad entered R102 at tick 619,
12 updates before that CPU run. It reached a different actor and stopped at
`0023B968` at tick 2160. See
`.work/verification/r102-windows-transfer-regression-20261202/verification.json`
before reusing the CPU result for a graphics claim.

To reproduce that Windows failure more cheaply, append
`--qa-wait-title-finite-audio 553 0x102` to the CPU probe's raw-tape
command. Tick 553 is the last title update before this save enters the exit
state. It drains seven real finite audio queues while the game is between
ticks. CPU then agrees with Windows on every gameplay field from R102 ready
at 619 to the stop at 2160. The recorded CPU runs took 11–13.3 seconds and
the original Direct3D run took 190 seconds. The old R200 two-key invocation
uses the same option without arguments, equivalent to `583 0x200`. Determine
the checkpoint from the actual title handoff when trying another save.
Evidence is under `.work/verification/r102-native-device-clock-mirror-20261202`.

For the opposite comparison the Direct3D QA option is
`--qa-hold-title-audio-ready 568 0x102`. It delays exposing real completion
in the title exit. A full 10,866-sample capture using this timing reached
R103 with 9 HP. Its first composite frames still showed the loading logo.
The evidence is in the `clock568-full10866` subdirectory of the R102 Windows
case above. The ordinary-clock CPU replay now crosses its earlier stamp-16
stop by using the existing unarmed EM00 recovery and sequence release.
The next stop on that track is the player's damage handler at tick 2264.

The integrated Direct3D QA build then ran the 11,786-input tape in
`.work/verification/r102-windows-transfer-formal-11786-20261202`. Its
gameplay trace agreed with CPU from tick 631 through 11786. Rendered scene
serials were 9 ahead in this run. Match the room, event and actual presented
serial from the same process when selecting images. Event 26 completed and
16 controller samples moved the player 0.506478 world units after the intro.
The build and test receipts are under
`.work/verification/r102-native-recovery-release-20261202`.

R102 and R200 both reported player damage address `0012C0F8` for different
host checks. On startup QA builds, search stderr for `QA_PLAYER_FRAME_STOP`.
The R102 reproduction at tick 2264 reported `damage_frame`, substage 4,
pending power 20 and kind 55. Match its line to the tested build's source.
Some helpers can return a failure that their caller handles. Associate each
diagnostic with the next simulation snapshot to identify a terminal stop.

Use `tools/watch-replay-prefix.py --baseline BASE_LOG --replay RUN_LOG
--from-tick FIRST_STATE --through-tick LAST_STATE --raw-from-index 0` to
verify every physical sample from startup while comparing gameplay after load.
CPU and graphics may record different presentation serials. Inspect that
difference separately before using `--ignore-scene`. The R102 route compared
11,786 samples and 11,156 states from 631 through 11,786. A live observer
can add `--follow`. An idle or partial record stays pending. For early exit,
use `--run` with a fresh log and explicitly request `--stop-on-difference`
when running an owned probe with a private card copy.

If two versions enter a room with the same RNG position and first diverge
inside one update, collect caller stacks just for that update. Resolve each
stack against its own executable and symbols, then compare the callers in
order. Check the first extra or missing call against the supplied binary.

For the zero-key R200 comparison see
`.work/verification/r200-zero-key-rng-call-sites-20261202/observed-cause.json`.
With title audio matched, both builds enter R200 at tick 599. In the first
update the historical Windows build made 85 draws and the current CPU made 86.
The extra draw is the source-backed loot selection in enemy finalization.
Keep the exchanged-resource behavior when recording a new route to the key.

## 2026-12-02 — R104 ordinary Retry and full-route renderer timing

- Before a long save-based replay, check the selected slot file with
  `tools/check-ordinary-save-reload.py check-record SLOT_FILE --room 0x102`.
  Add `--sha256 EXPECTED` to distinguish different loadouts in the same room.
  The R102 minimize test's slot starts `5bf73e2a…`; the R102 long-route
  input starts `b41cdd95…`. The short movie test's card loads R104 instead.
  The check reads only the record and also verifies its original checksum.

- The slot-1 save from the R101 prepared gate entered R104. Neutral input
  allowed damage to reach zero. The ordinary Retry prompt restored 100 HP
  and W moved the player 3.072 world units. The run on `7e0a86f5…` closed
  normally after 2,980 scene presentations. See
  `.work/verification/ordinary-r104-retry-close-7e0a86-20261202/close-diagnosis.json`.
  A separate run's first Square input stopped at original address
  `0020A178`. The two-object observer isolated a valid power-3 player contact
  against the receiver with flags `0x10`. See
  `.work/verification/ordinary-r104-compound-guard-b21d3df9-20261202/diagnosis.json`.
  Retain the distinction between this slot and natural equipment.
- The D3D11 growing-buffer experiment dropped buffer and view creations from
  874,746 to seven each. Average elapsed time for four alternating runs went
  from 47.51 to 50.78 seconds. Keep the existing renderer. See
  `.work/verification/windows-render-timing-20261202/buffer-reuse/abba-verification.json`.

## 2026-12-02 — preserve an ordinary session across minimize

- `b21d3df9…` pauses and restarts the opening movie's WinMM device and its
  clock when the window loses and regains a drawable area. In the ordinary
  run the movie held at tick 48 while minimized for 2.5 seconds. Its queued
  audio completed at tick 123 after restore. Closing while paused also
  exited normally. The receipt is at
  `.work/verification/native-windows-movie-and-render-20261202/ordinary-movie-acceptance.json`.
  Use `build-native.py --focus video-pause --hardware-audio` for the isolated
  queue test, and `--focus video-player --movie-codec PATH` for the real
  movie and decoder. In-game music and effects have separate device owners.

- Build `65544f6f…` exited with window error 5 when its drawable client area
  went to zero. Build `7e0a86f5…` waited without advancing ticks, then
  restored the title or R102. R102 accepted 24 forward samples after restore.
  See `.work/verification/ordinary-minimize-7e0a86-20261202/acceptance.json`.
- `tools/build-project.py --only window-qa` builds the existing hidden-window
  test. Pass the user's ISO to the resulting test executable. A zero-sized
  client and a window timer exercise the unavailable-surface path. The test
  reads back the new frame after restore and also closes during the wait.

## 2026-12-02 — ordinary R101 save, normal quit and cold R104 load

- Public checkpoint `0ff61c8`. The ordinary overwrite can be rechecked
  offline with the project’s `tools/check-ordinary-save-reload.py`
  and the two archived process reports. See
  `.work/verification/post-0ff61c8-workflow-20261202` for a real shared-module
  fingerprint in the native and Windows build reports. Windows no longer
  fingerprints the native test registration script.
- The ordinary executable now accepts the already playing, centered player
  sound at the R101 gate. It uses the existing output gain operation on the
  same native voice. The old build stopped at tick 821 with one XAudio2
  buffer still queued. The R101 door inputs and game trace matched through
  tick 820. See `.work/verification/r101-live-4d-voice-observer-20261202`
  and `.work/verification/ordinary-save-fast-candidate-20261202`.
- Both routes started from a disposable copy of the three-key door-side
  card. The quick route on `d95ca16b…` verified the overwrite at tick 929
  and closed normally after returning to the map at 1055. A second
  zero-argument process loaded the new record into R104 at tick 538.
  A third process loaded the same card, let EV05 finish and accepted
  26 forward keyboard samples at ticks 2552–2577. The player moved
  3.074 world units, at 100 HP, and the card remained byte-identical.
  The raw input and Direct3D counters are in `movement-run/` in the
  quick-route case. Its terminal counter was 2,276 scene presents.
  Build `23a32884…` passed the delayed route after a neutral wait, with
  the overwrite at 1317. Its separate receipt is under
  `.work/verification/ordinary-save-wait-reload-23a328-20261202`.
- Use the slot picker’s occupied-slot confirmation for an overwrite. Keep
  the original record immutable and measure both the source and loaded rooms.
  These runs start at the gate. Natural acquisition of the three keys is
  still a separate progression checkpoint.
- Release `65544f6f…` created a new slot 1 at the same gate. The title list
  starts on the newest save. The second process selected slot 1 and entered
  R104 at tick 556. The three files of slot 0 retained their hashes and all
  six files survived reload unchanged. See
  `.work/verification/ordinary-save-new-slot-65544f6-20261202`.

## 2026-12-02 — ordinary Windows launch, card capacity and replay timing

- Public checkpoint `ae6c793`. The local startup check reads archived traces
  or can stop a live run at the first unexpected pre-title memory-card prompt.
  It rejected two former acceptance runs at tick 43 and accepted the current
  empty-card, portable R102, explicit R102 and Direct3D R200 samples.
  Receipts are under `.work/verification/post-ae6c793-startup-check-20261202`.

- The ordinary executable at `.work/builds/main/build/windows-native/godhand-windows.exe`
  starts with no arguments. It finds the local ISO and decoder and creates
  `saves/slot0` on first use. The startup scan passes the checked card capacity
  to the original file-load decision. The failing revision had displayed
  “Insufficient space” on a volume with hundreds of gigabytes free.
- Build `23a32884d3405d19100ee120b33c23d5313fd22782f74dd072b3a4d6cd21d7cf`
  passed both ordinary launch layouts. The empty project card reached R100
  and accepted movement and an action after the opening event. The portable
  layout loaded a valid R102 card, accepted 24 movement samples and traveled
  2.829 world units. Check `.work/verification/zero-argument-portable-acceptance-20261202/corrected-acceptance-summary.json`.
  The separate explicit-argument R102 launch reached 850 ticks and 551
  Direct3D scene presentations on the same executable. Its trace and receipt
  are under `.work/verification/windows-player-launch-20261202/release-explicit-r102`.
- For R200, carry forward the two-key combat replay in the next section
  as a checkpoint on f9b024a. The unchanged zero-key tape on the corrected
  CPU build entered R200 at tick 611 and stopped at 1017. The reconstructed
  historical Windows route entered at 599 and picked up its first key at 1221.
  Its read-only RNG observer matched all 1,230 original state samples and
  all 1,230 inputs. The RNG indices already differ at R200 entry (582 and 606).
  Current Direct3D entered at 599 with index 582, matching the old entry,
  but still stopped at 1017 with 717 actual presents and unchanged input.
  On both current paths the title exit begins at 554. Room setup starts at
  560 on Direct3D and 572 on CPU. Compare the old and current Direct3D player
  updates for the later discrepancy. The first update at tick 600 differs
  on RNG index (old 43, current 44), while player position first differs at 824. The Direct3D receipt is under
  `.work/verification/r200-zero-key-post-mc-fix-original-input-d3d-20261202`.
  See `.work/verification/r200-historical-first-key-rng-20261202/rng-first-difference.json`
  and `.work/verification/r200-zero-key-post-mc-fix-original-input-20261202/verification.json`.

## 2026-12-02 resumed — collision fixture and player-damage replay

- The user resumed development. Installed skill and working tree use the
  shared E: build/cache roots. Public milestone f9b024a includes the formal
  nonlethal player-damage candidate verified below. The older private
  five-file prototype and current zero-key experiments remain separate.
- The QA collision observer matched all 1,568 baseline input and state/RNG
  records. Two player shapes registered in the actual replay. In the focused
  test the player's sphere stayed at the world origin. Moving its transform
  produced a collision pair; the independently queried line of sight was
  still blocked. Moving the test actor with its collider then published power
  18 and passed the HP/sound-retry case. Private before/intermediate/after
  receipts are in `.work/verification/r200-pair-fixture-20261202`. The
  comparator's six comparisons against the two actual replay shapes are in
  `.work/verification/r200-pair-first-difference-20261202/comparison.json`.
- The existing five-file candidate on the formal source reached tick 1,584
  on CPU with the same card. State/RNG matched the old run through tick
  1,567, and inputs matched through tick 1,568. HP was 100, then 92 at
  1,568 and 84 at 1,577. See `.work/verification/r200-five-wip-cpu-20261202`.
  The preceding GPU run ended at 1,558. This controlled card starts with two keys.
- For shared builds, `tools/build-project.py --archive-report FRESH_PATH`
  preserves the native verification report. The progress exporter's
  `--output` can preserve an early R100 export alongside later milestones.
- The second stop, at tick 1,584, came from the override-bank guard. The
  ledger held power 36, Give 3E, bank 0 and cue F0. The source and signed
  split had passed the existing typed check. Reusing that check at the
  subsequent guard let the host dispatch the sound. The formal candidate
  retains the earlier room restrictions on lethal reactions.
- The formal CPU replay reached tick 1,620, scene 1,466, with 72 HP and
  matched all 1,620 state/RNG and input records from the private candidate.
  The next stop is 0023C620 (actor 20C, state 6C, phase 0), before motion
  row selection. The tested 6B row selection belongs to a different branch.
  The pinned MIT upstream includes a complete C unit at `src/cod/0023c620.c`
  and reports 3,564 matching bytes for its target. The patched ELF range
  has its own SHA-256 in `.work/verification/r200-upstream-source-interval-20261202`.
  The existing Windows adapter implements part of this unit. The upstream C
  assumes 32-bit pointers, so a direct x64 call requires ABI verification.
  Source and native/Windows receipts live in
  `.work/verification/r200-em0c-platform-release-20261202`; the same-source
  CPU receipt is in `.work/verification/r200-em0c-formal-cpu-20261202`.
- Same-source actual Direct3D matched all 1,620 state/RNG and input records,
  presented 1,316 scene frames, and kept the card intact. The 24 captures at
  scenes 1,413–1,436 bind to actual presents. They show the hit effect; the
  HP values come from the recorded player state. Device run and PNGs are in
  `.work/verification/r200-em0c-actual-d3d-20261202`.
- The separate zero-key direct-entry card uses an older 1,420-row tape. Its
  first run hit the two-key route's optional title-audio wait at step 583,
  after leaving the title. Replaying without that option entered gameplay at
  611 and stopped at Roulette command 00125F38 at 1,017; all consumed inputs
  matched, with no observed pickup. See
  `.work/verification/r200-zero-key-original-tape-cpu-normal-20261202`.
- At step 1,017 the unchanged historical tape confirmed Roulette command 3;
  the older successful recording confirmed command 14. A read-only observer
  matched all 1,017 existing state/RNG and input records. The supported
  command 14 never reached the consumer in this run. See
  `.work/verification/r200-zero-key-roulette-entry-diag-20261202`.
- The current menu opened for input at tick 982 with choices
  [11, 1, 2, 7, 3, 14, 23]. Four ordinary down pulses selected 3. The new
  tape adds one down pulse and delays confirmation by eight ticks. The
  observer recorded command 14 at tick 1,024. The formal CPU executable
  matched all 1,103 applied inputs and state/RNG records from that trial and
  stopped at 0020A178. No pickup was observed. Preserve both routes in
  `.work/verification/r200-zero-key-command14-normal-input-20261202`.
- A read-only damage observer matched all 1,103 inputs and state/RNG
  records on the command-14 route. The collision was delivered to the
  correct enemy, with effect 27 and power 80. The failing call reached
  `roulette_shockwave_hit` with damage phase 0. Its R200 receiver guard
  accepts initial state 00/07/01/01. The observed enemy had 96 HP and
  state 00/15/01/00. The rejection occurred before damage was applied.
  See `.work/verification/r200-zero-key-damage-boundary-observer-enabled-20261202`.
  Three separate ordinary menu timing trials moved the rejection to ticks
  1,095, 1,087 and 1,115 with the same receiver state and unchanged cards.
  See `.work/verification/r200-zero-key-bounded-inputs-20261202`.
- On a separate tape, inserting 12 neutral samples before the first stick
  input aligned walking and Triangle at player updates 14 and 113 with the
  historical run. The observed inputs match at every shared update.
  Coordinates first differ at update 98 and HP first differs at update 180.
  The current run ends with 81 HP before opening Roulette. All 417 recorded
  key counts are zero. The older trace lacks RNG and collision details for
  that update. Compare `r200-zero-key-update-aligned-input-20261202` and
  `r200-zero-key-menu-observer-executable-20261202` under `.work/verification`.
  The second case keeps the verified menu observer executable for reuse.
  To repeat the old/new comparison, run `tools/compare-r100-pad-traces.py
  OLD_LOG NEW_LOG --native-room 0x200 --left-native-tag NATIVE_INPUT`.
  The first snapshot for each player update preserves each side's raw tick
  and scene number. The comparison results for both tapes are in
  `.work/verification/r200-native-update-comparison-20261202`.
- `tools/build-project.py --windows-report-dir FRESH_DIR` archives per-target
  Windows logs and build reports before the fixed build root is reused.
  Separate hashes bind executables from individual links. The main program
  relinked from identical source inputs produced a different executable
  hash; use the receipt matching the actual binary under test.
  The relinked main executable (38a5d007) loaded the R102 card from the
  title menu. Holding W for 24 ticks moved the player 2.83 scene units.
  Direct3D presented 539 scene frames. See
  `.work/verification/r102-main38a5-ordinary-keyboard-20261202/proof.json`.

## PAUSED by user — 2026-12-01

- User asked to wrap up and release the computer. Stop all development,
  builds, tests and game replays; resume only after an explicit later request.
  All child agents stopped. Process inventory found no project Python,
  compiler, FFmpeg, game or test processes running at pause.
- Public checkpoint remains cdeff09. The tested one-line test-header input
  metadata fix and updated reusable skill are saved in a local checkpoint;
  use Git HEAD/log for its exact SHA. No further milestone push during pause.
- Last fully validated production:407native/384modules, ordinary Windows main
  and8inspection builds, sameDLL20544+20534numerical model comparisons.
  ActualD3D1558/1254presents/errors0; actualCPU1568/cardunchanged. Player
  damage diagnosis confirms real20C/stamp0C/Give3D/power18, blocked beforeHP.
- Critical private WIP to resume:
  .work/staging/r200-player-em0c-take/source. Five production files plus
  test_game_enemy_r200_alias.c fixture are NOT an integration-ready handoff.
  Five-file production compiles and older alias/368 assertions pass; genuine
  EM0C fullctor and260B30Give3D18 publication pass. New collision ledger still
  has no hit and the fixture fails beforeHP/cue tests. HP/cue retry,3E,
  lethal branches and fullsound continuation remain unverified. Preserve
  focus-pausediag.json/.log failures; inspect this fixture first on resume.
- QA-only diagnosis is separately preserved in
  .work/verification/r200-player-take-diag-20261201, including1568inclusive
  state/RNG/raw parity and required compile-game_player_frame QA define.
  Neither this diagnostic nor unverifiedTake changes are canonical.
- Fixed builds/caches remain onE. The mistaken1.938GiB copied tools/reference
  tree was recoverably recycled with actual$I/$R proof; original tools and
  references remain. Do not re-copy or inspect this discarded tree on resume.

## 2026-12-01 latest published checkpoint cdeff09 and actual Take diagnosis

- Public main is cdeff090ee3bc0601603cde279f2465918522aa1, remoteverified.
  e97587a contains ESP24/EM0C sound/QA tools and407full-suite evidence;
  cdeff09 immediately adds the exact verified ESP24 Draw fixture header that
  the old test-input metadata omitted. The public source now includes it.
  Private overallreview .work/reviews/20261201-cdeff09-review.json is complete;
  subjective workload estimates remain only there/chat, never public docs.
- Header omission's cause is fixed canonically after that push: build-native
  now explicitly fingerprints tests/**/*.h alongside src/**/*.h. A private
  same-code focus passed6a6c0f40 and records all5test headers, including
  Drawheader8a9e8c59. This metadata-only line awaits the next meaningful
  checkpoint; no new gameplay runtime is claimed by it.
- During that worker's source derivation, a mistaken recursive copy followed
  borrowed tools/reference links, creating1.938GiB/28291physicalfiles. Root
  verified exact privatepath/noReparsePoints and recoverably recycled ONLY
  .work/staging/native-test-header-inputs-copy-mistake. Original tools and
  reference remain. Actual$I/$R/2080606669byte recovery proof is private
  r200-esp24-audio-integrated-20261201/recycled-mistake-copy.json. Never
  follow frozen .tools/reference junctions when deriving authored source.
- Retire's QA-only player diagnostic actually matches ALL1568state/RNG+raw
  samples, inclusive blockedterminal/card unchanged. Case
  .work/verification/r200-player-take-diag-20261201/diagnostic-trial,
  report8b57c890, build7f6e85ef, inclusive-parity.json. Actual Take source
  kind201/runtime20C/stamp0C/size1980/VT4479C8/state00011500, Give3D,
  already-scaled power18/bankFFFFFFFF/cue0/pending18; playerstage10,
  damage_stage4 rejects this source domain at oldline1130/newQAline1155.
  Do not recompute18 from currentAI's authoredpower10. No HP change yet.
- Player12C0F8 has multiple guards and HP callee using samePC; current source
  does not have this QA diagnostic. Private QA patch also needs target build
  define on compile-game_player_frame. Require exact
  -DGH_NATIVE_STARTUP_QA=1 via check-windows-build-steps.py BEFORE launch.
  The first no-player-macro run is preserved; later corrected build obtained
  fields. Enemy-only compile flags are insufficient for newplayer logging.
- Retire owns private originalTake/HP/cue recovery. Existing playerbindings
  have no arbitraryTake->canonicalmodel route; minimal one borrowed enemies
  from host s->enemies and same() identity is planned. Bank independently
  confirmed originalHP takes ledger+34source/+4Cpower/+46Give;3Dfullimmediate,
  3Equarterdeferred. EMS live APIs require managerregistration; retain
  correct source lifetime and stage5/6 HP/cue prefixes across retries.

## 2026-12-01 integrated ESP24 and EM0C audio release check

- Canonical source includes the tested40-case EM0C sound domain. Frozen
  authored source .work/verification/r200-esp24-audio-integrated-20261201/source
  passed all407 native checks/384core modules, including hardwareaudio,
  Movie0 and both independentADX references from .work/inputs onE.
  Native fullreport6c685642, sharedDLLfeaf26d9; sameDLL numerical models pass
  20544+20534 comparisons, reportsc3627b04/8ee6ebc3. No hardwaretrace claim.
- Ordinary main and all8inspection targets built from that same frozen source;
  build-set-receipt2857dbd3 independently verifies10distinct reports and all
  consumedsource/executable hashes. Mainexe c9118fdb, report99988338. Only
  main stdout was not separately saved; complete report/source/exe are pinned.
  All outputs remain .work/builds/main andtest-tools, common Ecache.
- Actual nextCPU case .work/verification/r200-esp24-audio-cpu-20261201 reuses
  the formal frozen source. Exe292dad5c, receiptb40699dc:1557previousCPU
  state/RNG+1558raw inputs match, card unchanged/Gene100HP,10.703s. It clears
  the sound frontier and stops1568/0012C0F8; noQA_ENEMY_STOP, so do not assume
  it is another enemy-AI branch. No newD3D run for these10ticks; latest real
  GPU scope remains1558/1254presents from the preceding ESP24cohort.
- Retire agent owns source/evidence analysis for actual12C0F8 caller/owner;
  root owns curated checkpoint/fullreview. Check live target reservations.
  Unproved heat>=3/hit10 sharedfollowup remains unmerged. All test/build/run
  slots were clear at this update. Public docs distinguish CPU1568/GPU1558
  and keep visibleESP24 unverified because the owner is outside camera view.

## 2026-12-01 current ESP24 work after local checkpoint839bf09

- Actual canonical ESP24 CPU/D3D execution now reaches1558/2CBF78. Case
  .work/verification/r200-esp24-canonical-replay-20261201 has CPUreceipt
  8fc89518 (10.688s), D3Dreceipt9a39531d (83.328s), independentcomparison
  bb7b63b6: all1558typedstate/RNG and1558raw rows match including terminal,
  card unchanged. ActualD3D presents1254scene frames/serial1404/errors0.
  Four1391..1394 captures are presented; bindingab29fd59/reviewfa924397.
  Root viewed1391: Gene faces exit door/NEXT AREA/HUD/flames/keyx2. ESP24
  owner/trails are outside view; visible ESP24 appearance is NOT verified.
  Prior720..723 genuinely showed the different part15 ribbons. CPU is7.80x
  faster on this bounded replay, excluding builds; no FPS claim.
- Ordinary main rebuilt from canonicalESP24, reportbd41879b and exe6c254c96
  archived under r200-esp24-integrated-20261201/main-build-report.json.
  This earlierESP24-only build preceded the new407/full8check above. Public
  docs now distinguish previous405 and updated407/full8 evidence.
- Actual sound frontier is source-callsite8713/2CBF78, owner334/stamp12/20C,
  state1500phase1, voice bank10/program4/kind513/part-1/flags0. It is missing
  typedEM0C eligibility in attached duplicate validation, not an absent bank.
  Retire's private .work/staging/r200-em0c-attack-voice restores actual four
  attackSEQ voice4/5, AA->local11/12 andCORE84/85 as one proven input domain.
  Focus68f586a7 passed24genuine4/5 state/FEnv/retry cases plus16coupledPCM
  cases. FirstCORE84flush lacked a real308DA8 fixture query; actualR200AKG
  andactor table binding fixed it without bypassing occlusion. Root has now
  integrated/verified it in407/full8 plus actualCPU1568, as recorded above.
- Bank's genuine fullctor/Move probe now reaches13fresh publicMove frames
  after realcamera/opacity binding. Frame14 stops2CB418 because fixture
  lacks motion.b.sound. It has not exercised the heat3/hit10followup patch.
  That patch remains separate/unmerged; bank handed fixture/audio inventory
  de1714ea to retire instead of inventing a sound callback acknowledgment.
- Archive helper now mirrors EVERY actual report publication to the run's
  fresh archive, including nonterminal updates after a parallel failure.
  Independent review found terminal-only copying could miss later workers;
  two regressions now pass for that failure and running->success replacement.
  Report throttling remains unchanged; no claim of a publication per worker.
- ESP24 cohort is now canonically integrated, including bank20C boundary,
  retained ESP release proof and route mask8 Draw/Gouraud validation. Root
  four-focus report41382628 passed ESP24,part15,standalone20Cproducer,EM0C;
  .work/verification/r200-esp24-integrated-20261201/canonical-focus.json is
  automatically archived and byte-equal to the fixed terminal report.
  The new --archive-report FRESH_FILE option preserves a terminal native
  report before the next shared-target run. Existing evidence is refused
  before compiler launch, tested against callsite-receipt1bda208e unchanged.
  Individual logs still need copying before releasing the target.
- Private worker combined-pass/focused-verification.json f7308ce4 under
  .work/staging/r200-esp24 covers17 ESP24 cases (4realSEQgroups x4FEnv plus
  real306200interrupt) and14 earlierR200 cases (11natural+3interrupt).
  All3realchildren execute, twoESP24 pluspart10ESP12; fourarena blocks are
  physically reclaimed after natural death or pause/unlink/hide. Draw emits
  114/84vertices with exact cachedRGBA/UV, flips, parity/serial negatives.
  Actual count20=1x2atlas/mode0D; count15=1x1/mode0C, texture INDEX25.
  The earlier1x25 interpretation was a fixture error, not a provider fix.
  Missing binding same-invocation retry passed; forced partial arena
  exhaustion and newly created ESP24 fullEMS-unlink were not exercised.
- Apply receiptf20bf53b records13worker/canonical normalized-text matches.
  WorkerCRLF and derivedLF have different bytehashes; canonical was compiled
  independently. The two manifest registrations had overlapping context;
  root inserted the identical second registration line, preserving archive
  and QA additions. Do not claim unchanged bytehashes across EOL conversion.
- Route owns fresh .work/verification/r200-esp24-canonical-replay-20261201,
  source1364files pinned, CPUexe75fd72fa/report783source hashes verified.
  Actual CPU thenD3D validation is complete above; runtime is clear.
  Bank has an untested, separate20C sharedfollowup candidate for heat>=3
  andhitflag10, plus a genuine publicMove phase0 fixture. It is not merged.
  Do not treat that source-only inventory as an observed runtime frontier.
- QA-only stop-callsite diagnostic is canonical and actually replay-tested in
  .work/verification/r200-stop-callsite-20261201. QA_ENEMY_STOP records the
  source file/line, original PC/status, Move stage/AI and live owner/state.
  All1544 state/RNG and1544 raw inputs match the prior CPU case inclusive of
  its terminal row;1539 match actualD3D, and card bytes are unchanged.
  Callsite receipt1bda208e pins original14FB48 at source line1358/row1F00,
  stage10/AI21A538/stamp12/20C/state1500phase1. Line numbers are meaningful
  only with the pinned source hash4e0e99ba; normal builds have no wrapper.
- Public origin/main remains b086ac1. Local839bf09 contains the405-check
  integration, main rebuild, real finite-audio replay helper and patch normalizer.
  Later canonical dirty changes merge unified R200 attack effects d1244ad1 and
  EM0C attack selector bf466d64 with their tested fixtures. No later push yet.
- Combined canonical focus5 passed, archived
  .work/verification/r200-integrated-attack-fx-cohort-20261201/receipt.json,
  reporta587a0a6. This covers all11 real FX cases, EM0C2048/timed/open cases,
  alias lifecycle/area, R105model and default selector. It is not a new full405
  report. Production now uses public gh_enemy_sequence_effects_0014fb48(state)
  and model-aware sequence normalization; no old static-producer references.
- Latest actual CPU case r200-unifiedfx-em0c-fastcpu-20261201/trial matches
  D3D1539 state/RNG+raw1540 and previousCPU1543. At1544 it consumes the ONE
  original EM0C MT draw (index281 versus previously blocked280), selects live
  row1F00/MOT4BDFC0/SEQ4C02C0, then stops14FB48 with queued58:6A,
  mode0/partFF/flags7. Sequence pointer/resource identity is measured; MOT
  offset is from the original row table. Receipt7ca5c17f, runtime10.297s,
  card unchanged. No new D3D for this small boundary delta.
- Bank agent's 20C producer/emitter boundary2d43aa7c is now canonically applied.
  Original rows1EF0/1F00 normal/heat5 select68/69/6A/6B,
  each with3 actual EST rows: two part31/type24hex/flags00800000, then
  part10/type12hex/flags00C00000. Inventory10dcb045 under
  .work/verification/r200-em0c-sequence-effects. Type24 recovery is tested above.
- Work split: r200_bank_owner owns typed20Cproducer/model/EST/provenance;
  r200_retire_resume owns actualESP24provider/ctor/Init/Move/dtor/allocator;
  r200_route_replay owns sharedDraw mask8/stride60/packetadapter. They coordinate
  private APIs/files, never edit canonical source. Root reviews/integrates and
  owns target/run grants. Check live agents for current target reservations.
- ActualESP24 path:44FA00->2FAFB8->300060->2F7110,VT44F6D8,
  Init2F7240/Move2F7918/dtor2F7178->2EBC50. This is a dual-edge history trail.
  Shared2EBD10 mask0C allocates four blocks: two count*60hex+F0 packets and
  two count*10hex history edges. Init seeds a128-color alpha taper; actual
  histories20/15, stride r18C+1=4; r148zero means factor1. Original r16C/r170
  are zero for all8newrows, so the optional external model-part provider is
  genuinely absent. Shared2F6258 other-edge math matches2F71A0. SharedDraw
  2EC398/2EDF70 has a distinct mask8 branch. Do not relabel24 as20 or reuse
  its40hex packet layout without reconstructing the60hex branch.

## 2026-12-01 post-push effect and exact attack integration

- b086ac1 is the latest public checkpoint. Root owns canonical edits; private
  agents keep candidate sources separate. Full build session30756 completed all
  native cases with --keep-going/hardware/Movie0/both ADX WAVs, then normal
  Windows main. Logs: .work/verification/r200-integrated-attack-part15-20261201.
  405 native cases and rebuilt the ordinary Windows main successfully. Archived
  passed/native.json1f3d2581 and passed/main.jsonde5d2b1b plus both RNG checks
  are under that integration case. Main/test-tools fixed roots
  and content-keyed cache still apply. Different target directories may
  compile concurrently; serialize writers of the SAME target and device runs.
- The first integrated build55273 failed compiling the new finite-audio test:
  Zig's optimized C driver implicitly injects NDEBUG. The proposal's ordinary
  assert checks disappeared. Test now uses always-on checks; build-native also
  passes -UNDEBUG only for test-source compilations, with a runtime side-effect
  assertion regression. Production object flags/cache recipes stay unchanged.
  The existing UI-order test already undefines NDEBUG, so this does not revoke
  the earlier400-check result. Full405 verification passed in30756.
- Part15 source and fixture from .work/staging/r200-part15-effect passed
  original-disc focus for runtime202/229, all4 real CORE58:2D EST rows.
  Canonical code now retains real creator provenance in native ESP metadata,
  so detached particles survive original emitter free/reuse without a live
  manager publication. Nonidentity transforms, forged/truncated inputs and
  natural expiry passed. Full EMS unlink was not exercised in this fixture.
- The first fast CPU continuation reached stamp6 dep201 Give37 at1308.
  Actual exact profile1/power20/targetFFFFFFFF/cue0 matched the older source
  candidate. Canonical now admits stamps6/7 through the same original operation.
- Actual case .work/verification/r200-part15-stamp6-20261201/d3d-trial has
  verification.json fb37f5b8. All1540 full native state/RNG records and1540
  raw inputs match its CPU case, including the terminal row; card unchanged.
  D3D reaches t1540/262AA8 with1236 presents and all graphics errors0.
  Four actual captures720..723 show original white attack ribbons. Derived
  capture manifest f2b0af26 and visual-review6b78c6d0 are at the case root.
  D3D91.188s versus CPU13.016s is a measured7.01x runtime gain for this case.
- Current actual owner is334/stamp12/EM0C, authored/runtime020C, HP192,
  state0600/phase1/variant0/home6/timer0,3AC0,16D024200402/16D408000000.
  Do not label it alias229. The part15 emitter is no longer the frontier.
- EM0C original44414C->263214 is a no-RNG rear reaction before268068:
  abs(angle)>4016CBE4 and squared distance<40C80000 select state44/phase0.
  Private focus387260ec passed120 vectors with genuine row0C/EM01occ2/bank64,
  FEnv and wrong-runtime/NaN rejection. Its small leaf+caller admission and
  registered test are now canonically integrated, pending full/cohort replay.
- Integrated canonical CPU case r200-canonical-fastcpu-20261201 actually passes
  1539 state/RNG and1540 raw records against that D3D baseline. It clears EM0C
  1540->1544 and stops at its original21A538 attack: stamp12/runtime020C,
  state1500/phase0/variant0/home6,16D024200002/16D408000000,
  distance402F6150, card unchanged. Receipt830b1d11, runtime11.297s.
  Retire agent is recovering the distinct EM0C attack; another4-tick D3D run
  was deliberately not repeated. This CPU result does not claim new GPU frames.
- Exact227/228 attack selector+area cohort from r200-alias-attack-area passed
  three focused cases, report3cf0a62a. Now canonically integrated: one leaf for
  all previously scoped227 callers and R200227/228; exact MT/31CEF8 draws,
  profile1 and originalprofile7->6 geometry, no artificial2F7 gate for these
  aliases, and actual zero-t1 old-SEQ release on rebind. Guard805bc986 adds
  required binding validation and negatives; the full integrated run tests it.
  Original R105227 near/heat5 RNG outcomes intentionally differ from the older
  approximation. Separate turn228 patch remains source-only and unmerged.
  Bank agent is independently recovering exact shared SEQ/EST consumers.
- Clean raw-tape/state/RNG/finite-wait QA tooling e250fc5c is now canonical.
  Its packaged callback/explicit-opt-in version actually matched873 records
  in6.328s, receiptbcc521ea, under r200-cpu-promoted-873-20261201. The normal
  runtime and raw mode without the explicit wait option keep their behavior.
  Movie0 schedule remains a separate existing QA environment opt-in.
- Repeated CRLF/new-file patch handoffs now use tools/normalize-git-patch.py:
  require original SHA, write a NEW derived file, retain both hashes, then
  git apply --check from the intended repository root. Six meaningful tests
  pass, including actual isolated Git application and a hunk resembling
  /dev/null metadata. Nested Git subdirectories can silently skip patches;
  confirm the resulting source hashes, not merely exit0. Affected historical
  fixture originald47dd382 stays untouched; derived39358f91 applied correctly.

## 2026-12-01 integrated corrected R200 baseline

- Active source remains .work/worktrees/r200-entry-wave-checkpoint. The
  integrated cohort b086ac1 was pushed to origin/main and includes original TXE227/228/229
  consumers, genuine B6 model ownership, OM0368 and REL0830/retirement
  recovery. Narrow original stamp2 home-idle admission from the earlier
  88-word audit is included. Check Git and live agents for newer deltas.
- Full shared build completed: 384 core modules, 400 actual native checks
  including hardware audio, Movie0 and both independent ADX WAV comparisons,
  main executable and all eight inspection targets. Separate modeled RNG
  checks passed 20544 + 20534 exact comparisons against the same new DLL.
  Archives are .work/verification/r200-native-integration-20261201;
  native report17c89564, main report1313e6a0. No PS2 hardware claim.
- Physical destructor tables independently send all227/228/229 to2022A0.
  R200228/229 cleanup now authenticates retained EMS/model/resource identity
  after real290770 unlink, without requiring the removed manager slot.
  The genuine fixture covers both aliases, three real death visits and
  wrong-resource failure202098/stage2 followed by same-call recovery.
  Its first full-suite failure was a missing nested retirement provider
  in the fixture, fixed by binding the same effects/dynamic/voice owners.
  This diagnosis is in .work/verification/r200-alias-retire; do not bypass
  the preserved wrong-resource assertion or recreate a published slot.
- Corrected actual D3D case .work/verification/r200-corrected-post828-20261201
  has trial/verification.json803e7459. All827 legacy and827 full typed
  state/RNG records plus828 raw input samples match; card bytes unchanged.
  Actual58:2D/mode0/partFF/flags3 on stamp1 dep202 now creates through the
  existing original shared operation. Native source plus its unique queued
  record among the five EM02 attack candidates identifies row6B0/SEQ2A8C00;
  this is a source inference, not a measured live resource pointer.
  The Move structure resets after completion, so reaction_resource_offset0
  is not a persistent clip identity. New QA failure telemetry includes the
  actual motion sequence offset/resource identity to avoid this ambiguity.
- Replay reaches t873, Gene HP100/125updates,569 presents, graphics errors0.
  Four actual presented captures675..678 pass canonical capture binding
  and visual review. Derived-capture-binding.jsonf6da0ff0 explicitly pins
  the unchanged original receipt, source/build/executable and eight raw
  surfaces. The PNG is trial/first-post828-scene675.png. This uses the
  two-preset-key diagnostic card; natural second-key pickup is unverified.
- Current frontier is2B61B0, particle_class18 DECIMAL, emitter step2,
  bank58/member2D, EST flags00C00000/part15, mode0/flags0/overrideFF,
  emitter slot0/serial753, original actor201/runtime202/stamp1. Last Move
  OM3BD is incidental; use QA_EFFECT_FRONTIER owner to recover the particle.
  r200_retire_resume owns this source recovery, not the old roster callback.
- Parallel private r200-alias-attack15 audit proves aliases are not uniform:
  primary227/228 select21A654,229 selects21B4DC. Their alternate tables differ.
  Original227 performs an extra MT draw after all distance cases; the old
  native em27 approximation draws it only in the far case. Original228
  alternate selects22C and at rank>=5 uses the separate31CEF8 stream plus
  conditional MT/21C or shape7/1FC. Bank agent is recovering this coherent
  operation privately; do not blindly add aliases to the old default guard.
  Original evidence7728f641 is source-only, not a passed implementation.
- Clean QA raw-tape/shared-state tooling prototype is separate under
  r200-cpu-corrected-20261201/clean-tooling, patch4ffeab4c. It contains no
  environmental clock proxy. The earlier fast CPU matched589 states before
  real title sound retirement differed (seven SE nodes vs zero).
- Post-push measured optimization succeeded in
  .work/verification/r200-cpu-real-finite-wait-20261201. A QA-only actual
  XAudio2 finite-buffer wait at the measured pre-State5 boundary took1313ms.
  It changed no host tick/input/RNG/SE flags; engine node count remained7
  before/after, and the ordinary next update observed real completion.
  CPU matches all873 full state/RNG records and873 raw inputs, card unchanged,
  same2B61B0 frontier, in6.218s versus D3D40.687s (6.54x runtime speedup).
  Receipt e6c2e753 remains untouched. Private Movie0 schedule and inherited
  WinMM CPU sink are explicit QA environmental adapters; no hardware-audio
  or GPU acceptance follows from this CPU pass. Route agent is packaging
  reusable tooling and rejection tests, then will test the positive-part
  effect candidate with this fast loop before separate actual D3D acceptance.
- Private post-push review is .work/reviews/20261201-b086ac1-review.json.
  Keep the subjective workload estimate in that private review and chat only.

## 2026-12-01 original texture exchange and constructor fidelity

- Latest ordinary historical-baseline case is
  r200-resume-20261201-bankowner-idle/trial/verification.json (6ec52c4f).
  Genuine owner B6/B7 prototype and narrow state3 idle recovery pass
  3911 native/input/key records through t1695. The replay reaches t1704,
  1400 presents/errors0, Gene HP100/key1, target stamp11 HP96 at 8.505
  units, then 00260B30 on stamp6 row144. A source-only Give37 admission
  and optional parameter diagnostic are under stamp6-give37-audit.
- Further original-data review found that opening stamp0B kind201,
  authored dep201/df1, had silently skipped its required TXE1 operation.
  Original 208268 uses the same acquired EM01 resource and original
  model occurrence, then exchanges TXE0/1/2 for authored200/201/202 and
  publishes runtime227/228/229. Authored1648/request fields stay original.
  This changes genuine texture mapping, elite stats, scale, behavior,
  motion and one loot RNG draw. Earlier receipts remain historical
  results of the incomplete implementation. Corrected runs compare
  only the genuinely unchanged pre629 prefix and record a new baseline.
- Private .work/staging/r200-textureexchange includes full original
  model, scale, motion, finalization and HP/behavior table recovery,
  model-owner B6 prototype and legitimate alias authentication.
  Six actual ISO focused tests pass, archived six-focus report203f5af4.
  Genuine opening0B 201->228 and later15 200->227 finish constructor
  stage13 with HP388. The later OM0368 recovery now also lets genuine
  row11 202->229 finish stage13 with HP388. Its two focused tests pass
  (r200-om368/focused-pass, report e66d2722), including real Init150,
  attachment/held Move, borrowed-parent rejection, mark and the original
  scheduler/deferred-pair suffixes. Full combined regression is pending.
- Corrected controlled D3D receipt is
  .work/staging/r200-textureexchange/controlled-execution-receipt.json
  (ce4e45c0). It matches 749 corrected native states and 828 pad samples,
  inheriting the unchanged original pre629 prefix. Original alias springs
  allocate no +1860 object; the owner-authenticated null branch now passes.
  Run reaches t828/14FB48 on stamp1 authored/runtime202, Gene HP100,
  80 player updates, 524 presents/errors0, card unchanged. Actual pending
  AI/resource/effect arguments still require the new typed diagnostic.
  Older t1704 and t1836 results below used incomplete dep201 behavior
  and do not establish the corrected route's first key or door progress.
- A private CPU replay prototype matched 140 selected native states and
  141 raw pad samples in 3.406s before the first difference at tick141.
  The fast CPU path had decoded Movie0 frame83 when D3D had completed it.
  This is an asynchronous movie delivery difference. A bounded actual D3D
  schedule recording is pending; no gameplay timing or RNG was forced.
  Case .work/verification/r200-cpu-corrected-20261201 retains source and
  first-difference evidence. CPU speed/parity beyond that point is unproven.
- HP/behavior proof and reproduceraudit are under
  .work/verification/r200-txe-dep202-owner; all three aliases independently
  select HP[322,388,455,544,610,677,766,832], six elite behavior selectors,
  rank-dependent speed, and a loot draw before the final random draw.
  Native HP/behavior tests cover 288+96 cases and 12 prefix resumes under
  all four host rounding modes. These use the explicit numerical model.
- The capture verifier now accepts --receipt verification.json and
  --presented-scene N, checks receipt hashes and binds capture filenames,
  dimensions, world readback and actual presentation markers. Four
  regressions plus the real scene1544 receipt pass. Saved capture-recheck
  is under the bankowner-idle trial. This rechecks presentation artifacts
  and recorded prefix counts without relaunching or recompiling the game.

## 2026-12-01 R200 ordinary approach and original checkpoint continuation

- User resumed source-port work. Active source is the clean milestone
  worktree .work/worktrees/r200-entry-wave-checkpoint, local 7837502.
  Keep test/QA outputs in .work/builds/test-tools and normal executable in
  .work/builds/main, with canonical common caches. Serialize writers and
  D3D replay users of the same target path. Unique receipts retain source,
  executable and report hashes before that target is rebuilt.
- 7837502 admits stamp2 dep0200 CORE B6/B7 for state00011300 and the original
  stamp6 dep0201 row144 CORE58:2C attack trail. The existing effect operation
  still checks exact mode0/partFF/flags3 and original resources. Audio and
  effect focused tests plus normal Windows link pass. New QA sequence-failure
  records identify the actual immutable owner, AI caller, resource row and
  all queued effect arguments. Windows startup QA enables that diagnostic.
- Actual D3D r200-resume-20261201-route/trial/verification.json (c6a410e3)
  matches 3518 old records and reaches t1682. Diagnostic-only case
  r200-resume-20261201-sequence-probe/trial confirms the exact stamp6 trail.
  Actual r200-resume-20261201-stamp6-trail/trial/verification.json (34bb4371)
  matches 3869 records through t1681, reaches t1696 and 1392 presents with
  graphics errors0. Key1, Gene HP100, card unchanged, stamp11 HP96 at about
  9.259 units. Last boundary 002112F0 belongs to stamp2 dep0200 state0300
  phase0 after original home reason6. An untested idle candidate and 88-word
  original instruction proof are under r200-resume-20261201-home-idle-audit.
- Controlled two-key checkpoint case .work/staging/r200-at01-composed has
  immutable execution receipt 7a1d46a0. At t1836 it matches 1835 native and
  1836 pad records, then marks/unlinks all eleven opening EM201 actors.
  Saves HP96 and EM0C HP192, Gene HP67, card unchanged, 1532 presents and
  zero graphics errors. Next 002905D0 is original intermediate stamp0E
  creation. Shutdown 001C91B0 explicitly refuses pending transferred held
  weapons before their normal mode3 visit. Physical destruction is pending.
  Complete original REL0830 activation request audit and private candidate
  are under .work/staging/r200-at01-encounter; actual run is pending.
- Source-level original B6/B7 contract shows no AI state/phase whitelist.
  Private .work/verification/r200-b6-operation-owner replaces that whitelist
  using a model's actual published enemy entry and the shared immutable R200
  request predicate. Both real-ISO owner and recording-transport tests pass,
  archived report10aa10be. This includes copied/foreign owner rejection,
  borrower-blocked abort/reentry, exact PCM/descriptor comparisons and one
  committed variant across a failed environment probe. Its actual historical
  D3D run passed all 3911 records through t1695 (6ec52c4f); legitimate TXE
  alias ownership is separately covered by the six-focus corrected tests.

## 2026-12-01 shared build maintenance

- The user requested recycling old generated builds and one clean rebuild.
  Main and test/inspection tools now use two stable roots through
  tools/build-project.py. Default all runs native verification, links the
  main program, and builds the Windows inspection targets. --only main
  builds only the main program. --only test-tools verifies the core and
  builds the inspection targets. Use canonical .work/builds/main and
  .work/builds/test-tools with the shared .work/cache/windows-objects
  and .work/cache/zig-global. Repeated checks update these roots.
- The clean shared build passed 390 native checks, plus both original-ISO
  ADX comparisons using the retained vgmstream WAVs. RNG validation passed
  20544 exact modeled comparisons against the freshly built DLL. The main
  Windows link reused all 384 core objects, and all eight Windows inspection
  targets built. The bounded hidden native smoke presented the MC interface
  with no graphics errors. Main, tools and common cache total about 1.73 GiB.
- Keep captures, logs, receipts, private source variants and original data
  outside recycled build/cache directories. For concurrent incompatible
  source variants, retain separate outputs as needed and share the
  content-addressed object cache. A dated receipt can pin the executable
  and source hashes without retaining another full build directory.
- The maintenance manifest and recycle receipts are under
  .work/tools/build-maintenance-20261201. User resumed feature-port work after maintenance.

## Current verified checkpoints

- Exact267 `room-transition-267-r105-emad-alpha` completes 34 original
  R105 scene packets in the controlled CPU replay. It stops at room tick3361
  on stamp0 EM00 selector6B `0023B968`. Proof
  `analysis/room-transition-267-r105-cpu-private.json`. The separate hidden,
  muted Windows run presents 31 R105 frames (serials 3195–3225), first at
  tick3315, after 2,785 R003 frames and all 28 EV02 cuts. It stops at the
  same original call at tick3346 with all renderer/window errors zero.
  Eight R105 captures are presentation-correlated. Proof
  `analysis/room-transition-267-r105-windows-private.json`.
  The snapshot recovers
  the EMAD looping voice, attached D7:1 emitter and its five first-update
  sprites, the player's LI3 light attenuation, and the EMAD model Trans.
  The R105 capture runner tracks the actual State4 presentation separately
  from room 003 and verifies frame captures against both presented ranges.
- Exact266 `room-transition-266-r100-om305` presents 2,537 R100 scenes in
  the ordinary New Game route. The original OM305 break advances to the
  positive original EM03 grab reach check `00270DB0` at tick2678. The
  earlier simulation-only grab handoff and player placement are verified
  in an independent original-disc replay. Proof
  `analysis/room-transition-266-r100-windows-private.json`.
- Exact263 presents Gene's recovery prompt and 2,528 R100 scenes. The
  original rotated 128x64 indexed graphic and Menu bank3 glyph render in
  the native queue. Proof `analysis/room-transition-263-r100-windows-private.json`.
  The adjacent controlled R105 Windows run advances through the first PL00
  Draw to EMAD Trans. Quick isolated actual-disc checks verified the original
  R105 LI3 selectors 9,255,10 on the certified numeric slice. EE signed-zero
  attenuation follows the COP1 Fmax behavior in the
  [EE Core User's Manual, sections 8.5–8.7](https://docs.alexrp.com/mips/ee.pdf).
- Exact256 `room-transition-256-r105-em203-spawn` passes the R105 room
  initialization and starts original scene updates (State4, stage13, tick3327)
  after 2,785 controlled R003 CPU frames. EM227 and EM20A use their original
  first-motion tables. EM203 appearance1 uses variant2. The exact next call
  `002CBF78` belongs to EMS02AD and asks for bank11 program18, part -1.
  `se/emad.ses` sample0 has ADPCM start/end+repeat markers. Loop conversion
  and the positional occlusion consumer are under integration. First native
  R105 presentation is pending. Proof `analysis/room-transition-256-r105-cpu-private.json`.
- Exact254 `room-transition-254-r100-stun-r105-pose` presents 2,490 R100
  frames in Windows New Game, including the first original Gene recovery
  frame at tick2631. The original PL00 selector06 clip and cue and stun
  timeout dispatch run through the native scheduler. At this checkpoint,
  the next original HUD action prompt operation is `0013BD40`, ID7. The
  standard regression passes 370 checks across 381 C modules, with 18
  opt-in skips. Proof `analysis/room-transition-254-r100-windows-private.json`.
- Exact247 `room-transition-247-r100-em03-cue` recovers the original EM03
  program10 for stamp19. Windows New Game presents 2,489 R100 frames and
  stops at Gene's recovery dispatch `0011A820` (state 0601). No renderer,
  GPU, postprocess or window error. Proof
  `analysis/room-transition-247-r100-windows-private.json`. The standard
  exact247 regression passes 367 checks across 380 native modules.
- Exact245 Windows New Game proves the full display warp alias in R100.
  It presents 2,271 scene frames, confirms the first enemy's four hits and
  HP74→26, and confirms Gene HP100→69 across four hits. The next operation
  `002CBF78` requests bank7 program16 with part−1, dependency0203 stamp19.
  All renderer, GPU, postprocess and window errors are zero. Proof
  `analysis/room-transition-245-r100-windows-private.json`.
- Exact246 `room-transition-246-r100-home-r105-init` recovers original
  0202 stamp4's distant choice `00262AA8` and home motion `00218C48` using
  the same original `00218DA4` switch target as 0203. The CPU replay proceeds
  to OM Move `001C2DA0` after 2,161 completed packets. The real R105 Init
  prefix is integrated, but the final EMS02AD placement must finish before it
  is reached in composed startup. G `verification/room-transition-246-cpu`.
- Exact238 `room-transition-238-r105-texture-remap`, pin
  `6667b5aa4428b6240bdb0b56de03ba907b15c1de9f216011ebe8a82e292c2189`.
  Actual controlled Windows plays all EV02 cuts, clears R003, enters R105
  State3 at tick3303 and stops at original actor finalization `0026B9E8`.
  All native renderer and window errors are zero. R105 scene rendering is
  still pending. Proof `analysis/room-transition-238-r003-r105-windows-private.json`.
  The ordinary State5 visits mark and age owners. Windows releases their
  individually allocated companions before the first phase5 resource sweep
  `001FEF30`. The original `0030F5F0` registry/arena teardown follows in the
  same tick. Running host disposal after the resource sweep invalidated
  object references at `001FE9B8`. Broad verification passed 366 checks.
- Exact237 actual R100 New Game presents 2,187 scene frames and four Triangle
  hits on the first enemy across two attack inputs (HP74→62→50→38→26).
  It stops at `002FAA88`, bank `58:2D`, owner stamp19 dependency0203, class
  0x12. Runtime part override 255 uses EST part15. Proof
  `analysis/room-transition-237-r100-live-private.json`.
- Exact234 `room-transition-234-wrap-row-r100-cues`, pin
  `8f35cc4e6f9ee48a0f814b4f48046ee36fb979161f768b27873f51b88000e005`.
  Actual controlled Windows presents all 28 EV02 cuts and 2,785 R003 frames
  (serials 362–3146), then State5 selects R105 and stops at Flag handle149
  retirement `00312708`. All native drawing/window errors are zero.
  `analysis/room-transition-234-ev02-windows-private.json`. The early
  `002FA620` linear wrap samples physical CT32 row511 from the stage texture
  store and row0 from the rendered scene. Keep this distinct from the CT24
  display alias. Broad result is 379 C modules, 366 checks, 18 opt-in skips.
  Both the QA and ordinary Windows targets build. In R100 the exact234 fast
  CPU run reaches `002DB6B0` after 1,984 packets. The cumulative auto-close
  delta `r100-door-auto-over234-delta` has real three-door coverage.
- R003 State5 retirement leaves and R105 module load are available as the
  rebased G bundles `r003-state5-retirement-leaves-over234-delta` and
  `r105-module-loader-over234-delta`. The worker verified R105 State3 reaches
  EMS `002905D0` with an extra diagnostic physical retirement visit. Exact238
  advances the production path within the original State5 phase schedule.
- Exact232 CPU probe with `--r003-controlled` finishes 2,785 R003 packet
  frames and all 28 EV02 cuts in 11.526 seconds. Original State5 selects R105
  and stops in room retirement `00312708` on Flag handle149. The quick sink
  completes waveOut buffers immediately. Use a paced sink or actual hardware
  to establish the number of original wait/retirement visits. Proof in G
  `verification/room-transition-232-cpu/r003.json` and its trace.
- Exact230 controlled Windows reaches EV02 cut18 frame40 after 1,781 R003
  presents. `002FEC38` sprite rejects authored vertex Z `0x3DCC9` in the
  frontend even though the packet is valid. Exact233 keeps the packet value
  and saturates interpolated depth at the PSMZ16S maximum. Its complete
  512x448 GPU RGBA/depth oracle passes including comparison and interpolation.
  Snapshot `room-transition-233-r003-z16-triangle-depth`, hash
  `d3c4be9181e67443c398609639bb4528978a1fe0eb1ad7e60f9f9a886283279c`.
  Controlled Windows replay reached 2,526 R003 frames and EV02 cut25 before
  the second feedback capture stopped. Exact234 clears the capture.
- R100 exact232 fast probe passes the rise effect, selector07 and door
  contact, then reaches original `001BC538`. Worker exact232 with opening
  plus original bank2:3 attached cue goes to player `00123938` at tick2203.
  The cumulative opening receipt is `r100-door-open-over229-delta`.
  Carry only verified worker deltas after checking current preimages.

- Exact222 `room-transition-222-combat-event-and-successor`, pin
  `50b89ce0b5e18ea0679273a47b2719a015c27e33bc518f815a01c9c065d2439b`.
  Five focused checks pass. Windows New Game actual ISO reached tick2083,
  1942 scene presents and original PL00 rise-effect call `00306528`.
  `analysis/room-transition-222-triangle-pair-continue-private.json`.
- Exact224 `room-transition-224-r003-tim2-live-combat`, pin
  `5f13d93325a2da17dc11d0f6225956cc935de838c7ff433731521f7de9d4e8f1`.
  Broad regression passes 379 modules and 365 tests, with 18 opt-in skips.
  Includes original REL1780 A06 finish, Devil emitter Init, original R100
  bank2:35/36 ADX, and R003 depth/TIM2. Separate actual-disc CPU fixture
  completes 1327 R003 scene frames through EV02 cut11, then cut12 ESP07.
- Exact224 controlled Windows derivative supplied the actual R100 A38 tuple
  at the title handoff, with no R100 clear claim. It presented 51 R003 frames
  (serial345–395), verified captures385–387 and stopped on a width-zero
  alignment1 UI sprite at `002AAEF0`. The pre-UI world image and scope are in
  `analysis/private-captures/r003-windows-world-scene-387.png` and
  `analysis/room-transition-224-r003-windows-controlled-private.json`.
  The first direct PowerShell run with forward-slash arguments stopped on
  title audio; the short, absolute Windows path retry reached R003.
  With original zero-coverage alignments0..4, controlled Windows replay
  presented 1344 R003 frames (serial345–1688) through EV02 cut12, stops at
  `002E9BA0` with all four renderer/window error fields clear. Private
  receipt `analysis/room-transition-224-r003-windows-alignment-private.json`.
  Follow-up same-executable capture verifies the visibly presented cut1
  composite at serial702, `analysis/private-captures/r003-windows-ev02-cut1.png`,
  raw/trace in G `verification/r003-cut1-capture-224`.
  Resolve args with pathlib and keep captures separate.
- Exact226 `room-transition-226-r100-devil-rise-r003-esp07`
  adds real-disc-proven Devil full Init/EMS owner and controlled first parent
  death Move, source-backed PL00 rise effect, native CORE05 spatial cue and
  R003 cut12 one-layer ESP07. The first Devil live Move `00212C08` and actual
  stamp8 lethal trigger still require verification. Worker receipt paths
  `r100-devil0220-ems-over224-delta`, `r100-player-rise-effect-over222-delta`,
  and `r003-ev02-esp07-layer1-over212-delta` under G snapshots.
  Real-device attached sound and first-damage passed in 226. Successor EMS
  focus exposed a stale game_enemy_row2.c inside the Devil bundle. Exact227
  `room-transition-227-composed-r100-r003`, pin
  `bb818191a5e80f5712ff0dd54c0ae3f3ef4a2caadd5fdfdfa4486a00790db63f`,
  reapplies only that bundle's Devil radius guard over exact224's successor
  admission. Broad check and normal Windows New Game rerun are in progress.

- Exact221 `room-transition-221-both-6c-devil-factory` passes five focused
  checks and actual Windows advances through both enemies' selector6C to
  tick2069, 1928 scene presents. Stamp19 dep0203 stops at the original
  `00213710` phase0 selector06. No renderer, GPU, postprocess or window
  errors. The Devil0220 tested constructor/model is composed here; the
  separate initializer still needs live EMS attachment and later leaves.
- Exact220 isolated original R003 is independently replayed from the composed
  archive, 285 CPU frames to EV02 cut1. Private receipts in `analysis/`.
  Real muted XAudio2 also consumes original R100 stereo AFD2 from this build,
  96079 frames, cursor960, channel49. No live gate trigger during this test.
- Public `main` is `e327558aabf4d35129ed7357d10d899d058cc927`, verified by
  `git ls-remote`. Code rollback point `860f9e3`, based on exact217
  `14bbf406e9183b43ae69c3fd0bc919d73d78f95634d0c9ec3e286c52d6b90b7b`.
  The broad run passes 379 modules and 365 checks, with 18 opt-in skips.
  Public documentation describes the separate Windows and controlled CPU runs.
- Exact219 `room-transition-219-r100-two-recoveries`, pin
  `a7ac597500175531c505e0628976659de1e25c15d316a2e3f9f90f28a73f84d3`.
  Windows presents 1886 scenes and reaches tick2027. The original stamp20
  selector6C ran, then the same address `0023C620` stops on stamp19 dep0203
  phase0. Gene's visible HP is 100→91→81→78, including the split knockdown
  damage. `analysis/room-transition-219-triangle-pair-continue-private.json`.
  Actual disc focus verifies the stamp19 selector6C on six MT cases and the
  detail override. Compose it with exact220 for a fresh Windows replay.
- Exact220 `room-transition-220-r003-event-r100-gate`, pin
  `9ce72a64dbc12c3113019aa46bcc35b2b81309a1f2589b637222abab6b782fea`.
  Seven focused checks pass. Adds original R003 EV02 jacket transfers and
  SE playback. The isolated actual ISO route completed 285 CPU scenes and
  cut0, then stops at cut1 `002B61B0` on bank6:index2 attachment. Original
  R100 gate now rebuilds two OM54 boxes before its camera/action and releases
  them after it. All eight original EMS calls, AT11 and three typed Goto
  requests pass controlled fixtures. REL1780 successor and real live gate
  conditions remain outstanding. Bank2:0D is stereo ADX, AFD2/member1; actual
  96079 frames verified through recording transport, native XAudio2 stereo
  buffer routing verified in a device-free fixture.
- Exact216 Windows presents 1816 scenes with two original hits by Gene and
  two received hits including the fall. Independent actual ISO controlled
  A38/Continue/State5 replay completes R003 first scene and original BGM fade.
  Before both, exact214 recovered all nine actual CORE6E voice variants.
- Exact213 `room-transition-213-fast-native-replay`, pin
  `38fc62d6a82ae5a0e696bab54a92f50b496958aa6ae14ead9ca6fb12d24cb8e9`.
  Five focused checks pass. The committed-source candidate CPU runner shares
  the Windows QA title and combat input generators. With the actual ISO it
  decoded 90 Movie0 frames and reached R100 tick1970 in 8.445s after two
  enemy hits, then stopped at another player Take `0012C0F8`. The collector
  neither renders nor measures audibility. It keeps real muted XAudio2 and
  completes Movie0/BGM waveOut buffers in the test adapter. The Windows
  replay may hit a different branch due to transport and timing.
- Exact212 Windows reached `002CE588` again. A temporary diagnostic in G:
  showed the player requested bank0/program0x6E, then actual MT selected
  0x74; a fixture requesting 0x74 directly did not reproduce that branch.
  All nine authored 0x6E variants were inventoried in
  `analysis/r100-player-hurt-core-variants-private.json`; exact214 applies
  those descriptors and samples to the pending occlusion route.
- Exact209 `room-transition-209-impact-wave-route`, pin
  `148f6ed83421d5eebaf703c812d98c819814757fc1008b2ef9b86d8428de4574`.
  Six focused checks and Windows QA build passed. Actual Windows presented
  1796 scenes. At tick1937 the player-impact effect allocator and ESP07
  initialization advance into sibling ESP18 `002F3F30` continuous camera shake.
  `analysis/room-transition-209-triangle-pair-continue-private.json` records
  no renderer, GPU, postprocess or window error before that stop.
- Exact210 `room-transition-210-impact-native`, pin
  `336e41192f3299e5e70b3f42aaffee9e8258dd3acc4f29a487885810b65a3e8c`.
  Composes continuous ESP18, the ordered ESP07 feedback fans and captures,
  and camera view offsets before the combined and clipping matrices. All six
  focused checks pass. Windows passed ESP18 and generated scene1797 without
  a renderer or GPU error. It stopped before the presentation receipt advanced
  beyond 1796, at `002CE588` pending bank0/program116 player sound update
  (part -1, flags104, mode0). Private receipt in `analysis/`.
- Exact208 `room-transition-208-room-and-fx-regression`, pin
  `2449bbd28748f2c9484dd4729c4ae1fd79b1693caa53ffd4271f8487b1becd94`.
  Local checkpoint `4a2c545`. Full native verification passes 379 modules
  and 363 checks with 18 optional skips. Windows startup QA builds. Preserves
  EV01's existing indexed4 TEX0 word and adds the genuine lethal indexed8
  TIM2. Includes EV02 actors through EL31 and 22-row production capacity,
  with independent fixture coverage. Real Windows Title Load presented
  1918 scenes and passed to the same type07 impact allocator at tick2243.
  `analysis/room-transition-208-title-load-execution-private.json` records it.
- Current source adds actual R003 type08 wave and the camera-local sprite
  projection. Independent direct-entry CPU replay with the ordered EV02
  actor overlay reaches 36 complete R003 scenes and all 22 actor rows, then
  stops at EV02 extra-play `00296CFC`. That overlay is separate from exact210.
  The R100 route reaches original AT10 and waits
  for actual gate 40000000. Original REL1BD0 has a 12-defeat cold threshold
  (9 under alternate Work flag), plus earlier REL2D68 and RoomSave conditions.
  The two opening deaths alone do not authorize passing H03_gt.
- Exact207 Windows New Game passed the authored close hit Take (kind37,
  original power20), then stopped at the bank0:3 type07 impact allocation
  002FACA8, tick1937, 1796 scene presents. First R100 enemy still HP50 after
  two presented hits. Independently, the continuous actual-ISO CPU replay
  passed the full first R003 frame and post-frame original 30-tick scene
  BGM fade after controlled A38 preconditions, with 258 world and 75 actor
  commands. The two E: `analysis/room-transition-207-*-private.json` receipts
  describe each scope. No Windows over-door proof yet.
- Exact206 Windows passed 0030A5D0 and presented 1796 scenes before the
  first live close hit on Gene at 0012C0F8. Independent Windows GPU checks
  pass ordered trail triangles and projected base-zero warp pixels. The
  separate CPU input replay prototype reaches genuine combat in 7–9s, with
  different timing. After exact208 stamp19 6B handling, it reaches attached
  bank7/program0A `002CBF78` at tick1789. It does not certify Windows results.

- Exact205 `room-transition-205-native-trail-draw`, pin
  `5a3a87af43e7ffd7ba09615673cea09ccdf779206cd331d1e59af0974f264a3b`.
  Seven focused checks and Windows QA build passed. Actual Windows at
  tick1932 reaches 0030A5D0 in new 58:2C slot2 type1A initialization (slot22,
  2FCB88 detachment), with 1791 scenes presented and no GPU/renderer/window
  error. This passes 002FAA88 and 002F02B8, including original trail draw and
  mode0 previous-display warp. Private trace in
  `analysis/room-transition-205-triangle-pair-execution-private.json`.
  The original 58:2C EST row2/3 Z angle and variation each equal 3FDF66F2,
  so pre-Move initialization can exceed pi. Original 30A650/700/7B8 accepts
  that input with the same polynomial and no range reduction. Local source
  now admits finite arithmetic and retains strict overflow.
- R003 first complete frame passed in the isolated CPU replay, with 258
  static and 75 actor commands. Two static material-FF groups produce eight
  original display-base-zero packets with 92 triangles. Current E: uses
  the prior display texel for those packets in the Windows renderer. The
  subsequent original parentless type08 ESP initialization is still strict
  at 002FACA8. R003 EV02 uses original data2, 28 cuts, and 22 actor records.
  Independent EV02 tests pass audio prefetch, sequence bind and EL05; the
  later EL06/07 overlay proves eleven actors through EL31 and needs integration.

- Exact203 `room-transition-203-shared-core-attack`, pin
  `7a3139172571761980a19d9994b690177a2fe8ee56e953e8c9716f57d1515688`.
  Actual Windows New Game now passes original spatial audio 002CF058 and
  presents 1787 R100 scenes, 10 beyond exact202. At tick1928 original trail
  ESP type09 initialization stops at 002FAA88. No renderer, GPU or window
  error. Three exact203 focused checks passed. Independent CPU fixtures
  complete R100 State5 from controlled Door preconditions and enter R003
  State3. The fast R003 load fixture independently reached State4 and
  its first-scene stage11 001F83E8 after restoring six mesh registrations.
  These CPU fixture scopes do not verify player-driven passage on Windows.
- Original warp mode0 TEX0 uses display width from 003C1188, PSMCT24 and
  TBP0 zero. The original 30B870 display copy supplies that surface after
  the previous parity's complete OT. Exact205 projects the original fan
  and samples that display copy. Only the authenticated mode0 attack path
  and available display rows are supported.

- Exact201 `room-transition-201-em00-sequence-shape-pair`, pin
  `26fbbb3839478a21287900cb378264b16443a577dd945da1e387b6583b49624a`.
  Windows New Game using the new original Triangle pair input presents 1777
  R100 scenes, repeats the first enemy's two hits, and creates all four
  original 58:2C emitters on the second enemy. The next strict boundary is
  attached voice update 002CF058, tick1918. The process and scene capture
  are pinned in `analysis/room-transition-201-triangle-pair-execution-private.json`.
  This run does not verify the pair's defeat or R003 entry.
- Exact202 `room-transition-202-em00-attack-audio`, pin
  `4936b192f68817928ea2f12ccba141364cfc72964bd044046562b81fab02a9ab`.
  Adds EM00 selector15 local/CORE sound handling, typed attached update
  diagnostics, 58:2C/5A child updates and ground sprite draw, and original
  State5 tutorial ID compaction plus armed actor/weapon retirement. Nine
  focused checks and the Windows build passed. Actual Windows retry still
  stopped at 002CF058 on tick1918. The new diagnostic identifies original
  CORE 83 from stamp19 dep0203 concurrently with stamp20's effects. Current
  source accepts that shared descriptor for dep0203 and adds a regression.
  Mode0 projected type12 warp and type09 trails remain separate. The parallel actual-ISO CPU
  State5 fixture has already reached phase5/op3 002CB340 after separately
  restoring original global resource release, which is outside exact202.

- Exact198 `room-transition-198-selector5-triangle-r003` Windows three-way
  replay reached original EM00 close attack 00263E2C in all paths. New Game
  with Triangle presented two actual skill29 hits from one input (HP74→62→50,
  scenes1655/1658), stop tick1913. Square presented five hits (HP74→59),
  stop tick1936. Title Load passed the EMA2 reload and actual bank10:90
  audio, stop tick2219. The three private execution receipts are in E:
  `analysis` under the `room-transition-198-` prefix. The `-fixture` sibling has an isolated fixture
  peer-position restore and passed eight actual-ISO focused checks.
- Exact199 `room-transition-199-r100-close-attack-r003-roster`, pin
  `4949a01e0e0457f4422fc95211d1f4fcd85d4ab5c6b2c536d84da2e1e9d2092e`,
  adds original close selection and EM00 15/4B motion, Triangle death
  through actual RoomSave and Trans in a controlled ISO fixture, real
  attached CORE B4, and the final 0382 R003 OMS kind. Broad native verification
  passed 378 listed modules and 363 checks with 18 optional skips. Windows
  Triangle and Load both pass 00263E2C and reach EM00 phase1 sequence FX
  0014FB48 at ticks1914 and2220. The Triangle hit was captured in scene1655,
  at `analysis/native-opening/199-triangle/god-hand-windows-triangle-hit-1655.png`.
  Exact199 fixes the old Square
  fixture expectation: actual class0 calls the same original SetSize with
  0.7×1×1.2. Original class1 uses 1.8×1.5×1.8. Current source after exact199
  includes the independently tested Triangle rank2/3 Take continuation.
- Local checkpoint `7e124bc` contains exact200 `room-transition-200-em00-sequence-door-map`, pin
  `f77a88bb367b825cb2684040d77f2edddff7950eb07978f6e1fd63c805975591`.
  It admits EM00's ordinary pending sequence FX on the same 14FB48 owner,
  selects EM00's actual 4B row 50C/510/514, and adds the recovered original
  Door-map BGM branch and Triangle rank2/3 Take. It passes 378 listed modules,
  363 checks and the Windows QA build. Actual Triangle and title runs pass
  14FB48 and reach 00306528 at ticks1914/2220. ISO inspection pins the new
  EM00 SEQ row to effect bank58 index2C. Worker follow-ups recover that
  effect, the EM00 attack shape and the armed enemy's State5 cleanup.
- In an isolated CPU startup-host fixture, original R100 EV01 retires and
  original A38 accepts the authored Door after two fixture death stamps and
  trigger placement. The recovered original Save-map BGM and Continue
  advance to R100 State5 with next room0003. Unmodified State5 pauses on
  the armed stamp18's typed weapon disposal at 1B79B0. Final playable verification
  still requires real player defeat, normal traversal and native R003 entry.
  The checked rebase tool can apply same-line worker recipes by unique token
  replacement. It reproduced the manual R003 0339/0355 merges byte-for-byte
  modulo line endings across four shared files.

- Local checkpoint `8ee5ba4` contains exact196
  `room-transition-196-far-timer-r003-flags`. Broad native verification
  passed 374 modules and 359 checks (18 optional skips). On Windows both
  New Game and title Load pass the original stamp8 far countdown.
  New Game presents four attack starts and three hits (HP74→71→68→65),
  then stops at CORE 8D attached voice 002CBF78 at tick1876. Title Load
  stops at original heavy enemy timer 0031D000 at tick1959. No renderer,
  GPU, postprocess or window errors in either run. The two pinned E:
  `analysis/room-transition-196-*-execution-private.json` receipts preserve
  the exact traces. Last public milestone remains `0257c6c`.
- Exact197 `room-transition-197-heavy-timer-r003-objects` is frozen at
  `c03108396b29b06343e0bc960609320bfcaceee072e61b579c5de92ca542c8f1`.
  It adds the original heavy timer draw/optional attached cue, CORE 8D
  for the EM03 source, six flags' original object Move, both 031A
  initializers and ordinary Move, and the guarded player reentry reset.
  Six actual-ISO checks passed on exact197 with only the 031A manifest
  mode corrected (`both`) in the `-test-manifest` sibling. Serial Windows
  replays are under G: verification with the original cohort name and its
  `-title` sibling. Square presented the fourth hit (HP65→62, scene1737)
  before 002130C8, and title stopped at the bank10:90 cue at 000035FC.
  Both private execution receipts are under E: `analysis`. Triangle skill29's actual-ISO combat checks
  show HP74→62, the original impact and bank0 hit sound. Its reaction
  continuation is still independent. Both R003 0339 objects' Init and
  ordinary Move passed separately in `r003-om339-init-move-over196-delta`;
  integrate this with the 041C/031A branches after the current frozen run.

- Exact195 `room-transition-195-selector4b-r003` passed 372 native modules,
  358 tests, and the startup QA build. Windows New Game reproduced three
  presented hits (HP74→71→68→65, frame1704 final hit). Stamp19's selector4B
  advances, and New Game and Load both now stop at stamp8 far-state timer
  002129C8, ticks1862 and1920 respectively. The next source restores the
  original countdown and ordinary peer/door tail. Exact195 includes R003
  module lifecycle and shared Event reserve. The current worktree adds six
  real 041C flags and their original room wind update. R003 flag object Move
  and full native entry are still under verification.
- Exact194 first presented third hit in R100 at frame1704. Local screenshot
  `analysis/native-opening/194-combat/god-hand-windows-third-hit-1704.png`
  is the final composite from the verified process. Exact194 replay receipts
  under `analysis/room-transition-194-*-execution-private.json` record both
  stops (New Game 00234D30, Load 0020B394). Exact195 runs beyond both.

- Exact194 `room-transition-194-room-exit-effects` includes the R100 exit
  host bindings, Main5 scoped cleanup, bounded GPU dispatch, stamp19 58:2D
  stop and stamp20 front reaction/death/audio. Actual-ISO focus passed eight
  checks, including the original R100 action/door request, effect and object
  cleanup, slot Save round trip, and stamp10's selector13 EM00 C0/C4 return.
  The actual R100 exit goes through room3 before its deferred R105 destination.

- Local checkpoint `e49f810` pins exact193 `room-transition-193-repeat-effect`.
  Broad regression passed 370 modules and 355 tests, with 18 optional checks
  skipped. Windows New Game presents three Square starts and two hits on
  stamp19, HP74 to 71 to 68. The next hit commits HP65 in native state but
  stops before its present at original emitter release 00302918, tick1844.
  Title Load reaches tick1891 and 1566 presents, then stamp10 selector13
  00218C48. Both execution cohorts have zero renderer/GPU/window errors.
- Local working source recovers 58:2D release, stamp20 front reaction and
  bounded death/retirement, R100's original SCA0 action → A38 → Door request,
  and the original Main5 effect/actor/collision/jump cleanup slices. R100 A38
  queues interstitial room3 and stores the deferred R105 pose in Event work.
  The actual-ISO action fixture proves this request with original authored
  geometry, native input, and ordinary Scenario/Door owners. It enters with
  the player at the trigger, and does not prove a full Windows combat clear
  or room transition. Exact193 R003 lifecycle is ready as a separate G overlay.
- Bounded GPU dispatch passed model QA and an actual A/B title Load run.
  Identical world/composite frame1634, all stdout/stderr bytes, 1883 ticks,
  1558 presents, and 1236025 world packets. Measured 108.36 s vs 92.41 s in
  this pair. Private `analysis/room-transition-192-bounded-dispatch-ab-private.json`
  pins the evidence. It is integrated in the working source after the match.

- Exact191 local Windows replay of R100 presented two original Square starts
  with one confirmed hit, HP74 to 71. At tick1806 the second attack encountered
  attached CORE0:CD voice preparation at 000035FC. Title Load reentered R100
  and advanced to stamp20 selector6 at 00213710, tick1827. Both addresses have
  focused actual-ISO fixes merged into local exact192 `room-transition-192-save-death`.
  The same snapshot adds stamp19's no-drop physical retirement and a Door map
  plus mode0 Save native host route. The device-free actual-ISO fixture opens
  the queued R101 Door's map, writes and rereads slot0 and its icons, returns
  to variant3 and confirms Continue through the same Door. It starts with a
  queued request and an empty enemy manager. R101 is only the round-trip
  fixture destination. Actual combat completion and arrival in R105 remain
  to be verified in Windows.
- Shared C-object cache verified Windows-to-native with all 370 original
  objects reused byte-for-byte. The same actual-ISO `game-door` and
  `game-enemy-first-damage` focus took 5.9 s warm and 50.2 s cold. Frozen
  receipt `shared-object-cache-over191-delta` pins the separate source copies,
  logs, and cold bypass. Exact192 passed eight native focused ISO checks plus
  the Windows map chapter OT test. Its Windows startup QA build restored 350
  objects and compiled 30. The active replay uses
  `verification/room-transition-192-save-death` and its `-title` cohort;
  the native receipt is in `verification/192-save-death-core` on G:.

- Current public main is `0257c6cfbc1dbece8e73dc0fe8eca85f8a44988c`.
  Exact190 native Windows restores isolated original-format slot3, runs player
  model/motion reload and presents R100 scene1634. Title Load ends at tick1826
  and 1501 presents, 1200273 world packets, no render/window errors, next
  original 002147D0. A separate New Game replay of the same executable reaches
  tick1810 and scene1669, first hit HP74 to 71 retained, next 0020B394.
  Broad regression passes 370 modules and 351 tests (18 optional skipped).
  E analysis `room-transition-190-milestone-private.json` ties source,
  Windows build, test report, actual replay evidence and private screenshot.
  Post-push priorities are continued combat and the real Door map to in-game
  Save route. The latest combined local verification is tracked above.
- Previous public main was `7a0d083b5245ebab7cb9fad492bb50774fdf8162`.
  Exact177 Windows presents the first original player hit in scene1638,
  HP74→71, and reaches 1643 presents. Native regression passed 365 modules
  and 348 checks (18 skipped), plus 20544 and 20534 same-DLL RNG comparisons.
  Private execution and aggregate verification are under `analysis` as
  `room-transition-177-first-hit-*-private.json`. Post-push priorities are
  live OM324 retirement in ordinary 0030F650 Trans, continued combat and
  original room exit, plus the independent title Load UI and state handoff.
- Historical public main `c3be7c41df8258c25e20422fa48df4766b17708f` used exact125
  bounded proof (355 modules, 349 checks, two WAV and two RNG comparisons),
  with index-only whitespace cleanup. English/Chinese README and public
  progress describe all ten EV01 cuts, original Event cleanup, and return to
  R100 at 1735 ticks, 1594 scene presents, 1224912 packets, no GPU/window/
  renderer/post errors. Public frontier is original `002C3890` task registration.
  Local `analysis/room-transition-125-verification-private.json` and
  `analysis/opening-complete-125-private.json` tie the exact receipts and images
  in `analysis/native-opening/125` to the original-disc native run. The GPU
  `model-qa` test for zero TEX0 / TCC0 also passed against the same exact source.
- Newer local exact126 fixes nested `002C3890`: Scenario traversal wraps the
  manager step/context, while registration needs canonical backend identity.
  Actual ISO focus and wrapped traversal negative control pass, and real
  Windows advances to R100 REL `00000BC0`, SceneStage19, at the same counts.
  126 also contains exact Hand v2 plus raw FF actor fixture, stricter original
  NTSC display-copy flags, and the eight R100 watcher task registrations.
  `analysis/room-transition-126-execution-private.json` pins the source,
  Windows and process receipts for the 126 run. Both 125 and 126
  device runs are terminal. R100 gate callbacks are the active frontier.
  `godhand_upstream` owns the original gate door methods, `event_lighting`
  owns original 1332D0 collision binding, `event_quit` owns test input audit.
- Positive R100 AT3 scenario payload is frozen in
  `r100-at3-payload-over-123-delta` (three-way onto 126 still pending). Actual
  ISO test spawns stamps31/32, sets real AT5/6 destinations and resumes both;
  user control/first combat still require actual startup validation. No native
  output with a human player or combat acceptance yet.
- Input audit found the Windows keyboard/XInput axes, original pad evaluator,
  logical edges and canonical Work writes already connected. Reproducible
  gameplay QA must wait for EV01 retirement and completed neutral player frames,
  then drive the same input owner. Walking/running need same actor state, XZ
  displacement and a successful present. Combat needs a real hit and HP change.
  Earliest known positive Player dependency after the room setup is 00291010.
- Latest actual `room-transition-127` proves ordinary R100 gate00/gate01 setup
  completes. The frozen source is `r100-at3-bc0-gates-over126-verify`. At
  1735 ticks, 1594 presents and 1224912 packets, it reaches main ELF `0030A870`
  in the cockpit radar at SceneStage24. Renderer/GPU/post/window errors zero.
  `analysis/room-transition-127-execution-private.json` records exact hashes.
  Combined five-case native focus passes, including real ISO gate/collision
  and AT3. The alternate gate-open flag still reaches original `001BCFB0`.
- Exact `room-transition-128-player-target-v2` passes six focus tests after
  restoring 00291010 mode0 in the frame, idle motion and idle input. Uses the
  live enemy manager, OM registry, true segmented LOS and original cone
  tightening. Fixture checks list order, same angle tie, height/state, HP,
  actual room floor LOS and OM fallback. Full live frame still needs radar.
- `room-transition-129-radar-control-prefix` composes the exact 127 radar
  producer with 128 mode0, normal Square selection to original Move `10D3A8`,
  and an optional hidden QA walk/run/Square input source. Input waits for EV01
  retirement and two neutral player updates. Motion requires held-axis proof,
  the original Move entry, actual displacement and a successful present.
  Five focus checks and strict Windows C++ build passed. `room-transition-129`
  adds the nine-file radar bridge and actual PSMT8/T32 texture verification.
  Its actual Windows runtime clears 0030A870 and reaches 0013E6E0 at SceneStage35.
- Actual `room-transition-130` restores 13E6E0 base31 rank submission,
  completes the first post-EV01 SceneStep and renders its world packets.
  At 1735 ticks, 1594 presents, pending serial1595 and 1226938 world packets,
  native UI flush stops with renderer_error8 / 002AAEF0, base19 money HUD,
  resource1 entry2 texture item13. Original TBL1 item13 is 128x64 TIM2 PSMT8.
  Worker `event_quit` owns the decoder/verified UI fix. No ready post-EV01
  composite or control injection yet. `analysis/room-transition-130-execution-private.json`
  pins the original receipts. The original 130 focus had an invalid positive
  fixture that forced an uninitialized secondary indicator. The corrected
  base31+retry test passed using the exact130 runtime objects.
- New `room-transition-131-attack-motion` adds focused actual first-attack
  recent hit/target and native Square skill0 motion support, with the SAME
  host frame RNG word. Real PL00 fixture moves through SEQ frames6–8 hit flag,
  resumes bank0/203 and24 sound variation on failure without RNG replay.
  Exact integrated native focus passed all seven checks, including corrected
  rank widget, player target, Square input/motion and SEQ audio. Original
  10D3A8 continuation and 10A438 give-area work was composed in exact133.
- Actual `room-transition-132` integrates the original money HUD TIM2 items
  12/13 through the native sprite sampler. Windows presents the first
  post-EV01 frame, serial1595, with no renderer/GPU/window errors. Inspected
  `analysis/native-opening/132/scene1595-world.png` shows Gene and two enemies
  beneath the opaque original fade. The composited PNG is black. At tick1736
  the next scene stops at 00290250 (SceneStage10).
- Actual `room-transition-133` adds canonical enemy-rate traversal and the
  integrated typed Square path. Tick1736 now completes the first ordinary
  post-event player Move (global count2) and stops later in OM324 handle209
  at 001BFD28 (SceneStage13). No control probe was injected. See
  `analysis/room-transition-133-execution-private.json`. The same source
  with the corrected test fixture, shared attached voice ownership and
  startup recorder is frozen in `room-transition-134-pre-om`, whose
  no-device broad run passes 362 modules and 336 checks (18 skipped).
- Actual `room-transition-134` reaches OM324's original break effect call
  and initializes all three bank0 index1C emitters on tick1736. The attached
  bank2/program10 sound request then stops at 002CBF78 in SceneStage13,
  before the cleanup and next present. Source/build/process/log/capture
  hashes are pinned in `analysis/room-transition-134-execution-private.json`.
  E now also restores 002BECB0 into the canonical room's broken-object table
  used by the roof watcher. The corrected ISO fixture covers state2,
  retry after effect creation, collision disable, both timers and state3
  removal. Positive item-drop 002923E8 remains strict when requested.
  `godhand_upstream` owns actual bank2:10 duplicate/spatial sound,
  `event_quit` owns the same debris asset's EFM3/EMM playback,
  and `event_lighting` owns enemy hit reaction/rank/stun/positioned FX.
  No additional live player input or presented gameplay verified yet.
- Actual `room-transition-135` adds OM324 room-state marking, corrected
  countdown/cleanup fixture, confirmed original duplicate gate for bank2:10,
  and first 0202 positive damage through rank, stun, two impact emitters and
  the original attached bank1:42 request. Focused proof used actual ISO and
  controlled hit, with HP148→145 and Heat +0.8; no live hit claimed.
  The no-device run passes 363 modules and 338 checks with 18 skipped.
  Windows 135 passes the first OM324 handle209 break, completes five more
  OM updates and reaches OM324 handle214/HitArea218 at the same PC 002CBF78.
  Six bank0/1C emitters are now initialized. Both 135 handles are terminal.
  `analysis/room-transition-135-execution-private.json` pins that observation.
- Actual `room-transition-136` composes the true listener distance comparison
  and pending replacement at 2CDFF0, the real R100.SES spatial bank2:10
  path, EFM3/EMM debris animation and enemy state1 dispatcher. The OM voices
  compare actual XYZ with the canonical SoundControl listener, and original
  active/closer nodes suppress new requests. Standalone sound transport proof
  issued two decoded PCM voices, and separate actual ISO tests advanced both
  debris models through all 20 original motion frames. These are scoped
  proofs. Five integrated exact136 checks and the separately linked
  recording transport test pass, including both original OMS placements.
  Actual Windows passes the OM updates (total82221), then stops at original
  0023F028, enemy0202 handle244/HitArea232, state71/sub0, HP74, SceneStage13.
  It still has 1595 presents at tick1736, all rendering error counters zero.
  Both handles are terminal. `analysis/room-transition-136-execution-private.json`
  pins the run. Scoped whole-life debris CPU proof is in
  `analysis/r100-om324-effect-lifetime-136-private.json` (clears emitters tick5,
  sprites tick11, retires two models by tick26). Live visual debris/audio
  remains unverified because the enemy update precedes effect Move.
  The integrated E front-reaction overlay `first-r100-0202-reaction-motion-over135`
  proves a controlled actual-ISO hit's eleven-frame front animation and
  return to idle. It is newer than exact136. Current parallel priorities
  are enemy state71 handler (event_lighting), original enemy-neighborhood
  queries (event_quit), and EM0A started-voice pitch (godhand_upstream).
- Frozen `room-transition-137-pre-state71` composes the eleven-frame front
  reaction and actual EM0A.SES impact/reaction spatial audio. A separate
  recording transport fixture verifies both real impact variants (2A/2B)
  and all three reaction variants (0/1/2) with no device. The composed
  native focus process handle83547 passed all four checks and is terminal.
  No device run started for 137-pre.
  Latest live remains exact136 at 0023F028. Original state71 uses outer
  +2F4=0, selector +2F5=71 and phase +2F6=0. The manager write at 23F05C
  is one byte (`init->enemies[0x540] = 10`), and 276468 returns 0 or 2 from
  actor byte17C3. G worker has a first-move actual ISO proof with 0/20/60
  start frames and returns from the whole Move. Original neighborhood
  queries and 288F00's positive cEma2 consumer are still being combined.
- Actual `room-transition-138` adds the original 0023F028 first Move. It
  advances from handle244 to later 0202 handle248/HitArea236, HP74, outer
  state0 selector1 at original 0020FBB8, SceneStage13 tick1736. Counts remain
  1595 presents and 82221 OM updates, all renderer counters zero. The neutral
  gate has not armed run input. `analysis/room-transition-138-execution-private.json`
  pins the exact run. Source/registry order strongly indicates handle248 is
  R100 row6 entry8 appearance5/dep200 with spawn flags48800000; the next
  Windows QA includes an explicit placement record to verify these bytes.
- Frozen `room-transition-139-pre-near` adds started-voice pitch updates,
  canonical reverse EMS handle lookup, and two no-device recorded audio
  tests in the standard build. All five exact139 focus checks pass.
  `room-transition-140` composes full state71, canonical near/cEma2 damage
  queries, the production bank0:96 attachment/occlusion binding, and the
  diagnostic `QA_ENEMY_PLACEMENT` record. All six exact140 focus checks
  pass with no device. Exact140 is frozen and ready as a base, with no
  live launch. Pending G worker parts are 20FBB8 appearance5, RoomSave flag
  persistence 2736F8/295498, and timed bank1:11 audio variants.
- Actual `room-transition-141` recovers 0020FBB8 appearance5, the short
  00208BE0 tail and shared RoomSave wake flags through 002736F8/00295498.
  Windows moves through handles248/249/250 and stops at 0020FBB8 on handle251,
  stamp18 / EMS row13, appearance9, dependency0202, flags14000004, phase0.
  At tick1736/SceneStage13 it has 1595 presents and no rendering errors.
  `analysis/room-transition-141-execution-private.json` pins the run and the
  latest inspected world PNG is in `analysis/native-opening/141`. The final
  frame remains under opaque Fade and native run input has not armed.
  Four composed focus checks passed, plus an actual-ISO controlled test
  through all 59 wake motion frames and the original front-hit/state71 return.
- Worker `r100-enemy-selector1-app09-over141` recovers appearance9 and 0
  for actual R100 stamps18/19/20. Actual-disc fixture verifies four Moves
  each, typed held weapon0363, original motion/SEQ rows and cooldowns.
  Exact `room-transition-142` composes this and passes all six original-ISO
  focused checks. Windows finishes the actor/FX/door portion and stops at
  cEmWrap_GetPos 00295AB8 in the R100 REL2920 AT1 watcher, SceneStage19,
  at tick1736 and 1595 presents. Actor254/stamp20 was the last Move, with
  no renderer/GPU/post/window errors. `analysis/room-transition-142-execution-private.json`
  pins 228970 nonblack world pixels and a fully black composite. The newer
  recorder's `--capture-series` verifies frame pairs and counts RGB without
  counting alpha. Startup audio flush reports its precise original frontier.
- Local rollback `21a41ad` captures exact142 verified authored source with
  staged whitespace cleanup. Full no-device regression passes 364 modules,
  343 checks and 18 skips. The public branch is still exact125. After this
  commit the shortest live path is correcting the observed R100 AT1 gate,
  then testing complete scene presentation and real pad displacement.
- At exact142 Fade state09/count1/time15, the original scene1596 alpha is EE.
  Original GS blending stays black through scene1602. The scoped CPU probe
  predicts first light at scene1603 and full release at scene1610 if each
  original scene frame completes. The Windows run has not reached these.
- Actual ISO CPU player fixture covers two neutral frames and two original
  10C5A8 runs at rate .5, with live model, node cache, IK, terrain, and solids.
  Blend entry has zero displacement and the next tick moves XZ by about
  (-.00136,+.13589). It uses a controlled spawn and no active enemies; Windows
  has not armed the run probe. See `analysis/r100-player-run-141-evidence.json`.
- `room-transition-143-pre-at1` freezes the exact142 successor with the
  selector3 turn/route and actual-disc controlled 35-frame neutral EMS
  regression. Its QA Scenario-failure diagnostic records the failed slot and
  substage; strict C host, ordinary C++ and QA C++ compiles pass. The frozen
  G worker receipt is `r100-enemy-selector1-selector3-over142`.
- REL2920 counts living stamps19/20 with `movz` on the isDead return and
  waits until neither is alive. The earlier native condition counted deaths
  instead. REL2650 similarly waits for at most one living stamp3/4/5.
  `event_quit` owns the exact gate correction and AT1 caller. The future
  GetPos wrapper uses stamp0; 2DA2D0/131E10 geometry was independently tested
  on actual R100 and archived in `analysis/r100-at1-watch-geometry-evidence.json`.
  `godhand_upstream` owns the subsequent kind0 soft-event core. Neutral
  late camera, scroll and visibility pass a separate actual-disc CPU fixture
  at a controlled room pose; `event_lighting` owns later target camera 13A70C.
- Actual `room-transition-143` corrects both R100 watcher living-count gates.
  Windows clears Scenario/late camera/scroll and reaches 00308BC0 in
  SceneStage22 at tick1736. 1595 presents, 1226938 packets, no renderer/GPU/
  post/window errors. Fade count1, input unarmed, capture hashes still match
  142. `analysis/room-transition-143-execution-private.json` is terminal proof.
  Active likely cause is the new ESP14 0500 visibility registry entry: native
  cObj extent0x4E0 and original 308BC0 visibility mask at +5A0. Verify actual
  allocation/registration and exact handle, then provide a safe typed owner.
  `event_lighting` owns this new live frontier; future target camera is parked.
- `room-transition-144-pre-soft-event` adds verified original 2948E8 suspend
  and resume with real R100 eleven actors and attached weapon0363. The two
  focused actual ISO tests pass, including AT1 and AT2 waiting/strict positives
  with exact survivor thresholds and the original enemy-state motion checks.
  Both exact143 Windows and 144-pre focused jobs are terminal. `event_quit`
  owns true AT1 GetPos/geometry and callback, `godhand_upstream` owns the
  optional kind0 provider; its core/actual ISO test is frozen separately as
  `r100-soft-kind0-over142-delta`. Production kind0 is still pending.
- Actual `room-transition-145` fixes 00308BC0 for registered ESP14 kind0500
  actors through the original shared room-arena aliases. Windows passes all
  post-opening scene updates and reaches Draw stage31 at 0015B0F0. Tick1736,
  1595 presents, 1226938 packets, renderer/GPU/post/window errors zero. The
  stopped actor is handle248, actual stamp8, appearance5, dependency0200,
  30 parts/9 nodes, Trans phase7/Draw phase10, flags250=30. The private
  `analysis/room-transition-145-execution-private.json` pins its raw trace.
  Fade remains at count1 and synthetic run input remains unarmed.
- `room-transition-146-integrated` composes the shared visibility accessor,
  original 308A38 clear and 2C5068 hide, plus AT1/AT2 live wrapper geometry
  and kind0 startup services. Six exact actual-disc CPU checks passed:
  arena/visibility alias, EMS, both soft event kinds and watcher geometry.
  The 146-pre compile caught a local include search assumption in the new
  R100 geometry module; the exact successor uses the relative core header.
  Positive watcher tests cover the original conditions through AT1 setCam
  and AT2 SeCall boundaries; their normal Windows progression remains open.
- Same 146 source model-qa passes actual D3D RGBA and depth checks for full
  FBMSK, original TEST507FD and restoration, using actual texture RGB and a
  controlled alpha fixture. Root owns main.cpp's shared ONEOT FRAME/sampler
  traversal; event_lighting owns 14AC90/14B9A0 command production, event_quit
  audits actual bucket/register state. Build a single exact successor once
  both sides are present. `godhand_upstream` owns first true R100 exit
  callback registration 002C2138 with actual R100 fixture.
- Actual `room-transition-147` clears original actor opacity pass 14AC90 /
  14B9A0 for the real enemy. Windows presents scene1596 and prepares/captures
  scene1597, 1737 ticks, 1231230 world packets, no renderer/GPU/post/window
  errors. Fade state09/count3. The three paired captures at1595/1596/1597
  contain original world RGB beneath black composites, logged alpha FF/EE/DD.
  The final prepared frame is one ahead of presentation because BGM stops at
  002D0C10, SceneStage0. The run input probe remains unarmed. Private proof:
  `analysis/room-transition-147-execution-private.json`.
  Four exact147-proof checks pass (actual stamp8 opacity/material queue,
  visibility and arena). The independent far fixture also proves 46 program2
  batches; the near path proves 94. Exact146-integrated broad pass is 365
  modules / 345 checks / 18 skips. No public push from these snapshots.
- 147 recovers the two original FRAME writes and program2 secondary geometry
  under the same global OT; D3D keeps RGBA under full FBMSK and performs
  TEST/Z as verified independently. Exact source IDs, masks, and waiting
  stamp8/10/11 order are in `analysis/r100-actor-opacity-gpu-evidence.json`.
- Actual `room-transition-148` restores the BGM 002D0C10/002D0CD0 enemy
  predicates against the canonical current RoomSave. The actual ISO roster
  has no override; controlled cases use original 0209→27,0223→46,0220/21/22→1
  priority. `analysis/r100-bgm-enemy-147-evidence.json` pins the focused test.
  Actual Windows presents all tracked scenes1595–1598 with alpha FF/EE/DD/CC;
  four final captures are black. `QA_CAPTURE_PRESENTED` certifies the four
  window presentations. At1738 synthetic stick `(0,127)` selects native
  original player state00/02, then at1739 executes 0010C5A8 on handle157.
  The blend-entry position stays XZ(-1.304341,24.49642) as in the CPU proof.
  Same frame then stops PL01 handle158 at 00104718 (00100530 Move, force
  stage1) before presentation. No motion-presented marker yet. Window/GPU/
  post/renderer error counters zero. Both device runs147/148 terminal.
  `analysis/room-transition-148-execution-private.json` pins actual input,
  render/composite captures and frontier.
- Original 00104718 applies positive player+674 horizontal radial cloth
  force after wind to the same PL01 spring records. Player run writes +674
  from prior horizontal movement ×.04. `event_lighting` owns force recovery
  and actual ISO positive test; prior player-only run fixture reaches first
  logical46 attached sound. `event_quit` froze typed AT1 A00 startup over146;
  the actual ISO watcher reaches later SeCall2:32. `godhand_upstream` froze
  actual R100 JMP0 kind2 registration and A38→2C4548→1FFEB8 adapter through
  post-Fade 2006B8. These disjoint G packages await explicit composition.
- `tools/rebase-source-overlay.py` now automates exact pinned text overlay
  merges. Seven tests pass, including conflicts and hash rejection. It
  reproduced all nine E radar merge files byte-for-byte in under one second
  with fresh G output and no changes to frozen sources.
- Actual `room-transition-149` completes the first running PL01 cloth frame.
  `QA_CONTROL_PRESENTED mode=run handle=157 scene=1599` records real XInput
  mapping and the player's XZ change from (-1.304341,24.49642) to
  (-1.302986,24.36054). Scenes1595–1599 were presented and all five final RGB
  captures are black, with Fade alpha FF/EE/DD/CC/BB. The latest inspected
  world-only PNG is `analysis/native-opening/149/scene1599-world.png`.
  Tick1740 reaches original 0020A178 at scene stage13: enemy stamp8/0200,
  74 HP, body group2 index236, OM304 source and effect2E with power0.
  `analysis/room-transition-149-execution-private.json` pins the execution.
- The completed radial cloth patch uses the canonical PL00+B0 alias. Four
  actual-ISO focused tests pass, including all 40 springs and nonzero radial
  force, plus the full PL01 invocation. The active target camera also uses
  the same typed scene bindings as player logic and shares frame RNG. Its
  actual-ISO half-rate target fixture verifies height1.375, mode1, timer14
  and a single RNG draw across retry. `room-transition-150-pre-enemy` broad
  no-device verification passed 365 modules, 345 tests, the public-header
  check, and 18 explicit skips.
- Actual `room-transition-150` consumes the original OM304 collision.
  Stamp8 stays at HP74, gets cooldown15, and enters outer1/selector11.
  The first unrecovered call is original 0024C0F0, still at tick1740.
  Its actual-ISO fixture confirms the nearest genuine OM304 (OMS row14),
  canonical HitArea ledger, single prefilter RNG draw and that a bank0:0A
  sound retry preserves score, effect allocation and RNG. The composed
  first-damage and camera tests passed. Execution pin:
  `analysis/room-transition-150-execution-private.json`.
- Original selector11 table descriptor 003BF7C0 points to 00258D80.
  For 0200, 0202 and 0203 use one MT draw for the +5F8/+600 resource row,
  frame0 and three blend frames; 276468 yields flags from actor+17C3,
  1595F0 reads actor+424 for attached logical bank1. The typed body ledger
  supplies source+F0 as a one-time turn target. The same frame turns and
  advances the clip; 2705D8 runs at clip completion. Both EM02 clips have
  37 frames and three sequence sound events. Read `mtb3+4` for the frame
  count; the first packed track header at +8 is a different field.
- Actual `room-transition-151` selects and binds the reaction clip, then
  reaches 002CBF78 at tick1740 when requesting the attached reaction sound.
  See `analysis/room-transition-151-execution-private.json`. The next
  frozen build, `room-transition-152`, extends the existing enemy bank
  descriptor checks to actual EM00/02/03 program0 variations. Recording
  transport verifies original MT variation, duplicate suppression, pitch
  and spatial PCM submission for all three while preserving EM0A regression
  coverage. The focused actual-ISO first-damage test also resumes through
  the first reaction sample using the stable sound request.
- Actual `room-transition-152` finishes stamp8's Move and reaches stamp11
  dependency0203 in the same SceneStage13/tick1740. Stamp11 has the same
  typed OM304 HitArea effect2E, power0 and HP74; the old 0200-only guard
  stops at 0020A178. `analysis/room-transition-152-execution-private.json`
  pins the observation. Exact153 extends the common effect and impact
  branches to the three scoped dependencies 0200/0202/0203.
- `tools/inspect-actor-sound.c` can now inspect a named SES from the ISO in
  its own registry. Tested EM00 programs0/1/2 and core programs8D/AA/AB,
  missing-file rejection and the original default CLI. Use it when another
  attached voice reaches a descriptor guard before changing the mixer.
- Actual `room-transition-153` completes the two scenery reactions, reaches
  tick1744 and presents nine tracked frames 1595–1603. The first eight final
  images are black. Scene1603, Fade alpha77, has 222192 nonblack RGB pixels
  in the actual final composite. Its inspected PNG is
  `analysis/native-opening/153/scene1603-presented.png`. Synthetic run
  moved Gene across successive original frames. The stage13 stop is stamp4
  dependency0202 selector71, original attached footstep at 002CBF78.
  Actual EM02 +41C/+420 chooses motion212E00 and sequence2154C0; serial2
  starts at frame60 and the first reachable SEQ row is logical bank0/AA at68.
  Proof: `analysis/room-transition-153-execution-private.json`.
  Exact153 passed 365 modules, 345 tests and both RNG checks, 20544 and
  20534 comparisons on one DLL; this broad suite skipped 18 checks including
  hardware-audio options. `export-progress.py --presented-scene-scratch`
  revalidates matching captures and publishes counts without images.
- Public main `6be81c8` records the first visible R100 frame and synthetic
  movement. Remote SHA checked. Follow-up original footstep overlay
  `r100-core-footstep-over153` passed real ISO recording transport for both
  AA/AB variants across dep0200/0202/0203. It reuses the original spatial
  equalization based on descriptor+10 (25 rather than +12=55), canonical
  occlusion, shared MT variant draw, duplicate age3 and actor-rate behavior.
  Actual stamp4 local ground probes resolve attribute1; remap programs stay
  separate. `room-transition-154` Windows execution and focus tests started.
- Exact154 passes all three focused ISO checks and the native Windows
  footstep, then submits scenes1604–1609. Scene1609 shows the room and HUD
  with alpha11; `analysis/native-opening/154/scene1609-presented.png` is
  the final presented composite. Tick1750 prepares scene1610 with alpha00
  and the original terminal TEST70000, but native renderer error8 at
  0015C928 leaves that frame unpresented.
  `analysis/room-transition-154-execution-private.json` records the error. The sorted UI prefix
  drops depth knowledge at NUMBER and FAN; RADAR depth already works.
- Original NUMBER 2C6550→2C5BD8 reads draw-environment+30 for vertex Z.
  FAN 1430E8→15C410 uses Z0 and the caller overwrites the packet TEST at
  +1A0 with 3001D. Inspect the caller after a packet builder returns.
  Both now update the same depth plane on alpha-tested coverage. The
  original transparent terminal Fade still needs that plane for its alpha
  write. Exact155 Windows run and a separate GPU fan regression started.
- Exact155's standalone fan GPU regression passed full RGBA/Z comparison
  against independent CPU coverage (2562 fragments). Integrated Windows
  still stops at the terminal fade. Its ordered log shows `zKnown0` on
  every resource1 Cockpit sprite and digit. The native depth guard had
  overfit ID2. Exact156 uses the actual shared draw-env +30 for supported
  Cockpit resource1 consumers in the same bank6/depth5. The QA log now also
  records original base IDs. Exact155 private proof is
  `analysis/room-transition-155-execution-private.json`.
- Actual exact156 finishes the terminal fade at scene1610 (`TEST70000`,
  18 sorted groups, renderer result0), presents 1610–1614, then stops
  tick1755 in stamp8's second OM304 collision at 0020B394. The actual
  scene1614 screenshot with fade inactive is
  `analysis/native-opening/156/scene1614-presented.png` and its run proof is
  `analysis/room-transition-156-execution-private.json`. Gene moved during
  the synthetic run and its release. The new collision has HP74, flags
  04000202, outer1/selector11/phase1. Original 20B394 distinguishes selector16,
  and normal 2E writes outer1/selector11/phase0/variant0 before rebinding.
  Exact157 composes this repeated-hit branch with the independently tested
  stamp8 pursuit and stamp11 return-home→selector3 (64 ISO CPU updates).
  Exact157's actual run completed the repeat-hit update and prepared scene1615,
  but native audio failed before the frame was presented. The focused actual ISO
  damage and selector71 checks passed. The private process proof is
  `analysis/room-transition-157-native-audio-private.json`.
- Exact158 retires a started SE node and its actor-model borrow if a newer
  XAudio2 start has already reaped the previous endpoint. The old objects fail
  the new focused test. Exact158 passes five focused checks, presents scenes
  1615–1625 after the audio fix, and stops at tick1766 in the next original
  attached sound request, 002CBF78, stamp3/dep0200 selector71 sequence frame50.
  `analysis/room-transition-158-execution-private.json` pins the actual run and
  `analysis/native-opening/158/scene1625-presented.png` is its latest inspected
  composite. The run used synthetic run input and hidden/muted output.
- Exact159-Square's one XInput-mapped press reaches original 0010D3A8 and
  presents the first attack frame, scene1599. At tick1740, Player Move calls
  00124C30 with flag zero for a live +640 target. It stops before the second
  increasing attack sample, so `motion_presented=0` in the two-sample proof.
  `analysis/room-transition-159-square-execution-private.json` records the
  exact capture series, input and boundary. Exact160-Square implements this
  original liveness check, sharing validation with the attack selector but
  skipping its optional distance/angle stage. Windows now runs through the
  successive original 0010D3A8 frames, completes the fade and presents scene1625
  before the same enemy sound boundary as exact158. See
  `analysis/room-transition-160-square-execution-private.json`. The old dedicated
  proof marker incorrectly checked physical XInput bit4000 against the mapped
  raw Work value80, so its false result cannot establish motion sampling.
- The exact158-derived R100 watcher bundle integrates original AT1/AT2 with
  the same motion camera, registered room audio, and original Scenario-owned
  actor and cleanup routines. Five focused actual ISO tests passed with the
  watcher chain, mono ADX and reaped-endpoint regression. The pinned worker
  bundle is `r100-watch-chain-over158-delta`, validated in snapshot
  `room-transition-160-watch-base`. Live natural trigger and device proof
  remain. The public milestone is still 6be81c8.
- Exact161 combines the target liveness fix, watcher chain and original
  bank1/program28 descriptor for dep0200/0202/0203 at selector71 frame50.
  Native compile and nine focused checks pass. Windows original run input
  clears the sound and stops at stamp19 dep0203 near decision 00262AA8 at
  tick1769. Its launcher was the newer E revision, so strict exact-runner
  aggregation rejected 161. The launcher now checks this before launch.
  Exact162 adds the corrected Square proof input mask
  and a bounded original stick route for first contact, then neutral until
  idle before pressing Square. The separate actual-ISO CPU route
  `r100-navigation-over159-evidence` verifies seven samples at (28000,18000),
  twenty at (0,32767), and two coasting updates, about .644 m from stamp19's
  spawn. Actual Windows exact162 reaches about 1 m from live stamp19 and
  enters Square at tick1767. Original 0010D3A8 presents scene1628, with full
  fade already released. The next scene stops at the same near decision,
  tick1769, before hit or the second presented motion sample. The exact
  capture/launch evidence is `analysis/room-transition-162-approach-execution-private.json`,
  and the latest inspected image is `analysis/native-opening/162-approach/scene1628-presented.png`.
  Exact162 actual-ISO CPU route independently reaches Give4/Take effect7,
  power3 on stamp19. HP remains74 at strict 0020A178 phase0. Two workers
  cover the enemy decision and damage branches separately.
- Local rollback `65faca5` retains the verified approach route and bilingual
  README. Exact162 broad native passes 365 modules and 347 checks with 18
  skipped configurations, and both RNG differentials pass on the same DLL.
  The commit normalizes whitespace in the index; frozen verification inputs
  are unchanged. Public main remains `6be81c8`.
- Exact163 combines the native stamp19 close-range decision, first-enemy
  Take/HP diagnostics and the launcher preflight fix. Windows continues past
  00262AA8 and presents two increasing original Square samples, .749999881 to
  1.49999976, against target handle253. At tick1770, another enemy (stamp8,
  dep0200) stops 0020A178 from the real OM303 effect2E/power0 ledger. Stamp19
  still has HP74 and no player Take event in the Windows run. Exact capture,
  native samples and matched launcher are in
  `analysis/room-transition-163-contact-execution-private.json`. Latest
  screenshot is `analysis/native-opening/163-contact/scene1629-presented.png`.
  The independent `r100-stamp19-hit-over162-delta` uses the real pair and
  reduces HP74→71 with two original RNG advances in the CPU fixture.
  `event_quit` owns its post-hit caller, `event_lighting` owns actual OM303
  admission; both touch distinct sections of game_enemy_damage.c. Existing
  exact163 audio passes all seven CORE64 variants in the recording fixture.
  After composing these, prove Windows contact and damage before publishing
  the next public milestone. `godhand_upstream` owns the independent original
  PL00→PL01→OM300 exit path, including dynamic resource release.
- Exact164 combines the stamp19 damage/impact/sound/reaction implementation
  with OM303's actual zero-power repeat reaction. Full native plus both RNG
  checks passed. Actual Windows clears the OM303 collision and reaches
  stamp20 dep0200 selector6B at 0023B968 on tick1770. It presents scene1629.
  `analysis/room-transition-164-verification-private.json` and the separate
  execution proof pin the build and run. The isolated actual-ISO punch can
  hit twice, 74→71→68, while the live fixture still stops before contact.
- Exact165 includes all five original selector6B motion rows. Windows now
  presents 1631 frames and stops tick1772 in the original 02A2 actor Move,
  002856C0, after another enemy's scenery reaction reduced its HP500→499.
  `analysis/room-transition-165-stamp20-execution-private.json` records the
  live boundary. `event_quit` owns the original 288570 heavy state01/01.
  Exact166 separately includes the authenticated 6B SE 0A/0B and the scalar
  1F7FB8 cosine return, preserving the VU polynomial output even when the
  unused sine radical cannot be reconstructed. It also includes save boot
  header reading and small startup telemetry. Exact166 Windows build and six
  focused tests pass. A separate no-input Windows run with a synthetic
  original-format header in a real scratch profile presents 172 boot frames.
  It reports slot mask8, boot error10, Work584 bit4, Work588=C0000000, and
  leaves the input unchanged. `analysis/mc-boot-save-header-window-166-private.json`
  pins the build, real process result and filesystem input.
- Native mcport Boot phase2 reads the real named Windows save file in the
  original open/read/close order, consumes its first 0x400 bytes and checks
  the original binary32 0.1 version. Valid, missing and old-version actual
  filesystem fixtures pass, as do 365 modules/348 native checks (17 skipped)
  on `r100-mc-boot-read-over164`. Private source and probe fingerprints:
  `analysis/mc-boot-save-header-private.json`. The full original cMcLoad reads
  0xB400; 0x20..0xB110 is the same 0xB0F0 checkpoint layout (CoreSave/scene/
  tail). The original checksum starts at 9BE6FA3B72AFDA1D and XORs 64-bit
  LE words from 0 through B108 exclusive, stored at B110. The bytes B108..B10F
  are outside the checksum by original design.
- Exact167 restores the heavy 02A2 actor's original 01/01 reaction and both
  parity motions. In Windows the player approaches the same R100 enemy and
  the native Square animation advances through consecutive visible frames.
  At tick1776 there are 1635 presents and 1303779 world packets, with zero
  renderer, GPU, postprocess or window errors. The next original call is
  periodic weapon lookup 002DDAB0, stamp19/dep0203/handle253/phase1. The
  target is still HP74 before actual player contact. See the private
  `analysis/room-transition-167-verification-private.json`, the corresponding
  execution proof and the hash-checked scene1635 capture under `analysis`.
  This snapshot passed 365 modules, 349 checks and both same-DLL RNG runs.
- Exact168 binds the production HitArea pause owner at 003BF190/194 through
  the canonical object pool and seeds it once from the patched ELF, where
  both words are zero. Four focused tests pass. This prevents the unbound
  pause owner from stopping the original contact pass at 001FE348. The next
  actual Windows run still needs the original weapon lookup and caller.
- The independent selected-save prefix `mc-selected-restore-prefix-over166-delta`
  reads and verifies a complete 0xB400 record. Its filesystem fixture covers
  absent, truncated, corrupt, old-version and valid records. The valid case
  applies original stage work, CoreSave, room pages and player pose before
  the strict Heat call 002A9BF0. The title caller and original cMcSave UI/write
  remain separate production work. The exact169 composition with HitArea
  verifies the unchanged preimages and dependencies before native testing.
- Exact171 binds the same scene registry and actor resolver into enemy
  Move, restoring periodic weapon lookup and the original close attack
  decision. Windows reaches tick1777, scene1636 and 1305926 world packets
  with zero graphics or window errors. The target has HP74 and naturally
  selects state00/15 phase0 at 0021A538. The presented player motion sample
  is 6.75 and the next 7.5 sample is prepared. Private execution evidence
  `analysis/room-transition-171-weapon-execution-private.json` pins the run.
  Exact171 also passes 365 modules and 348 checks (18 skipped). Local
  rollback `e8ed8ac` contains exact167; public main is still `6be81c8`.
- Exact174 composes the original 0021A538 attack with the real SEQ effect
  records and exact 002C7F00/002C8978 native producer. Actual EM02 row6B0
  records its bank58/index2D request at frame1. The native fixture can reach
  the following original consumer 0014FB48, which remains under recovery.
  The other exercised actual EM02 row6A4 returns through 64 original Moves
  with canonical Give4 active at samples33/34. Exact174 Windows executes the
  player's original Give/Take contact at tick1778, HP74→71, but a different
  actor (stamp20, dep0200, row03DC) stops on its bank0 program8D request at
  002CBF78 before that frame can be presented. Both focused checks passed.
- Exact175 adds the authenticated CORE8D descriptor/PCM and advances all
  five original stamp20 motion rows in the no-device fixture. Actual
  Windows presents the hit and HP change in scene1638. At tick1784 it has
  1643 presents, 1320495 world packets and zero renderer/GPU/post/window
  errors. The next call is OM324's 00198CE0 destructor in 0030F650 actor
  Trans (SceneStep31); the last Move handle is unrelated. Exact177 adds
  the three corrected motion retry fixtures and reproduces the same
  Windows result. `analysis/room-transition-177-first-hit-execution-private.json`
  pins the two adjacent frames, original Take and exact HP subtraction.
- Exact179 ports OM324's live 00198CE0 mode3 call after the original
  secondary-registry detach in 0030F650. Actual Windows now passes it and
  reaches tick1806, 1665 presents and 1364977 world packets, all renderer/GPU/
  postprocess/window counters zero. The original next call is 00262AA8,
  stamp20 dep0200 handle254, 00/00 phase1, distance²41AC99F0,
  flags16D0=04000402/16D4=08000000. The exact177 first-hit proof still holds
  in exact179. `analysis/room-transition-179-om324-retire-execution-private.json`
  pins the run.
- Exact181 verifies stamp20 dep0200's original 00262AA8 near decision and
  still shows the same hit at scene1638. Windows reaches tick1808 and 1667
  presents, with 1368857 world packets and all render/window error counters
  zero. It stops at the first enemy's attached voice call 002CBF78, stamp19
  dep0203, handle253, state00/15. The local execution proof is
  `analysis/room-transition-181-stamp20-ai-execution-private.json`.
  Exact184 adds the actual ISO EM03 4/5/6/7 PCM and attached request
  diagnostics. Windows passes the earlier voice stop and reaches tick1809
  and 1668 presents, still preserving the verified first hit. Next stop is
  the now-armed stamp20 dep0200 decision at 00262AA8, flags04200402 and
  distance² bits41B04A88. The local proof is
  `analysis/room-transition-184-audio-composed-execution-private.json`.
  Exact187 combines the actual ISO rank1 2630F0 facing/attack-radius gate
  with the independently tested regular EMS manager and mode3 retirement.
  Windows build and four focused combat/Trans/room-death/Event Clear checks
  pass. Exact187 actual reaches 00291010 at the same tick1809/present1668 on
  stamp20. Its execution proof is
  `analysis/room-transition-187-active-and-retirement-execution-private.json`.
  Late EM03 CORE 85/87/A0 and player Take/fall/get-up are verified in separate
  actual ISO fixtures. The cumulative exact187 overlay is
  `r100-player-hurt-core-audio-over187-delta/receipt.json`, SHA256
  6ae8a3fd2319acfb2db10f937bc7317beb332927b09dcabbccf3eadec0d8bca3.
  Peer-query source and tests from exact187 are now integrated with those
  verified Take/fall/get-up and audio paths. The next unified replay can
  exercise them using the same verified Windows build with a fresh
  gameplay scratch cohort. First 0202 lethal Take remains active work.
- Exact169 passes broad native verification for the complete selected-file
  load prefix. Exact170 builds the ordinary Windows executable with Heat
  and next-room restore. Exact172 directly exercises the selected-file
  test through `build-native.py --focus memory-card`. Exact173 connects
  the title Load callback to original cSaveLoad 002BF268 and its distinct
  owner at 005F38F0, resolved from ELF 003C2648. Focused cursor and card
  tests pass. Actual load-mode task scheduling and UI remain open.
  Independent G-only work also verifies the door, clocks, vitality and
  idle stereo restore, plus normal 0xB400 serialization and slot19 write/read.
- Exact176 connects real task slot2 and the mode-specific fades/ID family,
  reinitializes the same card after boot End, and includes save write/restore
  in the build. A Windows test with an isolated valid synthetic save reads
  its boot header, reaches R020 and chooses Load (mode3 phase2 sub20), then
  stops on original bank2 program15 at 002CB8A0. The save is unchanged.
  Exact178 combines that original R020 sound with slot scan, header and
  first save list recovery. Five focused tests and the Windows build pass.
  Actual Windows reaches McLoad mode1/fade phase2 at tick359 with the same
  isolated slot3. The first Load UI render stops at 002B1300, an original
  inline controller icon drawing from the global language texture. The
  stop precedes the card scan and no new MC frame is presented.
- Exact182 adds original inline controller icons, selected 0xB400 I/O,
  checksum and typed restore, Load-specific fade and task exit, and the
  original loaded-room Door handoff. The five focused card/door checks pass.
  Exact183 actual Windows reads the isolated slot3 header and presents 59 MC
  frames overall. At tick378 it stops preparing the first save list frame at
  original 002B0028 on message 2006 (source57). The record retains its original
  SHA256. The local execution proof is
  `analysis/room-transition-183-title-select-qa-execution-private.json`.
  Exact185 restores B602 palette selection/B301 reset and presents the real
  title Load list, 66 MC presents at tick385. A test save with all-zero RTC
  selects empty slot0 by original ordering, then stops on a menu cue.
  `analysis/room-transition-185-title-list-execution-private.json` pins it.
  The active title event0 stereo restore is in the host and passes original
  ISO ADX decoding through the recording stream. Exact186 adds phase7 and
  verifies no-slot/corrupt/cancel routes, fade/card End and cancel without a
  Door request in CPU fixtures. Its real RTC fixture selects slot3, and
  Windows reaches the nonempty row's original item49 separator at 002AAEF0.
  Exact188 adds the actual ISO 128×128 TIM2 PSMT4 to the ordinary sprite path
  using the existing decoder. Windows and four focused native checks passed.
  Actual Windows selects slot3, reads and verifies the full B400 record,
  applies the typed state and reaches Load exit phase4 at tick509. It
  presents 190 MC frames, all renderer/window errors zero, room0020 and
  restored next room0100. The requested capture range stopped QA early at
  the first resumed non-world title frame. Exact189 uses a single later
  capture and reaches Room0100/Main state3 at tick521, Load phase5, 218
  total scene presents and zero render/window errors. The next original
  call is 0030D8E0 before any R100 world packets. Its execution proof is
  `analysis/room-transition-189-title-world-execution-private.json`.
  The supplied synthetic slot3 is byte-identical before and after. Original
  44AD90 selects the same eight costume model/motion pairs as boot.
  The case3 adapter now uses that shared loader and publishes CoreSave
  AE/AF after both reads (001FC100). Actual ISO tests confirm an in-place
  costume2 reload with both original sleeps, one DVD token and no new
  heap allocation. Its Windows replay is pending.
  `tools/prepare-title-load-qa.py` creates a fresh synthetic QA profile with
  valid date and checksum, refusing to replace an existing profile.
  In-game Save mode0 G fixture now reaches original Control 3F78 after
  slot2, the five-frame release gate, McFile.dat, ID DispInit(0) and fades.
  Its receipt is `mc-save-entry-over185-delta/receipt.json`, SHA256
  a9b1a7ccf21897c29950f90ee39722d4388affd867121e36fda05a48af7ff751.
- R100 teardown fixture now retires 231 actual actors, including all 69
  cold OMS entries and the four runtime tutorial actors, with original
  deferred holder unload. An independent native fixture verifies the first
  enemy death and full native retirement for weaponless 0202 and 02A2. The
  actual ISO fixtures verify original manager unlink, RoomSave HP write,
  mode3 sequence release and storage compaction. The G-only production
  adapter for original Event Clear 296818 to 2908C0 and 290770 passed strict
  compilation and regression. Its frozen receipt is
  `r100-enemy-wiring-over181-delta/receipt.json`, SHA256
  e8f432c4869915c91e757698c9076d66d63b6ee11addbae3fb3007bcb71dd1b7.
  Integrated in E and verified in the exact187 focused composition.
  Full active Event Clear, armed actors and a live room transition remain
  open. A separate actual ISO 02A2 death-mode proof runs its original
  animation and fade through 290770 to physical retirement, with audio
  recorded in the fixture. This route does not cover the first 0202 enemy.
- The original room exit dispatcher now has actual combined CPU proofs
  through all five OM303, ten OM304 and eight OM305/307 after 156 SCP, PL00,
  PL01 and three OM300. G receipt `r100-om305-307-retire-over155-delta`
  stops at the next OM30A marker. The test adds the next unknown type before the retirement
  pass to prove the supported actor frees. No production host bind or live
  room transition is claimed yet. Public main remains 6be81c8.
- `tools/export-startup-capture.py` writes an RGB PNG from hash-checked
  presented RGBA evidence. It regenerated scene1603 byte-for-byte and
  rejected a missing presentation; output is local and never overwritten.

- Previous public main was 5e94688824d754b2f99ec94e9a6dec6e49ac7aa8. Snapshot
  room-transition-115 passes 316 C modules and 340 checks, two independent
  ADX comparisons, hardware-muted audio/movie, and same DLL RNG 20544/20534.
  Actual Windows completes the original R100 EV01 first camera cut and reaches
  cut1/frame0, 632 ticks, 512 scene presents, 134036 world packets, all
  renderer/GPU/post/window errors zero. Stops at original 002B6930.
  `analysis/room-transition-115-verification-private.json` and
  `analysis/opening-visible-115-private.json` pin exact run and the visually
  inspected final compositions at scene408/457 after original Fade.
- Local rollback 721fa9d uses exact snapshot room-transition-117. Full 318
  modules and 340 checks plus same-DLL RNG pass, aggregate
  `analysis/room-transition-117-verification-private.json`. Actual Windows
  passes the cut1 actor Move cycle with original follow, Bust and pendulum.
  Still632ticks/512presents, next main 00151398 material at EL01 handle233,
  node15/mesh15 drawphase4 SceneStage31. Zero renderer/GPU/post/window errors.
  Public main remains115. Current E has later work and independent enemy WIP.
- Latest 118 snapshot integrates actual EL01 direct64x64 PSMT8 TIM3 transfer,
  stage mode1. Three focused actual ISO tests pass. Windows completes the
  second cut and reaches cut2/frame13,751ticks/631presents/228276world packets.
  SceneStage17 stops original2B61B0 at emitter6/serial309/mode9474/class26
  step2, no renderer/GPU/post/window errors. Both processes terminal.
  Actual characters and changed poses visible in final composites513/600.
  Private `analysis/opening-cut1-118-private.json` and PNG in
  `analysis/native-opening/118`. This is local actual + focus proof only.
  Exact worker delta `el01-tm3-direct-117` validates all4096 pixels, cache
  identity, actual node15 material and all nine actor references, preserves
  earlier 910848-pixel R100 and EL0D cases. Worker now owns exact2B61B0.
- Earliest full-game path remains later EV01 cuts, original Quit and Event
  return, then actual input/combat and save/scene progression. Parallel
  `enemy-production-116-delta` includes74 paths and346 modules, six focused
  checks. Canonical 294CA0 belongs at original2972B0 on Event retirement.
  Worker now has positive 202 frames1..131 through shared 1501D0/159FC8.
  `actor-fixed-y-axis-116-delta` pins standalone shared hierarchy/FinishModel/
  IK fix and exact ISO tests. Next original phase2 at frame132. Full live
  post-Event gameplay pending.
- Public batch gate is now in local721fa9d. Same1076-file index took93.803s
  old and0.539s new with identical output and status. Local 1081-file gate
  and76 workflow tool tests pass. Installed skill directory is a junction
  to this E: skill; edit the canonical project copy once.
- Older public86 world-under-opaque-Fade checkpoint lives in
  `docs/PROGRESS.md`, `analysis/room-transition-86-verification-private.json`
  and `analysis/native-r100-world-layer-86-private.json`. Keep earlier
  incomplete and later authoritative receipts distinct.
- `room-transition-118a` integrates actual TEX1=60 linear sampling and known
  Message depth handling, plus the first shared fixed-Y actor axis leaf.
  EV01 glyph125 and shadow both discard; positive glyph14 matches independent
  RGBA+Z. `build-windows.py --target scene-message-qa` builds the no-device
  actual ISO test. It passes along with five focused native tests. Windows
  actual rerun reaches the same 751ticks / 228276packets / 2B61B0. All three
  processes are terminal. The target and test are part of the exact118a source.
- `room-transition-119` completes original cut2 and enters cut3/frame0, the
  fourth camera cut. Actual patched ISO native run: 781 ticks, 661 scene
  presents and 238552 world packets, all renderer/GPU/post/window errors zero.
  SceneStage17 stops original 002FBEC8 on emitter0, serial339, mode9475,
  class0, stage5; ESP36/step10. Startup and six focused tests are terminal.
  It integrates EV01 bank6 index3 class1A actor-part transforms and their
  240-frame borrow retirement fixture. The exact source also contains the
  batched staging tools. Reports under G:`verification/room-transition-119`
  and `verification/room-transition-119-focus`. Local commit remains117.
- Independent release and enemy lanes continue ahead of the native run.
  `event-normal-release-over118-20261111-110342-420582` covers the original
  release through the 2972B0 enemy call; `event-quit-effects-117` supplies
  REL5478/2FA310 and lifetime gates. Keep current effect and actor code during
  composition. `enemy-decision-381-116-delta` extends the 367 fixture through
  the original decision and to frame382 sound SEQ bank1/program0011. Work+55C
  is already written by the canonical frame owner. Live player 262AA8 pending.
- `tools/inspect-effect-source.py --event 1 --index 3 ... --all-rows`
  inventories several bank6 groups with one ISO read. Actual groups3..9 contain
  15 rows in six groups and an empty index7. Row bounds, one-based table indices,
  group order and sparse slots have regression tests. Private typed metadata
  `G:/middle_thing/godhand_windows/event-research/opening-integration119/ev01-est-groups3-9.json`.
  The worker's later actual-ISO fixtures cover cuts4..9, pre-identifying the
  shared original 002B61B0 dependency at cut4 frame0 and cut9 frame100.
- `room-transition-120` is the newest actual native run, 875 ticks and 755
  scene presents, 277432 world packets, zero renderer/GPU/post/window errors.
  It completes cut3 (fourth) and enters cut4/frame0. Exact stop 002B61B0,
  SceneStage17, emitter0 serial347, bank6/index5 class26, step2. Cut3 restores
  all four world sprites, actual 2FDE60 depth bias and direct 128x64 PSMT4 TIM2.
  Reports G:`verification/room-transition-120`. Actual native run is terminal.
- `opening-release-tail-over119-verify` composes normal release, original FX
  Quit, borrow guards, post-enemy tail and original R100 EndSoft. Five targeted
  original ISO checks pass across 323 native modules, G:`verification/
  opening-release-tail-over119-focus`. These owners have not yet executed in
  the normal native opening. Need non-FX component Quit providers and production
  enemy binder. Keep these distinct from the latest actual run120 and E WIP.
- `opening-playable-path-over120-verify` composes 120, release tail, and the
  production enemy overlays through actual enemy fixture382. Main2972B0 calls
  the same 294CA0 native service as the original cold-entry gate. Six focused
  actual ISO checks pass, 353 modules. `opening-enemy-resume-over120-verify`
  adds original 2948E8 with actual vtable leaves 275308/2A9350 and the typed
  held363 relation, plus the canonical attached SEQ adapter with a native
  enemy voice owner. Three focused actual ISO checks pass. EMS tests 11 actors
  and held363 have only suspend bits cleared. Exact changed sources copied to
  E; superseded partial live edits backed up in G `event-research/
  opening-integration119/live-before-release-sync`. The living-choice383
  delta is independently proven but awaits a typed production player+698
  binding. The first real post-Event gameplay frame remains unverified.
- Latest actual `room-transition-121` completes the fifth cut and enters
  cut5/frame0. 1017 ticks, 897 scene presents, 332780 world packets, no
  renderer/GPU/post/window errors. SceneStage13, last actor Move handle232
  EL00 kind0600 state0004, wrapper frontier00149EB8. Independent actual
  `room-transition-121-control` (120 plus only the cut4/9 effects) stops at
  the same address and identical counts. Both processes terminal. Worker
  reproduced the underlying 001F7DA0 Euler leaf for EL00 part14 with the
  actual ISO focused fixture. Accessory Move now forwards model.frontier in E.
  `room-transition-121-focused` passes actual ISO model Trans, Event actors
  and Event effects. Native 202/2A2 Trans is 14A3E8; 14EA50 is VT+58 motion
  dispatch. Actual VT+30 culls 2684A0/288D40 verified with independent flag
  paths. Shared enemy shadow/cockpit VT+38 28EDD0 remains separate.
- `room-transition-121-quit` additionally freezes the four non-FX Quit
  leaves from `event-non-fx-quit-over120-delta` and the nested frontier fix.
  Worker focus verifies original light reset/preset, filter, scroll suspend
  mask +38 and visibility mask +58, and message work-ID recycling. Files are
  in E. Actual full opening still stops before Quit; validate actor-specific
  effect detachment before normal original destructor if its guard trips.
- `enemy-reposition-387-116-delta` follows the living-choice383 proof and
  continues real 202/20A through frame387, then actual bank0/program008D at
  2CBA48. Existing production sound can handle the standard bank route.
  Neither 383 nor 387 is in exact121. Production can bind known NULL +698
  from the same original107E40 evidence used by the player frame, rejecting
  unknown positive tokens. Worker now prioritizes first Move 2A2/held363.
- `room-transition-122` integrates the original 1F7D48/1F7DA0 signed conversion
  range and the enemy383/387 delta with the typed known-null PL00+698 binding.
  The Euler focused actual-ISO test reaches all 1089 ActorMove frames and
  verifies exact pre/post part angles at cut5 and cut8. Enemy383/387 composition
  passed four focused actual-ISO checks. Source and fixtures copied to E.
  Actual Windows completes the sixth cut and reaches cut6/frame29, 1183 ticks,
  1063 scene presents, 503526 world packets, zero renderer/GPU/post/window
  errors. Stop 001F7EF0 in PL01 Move100530, child stage1 before forces/angles.
  All mentioned builds/runs terminal. Selected final compositions are in
  `analysis/native-opening/122`; raw originals and receipt are under
  G:`verification/room-transition-122`. User requested screenshots in chat.
- Final cut9 original ISO probe finds zero actor FX borrows from fade start,
  including at REL5478 completion; the remaining source-only borrow clears
  on ordinary FX frame3, before phase8 free. Keep production guards. This is
  G:`event-research/non-fx-quit-over120/cut9-quit-borrow.log`, an isolated
  fixture with real sources/camera and fixed cut-start actor poses.
- Latest actual `room-transition-123` integrates PL01 force sine at original
  1F7EF0 using the verified equal SDK VU kernel. Actual ISO negative-radical
  regression fails with exact122 and passes both signs and four FEnv modes
  after the change. Windows completes cuts6 and7 and enters cut8/frame0,
  1352 ticks, 1232 scene presents, 688815 world packets, zero renderer/GPU/
  post/window errors. SceneStage13 stops original 002B6DA0, actor0630 handle239,
  active tail+4D8. Native run terminal. Worker restoring original hand mesh
  selection using part27 local Euler X/Z and original right/left names.
- `room-transition-123-2a2-full` adds actual mixed EMS updates through the
  same room actor resolver, SEQ/effect owners and typed held363 relation.
  Three focused ISO checks pass. Real R100 fixture covers two complete 2A2
  and held363 Move returns; later close camera/LOS/combat remain unverified.
  Sources copied to E. Native123 does not contain the final 2A2 continuation.
- `tools/freeze-source.py` now consumes both pinned worker SHA pair formats
  directly, records the original receipt name/hash, and rejects a changed
  predecessor before copying. Actual Euler overlay produced the same entire
  source hash map as122; stale predecessor rejection left no new directory.
  Workflow suite passes 11. Included in 123-2a2-full and E.
- Latest actual `room-transition-124` restores `2B6DA0` hand-mesh selection
  and completes cut8/frame0 Moves, then stops in render SceneStage31 at
  00151368, handle240 probable EL31, Trans7/draw7, node0/mesh0, 30 parts,
  4 nodes. Same 1352ticks/1232presents/688815 packets as123 because frame
  was not presented; child updates advance861→862. Actual process terminal.
  Queue rejects unwritten/missing material. Original 148690 skips TEX0 write
  for memberFF; determine real TME/primitive before choosing render path.
  Worker event_quit owns this. Hand runtime and v2 fixture receipts
  `event-0630-hands-over123-delta`, `event-0630-hands-over123-fixture-v2-delta`.
- Exact123 full regression stopped at stale `test-game-effect-sprite` which
  required all finite 2FDE60 depth biases to fail. E fixture now tests real
  finite bias against a double geometric projection, outside cull and NaN
  strict atomic rejection. Actual ISO test with exact123 C objects passes.
  Exact124 source carries the first test attempt; `room-transition-124-checkpoint`
  overlays the corrected final test plus hand v2 and R100 checkpoint.
  Re-run full suites for a local rollback before staging.
- `r100-checkpoint-over-123-delta` proves exact 2C05B0(dst,0,NULL,NULL)
  at original R100 REL9F8 bypasses wrapper gate, uses canonical stage.work_area.
  Rebased on124 without conflict and included in 124-checkpoint. Additional
  actual R100 `r100-counter-live-over-123-delta` proves positive REL1028/10F8
  with typed actor manager and real registered fiber.
  The exact 124-checkpoint composition passed five focused actual-ISO checks
  including corrected sprite bias and hand v2. Changes synchronized to E.
  `room-transition-124-r100` adds the counter; both focused checks passed
  and its three changed paths are synchronized to E.
- Full exact `room-transition-124-r100` now passes 354 C modules, 349 test
  steps, muted audio/movie, both independent WAV comparisons and same-DLL
  RNG 20544/20534. Native logs live in G verification/room-transition-124-r100-full
  and the report is in the frozen root analysis. There is no new public push.
- `room-transition-125` adds the exact core `event-0631-display-base-over124-delta`
  and host adapter for EL31 raw FF. 154DA0 reads the unloaded original TEX0
  entry 752B08; 148690 leaves it zero. The 1x1 CT32 samples the previous
  completed frame's 30B870 display-copy pixel at GS base zero. Original
  30AF30 submits the scene OT first, then copies the display via 30B148.
  For the default NTSC copy use p00/2 + p01/4 per RGB channel, truncating
  each term. TEX0 TCC0 uses vertex alpha. Strict D3D C++ model/startup builds
  and scalar test pass. Hardware model fixture and live run still pending.
- Exact125 includes `enemy-marker-over124-r100` (16 receipt-verified paths),
  actual ISO positive 28F108 and 28F5B0 markers, actual TIM2 palette, 15BCF0
  projected quad and explicit TEX1 in the same world ordering table. Six
  native focus tests passed on the pre-125 composition. Full integration
  still requires the actual post-opening path. Watchers `r100-first-watchers-over-123-delta`
  are G-only while rebasing after marker, with original AT3 SetEm pending.
- Worker pair receipts may explicitly use a null base for added files.
  Freeze verifies absence before applying such a file and still refuses
  an existing predecessor or missing/invalid hash field. All 11 workflow
  tests passed. Exact125 contains the tool update.
- Material worker confirmed 154DA0 emits TEX0 A+D at memberFF, sourced from
  747BB8 + B0*255 (752B08), and 148690 leaves it unchanged. PRIM7C/7D has TME
  enabled. Use actual table and GS evidence to resolve it, not a plain
  untextured draw or blind reuse of the previous packet texture.
- Verified-source staging uses a batched Git hash only when snapshot and live
  attributes agree without external clean commands. Otherwise it uses the
  original per-file path. For 1,000 exact117 inputs, 101.489s became1.315s
  with identical object IDs and unchanged index. Ten workflow tests pass.
  Private benchmark G:`tool-tests/stage-verified-batch-117.json`; overlay
  `tools/stage-verified-snapshot.py` and `tests/tools/test_project_workflow_tools.py`
  into the next immutable snapshot. This is a local tool change pending commit.
- Enemy worker `enemy-multiframe-367-116-delta` advances exact R100 202/20A
  fixture through367 Move returns with real clip displacement, periodic
  navigation and phase transitions. Seven actual ISO checks pass. At368 it
  reaches original2705D8 AI choice, now under recovery. This supersedes part
  of the shared axis leaf and requires precise provider merge later.

## Current native EV01 integration

- 101 is fully verified on the exact frozen source. At 503 ticks the real
  disc run reaches Event.rel `00000DF8` for EL01 with EL00 32 parts and the
  original PL01 attachment live. 14 R100 frames follow the 369 title frames.
  `analysis/room-transition-101-verification-private.json` pins 303 C modules,
  330 checks, hardware audio/movie, both independent ADX WAVs, and both RNG
  checks. Original holder state1 now polls the same DVD and sound owners.
- 102 clean actual 507 ticks, 18 R100 frames, 31,545 world / 119 post / 135
  sprite packets. Four original rows plus EL0D attached, next EL0B at `0DF8`.
  Same-source three-test native focused report under
  `G:/middle_thing/godhand_windows/verification/room-transition-102-focus/logs/native`.
  `build-native.py --focus TEST` rebuilds the full native ABI, only runs the
  requested manifest tests and writes a separate `focused-passed` report.
- 103 actual 507 ticks, five rows initialized, first real EL0D Update
  `002B6930`. 104 runs texture scroll, mode4 FollowParent using the seven
  existing part edges, hierarchy and tail. Actual now reaches original model
  Trans `0014A3E8` (stage31, last Move still EL0D handle236). No draw error
  from Windows renderer or cleanup; unfinished exit4 is expected.
- 105 actual reaches EL0D material resolution `00151398` at node0. EL0D
  has one actual TIM3 format6, 128x128 PSMT8/256-color CLUT; Ghidra proof
  `analysis/event-el0d-psmt8-106-ghidra-private.json` confirms 151168's CT32
  half width/height transfer and 16x16 CLUT. 106 shares PSMT8/CSM1 mapping
  with stage/T32 and verifies all 16,384 EL0D pixels independently.
- 106 clean actual 512 ticks, 23 R100 frames after 369 title frames,
  39,720 world / 154 post / 180 sprite packets. All nine opening actors
  and EL0D complete through the original task, event1 state3/phase0 flags193,
  canonical fade9/time15 and real MotionCamera init. Next main ELF `00296D14`
  before first PLAY move or a visible cutscene frame. 5/5 focused native
  checks pass, including actual TM3/ID/Actor/MotionCamera/DVD. Exact snapshot
  and full/Windows scratch are `room-transition-106`. Full build and 330
  checks across 305 native modules, hardware audio/movie, both ADX WAVs and
  same-DLL RNG passed. Private aggregate
  `analysis/room-transition-106-verification-private.json`, exact local
  checkpoint `554ddd8`. No public push yet.
- The 106 commit review keeps original PLAY and visible fade progression on
  the critical path. Enemy ownership and Event quit can advance independently.
  `room-transition-107b` wires Play Init and Move and routes the active
  MotionCamera. The exact Windows run enters cut 0 frame 0, event state 3
  phase 1 flags 197, then stops at main `002FA350` before a new present.
  Loading remains, with 23 prior R100 frames and no renderer/GPU/window error.
  All 13 focused native checks passed. The initial composition failed because
  the ActorPlay receipt omitted the shared direct 157568 helper. 107b takes
  the verified C/H only from `enemy-2a2-direct-motion-03-delta`; pin provider
  inputs as well as the files written by a worker.
- `room-transition-108` Windows passes the original scaled emitter clock
  at 2FA350 and advances to the actual first type12 allocator 2FACA8 in the
  same cut0/frame0. It retains both live rates and centiframe quantization.
  The first fractional timing fixture used a retired emitter. 109 corrects
  the test's lifetime and adds `event-esp12-move-109b`, whose frozen actual
  ISO tests prove both real initial bank6 particles through 60 Move steps,
  retirement and destruction. Type12 Trans captures scene color at its own
  OT position and draws the framebuffer warp. Keep its original ordering.
- 109 actual creates 14 new type12 particles, from 10 existing to 24 total,
  then reaches the same allocator for a different class. The 110-diagnostic
  Windows run prints `QA_EFFECT_FRONTIER` with mode9472, slot5, serial17,
  class20/0x14, emitter step5, before ESP allocation. Each run is at 512
  ticks with 392 presentations, 39,720 world packets and zero GPU/window
  errors. No visible original opening yet. Focused 109 effects suite passed.
- `event-esp12-trans-110b` is the frozen type12 producer with real fan/capture
  pairs in bank4 depth10 and actual TEXA=0x80, alpha expansion TA0 and AEM=0.
  Original LIFO runs capture first; same serial+slot guard protects its borrow.
  Root 111b includes CPU capture of eight strips and D3D fan over same depth
  with RGBA alpha masked. The linear repeat capture leaves row0 unavailable
  because of an unsampled external GS row511. Warp validates its entire T
  range before GPU draw, so it cannot read that row. Independent
  `G:/middle_thing/godhand_windows/tests/scene-warp-independent-111/fixture.log`
  compares all 512x448 color/depth outputs for nearest and linear, GEQUAL
  and alpha/Z masks. Five 111b focused checks pass, and all five GPU fixture
  source hashes match 111b. 111b actual repeats the confirmed type14 frontier.
  111b full stopped at the pre-existing SceneStep camera fixture because
  the missing-provider error category changed. 111c restores that fallback
  unless a distinct live MotionCamera is bound. The repaired actual-ISO
  scene-step fixture passes and 111c Windows again reaches type14 at 512
  ticks, 392 presentations, zero GPU/window errors. Full 111c native suite
  passed 314 modules and 338 checks, including muted device/movie and ADX.
  Both RNG suites passed against the same DLL. Aggregate is
  `analysis/room-transition-111c-verification-private.json`; public index
  gate passed. Local rollback commit `80eb84b`. No public push yet.
  Post-commit review keeps the first genuinely visible opening frame on the
  critical path, with later Event retirement and enemy AI running in parallel.
- `event-esp14-model-prefix-20261111-082645-359296` verifies the actual
  type14 constructor and EV01 row2 source, core EMD0 -> kind500 two-part child,
  same original registry and 149738. It has a positive nested 306528 call
  gated by config+74=1, actual row3 kind0 tied to that same model/selector.
  Worker owns genuine Init/Move/Trans and emitter hook. Separate worker owns
  class0 variants 4/5, followed by class13. No readiness success before them.
- 112-message combines original English glyph and shadow packets from
  event-message-draw-108 with the shared OT provider. It checks real atlas
  alpha at every covered sample before admitting the two discard-only draws.
  Actual ISO glyph, message timing and SceneStep focused tests pass. Windows
  still stops before the first message draw at original effect allocation.
- 113 connects type14 to the original room arena/registry and routes its
  child Move/Trans to the same object and renderer. It includes class0
  actual TIM2 textures. Six focused tests pass. Windows now creates the
  type14 model, nested emitter and parentless class0 particles, then reaches
  class13/decimal19 at 2FACA8, emitter slot11 serial23. 36 active particles,
  13 emitters, zero renderer/GPU/window errors, still cut0 frame0.
- 114a composes `event-effects-core-merged-114` (actual ISO 0/12/13/nested14
  focused fixtures pass) with host active MotionCamera/display and shared
  toolchain cache. Next verify actual first frame and honor the original
  overlay/fade. Separate type14 retirement bundle 091311 is being integrated
  against this lineage. Class18 cut2 camera shake is under isolated recovery.
- 114b permits current camera selection at a new actor render invocation.
  Two focused ISO tests pass. Windows passes the ordinary actor whose cached
  PlCamera caused BUSY at Main 0014A3E8. Same cut0 frame0 now stops at the
  model-backed ESP14 child (handle242), Trans phase1 original VT 002B8978.
  13 emitters and 41 ESP, 392 total presents and 39,720 world packets.
  Renderer, GPU and window errors are zero. First visible EV01 remains pending.
  2B8978 reads Work+5E0 mask 10000000, clear in this run. Worker owns that
  exact typed gate and next 14D828 audit. Separate shadow proof establishes
  active Camera vs independent PlCamera Up global if that path is reached.
  `event-esp14-retirement-integrated-114-20261111-092046-215936` now passes
  actual ISO lifetime and 1209-frame FX in isolation. Integration pending.
- 114c composes the exact 2B8978 flag predicate, passes current Camera
  through Trans request into 14D828 and removes the false currentCamera==
  PlCamera-Up-owner shadow constraint. Four actual ISO tests pass.
  Windows executes EV01 cut0 through frame16, then stops in native warp
  validation (scene409, world2F02B8, effect_post_error2, exit1). This is a
  real native renderer stop, not a passing expected original frontier.
- 114d1 adds bounded QA capture ranges (13 runner tests) and exact failing
  warp packet diagnostics. Actual hidden/muted run records393..408.
  Final composite becomes visibly nonblack at401 and reaches full RGB at408.
  Both pre-UI and actual composite at408 inspected, correct original street,
  sky and dynamic effect, no character visible in this original camera view.
  Permanent private proof `analysis/opening-visible-114d1-private.json` and
  PNG `analysis/native-opening/114d1/opening-composite-scene408.png`.
  Full regression and public first-visible milestone still pending.
  Exact next failure is slot50/serial65: center XY30906,36689 alpha5,
  all five edge alpha0, last edge T1.023? lies below viewport. Old per-vertex
  source-row bound is overly conservative. Worker verifies actual covered
  fragments against known capture rows; preserve unknown VRAM evidence.
  Root accidentally formed the first diagnostic STQ memcpy from noncontiguous
  fields in abandoned114d; corrected to an explicit array before building
  actual114d1. Never use114d as a verified cohort.
- 115 fixes actual source-known validation using covered/source-dependent fan
  samples, then composes original ESP14 retirement over114c. Actual Windows
  completes the entire first EV01 camera cut and reaches cut1/frame0,632ticks,
  512 total scene presents,134036world packets. All renderer/GPU/post/window
  errors0. Original next Move2B6930 kind0600 state4, SceneStage13.
  Full native passes316modules/340checks with muted devices/movie and both
  independent ADX inputs. Same DLL RNG checks20544/20534 pass. Read-only
  aggregate `analysis/room-transition-115-verification-private.json` is valid.
  Private visible proof `analysis/opening-visible-115-private.json` pins
  actual composites408/457 and corresponding inspected PNGs under
  `analysis/native-opening/115`.74 tool tests pass; independent skill validates.
  Public bilingual docs updated for115. Tested115 code is being staged from
  its exact snapshot, preserving current E116/enemy edits. Public push pending.
- 116 composes original type18 single-shot camera shake and canonical Event
  actor2B6930 dispatch/state4 selector0/ordered Shadow Move. Five focused
  actual ISO checks pass. Windows still632ticks/512presents and same packets,
  now reaches next original2B6FE8 on0601. Live run and focus processes terminal.
  No new whole-suite claim for116. Worker follow delta is
  `event-actor-follow-cut1-116` (two files, source+actual actor-create fixture),
  verifies original FollowParent mode1/2 maps on0601/2/B/C. Not yet integrated.
  EL0A positive2B6A40 helper is under independent recovery.060B pendulum2DF860
  also pending. Type18 composed bundle is `opening-continuation-116-delta`.
  New Quit prefix `event-quit-over115-20261111-100048-960644` is isolated,
  awaiting manifest/host integration, original earliest REL5478 FXQuit2FA310.
  Enemy202 has reached full original Move return in the worker fixture,
  final raw/order assertions and freeze still pending. All worker files stay G.
- Public first-visible115 milestone is committed and pushed as
  `5e94688824d754b2f99ec94e9a6dec6e49ac7aa8`, remote main rechecked at same ID.
  Public index gate passed1076files/6065626bytes; EOF-only normalization
  receipt is G:`tool-tests/milestone115-eof.json`. E116 and independent enemy
  work were preserved, index is clean after commit. Bilingual README/PROGRESS
  and sanitized progress JSON describe115, with private captures excluded.
  Post-push workload estimate20% sent in chat only. Review keeps original
  cut1 actor tails and Event return on critical path, enemy actual factories
  and first Move in parallel. Full combat/controls/transitions/saves pending.
- Root composed `opening-continuation-117-delta` over116 with FollowParent
  modes1/2, atomic EL0A Bust2B6A40 and original ordered late-call provider
  (stages4..7, final XYZ at8). New core normal wrappers preserve old callers.
  Full117 uses `opening-continuation-117a-delta`, which also shares original
  common104010 solver between player child and EL0B pendulum2DF860. New Bust
  and pendulum modules are registered in build-native. Per-actor call and
  original shared globals survive retries, clear after entire Move succeeds.
  Public gate tool was independently batched at `public-tree-batch-116`:
  same actual index94s→0.539s, identical stdout/stderr/exit. Copied to E with
  its two regression tests, whole tool suite76tests PASS. Current E timing
  about0.79s. Included in local721fa9d, outside pushed115.
  Enemy source frozen `enemy202-move-full-first-10-delta` really returns with
  explicit player/camera numeric fixture; worker now wires original2972B0
  post-Event enemy init. Never invent a cold stage27 positive spawn trigger.
- User asked to speed up iteration. Windows model-qa benchmark from the
  same inputs and fresh output roots took 45.033s with empty Zig toolchain
  cache and 2.929s using the populated cache. Native now defaults to the
  same G cache and keeps individual object outputs fresh. Native live
  receipt updates once per second plus failure/final; per-step logs remain.
  Isolated object-cache-111c-delta is experimental and outside the baseline.
  Five-object warm times were 2.298–2.833s vs uncached 2.463–2.610s.
  Root scoping is deliberate because Zig embeds actual root and command in
  COFF metadata. No proven cross-snapshot object-cache acceleration yet.
  `build/focus-archive-benchmark-114b/results.json` tests link-time archive
  extraction from the same 316 objects. Archive creation is 0.085s, median
  per actor test link (including its C compile) changes 0.321→0.267 and
  0.455→0.262s. Both actual ISO outputs match. Experimental, keep current
  link method until a full-suite comparison or a larger compile-time win.
- Source services in E includes older unverified enemy-only edits. Current
  snapshots use clean 98b base merged with only Event integration. Source
  baseline for that merge is `snapshots/event-actor-host-99/service-worktree-before.c`.
  Never stage mutable services in place; use the validated snapshot.
- `event-actor-nine-20261111-072136-593454` has all nine rows plus EL0D with
  real Actor ready/end-normal and final jacket reorder in the actual ISO fiber
  fixture. `event-actor-motion-play-20261111-073104-775752` independently runs
  all ten original cuts, 1,089 positive ActorMove frames, typed extra callback.
  Runtime Move bindings borrow nine persistent motion states and the same
  frame rate/IK globals. 107b reaches original Actor Init and Move on Windows.
- `game_motion_camera` in 101/105 verifies all 1,209 native camera samples and
  projections. 103+ host attaches real MotionCamera at the original Init.
  107b wires EventEnv and MotionCamera Move and routes the active camera into
  projection, static objects, visibility, sound and effect rendering. PlCamera
  keeps its separate late path. Main 296C28 Init/Move cursor is present. The
  independently tested Quit dispatcher and camera provider still need wiring.
  Current known PLAY component bundles:
  `event-light-filter-99`, `event-additional-light-100b` + work-gate-102,
  `event-effect-play-101`, `event-side-play-102`, `event-env-end-cleanup-09`,
  `event-se-playback-07`. Message ID1000 positive at 2AEB68 has active worker.
- R100 enemy owners now pass all eleven eligible original EMS actors and
  attached weapon363 independently, ending with
  `enemy-ems-appearance0-complete-07-delta` after wiring06/init05/factory04,
  app9 prefix03/appearance5/mixed01. Row14/15 reach real appearance0 return.
  `enemy202-move-prefix-01-delta` verifies first live 202 through original
  state0 dispatch to 26F328 (line-of-sight and target selection work active).
  Production still awaits genuine Event release and spawn gate.

## Local verified checkpoint 98b

- Source `G:/middle_thing/godhand_windows/snapshots/room-transition-98b`,
  verification `G:/middle_thing/godhand_windows/verification/room-transition-98b`.
  Local checkpoint commit `1f5bb59`; public remains milestone 86.
  `analysis/room-transition-98b-verification-private.json` ties the Windows run,
  299 native C modules/330 checks, both independent ADX WAVs, muted hardware
  audio, movie and both same-DLL RNG checks to this source.
- Actual synthetic New Game at 502 ticks, 382 presented scene frames (369 title
  and 13 R100), 23,550 native world packets, renderer/GPU/window errors zero.
  The original loading screen remains. Event1 Create phase5 has audio paused,
  ten camera cuts, nine actors and ten timing rows. The real GlobalTask actor
  fiber reaches main ELF `00312A80` for EL00. Actor ready stays clear.
- The next `event-actor-factory-20261111-065037-617509` worker bundle verifies
  EL00 ctor/load/dual registration in a separate real ISO test. The newer
  `event-actor-init-20261111-065514-343195` includes actual EL00 Init, all 32
  skeletal parts, and first typed actor handle, then waits at REL+1A30.
  The current actor worker owns ExtraInitialize. Production must borrow canonical
  services object resources, room heap and factory serial, then expose the same
  actor by its registry handle and clear its task before freeing the owners.
- Camera source selection and native motion samples match an independent raw
  check across 1,209 frames of the ten real EV01 tracks. This focused test is
  ahead of 98b and does not activate MotionCamera or draw cutscene frames.
  Private evidence: `analysis/event-ev01-camera-play-97-context-private.json`,
  `analysis/event-ev01-camera-move-98-ghidra-private.json` and
  `G:/middle_thing/godhand_windows/verification/event-camera-track-01`.
- `event-light-filter-99` covers actual ObjectLight and Filter state writes
  across all 1,209 primary frames with the same camera selector and R100
  owners. The original play order is Main296D44/296D50 init and
  Main296E54/296E60 move. AdditionalLight runs separately after this.
- `event-env-end-cleanup-09` verifies all nine cut changes, the original 15-tick
  final Fade and typed player/jacket/weapon end flags independently. The root
  must wire these into original PLAY/Quit/Release. `enemy-row2-actor-02-delta`
  independently verifies R100 rows 0 and 2 simultaneously on shared owners;
  `enemy-appearance2-03-delta` extends the same check through rows 3 and 4.
  Both are still pending production integration. Next work remains the actual
  cutscene camera/actors/consumers, release, then controllable R100 combat.

## Local verified checkpoint 91

- Immutable source G:/middle_thing/godhand_windows/snapshots/room-transition-91;
  matching scratch under verification. Local commit 9df073f (not pushed).
  Full294C/325 checks with real muted
  hardware audio/movie/independent ADX, same-DLL RNG checks, Windows build and
  real startup all passed. Proof analysis/room-transition-91-verification-private.json.
- Actual 498 ticks, nine consecutive R100 frames submitted, 378 total including
  369 title frames. 16,488 native world packets, 56 type6 postpasses and 55 type1A
  sprite packets. Renderer/GPU/window errors all zero, expected unfinished exit4.
  Next original Event Clear phase8 00296818 (SceneStage7), not playable.
- Capture372 after Fade clears is the original loading menu over the native
  scene (14,086 nonblack final RGB pixels; 228,967 before UI). Private PNG
  reference/render/native-r100-composite-91.png, evidence
  analysis/room-transition-91-composition-private.json. No visible gameplay
  or accepted player movement claim; keep captures out of public Git.
- Native XInput and keyboard sticks/triggers write to original Pad fields;
  full16 buttons, neutral focus and same-Work stale check tested, synthetic
  New Game runs same pipeline. No user input or live walking claim.
- 89 real second scene produced 7 post + 6 sprite draws; last Fade failed
  15C928. 90 tested true GREATER against 229,376 depths. 90c traced original
  8 SystemMenu kind0 draws + discard-only cover ahead of terminal Fade.
  91 carries real depth writes from these UI shaders into the same OT, and
  rejects unknown writers; equality at Z=FFFF preserves destination RGBA.
  Independent GPU test from ui-depth-write-test-20261111-060235 passed
  384 sprite + 1152 polygon depth writes, all RGBA unchanged.

## Scope and authority

- Recover readable original behavior and native Windows support, OpenGOAL style.
  No remake, packaged emulator or generic translated runtime as finalport.
- Useful project/source/tools/reference/evidence E:/godhand_windows; builds,
  cache/headless data/large logs G:/middle_thing/godhand_windows.
- User authorizes needed installs, GPU and subagents. Models atmostgpt-6.1-sol;
  boundedmechanical work prefersgpt-6-luna. No CodexFast.
- Keep working until complete; statusquestions do not cancel the activegoal.
  Do not completeat build/module/push or pausewithoutuserinstruction.
- Publicrepo https://github.com/idantony/godhand-windows. BilingualREADME.
  Push substantialmilestones; reviewcriticalpath and give private roughestimate
  AFTERpush. Neverpublish subjectivepercent or equateupstreammatchingcoverage.
- Stage exactverified inputs, never allE WIP. Excludegameassets/rawELF/decompiler
  dumps/dependencies/binaries/caches/secrets. Hidden/muted QA must not steal
  focus or change systemvolume. Authority is specific to this game/task.

## Baseline and tools

ISO E:/godhand_windows/God Hand (USA)(Uncensor Patch v1.0).iso,SLUS-21503.
SHA256215a145a8575f9708b8344e924bd68d20980f9c1afa334ed6f3e5148df66b1dd.
ELF reference/SLUS_215.03 SHA256
3192ce89412d028a428970d3fcf58a56514878810e7e0608f2684966b10a3b95.
UpstreamMIT pin eaae18d0dfab1f9a0df276ae5ca1581ad326faf3.
Patched loadedELF differsretail; all81overlays matchpinnedmanifest. Userbytes
aregroundtruth. Python.tools/python/Scripts/python.exe, Zig.tools/zig-x86_64-windows-0.17.1/zig.exe.
Ghidra12.1.4 +EE Reloaded2.1.38 +JDK21; REA6.8Windows rejectsPS2ELF.
SDK C:/Program Files (x86)/Windows Kits/10/Lib/10.0.26100.0/um/x64.
FFmpeg.tools/ffmpeg-9.0.2-essentials_build/bin/ffmpeg.exe. IndependentADX oracle
G:/middle_thing/godhand_windows/adx-research/reference.wav (6369200stereo48k samples).
RTX4080SUPER D3D11 hardwaretested. Follow game-specific numericalreference
scope; no PS2hardwaretrace/wholeEE/VU/GS bitexact claim.

## Next critical work and ownership

- Root owns startup_host/main/buildmanifest, native input/GPU/ONEOT, complete
  verification and curated checkpoints. Workers deliver isolated frozen deltas.
- Local 92 tests Event Clear phase8 fix: original 2968C4 uses room manager
  5864E0, not global580D20, then release1FEF30/reset1FF028. Reuse real
  gh_sound_object_slot_release_002cb340. It adds Event state/phase/audio/Fade
  diagnostics and frozen event-channel1-registration-02 to the existing
  canonical cSnd registry and DVD queue. Actual 92 verified at501 ticks:
  381 scene frames, 12 R100, 21975 world/77 post/81 sprite; zero renderer/GPU/
  window errors. Event1 state2/phase3 flags183 and channel1 F, next002D1C78.
  Full295C/326 native, both same-DLL RNG and Windows actual match;
  analysis/room-transition-92-verification-private.json and execution-private
  receipt. No final gameplay.
- skill_forward_test: event-channel1-prefetch-03 is separate, uses same
  BGM16-slot pool archive81/row0/mode4, exact next 329438 because actual ev01
  encrypted ADX0408 data starts at0x28. Compact-adx-04 matches real ev01
  1,961,984 stereo frames against vgmstream plus old long BGM 6,369,200.
  Actual 94 confirms the original 373FA0 pause frontier at501 ticks, same
  twelve R100 presentations and no renderer/GPU/window error; evidence
  analysis/room-transition-94-execution-private.json. No event audio started.
  Worker owns the next pause/ready/list/link work. No fake ready.
- Freeze tool now verifies dependency digest maps and worker path/byte/hash
  records. Actual 03/04 receipts passed without weakening hashes.
- opengoal_method: event-play-env-20261111-055727 freezes original Env init
  +5930, 296CF4. Actual EV01 opens 15-tick black-to-transparent when PLAY starts
  and has no separate Fade track. Next ExtraPlayInit296CFC, then original
  Event play/move/end and REL9B0 flag1 wait before restoring input.
- godhand_upstream: enemy-factory-complete-19 + shadow-87-merge-01 and
  enemy-services-stage27-01 frozen. Normal R100 PreInit sets original stop gate,
  no spawn at initial loading. Positive real EMS row0 202/20A verified in
  isolation; row2 select01 and enemy-2a2-constructor-01 independent, no
  gameplay hookup. Follow REL original entry6/14 lookup and lifecycle;
  never instantiate sign-gated row14 early.
- Check live agent state; send_message does not wake completed workers, use
  followup_task. Never mix mutable E headers with old G objects, or stage all.

## Canonical state and retained corrections

ONEOT carriesstatic/shadow/actor andfutureeffects groups inoriginalbank/depth/
LIFO order. ONEcurrentFOGCOL andfutureinheritedsampler flow betweenexplicit
statewrites. Cross-model actorSETUP isvalid. Zero-trianglepackets stillvalidate
GSstate; unusedcarry vertices aren'tconsumed. Fullpacked16XY-minus16bitoffset
usesexact two-u32 signedwideedge, notclamping ortriangledeletion. Afterinside,
area/edges arebelow2^32, preserving theexistinguint-to-float referenceweights.
Model-wide-xy-proof-01 passedoldRGBA/Z tests+24analyticlargecases+6degenerate.

Rootowns mutable3BD880 player_shared_vector, new3BD870/890 actor_light_globals,
3BD470..484 ground/tuningglobals. Coldload once; idle/walk/run/light borrow
sameowners, futurewritersmustupdate them. ELFPT_LOAD writability doesn't prove
constants. Keepcompletedinvocation prefixes overstrictfailures; resetonlyon
realcompletion. Destroyattachments/publications before borrowedmodels/assets.
Native constructionabort differs from originalruntimedtor.

HistoricalFX07 wronglytreated300EF8->2B5D58 asNULLparent; actualcall attaches
SAMEemitter. Corrected08+independentaudit restoretypedparent/head/prev/next,
worlddetach,scopedabort. 75/76 observedESP0 andretaincaveat; don't reuse07as
fullESPbehavior. FX12 restoresupdate/deathpause->hide->dtor; FX13postproducer
and14sprite math stillneedrealnativeconsumers. source120NULL provenance is
config78 initializedby305E88 ->303A30 emitter218 ->300EF8 ESP120; rawzero alone
isn'tproof. Config75/215 remains distinctunknowninitialization.

131E70 stack20==0 straight132140, nonzero segmented8units/1%overlap. Camera/
SceneAt andFX1A segmented1, ScenePoststraight0. Actor190/194 is a livedynamic
shape, rayoutputs are separate. Triangle fourthFFFF unused. Fixedfieldtyped
companions replace byoffset. 14EA50 is2F5statehandler, notverifiedTrans.

## Repeatable verification and publishing

Freeze tools/freeze-source.py --destination G:/... --base-snapshot PRIOR
--overlay relative/path (repeat) --overlay-bundle BUNDLE(repeat). Bundlesapply
last. Nevereditfrozensource. Buildfromfrozenroot: build-native.py --hardware-audio
--movie-codec FFMPEG --adx-reference-wave WAV --scratch G:/... --jobs4;
parallelbuild-windows.py --target startup-qa --sdk-lib SDK --scratch SAME --jobs4.
Serialize deviceexecutions. Polloriginalhandles toterminal; timeoutisn'tfailure.
Buildersuse compiler_response.py forlonglinks, fingerprintwriter/responsehashes
andretainOSlauncherrors. 78WinError206 failedWindowsreceipt remainsunchanged.

From E tools/run-startup-qa.py --snapshot FROZEN --scratch SCRATCH verifieshashes,
reservesfreshoutputs, runs --hidden --muted --qa-new-game andcapture370. It
records rawstdout/stderr/process launchhashes/exit. Latestdriver alsocaptures
before-UI worldRGBA sidecar andFade metadata. Tenlauncher testscoverexisting
sidecar refusal. Inspectpixels; counts/blackcomposite alone don't provevisible
world. Run bothverify_rng.py/verify-frame-rng.py againstSAMEnewDLL. FromE use
record-native-milestone.py --snapshot FROZEN --scratch SCRATCH --output FRESH
--expected-frontier ACTUAL. Hashproofdoesn'testablishsemantic equivalence.
For unfinished observations, record-startup-frontier.py verifies the same
source/build/process and hashes captured output. It distinguishes an original
stop from a native error and writes to fresh G scratch. Older runner receipts
require independent stdout/stderr and optional capture digests.

For faster behavior probes, build the frozen tree with
`python -B tools/build-windows.py --target startup-cpu-qa --scratch G:/...`.
Invoke `build/windows-startup-cpu-qa/probe-startup-cpu.exe` with ISO, FFmpeg,
absent profile path and a positive tick cap, in that order. It drives actual
New Game with the shared Triangle/Continue pad probe and reports CPU packet
frames. Exit 4 records an original frontier, 3 records the tick cap and 0
requires R003 packet completion through that probe. Keep Windows rendering
and device-backed acceptance in the independent `startup-qa` run.

For meaningfulpush: copyexactmatchingstandardreports, createhonestwindowproof;
export-progress.py --verified-source-root FROZEN --world-layer-proof PRIVATE
validatesobservedimage/processhashes andexportsnoimages/localpaths. Fourtool
faulttests rejectstale/blackworld/foreignsnapshot/badGPUclaims.
stage-verified-snapshot.py --snapshot FROZEN --windows-target startup-qa stages
onlyfingerprintedauthoredbytes. Extraauthoredoracles/QAtools needexplicit
--extra-authored; E curateddocs/toolupdates stagebyexplicitnames AFTERhelper
terminates. normalize-staged-eof.py --apply changesINDEXonly, then
 git diff --cached --check andcheck-public-tree.py fullINDEXgate. Inspectscope,
commit/push/verifyremoteSHA, THENprivateglobalreview andchatestimate only.

Skillvalidator: add .tools/skill-validation tosys.path, run
C:/Users/sutong/.codex/skills/.system/skill-creator/scripts/quick_validate.py.
Acceptance remains originalscene/render/input/play/combat/animation/audio,
transitions/save-load/progression. Preservefullgoal; firstworldlayer isnotdone.

# Focused tests, build reuse, traces and repeated failures

## Verify which tests actually include a change

A textual include graph can count the same shared harness in many
executables, even when a build flag enables its edited section in only
one. Collect candidates with the local include graph. For a focused run,
ask the project compiler to emit dependencies for those translation units
using the same target, include paths, definitions and working directory.
Use the current sources and private output files. Retain uncertain matches
and any explicitly requested or affected runtime checks. Save the selection
before building and verify that every selected test actually ran and passed.
Keep broader regression coverage for integration milestones. A change to
production behavior can affect a test without a direct include edge.

## Shorten the verification loop

For repeated combat stops, see [attack, exit and build checks](replay-verification.md#check-an-interrupted-attack-through-room-clearance).

* When many replays stop during combat, run
  `python scripts/group-combat-stops.py RUN1 RUN2 ...` on their directories.
  It reads the receipt and at most the last 256 KiB of the stderr log.
  For archived runs it checks the compact result against the receipt and
  the final stop against the summary. The original archive stays closed.
  Pass `--fields-header src/core/native_frontier_summary.h` if the project
  emits named byte selectors. Check the printed offsets against the original
  reader before sharing a guard between enemies. A different selector layout
  can leave a valid hit stuck on the same instruction.
  The output groups receiver state, motion, sequence and effect at the same
  failing address. Use it to find common fixes before repeating a long route.
  A missing packet stays unknown. A zero frontier can mean a test cap or
  timeout. Check the exit code and destination before reporting completion.
* Before tuning hit range, compare an airborne or suspended actor's root
  height at spawn, first control and contact. If it falls onto the player
  floor, inspect the original branch after the solid pass. Preserve any
  later displacement and previous-position writes. Test the branch with
  gravity enabled and assert the downstream writes on the same frame.
* For very large actors, compare a hit with the live part collision shape
  and its source matrix. The actor origin can be many body lengths away.
  Test-only positioning can shorten the wait for contact. Keep the attack,
  collision, damage and recovery paths live and disclose positioning assists.
* A state can change before the next animation binds. Check the issued
  motion, mirror, blend, resource generation and exact sequence interval on
  both sides of the handoff. Share that check across damage, effects and
  audio. Keep the original hit kind when deciding whether to double power.
* For each blocked encounter, run three variants from the same entry.
  Clear the spawn rows, restore the ordinary group, then restore the story
  actor. Use the original placement indices. Report the earliest failed
  call in each variant. Keep health protection and story flags in private QA.
* To validate every handoff and a live destination together, use
  `scripts/check-room-window.py` with `--via`, `--room`, `--last`,
  `--minimum 1`, `--final-updates N` and any `--preload-room` entries.
  Pass `stderr.full.log.gz` with its adjacent `stderr-archive.json` to check
  transitions and verify the original byte count and SHA-256 in one pass.
  For a known loading failure, use `--loading-stop PC` instead.
* Check object creators against the user's executable before grouping
  adjacent IDs. A changed constructor may consume a different number
  of random draws and invalidate old controller and sound schedules.
  Retain the failed run, then compare every logged state against a run
  ending its sound schedule at the last actual transition.

* For a large encounter, mark only the chosen placement rows defeated in
  a private in-memory page after binding. Record the room, row count and
  mask. Distinguish placement index from enemy stamp. Keep a second run
  with no mask. Never write the modified page to a player's save file.
* Stop sending confirmations as soon as the menu accepts them. A later
  button edge can hit a different room when asynchronous loads finish.
  In a route with a preload phase, pass `--preload-room ID` to
  `check-room-window.py` with `--loading-stop`. Only the named rooms must
  follow 2/3/4/5. All other completed legs still require 3/4/5.
* Check embedded resource ranges before freeing the containing pack.
  Track the owning manager and generation across actor creation, deferred
  audio and effect release. A fresh actor may still borrow the previous
  pack during room teardown. Run each pending-operation variant with a
  fresh owner, then run the entire test in one process.

* Keep a fast route and a control route on the same revision. For combat,
  exercise a movement or impact with an HP floor, then remove the floor for
  the death and cleanup test. For transitions, first hold just the selected
  actor's update. Keep registration, model, manager slot, HP and ownership
  intact. Repeat with updates enabled. Log every skipped task separately.
* Reuse a room's real gate and jump callbacks with developer-supplied keys.
  Align the confirmation input to that room's own door transition. Log the
  destination placement owner and previous row count before resetting a
  private test page. Never apply that reset to a real save.
* For a route blocked during loading, use `scripts/check-room-window.py`
  with `--via`, `--room`, `--last`, `--minimum` and `--loading-stop`.
  The minimum applies to each prior room. Each must complete states 3, 4
  and 5 in order. A terminal loading stop proves entry only. Omit
  `--loading-stop` to verify a continuous run in the destination.
* Resolve random calls by actual imports and verify both generator states.
  A placement or timing change can select an untested sound variation.
  Keep rejection tests for earlier callers when expanding a sound profile.

* For direct travel, dispatch through the existing room request and the
  destination's authored spawn. After room selection and before placement,
  verify the target handle, owner and extent. Reset only the target's volatile
  page on an isolated fresh-entry run. A reused page can import prior enemy
  health and hide the real failing row. Preserve restored-save runs separately.
* Pair the direct run with an assisted in-order run of the same binary. Check
  the first failing operation, placement index, kind and number created.
  A matching program counter alone can hide two different failures. Keep
  independent switches for enemies, objects and script triggers. Retain the
  full-placement controls when reporting a room as running.
* With per-tick JSON logs, run `scripts/check-room-window.py LOG --room 0x300
  --last 14593 --minimum 1442 --via 0x21 0x2 0x21 0x3 0x300` or adapt
  the tag, route and state to the title. Pin the intended terminal tick
  before launching. The check rejects gaps, repeats, stops and truncated runs.
  Check process cleanup and presentation separately.

* Branch a deterministic replay at the last useful room boundary. Keep
  independent controls for damage floor, scripted positioning, inventory,
  encounter setup and event playback. Run an ordinary damage/death control
  separately. Record which assists were used. A bypass can expose later
  work immediately, but only the unmodified branch can verify the skipped
  mechanic. Keep the controls in private build overlays.
* When a factory and model expose different views of one actor, authenticate
  both views, the live handle and the resource lifetime. Exercise retirement
  with a live child effect. For adjacent classes verify the constructor
  call target, allocation size and vtable before sharing behavior.
* Reuse the original class and flag dispatch across rooms when its inputs
  agree. Batch-check real placements and one invalid combination. Distinguish
  successful scene update from projection and presentation.

When a runner writes its own paired receipt, recheck it in memory. Compare
the recomputed proof with the stored one and retain exclusive creation
for new outputs. Compare a small window around the first wrong frame in
both the world layer and final composite. Distinguish the wallet update
from the rolling HUD count. A matched input schedule alone cannot prove
the corresponding actor state.

For repeated builds keep a shared main output and a separate shared test
output. Check maintenance between batches, under the same writer locks.
After a clean rotation require fresh compiler work, test counts and binary
hashes. Track the volume that actually holds temporary files. On NTFS,
compress an empty snapshot staging directory before populating it and
attaching borrowed inputs. Compare content hashes and allocated bytes.

Use a single integration tree for the active conversation. A parallel replay
is safe when its inputs, executable and results belong to a named revision.
Check patch equivalence and live file contents before importing an older
branch. If a change is already present, record the comparison only.

For a recurring stop, identify the producer and every consumer of the same
event. Check the MIPS argument registers again at the actual call, including
the delay slot. Follow the receiver register through nested calls. Give the
two candidate owners opposite field values in a regression test. Keep
physical spawn rows separate from actor numbers in sparse rosters.
Recompute flags from the completed clip sample even if the cursor advanced.

Keep cross-room counters such as the previous item and the drop threshold
when recording a shortcut. If the RNG index differs, attribute the first
extra call by tick, index and caller on a private trace build. Compare
the whole roster again, including the actor and the motion at the stop.
When a hit lands, track raw power, stored power, HP loss and credit as
distinct fields. Validate RNG state after both a rejected attempt and a
successful retry. Distinguish zero HP, roster removal and money collected.

When the same long replay is on the critical path, measure host updates,
observations, movie pacing and setup separately. In this project's CPU
probe, `QA_CPU_OBSERVATION_TIMING` reports subsets of the replay residual.
Compare the same executable with and without `GODHAND_TRACE_UNBUFFERED=1`
and hash the ordered gameplay records. Regular-file batching flushes every
eight updates. Keep pipes immediate and use unbuffered output when
diagnosing a process crash. A timing comparison needs identical sampled
updates, input, audio waits and terminal state. Timing records may differ.

Use `tools/compare-cpu-replay-timing-batch.py` for alternating runs.
Supply every log with repeated `--before` and `--after` arguments. Keep
each observation digest separate, including physical audio readiness.
Report sample counts and unmatched groups alongside each mean. Check
source changes and machine load independently. A replay improvement alone
does not establish a change in rendered frame rate.

Before scheduling a long device replay, run
`tools/suggest-device-capture-ticks.py --reference CASE --ticks TICKS
--stable-state4-min-ticks 32` with the intended draw skips. Review
same-scene duplicates and loading transitions together. The first tick
of a scene may have no pre-UI image. Prefer known world presentations,
or a stable gameplay interval. Keep failed schedules as evidence.
An extra peripheral poll and a display-field boundary may be independent
of the per-tick controller tape. Mark new samples as authored tests,
record the display clock and delimit the compared prefix explicitly.

When several routes stop before their controls diverge, run
`tools/group-r100-replay-inputs.py --through-move N CASE ...` on the
verified CPU cases. Count repeated rows at each Move. For exploration
try one representative per identical prefix, plus new inputs that differ
before the failing encounter. Replay every route for integration. Input
grouping alone cannot certify a state, a frame or a different executable.

For a source port, ordinary player death is a result to test. If the
owner authorizes gameplay assists, use a separate diagnostic build to
explore later actions and rooms. Keep the original build for death,
continue, save and release tests. Store the diagnostic patch, executable,
input tape and intervention log outside the public tree. Use distinct
case names and a receipt type that the release verifier rejects.

* For a survival assist, calculate damage and secondary effects first.
  Clamp only a lethal hit on a living player, after restoring the floating
  point environment and before storing HP. Record room, clock, original
  HP, computed damage and replacement HP. Keep reactions and AI running.
* Compare one real lethal contact with assistance off and on. Require a
  matching prefix and record the first differing update. A later change in
  random draws is expected when living hurt replaces death. Keep assisted
  results separate even after changing rooms or loading a checkpoint.
* For a short encounter, cap current opponent HP separately. Keep maximum
  HP and the real defeat handlers, rewards and exit checks intact. Only
  use this mode to test the affected code paths. Report it separately
  from survival assistance. Never force story flags or skip a failed call.
* During a load the player pointer can be absent. Check the game phase,
  roster, restored HP and accepted controls before identifying a death.
  After a room change, capture a new admission and compare the live room
  and first controllable state before using it to shorten subsequent runs.

* Use a route with checkpoints at real menus, door triggers and map
  changes. Seed carried items or the player pose in a private build and
  let the authored count, payment, messages and reset decide the outcome.
  Run the same gate with one item short, then enough. Track each
  room's deposit separately. An accepted transition needs a new room,
  restored actors and accepted input. A requested destination alone is
  useful for diagnosis.
* Reuse the evidence from the first death and the first survival case
  while the code that determines those results stays unchanged. Spend
  further runs on the next missing behavior. Recheck the normal route
  at integration boundaries. For a shortcut save, reload a disposable
  copy with the ordinary executable and compare it with the source file.
  Report that the data came from a development run.
* Save the room entry state during a successful run. Anchor the shorter
  replay at the first active update of that same visit. Record controller
  samples before and after any automatic input. Compare player position
  and state, the random stream, all actors by spawn identity, rewards and
  script decisions for every overlapping update. Account for each shifted
  counter explicitly. Check the save profile separately. Different occupied
  slots invalidate save and menu comparisons even if combat agrees.
* A return visit can restore earlier kills or change the active roster.
  Compare the return separately and stop using a clock offset at its first
  divergence. Turn off the forward attack controller when the exit opens.
  Queue the door interaction after movement resumes. Confirm progress
  through a fresh input or scene update in the destination.
* To explore a later room quickly, select a known attack in the private
  driver or suspend an earlier wave. Log both the original choice and the
  replacement. Keep a separate run with the natural choice. A successful
  shortcut verifies only downstream behavior exercised by that run.
* When two actors stop in the same shared routine, compare the original
  dispatch table, runtime class, resource generation, output and remaining
  work. Implement one shared path for equivalent inputs. Include a
  counterexample that belongs to a different original branch. For
  destruction inspect the object's original vtable, collision slots,
  model, active voices and remaining references together.
* During a room transition, input may land in the outgoing scene, a map
  prompt or a save dialog. Use the first update of the intended menu as
  the time origin. Report the EXIT phase, next room and the first failing
  actor even if final cleanup also failed.

If corrected original arithmetic changes a route, keep the failing comparison.
Locate the first change in the actor, RNG, player and applied pad records
separately. Check DIV versus DIVU using the boot ELF and the register that
reaches MFHI. Exercise high-bit draws in both branches. On a fresh run
verify the common prefix against the old build and the entire completed
corrected trace against the next build. Keep prior device results tied to
their exact revision until the corrected route is rendered again.

When a contact repeats, compare the authored SEQ window, animation rate,
collision cooldown and per-frame publication before deduplicating.
Validate the original motion and sequence pair at cue reservation time.
Retain the authenticated request across deferred playback, including
retries, even when the live actor has already advanced.

When a route diverges after a heal or dodge, keep the old replay checks.
Anchor the new comparison to an observable event such as the first tick
without a defeated actor. Compare each participant's HP changes, reaction
states, reward order and consumed input through a recovery interval.
Mutate one event, one frame and one owner in separate negative tests.
Record whether the run ended by death, an unsupported call or a tick cap.
A longer trace with a dead player does not extend playable coverage.

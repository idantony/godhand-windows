# Test assists, encounter coverage, inputs and progression evidence

## Compare assisted routes

Run [summarize-encounters.py](../scripts/summarize-encounters.py) on each
native log that includes enemy observations. Count pre-marked room rows
separately from adjacent positive-to-zero HP transitions. The masks refer
to placement rows. A room can contain dormant or optional placements.
Neither number measures how many fights a player can finish.

For progression, run short checkpoint variants with 1 HP on live enemies
and scripted attacks. Keep separate full-HP samples for surviving hits.
Verify who took the final hit and watch the actual death, cleanup and gate
callback. Record each edit by actor and match adjacent samples in the same
room visit. A forced clear invalidates previous observations. Test alternate
timings from the same checkpoint before launching an entire route.

If replays diverge, compare the first changed frame and the preceding audio
exit samples. A voice that ends a frame later can shift a later encounter.
For private tests, replay a recorded exit schedule only while the real device
is ready at the required tick. Fail on an unready device. Keep fades in the
trace and capture readable frames on both sides of the transition.

On every assisted exit, review `door_observations` and
`unmasked_without_samples`. An indexed jump can bypass a locked gate.
`positive_hp_stamps` describes the last sampled active tick before the
request. An absent field means the trace lacks a matching frame. An
empty list covers only the actors sampled on that frame. Check scenario
flags too. Skipping an entrance can suppress all spawns even with a zero
defeat mask. Verify the destination and resource teardown independently.

For private combat QA, reuse a checkpoint with several controller inputs.
When a long run stops, replay the most recent matching room entry using the
same build, inputs and device settings. Confirm actor identity, state, phase,
variant, animation, sequence, failing call and frames since entry. Keep the
long run for cross-room checks. If several call sites report the same address,
log the function and line on the failing branch in the private build.

In God Hand R600, keep HP edits, player protection, idle holds, scripted aim,
landings and forced reinforcement clears separate. Group hold markers by
actor and dependency. Count HP reaching zero only on adjacent samples of
the same actor instance during one room visit. Local marker clocks can
differ from replay ticks. Verify both waves across all ten expected stamps.
Check death animation, rewards, teardown and the exit independently.
Replay audio waits only while the real device is ready at each release.
Keep the first timing mismatch and test the remaining route with live audio.

Record each intervention separately. For example, in God Hand R501
`r501_battle_clear_controls` counts the actors alive just before a forced
clear. `r501_victory_controls` records a forced ship victory. Use
`r501_lever_controls`, `r501_event_skip_controls` and
`r501_task_slot_controls` to disclose lever activation, skipped scenes
and task initialization. Review the QA source for writes without a unique
marker. Keep the original sequence of visits and interventions.

A checkpoint join breaks HP continuity. Reset the affected room's HP
history on a room reset or forced clear. Count original door callbacks
separately from checkpoint joins, scripted inputs and private dispatches.
Check the actual arrival and resource cleanup. A zero defeat mask can
coexist with enemy HP reductions. Keep `hp_assisted_transitions` visible
alongside the observed `consecutive_zero_hp` and review unmatched edits.

For controller-only aiming, solve the flight from the live muzzle with
the game's own velocity and gravity steps. Recompute against the moving
target every frame. Drive the stick and fire input through the usual
cooldown. Count fire requests, collision increments and awarded points
separately. The last request can precede the winning hit by many frames.
Check the log for forced outcomes or projectile edits before attributing
a result to controller inputs. Record other room assists separately.

A moved projectile can exercise the real collision, hit counter, end state
and results screen. Group FIRE, PLACE and HIT by clock, slot and handle.
Report placements as assisted. Verify unmodified trajectories separately.
A wave triggered after a nonzero defeat mask remains an assisted visit.

Treat any `checkpoint_ready_mismatches` entry as a timing or RNG change.
Restart from the last unchanged room or an earlier full route. Extend both
controller tapes together. Schedule confirm inputs by the age of the results
screen when room timing can vary. Report a forced boss clear separately
from lethal combat. After an object is detached or retired, refresh any
borrowed views before later effects read them in the same tick.

For a bounded replay, remove a copied peripheral tape only when all
its events occur beyond the local stop tick. Keep original recordings
intact. Check the process exit code, host report, first divergent tick,
frame counts and renderer errors. An image can be valid even if a later
frame or cleanup fails. When comparing a graphics run to a CPU run,
record the exact source delta and compare all sampled game fields.

In God Hand, `LAB_EVENT_CUT` identifies a table entry. Use the specific
skip markers `LAB_SKIP_CUT_FX` and `LAB_AMBIENT_SKIP` to count bypassed
effects. Review `unclassified_private_assistance` with the manifest to
identify other controls and any mutations that lack trace markers.

Check `legacy_control_marker_counts` for script-specific room clears,
lamp overrides, tower shortcuts, event skips and credits skips. A request
needs a separate result. A named control may also emit `LAB_FLAGS`, so
keep the two counts separate. Record changes to room and save flags at
the write site, including old and new values. A zero defeat mask can
coexist with a skipped fight.

For faster first-visit testing, capture a checkpoint per room and replay
independent rooms in a small batch. Start scripted combat after the
intro has released its actors and the enemy manager publishes the target.
Wait for positive HP before lowering it. Exercise player death separately
with protection disabled. Keep each override in the private test harness.
Log the first failing function and the actor, effect bank, row and owner
so unrelated failures at one shared address stay distinguishable.

Report `room_flag_writes` and `forced_reinforcement_clears` even when
the defeat mask is zero. Restore one original trigger at a time. Compare
the first visit and the return visit because a single saved bit can
select a different cutscene. Test a short and a delayed attack against
the same room checkpoint. A zero-HP frame can precede the drop, kill
counter update and exit by many frames. Confirm the destination before
crediting the exit. When extending a short replay, read the last recorded
input index first and preserve any unused inputs beyond the old tick cap.

Review `bypassed_modules` and `scripted_poses` separately. A successful
door callback can still lead to a room whose initialization was replaced.
For a lift or moving platform, place the player inside the authored
trigger before activation. Inspect a frame mid-ride for actual contact.
Matching CPU and graphics traces can reproduce the same off-platform
start. Try a second attack timing and replay the joined route after a
room checkpoint passes. Keep health locks and instant kills in the
private runner and test death and continue with the lock off.

For a shared sound or effect number, identify both the actor and its
resource before choosing a specialized handler. Add the existing owner
and the new one to the same short regression run. Compare the actual PCM
or sequence and attachment records even if the descriptor fields match.

When a route needs a collected item, let the enemy drop it and let the
normal pickup code update inventory. A private test can move the player
to the settled item and face them toward the interaction. Track the
inventory, acceptance of the action, the debit, the gate state and the
next loaded room separately. In God Hand, `key_gate_visits` checks the
three-card door log. A deposit alone leaves travel unconfirmed.

Pair a protected traversal with a lethal hit from the same situation.
Record the computed and applied damage. Follow zero HP through the
retry prompt, confirm input, reload, restored HP and a new playable room
epoch. Stop replaying the long route while a short checkpoint reproduces
the same failure. Use the longer path again after integration. A test
that shortens a sound wait does not validate the original timing.

For a captured native retry, run `scripts/check-native-retry.py LOG` on
the private trace. Pair each scheduler frame with its resource counters.
Check for a ready menu at zero HP, a single confirm request, the mapped
input edge on the next tick, one continue increment and same-room
reload through states 5, 3 and 4 with positive HP. Keep the request mask
separate from the game's mapped mask. Report rendered menu and post-reload
frames separately. A state trace alone cannot establish either image.
When matching CPU and Windows runs, share recorded sound readiness gates
only while the host still checks actual readiness. Track shorter or
extended schedules explicitly.

For a group encounter, keep each actor updating until all targeted HP
values reach zero. Freezing the first victim early can interrupt recoil
or change which actor the next hit reaches. If a test then forces retirement,
record the affected slots separately. In the R702 report, `marked_at_zero`
is a subset of `marked`. The marker records the HP seen by the script.
Verify hits against adjacent samples from the same actor instance. Repeat
from the checkpoint without forced retirement to test drops and progression.

On long routes, keep overlapping checkpoints one room apart. Reuse the same
room-relative inputs on each suffix. If a failure appears only after a longer
prefix, compare the incoming player state, enemy action, position and random
index before changing gameplay. A restored random stream alone may leave a
different enemy action in progress. For the R702 fixture, inspect
`r702_wave_visits` to distinguish a skipped room, scripted defeat marks and
live HP edits. An enabled exit confirms the trigger flag. Verify the destination
room separately. Report `rng_replays` and `approach_adjustments` alongside the
other assists. Keep all checkpoint bytes, input tapes and RNG data private.

For a crowded wave, use a private test switch to place the player within
striking range of the next live target. Log every move, including repeated
approaches to the same enemy. The R702 adapter records the room-local tick,
target stamp and gap in hundredths of a world unit in `LAB_DEV_APPROACH`.
For a wave gated by a camera, arm the attack when the script returns
control. Record forced retirement separately even when the actor appeared
and ran its intro. Use `r702_live_visits` to identify which individual
placements reached zero on consecutive ticks. Check `final_live_controls`
before claiming a full wave. Track any boss repositioning after the initial
approach with `LAB_DEV_FOLLOW`, including each repeat and the room clock.
Keep the hit source from the collision record. A falling enemy can defeat
another enemy between two button presses. Preserve the debit and resource
generation on the actor through the drop and removal callbacks. The original
attacker and the temporary movement call may both be gone by that point.

For a late boss, keep one room checkpoint and run three independent cases.
Lock player HP for repeated hits, lower player HP for death and retry, then
lower boss HP to one and send ordinary attack input. Time presses from active
room entry so earlier changes in RNG or load time do not shift the fight.
Keep all adjustments in the private harness. Check `boss_hp_reductions` for
the observed edit and a later zero on the same continuously sampled slot-zero
actor. Verify retirement, room change and the next active frame separately.
A forced result, an HP change and a successful door callback each establish
different facts. Stop injecting input after the intended attack window.

Review `unmasked_without_samples` before reporting an encounter. A fast
exit can skip its activation even when the mask is zero. Check
`observed_by_room` for actual stamp IDs and sample counts. Count visits
separately if you need per-visit evidence. The report sums placement and
sample counts over visits and deduplicates stamps within each room.
Placement indices and stamp IDs can differ. Revisit the room with its
activation event enabled before claiming combat coverage.

Check `failed_or_unanswered_doors` before trusting a long replay. Stop
a disposable run on a rejected callback and retry from the nearest room.
After a successful callback, confirm the destination in a later native
state sample. A failed exit can leave the old scene updating until the cap.
Report `forced_live_finishes` separately when a test changes the result
after a live enemy has spawned. Keep the actor's HP at intervention time.
Count an ordinary victory only after an independent controls-only run.

For a long fight, replay the same checkpoint with health locked and
with one HP before the next hit. Keep hit reactions, native damage,
sound and movement active. Disable any earlier survival clamp on the
lethal branch. Record the computed and applied HP separately. Confirm
retry through normal controller input with forced exits disabled.
The encounter summary reads `LAB_PL_HP` and reports `player_hit_checks`.
Its God Hand adapter counts `same_room_restarts` after zero HP, phases
4 → 5 → 3 → 4, restored HP and a new enemy room epoch. A forced door
or result ends that observation. Translate the phases for another game.
Keep visual confirmation of the game-over screen as a separate check.

For a repeated obstacle, keep one fast route with positioning and damage
controls. Branch a second run before contact and remove one class of
assistance. Check the first missing operation and whether the room script
still receives the result. Keep both runs isolated from real profiles.

When damage is the blocker, replay from the same checkpoint with two
health values. Wait for the actor to choose its action before lowering
health. Time the attack from the first active update in the room. Record
any adjustment to the random generator. Keep the actual hit, HP debit,
reaction and death code active. If a counter controls a later transformation,
test both counter states separately and label any forced value.

When identical input tapes select different attacks, compare the first
actor update that diverged. Check the host tick, room clock, random state,
voice completion and input polling separately. Record any test clock change
as `LAB_ROOM_CLOCK room=702 prior=85230 now=85231 epoch=24925` with the room
in hex and the host tick in decimal. Keep a failing trace from an alternate
timing. A successful assisted run proves reachability under those conditions.
Use a local checkpoint to test other branches without repeating earlier stages.

Run [compare-hit-branches.py](../scripts/compare-hit-branches.py) with the
normal and low-health logs, e.g. `normal.log low.log --room 0x400 --stamp 0
--hp 148 --low-hp 1 --power 3`. It checks eight consecutive pre-hit
updates by default. It compares logged player action, position, input and
RNG fields with the enemy placement, motion state and pose. It reports
interrupted and completed updates separately. Matching samples establish
comparable inputs. Check animation completion, rewards, exit and cleanup
separately. This helper uses God Hand's native log fields and reaction IDs.

Before shortening a replay, check the source timeline and create a separate
local tape with [clip-checkpoint-input.py](../scripts/clip-checkpoint-input.py).
Check the loader's row limit on both clocks, including unused source rows.
For a run crossing the ending, retain the separate reset input poll and the
host display timing source. If a shortcut shifts the reset, record the old
and new poll ticks and its ordinal. Keep any synthetic neutral tail in a
separate test copy and disclose its start tick.
Use [compare-replay-window.py](../scripts/compare-replay-window.py) to
check the same continuous segment of two native runs with different
starting ticks. Pass `.gz` logs directly, even when only one side is compressed.
This avoids writing a second copy. Verify archive integrity separately when
retiring raw logs because the reader can stop at the requested window.
Use `--relative-scene --relative-player-counter` if a room
restore resets cumulative counters. This still checks every increment.
Keep the RNG cursor and block word in the comparison. A short replay
can reproduce the same failed call with a different random history.
Treat it as a reproducer until a continuous replay verifies the change.
Add `--enemies` for ordered actor comparisons across rebuilt
registrations. See [checkpoint comparison](replay-verification.md#compare-a-restored-room-with-continuous-play)
for usage and the limits of a match.

For a retry, capture the room's persistent page at admission as well as
the boot work. The entry script can branch on an earlier visit even when
the RNG and starting position match exactly. Restore the page before the
original room selector runs. Save numeric object and arena allocation
counters only at a boundary with no live owners. Keep the image free of
host pointers, live tasks and renderer state. Reject incompatible layouts.

Keep the source clock, the process-local tick and the recorded input
index separate. Align them using the two ready records. Compare every
input, player state, RNG value, enemy handle and pose over an overlapping
window before trusting a shorter run. List any process-local fields left
out of the comparison. On God Hand's R103 retry, restoring the room page
and allocation counters removed a repeated entrance event and matched
4,224 updates and 27,721 enemy records. The shortcut was verified inside
that room only. At the next exit, check audio and peripheral polls again.
A capture that ends during a fight may never poll the title screen.

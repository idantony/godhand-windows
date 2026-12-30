# Sparse captures, hit timing, attack data, weapons and late encounters

Before a long sparse capture, index the exact published scene serials
in the matching CPU trace. Check for repeats, room teardown and missing
player state. A change of room can shift the tick-to-scene offset. Keep
both the requested list and the reasons for any exclusions. In this port
use `tools/qa_capture_scenes.py --cpu-gameplay --log LOG --scenes SERIALS`
for gameplay candidates and `--require-world` on a prior device log for
world-layer evidence. Check the earliest explicit failure before treating
unconsumed audio or input at cleanup as a cause. Connect the CPU check
to the device launcher so a planned thirty-minute run can fail early.
Match the observed launch, executable, controls and trace hash first.
For a repeated serial, inspect its first publication. Preserve exact
targets when testing a transition deliberately and still require the
device to supply a matching world layer.

A dropped weapon can outlive its original actor. Track its handle and
resource generation separately from the holder and parent bone. Test a
second actor picking it up both before and after the old actor retires.
Pause and resume attachment after the hierarchy link changes. Verify
one owner, one borrower, continued audio and particle tracking, and
balanced teardown. Reject a second landing event on the held item.

A successful Present and zero graphics errors can coexist with a camera
under the map or a texture covering the view. In this port, use
`python -B tools/review-device-captures.py DEVICE_CASE` after verifying a
paired replay. It checks each plane against the recorded hash and ranks
the world layer by fewest RGB colors and most uniform row samples. Check
both shortlists and neighboring frames against the composite. Treat a
normal close-up, fade or dark doorway as a possible false alarm. Save
scene numbers and observations, without generating another full image set.

Check the world and the final composite independently across a fade.
The first frame with world geometry can still present solid black. Compare
an adjacent visible frame and record both scene numbers. A scene with no
world during teardown needs a different capture contract from gameplay.
Retain the failed attempt and rerun the same controls with the corrected
sample list. Never remove the transition from the replay itself.

After an enemy type change, compare the spawn record with the live
reaction selectors. Check each random draw against the branch table.
Use separate seeds for refund, dodge and ordinary contact. Verify the
generator position and the next hit after the sequence.

For a grounded hit that clamps HP to zero, retain the positive pre-hit
HP and exact issued motion until the death handler takes ownership. Test
both sides of a rank-dependent recovery roll with stun active. Even a
guaranteed refusal can consume random draws. Record the first zero, the
last published death phase, the first absence and the next successful
player action. A paired script may defer credit until both actors die.

When comparing full New Game device runs across revisions, revalidate each
run against its own CPU proof first. Match the controller and media inputs,
game-visible audio returns, adapter, all recorded ticks, timed loop ranges
and hashes of both world and composite captures. Queue depth can differ
even with identical audio returns. Preserve those differences. Use
`tools/compare-r100-device-runs.py BEFORE AFTER` for this game's full runs.
Report measured wall time and the specific frames checked for pixel equality.

For test scheduling, put the most informative routes in the first worker
group when previous timings predict no increase in total duration. Preserve
the worker quota, fixed input hashes and original comparison order.

Keep Retry input on its own clock starting at the observed reload. To replay
a recording without its armed Retry driver, reject gaps, death, menu events,
button edges, applied suffix samples or a continue. Preserve the original
launch and compare a fresh CPU replay with the original input, movie reads
and audio waits before verifying presented frames. In God Hand the CPU tool
has an explicit `--verify-idle-retry` option for this case. The Direct3D
replay requires a matching `startup-qa` build and the frozen manifest at
`analysis/source-snapshot.json`.

When investigating a room goal, retain a synchronized observation of the
last fully completed tick. Pair actor identities and HP with the same room
epoch, scheduler result, player state and actual scenario flags. A failed
update may already have debited HP before an original recovery refunds it.
Keep it in the diagnostic trace and separate it from the completed result.
Probe both continued and released inputs after the same verified prefix.
Follow the zero-HP hit through landing, subsequent contacts, registration
of a defeat and the exit trigger. A disappearing actor proves none of those.

Keep the input format and its verifier paired. Fork at the last complete
state, usually one tick before a rejected update. A completed cap is itself
a valid fork. Preserve movie and sound completion schedules. For repeated
contacts, test every branch of the original random decision, including a
roll that succeeds but is then vetoed by a timer. Check saved HP, retained
power, cooldown, return value and the full random state after retries.

For a missing HUD, inspect the original draw, suppression and restoration
calls for each source entry. Distinguish independently produced primitives
from a shared ID family. Verify per-root submission and a pair of rendered
frames with different underlying values, plus a same-frame baseline.

For an object carried through a lethal hit, follow both owners. Check the
saturating HP subtraction against the previous HP, the live clip, the
original landing decision and its exact manager count. A native attachment
can exist with a zero guest pointer. Verify the hierarchy, owner and handle,
then test detach, floor query, substate change, landing sound and effect in
order. Interrupt each suspendible step and check that retry consumes no
extra draws, displacement or feedback. Record zero HP, retirement, room
credit and actual pickup balance as separate observations.

When several consumers rebuild the same animation flags, check the
original sample time, signed window and comparison order at both endpoints.
Share one evaluator with the motion driver. Exercise values immediately
below, at and above each edge using the original precision. In God Hand,
gh_actor_sequence_interval_mask uses the stored sequence_time and
sequence_window. The inclusive authored interval and the half-open window
starting at its first sample can both contribute. Rounding the time or
deriving it again from the display frame can change the result. If the hit
handler can clear an interval bit, check the authored mask at the stored
time and the effective mask at the debit separately. Replay the same hit
with the cooldown active and expired. Verify the stun update and next
motion consume the paid amount exactly once.

Separate the amount paid from the reaction chosen. Trace the original
selector through the last action write. A timer and an interval bit can
each select the same launch while only one doubles damage. Test each
input on its own, both together and neither. Repeat a hit after the
original action has changed but before the next motion binds. Only use
the old HP balance until the next debit replaces it. Include the driver
of every changed test fixture in the focused run, even when the fixture
is included indirectly.

Search for copies of a sequence of table offsets across movement, hit
reactions and audio. Match the issued motion and sequence as a pair in
one place. Read cue timing and event index from the bound resource and
keep bank-specific ownership and sample validation with the sound
consumer. Check both sides, equipment overrides, a mismatched pair,
a truncated event table and a stale pending record.

For random drops, record the defeated owner, draw, item identity and
position at spawn in a diagnostic build. Vary only the controller route.
Check the actual inventory, wallet or HP delta on an independent build
without that instrumentation. A room script can release a boss before
the previous actors leave the roster. Compare script events, zero HP,
last registration and pickup separately in the same hashed log pass.

When rank changes select a second sequence for the same animation,
compare the authored intervals, sound records and effect indices for both.
Use the pair retained at motion start for later hits, interruptions and
cleanup. A new rank during the clip must not change the sequence retroactively.
Share the verified pair lookup across consumers and test swapped sequences,
mirrors and mismatched effect records against the real resource.

Compare short controller trials with a continuous run from boot. Require a
gap-free lifetime for each actor up to disposal, then confirm the first
absent update and the room's own completion event. A later boss may activate
while the previous opponent is still fading. Check intermediate healing,
damage, wallet changes and player survival even if the ending HP is unchanged.

Treat re-entry as a separate test. A short replay can match every damage
change through a boss fight yet carry different flags from an earlier
visit to the next room. Compare the first live roster by placement, model,
HP and action, then compare the first controllable update, wallet and
random cursor. In God Hand the R103 short route and continuous New Game
route agreed on both bosses. On returning to R102 the short route loaded
ten actors and the continuous route loaded nine. A different spawn serial
can select a different starting frame on the same animation. Reproduce the
original signed or unsigned selection and test every residue with the
registered resource. Keep the two results separate until they agree.

For a pickup followed by reinforcements, verify the initial inventory,
the item event, the first changed inventory sample, the carrier's last
sample and the first new roster independently. A zero-HP enemy can still
take another hit. A visible pickup can precede disposal. Recheck the
inventory after the next grab, release and room transition. Bind the
new group to its own placement records and the item selected at spawn.

When a defeated actor spawns a replacement, record both handles across
the overlap. Match the new actor's position, variant and flags to the
submitted request. Check the decision's random draw and cooldown before
and after a suspended retry. The original item can still be awarded while
both actors are present. Check inventory again after the parent retires.
If the replacement has multiple entry flags, follow each through its
first shared movement callback and test a mismatched live flag.

When a door removes a whole group, trace the last live roster, any empty
frames and the first complete replacement roster. Check outstanding emitters,
particles and trails against every retiring handle. Distinguish a request
to pause from the later destruction pass. If the original draws a particle
after its actor leaves, retain only the required display values. Check
slot reuse against the original serial and exercise shutdown on both sides
of the transition. A successful release alone does not verify the next draw.

When several consumers list only part of a spawn group, decode the
complete placement table from the supplied disc. Test group membership
against every row and out-of-range IDs. Share the lookup across motion,
sound, damage, effects and retirement only when the original branches
agree. Keep each caller's separate owner, resource generation, attack
and phase checks. Verify the first action after every actor lands.

For multi-wave encounters, record each actor's last positive HP, first
zero HP, last registered tick and first absent tick. Verify wave changes
against the new identities and the original trigger. Continue the trace
through slot reuse. Keep an input that stops after the finishing blow
and one that attacks again during landing. Compare saved HP, the second
hit, counter draws and retirement on each route. Qualify the completed
motion sample before checking the next cursor.

When a shared table changes, check each slot against the original loaded
image. Select by the live actor type after an exchange and keep the
fixed and random branches separate. Compare two fresh-start traces from
the beginning before resuming a later diagnostic checkpoint. With God
Hand logs use `python -B tools/compare-native-routes.py OLD NEW`.
Read the first change in random state, enemy observations, player HP,
consumed input and room separately. The first changed draw can precede
any visible change in the target. Compare both HP transitions on the
hit and inspect the next few frames. Use the report for diagnosis only.
A shorter trace or a matching prefix cannot certify a later room.

For a repeated room fork, keep one replay with a complete trace. Narrow
the observation intervals on a second run while executing the same
opening and controls. Check the retained tick range against the first
run for state, input, roster, actor and resource records. Measure bytes
and elapsed time separately. In two R105 trials smaller logs
had little effect on CPU time. Run successful inputs again with the full
observation interval before testing from New Game.

Before trusting a new shortcut, leave one unmodified segment out of
the alignment work. Compare its controls and every complete state with a
longer run. Log any admission mismatch, including the RNG cursor even
when the sampled value happens to match. Quarantine that frame. Require
a sustained exact match before the first edited input and rerun the
winner from the earlier start, then from boot. Record any callback tags
absent from either run as unverified.

When a shortened route starts at a room entry, verify the card state,
movie schedule and earlier waits against the pinned full run. Rebase
simulation ticks, scenes, input indices, handles and room epochs
independently. A room event can pause input updates for many ticks.
Compare every observed record in order. A capped run can emit its last
state before sampling the next input. Compare the common complete ticks
through the preceding tick, and report the terminal state separately.

Identify each trace clock at the writer. In God Hand a diagnostic run
numbers CPU snapshots from its own startup but restores work +210.
Item award, credit and recovery callbacks use this restored counter.
The R103 wave trace uses it as frame_clock. Adding the admission offset
a second time invents a mismatch. Check a real award and credit on both
routes, and test that deliberately shifting a callback fails comparison.
Separate the logical readiness values exposed to the game from physical
audio queue counts. Matching the former cannot certify audible output.

Room-ready can be followed by one Move, a long intro hold and a second
resumption. Verify accepted input at the reader. Permit omission of a
held interval only with evidence that the omitted samples are neutral.
Check the first sampled action after the hold. Re-read a shuffled menu
on every opening. Verify the selected command and the later dispatched
action independently before replaying the same controls from New Game.

For an interrupted motion, trace the issued model, resource, motion and
sequence pair, mirror, blend and release mode through the next bind.
A selector may already be zero or refer to the new action. Validate the
sampled interval against the original track. Exercise both sides of a
mirror choice, the first and last active sample, stale calls, and a
second hit before the replacement bind. At zero HP distinguish the
preceding lethal debit from a follow-up whose saved HP is already zero.
Check draw counts and retries separately for both cases.

When a defeated actor can damage a second enemy, trace who publishes
the Give record, who receives Take and whose HP gates each branch.
God Hand can retain a zero-HP sender through the collision. Check the
sender's registered identity and generation even on a completed retry.
On the receiver inspect the motion and sequence already sampled before
the new action. Compare the published sample with the original interval
mask at fractional speed. Test adjacent noncritical and critical ranges
and a stale owner without changing health, pressure or random state.

For repeated input trials, measure host time, comparison time and the
first losing update separately. Limit a tactical trial to the decision
window. Clip each overlay at the same absolute tick, preserving its
original edge phase and the order of overlapping edits. Keep the full
plan for later extensions. On at least one shortened run compare the
raw tape byte for byte, then compare every retained state and actor
against the longer run. A shorter log has its own digest. Test the new
loader against the original comparator on the *same* file. An earlier
cut cannot prove a later outcome. Re-run the chosen route from boot.

For fast attacks, test the real fractional sample immediately after an
inclusive interval end. Recompute the mask from the issued sequence.
Verify separately the window used for cues, the motion delta and the
next cursor. A speed change may skip a cue even when both adjacent
frames are sampled. During a hit that replaces the action, check how
the original motion was opened before requiring a release. Test a
real open with each release mode and a reversed flag. Where a cue is
shared by ordinary and critical hits, replay both paths before and
after the change. Check live device queue counts independently from
the readiness value the game reads.

Collect a timeline in a single pass before choosing a fork. For the God
Hand trace, run `python -B tools/wave-timeline.py LOG --room 0x101
--first 66785 --last 68133 --actions` on run 4681. Track the handle and
room epoch, since a placement can return under another handle or keep
its handle through a dependency exchange. Exclude the unfinished stop
frame. An interrupted roster with zero entries does not prove retirement.
Record the input branch point in raw tick coordinates, reconstruct the
parent tape, then require an identical prefix and a changed first input
window. Replay the selected candidates from New Game.

With `--resources`, the timeline also reports observed Heat and wallet
changes. The card reader runs only in R101. A null card count in R102
or R103 means unobserved. Check HP reaching zero, the room script
counting the defeat and the actor leaving the roster separately. A
script may begin the next encounter before all bodies have disappeared.

If an effect keeps producing particles, trace the owner's release
arguments before assuming a leak. In God Hand, 2A8608 publishes kind
zero and mode two. Exercise 2A84A8 on the owning motion and check that
emission stops, detached particles finish and the allocation count
returns to baseline. Pause an actual ground query and retry it twice
without allocating a second particle or consuming another random draw.

When a motion switch clears the old invocation before releasing effects,
check the pending model, work, resource extent, pair, start, blend, flags
and release mode on retry. Pause the same release twice. Reject changed
fields before the next callback and verify unchanged HP and random state.
Use separate checks for a pending switch and a completed invocation. Share
the ownership and bounds checks across actors, keeping damage, selector
and sampled intervals at the call site. If a cooldown clears an interval
bit after sampling, verify both the authored mask and the write that
cleared it. A queued sound can outlive the motion that produced it. Check
its captured resource generation again before mixing.

When several source checks miss the same placements, compare lists with
one complete live roster before fixing any individual branch. In God Hand
use `python -B tools/audit-wave-stamps.py LOG --room 0x101 --dependency
0x20f --tick 66785` on the 4628 trace. The tool reports partial lists,
including exclusion chains, for manual review. Confirm the original table,
owner, dependency and outer conditions before sharing a predicate. Loot
and triggers can deliberately distinguish roles within the same wave.
Verify both the earlier and corrected revisions against the same frame.

Before comparing runs, check that the diagnostic trace spans the entire
comparison interval. Keep its extra updates outside the continuous run's
evidence, even if they differ by only one or two frames.

When two actors share a motion, read both adjacent sequence pointers.
Compare interval masks and effect entries separately. Identical timing
can emit different members. Verify the exact member at creation, then
keep the resource owner valid when the actor changes motion. Exercise
both mirrors and a paused retry with the other sequence's member.

Keep hot builds, replay inputs and process-local temporary files on the
designated working volume. Rotate only reproducible output after active
users finish. Check free space, verify the replacement build and hash
the cold archive before discarding its originals. Record the last
successful clean rebuild so a failed run stays eligible for recovery.

When a hit changes rank, check which motion sequence was bound at
issuance. Verify the retained speed record against the clip and the
sampled delta. Compare the last sample, next cursor and end flag
separately. Preserve any final sound cue at the clamped last frame.
Check the reaction both before and after the ordinary update masks.

Before replaying a directional input, check controller provenance,
the cancel interval, the previous stick position and the owner on
the following update. A hurt action can take over between the input
and its effect. Compare branches at the last live frame before the
first HP loss. Report damage, both enemy HP values and time separately.
Do not credit later damage or a collision on a lethal update.

For a shared melee hit, keep the room visit, placement and live handle
together for each target. Require both HP changes on the same update and
check each preceding sample. Verify removals independently of damage.
A missing actor trace can resemble an early disposal, and a replacement
can have exactly the same HP. Test a one-frame shift, a swapped identity,
a missing sample and a false damage amount. Retain the old shorter replay
as a separate profile so it cannot pass by consuming later inputs.

For bosses held by the room script, check the transition from zero HP
through the final pose, the script's death credit, the reward and the
enabled exit independently. Check the expired HP record before allowing
a recovery roll. The roll can still advance the random stream even when
recovery is impossible. Repeat with attack held and released.

A scripted attack can take control of the player long before HP reaches
zero. Track the transition into the grab and the uninterrupted forced
animation on the verified input trace. Branch before the grab. Keep the
actual damage and death ticks for validation, and rank survival by the
last controllable update. Discard the inferred lock if the trace has a
gap, a different handler takes control or the player can break free.

When several alternate controller inputs reach the same defeat, compare
the stick state at the branch and the last transition into an action.
A held direction can suppress the next edge. Test a short neutral interval
before changing direction. Preserve the phase of earlier button pulses.
Rank only complete trials with the same executable, admission and initial
state. Stop automated extensions on an unsupported call, a missing actor
or a change in the room objective. Confirm a better route from boot.

Some effects can apply damage without restarting the current motion.
Check whether the caller also advances a counter, changes the direction
of recoil or consumes random draws before it suppresses recovery. Keep
the damage record through the next state change. Test both sides of the
transition and reject stale sequence owners and mismatched HP records.

A repeated collision can consume the final sample of one motion while
the receiver is still playing a reaction to the first hit. Log each
actor's last completed sample, current cooldown, saved HP, damage and
timer state. Compare the next random draw even when a timer prevents
the visible value from changing. Exercise suspended sounds, the next
interrupted motion and effect cleanup on the real owner.

When enemy variants share a resource bundle, follow each dispatch table
through to the actual attack records. Check the selected model, texture,
clip, sequence and both hit sounds. Rank can change the sequence for a
shared clip. Keep the issued sequence through the last impact callback.

Audit delay slots on mirrored movement. A branch skipping a random draw
can also skip the instruction that clears the previous side. Verify the
old side, movement flags, new side, animation flags and complete random
state after forward and backward landings.

For branching attacks, cross distance boundaries and random choices
with both mirrors at low and high rank. Count unseeded particle rows
separately from AI draws. Suspend a sound submission, resume it and
compare the resulting sample, tracking timer and random state. Check
that particles emitted on the final stun frame can still resolve their
original actor after the stun flag clears.

Track zero HP, further contacts during the fall, death animation, item
award and retirement as separate events. Replay with attack released
after the lethal hit. Another hit during the fall may delay retirement.
Verify health, inventory and currency throughout the overlap.

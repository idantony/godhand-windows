# Replay verification

## Compare a later checkpoint against a long route

Keep the room's numeric pages, random state, object handles and timers.
Use two real first-active samples. Replay inputs from each checkpoint
with the same simulation offsets. Compare the exact shared window with
`tools/compare-native-routes.py LONG.gz SHORT.gz --left-start 6503 --right-start 729 --length 10172 --relative-tick --relative-scene --relative-player-counter --relative-room-epoch --require-match`.
The last flag returns 1 on a difference and 2 for invalid input.
Record both observed enemy row counts. For R304 to R400 the counts were
5771 each. Long minus short was 5774 ticks, 5772 scenes, 3349 player
updates and 2 room epochs. Allow only a fixed offset per counter over
the whole window. Keep enemy handles, HP, stamps, RNG and all later
epoch changes exact. A missing trace cannot prove a room was empty.

Separately replay the exact short input in Windows with no offsets.
Check the actual capture images, sound exit waits, raw readiness and
live sound counts independently. Matching an accepted wait tape does
not show that the device drained its queue on the same ticks.

## Read effect and sound tables before extending a replay

For a repeated effect lookup use `tools/inspect-effect-source.py --iso ISO
--core58 --index 121 --index 126 --all-rows --fnv1a64 --output REPORT`.
Indices are decimal here. The count occupies TBL[0], so effect 79 hex
uses TBL[121]. Hash all 0x2F0 bytes at each returned row offset. Keep
the report and all private source data outside the public tree.

Use the shared native diagnostic `inspect-actor-sound.exe ISO OUTPUT
--ses se/em0c.ses 4 5 11 14 15` for the bank. Program arguments are
hexadecimal. SES+0x20 selects the sample directory and +0x18 the AFD.
Compare the literal source, normalized request, selected descriptor and
PCM metadata separately. Check the SEQ sound offset and count at +0x0C
and +0x0E. A preceding interval can move the first sound from +0x20
to +0x28. Validate the offset expected for the motion and compare all
12 bytes of the pending copy. A live finite tail can outlast the motion.

## Select a measured release on routes with repeated rooms

On a short route the first visit may be correct. A longer replay can
pass through the same room earlier. Compare the source, destination,
epoch and final accepted poll before carrying a prefix forward. Run
`scripts/plan-sound-prefix.py LOG 0x003 --after-tick 18000` from the
project root using the script's actual path. The threshold excludes the
specified tick. The selected visit counts from the filter, while the
returned arrival and poll numbers count from the start of the log.
Use `--last` when the final visit is required. An unfinished last exit
must fail. Do not invent readiness or drop the earlier polls.

Use the registered object's model occurrence table for the authored
kind and dependency. Texture exchange can change the live dependency
while retaining the original model selection. On a voice mismatch log
the active call, actual model occurrence, sequence row and selected bank
together. Resolve the sample before validating its bytes.

## Use assisted kills to test a real gate

In a private replay, read the exact exit predicate first. Record the live
defeat count, the required actor IDs, area occupancy and any player-state
restriction. Keep early setup separate from the attack that should trigger
the event. For a bounded fast path, identify the live target in the current
room generation and lower only positive HP. Keep the normal contact,
damage, retirement, counter update and exit trigger running.

Use the game's script placement routine where possible. Check the live
transform immediately and on the next physics tick. Some engines keep a
separate position alias and a previous-position cache. Updating one alone
can leave the target out of range. Log the full action word, including its
variant byte. Avoid requiring player-only initialization flags on enemies.

Record the original HP, assisted HP, actual packet, death tick, counter
edge and gate transition separately. Report which enemies retained full
health and which received test assistance. A cleared gate, room handoff,
written save and successful load each require their own observation.

## Shorten the path to a reproducible failure

When the nearest room restore changes the selected enemy or random draw,
move the checkpoint one room or one encounter earlier. Compare the actor
identity, action, input, draw, failure location and next state. A local
reproduction need only cover the fault. Keep the continuous run as the
acceptance check. On a long replay extended from a short one, check that
the separate controller poll during title reset still has an input row.
Log any timing adjustments. A normal frame input cannot stand in for an
extra poll.

A chained restore can save a checkpoint for the next room while replaying a
previous one. Give each recording a new directory. Record the parent, initial
room, save generation and first ready tick. Rebase events from that tick and
check the input cursor, actor state and random stream on the very next tick.
A repeated fault at the same address does not guarantee the rest of the run
will match. For a short replay, exclude extra polls strictly beyond its cap.
Keep all in-range reset and sound waits and verify that each was consumed.

Before a long hidden Windows replay, run `tools/plan-draw-skip.py` over the
CPU scene serials. A scene can stop advancing for several ticks even while
the gameplay state stays active. Keep those ticks and the warm-up around
them drawn. For hand-picked intervals, validate the first omitted tick
against its predecessor too. Check real presentation counters, sampled
captures and every compared state field. Report drawn windows separately
from the simulated duration.

For a combat failure far into a long run, compare the Give packet, the
amount actually debited and the actor's remaining HP. A critical hit can
double only the debit. Reproduce it with lower HP and the same hit flags,
then replay at the original HP. Check the live interval before replacing
the motion and the retained debit afterwards. Check timers before and
after their update, including the first frame past the signed boundary
for long-lived effects. Confirm extension and comparison against the
original instructions before changing types.

For God Hand, run `python -B scripts/summarize-effect-references.py trace.log`
when an actor cannot retire. It groups references in one pass. Repeated
observations can describe the same object. An emitter slot may already
belong to another generation. Check the child’s saved creator and resource
generation at birth, then its links, target, list ownership and model use
at retirement. Release only references that the original standalone effect
no longer reads. Bind typed effect storage after the first live emitter
exists and verify that the last release clears its allocation mask.

Keep allocated resource size and original file extent separate. Motion
calls can retain the allocation while sequence bounds end at the file
extent. Include a case with padding. Start sequence tests at the original
first update so the initial playback speed and sound window are set before
the cue.

## Compare a restored room with continuous play

Record the last point before room construction and the first active
update separately. Record both the original tick and the local tick.
Restore plain game values, including persistent animation timers.
Rebuild process-owned registrations and handles from their original
initializers. A saved flag saying that startup objects are registered
is only valid if those objects are actually present. When starting a
new chapter from another room's profile, run the original chapter
reset for its persistent room pages. Check the next room too.

Use the first active update on each side as the start of a comparison.
For example, this checks 501 consecutive states starting at two
different points in a continuous and a restored trace.

```text
python -B scripts/compare-replay-window.py continuous.log restored.log --reference-first 61028 --fixture-first 724 --length 501
```

For a shorter combat checkpoint, enable native actor observations in both
traces and add `--enemies`. The script checks every observed enemy in
update order, including movement, action and health. Room epochs and
handles are numbered in first-seen order within each window. A changed
handle partway through a run still counts as a change. QA logs must
emit the actor rows before the corresponding game row. Both sides
need observations. Pair this comparison with a minimum expected roster
when both builds might be missing the same actor.

When recording a second checkpoint from an already restored run, convert
its local admission and ready times to the original input timeline before
saving them. Restore the new room at the start of construction. Preserve
world light wave timers, factory serials and game RNG. Check the first
ready frame before playing inputs. Reconfirm the result using the longer
route after the obstruction clears.

Shorten the local controller file independently of the original timeline.
For nine-column integer tapes indexed from zero, supply both pairs of
local and original ticks to the input check. This example runs through
local tick 2,229 and needs the original inputs through tick 75,842.

```text
python -B scripts/clip-checkpoint-input.py local.txt original.txt short.txt --cap 2230 --admission 687 74300 --ready 709 74322
```

Use the new file and the same exclusive cap for each local loop limit.
Keep the original file at full length for mapped reads. Include a separate
peripheral tape only when this window reaches its input phase. Verify the
observed anchors again after loading. This check validates file coverage
and ordering. It cannot establish gameplay equivalence.

The default comparison includes the card state, controller and player.
Choose `--reference-format native-input` for Windows NATIVE_INPUT logs.
For a short diagnostic, `--relative-scene` compares scene increments.
Use `--ignore-player-counter` only for an accumulated update counter
that starts over in a fresh process. Record any exclusions such as
`--card ignore` in the result. Count an invalid log as missing evidence.
A successful comparison covers the selected observations. Verify pixels,
audio output, the enemy roster and the resulting save separately.

If the first difference is the random cursor, compare the calls on that
update. A world light can make two draws when its waveform timer expires.
Multiple lights may do that together. Restore the timer and its associated
state before testing again. Artificial draws can hide a missing update.

Map physical inputs to the original clock before applying test controls.
Anchor room commands to the actual visit, and actor commands to the
relevant update of that actor. Update both the attack and the associated
position. For repeated visits use the visit number as well as the room.
An extra controller poll during a soft reset has its own ordinal and
sample. Keep it separate from the ordinary frame tape.

## Check assisted combat without replaying the whole campaign

Use a short room entry for each failure. Keep HP, position and input
controls in the private test harness. For a phase gate, set HP just below
the threshold before the first AI decision. For a defeat, lower HP to one
and send the actual controller input. Keep the game's damage, knockout,
sound, particle cleanup, event playback and exit code running. Verify the
same actor handle was alive, took the hit, reached the final death state
and disappeared. Compare a separate replay using Start with one that
lets the event finish. Record combat skips and forced transitions explicitly.

Run three branches from the same short entry when a boss blocks progress.
Let the player survive lethal hits at one HP to exercise later attacks.
Keep a separate run with unmodified player damage for knockout and retry.
Use a one-HP enemy and an actual strike to test the defeat. A direct HP
write to zero can start a room event before the combat code publishes a
kill. Count that result only as an event test. Schedule the strike by the
boss's update number so changing an earlier cut does not retime it.

Separate an attack's active frames from its projectile timer. Verify the
ground hit between volleys and the shot count on a firing frame. Capture
the number of random draws. A sound sequence with zero variations can
still select a descriptor with multiple samples. Check the requested
program, the selected program and the sample again during voice reuse.

For a large animated target, record the live collision centers and radii
at the enemy's update ordinal. Sample the attack delay from a real input.
Use the position of an exposed sphere at contact time to set up the test.
The root origin can be several body lengths away. Separate the setup HP
change from the actual attack and require an unbroken actor identity around
contact. Verify which reaction the original dependency selects before
classifying a zero-HP result. A room task may take over during recoil.

When an earlier cutscene changes the absolute tick, run
`scripts/check-hit-window.py --room 0x801 --stamp 0 --damage 3 --press 0x80 11 --case auto 1 LOG --reactions 1 1 --action 1 0x1a`.
Use the route's own pressed mask and measured input-to-contact delay.
Repeat `--case` to compare a full intro with an assisted skip. Multiple
matching HP edges require an explicit contact tick. Keep the original
damage trace alongside this check to distinguish a hit from a test write.

If a long run diverges, compare the first unequal hit's rank, selector,
power and pressure before changing the route. A higher rank can add
pressure before the zero-HP decision even when the damage is identical.
Check repeated hits at both lethal and surviving HP, including resumption.

For saves, decode the target slot and preserve every other slot. Compare
room order and combat milestones separately from numerical results.
Require the intended escort order for each input tape. Explain changed
bytes using the save writer and validate the value range for each field.
Keep unexplained offsets as failures. Different charge counts or clocks
are still differences, even if the same room and kill count are reached.
Run long replays against an immutable revision after short probes pass.

## Align fast replays and prove a retry

Record the original factory sequence at the room boundary along with
RNG and active slots. Object creation order can alter a direction
choice long before damage changes. Compare the first divergent actor,
then player, camera and RNG. Normalize each independent clock and map
allocation handles to stable actor identities. Keep the room, actual
input, health, active action, transform, ordering and inventory in the
comparison. Match every observed frame and fail on missing rows.
Keep a known divergent run as a negative control. Cache fast probes by
the executable, donor evidence, controls and observation interval.

Use the active menu, selected row, dead pose and resource epoch to
authorize one normal confirmation edge. Record the release, exact
counter change, handoff and first live, newly loaded scene. Check
inventory before and after. Distinguish a respawn from survival and a
return to title from continued play. A recorded launch may run out of
sound waits when a new scene transition occurs. Preserve the failure,
capture further waits with the real readiness checks, then replay the
combined schedule with extension disabled. Compare gameplay through
the first actions after reload. Verify actual device samples if a later
input layer can override a scheduled row. Report presentation separately.

## Check that a shared fixture reaches every case

When several actors share an animation test, count completed cases by
placement and sampled interval. Check the count at the caller. An early
return can leave a passing executable with an entire contact untested.
Run the actors back to back. Restore the borrowed motion owner, blend
globals and collision bindings on every exit, including the branch
that finishes after checking a single resource. A rejected bind on the
next actor can reveal a pointer into a previous test's stack.

For a blocked hit, record HP before contact, after the provisional debit,
after the facing and timer tests, and after the sound callback resumes.
Interrupt the cue and try a stale motion pair. Confirm the original pair
can finish once and the provisional loss stays refunded. Count the
selector draw, timer roll and post-cue draw separately. Check a sibling
that skips the selector, plus a hit that actually removes health.

## Verify retained collisions and pauses in player input

Check a collision at the frame when the receiver reads it. The source
may already have advanced to a recovery motion. Validate both published
actors, the room allocation, resource generation, retained packet and
power. Test each target independently, then replay the whole group
with unchanged input. Track random draws separately for the response
selector and effect placement. A retry must not debit HP or draw twice.

Use gameplay state and input samples as separate clocks. After the
player loses control, the scene and other actors can continue while
the input count stays fixed. Check the last accepted input, the first
frame without control, and subsequent HP and actor records. A replay
that ends at its time limit with zero HP has not verified a restart.

For paired animations compare both participants' phase transitions.
The attacker and player can resume independently. Check the original
motion's step records against the selected surface and costume before
matching a sound program. At a hit, record the interrupted sequence,
previous HP, retained damage, and the receiver at issue and at retry.

When a short replay agrees on control bits and HP, compare positions
and RNG states too. Report the first known difference and keep the
full replay as the acceptance run. Bind executable hashes to the frozen
source and validate the suite receipt before reusing the build root.

## Check the actual owner when several actors share one model

Track the factory request, registered actor, model occurrence and the
actual motion and sequence offsets. Two actors sharing a resource can
choose different tracks or use the same motion with a different event
table. Check the complete interval mask from the last sample when the
pose has advanced, including overlapping flags. Include the release
of the previous effect, the next voice and the retry boundary. Verify
that an interrupt does not issue either event twice.

For scene props, compare the model's part count to the capacity read
by the fragment loop and its table. Test one prop below the model
count and one exactly at capacity. Match the number of random draws
and the first post-break actor tick on an identical input.

For shared test fixtures, reset the room and registration before each
profile. A test of a rejected call should verify the first rejected
stage, the original caller and the absence of side effects. A later
pause in an unrelated handler is insufficient.

## Separate repeated calls to the same combat selector

Group failures by the actor, calling action, stage, clip and sequence,
not just the guest address. A turn can ask for an attack while moving,
on its last sample and after the state has already reset. Check both
directions, mirroring and each call site with the same registered model.
Test a mismatched row or blend before retrying. Include any pending sound
in the final sample. Verify that a retry does not replay the cue.

For grabs, compare individual pressed and released samples to an earlier
recording. Check the escape state, damage to the carrier, the drop,
the inventory delta and the carrier's removal at their own ticks.

## Verify drops through the benefit and its sound

When a break or pickup can pause, keep independent evidence for the
source object, the lottery, the item constructor, the benefit and the
final award. Save the RNG position at each boundary and retry a paused
query with a mismatched owner. Check that a valid retry resumes with the
same selection and does not resubmit earlier side effects.

In God Hand an HP change can precede a rejected sound. Pair the recovery
with the award record and check the following HP samples. For shared
player cues, verify the logical request, selected bank, resolved sample
and playback rate. Test a modified descriptor, restore it and retry. A
successful recorded submission alone does not prove audible output.

## Identify the attack that was actually interrupted

If one attack works on only one side, log the issued motion and
sequence offsets together with the resource identity, side, interval
count, last sampled time and next window. Check both neighboring
sequence pointers against the live binding. For God Hand, the entry
at row +8 can own a different track from row +4 for the same motion.
Verify the last fractional sample, the end marker, both sides and a
mismatched pair. Include a retry after a blocked release and verify
that the debit and RNG draws happen once.

Track the initial HP debit, any counter refund and the first zero
separately. Keep sampling until the actor leaves the roster. Check the
player's HP at the same ticks. A clean process exit after the player's
defeat is a useful regression but cannot establish a surviving route.

## Compare the first active frames after a return

Check input in the scheduler's order when several samples share a
player timer. Track the number of samples held at each timer value
across menus. Keep the previous room in the replay when an apparent
shortcut changes the roster, an enemy manager latch or a random draw.

If two random cursors separate briefly and then agree, compare the
call sites in their original order on both runs. A different particle
count can shift the seeds used by the next group of effects. Confirm
the counters before spawning and the manager flags again when the
first attack is interrupted. Keep a rejected shortcut for finding
candidate inputs only. Reproduce each change from an ordinary boot.

## Check final hits against the room script

A character can lose its last hit point before the room script credits
the defeat. Keep the first zero, each interrupted death transition, the
last stable pose and the script's own result as separate observations.
Check whether the script polls several opponents on the same update.
Preserve the original poll order. Use the event that starts combat to
identify the live roster when the opening scene reuses actor numbers.

When a hit interrupts an animation, compare the last sampled time and
the next playback cursor separately. A fractional final step can cross
the end without sampling the last integer. Check the actual playback
rounding mode and restore the caller's mode after recomputing the step.
Test the timer pass between hit handling and movement. A direct call
that skips it can preserve flags that the full game has already cleared.

## Limit the disk cost of long replays

Separate active build outputs from evidence and the original input.
On NTFS, enable compression on new large trace files before the child
inherits the stream. Fall back to ordinary writes when unavailable.
Check live reads, final bytes, hash and allocated size after flushing.
Rotate shared build outputs between jobs under the same locks as the
builders. Preserve inputs, saves and manifests. Verify a cold rebuild
before archiving its predecessor. Skip the rotation during source edits.

Treat a binary pinned by a replay receipt as evidence. For in-place
NTFS compression, require a matching successful build report and file
digest. Skip recent files, links, sparse files and reparse points. Check
the file identity, length, modification time and digest after compression.
Report the change in allocated bytes separately from volume free space.

For a host with several drives, verify the actual scratch directory,
compiler caches and child process temp paths. Check the free space of the
affected volume before and after a normal batch. Distinguish an empty test
profile or a lock directory from compiled data. Check whether rotation
is due on the active drive before a build, and access a cold drive only
when a verified archive or recovery is needed.

## Check a random drop across different starting points

Keep the original controls and a second recording where the object
does not break. Match the random draw index, source kind and selected
item on the failing frame. Use object handles only within their own
run. Independent boots can allocate the same prop at different handles.
Compare the complete prefix before the failure and the whole control
recording. Check creation, pickup, wallet credit and sound separately.
A selected drop does not prove collection. If different enemies and
props can create the same item, check the callers before extending a
shared room predicate. Test that the unrelated caller stays restricted.

## Separate game ticks from displayed scenes

Record the revision, input limit, movie count and presented scene count
for each run. Choose screenshots by the recorded presentation number.
Check world and composite hashes separately, then inspect selected
frames around the event. Keep later CPU-only input and audible review
outside the graphics claim.

## Compare hits across dispatch sites

Decode the subtraction, range check and branch delay slot separately
at every table. Label in-range entries that point to a default routine
separately from bounds misses. Compare energy, amplification, damage,
recovery time and reaction before reusing logic. Exercise different
base indices in a synthetic test, then verify the actual ELF. A shared
destination alone does not establish which call path ran.

For airborne actions retain the issued motion, owner, mirror and resource
through the final sample. A floor ray can update the phase before the
airborne step. A recovery decision can also change the state before
effects and pitch consume the last landing pose. Test both transitions
with mismatched motion rows and a repeated callback.

## Keep action identity across a cancellation

An input call can replace the action and direction before the old action
releases its effects or camera. Validate the incoming variant at entry.
On a confirmed transition, resume the pending release with the old call
state and preserve the new action bytes. Interrupt each release once and
check that the retry neither polls input again nor spends stock twice.
Exercise each direction. A zero direction can hide a stale variant check.

Collect input windows and the last live rows while verifying the trace
digest. Compare the resulting row digest against an independent full scan
on live, stopped and defeated runs. Use the observed action changes to
choose when to vary the controls. Check the number of distinct outcomes
before claiming that a new schedule saves simulation time.

## Verify two actors reacting to the same event

Capture both identities and the last positive HP before the event.
Compare the projectile damage and the wall loss separately. An impact
can leave the original attack power in the ledger while the HP delta
includes both hits. Check both directions of the next body collision
and verify the timer, owner, active motion and random cursor on return.

For menu input, anchor the first directional pulse to the first
selectable sample. Recovery can delay that sample while the choices
look identical. Verify the confirmed action, highlighted slot and
availability on replay before using the result as a new input prefix.

## Verify a finishing hit and its follow-up

A doubled hit may leave the original attack power in the damage
record. Check the last positive HP, the bonus at contact, and the
clamp to zero. A lethal result can skip a random draw for counter
selection while still drawing for stun and impact. Compare the random
cursor after each stage and on retry. Sample the timers at contact
and again when movement takes over. Confirm removal from the live
registry after landing, including after the bonus expires.

When a command is refused for a new actor, compare its target virtual,
the original range dispatch and the active resource generation. Test
the distance boundary on both sides, a missing target and a stale
handle. Verify damage separately from successful targeting.

## Follow hit timing across a temporary bonus

Capture the bonus flag both when the enemy enters a reaction and
when the next contact arrives. A stun animation may last longer than
the bonus. Check the current hit packet, retained damage, saved and
clamped HP and the active motion sample separately. Cover both mirror
directions, a stale sequence and a retry with the same random cursor.
Keep input updates running during clock holds. Check each contiguous
hold separately, and match resource changes to the actual award tick.

For short controller searches, pin the successful prefix and allow
changes only after its verified hit. If different tapes repeatedly
lead to the same lethal outcomes, vary the timing before the build-up
to the hit. Compare the last live states and retain the logs. Identical
observations suffice for scheduling trials. They cannot establish that
unobserved game state matches.

## Reuse the original reaction order for simultaneous contacts

One radial attack can hit a standing opponent and a defeated one in
the same update. Record the outgoing motion and active sequence flags
on each target. Test both with a real published contact. A zero-HP
receiver can still consume the grounded counter draws before the
saved HP check. Interrupt the sound callback, corrupt a retained clip
or owner, then resume with the original data. Require one HP change,
the exact draw count and one advance of the animation counter.

Check the actor clock and the scheduler separately while reinforcements
enter. Match the complete input stream including repeated actor times.
Require the pickup code and the HP change in the same update.

## Check the load before comparing a fight

Compare a fast room probe with an uninterrupted run from the title.
If only one random cursor differs during loading, retain both records.
Start a second probe one room earlier and keep the full transition.
Compare every state and actor through the last input, including the
disputed update. Use the closer probe for trying controls until its
own load history is verified. Record any differences in the evidence.

An event can remove an entire cast and recreate the same slots with
new handles. Confirm the incoming dependencies and HP. Count combat
removals only from the restored live roster. Reject missing samples,
a recycled handle within the fight, or an actor that disappears
without a confirmed defeat. Keep save records separate from transient
gameplay state.

For private route trials, compare the expanded physical input rows.
Suppress a repeated blocked prefix only with the same executable,
admission, input base, timing, runner, trace settings and stop policy.
Keep a margin for the next sampled update. Mark skipped trials unrun.
Always replay a successful candidate independently on a clean build.


## Resolve events that affect a group

When a search returns one target, check where it calls each actor relative
to the comparison that chooses the nearest one. A callback can run on every
eligible actor even when the caller only consumes a yes or no result.
Record the manager order, handles, registered owners, pending cue and
player reward separately. Interrupt each sound in turn. Revalidate the
owner before resuming, and test a missing owner and a second target
outside the cone. A repeated input-service wait must leave the final
reward unchanged.

For a shared attack, preserve the two interrupted samples independently.
Compare their resource offsets, timing, mirror and actor state before
the hit, during the reaction and at the next dispatch. Read the ordinary
per-frame flag mask before requiring an unchanged flag. Prove both health
changes on the same tick and both subsequent reactions from one input.
When the enemy takes control after the player update, exclude the changed
sample from the input search. Keep rejecting unexplained state differences.

## Separate damage, defeat credit and removal

Track each actor by room entry and identity. Record the first transition
from positive HP to zero, the room counter change and the first roster
without that actor. Pair an immediate stop after the finishing input with
continued attacks. A grounded hit can restart the death animation, change
the rank or delay removal. Require a single credit and check later spawns.

When an input grants rank points, record the rank before contact and the
resource chosen for the interrupted motion. A later dispatch may see a
different rank. Verify the recorded motion, side, interval and owner on
resume. Check the zero-HP tail after the hit record has expired as well as
the initial transition while its source is still available.

A final simultaneous hit can lower both bars on the losing frame. Keep
the damage in the trace. For input search, score the HP immediately
before the lethal exchange or the start of the forced grab. Backtrack
only as far as a valid control window and verify the unchanged prefix
including any neutral samples before the stick edge.

## Verify an interrupted attachment

An attack may end after the character drops its weapon. Capture the
actor, selector, object handle, resource generation and emitter serial
when the effect starts. Check an attached attack and a release while
its child particles still exist. Confirm that the old trail drains
once, that a new trail requires a valid attachment and that a reused
handle, changed source or stale serial fails before changing state.

During a long replay keep full input and sound schedules. For quick
experiments restrict detailed actor logging to the last few seconds.
Run the successful prefix again with complete observations, then
repeat from normal startup. Compare damage, recovery draws, room
credits and roster removals on the same clock before promoting it.

## Match input samples during an event

Track the game clock, player update counter and sample offset separately.
A cutscene may hold one player update across many samples. Verify each
offset, including button changes while a menu is open. Check the recorded
input against the row for that room, update and offset. A held final value
is valid only if the game's input reader repeats it. When shortening a
recording, trim by consumed rows. Test skipped offsets and changed buttons.

After a faster exit, derive the new tick and move origins independently.
Use the sound polls observed at the new door and verify each on a fresh
launch. Treat a missing player during loading as a transition until the
destination reports player state. Require living HP, subsequent zero HP
and actual removal for each defeated actor. Check new arrivals separately.

## Check a short replay before spending a full run

Rebuild the intended input stream from the independently verified opening
and the ordered controller edits. Normalize only proven room-specific
offsets on the diagnostic copy. Check the schema, length and every
field of each row, including repeated rows during pauses. Report the
first disagreement with its tick and move. Test for a changed button,
wrong room offset and missing tail. Keep the full run independent of
the diagnostic state snapshot. Compare the live player, enemies, room
roster and resources afterward. Record each offset and the hashes of
both inputs, binaries and traces. Keep the first difference on failure.

A hit can arrive between AI selection and motion replacement. Authenticate
the issued motion and its sampled flags at contact. Test a real timer
pass before the next dispatch if the frame clears temporary attack
bits. With two multipliers, check each intermediate value and the final
HP change independently. Retry an interrupted sound and confirm that
neither damage nor random draws repeat.

## Branch a physical controller recording

Keep scheduler tick, scene, movement counter and input row separate. A
constant offset measured before an animation or a transition may change
afterwards. Use one completed, playable tick. Match its player movement
counter and health to the pad sample, then find the unique consumed row
for that counter and room. Check the connected flag, sample and continuity
of the edited range. Abort on duplicates or gaps. Store the parent trace,
recording and executable hashes with the edit. Reapplying the original
controls must reproduce the entire recording byte for byte.

Treat reusing a recording with a new executable as a separate experiment.
Keep the old failure and new run. Compare every common update up to the
first changed event, then check what happened next. For a hit, check the
actual target, health before and after contact, following frame and retry
behavior. Check the source's attack marker on an action boundary. A phase
change can precede publication of the last hit. Bytes left in an inactive
collision slot alone do not establish contact.

For compressed logs or pad files, enable filesystem compression on a new
empty handle before writing. Check allocated size after flushing, compare
the readback hash to a normal file and verify that a second create fails.
Keep hot files on the project SSD. Check space during active development.
Rotate only known build roots while idle, preserve input and proof files,
and verify the fresh binaries and tests before archiving old objects.
A successful rebuild and a successful archive are separate events.
Look for verified batches with payloads still on the SSD even if the
rebuild timer is current. Exercise the interrupted archive path without
starting a second clean build. For older recordings, require a closed
run, the expected path in its manifest and the original digest. Skip
links, active files and uncertain ownership. Check content again after
in-place compression and report allocated bytes on the actual volume.

## Retiming a transition

When an earlier battle ends sooner, measure the new last movement and
scheduler tick at the exit. Locate the original transition in the input
file. Preserve every row of the pause, including buttons on repeated
movement indices. A room script can read these while the player is frozen.
Verify that the two endpoints agree on the shift before moving the suffix.
Preserve its gaps, trigger bytes, connected state, next room and subsequent
input order. Keep boot movie polls and early audio waits unchanged. Adjust
only the later waits whose timing was measured relative to the exit.

Replay the retimed opening from a fresh launch, then compare every
scheduler state of the longer run against this new reference. Also
compare the paused inputs and transition state to the earlier successful
exit. Check later room controls against the physical recording, count
live player updates and record the first loss of control. A script may
keep running for thousands of updates after a defeat.

## Reproduce sound channel contention

Trace the selected variation, channel group, priority, queue state,
allocated voice and actor lifetime. A request made during a fade may
start with a different gain from one already playing. Check the original
mixing order around pitch selection, submission and actor release.
An intermittent failure can depend on how quickly earlier native voices
finish. Make a test audio output hold all channels busy. Try one more
equal-priority request than the group can play and one more request than
the queue accepts. Verify the next update, number of native submissions,
random draws, gain changes and return of actor references. Keep both
successful and failed examples of the original recording.

## Find the first change before adjusting controls

Collect enemy updates well before an apparent RNG divergence. Compare
each stamp's exact position bits, orientation, action and hit flags in
addition to the player and random index. On a short reproducible prefix,
test one change at a time against the old and new binaries. Check the
original delay slots before changing a recovered routine. If a correction
invalidates an input recording, preserve both runs and recertify the route.

Profile the busiest callbacks and their callees. Inclusive costs overlap.
For sparse resource directories, check both the offsets and tags of every
skipped span, preserve the first error in mixed spans and test mutations
past an earlier successful match. Compare at least two interleaved pairs
with identical inputs, observation windows and builds within each side.
Check the full gameplay and audio records per pair. Keep any cross-pair
differences visible. Report diagnostic timing separately from frame rate.

## Check shared dispatch and prove that tests exercised the path

For related actor types, batch the verified selector loads from the same
executable. Separate in-range shared targets, differing targets, out-of-range
fallbacks and unrecognized code. Keep the register flow, shifts, delay
instructions, intervening stores and bounds checks in the evidence. Count a
default destination reached via a real table slot separately from an index
that missed the table. A shared destination still needs review of the called
helpers, owner registration, clip pair, sound requests and cleanup.

Test the first frame, an interrupted frame and a completed invocation. Use
the exact same valid bindings for deliberate refusals as for the passing
case. Check which validation returned, any outstanding retry, and the
unchanged state and random stream. Count actual audio submissions or
draws for each expected variant. Fail when an entire case was skipped.

When checking ribbon effects, compare edge separation in world space.
The emitter can rotate an authored local offset. Check the history after
moving the parent and verify that both buffers expire. For grabs, measure
height as well as horizontal reach and exercise an out-of-range miss.

Set a bounded test deadline using input length and observed throughput
under concurrent verification. On timeout, retain the incomplete trace,
verify a rerun from identical inputs against the completed prefix and
require a separate successful exit before accepting the result.

## Compare fast combat tests across different arrivals

Identify the original room entry by a unique match to a verified physical
controller prefix. Check the entry receipt, input hash, player HP, game RNG
and encounter roster before splicing controls. A common room number cannot
distinguish routes that used different menu choices and combat histories.

Keep separate offsets for the physical tick and the gameplay Move counter.
Check all completed player updates, every live enemy, every menu transition,
and the roster count even during cutscenes. Preserve empty rosters where the
game suspends the fight. Compare identity within each load generation.
Verify the complete suffix with a normal startup from the user's data.
Record the first unsupported call or the last checked tick. Exclude later
diagnostic deaths and untested graphics from any continuity claim.

## Reject unusable input traces before drawing a long replay

Check the requested room, Move, held offset, input bytes and menu sequence
on the CPU trace before starting graphics. An evidence recorder can exit
successfully after saving an early gameplay stop. Only launch a full paired
replay once every requested control was consumed. Check both traces again
after presentation. Preserve any separately named death-prefix diagnostic.

For a replay of an unchanged route, use its complete measured movie and
sound wait schedules. A donor for the title sequence can leave subsequent
rooms exposed to host timing. Compare actual game-visible poll records
through the last transition. Track physical readiness and sound node
counts separately. A matching release tick alone does not prove that
all intermediate polls matched.

## Count transformations separately from removals

Check how the room manager computes progress. If it subtracts live
registrations from an initial count, a child can reduce the reported
number before its parent retires. Capture the request, return, distinct
actor handles, HP history, room epoch and the removal interval. Check
the unmodified counter on both sides of the spawn. Only normalize it
for a separate parent-credit check. Keep conventional gate tests strict.
Track later opponents even when the child is already absent. Confirm the
child's debit still applies after the next removal. A new task may run
during the current scheduler pass or on the next tick. Prove its start,
collision change, every movement step and release independently from the
camera end on each route.

Inspect the complete motion dispatch for each actor type. Lift and
landing need not occupy adjacent rows. Verify the issued motion,
sequence, start, blend and mirror on retry. Check direct sound calls
separately from sequence-triggered sounds, including the random draws
for variants. An interrupted move can publish damage to the target just
before a boost expires. Test the retained collision packet after the
producer's timer, motion and power have changed.

## Compare a room shortcut at delayed branches

Capture admission and the first running tick separately when a cold load
has a different number of loader frames. Compare the enemy manager's
persistent scalar counters and the random stream before each spawn.
Resetting the stream after the spawn can hide a different decision until
the actor dies. Include a retirement or transformation in the comparison.
Reject a shortcut at the first mismatch even when positions, HP, buttons
and the later random cursor agree for several seconds. Keep shortcuts
private and validate each accepted route from its ordinary starting point.

For long GPU runs, take sparse screenshots on the original presentation
timeline. Keep simulation ticks separate from presentation serials and
verify each capture against its actual presentation marker. Inspect fast
motion, the nearest stable frame and a later room. Matching simulation
logs and a zero error count alone cannot establish image fidelity.

## Check conditional waves and isolate fast builds

A prepared save can bypass an entire wave. Inspect the room script's
timer, rank and death tests before reusing a successful save route.
Record the first zero HP, script credit, removal and each new spawn as
separate events. A credited enemy may still occupy a live slot when its
replacement lands. Match the original placement, runtime dependency,
selected model, live handle and audio bank before sharing behavior.
For two approaches with similar failure times, compare the player yaw
with each attacker's relative position before changing the input timing.

Separate scratch link paths from ordinary test outputs, even for two
invocations in the same session. Include compiler and flags in object
cache keys. Capture the executable digest at launch and check it again
at verification. If a different build overwrote the path, retain the
failure and compare a rebuild from the same source with the archived
digest. Never replace the recorded digest with the current one.
A lower optimization level on the edited file can speed up exploration.
First compare every sampled state, actor, roster, input, resource and
stop against an optimized run. Promote with the production settings.

Before queuing a sweep, resolve the intended Git commit in the integration
worktree. Require the build receipt to match that full commit as well as the
binary hash. An old executable with its own valid receipt can silently
reproduce a fixed bug. For an experimental patch, record its digest and the
base commit separately. Validate both before sharing the probe. Wait for a
background build to return its identity before deriving dependent jobs.
A missing revision must never select a historical default. Read-only
inspection of a pinned past run is independent of the current checkout.

For impact retries, record the last completed sample and the next cursor.
Read the actual overlapping intervals in the selected SEQ. Some animations
cross an interval boundary in one update. Retain the hit source and issued
clip through the sound request, then check which timers have advanced when
movement consumes the hit. Cover both phases in one test. If the original
logic issues a new fall clip, verify that clip and the saved damage on
landing. Requiring the interrupted clip for the whole fall rejects valid play.

## Promote a short input route to New Game

Anchor a short diagnostic to a full replay by room, player state and RNG.
Derive both the tick and Move offsets. Map only physical inputs including
releases. A held Move can have several distinct polls. Compare each
poll before stitching. Re-run the full no-card route and check every
player update and the actors by stamp across the overlap. Compare state,
HP, RNG, position, yaw and cooldown. Different handles between two
independent sessions are fine, but the handle for each live enemy must
stay stable within one recording.

Read the command at the selected slot after each shuffle. A timing change
can put the same command in a different slot. Record button edges, axis
samples, confirmation, simultaneous HP transitions and individual
removal times. Verify the next pair's behavior before claiming a wave
has ended. Keep a regression recording with no optional room traces
to catch accidental dependencies on the last actor parsed.

## Verify a split gate

Check the trigger, the room flag transition, the new roster, removal of
the blocking collision and the final positions of both panels. The
stage task can finish before the second task ends. Check both clocks
against the same epoch. When converting a raw control recording to an
update-indexed tape, group samples by room and Move. Preserve any
button changes during a held Move as explicit offsets. Run the result
from startup, rejecting unused inputs and comparing the resumed samples.

## Reduce repeated trace output

For an input search, keep the executable and entire controller tape
fixed and move only the observation start to just before the branch.
Check that all retained enemy records, roster changes, player updates,
room posts and the first stop match an unrestricted control. Always
rerun the winning tape with the full production verification path.
Do not infer a speedup from the byte savings.

When a Take fails, compare the previous motion invocation with the
original call site including its delay slot. A missing release flag on
a walk-to-attack transition can first surface at contact, many ticks
after the bind. Cover each predecessor and assert exact random draw
counts across denied releases and retries. Start each independent
trial from a saved invocation so earlier effect records cannot leak.

## Verify combat progress across a room

Record HP changes per actor handle, room credit and first absent tick
separately. A blocked hit can restore HP within the same update. A fallen
actor can stay present after credit and still receive another contact.
Compare the room epoch, roster identity, dependency, gate bits and actor
count on every tick. Require an unambiguous pending actor for each single
counter increase. Split simultaneous defeats into a separate check if
the game exposes no attribution. Keep the original route-specific checks
when adding a more general verifier.

When an encounter begins with a scripted introduction, check whether the
game replaces its actors before handing control to the player. Anchor
the live roster at a verified script boundary. Keep later handle changes
visible. Include optional waves in the expected population for that run.
Measure the last hit, each room credit, exit enablement and the first
update in the destination separately. Some games retain defeated actors
as interaction targets. A missing input sample during a cutscene is
insufficient to date a script event. Use adjacent completed states with
the same room identity and check how the host orders its callbacks.

When shortening a route for input search, compare the recorded input
clock and the player update clock through the first divergent frame.
Count controller samples after death separately. A successful short
route needs a complete replay before using it as progression evidence.

## Check controller timing across a save menu

Keep the number of distinct player updates, tape rows, and controller
polls separate. Several actions can share one Move. A held value can also
span many polls. Check offsets, actual button values and the final
consumed row. Capture the menu phase and choice when they change. Feed
input only on interactive frames that are ready to present. Match the
choice, release and confirmation across both builds before inferring
a transition. Name the room of each reported HP sample.

When two runs diverge before the first changed button, compare recorded
audio release waits at every room boundary. Preserve the divergent trace.
Use a verified reference whose controls agree through the boundary to
repeat measured waits for a controlled comparison. A full run should also
check the wait count, ordering and successful release. Avoid importing a
later room's waits into a branch that diverges before the handoff.

For a local diagnostic that enters a room from an earlier save, compare
the first active player update, random state, room flags and every enemy
through the proposed branch. A loading delay can shift the random state
before actors spawn. Record the first unequal tick even if the sequences
later agree. Keep local build hooks and captures separate from shipping
code. Confirm the selected route with an unmodified build from New Game.

## Verify a battle through the first active frame in the next room

Validate every player update, roster row and actor handle. Track a positive
initial HP, the first zero, and removal separately. Filter scenery by
verified type and stamp. A defeat, a reward roll, a wallet increase and a
room transition are four different observations. Include a losing input
as a negative control. Keep the original tape when shortening its unused
tail and compare all state and pad rows again.

Use the start of a held reaction to branch the input search. The actual
HP debit can happen many moves later. Record healing separately from hits.
A zeroed player during teardown can be normal. Prove the outgoing active
state, teardown, destination initialization, and restored actor in order.
Require positive HP before teardown and compare HP and currency after
arrival. Keep ordinary death detection strict for active gameplay.
See tools/verify-r105-battle.py for one CPU route with a transformation.

## Distinguish a death from a missing input

Keep the original controller tape and both immutable traces. A post-opening
Move can span a pause. Compare every sampled pad and offset before deciding
that a tape ended early. Run `tools/verify-r100-device-case.py` with
`--cpu`, `--device` and a fresh `--output` first. Only investigate a
death when the strict check reports incomplete room input coverage.

For an observed death repeat with `--death-prefix` and a separate output.
The result `verified-device-death-prefix` covers the consumed inputs only.
Every missing Move must form a consecutive suffix in the same room. The
last live device observation must match the paired pad sample. Require
each subsequent tick through the cap with zero HP and death state 2.
Reject interrupted logs, revivals, skipped controls inside a live Move
and room changes. Report unused rows separately. The final R100 player
sample in the report does not describe the player's HP in a later room.

## Compare a native crash with a clean replay

If the executable has no matching PDB, preserve the exact executable,
link map, object files and build manifest before rebuilding. Use a debugger
to record the module base and faulting instruction. Subtract relocation
and map the instruction back to the matching object's section. Verify its
hash and bytes before using inline debug lines. Check the invalid operand
against the runtime actor type. A closing motion can still own a queued
effect after a hit changes the live action on the same update.

When enabling longer events, audit every table indexed by cut number.
A table storing both the start of each cut and the end of the last cut
needs one extra entry. Check camera, lighting and fade consumers together.
Exercise the actual longest event and compare each boundary against the
sum of the original cut lengths. A corrupted track pointer may first fail
in a later reader. Confirm diagnostic code is present in the specific
compiled module before relying on the absence of a log line.

Keep a crash comparison separate from a successful replay. Require the
same seed and input hashes. Compare the last complete game state, actor
list, individual actors and resource counters before the fault. Establish
when each input poll is published. A poll logged by the following update
can end one tick earlier. Verify the fixed build crossed the fault and
cleaned up, then test it again from a normal game start.

## Compare inputs and the interrupted motion

Before treating a longer replay as progress, check both the authored
controller file and the rows actually applied. An appended suffix is only
comparable after the old file was consumed in full and its bytes survive
unchanged at the start of the longer file. Keep input tick and the first
affected state separate. With God Hand's R105 Retry runner they are 24859
and 24860. An earlier dodge makes a new branch. Retain the old tape and
compare only up to the last unaffected state.

When distinct branches stop at one contact, inspect the issued motion and
sequence pair, its original call flags, blend and start, the sampled time
and the next cursor. Zero observed flags can be an empty track or an
inactive interval. Check both against the actual resource. A short blend
alone cannot distinguish a looping stun from a dodge. Follow the damage
through the reaction and the next motion's release, effect and sound
retries. Check HP and random state as well as the action number.

## Check both sides of a paired action

Record the actor, resource generation, issued motion and sampled interval
before the player borrows an animation. Follow the original condition that
ends the borrow. The actor can change motion, leave the manager or retire
while the player's clip is still running. Check copied views, reused slots,
stale resource handles and expired timers separately.

The same field can have two roles during a single update. In God Hand,
236190 reads a signed timer and the sampled hold interval. During 25BCC0
the enemy previews 50 damage, restores HP, then stores a lethal selector
in the timer field. Suspend while releasing the hold. Verify both possible
new motions, including a mismatched pending call. Resume the selected call
and check the eventual damage and Heat separately. For lethal interruption
record HP before the hit, power and clamped HP independently.

## Measure queued work separately

If simultaneous launch requests finish in waves, look for a second
scheduler inside the runner. Record admission wait separately from the
child timer. On Windows keep the same per-session allocator, surviving
child check and cleanup when testing a different number of workers.
Retest the original default and abandoned launches. Compare the whole
batch from the first launch record to the last receipt. Use the same
executable and inputs, check every completed state, roster, terminal
code and tick, and keep the two sets of receipts. Concurrent CPU timings
are unsuitable for estimating graphics frame rates.

## Trace held objects through both release paths

When a pickup succeeds, branch the physical input after the last matching
state. In one case let a hit interrupt the carry. In another, request the
throw. Verify the object handle and its live type at pickup, release and
impact. Check the paired object and player clips by suspending first the
object call and then the player call. Retrying the second must not bind the
first again. Keep impact, the break callback, the item lottery and final
retirement as separate checks. A zero-error input tape can still end with
the player dead or the room uncleared.

For God Hand use the QA_PLAYER_PROP events and keep QA_PLAYER_PROP_STOP
separate. When two runs stop at the same audio address, compare the caller,
requested and selected bank/program, actor kind, state, sample offset and
original sequence record. Match source lines to each run's frozen revision.
A PCM observation alone cannot prove that a voice was submitted.

Keep the credit before a pickup sound separate from the completed award.
Log the room, clock, item, previous and new amounts and actual cue. Retry
a suspended sound without crediting the item twice. A prior award in
another room cannot establish success. Verify queue capacity separately
from signed balance limits, including arithmetic wrap before saturation.

For a guard compare the Take packet with the enemy state on the completed
frame. A zero in the packet can be transient. Test the same clip on both
sides of the damage threshold, with the normal event and with the cue
suspended. Check the timer, restored health, random stream and original
motion owner on resume. A shared animation alone cannot establish whether
the actor has an attachment. Check the live equipment registration first.

## Verify the active Windows build

Keep the archive comparison available after the shared executable changes.
For an immediate test in God Hand, add `--current-worktree PATH` to
`tools/verify-build-source.py` with the frozen snapshot, both Windows
receipts and the launch records. This also checks the original source
directory, clean Git commit and tree, plus the executable actually present
at each recorded build path. A dirty tree or later commit cannot certify an
earlier build as current. Omit that option for an explicitly historical run.
Matching build identities establish provenance only. Verify the completed
gameplay ticks and final room independently.

## Trace the first change across actors

When a player coordinate diverges, compare the preceding per-actor states
by room epoch, handle and tick. An enemy can have changed its final root
delta one tick earlier, even with identical HP, AI state and RNG. Check
the branch delay slots after the reaction selects its next mode. Test both
the selection and the last timer and root updates on a real motion.
Keep the failed prefix comparison. If the original instructions support a
changed trajectory, replay the same input from startup against the revised
build twice and label each comparison with its own references.

## Share controller planning and preserve independent evidence

For long recordings, group only the inputs through the Move where a fix
can first affect play. Include repeated polls on frozen Moves and keep
the launch, executable, audio, Retry and card identities with the group.
Use one representative for a quick experiment. Verify each distinct
continuation on the final revision before claiming coverage. An input
match alone says nothing about actor state, scheduler order or RNG.
For God Hand, run `tools/group-r100-replay-inputs.py --through-move N`
with the recorded case directories. Wait for the parent's verification
receipt before deriving a new recording.

A turn, traverse, second turn and attack can share one input plan. Use
the last verified player pose to estimate movement and check every
resulting controller sample against the intended time windows. Compare
the entire trace before the change against its parent. Confirm the
actual actor and contact on the replay. A visible HP value alone cannot
identify a room objective. Retain examples that survive the gate opening.

## Follow the second contact

When two identical button presses reach the same opponent, record both
live motion rows and sequence times, the hit publication, health and
reaction phase. The second contact can interrupt a different move. Reuse
the original actor and publication checks, verify the intervals against
the animation data, and reject a stale sample past each boundary. Confirm
that retries after a sound wait consume no extra random numbers. Exercise
a no-contact path through the same actor's return to idle. Report a contact,
a damage write and a completed recovery as separate observations.

## Shorten the route with the game's own save menu

First record a verified write on a disposable copy of the player's card.
Start a new process through the normal load menu. Pin movie polling and
any sound waits required before the load. Save that run as a candidate,
start again independently and compare every input and state, slot contents,
target room, HP and return of control. Keep the user profile read-only.
A cold load or Retry can advance the RNG differently from continuous play.
Compare each path to its own baseline. Transfer only controller inputs
between paths, never a memory image. Confirm each fix on the long route.

For this port, `record-slot-reload.py` performs the two launches. Use
`proof/` as the reference. If the target is a later fight with low HP,
try the real Game Over and Retry flow. Check the continue counter, HP,
inventory and room together before branching. Use `summarize-cpu-stops.py
--triage` with several batches to find the cheapest reproducer. Keep
variant, issued MOT/SEQ and sampled flags separate even at the same PC.
Full prefix verification remains mandatory for evidence. For hits during
a combo, check every 2A8578 call and its delay slot. A zero low half of
T1 executes the release at 2A85B8. Correct both the motion producer and
all resumed consumers before interpreting a stale release flag.

## Integrate changes once, then check the actual transitions

When multiple routes touch the same actor or sound services, keep one
working tree as the integration source. Before building, check for
unmerged paths and run `git diff --check`. Freeze a clean revision for
all replays of a combined change. Retain the original failing run and
record the mapping from incoming fixes to the integrated revision.

Compare the test report's lock wait with the work done while holding
the writer lock. If the queue is slower than the build, first serialize
the writers and run the private test copies after unlocking. Use
`--precompile-focus-on-wait` only for long waits with an eligible split
test. Check `focus_precompile.used` and the total elapsed time. Time
outside the writer lock still counts. A changed nested include must
invalidate any object prepared before the lock was acquired.

For an interrupted fall, keep the successful Take last after negative
trials. Carry its HP, timers and random cursor into subsequent Move
calls until the next C1 is issued. Include overlap frames where two
SEQ bits are set, then test both results of the original branch.
A retry after releasing the old C1 must check the pending call's
original source and damage record independently of the generic motion
parameter check. For a fade, inspect every simultaneous voice. Reaching
the same PC on the same tick with a different request, sample or
pending state can be a second cause.

Before extending a controller recording, inspect how its reader selects
the next sample. A tape keyed by player updates can have a second index
within a paused update. Keep those rows in order, including unchanged
neutral samples that advance the index. Check the input trace at the
recipient. A full earlier prefix match alone cannot verify a new press.

## Avoid repeating the opening for every contact

Group stops by the original dispatch and the invocation that owns the
current motion. Distinguish the registered object from its runtime selector.
Read the asset once, find candidate rows by both offsets, confirm the
caller and test the actual flag intervals. Feed a published collision into
the damage handler and continue through the next motion in a short test.
Check both mirror choices, rejection before mutation and retry after each
observable side effect. Count RNG calls even when both arms select the same
row. Confirm the integrated change on a cold replay with the original input.

For concurrent Python and native verification, set
`PYTHONDONTWRITEBYTECODE=1` before launching the suite. A parent's `-B`
does not propagate to a new interpreter. A generated cache under authored
sources invalidates a frozen build. Keep the namespace check and investigate
the added path. Keep normal movie polling for acceptance when audio samples
diverge, even if every controller and gameplay state matches.

## Validate a family of interrupted motions

Work from the selection table and the published motion call. Share the row
list between the producer and later consumers. Keep a one-frame event
condition local to the event. After a hit changes the action, identify the
interrupted clip by its recorded owner, generation, motion, sequence, start,
blend, mirror and release fields. Once the next motion binds, switch to the
new evidence. Requiring an old action or a first-frame flag throughout the
clip can reject a valid recovery several steps later.

Expand the actual intervals independently of the production query. For an
inclusive track, populate a test array by OR-ing each interval into its
covered ticks. Check both sides, adjacent intervals, overlaps and a timer
change. Sample the completed frame even when the next frame has already
advanced. This port uses `tests/core/attack_interval_fixture.h` for this
check. Test mismatches in caller, row, mirror, effective input and resource
lifetime. Keep a negative control from another action on the same skeleton.

Feed more than one original contact type through a shared clip. Independently
verify damage, restoration and the generator position after each service.
The same falling animation here uses different draws for two actors. A
correct HP total can still leave the next choice wrong. Include the resumed
move and effect retries, then run a real input tape. A test with an injected
sample or collision ledger is evidence about the isolated caller only.

### Resolve an interrupted motion from a recorded stop

On this project, save a fresh JSON report from
`tools/summarize-cpu-frontier.py CASE --output REPORT`. Use
`tools/inspect-motion-cues.py --index INDEX --asset DAT --frontier REPORT`
to look up the retained motion and its exact companion sequence. Read
`last_sample` and `cursor` separately. A pending sound at the next cursor
can stop the step before its flag track becomes the completed sample.
Rows show authored values before remapping. Check the resource identity
against the launch and verified disc index independently. The report
cannot establish which future action or sound actually ran.

When the same move is reached from another AI mode, retain the incoming
pair before the first random choice. After the bind, require its new pair
and keep the selected variant across a paused call. Test the old negative
case with only the mode changed, then drive the real preceding motion.
An input trial can finish after player death. Report the terminal HP,
enemy roster and room transition separately from input completion.
Use the player array from the terminal QA_NATIVE_STATE record. Report the
QA_R100_GATE counter with its own tick even when a later room is active.
Use QA_ENEMY_STOP.move_context only when known. It records the pending AI
stage, home mode, timer and distance bits at the stop. Compare the issued
motion against that caller before testing a changed mode. A raw t1 of zero
at 2A8578 calls 2A84A8 to release the previous sequence.

## Schedule verification from one frozen revision

With separate native-test and Windows build locks, overlap the CPU
build and replay with focused tests of the same immutable source. Wait
for both, check the launch and build hashes, and record queue time
separately from runtime. For a long suite, use private copies only for
tests already reviewed as independent. Preserve the writer lock for
everything that still uses shared build files.

A simulation tick may have no input poll during a cutscene or death.
Select the last real controller sample for input comparison and compare
all state records through the requested end separately. In an ordinary
window, tie each key to actual down and up edges in the target process.
Verify a present around the captured frame. Record whether the same
enemy actually lost HP. Keep process output muted for automation.

## Shorten the loop after a recorded failure

Group failures by caller, actor, last completed sample, pending request and
old motion. An address alone can group unrelated failures. On God Hand,
run `tools/check-native-syntax.py` on the edited C files or local .inc files
before joining the shared build queue. Combine focused tests for the changed
consumer and adjacent timing, effects and sound. Keep a full run for an
integration checkpoint. Test the handoff from the preceding phase. A unit
test that enters the movement dispatcher directly can miss a timer clear,
the previous target position, release ownership or an active sound.

For each failed raw recording pass `--retry-raw NAME=DIR` to
`tools/replay-cpu-routes.py` with a pinned receipt and fresh destination.
Keep the generated plan and use the archived build to compare each prefix.
For alternative controller inputs use a fresh `--plan` batch with a common
`reference`, explicit `through_tick` and each branch's inline `segments`.
The runner checks the original prefix, writes independent tapes and reports
the first changed tick. Compare batch wall time separately from per-route
permit wait and replay time. A matched prefix can precede an extension
that stops early. Check the terminal tick, frontier and changed_input_reached.
Run the winning branch again from the start on the archived build.
Use `tools/inspect-replay-rng.py` to recover candidate draws offline.
When a summary omits the cursor, use the matching terminal scheduler
sample in the hash-checked trace. A suspended tick can already have
consumed draws since the last completed frame. Seed the native test and
advance it by the reported `consumed` count. Check the next word and the
actual caller independently. For a damage counter, vary the saved HP
above, at and below the hit power. A zero displayed after damage can
still be reversed if the original function tests the earlier HP. Never change
the game's RNG to obtain a preferred outcome. A new room lifetime after
death may reuse actor stamps. Split it from the prior attempt, even if
the room number stays the same.

## Verify a fresh save through a new process

Keep the recorded writer, the fresh writer and the title-load recording as
separate cases. Check which saved file the old load started with. Validate the
fresh write against its completion frames and on-disk checksum, then use the
fresh writer's actual files for the next launch. When writers stamp real time,
compare every byte outside the documented timestamp and checksum, verify both
timestamps, and compare every other slot and icon in full. Confirm the second
process's selected room, player state, physical input and final card manifest.
God Hand's CPU runner accepts both writer directories with `--profile-from-writes`.

Before replaying a long controller variation, locate its first changed sample
and compare that tick with the observed stopping point. Compare decoded samples
against the input actually consumed by the old run. Two files can have different
hashes and supply the same controls through the stop. To reuse an earlier gameplay
observation, also match the executable, initial save, extra input polls, and
movie and audio timing. God Hand's `compare-pad-prefix.py` checks the pad channel.

## Measure an encounter in the ordinary executable

For an attack whose target has not yet been confirmed, record the ordinary
input edge, player position and heading, and each relevant actor's identity,
action, position and HP before and after the attack. Follow the same actor
across complete samples using its room lifetime and registration handle.
Rooms may register later waves before they enter the fight. Check the
original encounter's activation conditions and observe the target landing or
moving before using distance to time a button press. Keep any distance
threshold in the test driver. Attribute damage to an attacker only when the
game also recorded the hit source.

## Reproduce an ordinary window failure

Record the input at the game boundary after keyboard and controller inputs are
combined. Keep the digital word, wire-axis bytes, focus and port connection for
each tick. Presses, releases, repeats and game-side directions can then be
recomputed by the existing input adapter. Record the post-tick state separately.
Check that diagnostic fields such as the RNG are populated in the shipping
build. A field can be present in a shared structure while only the QA build
assigns it. Preserve that recording and recapture the missing observation.

Compare the launcher's state before launch with the state the game sees on
its first tick. A Windows launcher can create an empty save directory before
mounting it. An absent card and an inserted empty card take different boot paths.
Replay the recorded controls through those menus with any automatic QA button
presses disabled. Verify from tick one, including the first frame before the
window gains focus. At the first difference, compare the input sample, mounted
card status, movie and audio readiness, and game state at that tick.

If full frame pacing restores a menu audio transition, look for a finite set
of real audio sources immediately before the recorded release. A QA-only,
bounded wait can replace whole-run pacing when the backend reports all those
sources drained and the game neither ticks nor processes input during the wait.
Derive the checkpoint from each recording. Even two ordinary New Game runs on
this port selected the same room one tick apart. Verify every input, RNG and
state from the first tick and retain full pacing for recordings with additional
device dependencies.

The ordinary replay runner can derive this checkpoint with
`--finite-title-audio-from-window`. It accepts a single measured title release
preceded by a unique room-selection tick. A later death/retry release belongs
to its own scene and still needs to match that recording.

For a completed replay check, require every expected gameplay sample and a
terminal report for the intended endpoint. Compare simulation state by gameplay
update and report tick or presentation offsets alongside it. Use partial
overlap to locate the next failure. When each input produces one simulation
step, verify their order in the log and pair the input index with its resulting
tick. Parse the tape with the same numeric and whitespace rules as its native
reader. Give the comparison tool its own copy of the input card. On timeout
it should reap only the process it launched. Record the observed endpoint and
check it against the route's acceptance criteria.

## Build and source identity

For reruns, reuse binaries when their
hashes and source pins match and write results to a fresh scratch directory.
For parallel builds from isolated source copies, keep scratch and logs
separate and share only content-keyed compiled objects. Check the cache
directory and reused object count in both receipts before timing a change.
Derive source copies from their authored-input manifest. A frozen tree can
borrow tools and original resources through directory links; a recursive copy
that follows those links can duplicate dependencies or disc data unintentionally.
When a shared target replaces its latest report, archive the complete terminal
report before releasing the target. Prefer a builder's fresh-path archive
option so a forgotten copy cannot require another run. Preserve individual
logs too; an archive of the report does not archive the referenced files.
For replay comparisons, keep a copy of the linked executable with its receipt.
Check the source manifest against the requested snapshot and the copy's hash
against the link report before another worker reuses the same output path.
For behavior guarded by a compile definition, check the affected source's
recorded compile command for the required flag, including on a cache hit.
Before launching, use [check-windows-build-steps.py](../scripts/check-windows-build-steps.py)
with one `--require STEP=ARG` per exact argument needed by the replay.
An asynchronous decoder can shift the first input or RNG checkpoint by a
host update. Capture the reference poll schedule when exact replay needs it.
Use a QA-only switch to schedule reads from the actual decoder. Require real
decoded frame counts, decoder EOF and device audio completion in the result.
Record the schedule hash and compare early typed checkpoints before running
the long input tape. Also exercise the normal device-paced build.
When a shared source list feeds the game and QA builds, store that list in
its own small module. Fingerprint it in each build that consumes it. A change
to test registration can then reuse the game's build evidence, while a source
list change invalidates both. This saves a second acceptance run after an
unrelated change to the test runner.

Keep the build report in the executable's scratch directory so each build
preserves its own evidence. When verification and Windows builds use separate
scratch directories, pass each directory explicitly to the release check.
Require a passing full verification report, matching source digests from both
reports, and a match to the frozen snapshot receipt. Fail when a selected
report is missing. Explicitly selected extra files must keep any digest
already recorded in a build report.
Record the process exit code even when it produces no replay report.
## Observe a complete run

When available, use `run-startup-qa.py --scratch RUN --verify-archive SHA256`
to recheck a completed Retry or recorded-pad victory. Use the pinned
`startup-process.json` digest. This mode reads the local logs and captures.
When a project exposes a controlled transition route through its QA launcher,
verify the original menu inputs and the first presentations in the next room.
The God Hand `--r102-walk` mode uses the saved-open R105 fixture and checks
EV04, Continue, R102 movement, and both composited and pre-UI captures.
Its `--r102-punch` mode uses an isolated `profile-load` card. It checks title
load, the mapped Square input, target HP change, and the presented hit sequence.
When the Windows QA launcher offers `--trace-native-input`, enable it to
pin the last observed input and resulting tick on a long run. An optional
`--wall-timeout` keeps partial logs and capture hashes in the process receipt.
Choose a deadline using measured wall time. A timeout records an interrupted
observation with no normal exit status.

## Compare input and state

Use [compare-replay-prefix.py](../scripts/compare-replay-prefix.py) with selected
record tags and a shared exclusive tick limit to verify an archived replay
prefix. Its comparison function accepts a live line stream and returns at the
first difference. Keep the replay runner responsible for the process lifetime,
input hashes, and terminal-state verification beyond that prefix.
When several native checks report one original address, keep the diagnostic
records between the final input and its matching state. Record the failing
source line and the snapshot used to build the executable. For an update
that handles an earlier event, also record the actual object, request and
processing stage. This distinguishes the actor that caused the stop from
other actors updated in that frame.

After restoring a random draw, compare the original route through its first
changed draw. Replay the remaining inputs on the corrected build and read
its inventory and room again. Keep each successful route tied to its build.
For a tag emitted once per game tick, add `--require-contiguous --from-tick N`.
This verifies every tick up to the exclusive limit, even when both logs end
at the same earlier tick. The result identifies the first differing JSON field.
If a presentation counter differs before gameplay diverges, add
`--first-difference-per-field`. One pass then reports the first divergence
of each field and checks both tails for missing ticks. Keep the counter
offset when reporting the first gameplay difference.
If both runs later enter the same controllable state, use a declared checkpoint
and an explicit comparison span to locate the next divergence. Record the full
strict first difference, any fields excluded from the checkpoint, and the first
differing field after that span. A one-tick agreement establishes one matching
sample. It gives a place to inspect the next update.

For a long GPU rerun, first retain an end-to-end reference that actually drew
the target frames. If a QA run omits earlier drawing, keep the original input
and media observations. Compare every input and state, the number of actual
presentations and the bytes of the final images. Account for the omitted
presentations and record the first frame drawn after the gap. Rendering can
depend on earlier frame contents, so validate each new route and interval.
The Windows example is in `docs/qa-bounded-draw-skip.md` in the God Hand
project.
For startup records beginning at tick0, explicitly use `--from-tick 0`.
Add repeatable `--transition-field room --transition-field main` with
`--first-difference-per-field` to retain each side's first in-window value/type
change, including the complete before/after records, source lines and raw tick
delta. The room transition's records also expose the corresponding main state
and RNG, rather than inferring a handoff from a later player-update offset.
Missing selected fields or tick coverage remain validation failures; a field
that never changes has an explicit null transition. These are observations,
not proof of an event's causal identity or a gameplay improvement.

```sh
python -B skill/ps2-source-port/scripts/compare-replay-prefix.py baseline.log replay.log \
  --tag QA_R100_STARTUP_MT --require-contiguous --from-tick 0 --before-tick 1000 \
  --first-difference-per-field --transition-field room --transition-field main
```

Choose the required exclusive tick limit for the actual logs. Exit0 means the
entire requested window matches; exit2 reports a difference or incomplete
window, with validation errors retained in the JSON report.
For PID-scoped Windows input tests using a Python fixture, verify that the
process object belongs to the interpreter that creates the window. A Windows
virtual-environment launcher can create a child interpreter with a different
PID. Launch the base interpreter for that fixture and retain the window's
owner/class/visibility checks.
For older plain-text traces, repeat `--text-prefix` for each record prefix
followed by `tickN` or `tick=N`. Combine `--tag` and `--text-prefix` when
input, state and actual presentation are written in different formats. The
comparison verifies their relative order under one exclusive tick limit.
Use `--before-line-prefix` when the baseline mixes state records and native
diagnostics. This checks every preceding byte and excludes the selected
baseline line, so a recovered failure can turn into a successful state update.

Several host guards can report one original program address. For such a stop,
record the selected handler and the rejecting host source location in a private
diagnostic build. Compare the input and state up to the same contact before
grouping failures from different scenes.

## Verify a room exit with persistent effects

For the same global player effect in two rooms, compare the actual resource
rows, mode, actor, selector, part, pool and live emitter generation. If the
original chooses the effect independently of the room, use those identities
at both attachment and release. Exercise an ordinary exit as well as Retry.
Pause or invalidate the last child in a negative test. Check that failed
validation leaves all earlier borrows intact before testing a clean release.

Record the requested destination, first loading tick, first active tick,
first player update and first presented frame separately. During a cutscene
check consecutive cut indices. Keep the last physical gameplay sample's
comparison boundary separate from the full scheduler prefix while player
updates are suspended. Recheck test fixtures that acquire new nested includes.
A muted output device still requires serial execution under the shared lock.

## Verify a death and retry

For a return to title, verify the press-start prompt, the transition into the
selection menu, and a subsequent selection change as separate events. Derive
the accepted axis from the menu handler. Record the old and new selection
beside the consumed key. A title room number alone cannot establish interaction.
For an enemy defeat, sample health, the death action, the room-owned counter
and the gate separately. The original scheduler may update them on different
frames.

For a pickup, record the selected kind and its owner, the first health change,
the audio request and the first new scene presented after the change. A failed
audio submission can leave the new health in memory on the previous scene
serial. Reuse the same input and card to verify the first completed update
and check that retrying the audio submission awards the item only once.

Capture the frame when health reaches zero, when the retry choice becomes active,
and when the program consumes the confirmation. Confirm the reloaded player
accepts a fresh movement input and measure its displacement. A restored health
value can appear while the room is still loading.

When reentry restores items from a save, inspect both the save serial and the
live object handle. Check the serialized table before and after the room places
its static objects. Compare the two populations against the original room flags
to catch duplicate objects or rewards. Use a copy of the player's save.
Emit one sparse census after each room placement pass into the regular QA receipt.
Record the item kind, live placed count, live runtime count and serialized count.
Preserve repeated entries for the same room. Compare these alongside health and input
when verifying a reload on a second host.

## Extend a route with controller input

When extending a verified controller route, keep the matched prefix and record
only the following physical inputs as finite segments. Save the resulting
tape and its hash. Check the raw samples the program consumed, the inventory
transition, and the final state separately. For a collected object, keep
playing through its removal and verify the reward was credited once.

Version recorded input formats and preserve changed analog fields during
deduplication. Keep the comparable archive schema stable when accepting an
older recording or adding supported input columns.

## Branch from the last living, completed update

- Pin the build, source, hooks, controller seed and room. Recreate the tape
  from its plan and hash the actual tape and trace against the run receipts.
  A plan may include controller rows the application never consumed.
- Exclude the unsupported tick. Stop at the first zero player HP even if
  the host runs hundreds of frames longer or resets HP. Keep the last HP
  per room, actor handle and appearance through that cutoff. Spawn stamps
  alone can be reused after an exchange.
- Fork before a verified hit using the consumed PAD Move cursor. Cut the
  controls at that index, including a partially consumed button burst.
  Preserve the prior button phase and recheck the entire input prefix.
  Subtracting scene ticks shifts input across movies and transformations.
- Verify promising short probes using a fresh New Game replay with the same
  tape. Compare all completed actor updates and the first unsupported call.
  Keep device evidence separate. One update can issue two audio requests,
  including a retry, without advancing the actor twice. For interrupted
  motions compare the recorded call arguments before consulting a mutable
  blend timer or a flag sampled from the installed sequence.

## Keep one integration checkout

Choose one writer for shared motion, damage and save code. Before a build,
verify the repository, active path and branch, and check for unresolved
index entries. For a reproducible snapshot also require a clean checkout.
When consolidating existing branches, record each handoff commit and its
integrated revision. Preserve unfinished changes separately. Review both
parents and their common ancestor where edits overlap. Leave other writers
idle after the handoff.

Use the same frozen executable for independent routes. Give each run its
own profile and output directory. Compare with the matching earlier input
clock and state history. A controller tape indexed by a player update can
issue several samples in one update. Preserve that indexing when the other
room uses a raw sample per game tick. If RNG or event timing changes, keep
the first differing state and verify the actual outcome on the new build.

## Reuse verified static inputs

For repeated QA on one disc and decoder, keep the successful run receipt as
the next reference. The R100 CPU runner reuses their SHA-256 only when the
prior receipt matches its launch record and the open file still has the same
identity, size, timestamps and filesystem change time. New inputs, legacy
receipts and filesystems without a change time get a fresh hash. The tape,
executable and optional movie schedule are checked each run. The reported
byte count covers the runner's input hashing; it excludes game reads.

On Windows, give a portable run access to immutable inputs with
`borrow-input.py --source FILE --destination NEW_FILE` when the project
provides it. An NTFS hard link changes the source file's change time and link
count even when content and the displayed modification time stay identical.
Creating one during a replay can invalidate a concurrent run's input receipt.
Verify this on a small disposable file when diagnosing cache misses. Keep the
portable executable at its expected launch path and the test save in its own
directory.

For a physical input experiment, produce a second tape with
`make-r100-pad-variant.py` and pass it to the R100 CPU runner with
`--variant-tape`. Keep the original launch as the reference. The runner
compares the tick and Move of every row, records the first changed control
and reports any gameplay mismatch before that Move in `variant_prefix`.

When a recorded New Game route has both a CPU and a Direct3D run, use
`verify-r100-device-case.py --cpu CPU_CASE --device DEVICE_CASE --output PROOF`
to compare every player update and the measured movie schedule. The proof
binds both builds and the actual presented capture files. Export a chosen
frame with `export-startup-capture.py --proof PROOF --scene SERIAL --output IMAGE.png`.
A matched technical stop verifies that recording up to its reported boundary.
For a verified device tail or full device replay, select increasing recorded
capture ticks with `--ticks` and a fresh output directory. Full runs need a
tick-based capture plan and no draw skips. Verify each applied sample, state,
world readback and successful Present against the receipt's mapping.

Before a public source milestone, check both the index and every new commit
reachable from the proposed public head. Merges can introduce files later
deleted or renamed. In this project, run `check-public-tree.py` and then
`check-public-tree.py --since BASE` from the release tree, with BASE set to
the confirmed public revision. Preserve the two commit hashes with the audit.

For an integration that touches several archived input routes, build one CPU
executable and use the project's `tools/replay-cpu-routes.py` with
`--receipt LINK_RECEIPT --plan ROUTES.json --destination NEW_DIR --jobs 2`.
Each JSON array entry has a unique `name` and a `reference` directory.
For a raw-controller recording also specify `through_tick`, the last state
that must match from tick one. For an older R100 player-update recording,
set the optional `sound_exit_reference` to the recording of the matching
title exit described below. Paths are relative to the plan file. Keep the
plan beside the private recordings. Each result gives its matched prefix,
observed stop and available audio wait counts. The `extra` count covers new
observations after the measured waits. A player-update replay can disagree on
health, input or timing. Check the aggregate exit status and the individual
comparison logs. GPU presentation needs its own device evidence.

For a drift before the title screen, check the measured movie read polls as
well as the held audio waits. A single poll at end-of-stream can shift the
first game-state change. A legacy launch receipt can lack a schedule even
when its own trace records the entire sequence. Replay those measurements
and compare the actual reads. If the recording contains no measurements,
retain that uncertainty. Another save's timing cannot fill the gap.

### Presenting a recorded New Game on Windows

To replay an empty-card R100 CPU recording in a hidden, muted Direct3D window,
use `tools/replay-r100-device-case.py --reference CPU_CASE --receipt DEVICE_LINK_RECEIPT
--snapshot SOURCE/analysis/source-snapshot.json --destination NEW_DIR --capture-frame FRAME`.
Both link reports must match the frozen source manifest. The runner takes the
controller tape, Movie0 reads and measured sound-exit waits from the CPU case.
It sets the game process volume to 10% and compares player updates, frame
numbers and actual GPU captures. Its idle timeout counts seconds since the last
new game tick. A slow but advancing run can finish. If the child stalls,
`verification.json` records the last observed tick and the logs remain available.

### Camera changes during an update

Compare the stage, actor and effect transforms at the exact presentation
where the defect begins. When the active camera changes during an update,
check which later routines reload the pointer in the original program.
A camera cached at the start of Move can be one frame old even with a
matching input trace. In God Hand, 319590, 31A6C4 and 14D184 read the
live camera. Check the switch and its two neighbors across scroll,
visibility, depth ordering and rendering. Count meshes using each camera
and compare the world and composite images separately.

For render skipping, track reads of the previous display in every draw
producer. Walk backward from the first requested presentation through
consecutive dependent frames. Treat discontinuities as boundaries even
when the game state number stays the same. In God Hand the CPU observer's
QA_DISPLAY_BASE0 mask identifies static, actor and effect reads as bits
1, 2 and 4. Compare the plan with a continuous render on the same build.
Matching simulation state alone cannot certify colors or textures.
Retain the earliest differing region, material and texture source for a
repeat run, including differences that predate the camera switch.

### Effect lifetimes after an enemy leaves

Record a particle's runtime owner while its model and resource are
registered. A factory dependency can differ from the live selector after
a model exchange. Check a detached particle after emitter slot reuse and
again after the actor is gone. Keep its original lifetime, tint and
opacity. When testing, advance both the actor and effect clocks. In God
Hand scaled particles read Work+574 even when the actor's rate was set
through another binding. A zero rate can leave the emitter alive forever.
Include a failed draw followed by a retry and check for extra random
draws, changed payload bytes, stale links and eventual destruction.

### Scene exits that depend on audio completion

When two runs first disagree on a room transition, compare their room and
main-state fields before comparing the first player update or RNG. A hardware
audio callback can become ready on a different host tick even with identical
input, movie reads and RNG. At the original wait call, record the host tick,
room pair, call context, physical device state and result exposed to gameplay.
Replay may hold an early success until its recorded poll. If the device is
still busy at the required release, retain the failed run and its actual
device state. Verify the host consumed the intended schedule and compare the
gameplay prefix again. A rendered device run provides independent evidence.

In this project, CPU and device QA record `QA_SOUND_EXIT_WAIT` at the scene
exit and report consumption at shutdown. For an older R100 recording,
`replay-r100-newgame-cpu-case.py --sound-exit-reference DONOR` accepts a
measured recording after an exact comparison of movie reads and every startup
state field through entry into R100. The launch identifies the measurement
source. The old recording supplies gameplay timing, while its original device
readiness stays unknown. These title states and tick offsets are game-specific.

For a raw-input recording that predates the audio markers, look for a later
run of the same controller tape and starting save that recorded the waits.
Before using that run as the replay reference, check that its comparison names
the SHA-256 of the historical trace and matched every raw input and every state
field from the first tick through the required last tick, with zero exclusions.
Keep the original comparison and the new one. The new run can then replay the
measured waits on a busy machine. Report the number consumed along with the
matching inputs. If the device misses a required release, preserve the failure.

If a fast R101 replay reports a busy device at a measured release, the raw
CPU runner accepts `--window-cadence`. A route plan can set
`"window_cadence": true` for that raw recording. It gives actual audio
callbacks the same wall time per tick as the ordinary Windows loop
(30000/1001 ticks per second). Keep the physical input, wait transcript and
comparison fields identical. Check the elapsed time and tick count in
`verification.json` and the actual release in the trace. On the 4794-tick
Continue recording the paced replay took 160.1 seconds and matched all 34 waits.

For repeated branches, keep each tape, save, movie schedule and audio wait
transcript tied to its own run. Reuse only the verified identities of the
large static inputs. In God Hand, `replay-r100-newgame-cpu-case.py` accepts
`--static-input-reference CASE` for the ISO and decoder. Rehash on missing
or changed strong file identity. Compare bytes read for hashing separately
from elapsed time. Check the ordered player updates and room observations
on a matched pair before claiming a speedup. Use the cooperating CPU
runners' two shared slots across worktrees and leave headroom for audio.

Review `capture_tick_warnings` before a long device replay. A transition
can present UI alone. Check nearby gameplay candidates or retain the risky
tick deliberately. Only a device run can prove the matching world surface.
For a measured device replay, use `--capture-ticks` with the first CPU tick
publishing each requested scene. Confirm the mapping in the trace and keep
all captures outside skipped draw intervals. Compare the original color
and depth outputs around a vanishing gauge, including a nonzero span that
collapses in screen coordinates. Preserve validation of malformed draws.
For audio tests, wait for bounded sample progress on the actual voice
instead of assuming a fixed sleep advances the device under load.

In God Hand, use `tools/summarize-r100-gate.py CASE --output NEW_JSON` on
a verified standard CPU run. Compare the last observed gate tick separately
from the tick cap, and distinguish a counter change, enemy retirement, gate
collision removal and actual passage into the next room. A scripted
counter increase cannot establish who dealt the final hit.

When a full render is impractical, compare two measured device tails
with `tools/compare-device-captures.py BASE CANDIDATE --same-draw-plan`.
Require identical verified draw intervals, per-tick presentation counts,
raw inputs, states, game-visible sound releases and every captured world
and composite plane. The result applies only to the observed frames.
Retain a full-draw run as a separate check.

Before planning a route, resolve the area ID from the actual room data.
For God Hand, `tools/inspect-room-area.py --iso ISO --asset-index INDEX
--room ROOM --area-id ID --point X Y Z` checks the room hash and looks
up an SCA record by its ID. A record index, enemy type and enemy stamp
can share a number with an area. Confirm the polygon and height range,
then check the live inside flag, collision and event prerequisites.
When a repeated turn misses a doorway, derive intermediate points from
a successful traversal and consult `docs/qa-waypoint-pad.md`. Keep the
read-only steering probe separate from the stock replay that verifies
the exported physical inputs.

Before reusing a shorter recording, check its starting card, input tape,
paired trace, completed boundary and the fields and interval previously
compared. For God Hand, `tools/replay-startup-cpu-case.py --check-reference
--reference CASE` reads these records offline. A legacy record without
cleanup evidence needs an explicit interval for the next replay. Compare
the same trigger, owner, phase and decision inputs on the intended build.
Measure time per successful reproduction. Keep the long run for transitions
and for any stop that depends on the earlier game state.

When a long route needs several decisions in sequence, measure the
repeated prefix first. A forward-only QA session can append ordinary
pad and walk commands at complete observation boundaries. Pin each
command to a segment and tick. Leave state and timing untouched during
input generation, then cold-replay the entire exported tape in the stock
executable. Pauses can change physical audio readiness. Require the same
game-visible decisions, keep any physical timing differences, and never
promote a skipped miss to evidence. Keep native stops reproducible even
when the player died. Verify gate state, moving geometry and passage
separately.

For a CPU performance investigation, set `GODHAND_QA_ACTOR_TIMING=1`
on the diagnostic replay. Separate hierarchy, sampling and draw times
by parent scene pass. Check call counts, nesting, failures and clock
errors. Use self times for nested functions. Before accepting a cheaper
floating-point environment guard, verify the emitted instructions,
rounding modes, exact output bits and caller status on success and
failure. Compare the same input tape, including random state. Report
a local saving separately from whole-run wall time.

Use the shortest real save that reaches the behavior under study. Before
moving a fix back to a longer recording, compare the complete contact and
actor state including the original action, attachment, rank and flags.
Keep a controller-only continuation as a control. An actor reaching zero HP,
the room script registering that defeat and the next phase starting can
occur on three different updates. Track each with its own tick, room epoch
and comparison coverage. In God Hand, pair `GODHAND_QA_R103_WAVE_TRACE=1`
and enemy observations with `tools/summarize-r103-arena.py CASE --output NEW_JSON`.
Use each epoch's `boss_hp.minimum_total` for a simultaneous reading.
For multiple runs, use `--batch CASE_A CASE_B --output NEW_JSON`. Inspect
integrity first, then the player's HP and heat at the shared minimum.
Read each stamp's first zero and first positive death poll independently.
If an input branch leads beyond its matched prefix, rerun the extension
as the next reference before calling it reproduced. Carry room epoch,
script clock and sample tick through that comparison. Reuse one original
motion sample check for the Take and the Move after it changes the action.
When a timer selects a clip, verify the clip that was actually bound. By
the next contact the timer may have expired.
Never combine separate minima from different ticks or room attempts.
Read the emitted aggregate and script boundaries. A missing poll stays
unknown even if every visible actor disappears.

When planning a branch from a crowded fight, check the player's heading
and nearby actors on both sides of the first input edge. In God Hand, run
`tools/summarize-cpu-combat.py CASE --at-tick T1 --at-tick T2 --nearest 3 --output NEW_JSON`
with integer ticks inside the enemy observation window. Check `missing_ticks`
before using the results. The XZ distance includes zero-HP actors, the
relative yaw uses radians from the player's forward axis and a coincident
point has no bearing. Follow the same room epoch and actor handle across
samples. A move may buffer a face button while ignoring a shoulder button.
Confirm the actual state transition and yaw before planning a long walk.
Verify the room's defeat counter after retirement and test the original
area trigger separately. A lost HP value or missing roster entry alone
does not establish the scripted outcome.

When repeating a walk on a different save, match several consecutive
completed positions and locomotion states before borrowing input. For
God Hand, use `tools/align-pad-route.py CASE --tick T --donor OLD --search A B --frames N --output NEW_PLAN`
and replay NEW_PLAN with the batch runner. The donor's zero-based input
index equals the last matched state tick. The planner checks raw and
state trace integrity, excludes partial final ticks and never restores
runtime data. A nearby approach may still face the other way or draw
different enemies. Verify the new prefix and judge the actual result.

For a replay speed change, keep the exact same observer windows. Run
`tools/compare-cpu-replay-timing.py BEFORE/stderr.log AFTER/stderr.log`
on complete CPU runs. Check the ordered observation digest and the two
build receipts. Separate host updates, snapshot time and residual time.
Movie waits and post-snapshot logging are already in the residual. Recheck
an apparent improvement with interleaved trials at a comparable system load.
Use the unbuffered recording option when investigating a crash that could
leave the final log block unwritten.

When only late device callbacks require real time, first compare a candidate
fast prefix and paced tail with a fully paced run of the same executable,
recording and starting save. Compare all inputs and state fields through the
last shared tick, movie polls, audio waits and final save hashes. Retain the
first mismatch and use full pacing if any observation differs. For the R101
Game Over No recording, `--window-cadence-from-tick 10500` reduced wall time
from 362 to 50 seconds with all 10,801 input/state pairs intact. Recheck the
transition tick if the recording or device timing changes.

When reviewing shutdown, capture owner counts immediately before the release.
If several original arenas share one native allocator, capture the allocation
call stacks for blocks that survive the stop. Check their sizes against every
byte the allocator still owns, then match the call sites to original allocator
arguments and the current owners. Repeated sizes alone cannot identify an
arena. The God Hand runner records this with `--heap-origins`. Keep its
executable and matching local symbols together.
A real route with zero streams exercises the empty branch. Use a separate
muted device test with queued PCM, a playing stream and a prepared stream to
exercise ownership release. Check allocation lifetimes and whether the same
provider can reopen. Some drivers report activity from their most recent
completed update. Identify which command types the readiness check counts
before using a nonempty queue as a reason to advance the clock.

If a capture and window close happen on different threads, retain the driver's
last observation, the presentation serial and the game's final update count.
An owned window can complete another update while the driver waits for a capture.
Verify the raw input and state of that update before exporting it. Record whether
the requested action finished independently of whether the game shut down cleanly.

When other workers can commit during a long source freeze, select the revision
first and freeze from a detached worktree at that commit. Start builds after the
snapshot receipt exists. Compare the captured file hashes again after the run.
Independent snapshots can share a mutable build directory when the build entry
point takes an OS-held lock before writing and holds it through report publication.
Keep each run's evidence in a separate directory. Verify this using two simultaneous
build requests, checking that both actually run their selected tests and produce
their own receipts after acquiring the shared directory in turn.

## Keep assisted playthroughs stable when a scene changes length

Use a short route for each combat branch. Change HP or position in the
private harness, trigger an ordinary attack and check the button edge,
target handle, damage and next reaction. Record the actual assist in the
receipt. Replay survival and lethal damage separately. A successful
assisted run establishes only the states it actually reached.

For a long run, bind each group of button presses to the observed room
entry and its predecessor. The same title room can appear at boot and
after a clear. A button for the second visit must leave the first alone.
Log the game sample as well as the scheduled input. An input submitted
between updates can appear in the next sample. Schedule a controller
poll for the actual reset callback instead of predicting a final tick.
Check a skipped scene and a complete scene against the same sequence of
later rooms, saved slot, checksum, unchanged prior slots and playable
updates after restart. Keep the same test harness out of normal builds.

When two identical input tapes diverge, compare the first room, RNG,
button and player-state differences separately. Preserve the first
untested AI move and add a short test for that choice. A different
object handle after a cutscene needs a new target check before applying
any assist. Keep a full run for resource handoffs even when a short
route reaches exactly the same encounter.

## Check an interrupted attack through room clearance

Use the same recorded room entry for two pad timings. A small delay can
move the hit from a critical interval to an ordinary interval. Check the
nominal debit, HP before and after clamping, and the game script's own
death poll for every actor. Keep the ordered script events. A zero HP
value alone cannot establish a death, an unlocked exit or a room change.

* On the contact frame, verify the player, the hit packet, the model and
  the sampled animation interval. An invalid source must fail before a
  change to resources, cooldowns or random state.
* After the engine consumes a contact, identify the continuing animation
  by its original invocation, actor, resource generation and HP record.
  A new voice needs its own issuing callback. Check its program and
  request pointer. A different impact cue on the same frame must still
  reach its own callback. Keep deferred audio valid through pose changes
  and reject recycled owners.
* For a retry, compare the original run with a shorter restoration using
  constant offsets measured at readiness. Compare every available
  controller sample, actor, resource, RNG value and room event in the
  overlap. Test the exit through normal input and verify the next room
  separately.

In one God Hand R103 retry, short updates 717–6590 matched long updates
7627–13500. The local tick offset was 6910, the scene counter offset
6908, the player update offset 3318 and the room epoch offset 2. All
5,874 input samples and states, 31,020 enemy records and 22 script events
matched. These offsets belong to those runs only.

A follow-up entered the previous room at the same time on both runs,
yet the first returning actor differed. The short replay had restored
only the arena's persistent page. Capture the pages of previously visited
rooms when testing a return. Compare the new roster before accepting a
cross-room shortcut, even if both players resume on the same frame.

## Speed up repeated combat checks

Read the compiler report before changing the build. Count actual compiler
invocations and time the slow translation units. A cache hit on nearly
every object can still leave a long wait for one large combat file.

For private debugging, compile only the files under investigation with
a separate low-optimization cache key. Verify the actual compiler flags.
To diagnose a failing test, take its compile and link commands from the
last build, verify the archive hash, and put any replacement objects
before the static archive. Keep the test and its outputs isolated.
Rebuild all affected dependents when headers or layouts change. Repeat
the test under the project's normal optimization settings before
accepting the change. Record the two build modes separately.

## Verify a shorter room replay

Keep a single compressed trace. Run `scripts/check-room-window.py` directly
on `stderr.full.log.gz` alongside `stderr-archive.json` with the original
byte count in `original_bytes` and digest in `sha256`. The checker verifies
the entire uncompressed stream while reading room transitions. Include
repeated visits in `--via` and mark rooms that start with state 2 using
`--preload-room`. Use `--final-updates` to distinguish a successful load
from a sustained visit.

For a multi-key exit, record changes to carried and deposited counts,
unlock flags and the destination. Check the original inventory debit
and door request separately. A loaded destination alone can also result
from a test shortcut. After the first transfer, continue comparing until
the next room accepts input. Equal room visits can hide a later change in
random state or player position.

Capture an ordinary room entry and the original room records read on
return. Keep the input clock, object handles and random state aligned.
Restore the game through its normal initialization. Log any assist that
moves the player or lowers HP. Leave the final strike, spawn, drop,
pickup, inventory write and exit check to the original gameplay code.

Compare the same input on both the short run and the long route. Check
the roster, enemy state, item identities, carried count and next transition.
Use the long run to establish progression if even one random cursor differs.
Record the first differing update and when the streams agree again.
A shorter replay can still help diagnose a failure that repeats on both runs.

For a repeated failure, save the caller, action, phase, motion and sequence
offsets, release flag, previous HP and paid damage in the run receipt.
Group failures by the earliest failed check. Compare an ordinary hit,
a lethal hit and an interrupted action where the previous animation is
still playing. Keep asynchronous sound or particle ownership tied to the
resource confirmed at creation.

When an isolated native test fails, verify which writes the original
function already performed at that point. Assert those effects and restore
the fixture before the next negative case. For collision deactivation,
check the linked shape and its object separately. When relinking a single
test, find its exact object path in the recorded linker arguments. Other
objects can appear between it and the static library.

# Room admission, encounter handoffs, doors and movies

Capture room admissions in one long replay. Save a separate checkpoint per
room, its digest, and the original admission and ready ticks. Run matched
short probes from the same checkpoint first. A different roster can change
random draws and scene clocks. Record the mismatch and keep the resulting
state. Compare a few probes with continuous play before using faster timing
or disabling graphics waits. Keep the final campaign test on normal timing.

For mixed CPU and window replays, start with
[triage-replays.py](../scripts/triage-replays.py) and pass the completed run
directories. It reads the small terminal reports, groups stops by room and
address, and flags audio or image differences. Inspect one log per group
before expanding the rest. A cap only marks the end of a bounded test.

For a long replay, save the receipt, last state, exact input comparison
and prefix comparison together in `compact-result.json`. Include the first
sound wait error in `sound_exit_error` when present. A short prefix means
the replay ended before the comparison boundary. Check the first failing
wait and repeat with identical inputs and less concurrent work before
changing game code. Keep the failed report. A retry that passes still
leaves the timing difference open.
Preserve the original verification result when interpreting fades or waits.

For God Hand probes, run [summarize-room-probes.py](../scripts/summarize-room-probes.py)
with the individual output directories as arguments. Each needs a private
`receipt.json` with exit code, a full `stdout.log`, and `stderr.log` with a
placement mask before the first actor update. The first mask identifies the
target. Group matching stop addresses, then fix the shared code path and
retest. Check the reported actor stamps even at a clean time limit. A
changed ready state or updates only in a later room cannot establish a
matching encounter. Keep the raw logs and gameplay controls private.

For an intermittent transition failure, set a gameplay RNG seed only in the
private harness at room admission and log one `LAB_R60A_RNG 3` marker. Run both
versions from the same checkpoint with the same masks, input and exit timing.
Use `summarize-room-probes.py new/* --before old/* --ticks 965` with expanded
folder lists to group seeds that recovered, regressed or lost actor coverage.
Verify any changed ready state and confirm the fix with normal randomness.
A sweep passing after a timing change alone can hide a dangling reference.
Test both actor destruction orders, stopped emitters and surviving particles.

For a blocked actor, pass `--stamps placements.json` with a private mapping
such as `{"R60A": [4, 17, 0]}` in the disc's original row order. The tool
reports the active dependency, AI address and matching sound diagnostic.
It can suggest low and high words for one follow-up probe. Stamp 17 in
this example selects bit 1. Compare the suggestion with the original mask
and use the changed words only in the private harness. Keep the unmodified
failure as the regression case. A later room's stop, an ambiguous stamp
or an already masked row produces no suggestion. Recheck any short run
that changes random draws in a continuous replay before using it as evidence.

Run `scripts/compare-room-visits.py baseline.log candidate.log` on private
native state logs. The default compares visit timing too. When asynchronous
loading shifts frames, repeat with `--transitions-only --require-same` to
check room order, phase changes and terminal stops. Verify live update
counts and the final address separately with `check-room-window.py`.

When a restored cutscene shifts later inputs, use
`scripts/align-replay-inputs.py reference.log [candidate.log] --start-visit N`.
Choose a one-based start visit in each log (`--candidate-start` can differ).
One log gives the input intervals with exclusive ends. Two logs must agree on
the ordered rooms and repeat visits. Copy only the overlap for each visit.
Send neutral input on a longer visit and drop the unused suffix on a shorter
one. Never take a button press from the next room. A mid-visit delay needs
its own event or callback marker. For example, the God Hand R400 opening
moved the first usable input by 684 ticks. Check the event release and the
first accepted action before moving that input. Verify the resulting
transitions and game state separately. Matching spans alone prove neither.

For the God Hand audio scheduler run `scripts/plan-sound-prefix.py LOG 0x701`
from the checkout. Use `--visit N` for a repeat arrival through a sound exit.
The tool reads the project's validated waits, counts only completed exits,
and returns the exclusive `through_tick` for `sound_exit_schedule.prepare`.
Keep the reference tape and launch receipt. Verify actual device readiness
and the consumed prefix. Distinguish game-visible poll timing from the
remaining physical voice count. Compare scheduler and enemy rows separately.

For a placement check, export an independent JSON array of
`[room, kind, minimum]` integer rows from the local asset index. Run
`scripts/check-room-objects.py counts.json first.log second.log`.
Within the room delimited by `QA_NATIVE_STATE` rows, emit
`LAB_KIND id=7 kind=310 actual=310 v=420010` for each resolved object.
The handle is decimal and the other fields are hexadecimal. Use the
declared placement kind, live type and original vtable identity. Count
each handle once per visit. Every return to a listed room must satisfy
its counts independently. Keep a separate route check. Counts alone
cannot show that an object was used or its interaction finished.

A first-tick door can skip a deferred enemy spawn. Before an assisted
transfer, require a live interval for each intended combatant. Log
`NATIVE_ENEMY_STATE` before the matching `QA_NATIVE_STATE` on each tick.
Pass integer rows `[room, stamp, kind, dependency, minimum_ticks]` to
`scripts/check-room-enemies.py actors.json first.log second.log`.
Only consecutive state 4 samples with positive HP for the same handle
and room epoch count. Count each visit separately. This proves presence.
Keep attack, damage and death assertions in their own tests.

For a blocked encounter, keep an unmodified replay to capture the first
missing call. Use a private second run that changes only the relevant
input, HP, cue or effect. Log each intervention when it fires. For a
trigger, use its center from the game's own area data and let the normal
event execute. Remove the HP floor before testing a lethal hit. Check
that the death, retry or reward happened through the original handlers.
Keep test overrides out of release source and use isolated saves.

To test a handoff after a lethal blow, repeat the input at a different
tick with the same build and checkpoint. Use
`scripts/check-combat-relay.py ROOM LEADER_STAMP PARTNER_STAMP A.log B.log --action MODE STATE PHASE`
with one decimal triple per expected action (repeat `--action`). Supply
one encounter per log. The script checks continuous identity, the HP
edge and ordered action offsets. Separately verify a single reward,
the actual input and a full-health control. Compare the live, HP-floor
and lethal paths for a player hit. Confirm both menu button edges and
control after the room reload before counting a retry.

For an encounter that gates a door, use private controls to shorten
the fight. Lower enemy HP and issue ordinary attacks. Test normal
damage, a health floor and lethal damage separately. Record any delayed
attacks, effects or sound overrides. Confirm which hand owns each prop
before retiring a body. Keep live particles updating with their tint.
Retire paused particles only after matching their owner and generation
and validating the batch before the backing bank disappears.

For a team fight, run
`scripts/check-combat-outro.py ROOM A.log B.log --stamps 0 1 2 --money-delta N`.
Adjust the idle callback and state to the title. Check the first and
repeat event paths separately. The checker measures the pause and
return of player updates. Verify the event ID and flags independently.
After control returns, move the player to the authored exit, face the
interaction volume and tap the mapped key. Drive any save prompt from
its live selection and phase. Require the room change and fresh player
input in the destination. A direct transfer can test the destination
in isolation but cannot verify the door.

If the fight hands off directly to results, use
`scripts/check-combat-outro.py ROOM A.log B.log --exit-room RESULTS`.
Require every live enemy to reach zero before the callback pause, the
first idle update during teardown and an uninterrupted transfer. Keep
money assertions on the separate playable recovery path. Swap defeat
order in another run to exercise different attacks and retirement order.

Some results sequences resume idle for a fixed interval before teardown.
Use `--exit-room RESULTS --idle-before-exit N` to require that exact
interval, a stable player update serial during teardown and the new
room. Measure it from a continuous trace. A defeated enemy can spend
fewer ticks alive than the minimum on an endurance test. Check an
unbroken positive-to-zero transition on the same handle separately.
A scene skip that loses the actor does not establish a defeat.

Use private controls to reach the next untested transition quickly.
Keep player HP above zero for action coverage, then turn that protection
off for the player death test. Lower a target's HP just before a real hit,
record the attack, HP change, death motion, removal, scene and destination.
Record any direct zero, defeat flag, position change or cooldown hold as
assistance. A forced zero can skip damage dispatch. Keep a separate run
with the original cooldown to catch missing attack effects. Check the
actor handle again after an intro and bind controls to the live actor.

Before the full build, run
`python -B skill/ps2-source-port/scripts/find-test-clients.py --base HEAD --pc 301c20`
from the repository. The tool reads signatures and the enclosing functions
in Git diff headings, including implementation and inline changes. Use
`--base REV1 --tip REV2` to check a previous change against today's tests.
It can miss indirect callers and changes whose hunks have no function name.
Pair the direct clients with the production caller and the consumer of
the result. Test the whole action word, including phase and variant, when
a shared selection skips the original stores. Keep independent component
inputs distinct from verified transitions.

Replace the old stop address or pass repeated
`--symbol` options. Include direct clients and tests that expected the
previous stop. When adding wet audio, check both music and wet PCM in
the same frame. Repeat the full suite at the milestone.

For an intro that removes an enemy and later recreates it, start the
recording before the old handle disappears. In this project's
`check-combat-outro.py`, use `--intro-reload` for the single-target
case. Check the intervening load, new identity and restored HP before
setting up a lethal hit. A low-HP write made before the reload can
disappear along with the original actor. For a phase change, write HP
once across the threshold. Let the game run its own timer, cutscene,
geometry update and exit. Keep a separate test for the first attack.

When adding an encounter to a long replay, compare the first destination
update to the previous recording. Shift only later absolute inputs,
including extra polls. Convert the observed tick to the input tape's
origin before cutting. Leave earlier inputs and room-relative triggers
unchanged. Require the first route divergence to fall inside the edited
encounter. Replay both credits paths through a new room and a save.

For a grab or unavoidable attack, replay the same checkpoint with
no input, with an escape input, and with a lethal health setup.
A health floor can keep a long test alive. Disable it in death and
retry cases. Confirm recovery with a new movement or attack.
For compatible CPU logs use scripts/check-player-branch.py LOG
--room ID with repeated --at TICK HP STATE ACTION PHASE CONTINUES READY.
This checks the player and retry streams together and rejects absent
or repeated samples. Record the setup edits alongside the result.

For a quick combat check, calibrate the hit tick once, then run
below, at and one point above the damage threshold. Add a full-HP
case and a no-input control. Use scripts/check-hit-window.py with
one --case TICK HP LOG per replay. It checks the same enemy for
three consecutive ticks, HP debit and the reaction state. A health
write before the hit is setup. Keep it out of that window. Check
retirement, reward, exit and normal combat separately. Keep cheats
in private test controls and report them with the result.

If the developer authorizes cheats, use targeted test controls early.
Place the player near each opponent, run the same attack with a health
floor and without it, then replay a lethal setup. Separate control
changes from real hit frames. For a counter that restores health, check
the Take and the saved HP in the damage trace. Use --damage 0 --action
MODE ACTION with check-hit-window.py to require a new action even when
HP is unchanged. The action alone cannot prove a hit or a refund.
When an AI roll blocks a second branch, preserve the unmodified run and
record any forced draw or extra draw in a separate replay.

If a leader stays still, inspect its live peer query before lengthening
the replay. Test each escort and then the full group. Require the last
escort to retire and the leader to start its own next action. A route
that removes actors at spawn covers only the isolated leader.

For a fight behind a long event, compare the full approach, direct
entry and a watched intro. Match the live dependency, state and first
decision before using the short run. Omit one role at a time to
separate an escort failure from the leader's own behavior. After
landing, hold just the idle decision and compare a 1 HP strike with
an untouched HP strike and no input. Check the original damage and
death paths. Keep a separate fight-free exit for event teardown.
A forced exit never proves a win. See references/resume.md.

For a physics puzzle, seed movable objects a little outside each
trigger. Wait for floor and wall correction, then aim from the settled
positions. Keep the solution flags untouched. Run once without input
and once for each trigger alone. A wall can carry an object onto a
plate. Match each input to a hit on a distinct handle, displacement
along the impulse and a change in coverage. For a lever, log the
button callback, camera handoff, mechanism and restoration of control.
Check both approach directions. Exercise a fresh action near the
lever to catch visibility rays that use a different target accessor.

In short automated runs, check the interaction sequence separately
from the last room and stop reason. A useful regression test should
reject traces with the hit, camera return or gate motion removed.
Keep an independent direct entry to the next scene so a late failure
can be reproduced without waiting for the whole route.

For long routes, keep the intended visits in a private text file, one
hexadecimal room ID per line, including repeated hubs. Use
`--live-route rooms.txt --min-final 300` with the comparison to require
the exact visits, no stops and at least 300 consecutive live updates in
the final room in **each** log. Keep this independent of the input tape.
Two logs can agree and still end at the same missing callback.

When a room fails every single-object exclusion, try related objects as a
group. A script can change two chest rewards after initialization. Validate
the assigned IDs on their actual owners, then restore both objects before
accepting the route. Keep the unsuppressed run and the first failing tick.

For a map that preloads the final destination, explicitly include that
room with `--preload-room`. Verify the 2 → 3 load sequence even when the
run stops before the first update. For a developer replay, confirm only
when the tally and destination prompts are ready. Record the number of
updates saved separately from any gameplay verification.

For endings, run the same branch with the movie present and skipped. Compare
a save and a decline separately. Anchor confirmations to the prompt opening,
then budget equal updates after re-entry. Verify checksums on the unmodified
records before excluding any clock or checksum fields. Compare all remaining
bytes and protect existing slots. Load the new record both from the returned
title and from a fresh process with only that record. Carry both runs past
the first camera and actor updates. An input provider may need a separate
sample for a reset poll between ordinary ticks.

For long routes, keep strict timing as the default. When asynchronous exit
waits vary, `scripts/compare-room-visits.py --allow-exit-jitter N` compares
through the first N consecutive live updates at the end. It reports every
omitted tick count by visit, retaining one exit tick only for terminal
4-to-5 transitions. Loading, other live updates, repeat visits and the
order of transitions must still match. Use `--require-same` to fail on
changes. A measured movie delta can be specified with `--expect-skip`.
Check actor state, controls and save contents separately. A room match
cannot verify those. In a private driver only, schedule an extra neutral
sample at the observed reset request, log its original and actual tick,
and move later title inputs by that difference. Reject unexpected polls.

Keep prompt skips local to the target room. A global skip can consume the
next recorded confirmation and divert a later route. Preserve one control
with the fight or prop enabled, then use a separate assisted run to advance.

When a shortcut removes a known number of updates, compare the full trace
against the shortened trace with `--expect-skip VISIT UPDATES --require-same`.
Count visits from one, including any title room in the log. This shifts
later timestamps by exactly the removed updates and compares every other
duration, transition and terminal stop. A mismatch should be investigated
before using the shortcut as a substitute for a longer regression.

## Verify movies on an assisted route

Use three checks when a long movie blocks repeated testing.

1. Decode from the supplied media at normal speed with muted audio. Check
   the sample count, picture count, real video EOF and device completion.
2. In the CPU harness, keep one counter per clip and a separate total.
   Reset the clip counter on the first timestamp. A clock or poll tape for
   the opening logo cannot drive later clips. Fast decoding still has to
   consume each picture and the real EOF before resuming the room task.
3. In a private test build, skip only the movie and retain the original
   fades, waits and room handoff. Compare the next room, its first state
   and the actual stop with the full decode. Record skipped events,
   checkpoint flags and enemy overrides separately from media timing.
   Never infer visible playback or combat completion from a CPU sink.

# Recovering one behavior across encounters

Start from the first failing **operation** in a replay. Record its caller,
published input, current owner, resource generation and the last completed
motion call. Keep room and placement in the receipt so the run is reproducible.
Check whether the original function reads either value before using it in code.

After a change, compare the previous and current functions in the affected files.

    python -B scripts/review-scenario-checks.py HEAD~1 HEAD --function-delta --local room --local stamp --offset 0x640

Read the added and removed sites together. A new room helper in another
function can hide the same list. The two arrows show literal checks and
calls to room-named helpers separately. Replacing one helper with another
counts as an addition and a removal even when the totals stay equal.
These are lexical review hints. Verify the original dispatch and run a
registered actor outside the old list before claiming broader behavior.

To prioritize the next routine, run
`python scripts/review-scenario-checks.py HEAD --functions --local room --local stamp --offset 0x640`
using the script under this skill. This single-revision ranking shows direct
comparisons, calls to room-named helpers and how many different room prefixes
they use. Read the original branch before merging any paths. An original
scene script can legitimately depend on location.

## Check the binding once at each boundary

A movement routine can change the action before it replaces the clip.
At entry, check that the old animation belongs to this actor. During
release, match the pending invocation and its selected sequence. At the
new bind, check the actual motion and sequence together against the
original directory. Before the decision that follows movement, require a
completed sample. A successful bind alone does not prove an update ran.

Test both mirrors. A permissive zero-flag path can otherwise accept a walk
motion with an idle sequence. When constructing a test, issue the old idle
while the actor is still idle, then change the action. Keep the negative
case where a new walk is requested with that old sequence. A phase-zero
check must not invalidate an already playing clip during a later phase.

Read the caller and the callee before deciding two paths differ. In this
port, the slow walk supplies an angular step at 21342C. Its shared callee
scales that step at 2A74B0. Comparing the two callers alone once left an
enemy type turning without the global speed multiplier.

## Keep the controller outside the game

Use the first operation that fails during ordinary input as a regression.
A test controller can choose a live target from the current roster, steer
and pulse ordinary buttons. Bound the session by ticks and lack of progress.
Save the applied input, connection and focus samples, initial save state
and any external readiness schedule. Replay in a fresh process without
the controller. Compare state and input at every tick, including the
failing tick. A matching failure is a useful reproduction.

After a change, replay the old input first and compare up to the tick
before the failure. Check the new result at that operation. Keep any
neutral extension separate from the next adaptive run. A new controller
can hide a regression by taking a different route. Use a small set of
tests to distinguish data dependencies such as mirror, rank, interruption
and re-entry. Avoid generating the product of placements and destinations.

At a shared selector, check the issued call at the producer. The outgoing
animation is still bound when the selector changes the action or facing.
A paused release can invalidate that animation before it binds its
replacement. During the pause verify the pending call and its owner.
After binding verify the issued pair and sampled interval. A surviving
effect may only need the retained model, part and resource generation.
Check the guest callee before interpreting a boolean argument. A flag
that skips release has the opposite polarity from a native request to
perform release.

When only fixtures change after a failed run, keep the exact production
inputs from that run. Restrict the new overlay and formatting pass to
tests and verify the resulting compiled input hashes before reusing a
binary. Formatting a second time can still change lines near the old
edit. In that case rebuild and recheck the changed binary.

## Compare implementations before adding another room

Start from an observed failing function. Group candidate bodies in a local
ELF, then inspect the table and callees behind the differences. These commands
use the owner's local executable. The tools print only bounded summaries.

```text
python -B scripts/group-mips-routines.py SLUS_215.03 --contains 0x173cb0 --allow-jalr
python -B scripts/group-mips-leaf-templates.py SLUS_215.03 --reference 0x173e60 --words 24 --same-offset 0x10,0x24,0x34,0x44
```

The first tool preserves direct call targets, branches, stores, register
choices, stack accesses and delay slots. It can group different constants
and non-stack load offsets, including values that affect behavior. With
`--allow-jalr`, the register-indirect call remains exact and its byte offset
is reported as unresolved. Validate its actual target for every table before
sharing dispatch. Keep indirect jumps and unusual return sequences outside
this search. The second tool searches a fixed window without assuming a
prologue or a single return. Only the listed halfword loads and stores can
change offsets. They must agree within each match.

In this example 14 Move bodies each have one differing table address.
Compare the called state handlers separately. Across 202 words in the
break handler, four sites change. Trace the initializer too. One variant
switches meshes by layer but uses the larger upward impulse of the
node-switched family. Treat those properties as independent data.

Use a single native implementation per operation. Keep the original
order of writes and calls. Test one real instance of each independent
difference and one mixed case. Suspend a provider after the last random
draw and check that retry leaves the stream and fragment records intact.
Read bank and program from their distinct argument registers, including
the delay slot. Confirm the selected audio row with actual game data.
A disabled neighboring row can make an incorrect caller appear to work.
Keep the executable, extracted parameters tied to local assets and traces
outside the public tree. Never execute a guest pointer in the port.

## Group decisions before editing a caller

Start with one failing selector. If several tables decide what happens, put
the common gates first and the parameters or later choices last. Use
`scripts/group-dispatch-targets.py` with `--prefix K --family-of S`. K counts
leading tables and S is the selector. The report ranks the shared prefixes
when S is omitted. All tables are still validated, including defaults.

For example, these local US game tables choose the close attack, facing gate,
extra random draw and far action. The columns are arranged for analysis.
Keep the runtime call order from the original executable.

```text
python -B scripts/group-dispatch-targets.py SLUS_215.03 0x444770 0x7f --first 0x200 --with-range 0x444330 0x208 0x77 0x263584 --with-range 0x4449b0 0x204 0x47 0x263ec8 --with-range 0x444bd0 0x205 0x7a 0x268034 --prefix 2 --family-of 0x200
```

The first label alone groups twelve selectors. Adding the facing gate leaves
ten with three different continuations. Inspect comparisons inside the shared
body too. Some variants read heading or a timer before the final table. A
successful grab skips a second draw. Model those differences as parameters
of the common routine. In tests, compare exact stream position and fields
written by the caller, including arguments set in branch delay slots.

For a motion that can trigger the same selector twice, test the initial
decision at the exact distance threshold, then just past it. Authenticate
the previous sample and the published next time even when the first decision
has already changed the action. A nonzero loop counter alone can describe
the previous stride. Keep map-specific checks only where the original
function actually reads that map or the data belongs to its live owner.

## Recover paired animation tables

Pair the original left and right dispatch tables before comparing their
leaves. In this example, run the command on the user's local US executable.

```text
python -B scripts/group-dispatch-targets.py SLUS_215.03 0x440300 0x75 --first 0x205 --with-table 0x4404e0
python -B scripts/group-dispatch-targets.py SLUS_215.03 0x435940 0x7f --first 0x200 --with-table 0x435b40
```

The fall tables return 12 pairs for 117 in-range selectors. Check the
out-of-range default in the caller too. Follow each pair through its
effect and audio calls. Equal MOT and SEQ offsets can still produce
different sound or direction-dependent effects. A turn group of ten
selectors shares one pair of directory rows across different model packs.
Use the loaded owner's offsets and frame count.

Test three points separately. At selection, try a correct motion with the
other side's sequence and check that the old animation survives. During
release, pause once, change the target angle, then resume with the same
chosen pair. Reject a stale resource generation. On a later frame discard
the temporary opening call and keep only the issued invocation on the
actor. Sample to the real final frame before testing the next decision.
Keep the original call even when its input timer has expired.

## Check whether a shared handler reads a proposed condition

Use `scripts/list-mips-field-uses.py` to compare the field operands in
two routines. The range ends before the address given to `--end`.
Supply a local executable and repeat `--offset` to inspect more fields.

```sh
python scripts/list-mips-field-uses.py "$ELF" --start 0x213710 --end 0x213ea4 --offset 0x16c4
python scripts/list-mips-field-uses.py "$ELF" --start 0x218c48 --end 0x21a218 --offset 0x16c4
```

In this build the first range has no direct access at that displacement.
The second contains 14 loads based on r17. Follow the register from the
entry argument, then check aliases, callers and callees before deciding
what the field means. An absent immediate alone proves no equivalence.

In the approach routine 213768 reads the live dependency. A test had
incorrectly required failure for destination mode 3. Check that case as
a positive transition and retain a separate stale resource test. Give
isolated tests the same owner link and placement snapshot that a real
spawn publishes. Restore them after the call to isolate other tests.
Keep multipart state and equipment attachment checks before playback.

## Test the handoff between actions

Start with one complete actor, its live attachments, the game camera and
the normal pose and collision services. Stop a real animation at its last
sample. Let the selector write the next action, finish the movement update
and dispatch the next update from the original action table. Compare the
issued motion and event sequence with the original directory. A test that
injects the second function address would miss a bad transition.

For example, a successful 23A950 selection of action 13 reached 218C48
through 20FA64. A placement check then rejected the next movement.
Separating movement setup from the continuation let several modes use
the same original actor and directory. Read 436690 before selecting a
dependency table. Check 436F00 separately for arrival and preserve the
near-player test at 21A0CC. An active weapon overrides the selected
animation only after the native selection has consumed its normal draws.

Count random draws at their actual owner. In this example the chooser
needed no draw, but the actor's cloth spring used one in the same update.
Use an isolated retry at the decision to detect double sampling, followed
by a complete frame with its pose effects. Validate the previous clip
before release. An unrelated animation may bind while the visible action
byte is unchanged, so keep the issuing pair check at the call site.

Use representative actors with different directory layouts, including
a stale attachment and a suspended release. A bounded comparison of all
distinct table leaves is cheap. Reserve long routes and device-based
suites for integration, and report their scope separately.

## Group conditional calls by their return paths

    python -B scripts/group-direct-callers.py SLUS_215.03 0x2705d8 --guarded-by 0x157c18 --sites 3

Start with the producer, its delay slot, a branch testing the return value,
its delay slot and the conditional call with its delay slot. With this image
70 sites skip directly past the second call. Another four rejoin through a
branch, nine branch to different continuations and five run one extra
instruction. These are lexical candidates. Check the arguments, intervening
effects, delay slots and all incoming edges before sharing native code.

For example, 23C3B8 and 23D1A8 rejoin the running path. At 23AA70 the
completed clip skips the two root updates. Share the sampling and decision
stages, and let the caller choose both continuations. Keep the issued pair
on the live actor. On a suspended decision, check that pair and the completed
sample without stepping the clip or drawing again. Test an interrupted call
and a forged end flag. A changing end flag alone cannot prove completion.

## Locate shared operations before adding scene cases

From the project root, use the path to the installed script or its copy in
the repository. Limit the scan to the relevant directory for a fast review.

```text
python -B skill/ps2-source-port/scripts/review-scenario-checks.py HEAD --shared-calls --path src/platform
```

The report groups runs of two to six
address-named calls from distinct C functions. It ignores comments, strings,
and calls without an address suffix. Source order can cross branches and
cannot establish the runtime call order. Compare the actual arguments,
return behavior, suspension points and effects against the original callee.

When two calls always follow each other, first match argument scales,
branches, failure PCs and the phase that each successful call commits.
Keep any work between them at its original site. For root movement, fail
the translation after rotation and retry. Check the final position and
angle and try a second update after the final phase. This catches double
movement even when normal playback looks right.

A fast test build needs the same link inputs as the normal build. For
example, an audio recorder can change a harness even if two tests accept
the same arguments. Reuse a recorded recipe or reject a mismatched
transport before running a preview. Reproduce failing assertions on the
previous source with the same test binary configuration.

For a scene action, dispatch the selected callback once. Resolve a local
script only where its original unit or module owns the task. A task can
receive a unit handle, a trigger or a row index. Preserve the argument of
each caller. For geometry queries, test a missing unit, a disabled unit,
the width of the ID, and whether the destination must remain untouched.

For a delayed button press, record the published actor handle and resource
generation in native storage. Copy that identity when the frame selects
a prompt. Resolve the handle again on acceptance and resume. Clear the slot
on cancellation, reuse and full reset. Check a same-address replacement,
a changed battle gate, and a release of the key while a callee is suspended.
Do not use the raw argument as a native actor pointer.

Start a test one dispatch earlier than the handler being recovered. For
example, selecting an action from the original method table can expose a
handler accidentally placed before method selection. A test that directly
sets the resolved method would skip the failure. Suspend one service at a
time and verify that earlier state changes, rank awards and samples happen
once. Test the same shared decision in a second context, with an invalid
or expired owner as a negative control.

## Carry the decision through the callback

A shared animation can lead to different gameplay. Trace the first switch
that binds the motion, the callee that tests contact and the switch that
publishes the result. Look inside the callee for side effects before moving
them into individual outcomes. For the US game, compare the grab tables
with this query on your local ELF.

```text
python -B scripts/group-dispatch-targets.py SLUS_215.03 0x439dc0 0x7d --first 0x202 --with-range 0x439fe0 0x202 0x7d 0x2358a8 --prefix 1 --family-of 0x204
```

Sixty entries use the same starting row. Fifty-eight go on to one player
action and two to another. The reach function sets the cooldown and disables
the attacker's collision before either action. Test the miss, a successful
reach, and suspension at the player callback. A retry should preserve the
selected variant, playback position, random stream and side effects. If
publishing the action cleared a variant, recover the branch from the
published action when resuming.

Follow the actual sampled effect queue to the mounted resource group.
Only the completed sample determines which member and flags were queued.
Compare the bytes used by the consumer with that sample. For a one-based
table, check the count, the selected offset, the next higher offset and
the row stride against the live bank. Check supported particle types and
bone indices before creation. Carry the issuing tag and owner generation
into children so a later animation change does not select a new group.
Test one altered mode, flag or member, stale ownership and natural drain.

An interval mask of zero may mean windup or recovery. Check the actual
sample, the attempt latch, the paired actor and the independent armor
timer. For a motion-end test, first try to return with only the caller's
end bit set. Require rejection, then run the native sampling step through
the end and require success. Count tested selector entries separately from
playable encounters.

## Find the decision

1. Follow the original call to its first shared branch. Record the actual
   input register or field, which flags survive a change of state, and the
   order of reads, writes, calls and delay slots. Include the callee. A zero
   argument may enable work when a branch skips that work on nonzero input.
2. For a switch, group entries with `group-dispatch-targets.py`. Check index
   bias, unsigned range, default, variant and alternate sequence column.
   Compare each group's loads and calls. Keep leaves with extra effects,
   attachment or linked-object work separate until those operations are
   recovered. Several hundred placements can share a small set of leaves.
   Before inferring selector values at a consumer, find the initializer
   that published them. Reuse its table reader when the inputs are stable.
   Check for later writes, swaps and temporary overrides. If inputs can
   change, retain the issued values and validate their owner on return.
   Compare only fields actually consumed by this call. Keep independent
   checks such as contact strength and equipment state outside the table.
3. Separate owner validation, the shared decision, and the caller's next
   action. Resolve the live dependency after a model change. Use the issued
   motion and sequence during a retry even if the AI has already selected
   another action. A supported table entry alone does not authenticate an actor.
4. For dropped items, resolve the original registered handle. Keep the same
   allocation as it moves between loose and held lists. Exercise same-owner
   recovery, other-owner transfer, a stale generation, and an interrupted
   attachment. A room object and an actor-owned item may share a model.

## Separate start and exit decisions

Check where the original reads the actor type, including a second read
after an animation ends. Two dispatch tables can use different lower
bounds and defaults. A shared clip can lead to several different exits.
Record which exits return directly, which run a second selector, and
which can pause after a draw. For a direct exit, test both sides of the
distance threshold and count selector calls as well as random draws.

## Test a second hit without a second rule

An attack can start while the target is swinging. The next hit can reach
the same target while it is recoiling. Look at the original branch between
the collision and the HP write. If it reads only the current flags, use the
completed animation sample and its registered owner. Preserve distinct
floor, air, lethal and amplified branches when the code selects them.

Use a short input recording to exercise three cases.

1. Trigger an opening wave and let it expire. Record both contacts.
2. Start again from the same save and attack during the window. Compare
   the first and second hits. Keep the raw power, HP delta and reaction
   separate. A multiplier can change the paid amount while the combo and
   pressure counters still consume the published power.
3. Interrupt a sound after the debit and resume it. Check that the voice
   order, HP, pressure, random draws and receiver identity survive. Reject
   a missing source, changed motion or stale animation sample before a write.

Share the calculation that produces the hit record with the code that
validates it on return. Test an effect exempt from a multiplier with the
multiplier flag set. A retry must still come from the original caller.
Swap in a different, otherwise valid action with the same damage and
check that it cannot resume the interrupted call.

An old negative test might encode a limit of the previous port. Check it
against the original branch. Keep invalid-data cases. For a valid contact,
replace the refusal with positive checks for all side effects and a retry.
Use reference-table sweeps in tests to check one shared decision. Keep test
room numbers, input schedules and gauge aids outside gameplay.

For a quick native preview, restore the recorded link inputs into a private
temporary directory. Verify the original source hashes. Recompile only a
changed implementation file with the same flags and replace its private
object before linking. Check the output path and record the executable hash.
A changed header, ABI or compiler needs the normal dependency-aware build.
Delete scratch objects when the replay exits. Run the ordinary integration
build before reporting the result.

## Carry a selection through playback

Find the arguments the original code has already chosen when it calls
the player for a motion or a sound. Store the selected directory row and
sequence column at that point. Preserve independent mirror and effect bits.
Use the selected pair on a suspended call. Rereading a changed difficulty
or a later AI state can play another valid clip from the wrong column.

For an exit, locate the registered trigger first. Validate that it is live,
linked, enabled and owned by the active room. Check for script overrides and
persistent locks. Read the destination index from the trigger and validate
both the declared count and the physical length of the destination table.
A copied trigger, disabled link or truncated table must not initiate travel.

When a preview overlaps an incremental build, read the archive and each
linker response file using `read_build_input` in
[clang-preview.py](../scripts/clang-preview.py). Supply a trusted build root
and the recorded path, size and SHA-256 for each file. Link the checked bytes
from temporary storage. A replaced archive can otherwise silently mix an old
test driver with a newer implementation. Keep the normal build and replay as
the final check.

## Exercise a family

- Check the point where each caller enters the same decision. One producer
  may issue a drop before its final motion advances, another during retirement.
  Pin the item, actor, terminal motion and resource generation until completion.
  Validate physical construction and the actual benefit separately.
- Use independent witnesses for both sides of a random branch. Read the
  original thresholds and choose one seed per outcome. Check that the second
  draw still occurs when a later facing test rejects the action. Observe the
  next random value as well as the visible effect.
- Interrupt after a debit or payout and before its sound. Resume with the
  same owner and check that the balance changes exactly once. Substitute a
  second live object of the same kind and require rejection.
- For a retry menu, read the original game-over flag, panel phase and selected
  row. Different lethal moves can leave different poses. Verify the input edge,
  one continue, the reload and a subsequent action against a neutral control.
  Keep any scripted extension separate from recorded physical input.
- Vary context independently of the original decision. Examples include
  pursuit flags, placement and rank. Verify changes to the actual decision
  fields separately. Validate both success and rejection before state changes.
- At each pause, repeat the call once with unchanged inputs, then substitute
  one stale input. Check HP, prior balance, retained power, complete random
  stream, pending sound, release count and the source of the committed action.
- Mutate a table entry in a private test buffer. Verify that a valid alternate
  target changes behavior, an unknown target leaves output intact, and the
  unmodified buffer is restored before the next test.
- During exploration use a bounded controller replay and stop when choices
  stop changing the scene. Compare every available state record through the
  earlier failure. Keep assisted runs separate from ordinary builds and replay
  the unassisted prefix before committing.
- Review the resulting diff with `review-scenario-checks.py`. Count the former
  copies removed and the callers covered. Keep original room events in their
  scripts. Record the remaining behavior gap separately from test coverage.
- Before changing a widely included interface, run
  `python skill/ps2-source-port/scripts/include-impact.py src/core/example.h src/core/example.c`
  with the actual tracked paths. The unique column counts translation units
  reached only through that changed file. If a new operation has just a few
  callers, put its declaration next to those callers in a small shared header.
  Keep one implementation. Use compiler receipts to measure real cache misses.

### Find dispatchers that still depend on per-room helpers

When a shared function delegates checks to helpers named like `r203_walk`
or `gh_r802_step`, literal comparisons miss those dependencies. Run
`python skill/ps2-source-port/scripts/review-scenario-checks.py HEAD --room-callers`.
It ranks C functions by distinct room prefixes, helper names and call sites.
This lexical scan skips comments, strings and preprocessor lines. It cannot
resolve macros, indirect calls, split function bodies or the purpose of a
helper. Use the results to choose a caller to read. Do not remove authored
events or infer coverage from the counts.

Follow the same invocation through selection, motion binding, an interrupted
callback, the next decision and damage during the sample. Resolve direction
once. Keep the chosen row through a pause, check both offsets, and allow
a replaced action selector only after the original caller overwrites it.
Use an unrelated valid animation and a crossed sequence as negative tests.
If a test intentionally invalidates a shared object generation, isolate that
replacement so the next fixture can keep its live references.

## Trace ownership through a shared service

When a hit effect, sound or attachment succeeds for one actor and fails for
another, trace three operations independently.

1. At issue time, validate the caller, the selected source row and the live
   owner. Publish the allocating pool, its generation and the slot serial
   uniformly. Consumers decide which operations they implement.
2. During updates, resolve the recorded slot, row, model and part. Check
   the archive generation separately. A slot can remain allocated while a
   model's archive has been replaced. A pool can also be valid before an
   actor's optional service pointer is populated. Reject conflicting owners.
3. At release, use the original attachment even if the actor changed action
   or turned around. Once a registered source claims a request, a failed
   validation must end the request. Falling through to a placement rule can
   accidentally authorize a stale serial. Preserve the child's allocation
   identity if it can outlive the emitter.

Use paired tests. Keep the original call and change placement or phase.
Then keep the placement and change just the serial, row, archive generation
or part. Compare HP, resource counts and the next random draw. Test the
same case through the real allocator as well as a preallocation view.

For repeated native test builds, derive eligible translation units from the
test manifest. Check the compiler's dependency graph against the current
source snapshot, including nested fixture includes. Cache object files by
compiler and inputs, keep link inputs current, and measure clean and warm
builds separately. Include a same-filename collision test and a changed
header test. A cached test object says nothing about the result of a run.

## Recover a selection once and carry it through its lifetime

If several consumers accept one observed reward, find the original store to
the actor's selection field. Distinguish random initialization, scripted
replacement and publication. Check the live actor, original motion call
and sequence cue at publication. Resume an interrupted factory call with
the same selection. Avoid another lottery draw. During follow and removal,
resolve the actual registered item, owner handle, model, node and resource
generation. Check which reference survives a manager unlink. An unlinked
actor may still need to release a child it can no longer create.

Use a different reachable initialization outcome in a second fixture.
Verify the following update, wrong owner, wrong item, repeated release,
and the next random word. In collision tests, prepare the receiver before
the frame publishes contacts. Refresh the actual shapes before positioning
the other collider. A missing last-hit source points to a problem before
damage dispatch. Never fill the hit packet by hand to make the test pass.

For long development replays, distinguish an unsupported game call, a
stalled input driver, and a successful endpoint. Compare the unmodified
prefix including random state. On a blocked walk, use recent positions
the actor really traversed to locate a return path. Keep temporary assists
and route choices outside game logic, and report assisted and ordinary
runs separately.

## Carry a completed hit into animation and sound

Separate the collision lifetime from the reaction lifetime. At the debit,
authenticate the actual supplier, box, receiver and resource generation.
Keep the numeric contact point separate from the source's world position.
The effect may use the first while the turn faces the second. Preserve
the selected power, HP before and after subtraction, any later refund,
and the flags used at each decision. Publish the result only when its
producer completes. Never retain a borrowed collision pointer across a
yield. In particular, zero HP before and after subtraction does not prove
a hit. Check the actor's completed debit and invalidate it on the next one.

Test both sides of the handoff. Retiring the supplier before contact must
fail. Retiring it after the debit and overwriting the packet should give
the same actor bytes, effect position and generator state wherever the
original no longer reads that supplier. Test an interrupted cue, stale
receiver handle, changed resource generation and a second call to the
completed step. A retry must not award points or draw again.

For a multi-stage animation, find the index bias, unsigned limit and
default target independently for each table. Include the initial clip,
second clip, velocity adjustment and landing decision. Group by the
tuple of original branch targets. Equal animation rows can have different
cue or velocity obligations. Check crossed rows, repeated rows, missing
segments and out-of-range defaults with one isolated selector test on
the user's local executable. Then verify the original binding, sampling,
root effect and handoff in the full caller. At a landing, establish
whether the random draw occurs before the HP test by comparing the
complete generator state, including a lethal contact.

## Keep the previous sample through a state change

When unrelated actions all stop in one terrain, audio or effect helper,
read the original helper and its immediate caller before adding another
case. List the fields the helper actually consumes. Look one call earlier
for a write to the next action. A selector for a future animation can
already be visible while the current invocation still owns the frame.

* Validate the live actor, resource generation, model, actual motion and
  sequence, start, blend, flags, release mode and published interval. Let
  the issuer select the row once. Do not ask the consumer to predict the
  row from a later action or a later equipment state.
* Distinguish a fresh bind from the first sequence sample. If an earlier
  mask survives until the new producer runs, validate that transition
  separately. Check the producer's stored time and window on a sampled
  clip. Test a wrong pair on the same model and a stale source at the
  same address.
* Some final body updates run after the manager unlinks an actor. Check
  the release cursor, mark consumption and the surviving object registry
  and file generation. This grants the remaining work of that update
  only. It cannot issue a new reference.
* Keep a paused ray, sound or effect at its current cursor. Cause a
  failure in the next operation and verify earlier work stays committed.

For equipment, distinguish the initial request, the current attachment
and the detached object. A normal wait draw can happen before a held
weapon overrides its result. A row excluded by an unarmed draw may be
the correct equipped row. Confirm the attachment and the raw resource
pair together. Check what the original branches on at detach. A special
break routine may depend on the parent while the landing sound depends
on the item. Carry the stable source identity across the handoff without
keeping a pointer to an actor that can retire. Exercise both authentic
factories and a mismatched object or generation.

## Separate proof of the caller from the shared action

When a replay gets through damage but stops in recovery at the next
attack choice, compare the callers before adding another admission rule.
Read the original table and its delay slots. Identify the entries that
share a branch, the candidate rows in **draw order**, the number of
draws and any callback before the bind. A single fixed candidate can
mean zero draws. A held weapon can override a random choice **after**
the draw. Those two paths can show the same pose and still leave
different random states.

* Validate the issued motion, live resource generation, contact debit
  and sampled sequence once at the transfer into the shared selector.
  A later re-entry must own the same call, even if the contact expired.
* Resolve current attachment, detached factory and room object separately.
  Record the slot and the resolved object kind in failure traces. A
  nonempty stale slot is an error. Check the current slot again when
  the next action is chosen because a drop may already have occurred.
* Classify selectors by their original targets. Test a shared target
  with two independently registered actors, then change one ownership
  or timing fact. Verify that rejection precedes the next draw or cue.
* A switch containing many entries says little about game coverage.
  Report matched ordinary replay records separately from assisted
  exploration. Use the latter to locate the next shared service.

When focused checks spend more time waiting for links than executing,
overlap verified links with **one ordered test consumer**. Require a
current-build executable identity before launch and disjoint targets.
Join writers before final reporting, preserve the first failure and
check the requested order. Keep device tests serial. Measure the wait
from the first ready executable to the first test, separately from the
total time including compilation and host load.

## Avoid compiling an entire fixture for each test wrapper

Look for C tests that temporarily rename `main` and include a larger test
to borrow its setup functions. The renamed entry may still have external
linkage. This keeps an unrelated call tree live in every wrapper. Where
nothing links to that renamed function from another object, give it
internal linkage only in the include case. Keep the standalone entry and
any intentional calls from the wrapper. Confirm this with the real build
flags and preserve dependency tracking for included C files.

Measure object size and compiler seconds for the same translation units.
Distinguish a sum of compiler times from elapsed build time. Run the
standalone case and its consumers. An unchanged game binary does not
prove that a changed fixture still reaches its assertions.

For replay logs, distinguish an interrupted write or watchdog timeout from
a game stop. A final partial JSON line is incomplete evidence. Keep the
input, inspect the child exit and last complete tick, then rerun with a
bounded buffered stream and a time budget appropriate to machine load.
Verify all records through the requested endpoint.

## Share decisions across callers and builds

When a selector contains two copies of its tail, compare the original
calls and the order of their side effects before deleting either copy.
Write down the early returns, the first random draw and the first write.
A shorter copy may have skipped a real probe. Check its original switch
table, including the index base, both out-of-range cases and invalid
input. Run the shared prefix once and pass only the final decision that
actually differs to the child. A caller proof can expire after the first
write.

A saved invocation and the active caller can coexist. Validate the
caller's model, resource and selected motion and sequence against the
installed pair if the bind is still active. Test a resumed call with the
resource advanced by one byte. Verify rejection preserves actor bytes
and the random stream, then restore the pointer and resume once.

When two Windows QA targets compile the same expensive object, compare
their cache keys and flags. If the keys match, let the second QA build
start after the first publishes its verified cache. Keep production
compilation parallel when flags differ. Check actual cache hits in the
second build report. Do not copy an object by its filename or assume
the two executables prove the same behavior. Keep assists private and
run unchanged-input comparisons against a clean production candidate.

### Identify shared work before adding a case

Use `scripts/review-shared-probes.py file.c other.inc --minimum 9` to
find functions that repeat a sequence of calls and actor-field reads.
It reports source order and ignores some operands. Inspect branch
conditions, early returns, arithmetic, ownership and writes in the
original program before consolidating. A shared helper can validate the
current action, timer and step while the caller keeps the checks that
actually differ for equipment or a companion.

For a recovered MIPS switch, try
`scripts/inspect-switch-loads.py boot.elf --table ADDRESS --count N --index-base BASE`.
Derive the subtracted base, unsigned bound, fallback and branch targets
from the caller first. Classify distinct targets, including side effects
before the common join. The report is a static candidate list. An adjacent
pair of loads does not rule out a conditional child call, and a load in
the delay slot is still part of the branch. Review these by hand.

Keep the selector in the native implementation. Read the caller's live
key and map the original table target to its recovered behavior. Keep
input validation, the issued resource binding and the consuming action
separate. A target query and its UI prompt should agree on the same
eligibility rule, while an independent search may use a narrower set.

Verify the selector against the local executable in one compact test.
For straight-line paired loads, compare both offsets and the base
register. Perturb a dispatch word in memory to prove the selector reads
the table. Also check both out-of-range cases, missing data, unexpected
targets and a suspended call without a second draw. A matching selector
does not establish that every actor can execute every child action.

A test that changes only the current room can expose a misplaced gate.
When the original code ignores that value, require the full successful
path in both rooms with identical effects and random draws. Preserve a
negative test by changing a genuine invariant such as resource identity.
A synthetic change of room in a unit test is not a live transition.

### Test the shared rule before a long replay

When two owners reach the same original caller, compare the data the
callee actually reads. A live weapon can determine the animation,
outgoing hit and impact sound at different times. Resolve the current
hand again at each original lookup. Preserve the committed damage and
the original number and order of random draws. A test that has to
change the level or spawn ID to get through a shared service deserves
a second look.

For a quick diagnostic on a stable build, compile changed translation
units and the affected test into a temporary directory. The existing
link recipe and archive can be reused when their inputs and ABI still
match. Include every changed header consumer. If this is uncertain,
build the target normally. Keep the diagnostic separate from acceptance
results. Confirm the final source with a clean dependency check and the
normal build settings.

A Windows replay can hold an executable open past the end of linking.
Use a temporary copy verified against the build receipt, or hold the
shared build lock until the last replay reader exits. Avoid duplicating
the source tree, resources and object cache for each replay.

## Preview a shared rule before a full build

For repeated edits on the same checkout, use `scripts/clang-preview.py`.
Pass `preview_overlay(checkout, scratch, files)` the final contents of the
changed files as a mapping of project-relative names to text or bytes. Within
the context, compile the original paths with `-ivfsoverlay <yielded path>`.
The compiler keeps relative includes and diagnostics rooted in the checkout.
Check the compiler once with a deliberately failing include in the overlay.
Verify the marker appears and that the original header is unchanged.

Compile all affected call sites, including tests that include a changed
header. Use a private response file and executable and keep prior outputs
read-only. Reuse the matching native archive only for an unchanged ABI and
build configuration. Skip reuse for generated sources, layout changes or
unknown dependencies. Keep the ordinary build, release checks and replays on
a clean frozen candidate. A preview only tells you whether to pursue an edit.

For a shared combat path, verify both selection and consumption. Compare the
native rule with the original table in tests. Reuse its description in the
mixer without drawing another random value. Exercise an actual issued motion
through contact, then corrupt the motion, registration and sample separately.
Check that an additional hit after HP reaches zero cannot award recovery or
spend the previous HP again. Track the live population and the event trigger
separately. A changing spawn count cannot serve as a fixed room total.

## Separate the issued animation from the next decision

For a multi-phase move, record the motion and sequence **at the bind**.
The action may change in the middle of a tick. A turn can already say idle,
or an idle animation can still own the sample as a melee action is selected.
A retry must reuse any direction, random variant and hand choice already
made. Check the resource generation and both directory entries before
consuming the completed sample. Keep the once-only side effects in the
issuer, outside the pure table decoder.

For a concrete example, the three 211C08 tables at 434C70, 434E70 and
435070 describe idle and signed turns. Follow the sampled animation into
262AA8 and use the same evidence for the declined continuation at 212670.
Group the later facing, near and far tables together. The command below
shows why grouping by a single near target loses a branch.

    python -B scripts/group-dispatch-targets.py GAME.ELF 0x444770 0x7f --first 0x200 --with-range 0x444bd0 0x205 0x7a 0x268034 --prefix 1 --family-of 0x205

EM05, EM07 and EM24 share 265808 and 2672B0. EM08 shares only the first
target. It has a conditional draw inside that target and a different
far branch. Check the branch body even when the table entries match.

When replacing a placement check, keep tests that damage the original
request, model, resource, issued pair and sequence sample. If a test
changes only mutable state the callee never reads, keep the input as
a positive control and compare its result and random stream with the
original case. For a fixture entering after a motion step, bind and
run that step. Also enter once without the sample and verify rejection
before any draw. A successful bind alone does not establish a sample.

## Recover the callee before expanding encounter coverage

Use `scripts/group-direct-callers.py GAME.ELF 0xTARGET --sites 3` to group
direct MIPS calls by their local argument setup and immediate return tests.
Supply additional target addresses to compare helpers in one scan. The
report includes the delay slot. Inspect the original bytes around each
distinct branch, including alternate incoming branches. Unknown arguments
and indirect calls still need manual inspection. A group is a lead, not
proof of shared behavior.

* Treat an actor's pose, collision and resource identity as evidence for the
  caller. Let the callee depend only on the values the original reads.
  Preserve real chapter overrides and apply them after the original draw.
* Move mutable decisions into one routine. If a wait precedes a quota,
  consume it in one place. Preserve the decision while waiting for a
  resource. Store the selected request across retries of the factory.
  Revalidate the source before committing an effect or an item drop.
* Look for unhandled callers that ignore a return value or perform their
  own cleanup. The same child call can feed different parent transitions.
  Check both the ordinary and forced paths with a live manager list.
* For an audio interruption, check the request's origin first. An animation
  marker and a direct voice can resolve to the same physical sound. Confirm
  the bound motion, sequence, event position and surface mapping before
  sharing descriptor or sample validation. Preserve the resource generation
  while the audio engine is preparing a pending request.

Exercise a shared decision with different actors, an interrupted retry and
a changed source. Keep location-specific restrictions only where the
original logic or data requires them. Use an assisted encounter to expose
missing behavior, then run the ordinary routes on a clean build.

## Validate the transition once per behavior

Keep the issued animation separate from the live action. Some original
functions select a clip using the preceding sequence, install the new
sequence, and replace the state and mirror before the next update.
Authenticate the original motion, sequence, flags, owner, and resource
generation together. Use the current interval to classify the contact.
Test both directions and make sure a mismatched pair is rejected.

Recover the point where multiple reactions join. For example, if an HP
test precedes both ground and air counters, use one defeat decision after
the debit and before either counter. Check that an interrupted retry
cannot consume another random draw or repeat a reward. During removal,
distinguish a live registration from a retained particle's generation.
The latter can finish without acquiring permission to spawn new effects.

Use the original constructor to derive the set of reachable requests.
Validate a retained request against the choices available when issued.
Later rank changes must not force a reroll. Compare the factory outputs
at branch boundaries and reject impossible flag combinations.

Measure progress using a game-owned event and its downstream result.
A route can keep chasing a prop after combat has finished. Prefer the
live event flag, collision change and displayed interaction prompt over
a hardcoded quota. Record the applied controller samples and compare
against an unmodified executable up to the first intervention. Keep
survival assistance, menu actions, and room transitions distinct in the
report.

For new headers that the compiler requires on disk, pass flat filenames
and contents to `preview_headers(scratch, files)`. Use its directory as
an extra include path for the duration of the preview. The same inputs
reuse a stable path on sequential edits. A concurrent caller receives a
separate directory. Reject duplicate basenames before flattening paths.
Keep the include argument in the compiler key and recheck preprocessed
bytes even on a cache hit.

For Clang previews, key cached objects by compiler identity, normalized
arguments, the exact compiler environment and actual preprocessed VFS
inputs. Vary the header contents in a test. Verify payloads, cap storage
and always relink and execute. Check a warm run in a separate process.
Session identifiers in the environment can invalidate every object.

## Separate dispatch, ownership and geometry

Start with the original switch. For a single table use
`scripts/group-dispatch-targets.py BOOT.ELF TABLE COUNT --first 0 --call-paths BEGIN END`.
Use the first handler and the exclusive common exit for the code range.
The report follows unconditional jumps, shared tails and fallthrough.
It preserves repeated direct calls, and lists conditional paths for manual
review. An identical call pattern is a clue. Check delay slots, arguments,
data reads and the order of stores before sharing any implementation.

When normal BEQ/BNE paths converge, add `--convergent-branches`. Each
successor must reach END with the same ordered direct calls. The tool
leaves loops, indirect jumps, branch-likely instructions, unsafe delay
slots and divergent tails for review. Inspect argument loads and writes
on each arm. One branch may change a secondary object even when the
chosen actor clip looks familiar. Preserve that write at the original
phase and avoid repeating it on a suspended bind.

For a second switch, collect the input values that reach it through
the first switch. Check the second base, count and default independently.
Recover the shared action once, then test a boundary on each side of
the distance or rank predicate, a registered secondary object and its
absence, a mirrored actor, and the exact random stream after resumption.
Do not infer playability from the number of table indices.

For two nested switches on the same input, intersect their runs using
`scripts/nested-dispatch.py BOOT.ELF --domain LOW HIGH --primary BASE COUNT FIRST DEFAULT --selected PC --secondary BASE COUNT FIRST DEFAULT`.
Both ends of the domain are inclusive. Each switch has its own lowest
table input and out-of-range target. Check the instructions that enter
the second switch before treating an overlap as a reachable branch.
The script validates every row and reports compact input ranges without
expanding the default regions.

When an attack table appears inside a longer list of grabs, movement
or sound rows, use `scripts/review-repeated-tables.py src --minimum 4 --shared-runs`.
Indices start at zero and the right end is excluded. This finds shared
contiguous entries in different arrays. Use the default mode for exact
copies. A match is evidence to inspect the callers. Keep filters for
frames, intervals and allowed variants inside the search if aliased
entries can match more than once.

A release callback may suspend a new attack while the old animation
is still bound. Preserve the selected row and sequence column at issue.
Retry the same call after moving the meter across the selection threshold.
Reject the wrong column, a stale resource generation and the wrong mirror.
A retry should neither draw another random number nor reselect a clip.

Check an enemy sound bank in two load orders. Resolve its logical ID to
the current slot before starting the voice. Retain that issued descriptor
while the voice finishes. A different bank can occupy the same slot in
the next room. Verify the requested program, sample, source record and
model, then test the wrong slot explicitly.

Keep the physical model index distinct from the runtime action key.
A registered model may use the fourth alternate geometry and still read
the standard strike directory. Validate the geometry against the original
spawn and resource owner. Dispatch the attack using the live key. To
disprove a placement-based implementation, hold the actor and random
stream fixed and change only the secondary table target in a test image.
A missing target must leave the output and both random streams intact.

Read the branch before the selector and the phase write after the motion
call. Apply entry rules only when the caller actually issues a clip. A
hit can sample an older clip after the next action has been selected. In
tests, bind that clip on its original owner before changing the receiver
state. For a synthetic spawn, initialize both copies of its request and
the room together. Check that a stale copy fails before the positive case.

Check the caller that runs **after** a shared action. A placement list
there can still block a valid animation or let a corrupt one finish.
Use the live dispatch to choose the common path before consulting any
special cases. Keep resource binding, sample completion and selection
as distinct events. Reuse the time calculation from the playback step
for resumed calls, including fractional rates, clamping and loop wrap.
A finished bind, a plausible frame counter or a matching room alone
cannot establish that the last sample ran.

Hold the actor and random stream fixed. Exercise the real room and
a changed room on an action whose original routine ignores location.
Keep both spawn records consistent. Try a wrong motion and sequence
pair, a pending sound, a changed endpoint and a valid completion in
each. Check the new action, next service and random stream. Stop the
fixture there if a later system is intentionally absent.

For a slow boss fight, keep an unassisted run and a separate private QA
binary. Replay the same input through a reproducible point after Retry.
In the QA run, lower the live opponent's positive HP once, log the tick,
handle and amount, then use a normal attack. Compare all inputs and
states through the fork, verify the hit and actor removal, and follow
the result screen into the next playable state. Keep the original save
unchanged. Record which steps were assisted. Never ship the override.

When a sound or hit is authored in the active clip, check the actual
model, resource generation, motion call, sequence bounds, record index,
record bytes and sampled interval. Consume that data instead of copying
the per-frame event list into each listener. Keep bank remapping and
variant draws distinct. A queued voice may start after the next motion
is selected. Verify the captured source generation until actual detach.
A negative test should change the resource epoch without changing its
address. A positive test should advance the action with that epoch intact.

Authenticate the caller's issued motion, resource, hand and sampled
interval at the point of use. Pass the selected profile to one geometry
implementation. Record the origin, scale rule, dimensions, direction,
slot and any bone lookup. Resolve required nodes before mutating the
shared shape. Mirror the profile before dispatch if the original does so.
Preserve fallthrough even when two writes target the same object. Keep
random draws on the original side of activation. An available geometry
description cannot authorize a new attack by itself.

Test a real hit interval through the original action, then read back the
published shape. Require at least one observation. Compare the dimensions
and local offset independently, also testing a changed bone owner or
animation. For shared combat modes, keep the selected attack separate
from the work of applying damage, charging a resource or retrying a cue.
In preview builds, inspect the compiler's preprocessed source markers.
When a test directly includes a production unit, use that compiled copy
and omit the same unit from the explicit object list for that test only.

### Share the decision and retain the owner

Read the callee before grouping its callers. Recover each switch index,
default, dependency exception, early return and random draw. Separate
the proof of a valid contact from the choice made after it. Keep one
consumer of the random stream. Exercise a skipped draw, a miss, a success,
an invalid table and a retry against the original state. A test built for
a downstream sound may need to supply the actual executable when the full
call starts reading its tables.

For deferred requests, retain the winning rule only after validating the
program and sample. Keep direct requests and detached owners explicit.
On consumption check the source generation and resource identity again.
Test a motion change and a stale resource separately. For message rendering,
distinguish the drawing surface from the message resource shared by menus
and scenes.

Use a private copy of a real save. Write a different slot, restart, load,
and check input, movement, combat and ordinary close. Verify the old slot
and the reloaded file by content. Record the actual input and asynchronous
movie and sound timing once. Reuse it for fast comparisons. Never extend a
recorded-input claim into a generated suffix or claim a victory from a
bounded fight.

### Compile a shared implementation once during preview

When C tests include the same implementation directly, measure cold compile
time separately from test execution. Use `scripts/fixture-batches.py` for a
reviewed group of drivers in one directory. Keep an ordinary independent
build for integration. A preview has its own evidence and temporary files.

1. Compare compiler flags and the full link command. Expand response files
   and call `link_signature(arguments, fixture_object, output)`. Group by
   compiler flags, signature and common implementation. A different audio
   adapter or changed path mapping requires a separate group.
2. Pass `render` a list of `(label, relative_path, source_text, signature)`
   with both compiler and linker identities in the signature. List reviewed
   local names in `names` and helpers that share their name with a data
   member in `functions`. Only use the latter for definitions and direct
   calls. Check header guards, file-local declarations and macro scope.
3. Stage the returned source at the first driver's location in the preview
   overlay. Compile and link once. Launch a fresh process per case with the
   label before its usual arguments. The generated dispatcher removes the
   label before entering the test. Compare exit codes and raw output with
   independent runs on the same inputs. Split a group if compatibility or
   equivalence is uncertain. Keep recording and hardware test policies intact.

Example for two reviewed drivers whose local helper `running()` coexists
with a field named `running` in the implementation.

```python
helpers = runpy.run_path(str(scripts / "fixture-batches.py"))
identity = (tuple(compile_flags), helpers["link_signature"](link_args, obj, exe))
# Check the second driver's identity independently before rendering.
assert identity == other_identity
text = helpers["render"](
    [("first", first_path, first_source, identity),
     ("second", second_path, second_source, other_identity)],
    names=("load", "check", "loader"), functions=("running",))
```

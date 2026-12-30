# Interaction, animation, attack, equipment and scene checks

Run meaningful known vectors, boundaries and state transitions. Turn a
reproducible problem observed twice into a small reusable check, diagnostic or repair
tool, then exercise it on the real case so a third occurrence is caught early.
Keep tool development tied to original-code recovery and actual native execution.
If several original frames or scenes use the same dispatch, batch a bounded
source inventory and run independent native fixtures against the later inputs.
Report the first missing operation with its owner, source row and frame. Keep
empty table slots distinct from invalid offsets. Use the native startup path to
verify the composed result and expose dependencies outside the fixture.
If multiple native guards report the same original address, record which
source branch fired and its live predicates before changing eligibility.
When an existing host implementation checks the room or actor stamp, inspect
which inputs the original branch actually reads. If that branch is shared,
test the same inputs across several rooms and remove incidental location
checks. Preserve separate caller modes, flags, and resource lifetimes.

When an interaction appears to do nothing, compare a single button
press against a neutral continuation of the same verified prefix. Find
the earliest difference in the applied pad, callback, task state and
destination separately. The current room and player position can stay
unchanged while a transition owns input. Check the actual fade counter
and any intermediate menu before trying another route. A stopped frame
can expose an unrelated sound or actor update after the action succeeded.

Before sharing an attack across asset packs, compare each motion header and
each ordered speed, sound, interval and effect table. Match directory words
and ignore relocation of the data. A repeated command or a second sequence
column can affect timing even if the poses look identical. Report missing
columns separately. Compare the actor's runtime type against the original
dispatcher, including conditional random draws at distance thresholds.
Keep skeleton binding, bank resolution, resource generation and effect
release with the live actor. A matching timeline alone proves none of these.
Verify a real handoff from one clip to another and then destroy the actor
with the effect release callback still connected. Test the interrupted
case with an obsolete generation.

When multiple callers keep copies of a motion or selector table, run
`scripts/review-repeated-tables.py src/core` on the authored source tree.
It groups flat literal integer arrays in order and retains duplicate choices.
Check the original probability and override order before sharing one descriptor
between selection, motion validation, effects and hit interruption. Verify
both sequence columns independently. A cleared selector can be recovered
from the issued motion and sequence. Reject contradictory retained input.
After dispatch, validate surviving effects by resource, serial and authored
record even after the actor starts another motion. Cross-test different
resource IDs, both mirrors, interrupted creation and natural expiry.

For a switch with many selectors, recover the range check, index bias,
default branch and any recovery or guard calls that run before the jump.
Use `scripts/group-dispatch-targets.py BOOT.ELF ADDRESS COUNT --first 1`
for absolute little-endian ELF32 tables. If reading an embedded ELF, pass
the verified file offset and length via `--image-offset` and `--image-bytes`.
Group selectors by destination. If two or more switches read the same live
index, confirm the lower bound, count, order and stride in each caller. Pass
one `--with-table ADDRESS` per additional switch with the same lower bound
and count. For a different domain, use
`--with-range ADDRESS FIRST COUNT DEFAULT_PC` for each switch. Supply
the original branch destination for out-of-range selectors. Verify the
offset and count independently at each site, then group the ordered
targets. Check both directions against the actual resource
loads. Some pairs reverse their order, or read a second flag. Swap one table
entry in a private test and then both to verify mismatches, table ownership
and the issued motion on return. Keep actor registration and equipment
validation separate from the action lookup.

For a switch that rejoins after conditional branches, combine
`--call-paths BEGIN END` with `--convergent-branches`. Confirm the exact
common end from the executable. A group describes direct calls in order.
Recover arguments, random draws, object writes and deferred effects separately.
For authored motion events, authenticate the active clip once and reuse the
resource-backed sequence proof across consumers. See
[behavior families](behavior-families.md#separate-dispatch-ownership-and-geometry) and the
[repeated hit check](behavior-families.md#test-a-second-hit-without-a-second-rule).
See [retained selections and preview inputs](behavior-families.md#carry-a-selection-through-playback)
for motion playback, default triggers and concurrent builds.

For a function-pointer field inside a record,
set the address to that field and pass the record size via --stride. Use
--compare-words 512 to also find different destinations with matching MIPS
instruction structure through the first return and its delay slot. Review each
reported difference, including resource offsets, both slowdowns, action costs,
and the order of interruptible calls. The comparison is only a lead. Check
early exits and shared tails separately before merging behavior. Preserve the
factory's typed owner on a common actor prefix. An independently registered
model can lack combat fields beyond that prefix. Test both layouts.
Compare stores, fall-through and delay slots
across related tables. Reuse equivalent writes, including paths that preserve
an in-progress animation. Keep player, NPC and environmental source checks
at the point of contact. Read the original selector data from the supplied
image and dispatch only to reviewed native branches. Exercise every index
in a small table test, then replay representative contacts with live owners.
The optional `--cases` check compares literal labels only. It cannot verify
the behavior of those branches or whether a real collision reaches them.

When several callers enter the same original routine, check them together.
Separate live object ownership from the choice it makes. Compare the entry
arguments, the guards they bypass, the stores and the order of random draws.
Share the routine across callers that differ only in those arguments. Test
the exact threshold and each side of it. Redirect a row in an in-memory
copy to another known target, then to an unsupported address. Verify the
output follows the data and an invalid branch cannot commit the action.
Include a retry after a suspended query to catch duplicate random draws.

For nested menus, distinguish factory order, runtime kind and virtual method
offsets. Share the manager's push, pop, fade, exit and first Move. Keep each
page's resource bindings and input rules in its methods. Test entry, Back,
re-entry and direct close with a live heap. Validate text from both a direct
message and an inserted value during a fade on the actual graphics device.

For an equipment screen, distinguish the original list index, the item ID
and the equipped slot. Verify offsets against the base register of the
original save and work objects. Use a list with a hole, an empty row and a
full loadout. Pass the same save from pickup through the menu and into the
combat consumer. Check the displaced item remains owned. Keep text lookup
separate from draw ordering. Mixed local and global labels on a single
screen must preserve the same depth during transitions. Inspect the first
untracked draw before debugging a later fade that needs the depth plane.

When an initializer writes several adjacent fields, recover each switch
independently. Identify the live key after resource exchange, preserve
out-of-range defaults and apply later overrides in store order. Reuse the
same decoder to check an incoming contact. A paid or refunded hit carries
its own state into the next call. Check who reads a field before naming it.
For a numeric multiplier, compare both the stored coefficient and its final
integer result after bonuses and truncation. Include fixed and scaled arms.
Supply the local executable data before copying bindings into test owners,
and keep it alive until the last owner releases it.

When animation intervals overlap, trace two decisions. Identify the
condition that triggers the recovery roll and the one that restarts the motion.
The first branch can spend its draw and a later branch can still
preserve the active clip. Test the overlap and both neighboring intervals
with the same owner. Compare the full action including its phase, the
motion and sequence pair, HP and the next RNG state. Check the following
update too. A validator for a fresh bind should reject a retained clip.
Use the existing continuation path for that clip.

When the same switch appears in movement and animation playback,
derive its index from the original subtraction and unsigned range check.
Verify the table base independently for each stage and direction. A
mistaken index can still return a valid pair from another actor. Keep
that pair as a negative test. Make the producer and consumers share the
selector. Retain the issued pair when the original clears the selector.
Check the actual effect and sound events on the corrected animation.

For an attack that interrupts another action, separate the AI's selection
rules from the animation already issued. Share the resource-pair decoder
across damage, movement and playback. Apply a facing or timer condition
only to the original branch that reads it. Exercise both sides of expiry
and pause the transition during release of the old animation. Verify the
retry accepts the same owner and arguments, rejects a replacement and
does not repeat a debit, refund, sound or random draw.

When a second encounter stops in the same operation, use
[the behavior recovery checklist](behavior-families.md) to isolate
the common decision and verify each caller that resumes it.

Before adding a room or placement check, find the original read that
controls the branch. Keep scenario conditions in the script that owns
them. In a shared service prefer the registered owner, issued resource
and already committed state. Run
`python -B skill/ps2-source-port/scripts/review-scenario-checks.py HEAD~1 HEAD`
from the repository root after a commit. Set repeated `--field` and
`--offset` options to the title's known placement fields and scalar
reader offsets. Add `--local room --local stamp` for known bare variables.
Review new direct comparisons. The scan skips comments and strings. It does
not trace assignments or decide whether a script owns a comparison.
For a project-wide review, run the same script with `HEAD --inventory`
and the same field and offset options. It streams committed source from
Git. Prioritize a shared decision used by several failing paths. In a hit
pipeline, check whether damage, movement, effects and sound are independently
inferring the previous balance. Validate the issued contact once, distinguish
a new debit from a retry or refund, and test both mixed-power hits and
a final hit that clamps HP to zero. Verify the original branch on HP before
adding an actor-specific death or get-up rule.

Run `python -B skill/ps2-source-port/scripts/review-shared-writes.py HEAD --path src/core`
to find repeated sequences of writes to the same offsets. Select the
project's store helpers with repeated `--helper` options. Use `--match`
to narrow the file names and `--size` to change the sequence length.
Check the original control flow, failure boundaries and values. Keep
actor-specific selection outside the common operation. At a saturated
balance, before and after values alone may be identical. Retain the
actual producer's resource generation and running totals and invalidate
them when the next debit starts. Test rejection before commit, exactly
one commit, a retry and stale ownership.

For replays that include a retry or another room exit, derive the audio
wait schedule from the complete measured reference through the final
tick. A startup-only schedule can run out at the next exit. Require every
poll to match the original context and never force an unready device to
report success. Keep the failed run separate from the corrected replay.

For an interrupted attack, group clips by the code and side effects they
reach. Test each distinct outcome, including the default arm. Use a small
data test to check the table and one or more real contacts per behavior.
Preserve the original order of payment, counter draws, wall queries and
animation binding. Check the interval after attack flags clear and before
the new animation takes ownership. A retry must resume any pending release.
Keep the sampled sequence time and the next animation clock separate. A rate
event can advance the clock by a fractional frame. Bind the same attachment
during the sequence step that the live caller uses for sound selection.
Check the retained sample after the action changes, including damage, stun,
impact position, cue selection and recovery. Count random draws at each
stage and repeat the completed step to check for duplicate effects. If an
isolated test only validates a cue request, reserve playback claims for a
run through the audio service.

For an animation with recurring audio stops, inspect the complete stored cue
table for the bound motion in one read. Keep the authored bank and variation
bits, then compare them to the runtime bank resolution and audio submission.
This distinguishes a missing resource mapping from a sample that never played.

When a replay reaches a consumer and its focused test stops earlier, log the
same candidate at the same producer operation on both sides. Compare the
decisions in execution order before comparing world-space values from
different setups. Use [compare-probe-fields.py](../scripts/compare-probe-fields.py)
with the two logs, `--tag` and ordered `--fields`. Use `--reference-where` and
`--fixture-where FIELD=JSON_VALUE` to identify one candidate per log. A missing
field means that decision is unobserved. Preserve the failing pair before
changing the fixture and verify that the real producer publishes the result.
Where useful,
compare actual instruction words with native output using a small offline model
or isolated oracle. Record supported instructions, inputs, states and raw return
bits. Reject unsupported instructions instead of inventing semantics. Keep the
oracle outside production; passing it is neither console nor whole-game
validation. Compile/run actual native tests before recording passes. Keep
commands, compiler versions, hashes and reports reproducible.

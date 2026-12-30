---
name: ps2-source-port
description: Recover readable code from a PS2 game and migrate its original behavior to a native host platform using versioned binary evidence and function-level verification. Use for matching-decomp integration, PS2 ABI and platform replacement, or continuing a source port; not for gameplay remakes or packaging general-purpose emulators.
---

# PS2 source recovery and native porting

Deliver readable reconstructed game code plus a native platform implementation.
Preserve original behavior and assets. A restricted instruction interpreter or
recompiler can support development verification; it does not substitute for
source recovery or a finished native runtime when a source port was requested.
OpenGOAL's method does not make its game/language-specific decompiler applicable
to unrelated titles.

At entry, identify the requested game's project root and read its AGENTS/README
before choosing inputs or tools. For a new game, establish its own baseline and
independent resume; do not start from the God Hand resume. Current instructions
and scope (including a read-only request) override recorded historical authority.

For the active God Hand project, start with [the current checkpoint](references/resume.md).
Follow its dated history link for an older room or recording. Use
[references/godhand-case.md](references/godhand-case.md) for validated exceptions.
Other games inherit neither its paths/counts/numerical assumptions nor public
publishing permission. Read each project's instructions before modifications.

For a Git-managed skill update, [sync-skill-from-git.py](scripts/sync-skill-from-git.py)
copies only files changed since an explicit installed `--base` commit. Give
the repository, relative skill subtree, installed directory and fresh receipt.
It checks every predecessor before writing and preserves unrelated installed
case notes. Merge independent edits explicitly; do not replace the whole
installed directory just to refresh the resume.

## Establish the actual baseline

Inventory the user's own disc read-only. Record ISO hash, serial/version, ELF
hash, load segments and overlay hashes. Pin upstream decompilation commits and
retain licenses. Read setup scripts before execution; public links to private
SDK binaries do not establish permission to download/use them. Do not acquire
an unknown retail ISO/ELF to make a hash match.

When the user's ELF differs from upstream, hash the loaded image separately
from ELF metadata before attributing changes to a patch. A whole-image hash
cannot locate changed functions. Save function ranges/hashes and inspect actual
local instructions for each ported unit. Keep the actual binary as ground truth
and unknown facts explicit. Prefer primary documentation/implementation evidence;
distinguish emulator behavior from hardware measurements.

## Recover types and useful executable slices

Separate original symbols, overlay exports, inferred names and analyst labels.
Maintain function addresses, dependencies and confidence. Recover field offsets
from loads/stores and call sites. Use fixed-width fields, explicit padding and
size/offset assertions. Do not transplant PS2 long, bitfields, guest pointers or
calling conventions into a 64-bit host without explicit ABI adaptation. Resolve
guest addresses through an explicit mapping before native dereferences; verify
bounds and lifetime for any intentional fixed mapping.

For bounded selectors, recover the full index domain in one pass. Compare
each result against an independent reading of the original branches and
tables. Then check the selected files against the actual asset directory.
A legal choice can point at a missing resource. When a call passes a zero
flag, follow the callee's branch to determine what zero does before naming
a boolean. Verify the pending call and the resumed action use that meaning.

Base native operation eligibility on original preconditions and the typed
actor/resource owner. Keep room-independent operations room-independent.
Exercise their original callers in multiple rooms and reject incompatible
owners or parameters. This preserves shared input, motion and effects paths
when additional routes reach them.

Establish the loader scope of placement and entry numbers before identifying
an actor. The same number in another room can select a different constructor,
resource or weapon. Derive an MD occurrence from the actual constructor and
bundle entry; a dependency number or filename is not an occurrence index.

Keep the certified native input domain when integrating a recovered original
body. A valid model owner does not authenticate altered published Take fields.
Supply the real resource binding in component fixtures so their intended path
is exercised; preserve negative parameter tests instead of weakening that domain.

When a component repeats creation without the game's normal retirement
tick, check emitter occupancy before interpreting an RNG difference. Compare
the original return value, actual attachment count and per-entry seed mode
with the resource. A completed helper can return zero for a full pool.
Give the fixture a fresh pool when the real caller has capacity. Verify the
second tick too, since a newly started timer can issue additional effects.

For God Hand MTB3 resources, run `scripts/inspect-motion-row.py` with a
local file and `--row`. For a packed resource, supply its byte `--offset`
and `--size`. To locate a sampled pair, pass `--motion` and `--sequence`
with `--table-offset` and `--table-size`. Check the actual sequence column
at +4 or +8. Frame count is a 16-bit value at MTB3 +4. Track count and
flags occupy one byte each at +6 and +7. Confirm each game's layout from
its loader before using this method elsewhere.

Separate motion ownership from the lifetime of borrowed data. At the first
tick after a lender retires, validate the captured resource generation and
the former slot's retirement record. Resume the original reader only once
the original branch stops dereferencing the lender. Exercise slot reuse,
wrong timing, stale resources and the final sample. Distinguish a released
invocation from an expired clip.

When consuming a hit, clear only the documented fields. Test the adjacent
target metadata and retained damage ledger on the following tick. A direct
counter can change HP without changing the preceding hit's recorded power.
Check an extra impact at zero HP separately before generalizing that rule.

Before admitting a newly authenticated caller, audit the helper's complete body
and downstream dispatch tables against the original. A shared prefix can pass
while an old room-limited branch silently writes different initialization fields
before the next visible frontier. Check the whole constructor result and original
random-call order, then confirm the actual route beyond that invocation.

A component stopped at a missing dependency has not exercised its downstream
tail. Supply genuine active dependencies for the newly admitted runtime type
and require the original invocation to return completely. Shared helpers may
still dereference a legacy host wrapper even when the original actor layout is
compatible. Test a missing-dependency retry as well as the complete path, keeping
sampling, timers, writes and the full RNG state from repeating.

When accelerating native GPU checks by omitting drawing, preserve explicit
drawn intervals required by framebuffer feedback or resource initialization.
A complete CPU trace alone does not prove valid GPU history. Extending a cap
must preserve an already validated resumption point. Keep the failed run and
change only the omission schedule for the first comparison; never fabricate
display history or weaken renderer certificates to make the check pass.

Compile public interfaces with the actual host SDK included first. Legacy
Windows macros such as far/near can erase apparently valid field names; catch
this with an early C/C++ interface check, and keep QA-only driver code guarded
so it also compiles in the ordinary native target.

Trace both caller arguments and callee validation before assigning pointer
types. Two arguments may intentionally alias. A callee can accept a resource
candidate and return NULL when its magic differs; rejecting that candidate as
a host format error changes valid original behavior. A fixture supplying a
recognized format does not establish that the real caller supplies it. Keep
original NULL/false returns distinct from native bounds or implementation errors.
Record a legitimate NULL allocation as a completed invocation independently of
the object pointer. A retry after registry capacity becomes available must retain
that original NULL result, not allocate a new object. Exercise actual global and
per-type capacity limits as well as successful allocation and cleanup.

Keep a paused original invocation distinct from a new frame or call. A host
frontier can occur after a list sweep, matrix write or hit insertion; persist
the completed prefix and resume at the failing operation. Retrying from the
start can advance destruction by a frame or duplicate hits. Clear continuation
state only on genuine completion. Rebinding an animation must explicitly begin
a new invocation on the same owner and release its previous sequence/effects;
zeroing the owner is not a valid replacement for the original cleanup.

Use complete actor and RNG snapshots to verify an adapted original invocation,
but distinguish those observations from its resume preconditions. Pin identities,
resources and retained arguments that the remaining original code reads. Freezing
unrelated actor fields or the shared RNG stream across a suspended native call
can reject changes that the original caller would legitimately observe or ignore.

Use the published hit ledger's power and flags for damage processing. They may
already include rank or heat scaling; recalculating from the source actor's
current AI can apply that scaling twice or use a later attack's parameters.

Treat a typed pointer companion as the current value of an original field,
not an append-only history of assignments. Repeated writes to the same owner
offset must replace that slot while preserving other fields. Exercise scene
reentry: a first room can pass while repeated initialization exhausts a host
cache that the original fixed-field assignment could never exhaust.

Separate a source actor's lifetime from a resource still borrowed by a playing
motion. Follow the original short-circuit before querying an actor that the
current branch never reads. Validate the actual bound resource against its
captured identity and heap generation; a fresh lender lookup may legitimately
disappear after actor retirement. Ending a grant need not unbind the motion.
A known-stale resource witness must fail before any legacy actor-pointer fallback.

For deferred consumers, validate the source captured at admission as well as the
current owner's identity. Revalidating only the owner's latest witness can accept
a new valid generation at the same address. Test actual source replacement where
the new witness validates and the old one fails; an invalid generation increment
alone does not prove protection against reuse. Preserve independent detached audio.

Resolve dynamic-module relocations before classifying zero/unknown calls.
A literal jump target0 may be an unbound import patched by the original loader,
not logging or an empty function. Trace the relocation type, symbol index/name
and supplying module export. Do not skip it merely because upstream guessed a
placeholder name. Function-address-like source filenames also need declaration
and linker-section verification.

Recover a small algorithm/subsystem with state and callers, then extend toward
startup, scheduling and a real scene. Keep original behavior reconstruction
separate from platform replacements. Record assembly fallbacks, guarded
NON_MATCHING bodies and unverified C separately. A byte-identical linked ELF
can contain retail assembly: it is not a completed readable-C or native port.
Report byte/function denominators and their scope rather than a single vague
completion percentage.

Before manually recovering an unresolved caller, locate its actual callees in
the pinned upstream source as well. A bounded, single-layer direct-target lookup
can find an existing readable body without loading every source file. Keep
direct-transfer and metadata-containment results labelled as candidates until
the supplied binary, original arguments and host contract are verified.

When several callers implement the same original helper, compare their
argument checks, failure locations, rounding, RNG state and commit points
before sharing code. A caller may already have drawn from a local copy of
the stream. Preserve that stream through the common calculation and keep
sound suspension, retries and later draws in the caller. Cover both normal
and skipped writes with an independent numeric check. Keep unverified
branches out of a behavior-preserving refactor.

When original initialization replaces a runtime type, retain the authored
resource identity and audit consumers through destruction. Equal entries in
one jump table do not establish equal entries in other tables. Validate cleanup
after the original manager unlink; a live-manager ownership check may then be
invalid even while the actor's registry and borrowed resources remain alive.
If an effects queue outlives a registry entry, observe both the last reader
and the next use of that registry slot. Retain the allocation by generation
until the last reader releases it. Test collection during normal updates
and room teardown.

Make platform boundaries meaningful operations with traceable source addresses.
Require their implementations and report unavailable operations explicitly;
never fabricate successful graphics/audio/IOP/task initialization. Mark test
adapters as test-only. Preserve original callee return-value semantics and use
a distinct host error channel where needed.

## Verify host semantics and content

### Preserve the issued motion and sequence through completion

Recover dispatch targets from the executable's actual jump table, including the out-of-range
arm. Check the common prefix before interpreting any destination. A branch that uses no random
draws can still follow a shared cancellation test that consumes one. Check both sides of each
distance threshold, and alter one table word in a private test copy to verify the lookup.

For a resumable motion call, keep the exact directory keys on the pending call. Publish them
with the completed invocation and clear them on the next open. Check the current actor, owner,
resource extent, selected offsets, blend, mirror, release mode and sampled interval at return.
Keep the selector's eligibility checks in place. Route the proven return to the common decision
body. Reject a stale key rather than retrying a legacy admission path. Count reductions in
duplicated conditions separately from new playable content.

### Reuse the consumer across screens

Follow a visible job from its original producer to the draw environment, message bank, texture
descriptor and renderer. Keep target-specific rules such as world depth in the scene caller.
A packed string can have no chapter substitution. A numeric atlas can keep its normalized grid
at a different resolution. Test all visible job kinds in one loaded fixture, including a short
output buffer and a mismatched descriptor. Restore borrowed fonts and strings before releasing
their allocation, and invalidate the renderer cache when a slot changes owner.

When feeding a compressed CPU trace into a draw planner, pass the display-read masks and
capture ticks as well as the state rows. Back up each resume point through its dependency
chain. Check actual presentation counters across transitions and compare the raw captured
frame against a longer continuous render. Record tick agreement and frames presented separately.

An old recording can preserve a host bug. For a source-proven correction,
pin both revisions and compare the unchanged prefix through the first affected
event. Account for the changed probes, state writes and draws in original
call order; matching a net RNG count alone is insufficient. Preserve the old
recording under its actual source revision and record a new full replay before
claiming the corrected outcome. Do not invent tick, HP, room or RNG guards to
force the corrected program back onto an incorrect reference.

When a shared action dispatcher returns, check its common tail against
every supported action family. Test a transition that bypasses idle.
If the old input now fails, compare the first affected contact, including
timers and hit shapes. Check whether the low health or other precondition
came from an earlier room before changing the current encounter.

Audit the original successor after an operation ends, including jump-table
destinations and each random call. A host shortcut can reproduce a recording
while omitting the original AI tail. When review confirms that omission,
invalidate acceptance after that point and establish a corrected baseline.
Keep parameter eligibility separate from semantics: admitting both zero-start
and seek-start motion calls does not mean both use the seek initialization.
Decode raw ABI flags at their actual wrapper before translating their meaning
to a C parameter; a zero machine argument can select a true release operation.

Keep an authored sound record distinct from its normalized request. Original
surface or bank selection can change the program before platform submission.
Authenticate both the real SEQ producer and the captured normalization input;
do not remap a queued request from a later actor floor or action. A failed
claimed sequence must not fall back to an independently allowed direct cue.
When extending a descriptor flag lane, inspect the original bit tests and
separate spatial behavior from channel-priority semantics. Preserve the prior
direct-call domain unless its original caller and parameters are also verified.

Trace descriptor fields through the actual queue writer and playback dispatcher
before assigning format or routing semantics. An analyst's field name is not an
original type. Zero can be a valid external-stream index while a distinct sentinel
means absent. A readable placeholder sample does not authenticate the original
branch's audio. Validate the selected archive member, source rate and control words;
carry the authenticated source rate to native output rather than assuming48kHz.

For platform save tests, use an isolated profile and verify the old bytes
between write and explicit close. Check abort, failed replacement, and retry,
including original file tails and the separate visibility marker for a save
slot. Verify a read in a fresh process after normal commit. Keep host-only
tests runnable without a disc package by resolving media prerequisites only
for the tests whose inputs actually require them.

Exercise the save prompt both as soon as the player regains control and
after a neutral wait. Record the slot selection and overwrite confirmation
separately. A successful delayed write can coexist with an error during
immediate entry while an effect is still playing. Hash the entire card
before the write, after closing the game and after loading in a new process.
Check the record checksum and the room actually reached by that second process.
When multiple slots are present, check the bit for the selected slot. A
destination room shared by two valid records needs separate slot-selection
evidence. The God Hand project provides `tools/check-ordinary-save-reload.py`
for an occupied-slot overwrite. Pass `--new-slot` for an empty slot. It checks
the registration bit changing during the write, the new record and both
icons, and the hashes of every pre-existing card file.
For replayable save tests, keep the starting card immutable. Give each CPU
or graphics run its own writable copy and compare both final manifests.
Start the reload test with the complete written card. Capture the selected
slot and the room reached after confirming it. A scan that discovers multiple
slots establishes only that the title menu recognizes them.

For sequence-triggered audio, trace both the request and its selected sound
descriptor. A zero variation in the sequence can still select another sample
through the descriptor's own random range. Preserve that draw across a paused
request, and authenticate the actual selected descriptor/sample before reusing
duplicate suppression, age, spatialization and PCM handling.

When a menu fade overlaps a finite native sound, inspect the output voice's
queued buffers and played frames. Decoded PCM may already belong to the
output backend. A released decoding buffer alone cannot establish that the
sound has finished. Use a recording transport to check gain changes on the
same voice and then repeat the original quick input on the ordinary build.

When a fixed replay misses a menu twice, compare readiness timestamps before
repeating the full run. [check-replay-checkpoints.py](scripts/check-replay-checkpoints.py)
checks ordered `EVENT key=value ... tick=N` records from a log or a child
process. A live mismatch stops that isolated child and preserves the trace
through the divergent checkpoint. Prefer readiness-driven input for new
routes and a focused control fixture for a local menu branch.

For a menu that shuffles its entries, matching raw input edges can still
confirm a different item. Observe the ready menu's ordered choices, current
highlight and accepted navigation events. Derive a new controller tape from
those observations, and replay it on the ordinary executable or unmodified
validation build. Keep the historical tape as a separate comparison.

When testing first launch, exercise an empty writable card, a card with a
valid save, and the existing no-card route. If a capacity warning appears,
trace the same free-space value from the host query through the startup
controller to the menu decision. A replay that automatically dismisses the
warning can still reach gameplay and conceal the broken handoff.
For God Hand traces of a writable card, use
`scripts/check-replay-checkpoints.py --require-clean-startup-card --log TRACE`
to check that the scan ran before the first title and to
report an unexpected warning at its first tick.

When a short replay passes and a continuous replay stops at the next
decision, compare the last matching inputs, actors and RNG. Log all
operands at the failing branch on both runs, including manager bytes.
Trace each differing field back to its writer and its actual reader.
A stored request may survive its owner while the per-frame signal is
already clear. Keep that request live in a regression and check the next
action, timer and random draws. Avoid clearing unrelated manager state.
Capture the complete comparison window before starting the long run.

For image comparisons across extended routes, find the first changed
controller sample in the recorded device logs. Include camera axes.
Compare pixels at shared presentations before that sample. Report later
differences separately and keep the raw world and final surface hashes.

A gameplay controller tape may omit startup input supplied by the reference
driver. Check memory-card prompts, keyboard events and movie timing before
replacing or disabling its menu driver. Compare the first title and completed
load checkpoints before running the full route. Record any fixed clock and
out-of-band input with the tape.

If fast-forward drops a surface sampled by a later frame, require the
exact expected preceding capture or render the missing history. Verify
the archived capture's presented frame, input prefix and source range,
then count new hardware presents from the resumed frame.
For a long route with intervening media or menu transitions, use separately
bounded opt-in QA omission intervals instead of skipping across those states.
Keep original CPU updates and Draw/packet generation active, verify every
omitted state against the strict CPU reference, and audit successful Presents
independently from omitted ticks. Preserve actual transition/tail warmup and
invalidate retained surface knowledge when submission is omitted. Compare a
longer actual warmup on identical captures when history dependence is uncertain.
Two omission plans agreeing on selected pixels do not establish a fully drawn
route or complete visual correctness; inspect the captured scene as well.
[verify-presented-replay.py](scripts/verify-presented-replay.py) rechecks
saved process receipts, raw capture dimensions and presentation markers
without relaunching the game.
Use `--receipt NAME` for an alternate receipt basename. When the log contains
the scene readback and presentation markers, `--presented-scene N` also
checks the capture filename, dimensions and actual presentation of that scene.

When a late GPU failure recurs on one frame, capture the full set of
affected draw calls on that frame. Retain submission order, per-vertex
values, material identity and draw state. Test the set on the device using
an independently constructed reference and compare both color and depth.
Exercise reversed winding, clipping and filtering where the relevant state
differs. Keep a known-wrong implementation as a negative control. A single
packet can establish raster behavior. Whole-frame replay additionally needs
the original interleaved draw order, resources and preceding surface contents.
Run the original input again to verify how far the actual scene now presents.

Make integer wrapping, sign extension, alignment, endianness and guest-address
resolution explicit. Establish numerical semantics for the actual PS2
instructions: rounding, intermediate operations, denormals and exceptional
values may differ from generic MIPS/IEEE assumptions. Inspect relevant control
register writes and primary implementation evidence. Prefer local explicit
numeric adaptation to changing process-wide FEnv. Do not generalize one RNG
conversion into a model of the whole EE FPU.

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
[behavior families](references/behavior-families.md#separate-dispatch-ownership-and-geometry) and the
[repeated hit check](references/behavior-families.md#test-a-second-hit-without-a-second-rule).
See [retained selections and preview inputs](references/behavior-families.md#carry-a-selection-through-playback)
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
[the behavior recovery checklist](references/behavior-families.md) to isolate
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
different setups. Use [compare-probe-fields.py](scripts/compare-probe-fields.py)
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

Exercise fixtures with the real optimization flags and verify their checks
remain active. A compiler can implicitly define NDEBUG and erase standard
assert expressions, including calls inside them. Keep test-only assertion
settings separate from production module flags and use an executable check
that fails when assertions disappear.
Include test fixture headers in the verified input closure. Recording test C
files as extra hashes without following their includes can produce a locally
passing build whose staged public tree omits a required helper header.

For changed headers and nested fragments, run
[find-build-consumers.py](scripts/find-build-consumers.py) with the
project-relative file names. Pass each source folder with `--folder` and
each additional local include directory with `-I`. The script lists short
chains to affected translation units. Its Python interface accepts an
in-memory overlay, so a small compile can catch missing declarations and
signedness warnings before the next replay build. Compile with the actual
target flags. A first pass can use the nearest consumers of each edited file.
The scan considers literal quoted includes, including those in inactive
branches. Always run the normal dependency-aware build for acceptance.

With a Clang-based compiler, a temporary virtual file system overlay
can check proposed C edits before writing a new source snapshot. Map
each original absolute path to a temporary file, set
`use-external-names` to false and pass the overlay to
`-ivfsoverlay` with `-fsyntax-only`. Include new headers and nested fragments.
Use the project's target, defines, include paths, warnings and floating
point options. Verify the overlay with a deliberate syntax error in a
temporary copy before relying on it. Remove the temporary tree after the
check. Keep captured inputs immutable when testing an alternate suffix.
Record its starting update and any neutral extension.

As native module counts grow, Windows process argument limits can fail linking
before the compiler starts. Use compiler response files with tested path/token
encoding instead of shortening evidence paths or dropping inputs. Fingerprint
the response writer and record response-file hashes; retain process-launch
errors as failed steps. Exercise an actual long link with spaced Unicode paths.

When comparing Windows builds from different source snapshots, record link cwd
as an input: identical objects and response bytes can still yield different
PE/PDB fingerprints if cwd changes. Fix a stable link cwd per target while
retaining the original source cwd for compilation. Check source/object closures
and response hashes, then test both identical inputs (matching PE/PDB bytes) and
a deliberate output-affecting input change (changed fingerprints) to distinguish
reproducibility from stale cache reuse.

When two workers share fixed output names, serialize writers for each target.
Keep the exact link response and the ordered hashes of its object inputs with
the executable receipt. When a later test needs one of those objects, verify
the shared file or cached copy against the recorded hash before linking it.

Read-only asset indexing describes the game input: commands may still create
indexes, reports, caches and build outputs. Respect a request prohibiting those
writes or test execution instead of assuming every verification command is a read.
Index assets/overlays using bounded parsers. Check offsets, lengths
and overflow before reading. Separate container indexing, relocations and
exports/imports from recovered overlay logic. Equal overlay hashes establish
content identity, not recovered source or native execution. Load original data
through a native asset boundary and avoid redistributing it.

Separate upload storage from sampled texture format. Original graphics packets
may write CT32 pixels that are later sampled as indexed textures from the same
VRAM. Verify address permutation, CLUT selection and consumer UVs before using
a generic linear decoder. GPU upload/readback proves transfer correctness;
it does not by itself verify original blending or a rendered game scene.

For rendering failures, record the exact consumer, texture table and item,
register state, and referenced vertices. Inspect the matching asset by table
number against an indexed disc entry and log its header and fingerprint. Use
that report to distinguish an unsupported texture profile from a failure
in geometry preparation or sampling.

When an enemy has retired and the expected pickup is still missing, inspect
the live drop and inventory through read-only queries. Compare the actual
positions, then calibrate turning and walking with short controller samples.
Keep the starting save and matched prefix so pickup is reproducible without
moving either actor in software.

When preserving a successful controller route for repeated verification,
record raw buttons and axes before the original mapping step. Key playback
to an original gameplay counter, such as completed player updates, after
its original scene or event condition. Wall-clock ticks and frame serials
can drift across decoder and device runs. Reuse the same tape on the
packet-only and device replay paths, and compare their original state
transitions before chasing presentation differences.

Use the [replay verification guide](references/replay-verification.md) when starting
a recorded route or extending one with controller input. It covers frozen source
and build receipts, continuous input and state comparison, and checks for a
complete endpoint. Record the first gameplay difference and any presentation
offset before changing the route.

On the final scheduler tick, record whether a display was queued. When it was,
let the device present it before accepting another controller sample. Compare
the successful presentation counter before and after the final display. A
screenshot captured earlier in the run and a matching final simulation state
can coexist with an unpresented final scene. Test this with a capture window
that ends several frames before the tick cap.

A successful presentation can contain only menu or save UI. When a screenshot
needs both the 3D world and its overlay, select a frame with evidence of a
world layer on that exact presentation. A rising presentation count alone
also includes UI-only frames.

For a bounded window check that omits intermediate drawing, preserve the
verified startup pacing and compare the original input and state records.
Before launching the device, check the proposed interval against the CPU
recording for title screens and room transitions. End the interval before
any transition the renderer requires. Keep the device check for pending
displays that the CPU trace cannot observe.
Count omitted frames separately from successful window presents. Resume at a
frame with verified display-history requirements, then read back the presented
target frame. Report missing renderer history as an incomplete capture.

For Windows GPU portability, record the actual adapter LUID and vendor in the
startup log and verify window, UI and model rendering on the selected hardware.
Use the same input and save fixture across adapters. Report gameplay parity
and pixel differences separately. For native sound, distinguish decoded
samples, device buffer completion and audible output in the evidence.
When an optimization changes GPU submission, time the full route through
readback and presentation. Alternate baseline and candidate runs with the
same inputs and compare color, depth and terminal state. Driver work can
move from object creation to a later synchronization point.
Use [check-xaudio2-trace.py](scripts/check-xaudio2-trace.py) with an opt-in
XAudio2 trace that records source IDs, nonzero sample counts and queue
completion. Retain observed progress before end-of-stream counters reset.
Aggregate signal data in logs and keep original audio buffers local.
For WinMM, record decoded and submitted PCM statistics separately. An
app mute can zero samples before they reach the device.
[check-winmm-trace.py](scripts/check-winmm-trace.py) matches normal completion
to the exact submitted buffer. A focused handle-volume test can verify
nonzero payload delivery while keeping the test stream quiet.

For tests of the ordinary Windows keyboard path, launch the pinned standard
executable with a fresh profile. [win32_keyboard.py](scripts/win32_keyboard.py)
posts focus and key messages only to the hidden window of the owned child.
Use live menu or gameplay readiness when startup timing varies. Preserve the
event timeline and evidence of the resulting original state or rendered frame.
For inputs triggered by room or player state, follow the
[ordinary keyboard guide](references/ordinary-keyboard.md).
When the application exposes an opt-in typed input trace, use its complete
records to gate menu and gameplay input. Bind the emitted sample to the same
tick's resulting state and keep scheduler serials distinct from present counts.
Use [check-native-movement.py](scripts/check-native-movement.py) to verify
contiguous movement input, living-player state, horizontal displacement and
actual presents over the same tick interval.
On Windows, keep command-line arguments Unicode until the native boundary
converts them to the encoding used by the platform APIs. Verify the actual
disc, profile, codec and QA file paths using filenames outside the machine's
ANSI code page.

For a native Windows crash, resolve the failing module and relative address
against the executable's matching PDB before editing. Pass the executable and
the Application Error event's fault offset to
[resolve-windows-crash.py](scripts/resolve-windows-crash.py) for a source line
using local symbols. Audit the failing call
site for host ownership changes introduced by the merge. A shared runtime path
can legitimately lack the pointer used by one actor subtype. Re-run the same
input and verify the original simulation state beyond the failed update.

Track the physical archive, model slot and logical AI type independently.
A projectile inherits its emitter's mounted data even when AI selection
uses another type. In God Hand, the R700 archive EM76 serves the boss and
several enemies with different behavior tables. Check resource generation,
actor handle, selected motion and attachment part at creation. For an effect
or a finite voice surviving motion replacement, verify the retained source
through unlink and release. Requiring the old motion to remain current can
reject a valid particle or sound. Preserve silent but active samples when
they affect channel reuse or retirement.

For stripped binaries and interrupted log comparisons, follow the
[crash replay checks](references/replay-verification.md#compare-a-native-crash-with-a-clean-replay).

When two runs stop at the same instruction, compare the receiving actor, its
state and the first completed update beyond the previous stop. A different
actor can reach that address after a successful hit.

Several host checks may report the same original instruction address. If a
second failure at that address requires manual instrumentation again, add
the caller, source line and current substate to the QA failure report. Resolve
the line against the source that produced the tested executable. Replay the
same inputs and compare the state, return value and save bytes. Keep this
diagnostic in the QA targets so ordinary builds retain their logging behavior.

When reusing a QA observer from an older snapshot, transplant only its
guarded inspection code into the current platform host. Verify the host
outside that block matches production before replaying. Confirm the input
recorded immediately before mapping matches the selected tape through the
last consumed sample. A matching path or input hash alone cannot show that
the probe actually read the tape.
For repeated runs on the same source, retain one verified observer executable
and its build receipt. Match its input and state records to the production
baseline on each route.

If identical inputs diverge at the first gameplay update, compare original
random state at the same boot, menu and event transitions. The original frame
loop may consume random numbers while a native movie or input prompt waits.
For deterministic QA, reproduce the reference timing through a legitimate
menu input when the trace proves that timing caused the difference. Keep the
random state and gameplay code intact. During a scripted pause, retain changes
to sampled inputs that share one gameplay update index and replay them by
their sample offset within that update.

Use CPU packet replays for rapid source iteration. Before calling a scene
visually verified, capture it from a separate native device run. A bounded run
can prove forward progress when the configured and observed tick limits agree,
the host and renderer are healthy, and the intended frames were presented.
In the God Hand QA launcher, pass `--expect-tick-limit` with `--max-ticks` for
an intentionally bounded observation. The launcher and the evidence recorder
share the completion check for that run, including positive presented frames.
Record the last completed game update and the host shutdown result separately.
Some runners preserve the tick-limit or gameplay-stop exit code when destruction
also fails. Capture the destructor result and its resource diagnostic. Older
recordings without a success marker can only establish the outcome they logged.

When several inputs reach one enemy callback, group failures by the original
decision and the retained contact. Record the receiver, phase, variant,
sequence flags, power, program, source owner and current player separately.
Buffered input may already have changed the active skill. Compare the first
rejected condition to the outer caller in the same failed update. Check
the tick convention against the input index and preserve distinct clocks.
Build a single fixture over the actual producer and receiver for the packet
family. Include pending sound or wall retries, changed owners, both mirrors,
the full random state and the first ordinary update after the reaction.

Track a replacement actor from the factory return through the last live
handle, manager unpublication and pool removal. Keep the registration debit
in the ledger after a delayed death credit. Verify zero HP, credit, absence
and wallet changes on their own ticks. Replay the earlier surviving branch
too. Test a missing frame, an early pickup and a reappearing handle.

For a GS feedback pass, decode both signed XYZ corners relative to XYOFFSET.
Keep the UV span, drawn area, sampled extent and physical page ownership
separate. Check a pixel in the untouched rows as well as the active copy.
Compare both world and composite hashes before and after the effect. Only
skip earlier draws for diagnostics once a continuous run proves the same
sampled history, input and sound schedule. Repeat after changing the path.

Periodically check which work changed a route, which work repeated and
where elapsed time went. Use the first repeated failure to choose a small
diagnostic or a reusable test. For a speed change, freeze both versions and
alternate them on the same complete prefix, for example A/B/B/A. Record
raw and state equality, timer scope, waits and background contention. If
the paired differences change sign inside normal variation, report the
measurement as inconclusive and profile the next layer before optimizing.

To validate faster replays that omit drawing, keep one full-device baseline.
Compare all input and state samples on the same tape, then compare both the
world surface and final composite at the same presented scenes. At an update
with no new scene, check the host's scene serial and the device's successful
presentation counter on neighboring updates. Note where in the loop each
counter is sampled. A screenshot establishes equality only at its own scene.
When locating a repeated image, replay the captured input and timing first.
Match the actor pose and gameplay state as well as the scene serial, then
inspect the world surface before HUD composition. Different poses with the same
scene number support independent observations only.

Record device readiness, the update that exposes it to the game, and the first
completed room update separately. Count the intervening exit phases when
choosing a QA release tick. Sample shared CPU and renderer diagnostics in the
same update phase, and preserve uninitialized or missing values explicitly.

If an accelerated replay diverges at a real audio-completion wait, inspect
transport completion before changing timing. A QA-only pause at the measured
boundary can let finite native buffers finish while host ticks, inputs and
random state stay fixed. Reject looped or unknown sources and bound the wait.
Let the next ordinary game update process completion, then compare the entire
state/input/RNG prefix and measure wall time. Keep any recorded decoder schedule
explicitly test-only and retain a separate device-rendered acceptance run.

At pinned QA audio polls, validate the original game-visible timing and accepted
release, including physical readiness whenever a release is exposed. Keep live
voice/node counts and early readiness as separate diagnostics; requiring whole
diagnostic records to equal a previous run can reject an otherwise exact replay.
Revalidate retained captures before exporting their input, preserve their actual
process identity, and verify that exported input in a separate ordinary run.

For accelerated device QA, derive drawing intervals from the verified CPU trace
before launching. Preserve actual menu/card windows and drawn warmup; a separate
cadence option is not the end of a menu. God Hand's `tools/plan-draw-skip.py`
produces a checked plan; its device verifier still proves actual presentation.
Run parallel QA from retained private executables rather than a mutable linker
output, which Windows locks while the test runs. Preserve the actual launch path.

Recover attribute signedness and scale from actual upload commands and math.
Do not assume byte weights divide by255, sum normalization is required, or
normals are renormalized merely because those are familiar graphics conventions.
Trace actual runtime type selectors to their dispatched query and arguments.
Use unequal dimensions to expose swapped radius/height roles; equal-value
fixtures can pass while the original caller binding is wrong.
Keep a recovered geometry leaf separate from palette production, lighting,
projection, clipping and observed native rendering.

## Measure platform performance without changing original work

Freeze baseline and candidate sources and pin each executable receipt. Replay
the same physical inputs, media-completion schedules, initial profile and
hardware adapter. A short cap must reach the scene and controlled behavior
being measured. Measure a concrete submission hotspot before changing it.
Keep main-thread CPU time, CPU-side wall time and actual GPU queries distinct;
submission and blocking readback durations alone do not identify a GPU bottleneck.
Account for nested timing scopes once. Repeat comparable runs and report the
observed baseline variation alongside total loop time and the changed stage.

Give platform caches explicit size and lifetime bounds. Preserve draw order,
data ownership, queued-resource update semantics and the original numerical
profile. When a larger resource/view capacity replaces a per-draw allocation,
prove every shader read stays within the current uploaded payload; inspect
dimension queries and any dependence on out-of-range zero reads. Exercise
maximum and alternating payload sizes, queued reuse/wrap and atomic rejection
of malformed indices or parameters.

Strictly compare the full input/state/RNG sequence and actual draw/presentation
counts, then compare authenticated world and composite pixel bytes at the same
presented scenes. Keep the capture scope explicit. A screenshot proves equality
only at its own scene, and a short route's speedup does not establish whole-game
performance. Recheck the final frozen source after cleanup or formatting, and
retain its receipts, raw measurements and failed experiments privately. Report
CPU savings that move into driver/readback waiting separately from total wall
time gains; preserve all original draws and effects in an optimization claim.

Time by the original entry and split the most expensive routine again.
Compare shared inner operations across actor types before specializing a
single placement. Keep one owner for inclusive timings so child calls never
inflate the total. A slow replay during relinking or another run is a load
sample. Compare isolated warm runs before attributing gains to a change.

## Compare assisted routes

Run [summarize-encounters.py](scripts/summarize-encounters.py) on each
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

Run [compare-hit-branches.py](scripts/compare-hit-branches.py) with the
normal and low-health logs, e.g. `normal.log low.log --room 0x400 --stamp 0
--hp 148 --low-hp 1 --power 3`. It checks eight consecutive pre-hit
updates by default. It compares logged player action, position, input and
RNG fields with the enemy placement, motion state and pose. It reports
interrupted and completed updates separately. Matching samples establish
comparable inputs. Check animation completion, rewards, exit and cleanup
separately. This helper uses God Hand's native log fields and reaction IDs.

Before shortening a replay, check the source timeline and create a separate
local tape with [clip-checkpoint-input.py](scripts/clip-checkpoint-input.py).
Check the loader's row limit on both clocks, including unused source rows.
For a run crossing the ending, retain the separate reset input poll and the
host display timing source. If a shortcut shifts the reset, record the old
and new poll ticks and its ordinal. Keep any synthetic neutral tail in a
separate test copy and disclose its start tick.
Use [compare-replay-window.py](scripts/compare-replay-window.py) to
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
registrations. See [checkpoint comparison](references/replay-verification.md#compare-a-restored-room-with-continuous-play)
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

Capture room admissions in one long replay. Save a separate checkpoint per
room, its digest, and the original admission and ready ticks. Run matched
short probes from the same checkpoint first. A different roster can change
random draws and scene clocks. Record the mismatch and keep the resulting
state. Compare a few probes with continuous play before using faster timing
or disabling graphics waits. Keep the final campaign test on normal timing.

For mixed CPU and window replays, start with
[triage-replays.py](scripts/triage-replays.py) and pass the completed run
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

For God Hand probes, run [summarize-room-probes.py](scripts/summarize-room-probes.py)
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

## Shorten the verification loop

For repeated combat stops, see [attack, exit and build checks](references/replay-verification.md#check-an-interrupted-attack-through-room-clearance).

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

For a multi-actor hit, pin the issued animation, sequence and damage
packet before the response. Re-reading the current difficulty or movement
after contact can select a different clip. Cover a rank change and both
edges of the transition into a dodge. Require the outer Move to return
through body update, ground alignment, effects and any secondary motion.
Check a known random draw in the last stage and retry after an interrupted
stage. A successful inner return alone can hide an uninitialized phase.

For a roulette or other randomized command menu, compare the complete
choice order, disabled entries, cursor, highlight, confirmation and input
clock across independent runs. Track resource epochs separately for each
startup. Reject an epoch change mid-visit and any disabled selection.
Use actual damage and subsequent player state to assess a confirmed move.

When two fast paths start with the same RNG and drift at the first
drop, inspect persistent item history and counters across room teardown.
Pin the serialization version, field widths, full capture hash and the
specific reader used by the builder. Reject a legacy reader on a newer
snapshot. Compare continuous player, enemy, roster, inventory and RNG
samples through the first differing draw. Separate unconsumed audio
schedules on a failed prefix from a verified clean startup.

Check timer-driven exits against the caller before requiring a clip's
end marker. Test each timer independently, including the zero crossing
during an ordinary live sample. Check the same motion owner's next
consumer after an interrupt.

When a resumed attack takes the wrong branch after a successful hit, check
for shadowed local predicates in the enclosing function. Trace the same
variable from contact through the deferred sound callback and the final
reaction. Use the compiler's shadow warning on the affected translation
units. Apply it before computing object keys in both builds and confirm
which modules actually rebuilt. Test both sides of the branch.

Before a periodic clean rebuild, measure each volume and resolve junctions.
Check TEMP, TMP and TMPDIR in the actual child process. A fast project
drive alone does not control a compiler's temporary paths. Set them only
for the project process tree and verify a launch with inherited paths on
a different volume. Leave the user's global settings unchanged.
Count generated program, test and compiler outputs separately from original
data, source snapshots, saves and verification evidence. Restrict rotation
to the project's generated output roots. Acquire existing target locks,
leave the lock files in place and stage outputs on the same volume. Keep
a recoverable inventory and verify the cold archive before releasing space.
Run maintenance between batches. Skip dry runs, receipt rechecks and resumed
replays. Verify a cold main build by checking its compiled and reused object
counts. Share the newly compiled objects with test tools and record their
individual exit codes. Report the actual change on the affected drive.

When promoting a controller trace to a fresh boot, derive the final
input index from the measured input-to-observation delay. In a trace
where row t drives state t+1, include the row immediately preceding
the last verified state. Check a recording that ends on a button press
and another that ends on a release. Compare the reconstructed rows
byte for byte, then verify consumption and the resulting actor states.
A matching terminal PC and HP can hide a dropped final button edge.

When a fresh boot stops polling room input at a defeat, retain the
original tape and compare all observations through the loss. Check
the last consumed input, release edge and first divergence. If a raw
diagnostic keeps polling after defeat, run a separate tape with only
the unconsumed tail centered. Compare the complete window again,
including input, player, RNG, roster and individual actors. Record
enemy zero HP and departure separately from player loss.

When continuing a controller search, compare the expanded input rows
across batches on the same executable, starting state and schedules.
Different button durations can generate the same inputs up to a KO.
Only discard a different tail if the trace confirms the final KO marker
and zero health on that exact update. Keep tails for a live ending or
an unsupported call. Check the selected input again without diagnostic
changes and from normal startup before reporting it as progress.

Before testing a new stick direction, check the cancel mask on the
completed update immediately before the input takes effect. Require
consecutive updates and exclude a hit or grab on the consuming update.
Preserve the raw input bytes through the last hit you intend to keep.
If the stick is still held, find an existing neutral sample or replay
the centered prefix and measure its timing again. Verify the action
actually entered on the new run.

When a controller replay can end early, verify the reason against the
last completed simulation update. A knockout requires the corresponding
event and zero HP on that tick. An exhausted input tape requires a live
player at the requested end. Report unsupported calls separately. Pin
the tape hash and compare enemy states and HP on each contact as well
as at the end, since a counter can refund damage within one update.

When new tests change the random stream in an unrelated case, check
the occupancy of shared object and effect pools before changing the
expected draws. A stopped emitter may occupy a slot until a later
frame. Give independent trials their own initialized pools when they
omit that frame. Preserve the game's allocation limit and verify the
original cleanup path separately.

When an activation interrupts an attack, record which motion and
sequence were already bound. Check the completed sample separately
from the next cursor. Trace the damage, cue selection and any timer
that survives into the reaction. A new modifier may affect the amount
of damage without changing the speed of an attack already in progress.
Exercise interrupted audio calls twice and check that the HP change,
random draws and timer update each occur once. Verify speed and attack
interval boundaries separately against the original calls. An attack
can stay active on the first frame after a speed override expires.

For a long diagnostic search, keep a complete player timeline and begin
detailed enemy and room traces a little before the changed controls.
Compare every retained record against an untrimmed run using the same
seed and input bytes. Include a death case and a survival case. Retain
the ordinary fresh boot as the proof of gameplay. Measure allocated
bytes and elapsed time separately. On Windows, NTFS compression of a new
log needs a read/write handle. With Python use `x+b` and verify the
compressed attribute. A write-only handle can silently defeat a
best-effort compression call. Before compressing old traces in place,
check for finished runs, external links and concurrent writers. Limit
the I/O rate and confirm each file's content hash afterward.
For compiler reports, check a completed build and its bound executable
before compressing. Verify the receipt's report digest where available.
Reject junctions, hard links, incomplete builds and changed files.
Compress new reports once after the writer closes. Keep the fast
maintenance check independent of directory size and offline archives.

When short probes keep expanding the same source, give the diagnostic
builder one locked scratch directory. Construct inputs from a verified
commit plus the exact instrumentation and candidate edits in memory.
Hash every previous input and compare the inventory before reuse. Preserve
a changed tree, an unexpected link or an extra file and build elsewhere.
Keep reports outside the input tree. Record the base commit, compressed
changed files, complete tree digest and executable hash in each case.
Prove reconstruction without the scratch directory. Exercise an unchanged
build, one changed file, a same-size external edit, an extra file and a
revert. Measure source writes separately from logs and executable storage.
For focused regression tests, hold an OS writer lock through the last
input check. Hash the game references and source inventory before and
after testing. Verify the saved report contains a passing execution for
every requested case. A link result or an empty selection proves nothing.
Verify an ordinary build from an independent, uninstrumented snapshot.

When two actors use the same resource with different dependencies, check
the original model and texture selectors together. Verify both offsets in
the user's data. Follow each dependency through its own initialization,
sound, attachment and first movement calls. For effects that outlive a
grab, preserve which validated call created the effect. Test release,
a wrong room, a replaced resource and a mismatched body part separately.

Deduplicate short searches by the exact emitted controller bytes. Include
the executable, probe, encoder, seed files, timing tapes, profile and
observation window in the cache key. For large private inputs a local
file identity check is only a search hint. Verify cached tapes, logs and
receipts again on reuse. Reject missing or changed evidence. Group equal
observed states for review without assuming all hidden state is equal.
For search only, start actor tracing near the decision under study and
compare the overlap against a full trace with the same inputs. Measure
bytes saved separately from runtime. Repeat any claimed breakthrough
from an independent boot with final input and full observations.

For large repetitive replay logs, measure allocated bytes separately from
logical size. On NTFS, try transparent compression on one newly created
empty trace before passing its handle to the child process. Fall back to
ordinary output on unsupported volumes. Compare the same binary, input
hash, player and actor histories and terminal result with an uncompressed
run. Keep raw file hashes for each recording. Timings may legitimately
differ. Preserve historical evidence and avoid compressing an entire
workspace or any shared build directory. If individual private diagnostic
executables must remain available at recorded paths, check for reparse
points, shared links and active writers. Confirm each closed file against
its build receipt, then measure allocated space and verify its digest
again after compression. Execute a compressed probe in the next replay.

A suffix-only trace should carry a machine-readable observation range.
Reject it at the start of a full-route verifier. Check the coverage,
ordered actor rows, player and controller records, resource state and
terminal result against the same fully observed run. When extending
a controller tape, verify that both the poll and the room continue at
the boundary. End the extension on gaps or a room change.

Separate the lifetime of an issued animation from the damage ledger.
A hit can replace saved HP before the original virtual call runs and
replace power after it returns, while the same clip remains bound.
Validate each field at the phase where the original reads it. Exercise
a second hit on the first reissued guard frame, a suspended sound cue,
an expired timer and a stale motion handle before testing the next AI
selection. Check HP refunds and random draws on every retry.

On shared test builds, use `--keep-going --archive-report FRESH.json
--private-independent-tests` for the reviewed independent tail. Measure
lock occupancy separately from completion. Wait for a terminal report and
check its private results and hashes before claiming success. An unlocked
directory may already belong to the next build. For a milestone build the
program with `--only main` and read its `native/receipt.json`.

When a gameplay translation unit nears the snapshot size limit, split
contiguous function groups at natural scheduler boundaries. Confirm that
expanding the local includes reproduces the original source bytes. Verify
that the snapshot, object cache and build receipts track each include.
Preserve function order, static linkage and LF normalization. Use
[scripts/split-local-include.py](scripts/split-local-include.py) with
`source.c --start PREFIX --end NEXT_PREFIX --inc group.inc --check`.
Use unique column-zero prefixes for whole functions. Add
`--keep-separator` to leave trailing blank lines after the include in
the parent file. This keeps the extracted file clean under `git diff
--check` and preserves exact expansion. Check source byte counts before
building large trials. When multiple contributors use the same working
tree, record each finished patch's hash at merge time and check again
before building. A changed patch needs a new review and a new identifier. To inspect the
candidate files, replace `--check` with `--output-dir EMPTY_DIRECTORY`.
Verify the re-expanded bytes against the original and compile the actual
owner before adopting the change. Place declarations before the first
including caller. Resolve each nested include relative to its own parent
when flattening private diagnostic overlays. Check that each diagnostic
still matches one source location.

For a looping attack or chase, trace the final sample and the next
selector separately. A return chooser can publish idle before the last
effect, footstep or second range check. Authenticate the motion and
sequence that produced the sample, including the release flag and
resource generation. Record side effects in order. On God Hand, test
normal and Heat intervals at both boundaries and distinguish direct
hit damage from extra stage-scaled wall damage. Compare actor state
and position before attributing a later RNG divergence to a random draw.

Check the clock used by the comparator before spending time on a replay.
A controller Move trace can end one poll before the last completed native
tick. Derive the common prefix from actual samples, tape and source identity.
For this project use `tools/plan-r100-prefix.py` before a PAD launch. Its
`--observed-case` compares existing evidence offline. For raw state use
`replay-startup-cpu-case.py --through-last-complete`. Keep failed attempts and
compare a real later state as well as the matching prefix.

When a long trace repeatedly fails late, look for a real save that reaches
the same guard sooner. Compare the producer, receiver, packet, state flags,
selectors and first refusal on one binary. Time repeated runs per route.
Use the short route to iterate and replay the original for acceptance. Keep
card, RNG and position differences explicit. In this project group recordings
with `tools/summarize-cpu-stops.py`. Generate physical input from an observed
idle wheel with `tools/plan-roulette-input.py` and verify confirmation in the
next recording. A trace tick may be zero-based even on a one-based replay.

When two replays stop at the same service, correlate the last applied input,
the failed call and its actor before choosing a reproducer. Group by the
verified caller and packet. Keep different motion rows and selectors as
separate cases. A sound request can report an unverified SEQ origin while
an older successful voice remains in the frame cache. Never promote either
one to an authenticated failure. During a timed strike trace both branches
of the original effect and sound tables, check the raw delay-slot argument
against the callee, then test allocation, interruption and retry. Check
that resource retirement does not invalidate a legitimate retained voice.

In this project use `replay-cpu-routes.py` with `through_last_complete` and
`observe_before_stop` for failed raw tapes. Compare `summarize-cpu-stops.py
--batch DIR` across variants. Keep the original long route for acceptance.
Use `inspect-motion-cues.py --effects --both-sequences` on paired rows and
`inspect-effect-source.py --core58 --all-rows` for emitted members. Examples
are in `docs/EVIDENCE_TOOLS.md`. Other games need their own format checks.

For a multi-frame reaction, place both actors on real room terrain before
their first Move. A factory's staging coordinates can make a correct pit
death look like a broken get-up. Retain one effects owner across scene and
actor construction, bind the room trail pool when the first emitter exists,
and advance the effect manager between Moves before releasing the next
animation. Check both registrations, random draws and retirement on retries.

Time fixture sections separately across all caller modes. Before moving a
repeated component to a single invocation, prove each call received the same
inputs and had no persistent effects. Check the complete random generator,
allocation counters, factory identities and live registries across its return.
Keep every distinct setup, mode, failure injection and teardown. Run the full
mode list before and after, and report the speedup for that test alone.

Keep one authoritative source revision for a route search. Parallel runs
may share immutable inputs and executables with separate output folders.
Pair every branch with its immediate parent's trace and check scheduler,
actor roster, trigger flags and physical input up to the first changed sample.
Schedule the longest measured cases first. Collect all running results even
when one fails. Compare elapsed batch time with the same mix of cases.

Derive turns from actual collision segments and trigger volumes. Record
both scheduler tick and player Move because a cutscene can advance just one
clock. For a gate, prove the kill credit, trigger entry, collision change
and passage on the far side separately. Recheck the gate after a reload.
Check awards against the changed inventory or HP. A shared sound cue alone
cannot identify the reward.

When a soft event freezes the last Move, replay the button transitions at
their observed input offsets on that Move. Record the room and global Move
at the first controllable sample after loading. A short intermediate room
may advance the Move counter while thousands of scheduler ticks pass.
Check pause offsets, triggers and the target room on both CPU and device.
Separate a fresh run with automatic retry disabled from a continuation.
Report the first zero HP during play and retain the matching room state so
a teardown reset or a later refill cannot disguise the outcome.

When many tests repeat a long opening, measure one full run and a bounded
room fixture on the same source. Capture only pointer-free native game
state at the first room admission after release, before new actors spawn.
Keep this experiment on a separate test executable and an empty private
profile. Bind the state to the source, input and reference trace. Record
the entrance and all counter offsets. Verify every tick, Move, button,
actor, HP, sample position and random-state observation against the full
route. Require the same first failure and a clean shutdown. Recheck with a
second control and reject a changed handle mapping or a shorter trace.
Use the fixture to screen input branches. Replay promising branches with
an ordinary empty-card New Game and no state injection before reporting
progression. Keep the captured state and all disc-derived bytes private.

When a contact or animation fails, compare two trials that share the
same controller tape. Record the resolved commit, executable hash, seed
hash and tape hash before starting. A trial from a different commit may
claim a later stop only after the overlapping complete ticks match.
Include every actor and the roster alongside player state, RNG, money,
resources and input. Keep the failed tick separate. Track the original
address, actor, issued animation pair, sampled frame and flags together.
Two contacts at one address can involve different actors or intervals.

Exercise both sides of each flag transition on the original clip. A
published sample can lag the next animation cursor. Test a stale sample,
a wrong mirror and a changed resource generation. For multi-cue actions,
pause each cue separately and verify that HP and counters are paid once.
A surviving field from a prior action is a constraint only if the current
path reads it. Confirm that read before requiring the field to be zero.

An animation transition test must include intervening scheduler work.
Advance collision registration and release spare contacts before checking
a mutable cooldown. When opening a replacement motion clears the outgoing
call, validate the pending owner, resource generation, start frame, blend
and mirror on retry. Check the exact random draw count and paid damage
after the retry. A mirrored clip and the actor's mirror selector must agree.

When a new random sequence changes an unrelated guard, trace the field to
its original writer. For a random drop, test both constructor outcomes and
reject a swapped value after publication. Check damage and motion against
the actual actor, call and sampled interval. Keep item-specific decisions
in the drop handler. Retain independent random draws for recovery selection
and mirroring and verify that a suspended release repeats neither draw.

For a late graphics failure, capture the first rejected draw and its source
fields. Test the conversion separately, including the boundary on either
side. For example, preserve a projected corner's full supported depth until
interpolation, then apply the target depth format. For a hidden diagnostic
run, keep simulation and command production active and resume drawing before
the failure with valid display history. When dropping geometry expansion
within that interval, compare the same input, full state trace, resources,
present counts, pixels and world buffer against a run that expanded it.
Never use skipped draws to certify an uninterrupted graphics run. In God
Hand, use `--qa-skip-draw-ticks FIRST END` for a bounded diagnostic interval
with recorded media and controller timing. END is the first resumed tick.

When the simulation advances but a door or confirmation prompt waits,
compare player updates with actual controller polls. Check which counter
stops. Retain every repeated input sample at the same update index, including
neutral releases between button edges. Anchor a new branch to the last
observed update and verify all earlier controls, actors and scheduler ticks.
On a room change, an unloaded player slot may show zero HP alongside the old
update counter. Identify death during active gameplay and check the next
room's first live HP. Run a separate recording with Retry disabled if an
extended trace also contains a genuine later death.

Before converting a raw branch to a player update tape, run
`python -B scripts/check-held-inputs.py LOG RAW --first START --until END`
from this skill directory. END is the final observed snapshot. Match the
counter and neutral row to the game. Exit 1 lists held updates with active
inputs. Capture the accepted reader offsets, or replay a separate neutral
variant and compare its first changed state. Never edit the old recording
in place. A pass still needs a full replay from boot.

Measure nested draw stages separately. A slow world submission can include
CPU post-processing and GPU readbacks. Time the individual passes on real
packets before changing shaders. For a faster sampler, preserve each
rounding point, alpha writes and destination masks. Compare every surface,
row padding and fragment count using both filters. An aligned rectangle
with an exclusive right edge can exercise the general rasterizer by
shortening X and U together by a subpixel, provided the set of samples and
UV slope stay identical. Report pass timing separately from frame timing.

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

## Resume and acceptance

Maintain a compact resume reference throughout work: baseline/pin hashes,
modules, exact validation scope, open dependencies, commands and next independent
tasks. Link reports instead of copying large disassembly, decompiler output or
toolchains into the skill. Reconcile mutable reports after resuming; file
existence does not prove success. Preserve rejected assumptions and their
evidence so the next session does not repeat them.

Call the port playable only after its standalone native program loads user
assets, reaches a real scene, renders/plays audio, accepts intended input,
executes original gameplay, and survives agreed transitions/save-load paths.
Define and run an explicit scene/platform acceptance matrix. A parser, DLL,
callback harness or boot slice is progress, not a playable game. Report partial
completion candidly and continue authorized work. This skill grants no external
publishing or tool-installation permission beyond the current user/project scope.

Update the skill during ongoing work when useful. Keep reusable, supported
lessons here; game-specific findings in the case reference; changing status in
the resume reference. Include no game bytes, binaries, ISO/assets, credentials
or copied decompiler output. Revalidate changes with the skill validator.

During long runs, periodically compare recent verified routes with the next
player-visible objective. Separate a later tick from an actual change in
damage, inventory, room or control. Check where the time goes, including
duplicated reads, build contention and starting again from boot. Make one
measurable change when the evidence warrants it. For example, a batch can
share a digest for an immutable input held open across workers if it verifies
identity and change history on every reuse and at completion. Keep each
recording's own executable, input, trace and comparison checks.

When several actions fail on the same actor type, trace the invocation from
selection through bind, release of the old sequence, sampling, sound, effects
and the return decision. Check native boolean meanings against the original
callee, including the caller's delay slot. A zero argument can request work
that a positive native flag enables. A test that repeats the implementation's
assumption cannot establish that mapping. Check an independent call site and
exercise both paths with a real prior owner. Trace any narrowing in the
callee before interpreting a register as a boolean. Test an input with
nonzero upper bits and a zero low halfword when the callee masks to 16 bits.

At each integration milestone check how far the ordinary program has
actually been exercised. Reuse the archived release executable for a short
isolated empty-profile launch, movement, action and clean exit. Keep a
window-owned input trace and a rendered frame. Record the game exit status,
driver verdict and independent checker result separately. A driver can
misclassify an unfamiliar completion label even after a clean game exit.

After a requested milestone upload, review the whole port and its verification
pipeline. Implement and test a bounded improvement to the most consequential
workflow bottleneck the evidence supports. Estimate overall completion against
the agreed acceptance matrix. Identify the furthest uninterrupted route in the
ordinary executable and the save or new-game state it started from. A room
reached from a prepared save proves only the route beginning at that save.
Before reporting an integration regression, pair each reference recording with
the source revision that produced its executable, even when the input tape is
identical across revisions.

During an iteration, build the executable needed by the upcoming test. In the
God Hand project, `tools/build-project.py --only startup-cpu-qa` selects one
inspection target and keeps the shared object cache and standard build directory.
For a focused native check, use `--only native-tests --focus TEST` to select
the standard test directory and cache. A clean committed checkout can be
frozen with `tools/freeze-source.py --clean-git-head --destination PATH`.
Compare the source and the executable receipts before reusing an archived run.
For God Hand CPU-only reuse across two freezes, use
`tools/verify-cpu-execution-equivalence.py`: it requires equal actual EXE bytes
and complete CPU compile inputs, preserves the original launch/source identity,
and claims no new run or upgrade of an earlier failed suite.

### Match an effect table to a live instance

A single container can hold several bundles with identical tags. Log the live
bank, registered table byte length, capacity, member and row count before
interpreting an empty slot. For the TBL/TBL/EMD layout with 0x2F0-byte EST
records, use `scripts/locate-effect-bank.py` on the local asset, or pass an
image plus `--offset` and `--length` for just that asset. Supply `--member`
and any observed `--table-bytes`, `--capacity` and `--rows`. The tool reports
asset-relative offsets and fails on ambiguity or absence. Check the owning
actor, generation and actual registration path before binding a candidate.
A missing match alone cannot establish that the original effect was empty.

### Reuse a completed animation across action changes

When several actions fail on their first tick after the same attack, inspect
the clip still bound at the selection boundary. Record the original start,
blend, mirror and release arguments alongside the last frame, end count,
sample interval and source generation. Prove that completed call once for
the character and reuse the check at each verified exit. Validate the
incoming action separately when it binds its own clip. Check standing,
walking, dodging and a second attack from the same predecessor.

When cleanup fails after a room change, log the actor handle, emitter slot,
slot serial, particle links and recorded resource generation. A slot can
already refer to another emitter. Verify detached particles against their
captured source before releasing the actor. Preserve any cleanup tag needed
by a later destructor scan and keep the original order of those scans.

### Verify a short replay before replacing a long run

Capture the entry tick, game clock, random state and external events in the
full route. Translate only local frame numbers, including scheduled retries,
button edges and sound completion polls. Preserve the original game clock.
Keep the original run and the short run as separate evidence.

Run `scripts/compare-replay-identity.py full.jsonl short.jsonl --start 38080
--end 38622 --tick-offset 35724 --tag NATIVE_ENEMY_STATE
--keys stamp,kind,dependency --epoch-field room_epoch --report fresh.json`
on an inclusive interval. Add the offset to each short tick. Use stable
entity keys and explicit empty frames. A new process may allocate different
handles and epochs, but their mappings must stay one-to-one. A missing
frame, changed field or ambiguous key invalidates the comparison. Check
player state, controller inputs, RNG and the first gameplay-ready frame
separately. Limit equivalence claims to the fields and time actually checked.
Rerun the full route when a fix changes earlier decisions or timing.

Use the original `.gz` logs directly with the identity comparator. It
checks the compressed stream and reports the archive digest. Avoid keeping
expanded copies. When the first actor roster matches but RNG differs, trace
one tick of real draws by game clock, index before and after, value and
source call site. Compare by draw order, then by producer. Check effect
timers and scale factors before changing AI. For example, a cold entry
with zero effect speed skipped three player particles on the first update.
The unchanged enemy placements diverged a tick later. Restore the measured
predecessor value from the same entry, rerun the comparison and keep the
test setup out of the port. Never add dummy draws to align an RNG index.

For parallel edits, check that a replacement starts at the function
definition including its opening brace. A prototype can match the same
prefix. Flag any edit spanning unrelated definitions before compiling.

### Keep the rendered boundary in a shortened run

Choose captures by simulation tick. Check that each one has a distinct
presentation serial. Keep a window of real draws around each target and
each change of scene. If the next draw reads the previous display, walk
backward to the first draw that needs no previous image. Compare raw world
and composed pixels with a continuous draw across the same action before
using the faster plan. A state match alone cannot detect a stale display.
God Hand logs these reads as QA_DISPLAY_BASE0. Its planner accepts
`--capture-ticks`, reserves 16 draws on either side of each boundary and
can keep up to eight safe omissions. These limits belong to that harness.

When inputs change the time of a kill, reuse only the sound polls shared
before the change. Collect a fresh completion trace. For a return to the
title, include the peripheral polls that actually occur in that interval.
A battle-only test may finish before the title asks for input. Check both
the process exit status and the final game state for unconsumed samples.

If identical input diverges just after a retry, compare the audio waits at
the first differing room epoch. A retry can reenter the same room. Pin
through the ready poll of that visit and let later waits run live. Check
both the consumed poll count and the gameplay prefix before debugging the
next combat action. The God Hand sound schedule reader can stream
`stderr.full.log.gz` with its adjacent `stderr-archive.json`. It verifies
the original byte count and SHA-256 before writing a new tape.

Run the resulting route through the real presenter. Results screens can
draw a number or a label completely offscreen before sliding it into view.
Check the entering edge, text table and depth ordering. Verify the actual
save record on disk and load a copy through the normal menu in isolation.

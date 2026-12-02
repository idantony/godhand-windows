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

For the active God Hand project, start with the newest checkpoint section in
[references/resume.md](references/resume.md). Search its headings or named
artifacts for relevant older results. Use
[references/godhand-case.md](references/godhand-case.md) for validated exceptions.
Other games inherit neither its paths/counts/numerical assumptions nor public
publishing permission. Read each project's instructions before modifications.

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

Keep a paused original invocation distinct from a new frame or call. A host
frontier can occur after a list sweep, matrix write or hit insertion; persist
the completed prefix and resume at the failing operation. Retrying from the
start can advance destruction by a frame or duplicate hits. Clear continuation
state only on genuine completion. Rebinding an animation must explicitly begin
a new invocation on the same owner and release its previous sequence/effects;
zeroing the owner is not a valid replacement for the original cleanup.

Use the published hit ledger's power and flags for damage processing. They may
already include rank or heat scaling; recalculating from the source actor's
current AI can apply that scaling twice or use a later attack's parameters.

Treat a typed pointer companion as the current value of an original field,
not an append-only history of assignments. Repeated writes to the same owner
offset must replace that slot while preserving other fields. Exercise scene
reentry: a first room can pass while repeated initialization exhausts a host
cache that the original fixed-field assignment could never exhaust.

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

When original initialization replaces a runtime type, retain the authored
resource identity and audit consumers through destruction. Equal entries in
one jump table do not establish equal entries in other tables. Validate cleanup
after the original manager unlink; a live-manager ownership check may then be
invalid even while the actor's registry and borrowed resources remain alive.

Make platform boundaries meaningful operations with traceable source addresses.
Require their implementations and report unavailable operations explicitly;
never fabricate successful graphics/audio/IOP/task initialization. Mark test
adapters as test-only. Preserve original callee return-value semantics and use
a distinct host error channel where needed.

## Verify host semantics and content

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
for offline verification of an occupied-slot overwrite.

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

A gameplay controller tape may omit startup input supplied by the reference
driver. Check memory-card prompts, keyboard events and movie timing before
replacing or disabling its menu driver. Compare the first title and completed
load checkpoints before running the full route. Record any fixed clock and
out-of-band input with the tape.

If fast-forward drops a surface sampled by a later frame, require the
exact expected preceding capture or render the missing history. Verify
the archived capture's presented frame, input prefix and source range,
then count new hardware presents from the resumed frame.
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

For a completed replay check, require every expected gameplay sample and a
terminal report for the intended endpoint. Compare simulation state by gameplay
update and report tick or presentation offsets alongside it. Use partial
overlap to locate the next failure. When each input produces one simulation
step, verify their order in the log and pair the input index with its resulting
tick. Parse the tape with the same numeric and whitespace rules as its native
reader. Give the comparison tool its own copy of the input card. On timeout
it should reap only the process it launched. Record the observed endpoint and
check it against the route's acceptance criteria.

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
Before launching, use [check-windows-build-steps.py](scripts/check-windows-build-steps.py)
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

Use [compare-replay-prefix.py](scripts/compare-replay-prefix.py) with selected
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

For a bounded window check that omits intermediate drawing, preserve the
verified startup pacing and compare the original input and state records.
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
Version recorded input formats and preserve changed analog fields during
deduplication. Keep the comparable archive schema stable when accepting an
older recording or adding supported input columns.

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

If an accelerated replay diverges at a real audio-completion wait, inspect
transport completion before changing timing. A QA-only pause at the measured
boundary can let finite native buffers finish while host ticks, inputs and
random state stay fixed. Reject looped or unknown sources and bound the wait.
Let the next ordinary game update process completion, then compare the entire
state/input/RNG prefix and measure wall time. Keep any recorded decoder schedule
explicitly test-only and retain a separate device-rendered acceptance run.

Recover attribute signedness and scale from actual upload commands and math.
Do not assume byte weights divide by255, sum normalization is required, or
normals are renormalized merely because those are familiar graphics conventions.
Trace actual runtime type selectors to their dispatched query and arguments.
Use unequal dimensions to expose swapped radius/height roles; equal-value
fixtures can pass while the original caller binding is wrong.
Keep a recovered geometry leaf separate from palette production, lighting,
projection, clipping and observed native rendering.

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

After a requested milestone upload, review the whole port and its verification
pipeline. Implement and test a bounded improvement to the most consequential
workflow bottleneck the evidence supports. Estimate overall completion against
the agreed acceptance matrix and note the major work still open.

During an iteration, build the executable needed by the upcoming test. In the
God Hand project, `tools/build-project.py --only startup-cpu-qa` selects one
inspection target and keeps the shared object cache and standard build directory.
Use the complete build when verifying a milestone.

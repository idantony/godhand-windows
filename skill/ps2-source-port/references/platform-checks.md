# Build inputs, rendering, crash diagnosis and platform timing

Exercise fixtures with the real optimization flags and verify their checks
remain active. A compiler can implicitly define NDEBUG and erase standard
assert expressions, including calls inside them. Keep test-only assertion
settings separate from production module flags and use an executable check
that fails when assertions disappear.
Include test fixture headers in the verified input closure. Recording test C
files as extra hashes without following their includes can produce a locally
passing build whose staged public tree omits a required helper header.

For changed headers and nested fragments, run
[find-build-consumers.py](../scripts/find-build-consumers.py) with the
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

Use the [replay verification guide](replay-verification.md) when starting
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
Use [check-xaudio2-trace.py](../scripts/check-xaudio2-trace.py) with an opt-in
XAudio2 trace that records source IDs, nonzero sample counts and queue
completion. Retain observed progress before end-of-stream counters reset.
Aggregate signal data in logs and keep original audio buffers local.
For WinMM, record decoded and submitted PCM statistics separately. An
app mute can zero samples before they reach the device.
[check-winmm-trace.py](../scripts/check-winmm-trace.py) matches normal completion
to the exact submitted buffer. A focused handle-volume test can verify
nonzero payload delivery while keeping the test stream quiet.

For tests of the ordinary Windows keyboard path, launch the pinned standard
executable with a fresh profile. [win32_keyboard.py](../scripts/win32_keyboard.py)
posts focus and key messages only to the hidden window of the owned child.
Use live menu or gameplay readiness when startup timing varies. Preserve the
event timeline and evidence of the resulting original state or rendered frame.
For inputs triggered by room or player state, follow the
[ordinary keyboard guide](ordinary-keyboard.md).
When the application exposes an opt-in typed input trace, use its complete
records to gate menu and gameplay input. Bind the emitted sample to the same
tick's resulting state and keep scheduler serials distinct from present counts.
Use [check-native-movement.py](../scripts/check-native-movement.py) to verify
contiguous movement input, living-player state, horizontal displacement and
actual presents over the same tick interval.
On Windows, keep command-line arguments Unicode until the native boundary
converts them to the encoding used by the platform APIs. Verify the actual
disc, profile, codec and QA file paths using filenames outside the machine's
ANSI code page.

For a native Windows crash, resolve the failing module and relative address
against the executable's matching PDB before editing. Pass the executable and
the Application Error event's fault offset to
[resolve-windows-crash.py](../scripts/resolve-windows-crash.py) for a source line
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
[crash replay checks](replay-verification.md#compare-a-native-crash-with-a-clean-replay).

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

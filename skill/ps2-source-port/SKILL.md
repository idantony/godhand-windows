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

For the active God Hand project, read the first checkpoint in [the resume](references/resume.md).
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

## Recover each behavior once

Use the original caller and its branch inputs to define the shared operation.
Resolve the source through the live registry. Check the table extent, element
alignment and current owner before interpreting an offset. Keep the behavior
independent of room and placement unless the original branch reads them.

For a table-driven action, separate selection from resuming an issued action.
Preserve draw order, overrides and delay slots. A final switch arm can fall
through when the other arms branch. Carry the issued motion, sequence and
resource generation through updates, interruptions, sound and release.
For effects, track the emitter and its particles separately. A particle can
survive its emitter until the event manager sweeps its bank.

Prove reuse with a second real caller. In a private test copy, change a
supported parameter outside the examples and verify its observable effect.
Also reject stale and crossed inputs. A sweep can locate missing operations.
Keep the resulting list out of gameplay dispatch.

Use [behavior families](references/behavior-families.md) to trace a repeated
failure across systems. Start with a focused test that can fail on the original
bug, then replay affected paths. At milestones check broader interactions and
the native Windows program. Distinguish assisted coverage from ordinary play.

## Find the relevant procedure

Read only the relevant sections. For repeated combat stops, begin with [behavior families](references/behavior-families.md)
and [focused testing](references/iteration.md). For large references, search for the routine,
tool or symptom and read the matching paragraphs. Script paths in commands
are relative to this skill directory unless the command says otherwise.

- [Binary analysis, overlays, data structures and native service boundaries](references/ps2-recovery.md)
- [Motion ownership, menus, saves, audio and startup input](references/host-behavior.md)
- [Interaction, animation, attack, equipment and scene checks](references/action-verification.md)
- [Build inputs, rendering, crash diagnosis and platform timing](references/platform-checks.md)
- [Test assists, encounter coverage, inputs and progression evidence](references/assisted-routes.md)
- [Room admission, encounter handoffs, doors and movies](references/route-transitions.md)
- [Focused tests, build reuse, traces and repeated failures](references/iteration.md)
- [Interrupted actions, controller trials and replay differences](references/replay-diagnosis.md)
- [Sparse captures, hit timing, attack data, weapons and late encounters](references/combat-verification.md)
- [Effect ownership, retained clips and shortened Windows replays](references/ownership-and-replay.md)
- [Keyboard input in the ordinary Windows build](references/ordinary-keyboard.md)
- [Comparing a replay with a continuous run](references/replay-verification.md)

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

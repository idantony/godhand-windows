# Effect ownership, retained clips and shortened Windows replays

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

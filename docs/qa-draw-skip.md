# Experimental draw omission and native nonpublication

The device replay and capture exporter share `tools/qa_draw_skip.py`. They continue to require exact omitted ticks, actual monotonic Present ordinals/scene serials, an actual resumed boundary, actual terminal Present, and hash-linked consecutive captured scenes. Ordinary game execution and drawing are unchanged.

Before choosing intervals, use `tools/plan-draw-skip.py --reference VERIFIED_CPU_CASE
--range 800 END_EXCLUSIVE --output FRESH.json`. It authenticates the sealed CPU
trace, retains every non-gameplay/menu sample and16 surrounding drawn ticks,
then runs the existing interval/gameplay validators. It emits explicit
`--skip-draw-intervals` arguments; it never launches a device or certifies drawing.
Missing/partial states, too many intervals and short warmup remain errors. This
avoids guessing the end of a memory-card window from a separate cadence option.

A resumed tail may contain an isolated completed update without a new published scene. This is distinct from omitting a published frame. It is accepted only with all of the following independent observations:

* Actual QA_DRAW_PRESENT records immediately before and after the one missing tick; consecutive or boundary gaps remain rejected.
* Four complete, nonduplicated QA_NATIVE_STATE and NATIVE_INPUT records covering tick-1 through tick+2. Room/state, scene publication serial, host phase, RNG, player fields and position agree between both producers; frontiers are zero and room ownership is stable.
* The host publication serial stays unchanged at the candidate tick, then advances exactly once at each following update. Player updates do not advance at the candidate tick.
* The independent successful scene-Present counter changes by exactly1,0,1 across those four records. NATIVE_INPUT is after host update and before the new display is prepared, so its count includes the previous update's actual Present.
* Both surrounding actual Present records identify precisely those published scene serials.

The source contract is startup_host.c's post-task scene_frame_pending publication and main.cpp's serial-based scene preparation; successful Present increments the counter before the following input trace. No missing marker is itself an acceptance witness. A gap with an advanced serial, advancing actual Present count, incomplete or disagreeing traces, consecutive omissions or failed frontier remains an error.

The receipt reports `native_nonpublication` separately; it does not increment `actually_presented`, create a capture association, synthesize retained pixels, or relax the actual terminal presentation requirement. Export recomputes the same proof from the hash-linked raw log. Older exact contiguous-tail receipts retain their original structure. Logs without the required independent witnesses do not gain a fallback.

Tests cover positive independent evidence, missing/duplicate/conflicting witnesses, counter/serial/frontier mutations and consecutive gaps. Existing device routing and capture-export tests also verify forwarding/revalidation. Original full physical rendering and accelerated rendering may have different cumulative Present totals; only the local observed counter deltas are compared. Media schedules and full input/state matching remain separate required checks, not inferred from nonpublication.

When gaps exist, the verifier checks the neighboring presentations and indexes the four-tick neighborhoods in a single pass. A test with 2,000 isolated gaps bounds the number of JSON parses by the number of log lines. A gap-free receipt needs no additional index.

## Compare an accelerated run with a full render

Run `python -B tools/compare-device-captures.py FULL_CASE CANDIDATE_CASE` on
two completed measured replays with the same input tape, initial save files,
media and captured scenes. The baseline must have drawn the full route.
The candidate can also be a full render when testing a renderer change.
Pass `--output PATH` to retain the comparison in a new JSON file.

The comparison reads both sealed traces and checks every controller sample
and game state. It verifies each local media schedule against its recorded
hash and compares the release decisions that the game observed. Physical
voice counts may vary between equivalent release decisions. For two full
renders the presentation counters must also agree at every tick. Each
captured scene is compared byte for byte in both the world and composite
RGBA images. Equality covers those sampled scenes.

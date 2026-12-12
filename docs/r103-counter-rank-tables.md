# R103 counter timer rank tables

The existing R103 counter continuation used one waiting-time table for EM0A
and EM14/EM15. The local boot ELF selects two different tables. The correction
changes only their base waits; admission, jitter, state writes and sound/MT
continuations stay in the existing service.

## Original evidence

Boot ELF SHA-256:
`3192ce89412d028a428970d3fcf58a56514878810e7e0608f2684966b10a3b95`.
The dependency dispatch is `447130[(dependency-204)*4]`:

| Dependency | Dispatch slot | Arm | Rank table | Base wait at ranks 1, 2, 3, 4, 5 |
| --- | --- | --- | --- | --- |
| 020A | 447148 | 27428C | 447320 | 40, 30, 20, 20, 15 |
| 0214 | 447170 | 274310 | 447340 | 10, 8, 6, 6, 5 |
| 0215 | 447174 | 274310 | 447340 | 10, 8, 6, 6, 5 |

`274258` tests actor `16D0 & 2000` before dependency/rank dispatch. When set,
it jumps to `274444`: `173C` remains untouched and `31D000` is not called.
When clear, every supported rank writes its own base; ranks below 5 add the
original `4 * frand` jitter. Rank 5 writes 15 or 5 without drawing jitter.
The existing host rank 1..5 and R103 owner/request guards remain unchanged.

`274460..274498` then writes state 69, phase 0 and the caller's variant. The
observed continuation passes variant 1 and calls CORE7C. The later random byte
is from the caller, not an extra draw inside the original timer function:
`20D348` calls `274238(self,1)`, `20D358` calls `31CFE0`, and `20D37C` stores
its unsigned remainder modulo 3 at `17BF`. The `17C4` word and `17C8` halfword
reset belong to that same caller continuation.

## Shared timer calculation

`src/core/game_enemy_counter_timer.c` owns the rank tables and the single
optional jitter draw. Move and the registered Take cue use the entry helper
to refresh the timer. The 20D140 path passes a local MT stream that already
includes earlier decisions. Its caller retains the timer write and commit
order. The previous R104 fixed base of 10 remains separate from the short
table. This refactor leaves actor selection, supported ranks and room checks
with the existing callers.

Run `python -B tools/build-project.py --only native-tests --focus game-r103-counter-timer --jobs 1 --archive-report FRESH.json`
for the focused test without launching the game or reading a disc image.
In addition to the continuation checks below, the integer oracle checks
four delay profiles across five ranks and four host rounding modes. Four
invalid inputs check that errors preserve the output and random stream.
These tests exercise the arithmetic independently of room admission.

## Verification

`game-r103-counter-timer` exercises the existing public Take-handler
continuation with a canonical native hitarea/source relation. It is a typed
continuation fixture, not a complete factory/room replay or audio-device run.
Its recording sound callback suspends twice before succeeding.

The 360 positive cases cover all three dependencies, ranks 1..5, both 2000
states, three seeds and four caller floating-point environments. An independent
integer binary32 chop oracle checks the timer bits. Checks also cover the
jitter draw before sound, no repeated draw/write during either sound pause,
the single modulo-3 draw after successful sound, caller FEnv preservation,
untouched NaN timer bits on the 2000 path, and exact word/halfword/byte writes.
Seven negative cases retain the existing room/request/dependency/kind/rank
boundaries without RNG, timer or sound effects.

The old production module with this fixture fails for EM0A rank 3, and the
separate boss-only invocation fails for EM14 rank 1. Their receipts, pinned
local disassembly, and final focused results are private under
`.work/verification/r103-counter-rank-734cdae-dec02`.

Impact: EM0A ranks 3/4 now use 20 instead of 25; EM14/EM15 use their own five
base waits. This adds no R100 timer admission, preserves RNG draw count/order within this continuation,
and introduces no gameplay motion or asset.

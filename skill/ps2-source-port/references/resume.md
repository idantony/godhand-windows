# God Hand Windows source port

## Current verified runs, 2026-12-02

Use the lead worktree at `.work/worktrees/r200-entry-wave-checkpoint`.
Read the first section of `docs/PROGRESS.md` for the current public results.
Check the live commit and its receipts before continuing a replay.

The private case `.work/verification/retained-hit-and-registered-turn-bfedbaf-dec02`
contains both archived executables. R100 on CPU and Direct3D enters at 475
and matches 552 player updates. The hit on actor 19 completes at 2251.
At 2299 the same address belongs to actor 20, in state 0700 with 40 HP.
The gate remains closed. Compare the actor identity and latest shared player
update when judging the next version. The device first reports audio readiness
at 459. QA exposes it at 471 and the original exit phases take four updates.
The ordinary build follows actual device timing. See `device-r100-471/HANDOFF.md`.

In the same case, R101 completes the carrier turn and reaches a voice call at
2178. Its separate zero-card Retry matches through 1943. R102 matches the
immediately preceding build through 2281, where both end in enemy logic.
The older input once reached R103 under different collision initialization.
R200 matches through 1979. Save bytes are tracked for each copied card.
The ordinary keyboard R101 run at `82007c3` lives under
`.work/verification/combined-recheck-82007c3-dec02/ordinary-keyboard`.

The dedicated chat's post-tick gate tool distinguishes an uninitialized count
from a measured zero. Its independent hardware proof and run instructions
are in `.work/verification/r100-west-post-tick-qa-dec02/HANDOFF.md`.
The R100 CPU replay tool can reuse a previous capture without rereading the
disc for a second hash. Its comparison includes terminal actors and the
first newly recorded player update.

[Earlier checkpoints by date, room and tool](resume-history-through-2026-12-02.md)

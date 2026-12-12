# Continuous waypoint pad recording

`startup-waypoint-qa` can generate ordinary physical pad samples from a bounded list
of world X/Z waypoints. This reuses the private R101 controller's yaw steering
rule and existing CPU recorder/replayer. Build it with `build-project.py --only
startup-waypoint-qa`; build stock with `--only startup-cpu-qa` from the same
frozen source. Both share the canonical test-tools build/cache root. Only the
probe C++ translation unit gets `GH_QA_WAYPOINT_PAD=1`; core objects share the
ordinary CPU recipe. Ordinary `main` and the preprocessed stock CPU driver
contain no pilot or waypoint environment entry.

Create a JSON config with `from` (completed prefix ticks), `cap` (at most100000),
`room` (decimal), `points` (1–32 finite `[x,z]` pairs) and optional `radius`
(0.05–4, default0.6). Points are followed in order; reaching the final point stops generation at
that completed tick and exports that actual bounded length. It does not find paths or resolve blocked routes.
Unsupported poses, stale snapshots and invalid configurations stop generation.
During other player actions the physical input remains held; the original game
decides when to accept it. This avoids controller-made neutral/push edges.

Run `python -B tools/record-waypoint-pad.py FRESH_CASE --reference ORIGINAL_CASE
--receipt PILOT_CPU_RECEIPT --stock-receipt STOCK_CPU_RECEIPT --config PLAN.json`.
Both receipts must retain successful CPU executables and immutable source
snapshots. Their complete `src/` hashes and compiled inputs must agree. The
recorder authenticates the distinct receipt targets, exact driver macro command
and EXE hashes, so no manual source edits are needed. The recorder reuses
`verify-build-source.py` for snapshot/build identity checks.

The pilot reads only the post-tick room/game state, player pose, yaw. It preserves complete FEnv and errno and returns pad
axes only. It never writes game state, position, health, MT, clocks or collision.
The preserved prefix, card, Movie polls and sound WAIT schedule are checked.
`actual.pad` records what was applied, rather than the seed or planned inputs.

The generator reserves one shared CPU replay slot while its child runs.
It releases that slot before starting the stock replay, which reserves its
own slot. The first zero-HP observation is scoped to the configured room
after the preserved prefix. For R102, the stock replay also records the
enemy roster and room observations from the branching tick through the
actual last tick. Inspect its verified trace to distinguish a room counter
change, an open door and a completed transition.

The CLI immediately runs the exported tape
with the supplied stock executable using the existing strict
CPU replayer, comparing every recorded input/state from tick1. All waypoint and
controller environment settings are removed from this child, and any stock
pilot events reject verification. Complete console,
generation identities, ordinary-pad export and stock verification remain in the
fresh case. An actual gameplay/native frontier remains a frontier; the pilot
does not bypass it or establish successful navigation merely by issuing inputs.

Audio WAIT checks reuse `sound_exit_schedule.verify`: pinned poll context, timing,
exposed release and accepted/consumed completion must match. Realtime BGM/SE
readiness may become ready earlier while the game-visible result remains held;
that physical disposition is retained in `sound-exit-verification.json`, not
claimed equivalent playback. A release while physically unready still rejects.

For a completed private generation blocked by a later verifier error, pass
`--reuse-generation ORIGINAL_CASE` with the original config/reference/receipts
and a fresh independent output. The tool rechecks source/EXE/seed/card/config,
command schedules, complete terminal/cleanup and the full preserved prefix,
then pins/copies the retained logs and exports actual pad for a new stock replay.
`reuse.json` preserves original paths/hashes and states that no generator ran;
an unrecorded historical exit code remains unknown. The original failed case is
never edited. This is not a resume/save-state or a replacement gameplay run.
New generations also retain the small exact Python recorder source and its
hash independently of the EXE build source. Legacy generations use their
recorded frozen recorder hash; no new generator process is inferred from reuse.

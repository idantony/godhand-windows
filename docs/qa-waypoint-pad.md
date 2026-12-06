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

Generation alone is not acceptance: the CLI immediately runs the exported tape
with the supplied stock executable using the existing strict
CPU replayer, comparing every recorded input/state from tick1. All waypoint and
controller environment settings are removed from this child, and any stock
pilot events reject verification. Complete console,
generation identities, ordinary-pad export and stock verification remain in the
fresh case. An actual gameplay/native frontier remains a frontier; the pilot
does not bypass it or establish successful navigation merely by issuing inputs.

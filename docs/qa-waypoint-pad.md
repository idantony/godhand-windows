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

## Forward-only segmented search

For a chain of decisions on one continuous path, use the same CLI with
a fresh configuration containing `route` in place of `points` and `radius`.
The private driver plays ordinary inputs from the existing reference
through `from` once. After each command it flushes a complete boundary
and accepts another command without advancing the scene while waiting.

```json
{
  "from": 10000, "cap": 10400, "room": 258,
  "route": [
    {"frames": 1, "rx": 32767},
    {"frames": 24},
    {"frames": 90, "walk": [21.5, -12.4], "radius": 0.65},
    {"frames": 48, "buttons": 16384, "pulse_every": 10},
    {"finish": true}
  ]
}
```

A walk ends on arrival or its frame limit. Inspect the waypoint events
and position before treating it as an arrival. A pad command uses the
stock segment ranges. A pulse releases only the buttons between presses.
`finish` consumes no input. Keep each command within the remaining cap
and use at most 512 commands including the final `finish`.

To choose interactively, omit the final finish object or use an empty
list. When the preset ends, read `ready-NNN.json` in the output folder.
It contains a same-tick preview, remaining length, segment index and
completed tick. Use the exact values from that ticket. For instance,
the following PowerShell command answers segment 4 after tick 10150.

```powershell
python -B tools/route_session.py FRESH_CASE 4 10150 '{"frames":24}'
```

Send `'{"finish":true}'` at a later waiting boundary to export.
A command is accepted once. Waiting uses a shared replay slot, with a
90 second input deadline and a 600 second total limit after launch.
The recorder terminates only its own child on timeout. There is no
rewind. Alternate branches start with another run. The private script
retains the sent commands and the actual physical tape. Live route
sessions require fresh generation.

A pause can affect real audio or IO readiness. Only use the stock cold
replay to certify the sequence. It compares all recorded inputs and states
from tick one and rechecks movie, audio and card contracts. A completed
input sequence alone says nothing about passage through the gate.
Optional `--skip-missed` avoids the automatic second pass for a missed
route or lost player in a running phase with zero frontier. Its result
is marked `unverified-route-miss`. It cannot certify progress. Native
stops still go through the stock runner. Check each walk in the
recorded session for `at_target`. Reaching the frame limit can finish
the controller without reaching the requested point. An interrupted
controller with a surviving player still gets a stock replay. Segmented
routes reject a reference with a window cadence schedule.

## Combat from a live roster

Use the recorder command above with a CPU reference and an empty route.
For example, set `{"from":3690,"cap":6750,"room":256,"route":[]}` when
the reference has reached that room by the handoff. As soon as the new
case directory exists, run the following in another shell.

```powershell
python -B tools/ordinary-combat-policy.py FRESH_CASE --room 0x100
```

The client chooses a live target from each complete roster, walks towards
it and pulses Square in range. Its defaults are ten ticks and 1.45 world
units. Repeat `--control-entry` to replace the default idle, run and Square
actions. It stops on bounded stalls, a stable empty roster or a native stop.
It cannot open exits, continue after defeat or certify a room clear.
Keep the emitted physical inputs and compare the independent stock replay
from tick one. A matching stop reproduces the bug.

At the probe level a route can also follow a recorded window prefix with
connected, focused input through the handoff and a finite title audio
checkpoint. Supply the corresponding port tape. The recorder CLI still
expects a CPU reference. Window cadence schedules remain unsupported.

## Verifying the R102 gate

Set `GODHAND_QA_R102_GATE_TRACE=1` before the stock CPU replay. Check
the fresh output directory after the normal prefix verification.

```powershell
python -B tools/verify-r102-gate.py STOCK_CASE --check-crossing --output NEW_REPORT.json
```

The gate event, camera, panel movement and collision changes have their
own timings. Omit `--check-crossing` for a tape that stops after the
panels finish. Require it for a traversal claim. A changed-input suffix
needs a new matched replay through the crossing before it can serve as
evidence. Crossing this gate keeps the player in R102.

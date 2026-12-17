# Sparse device captures

For QA builds that use `startup_qa_tick_cap.h`, the replay receipt records
`tick_cap.terminal_scene_presented`. The checker compares the native trace
before display with the renderer's final counters. A positive result means
the scene was actually presented on the final tick. Earlier captures remain
available by their own scene serials. Older builds have no tick-cap record.

Measured QA replay can capture a strictly increasing list of exact published scene serials in one run:

```
python -B tools/replay-startup-device-case.py [existing measured replay arguments] --capture-scenes 6200 9300 12468
```

Use the existing verified CPU controller reference, matching CPU/device source receipts and `--match-movie-polls`. Scene serials are not controller ticks. At most120 positive uint64 targets may be provided; duplicate, decreasing, empty, mixed frame/count, out-of-reference or ambiguous offset plans fail. Input is not silently sorted. Legacy `--capture-frame N --capture-count K` and all old receipt/export formats remain supported.

The runner forwards `--qa-capture-scenes 6200,9300,12468` only to the QA raw-load executable. This is mutually exclusive with native capture-frame/count and scripted gameplay probes. No normal player option or behavior changes. A target must be prepared at its exact publication: missed targets fail rather than capture a later frame. Missing targets at the tick cap fail. A pending terminal scene is actually presented even when it was not a selected capture; this does not create an extra output image. If experimental draw skipping is combined, all requested targets must be in the actually resumed tail; requested omitted/prefix frames are rejected before launching. Sparse capture alone does not skip rendering or alter simulated updates.

Each selected scene retains the original pre-UI world and composite512x448 RGBA outputs, read-before-Present evidence, actual successful Present marker and SHA256. First filenames remain screen.rgba / screen.rgba.world.rgba; subsequent targets use screen.scene-SERIAL.rgba and its world file. No files are written for intervening unselected frames. A three-target run writes six raw files; each raw plane is917504bytes, so the total is5505024bytes.

New receipts record the exact `capture_scenes` list and require actual captured_presentations to equal it. The exporter validates this plan, the trace SHA256, full world/dimension/read-before-actual-Present protocol, and requested image SHA256. Tail exports additionally recheck actual resumed Present associations, including independent native nonpublication proofs; no unpresented scene is invented. Export individual composite/world scenes using existing `--scene SERIAL --layer composite|world`.

The portable C++ plan test checks parsing, overflow, transactional rejection, exact due/missed behavior and the 120-target limit. Python replay/export tests cover argument forwarding, scene matching, ambiguity, omissions, plan tampering, missing presentations and changed pixels.

A full Windows Direct3D run on `4202015` matched all 16,015 CPU inputs and states. It captured scenes 15,694, 15,795, 15,856, 15,864 and 15,865 during the arena boss entrance. The device's presentation count advanced from 15,714 to 15,715 when it presented the final scene. A separate full/tail pair matched ten image planes across five scenes, including terminal scene 13,504.

For a replay that creates a save, record the CPU run with `--expect-save-slot N`. The graphics runner uses its own copy of the original card. Both records must pass the original checksum. The checker compares the game data, padding, icons and every protected file byte for byte. A difference in the Windows save time is reported with both validated local times. Use the entire resulting card when verifying a load in a fresh process.

## Check CPU ticks before device replay

Use the verified CPU reference to review a plan offline.

```powershell
python -B tools/suggest-device-capture-ticks.py --reference CASE --ticks 6040 6072 6126
```

The device runner also checks `--capture-ticks` automatically before launch.
For a tick outside gameplay, it prints a warning and records
`capture_tick_warnings` in `launch.json`. A scene can be published during
loading without a pre-UI world image. Conversely, the first tick of state 5
can still have a world image. CPU state lacks the renderer's draw queue,
message depth and fade depth, so the warning leaves every request intact.

The suggested earlier and later ticks are first publications after at least
32 consecutive completed state 4 samples in the same room, within the
comparison window and eligible draw tail. They are candidates only. In one
R103 retry, tick 6072 matched the CPU at scene 5915 but capture stopped for
a missing world image. The nearest candidates were 6046 and 6126. Check
device evidence with `--require-world` below when available. The replay
still requires both image planes, exact Present records and full comparison.

## Screen proposed gameplay scenes on the CPU

For a New Game route with a private `QA_NATIVE_STATE` trace, check the exact
published scene serials before a long graphics replay.

```powershell
python -B tools/qa_capture_scenes.py --cpu-gameplay --log CASE/stderr.log --scenes 47072,47096,47131,48019
```

Match the reported log hash to the route receipt. The query streams the
log once and flags missing serials, repeated publications, transitions and
samples without a living player. In the standing R102 exit trace, serial
47096 occurred during teardown and serial 47131 crossed the room boundary
between states 3 and 4. The tool keeps the original request and reports
each rejection. Cutscenes and menus may still have valid visual evidence.
Use the device query below for those cases and to confirm the world layer.

## Offline Present candidates

Before selecting sparse targets, query an existing device trace without running
or changing a replay:

```powershell
python -B tools/qa_capture_scenes.py --log CASE/stderr.log --scenes 1200,1250 --output FRESH-query.json
```

The output keeps the requested serials and gives exact, nearest earlier and
nearest later **proven** candidates, with tick, serial and before/after scene
Present counts. It never changes the capture plan. JSON output files must be
new. `query_presented_scenes(lines, scenes)` exposes the same offline API.

`NATIVE_INPUT` records the current published scene and a pre-display cumulative
scene counter. Only an increase of exactly one at the next consecutive tick is
attributed to that scene. Unchanged counts provide no scene Present in that
observed interval. Missing ticks and counter jumps remain unproven; the final
sample has no following observation, even when a separate terminal receipt
exists. Decreasing counters are rejected: query separate counter epochs rather
than mixing resets. Missing serials are distinguished from observed but
unpresented scenes. Every tied actual witness is retained rather than silently
choosing one. Empty nearest lists mean no such evidence exists in this log.

An active card menu can publish simulation scene serials while displaying only
MC UI. Scene counters do not prove an MC-only Present, so those observations
are labeled explicitly. This query is capture planning evidence, not capture
acceptance, image comparison or proof that future replay timing will match.
Use the existing readback/actual-Present receipt verifier for final acceptance.


### Check a draw-skip interval

With `--skip-draw-ticks FIRST END`, the replay tool checks the recorded CPU
states in the half-open interval before starting Direct3D. For example, a
transition at tick 11040 permits an end of 11040 and rejects an interval
that would skip tick 11040. The device also checks scene readiness and pending
displays at runtime.

### Require a world layer

A scene Present alone can contain only UI. Use `--require-world` when planning
world+composite captures. Without explicit world evidence, even an otherwise
proven scene Present is excluded; the old unfiltered query remains unchanged.
The Python API accepts `require_world=True`.

Startup QA with `--trace-native-input` now emits `QA_SCENE_PRESENT_WORLD` only
after a successful scene Present: `tick`, `scene_serial`, cumulative
`scene_presents`, and the actual matching pre-UI `world_bytes`. This observes
the existing buffer without another readback. Ordinary builds do not emit this
record. Zero bytes means no world layer; absent records mean unknown, not world.
The current 512x448 RGBA world layer requires917504 bytes. This proves a layer
exists, not that its content is visually correct or unobscured.

An ordered, matching old `QA_WORLD_CAPTURE` with `presentation_tracking:true`
and `QA_CAPTURE_PRESENTED` can also prove that scene's captured world layer.
An orphaned readback is insufficient. Explicit Present evidence can prove the
last frame without a following input sample; old capture logs lacking the final
counter keep that count unknown. Mismatched ticks/serials/counters are rejected.
Never infer world availability for neighboring or uncaptured frames from one
successful capture, UI phase, simulation state, room or serial proximity.

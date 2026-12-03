# Opt-in Windows stage timing

Set `GODHAND_TRACE_STAGE_TIMING=1` only in the test child's environment. This
adds `NATIVE_STAGE_TIMING` JSON to stderr; stdout and game/quality settings are
unchanged. Without the exact value1, no clocks are sampled and no timing lines
are emitted. It does not inspect or control another process.

One record covers30 main-loop iterations, a change of room/game state/host phase,
or the final partial window. Context fields identify the snapshot before the
first loop; first/last tick and scene fields delimit progress. An iteration
that transitions rooms belongs to its entry context. Loops can differ from
completed host ticks, including close/error iterations. There is no per-frame
timing log.

`world_submit`, `world_readback`, and `ui_flush` are nonoverlapping children of
`frame_build` (also identified by `frame_build_includes`). Submission covers
world/actor/shadow/effect processing and D3D uploads/draw calls before readback.
Readback wraps the actual `gh_model_renderer_readback` call, including its
CopyResource, blocking Map and CPU copies for color/optional depth. UI flush
wraps the selected MC/UI blend flush; ordered marker draws invoked from this
flush are included there. None is a GPU timestamp. The remaining measured
frame-build wall time includes ordering, buffer sizing, copies and glue; it can
be calculated as the total minus these measured children without estimating
GPU time. Do not add children to the inclusive frame-build total.

`stages` contains calls, total `wall_ms`, and `max_wall_ms` for device/message
polling, host tick, complete frame preparation, previous-frame presentation,
movie presentation, and frame-clock waiting. `frame_wait` includes its message
pump and Sleep calls, not pure sleep time. `host_tick` includes nested movie
presentation; the nested field must not be added again. Trace writing and other
loop work remain in `loop_wall_ms` rather than the named stages.

All stage durations use the current thread's monotonic CPU-side wall clock.
Renderer calls can include driver submission, stalls and readback. They do not
measure GPU execution. `gpu_ms` is explicitly null. `main_thread_cpu_ms` uses
Windows thread kernel+user CPU time over the window (or-1 if unavailable), so
it can distinguish active main-thread work from wall-clock waiting; it excludes
worker-thread CPU time. No GPU timestamp, flush or additional wait is issued.

The existing ordinary process receipt shows slow update progression but lacks
these stage measurements. No bottleneck has yet been established from it.
The standalone `tests/platform/test_native_stage_timing.cpp` exercises disabled
silence,30-loop aggregation, context flush and final partial flush without
starting the game, graphics, audio or a window. Actual-route performance must
be measured in the next explicitly enabled ordinary run.

## Offline summaries

Run without launching a game or inspecting another process:

```powershell
python -B tools/summarize-stage-timing.py PATH/stderr.log --output PATH/timing-summary.json
```

Omit `--output` for JSON on stdout. An output file must be new. The result pins
the source log hash and retains process IDs. Groups use `(pid, room, state,
phase)`, merging all windows with that context, including returns to a room.
Tick/scene endpoints span the group and do not imply uninterrupted residence.
`loops` sums the original iteration counts; it is not inferred from ticks or
scene deltas. Total loop wall time is the sum of measured windows, not elapsed
process lifetime (nor concurrent-process elapsed time).

Each stage reports summed calls/wall time, wall time per measured loop, weighted
wall time per call, and the maximum observed single-call wall time. No-call
averages are null. `main_thread_cpu` keeps known CPU time and unavailable loop
counts; its full total/average is null when a window reported unavailable CPU.
Historical traces lacking the child-stage contract have unknown unallocated
frame-build time, rather than zero. For the declared nonoverlapping children,
`frame_build_unallocated` subtracts only world_submit, world_readback and
ui_flush from the inclusive frame_build total. It reports the measured-loop
coverage. Six-decimal input rounding alone may produce a tiny negative residual;
up to .000003ms is clamped to zero, larger inconsistencies fail.

The tool never sums nested stages into a purported frame cost: movie_present
is included in host_tick, and the three frame-build children are included in
frame_build. All are CPU-side wall durations and may contain driver stalls;
none is GPU execution time. No GPU estimate is calculated. Duplicate fields,
malformed/truncated timing lines, invalid numbers, missing basic stages,
unsupported nesting, duplicate/overlapping windows and reversed ranges fail.
Unrelated game stderr lines are ignored. Unit fixtures exercise weighted
aggregation, partial CPU availability, legacy traces and rejection paths;
performance claims still require comparable actual runs.

Intermediate readbacks are now measured as `effect_readback` nested inside
`world_submit`, and `ordered_readback` nested inside `ui_flush`. The latter
includes both readbacks requested by ordered effects and the final ordered
marker readback. `readback_includes` declares these inclusive parent relations.
`world_readback` retains its original meaning: final world color/depth readback.
Do not subtract intermediate categories from frame_build a second time. The
summarizer accepts older records without these categories; their intermediate
readback cost remains unknown. These opt-in scopes preserve every call, its
arguments, return value and order. Disabled scopes perform no clock reads.

This narrow diagnostic does not yet split model draw preparation, immutable
uploads or bind/Dispatch, and makes no GPU-time or speedup claim. Run an existing
short measured device replay with only `GODHAND_TRACE_STAGE_TIMING=1` added to
the child's environment, then summarize its actual stderr with
`python -B tools/summarize-stage-timing.py CASE/stderr.log --output FRESH.json`.

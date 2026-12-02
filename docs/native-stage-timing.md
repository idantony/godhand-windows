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

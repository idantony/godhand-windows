# Reusing the native sound owners after warm title return

The supplied ELF2CA798..2CA8C4 performs resource work: bank0 release/load/wait,
then bank3 release/load/wait, then BGMdata0 reset/load/directory wait. It does
not create another global voice engine or BGM manager. The existing native
`gh_audio_startup_load` implements that resource sequence synchronously against
the local disc; it does not model original read latency or execute a task yield.

Cold `sound_startup` creates the actual output/voice engine and performs
`initialize_native_bgm`, including one-time ELF-derived static initialization,
BGM-manager creation, Event bindings and output enable. Repeating this cold path
would either fail constructor guards or overwrite an existing owner. The old
host therefore stopped whenever voices existed, even after valid warm recovery.

`gh_sound_startup_reload_002ca798` admits only the previously completed warm
invocation (stage5), same scene/event/disc and registry/controller/voice/BGM
owners. It requires the verified602F80 startup heap to be genuinely open. Before
any replacement, it rejects bank0/3 voice borrows (including unpublished
reservations), pending/active BGM nodes and in-progress scene/Event resource
loads. It then calls only the existing resource loader. Other branches remain
blocked; it does not cancel live users or infer readiness from elapsed frames.
A partial resource-load error preserves accessible native ownership and can be
retried once these same guarded owners remain idle. It does not fake completion.

The host's existing `sound_startup` now delegates its retained-engine case to
this API. Cold startup remains unchanged. No output/device/voice/BGM owner is
recreated; gain/output mode, serial counters, codec bindings, Event callbacks,
common game assets and save state are retained. In particular it never re-enters
`initialize_native_bgm` and never resets the one-time static game subsystems.
After return, the original30D5C8 continues its normal completion-flag-controlled
resource path. Event output was enabled by the host after successful warm init;
this resource reload neither re-enables it nor rebinds cold callbacks.

The extended sound-scene-exit native test invokes this production reload after
proving warm init left every bank empty. It covers incomplete warm state, wrong
Event owner, closed heap, unfinished Event registration, pending CORE voice,
prepared linked BGM before Start and actual playing muted ADX. Failures precede registry replacement;
old table views remain valid. Successful reuse preserves gain/mode and voice
handle progression; the same BGM manager prepares, submits and completes real
muted ADX, then releases it. This is a native module/ownership test, not a game
route or proof of title presentation. Production R101 replay is a separate test.

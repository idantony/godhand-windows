# QA sound-exit observation and replay

The native 002CAB58 barrier polls the existing BGM scene-exit predicate and live
SE-list count. Movie polling alone does not record this asynchronous barrier.
The ordinary build keeps its previous call; it reads no new environment options.

Every GH_NATIVE_STARTUP_QA host emits QA_SOUND_EXIT_WAIT JSON at each successful
predicate observation, before returning its result to the original scene-exit
caller. Fields are tick, epoch, room, next_room, state, phase, bgm_ready, se_nodes,
exposed_ready, raw_ready and accepted. BGM/SE fields always describe live owners;
no audio update, forced completion, RNG write or resource mutation is added.
Tick is the zero-based host counter during the task, before the outer ++ticks.
Thus the corresponding completed-tick snapshot is N+1. Epoch starts at one and
increments only after a successful original 002CAA00 begin. State and phase are
game_state[0] and [1], normally 5 and 2 for this wait.

QA-only GODHAND_QA_SOUND_EXIT_TAPE supplies an ASCII file with no header. Each
newline-terminated line has nine unsigned decimal fields separated by spaces:

```
tick epoch room next_room state phase bgm_ready se_nodes exposed_ready
```

The file is parsed at the first tick. Numeric overflow, invalid ranges, partial
lines, unordered ticks/epochs and impossible recorded ready conditions fail.
Context and call order must match exactly. Recorded physical conditions may
differ from current physical conditions: a genuinely early ready result can be
held false. A recorded true result with a false real predicate fails explicitly
with reason=device-unready; this version does not sleep, force EOS or advance
the game to hide late completion. Such failures reach the normal 002CAB58
frontier, accepted=0, and destroy also returns an error.

Default replay rejects extra polls. Normal destroy rejects unconsumed rows,
including when no wait was reached. Explicit GODHAND_QA_SOUND_EXIT_EXTEND=1
allows subsequent real polls only after every recorded row was consumed; new
polls remain logged. Python verification must state its chosen reference window
and check expected/matched/extra counts. The existing manual title hold is
rejected when a transcript is active. Historical runs without these observations
cannot be labelled hardware recordings by inferring a release tick.

Standalone native test qa-sound-exit-tape covers early gating, late-device
failure, all six context fields, missing tail, extra polls, explicit extension,
malformed/truncated/overflow lines and unordered files. It is a synthetic
protocol test, not a claim of matched real CPU/Direct3D replay.

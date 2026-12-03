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


## Offline physical-observation summary

`sound_exit_schedule.verify()` keeps the existing `sound_exit_waits` result and
its visible-context/release matching rules. For a pinned schedule, it additionally
returns `sound_exit_physical` schema1 after those checks and host consumption
have passed. Physical differences alone do not turn a successful timing replay
into a failure, and real context, release or late-device errors still fail.

`matched_prefix` reports the number of corresponding planned polls, the number
of polls with any physical difference, their first difference, and separate
counts/first differences for `bgm_ready`, `se_nodes` and `raw_ready`. Raw ready
is derived as BGM ready and zero SE nodes; the trace parser already checks that
against the logged raw value. `releases` records each matched exposed-ready poll
with expected/observed physical values and clear status. `all_releases_clear` is
null when the chosen prefix contains no release, rather than a vacuous success.

`unreferenced_tail` reports extension poll count and observed releases separately.
It has no physical reference comparison. Historical unpinned recordings retain
the previous observed-only return schema; no comparison is invented for them.
These summaries describe the sampled owner count/predicate, not voice identity,
PCM equality, all sound effects, or audible playback equivalence. Counts can
vary when real asynchronous devices are observed at different wall times even
when every game/input state and visible release matches. A release-clear
observation also says nothing about later gameplay's live voices.

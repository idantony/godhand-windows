# Warm reset peripheral input provider

Actual patched ELF2BE200 first reads DVD manager byte110C through2019F8.
It calls31A808 only when that independent media gate is zero. This is not
queue_state1108. The original201960 path latches a disc event and a90-update
countdown;200AC0 clears queue fields but does not clear this media byte.

The current host owns a fixed regular ISO file, with no PS2 tray-event source.
`gh_disc_check_fixed_media` queries the real owned file handle and opened
length, without moving its cursor or reopening a pathname. The native DVD
provider reports gate0 only for this supported fixed-media domain; unavailable
or changed-length files fail at2019F8. It does not pump/cancel jobs, infer media
from an idle queue, synthesize tray events, or claim PS2 drive timing.

`gh_startup_host_set_peripheral_input` binds a source before tick0. At2BE200
only, the host asks for one fresh sample with the CURRENT host tick and an
independent poll ordinal, then uses the existing validated Work input commit.
It does not advance a game frame, GlobalTask, frame random/MT, movie schedule,
ordinary frame-tape cursor, or audio volume. Missing coverage stops at31A808.
Malformed samples fail before Work changes. The source/mapping object must be
the same one used by ordinary frame input so button/repeat history is retained.

The ordinary zero-argument program reuses its existing window message/XInput
poll and native keyboard mapping, including focus, connection and close. No
new production argument or injection environment is added. Under the existing
GODHAND_TRACE_NATIVE_INPUT=1 diagnostic, NATIVE_PERIPHERAL_INPUT records tick,
ordinal, merged digital/wire/axes and mapped edges, focus/keyboard port state,
and the separately observed physical XInput sample. Keyboard and XInput are
not conflated: the merged input can be converted with the existing
`export-ordinary-input-tape.py::sample(controls)` into XInput-equivalent replay
values. Those derived values are not claimed to be physical controller data.
The normal post-tick input trace reflects the actual extra-poll update.

## QA extra samples

QA alone accepts GODHAND_QA_PERIPHERAL_INPUT_TAPE, an explicitly supplied ASCII
file with12 decimal columns per row:

    host_tick ordinal focused port_connected buttons lx ly rx ry lt rt device_connected

The ordinal starts0; host ticks are positive, nondecreasing and must exactly
match the extra callback. Focus and keyboard-port connection are explicit.
Physical bounds share the existing raw-pad parser helper. The file is loaded
separately and NEVER takes a row from the ordinary tick-indexed input tape.
A wrong tick/ordinal, absent file/row or exhausted recording returns unavailable
without consuming a row or changing mapping state. It does not replay the last
sample, append neutral frames or claim a new physical measurement. Supplied
but unconsumed rows make the QA driver fail. Loader/parser fixtures use authored
samples; they are not ordinary Windows observations.

A launcher must pin/archive the extra file with its other inputs and verify
QA_PERIPHERAL_INPUT against that source; environment forwarding alone is not
proof of provenance. No historical recording can supply unknown extra polls.
For an old route without them, the correct result is the explicit31A808
boundary. A new ordinary recording can retain the separate diagnostic and use
the existing merged-input converter for an independent, time-bound QA row.

## Scope and verification

31A808's PS2 dual-port initialization, pressure negotiation, pad-recorder and
actuator driver are not fabricated. This adapts the already supported native
port0 keyboard/XInput/analog/repeat policy and its existing US mapping profile.
It does not claim complete PS2 pad-driver or rumble equivalence.

The native peripheral-input test reads the real ISO, validates a busy-queue
independent gate, reuses one input history across Cross release/Square press,
compares all Work bytes to the existing mapping result, and verifies missing,
closed, malformed and disc-error cases. The bounded-disc test also verifies
actual file truncation is rejected by the media query. Discoverable QA tests
compile the production header and verify absent, valid, wrong time/ordinal,
invalid focus/axis, truncated/empty/trailing input and unconsumed coverage.
Ordinary/QA main, CPU probe, window provider and QA host compile separately.
No game window or GPU is required for these tests. Reset scheduling and arena
lifecycle are unchanged; reaching this new call still requires those earlier
operations to complete independently.

## CPU runner receipt

`replay-startup-cpu-case.py --peripheral-input-tape PATH
--peripheral-input-origin authored-test` declares an authored test branch.
For recorded ordinary controls select `ordinary-window` and add
`--peripheral-input-source PATH/process.json`; the runner authenticates the
zero-argument process, executable and logs, then compares every extra row to
its NATIVE_PERIPHERAL_INPUT observation using the existing merged-input converter.
It archives the exact extra file and source logs, hashes them, holds source
identities through execution, and checks the original and copies before/after.
Inherited environment or a prior launch's extra file is always removed.

New extra events must follow `--through-tick` and fit `--tick-cap`.
An explicitly supplied tape may retain events inside the strict prefix only when
the reference launch, successful verification receipt, archived tape and hashed
trace prove exactly the same tick, ordinal, controls and recording provenance.
The runner rereads their actual raw/state-bound polls and successful outcomes;
missing, changed or omitted prefix events reject before launch. These retained
events are compared inputs, not a new branch boundary: they do not shorten the
old audio WAIT schedule. The new receipt records their count and the reference
evidence hashes. This preserves an authored-test origin as authored; it never
turns it into a historical ordinary-window observation.
They have their own expected/observed counts and actual poll results; they add
zero historical frame-input samples. Old sound-exit contexts are retained up to the first actual changed input.
WAIT N precedes the state N+1 task completion: a changed ordinary frame input V
excludes WAIT V-1, while a reset-tail extra poll P retains WAIT P-1 because the
poll follows that task. Combined branches use the earlier of these boundaries,
regardless of where the strict comparison window ends. Actual
QA rows must match tick, ordinal, payload and their surrounding raw/state pair
and successful2BE200 outcome. A missing provider remains an explicit boundary.
An explicit empty file is valid zero coverage, never a neutral input event.
Supplied rows not consumed, changed inputs, false ordinary provenance or
unconfirmed actual poll results fail verification. No current historical
recording is claimed to contain an extra sample merely because this tool exists.

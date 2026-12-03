# Experimental measured QA draw omission

One measured R102 suffix experiment passed; other routes and intervals remain
unverified. This does not change ordinary Windows
execution or the existing QA default. `startup-qa --qa-skip-draw-ticks FIRST END`
omits scene consumption and the window frame wait on the half-open tick interval
[FIRST, END), while the same host, input mapping, audio and packet producers run.
It does not import a CPU checkpoint. The first800 ticks still use the normal
window/device path. Only hidden, muted, traced raw Load Game tapes with explicit
measured Movie0 and sound-exit tapes are admitted; timing extension, title hold,
authored gameplay helpers and New Game are rejected. The end must precede the
cap by at least16 ticks. All skipped ticks must be ready in-game scenes; an
unexpected menu/loading/pending-display boundary fails instead of skipping it.

A skipped scene does not advance prepared/presented serials, copy pixels, capture
an image or count as Present. `QA_DRAW_SKIP` records actual skipped tick/scene and
last real scene. `QA_DRAW_PRESENT` is emitted only after a successful actual
Present. The existing terminal-capture rule presents the requested last-tick
frame before stopping; it does not apply another input. The verifier requires
all planned omissions and every resumed tail tick through the actual terminal
Present, plus matching counts/order. Errors and early exits cannot pass.

Prior display-base0 history is explicitly unknown after omission. An effect
requiring it on the first resumed draw keeps the existing unsupported boundary;
no historical image is synthesized. Sixteen tail ticks are only a parameter
minimum, not proof of history recovery, visual fidelity or useful speedup.

## Reproduce the R102 fifth-defeat experiment

Use a fresh directory and the candidate's archived startup-qa receipt. After verifying that the
full-D3D fifth-defeat reference has completed and sealed all three
captures, run the existing measured runner with this additional explicit option:

```powershell
$case='E:/godhand_windows/.work/verification/soft-reset-sound-dec03'
python -B tools/replay-startup-device-case.py `
  --reference "$case/r102-five-host-9012" `
  --cpu-receipt "$case/r102-five-host-cpu/startup-cpu-qa/receipt.json" `
  --receipt '<candidate startup-qa receipt.json>' `
  --snapshot '<exact candidate source snapshot>' `
  --media-manifest "$case/r102-four-device-7807/launch.json" `
  --match-movie-polls --from-tick 1 `
  --skip-draw-ticks 800 8750 --capture-frame 8861 --capture-count 3 `
  --destination '<fresh private E: output>'
```

The media manifest supplies only authenticated ISO/codec hashes; the CPU
reference supplies its actual controller, card,91 Movie polls and13 WAITs.
The runner keeps the existing all-fields9012 raw/state comparison, zero scene
offset, actual media protocol and unchanged-card checks. It requires candidate
and CPU inputs to match the provided snapshot; stale source/receipts fail.
Do not regenerate timings from the old manual hold or set a game fixture.

Compare every byte of the three final RGBA composites AND their pre-UI world
files against the already completed full-D3D fifth-defeat run. Require the same
scene serials8861..8863, terminaltick9012, actual final Present, exact 9012
input/state pairs and13 real WAITs. Record actual skipped/presented frame counts
and wall time for both runs; counts intentionally differ over the omitted
middle. Any pixel difference, history frontier, earlier state/media difference
or missing terminal image leaves the candidate unverified. No hardware run or
speedup is claimed by the compile/offline validation. Failed experiments retain
their own directories; retry from the same initial card/tape in a fresh output.
This is never evidence of full-route Direct3D rendering or ordinary play.

## Measured limited result

The experiment retained identical baseline gameplay inputs; the exact CPU and
full-D3D build manifests matched the fifth-defeat source before adding only QA
changes. The source was composed from that actual frozen baseline, not assumed
from a shorthand commit name. All9012 raw/state pairs,13 sound-exit waits and
Movie0 reads matched. The3 final composites and3 world files at scenes8861..8863
matched byte-for-byte. Last scene8863 was actually presented at tick9012.

The omitted interval was800..8749 (7950 frames). Actual scene presentations
were763 versus8713 for the full-device reference. The last pre-skip scene was650
at tick799; actual rendering resumed at scene8601/tick8750. Same observer wall
measurements were725.0370142 seconds full versus183.032818 seconds accelerated
(3.96x, saving542.0041962 seconds). These are one serial pair of real runs on
this machine, excluding build and prelaunch file hashing; they do not establish
a general speedup. Both children exited normally at the QA cap with code3;
verification scripts returned0. This is a controlled partial-render QA result,
not an ordinary player run or all-frame rendering proof. Failure/history cases
must still retain their real guard and failed output; no readiness is invented.

Tail omission receipts use `status=verified-device-tail-replay`, distinct from
full-route `verified-device-replay`. Each capture scene must occur in an actual
`QA_DRAW_PRESENT` record at or after the observed resumed Present boundary;
tick numbers are not used as scene guesses. `tail_capture_presentations` retains
those exact records. Prefix-only captures reject. The capture exporter explicitly
supports the tail status and authenticates its trace and resumed associations.
Existing full receipts remain readable; older mixed-status omission receipts
are supported only after the same actual tail-trace validation.

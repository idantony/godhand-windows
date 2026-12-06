# God Hand Windows source port

## Resume work, 2026-12-06

The goal remains an independent native Windows source port of the original
game. The current combined source has not established a first-room clear,
R101 key acquisition or complete R103 boss clear. Older build-pinned results
retain their own scope. Do not treat a tick cap, player defeat or a CPU packet
trace as full gameplay or visual acceptance.

The curated integration worktree is
`E:/godhand_windows/.work/worktrees/r200-entry-wave-checkpoint`.
The root checkout is older; do not reset or overwrite it. Hot inputs, builds,
cache, fixtures and evidence belong on E. G is cold storage. Both chats use
10% per-process volume with actual readback; silent CPU checks stay muted.
All original game data and binary/decompiler evidence remain private.

## Current verified integration

Last public main is `47e3bb8`. Full local verification on clean `b49c580`
is `shared-mirror-audio-b49c580-dec06/integration-acceptance.json`:
436 actually executed native tests /1294 steps pass,20 optional hardware/codec
checks unrequested; all1654 frozen authored files unchanged. Ordinary Windows
main and CPU archived executable hashes verify. The same CPU executable matches:

- R101 third escape/counter:14760 full inputs/states, Gene73/carrier166,
  key count0, frontier0 at cap;3 unchanged cards/27 waits/clean shutdown.
- R102 charge:3166 full inputs/states;3165 completes the real wall hit
  stamp16 HP33 ->23;3166 partial wall-motion entry,3 cards/13 waits/cleanup.
- R100 Triangle:14670 shared Move observations exact through move15304;
  tick17169 completes stamp10's original queued counter, then stops on a
  different receiver, stamp11's zero-HP Take. No card is created;13 waits match.

Actual R10017169 CORE0:7C diagnostic proves voice_prepared,12706 PCM frames,
returned handle3737, pending1/native_voice0 on stamp10. This is actual prepared
PCM, not native-buffer submission or audible hardware acceptance. The real
MD0/MD1 component fixture in8d25b0f separately records PCM submissions at the
wrapped transport, including sample-preparation pause/resume.

The same frozen source's real-ISO D3D model component passes in1.49 seconds:
`model-qa-run.json`. It includes independent RGBA/Z oracles, real R100 TM3 and
15 R101 winding vectors. This is not a new gameplay-window capture.

Verified gameplay integration `e49d78e` is ahead of the full b49 checkpoint.
Local11320b4 additionally includes the QA tool and canonical227 rear caller;
its newer affected replay is still being established:

- `0bee295` integrates e58876d: authenticated canonical Triangle zero-HP
  fall Take and original HP0 no-Heat behavior. Root first-damage native check
  passes. Worker real17179 reaches the original253DE8 CORE0:B4 sound boundary,
  same14670 Move prefix/no card/13 waits/cleanup. It has not retired the actor.
- `e49d78e` integrates dedicated d919207 wall/recovery delivery. Five affected
  root native checks pass. Root same-EXE R102 legal right-dodge replay matches
  all6800 inputs/states,3 unchanged cards/13 waits/cleanup. stamp16 completes
  wall recovery3196, gets up3197 and returns to ordinary motion3241 with23HP.
  Gene is defeated later; the6800 cap is not room clearance. Source and CPU
  receipt: `wall-getup-e49d78e-dec06/{source,cpu-build/startup-cpu-qa}`.

## Shared contracts and original-semantics corrections

`b49c580` integrates generic registered runtime227 mirrored motion capability,
replacing repeated per-mode platform whitelists. It authenticates the live
registered generation/native model/pool/resource identity and the actual MD0
part mirror links, at most255 fixed-array parts. Original callers still choose
state, row, blend and flags.360 actual bind/sample/root-reflection vectors
(6rows,5blends,4candidate forms,flags0/2/42) and12 boundary negatives pass.
A bounded non-SEQ candidate or MTB/SEQ alias can mean original NULL; do not
require every supplied pointer to start with a SEQ magic header.

Completed2A8578 evidence retains original resource,start,blend,mirror,C1 and
completion across the original AI choosing a different destination state.
Original raw t1=0 calls2A84A8 and means host release_previous=1. Shared24F638,
215D40 and24C3C8 caller C1 corrections are integrated. Only original start5
uses seek; zero-start evade uses ordinary root initialization.

Hold older R101 retreat-tail acceptance. The old runtime227 and side227
CHOOSE ->RESET shortcuts skipped original random/attack work. Root17872d1
restores ELF4363AC ->215330 ->215374 ->31CFE0. New baseline restores one MT
draw at14784. Never fit correct source behavior to a faulty historical trace.
At R10110503, original SEQ100 skips D140 before its draw/BF increment, while
CAC8 selector1 still draws before its later kind rejection; original0101 has
two delay draws. Preserve complete changed probes/state, not only net MT.

Retained Take owns the original damage parameters even if source Give/AI has
already changed. A successful counter and a different actor's failure can
occur in one partial frame. Do not identify the receiver from PC alone.

## Active independent ownership

- `r100_zero_hp`: original253DE8 CORE0:B4 registered fall voice, real PCM
  component and common attached-request receipt. Candidate3a582a8 component
  records actual14196-frame PCM; real17179 progresses to class1A CORE58:2 FX.
  Final integrated receipt/production commit is still pending. Owns `src/core/se_voice.c` and its
  PCM tests now; wall CORE7/B4 from e49 must coexist. Landing/death findings
  remain `r100-landing-death-dec06-summary.json`; do not patch guessed manager
  fields. Root owns integration of damage changes. Square is not widened to MD1.
- `r101_keycard`: legal physical-controller carrier combat and key pickup.
  Main e49 verified16441-prefix; later carrier42HP/Gene19 at16597 reaches
  canonical227 rear24DA80. Deliveryf08d34e is root11320b4: original540/544,
  C1 and completed wrapper identity across later state/mirror changes; five
  worker native checks pass, real16597+ replay pending. No HP/RNG/card cheats.
- `ordinary_lifecycle`: original CORE58:2 class1A registered default fall
  FX emitter/ESP owner after17179. Owns effect_create/node and independent FX
  tests; do not edit the shared first-damage fixture without coordination.
  Its completed QA multi-interval tool is root2153bfe/af7394e/8fc7ef2/da0ea20,
  baseb49 + explicit QA overlays.128 Python/C++ checks and two actual D3D
  runs match14760 raw/states;793 actual Presents/13666 omitted,27 waits.
  Four selected raw capture planes agree across both runs. This is bounded
  tail presentation only; wood obstructs the captured view. Do not call it
  complete animation visual acceptance or full-route rendering.
  Root now owns GPU validation on clean da0ea20 main integration, then the
  longer-warmup control, preserving32 transition ticks/12 actual tail Presents.
- Dedicated God Hand chat `01a2331b-4639-7922-a8c9-1c0956a8a573`: continues
  R102 legal input route after d919207 delivery. Its reverse-body dc78b9d
  (baseb9104e0, tree identical6cc2d60) is already root90eed77; do not repick
  seven exploratory predecessors. New wall/getup d919207 is root e49d78e.
  Actual original3186 stamp2 local1/0D ->physical8/0D sound boundary is still
  separate; share diagnostics and coordinate se_voice ownership before edits.
- Root: integration, strict original-call review, shared-source verification,
  reusable tools/skill and substantial public milestones.

Keep source edits in isolated worktrees. Exchange minimal final commits,
not whole experimental branches. Confirm final frozen source and executable
identity after fixture-only corrections. Hot project/build/evidence stays on E;
G is cold storage. Archive logs/manifests rather than all test executables.

## Verified local evidence and its limits

`source-corrected-reactions-e6c2782-dec06` proves the source correction at
R101 tick10503. SEQ100 skips D140's old erroneous draw/BF increment;
original0101 introduces its two delay draws. The complete changed probes and
state, not merely net RNG, are recorded in
`r101-pressure-cross-review-dec06/REVIEW-INDEX.json`.
The corrected baseline matches10560 inputs/states, Gene32/carrier313,
zero keys. The older Gene100/carrier183 recording belongs to source983307f.

`integrated-reactions-1d157ce-dec06` verifies all14996 old R101 prefix
records, then original PL00 lethal D6 voice through15082/frontier0/player
defeated, with three unchanged card files and27 sound waits. That source
also reproduces3659 R102 records to another20A178 and14694 shared R100 Move
observations to17193/OM303. These are different routes, not one continuous
whole-game run. Windows main builds; real hardware model test passes when
invoked with the ISO argument. The earlier no-argument usage failure is
preserved separately.

The full default suite on1d ran365 tests and stopped on an obsolete room101
negative for valid global PL00 D6. Production voice acceptance is original
and room independent. Root5d8c8fe corrects that fixture; the two affected
checks pass. Do not call the old partial run a full pass. It is superseded by the full
436-test successful combined runs pinned above.

`r102-3159-slide-take-dec06/HANDOFF.md` pins final77dca7c and three passed
native checks. Two independent cold starts match3160 inputs/states. Tick3159
fully completes: EM0A body Give2F/20 hits EM00, HP53 ->33, original0103.
Tick3160 is a new reverse EM00 Give2E/10 into EM0A, which is still at148 HP
at the partial stop. Authenticated retained Take owns hit parameters; the
producer may already have updated its live Give. Three card files and13
sound waits remain unchanged/matched. This is R102, not a completed R103 run.

R100 worker cases `r100-scenery-counter-dec06-summary.json`,
`r100-lethal-grab-dec06-summary.json` and
`r100-amplified-square-dec06-summary.json` pass their original stops with
shared Move prefixes. The19k tail defeats Gene with eight enemies still
alive and the door closed. The separate canonical Triangle case
`r100-default-triangle-dec06-summary.json` pins11 passed native checks and
unchanged production source through17166: the same attack hits stamps10/11
74 ->62, later stamp11 reachesHP0 at its original0701 fall admission.
That frame remains partial; retirement and room clearance are unverified.

## Tools and workflow

Use `tools/freeze-source.py --clean-git-head --resources-from
E:/godhand_windows --destination FRESH/source`. Build from that source with
`tools/build-project.py`, canonical main/test-tools roots, jobs2, private
`--windows-report-dir` and required `--keep-executable` receipts. Full native
checks use a fresh `--archive-report`. Do not copy every test executable.
Windows/native writers wait on the existing OS-held build lock; never delete
its container to bypass the queue. Archive evidence before releasing a slot.

`54d6c92` records native invocation/cwd/source hashes, compiled and pre-test
EXE hashes and the full private failing stdout. It rejects an uncompiled or
changed executable in the same invocation. The recent wrong-line incident
was an overwritten shared log read after another build, not demonstrated
compiler-cache reuse. Do not fit gameplay to an unrelated failure line.

`91b1810` emits actual failed Take source/body/receiver parameters at the
common HIT_CHECK caller when `GODHAND_TRACE_NATIVE_INPUT=1`. Unit checks pass;
the actual combined-source R102 run also matches all3160 input/state records
with the new diagnostic enabled. It correctly records nonplayer EM00stamp16
HP33 ->EM0Astamp2 HP148 and the retained2E/10 payload, with3 unchanged cards,
13 matched waits,10% readback and completed cleanup. Acceptance is
`combined-take-motion-b9104e0-dec06/take-diagnostic-acceptance.json`.
Keep it read-only and bounded, with ordinary-target compilation.

`0904c7c` supplies one-layer direct-callee discovery against pinned source
and local ELF;33 regressions and a real R10239-candidate lookup pass.
Candidates are discovery evidence, not reuse or execution proof.

The private original-D140 C/Fiber prototype preserves all actor bytes/full MT
across observer pauses using existing task_threads, but has **no production
replacement or real274238/PCM equivalence proof**. The interface audit in
`d140-readable-c-prototype-dec06/real-service-interface/REPORT.md` shows that
current helpers mix the callee with D140's reset suffix. Direct reuse would
double-reset. Park the research until a precise callee boundary and an actual
supported selected-counter PCM owner are available; do not fake sound success.

## Last public and hardware checkpoints

Last public main is `47e3bb8`; newer local changes are scoped above. Push only
a coherent verified milestone, then review critical path and give the user a
subjective workload percentage in chat only. Keep the number in private review
evidence; it is not matching coverage and may decrease after new work appears.

`integrated-counter-chase-549ce9d-dec06/integration-acceptance.json` records
three same-executable historical routes. Full native79c4fc6 passed436 tests;
20 optional hardware/codec checks were unrequested. Preserve actual revision
labels because later original-semantics corrections change those recordings.

Real R100 hardware case `three-routes-ea78d6a-dec06/r100-device` presented
18850 scenes, renderer errors0; twelve world/composite pairs are hashed.
Terminal19000HP0 differs from the last pad sample16755HP19. The ordinary
R103 window case under `r101-r103-native-b0f8897-dec06/ordinary-r103` is
verified against its own1757-record CPU replay. Neither proves room clear.

The renderer cache benchmark in `docs/structured-upload-cache.md` improves
one2200-tick route by3.3-4.8%, with identical states and captured planes.
Actual GPU time is unavailable; whole-game frame rate is not established.

Current source pins: private patched ELF SHA3192ce89412d028a428970d3fcf58a56514878810e7e0608f2684966b10a3b95;
matched-source cache725a51adc9a8c90a243b2e77e0c21abfeb944e5a;
new public cachebf37f411ac88717500ff84969a62ba7edd81deeb. Keep pins separate.
20A178 remains without complete readable public C. Complete24DA80 C exists
at725, and newer214DE0 C also exists; do not search only the old vendor tree.

[Historical checkpoints, including superseded baselines](resume-history-through-2026-12-06-pre-integration.md)
and [earlier checkpoints through December2](resume-history-through-2026-12-02.md).

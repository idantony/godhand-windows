# God Hand Windows source port

## Resume work, 2026-12-06

The goal remains an independent native Windows source port of the original
game. The current combined source has not established a first-room clear,
a complete post-key R101 counter/exit or complete R103 boss clear. Inventory
key1 is verified at16799, with the later counter still partial. Older results
retain their own scope. Do not treat a tick cap, player defeat or a CPU packet
trace as full gameplay or visual acceptance.

The curated integration worktree is
`E:/godhand_windows/.work/worktrees/r200-entry-wave-checkpoint`.
The root checkout is older; do not reset or overwrite it. Hot inputs, builds,
cache, fixtures and evidence belong on E. G is cold storage. Both chats use
10% per-process volume with actual readback; silent CPU checks stay muted.
All original game data and binary/decompiler evidence remain private.

## Current verified integration

Frozen combined checkpoint is root `bc93c68`, included in public milestonece4cf7b (remote main verified).
That source includes shared death, finite SEQ voice and bounded room observation.
Newer direct voice and counter-resource fixes are not yet integrated in this checkpoint.
The latest full native snapshot is61ac9be:
`shared-voice-rear-dec06/integration-acceptance.json`.436 actual native tests /
1294 steps pass,20 hardware/codec checks unrequested;1654 authored files and
1346 compiled inputs remain unchanged. Main/CPU builds pass. Same-EXE R100
14680 shared Move records reach17179/CORE58:2 FX, and R1024222 raw/states match.
Actual retained B4 request is prepared42599 frames/pending1/native_voice0,
not audible/native submission acceptance. Real MD0/MD1 recording-transport
components separately prove14196 raw ADPCM frames and one actual submission.

Subsequent root b600075 integrates original amplified-Triangle post-hit and
part0 FX ownership. Four affected root native checks pass. Acceptance:
`part-fx-integration-b600075-dec06/integration-acceptance.json`.
Its main and CPU build; R10014702 shared Move records match through15336,
tick17201 original25E600/stamp11dep203/HP0. Node/ESP1A now executes the real
CORE58:2 authored row. R1024222 input/state pairs still match; stamp16 reaches
HP0 at3589, terminal Gene22/2FBE50 partial,3 unchanged cards/13 waits/cleanup.
Separate exact-e49 read-only room observations register one death at3628,
Gene45 and door closed; do not infer this number from roster or HP.

Root4d24430 integrates the real phase0 heading choice for runtime227 rear.
The original phase0 geometric probe chooses the rear row only after abs(angle)
exceeds135 degrees. Front geometry keeps2E0/2E8 and1 MT draw; rear uses540/544
and0 draw. Genuine107E40 player/Give/collision/Take fixture and the root native
check pass; do not construct a fake last_hit_actor or test phase2 alone.
`sixth-counter-4d24430-dec06/integration-acceptance.json`.
Root main/CPU builds and all16774 R101 inputs/states match. Actual carrier
stamp9/runtime227 stays42HP through16715, then original sixth counter at16716
setsHP0, Gene19.16774 stops at25E600/state0202phase0. Keys0,3 unchanged cards,
27 matched waits/cleanup. Death, drop and key pickup have not completed.

The new shared checkpoint is
`shared-death-integration-dec06/integration-acceptance.json` (root aggregates
it before the public push). Five affected native tests and main/CPU builds pass;
1658 frozen authored files remain unchanged. One CPU executable independently
matches all16815 R101 raw/state pairs. Inventory changes0 ->1 exactly at16799,
Gene19, then16815 stops at117600. This is the still-playing sixth escape/counter,
not a new pickup animation; complete actor/item/resource release is unproven.
R10014702 shared Move records still match;17201 now binds original25ED00
row388/38C and stops on direct local death voice7:8, not a SEQ-origin request.
The same CPU matches4417 R102 raw/states with1259 bounded room observations:
original count0 ->1 at3628 and1 ->2 at4298/epoch2;4416 count2/door closed,
4417 partial20A7E0 has null room fields. All save copies stay unchanged and
13/27 sound waits match.207 actual Python unittest methods pass across the
seven related observation/replay/capture files; use actual log counts.

Clean main da0ea20 has a separate actual GPU checkpoint:
`main-multi-gpu-da0ea20-dec06/integration-acceptance.json` and
`longer-warmup-comparison.json`. Each plan matches14760 raw/states;793/921 real
Presents and13666/13538 omitted GPU ticks are independently audited. Identical
source/exe/tape/cards/media,128 additional tail Presents, actual warmup24/38 vs
152/166 before captures: all four selected raw world/composite planes are
byte-identical. Wood obstructs the actors; this is bounded tail submission
acceptance, not complete animation quality or full-route pixel equivalence.
Later B4/FX/rear code is not in that GPU EXE. GPU slot is now free.

Earlier b49c580 full436/default verification, third-counter14760 and offscreen
real-ISO D3D model component1.49s remain source pinned under
`shared-mirror-audio-b49c580-dec06`; they are superseded only within their scope.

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

- `r101_keycard`: player117600 resource lifetime across enemy unlink/retirement.
  Original117760/64 ->117790 skips every attacker read when timer56E=0;
  only timer nonzero plus original694 nonnull follows actor550.xyz. The real
  16815 witness is same registry handle811/published0/modelready1, actor0202
  step4; it is not proof of freed memory. Motion538/SEQ remains borrowed.
  Keep actor and resource lifetimes separate: original END clears camera/state
  but does not2A84A8/rebind the clip. Known-invalid resource cannot fall back
  to legacy stale attacker. Do not redo phase0/rank/HP/timer or resurrect actor.
  Candidate510df020 was NOT accepted: strict final replay matches16816 but
  fails16817 because services rebuild live b.grab_resource as null/PL00 after
  full retirement. Fix must validate actual still-bound captured motion against
  its mint-time resource/heap witness, not the fresh per-frame lender lookup.
  Final source/negative tests/replay are in progress. Source6 earlier16967/key1
  was before that final tightening and cannot stand in for final-source proof.
  Original3E3 item component bdd2ae5 is also pending root review; it uses mock
  award to test factory/531/collect/retry/mode3 only, not actual inventory.
- `ordinary_lifecycle`: shared death142/ed5/d5 is already root34e5ede/a43d2d9/
  fd28ff0. Its independent117600 review found END-grant and stale fallback
  issues above: `r101-117600-cross-review-dec06/REVIEW.json`. No production
  changes made during that review. It is available for further independent
  original-code audit after root assigns one. Optional3c416835 ITEM QA is not
  integrated; evidence KEY-LIFECYCLE-EVIDENCE.json proves3E3 handle875 drop
  16774/award16799,16800 mode1 still registered, not native free completion.
- `r100_zero_hp`: next actual R10017221 Take20A7E0, owns damage.c local retake
  eligibility/fixtures. Existing NATIVE_INPUT frontier diagnostics already
  contain receiver raw104/yaw plus both positions; reuse them, no new logger.
  Actual dynamic2DA038 angle0x3D19001A=.0373536 independently matches stored
  facing this time. behavior2000 enters original20AF18; finite timer<=0 profile
  may restore min(saved38,maxHP) and6F without probe/counter/MT. Preserve
  actual original facing checks and full draw/state order; do not generalize
  storedface equality or unknown positive timers. Candidate8084cb3 pending
  CPU proof, not integrated.
  Completed pending audio chain cd8be8d ->2536dc99 is based on root-equivalent
  finiteSEQe7 (rootc780607). It covers direct original25ED00 bank1/(424+8),
  independent from SEQ provenance, descriptor variation and pitch separately,
  actual MD0/MD1 selected8/9 components. Generic attached receipt now reports
  selected bank/program only for real returned voice; otherwise null. Actual
  sourceselected R10014722 shared Move observations reach17221; stamp19 picks9,
  stamp11 picks8. Prepared is distinct from recording submission and audibility.
  Root should cherry-pick only the two audio commits, not their FX/death peers.
  Its subsequent8084cb3 actual retake delivery also awaits root review;17221
  moves from stamp10 to stamp11 corpse0102/phase1/SEQ0208 at20A178 in the same
  frame. Do not relabel this as old0701 continued_fall or entire Take0MT.
- Dedicated God Hand chat `01a2331b-4639-7922-a8c9-1c0956a8a573`: source26EB20
  on R102 registered MD2/C20+C24/23A950 after finite local8:D and COREB4 sound.
  Owns move.c ground-pitch/23A950 region only. Shared death region and EMS/
  player resource work are separate. Sound stays r100. It also delivered
  bounded R102 room observation a73 (rootfe8), used by root's4417 two-defeat
  run. Original post-hit0d is root4ec1779, wall d919 roote49, reverse dc78 root90.
- Root: public milestone cut is compiled bc93, full baseline61 and GPUda0.
  Review pending audio/resource patches after push, keeping exact source scopes.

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
double-reset. Canonical CORE7C now has actual PCM owner evidence; the precise
274238-only boundary and three-way real-service proof remain unfinished.
Do not fake sound success or double-run the caller suffix.

## Last public and hardware checkpoints

Last public main is `ce4cf7b`; exact remote commit is
ce4cf7b098919503d34fb0b65d9fa61fc39f5179. Pending direct/resource patches
are not part of that public execution checkpoint. Push only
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

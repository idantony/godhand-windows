# God Hand — active native source-port checkpoint

Continue the independent Windows readable-source port, not an emulator wrapper
or gameplay remake. Goal remains active; keep proceeding until the user pauses.
No full R100 clear, R101 exit/second key or campaign completion is established.
Keep defeat, retirement, CPU packets, GPU Presents and audible sound distinct.

## Paths and operating rules

- W: `E:/godhand_windows/.work/worktrees/r200-entry-wave-checkpoint`.
  Preserve the older root checkout. V: `E:/godhand_windows/.work/verification`.
- Python: `E:/godhand_windows/.tools/python/Scripts/python.exe` (3.9).
- Hot inputs/tools/builds/cache/evidence remain on E. `G:/middle_thing` is cold
  HDD storage, never a routine search/build/read target.
- Two canonical build roots: `.work/builds/main`, `.work/builds/test-tools`;
  shared cache and OS-held writer locks. Freeze clean committed source atomically,
  await completion before build, never mutate a published snapshot.
- Test game processes use10% Windows session volume with readback; CPU/QA stays
  software-muted. Leave other programs and master volume alone.
- Development model ceiling gpt-6.1-sol; bounded mechanical work gpt-6-luna. No Fast.
- Tools/installations, multiagents, dedicated chat and milestone public pushes are
  authorized. No repeated permission. Use local rollback commits, public pushes
  only for coherent milestones; bilingual README.
- After each public push, review the overall code/critical path, actually apply
  useful workflow improvements, and estimate workload in chat only, not GitHub.
- Repo: https://github.com/idantony/godhand-windows . No game binaries/assets,
  private instruction/decompiler dumps, installed tools/cache or credentials.

## Current integrated milestone — ready for public push

Frozen source b79dd46872bdc802b8cb50dc9aeaf7c0c4b94f7f:
`V/transform-grab-integrated-dec07/source8`, native8-full.json:
439 actual tests /1300 steps PASS,20 optional unrequested,1708 authored files,
1385 native inputs.453 build programs reused /6 rebuilt; every selected test ran.
Main/CPU/waypoint builds succeed. Native report SHA256:
351ff27a9bc2931f88f49ed1af2f47f176f932605cf1426f824604d68e16453d.

CPU8 c91366eff10065edaf2e7185e8d922e359adae62960f8c2f3fa0df2bae83b09d
and the entire827-file compile-source map equal actually executed source7
1145506d6d6d8db3030d14756bfd458d4dd6601e. `cpu-equivalence8.json` verifies five
retained launches; no new run or launch relabelling. CPU7=8 and pilot7=8, but
main7 differs from main8. `build-identities8.json` and corrected
`milestone-fact-audit2.json` preserve the separate target comparisons.
Old native7-full.json remains438/439 failed (obsolete CORE5 fixture); a961/rootb79
fixes only that fixture. All439 then genuinely rerun and pass in native8-full.

Actual source7 launches (strict complete raw/state unless stated):
- `routes7-r100/results.json`:15001 shared Move observations, tick17500/frontier0,
  natural Gene defeat.13WAIT/no created card; not all raw/state equivalence.
- `r101-long-death7`:19200 exact, Gene0/key1, D6 and two B4 native submissions,
  Retry ready at19152, not confirmed.27WAIT/cards3/cleanup pass.
- `r101-core7-event7`:18831 exact, partial18832/2CBF78; new MD0 CORE7 prepared,
  CORE123 prepared, then CORE134 fails before voice update. New7 not submitted.
  Old exchanged227 CORE7 at13801 retains its original working dispatch.
- `r102-finish7-9199`:9199 exact; next9200/291D48. Full original220 constructor,
  ownMD0/TM3/330HP, correct flags0/1BC0 motion, Gene100/door closed.
- `r102-finish7-9240`:9240 exact; next9241/291D48. Real02000000/1CE8 motion.
  Both26WAIT/91Movie/cards3/cleanup. Original room live-count1->0 on birth,
  not2/6 and not room clear. Common16D4|00100000, timer3+finish1 MT draws,
  all behavior fields/hitareas/shadow/solids/factory return now checked.

CORE5 +28=0/flag8 is valid AFD0/member0 stereo24k/71689frames, not the old
51894-frame SPU placeholder. The actual374DF8/37BF10/373298 routing wins over
an analyst's `reverb_index` name. New24k decoder matches independent complete
PCM; member1/48k control is AFD18/19, CORE7 is AFD20/member2/225044frames.
Finite registered SEQ, CORE5/7 and long-death D6/B4 capture issued resource
witnesses. Test genuine same-address valid A->B replacement, not merely invalid
generation++. Invalid birth rejects before writes/MT; stale pending cannot renew.
Existing detached audio retains its separately verified independent playback.

## Separate actual GPU evidence and unresolved appearance

`V/transform-device-dec07/DELIVERY.json`: actual c6d11e5 source6 D3D build,
9199 exact input/state,646 scene+186 card Presents,26WAIT/cards3/cleanup,
9047/9048/9049 world+composite six captures,10% session readbacks, muted output.
Body gaps/dark triangles remain unresolved; no complete220 visual acceptance.

`V/transform-draw-observer-dec07/DELIVERY.json`: independent QA-only experiment,
508 successful renderer submissions, all six pixel hashes unchanged. Child490
submits226 draws with24C0; old parent418 still submits94 normal draws at9049.
Mask uses independent alpha inputs; TEST5000D/507FD and parent517FD use GEQUAL Z.
No per-pixel alpha/Z trace, no proof the zero child opacity explains the gaps.
Observer commits d02316d/ca0605f/7b982fd are NOT yet in this milestone. Last adds
native parser test (future default440). No GPU claims for rootsource8.

## Pending independent deliveries — integrate after this push

- Dedicated chat local01a2331b-4639-7922-a8c9-1c0956a8a573 (last cursor45):
  771979ee9c7e25c4e8367d1ecd785f9d02eefe38 repairs original full-u16 room
  exclusions / shared CORE0:9 environment and light preset1 (not room whitelists).
  7b5d099 owns EM0A stamp2 MD2 CORE58:0C environment00306528;8115d59 restores
  own220 212C08 phase0/1. Independent actual9199-tape passes40 new frames,
  moving330HP child; actual9240 tape reaches same parent418 drop stage7/31D000.
  New output stays under its actual worker source/receipt. Root integration and
  full regression still required. Dedicated chat now restores that actual drop.
- ordinary_lifecycle: minimal squash1098b317fbb52cd3aef30ecd03d0ece7be1551b3
  (basec1a5b64); typed EMA3 retirement reuses genuine EMS/pool/resource witness
  through mark/unlink/destructor/remove. Preserves unknown15EC/15C4 child stops.
  Worker source14/52e3bb9 passes3 focused/400steps. CPU f27c00fb88aa0d802ed50c603d9fe8be00447228dea5cbb9147111bcf61561d8
  actualRetry3 matches old19233 prefix, then room_epoch5/HP100/key0 and20500
  cap/frontier0/cleanup; original27WAIT plus13 new exit waits. Final handoff pending.
  Case `V/r101-long-death-b4-audit-dec07/`. Root has not integrated/reexecuted.
- r101_keycard: independently implementing CORE134 original grab-impact request
  at18832. Reuse known SPU35460/18000/5FC080FF and actual C1/source contract,
  expected program7/134, preserve old runtime227. No broad default-model OR.

Cross is native/XInput0x1000 -> original raw40 -> logical10000000.0x4000 is
Square. Preserve failed Retry1 wrong-input and Retry2 real312748/cleanup stops;
never turn a changed input into a claimed source fix.

## Reusable workflow / next steps

- `tools/summarize-cpu-frontier.py CASE --output FRESH.json` is read-only, handles
  absent/malformed records explicitly, summarizes source/request/native submission
  without inferring a stage from tick or claiming audible sound.10 root tests pass;
  real failed6/newCORE134/B4 cases exercised. See frontier-summary-*.json.
- Early strict freezer identity rejection bb4/roote89 passes27 root tool tests.
  Real incompatible snapshot A/B3.852s->0.0054s; valid path still authenticates
  every file. No measured full-project speedup claim.
- Build through build-project.py --jobs2, --archive-report FRESH and Windows
  --windows-report-dir FRESH --keep-executable. `--only` is single choice.
  Main receipt subdir `native`; CPU `startup-cpu-qa`; pilot `startup-waypoint-qa`.
- Verify-build-source binds snapshot/report/EXE/launch. CPU equivalence needs exact
  complete source maps and bytes, never a new launch identity for old evidence.
- Replayers use retained explicit pad intent, genuine29.97Hz window cadence and
  matching WAIT/Movie polls. Shared mutable linker EXE is rejected. Freeze before
  CPU draw planning; preserve card draws/padding and actual final Present.
- Next: finish docs/skill, public-history audit since c320866, normal fast-forward
  push, private post-push review. Then integrate environment/Retry/CORE134 with
  isolated focus tests and actual routes; observe natural later transform frames.
  New unknowns may expand remaining scope; do not inflate subjective completion.

Actual ELF SHA3192ce89412d028a428970d3fcf58a56514878810e7e0608f2684966b10a3b95.
REA7 unsupported for this ELF; standalone Ghidra works. Actual local bytes win.
Older checkpoint detail: [ceac history](resume-history-through-ceac10a.md), then
[c7 history](resume-history-through-c7f1ea6.md). Sync only changed skill files
from last installed ceac10a using scripts/sync-skill-from-git.py; preserve the
independently maintained installed godhand-case.md and validate quick_validate.

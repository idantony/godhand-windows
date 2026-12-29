# God Hand Windows source port

## User requirements

- Keep development and integration in the current conversation. Leave the dedicated chat idle. Use one source worktree. Parallel verification jobs may read the same frozen revision.
- Start automated game tests muted, including windows on a private desktop. Pass `--muted` or set `GODHAND_TEST_MUTED=1` only on a verified zero-argument Windows test build. Confirm the final mute flag. Keep `GODHAND_TEST_VOLUME_PERCENT=10` on the test process and verify gain readback when a hardware session exists. Preserve the normal manual launch, other applications and the endpoint master volume. Reserve audible testing for an explicit request.
- Port the existing PS2 game; preserve the original gameplay and assets.
- Follow the OpenGOAL style of recovering readable source and replacing platform dependencies with native implementations.
- Do not substitute a packaged PS2 emulator or a generic instruction-translated runtime for the requested source port.
- Useful source, reference inputs, installed portable tools, evidence and project documentation belong in `E:\godhand_windows`.
- Keep active snapshots, builds, caches, fixtures and replays in `E:\godhand_windows\.work`. Ghidra project files live in the hidden `E:\godhand_windows\ghidra-work` directory.
- Use `python -B tools/build-project.py` for the shared build. Keep the program in canonical `.work/builds/main`, tests and inspection tools in `.work/builds/test-tools`, and share `.work/cache` across them. Focused native checks use `--scratch E:/godhand_windows/.work/builds/test-tools` and the shared object cache. Retain experiment receipts separately and update these build roots for repeated checks.
- Full and focused native test builds using the same scratch root wait for its OS-held writer lock. Use the shared test root for milestone runs too. Put each run's `--archive-report` in its private verification directory. Frozen source snapshots can use the same test build root.
- Windows builds using the same target directory also wait for its OS-held writer lock. The next build starts after the preceding writer exits. Keep the lock container in place.
- Freeze a clean committed worktree with `tools/freeze-source.py --clean-git-head --destination PATH`. Its receipt includes the commit, tree and verified authored files. For a deliberate combination of different revisions or uncommitted changes, derive from a known snapshot with `--base-snapshot` and explicit overlays. Both modes borrow the tools and private reference directories.
- For native verification evidence, pass `tools/build-native.py --archive-report FRESH_CASE_PATH.json`; the builder preserves its terminal report before another focused/full run replaces the fixed report. Keep one writer per build target and copy any required individual logs before releasing that target.
- For milestone builds, pass `--windows-report-dir FRESH_CASE_DIR` to `tools/build-project.py`. Each Windows target writes its own console logs, build report and executable hash there. Match the executable under test to the receipt for that link.
- Treat `G:\middle_thing\godhand_windows` as cold HDD storage. Use E paths for routine searches, tools and worker jobs. When a specific archived file is needed, copy that file to E once, check its hash when available and use the local copy. Apply this rule to resumed tasks and older snapshots whose instructions predate the storage change.
- The user has authorized installing needed tools. Do not ask again for routine tool installation or reversible implementation work.
- Public GitHub repository: `https://github.com/idantony/godhand-windows`. Keep local commits for rollback; push only meaningful execution/integration milestones, not every small module. Exclude original game data, raw instruction/decompiler dumps, dependencies and caches. Publish curated progress separately from private analysis.
- After each meaningful GitHub push, review the overall execution frontier, remaining blockers and critical path; adjust the next work and verification schedule when evidence warrants it. Keep this review short and actionable. Local commits retain rollback points; formal overall reviews use the GitHub push milestone, following the user's latest clarification.
- After milestone pushes, give the user a rough workload-completion estimate and remaining largest items in chat only. Do not publish that subjective percentage to GitHub or confuse it with upstream matching coverage.
- During long work, check progress periodically between replay batches. Compare the last working input, actual gameplay changes, failure causes, elapsed time and repeated I/O. When two failures share a cause, inspect the whole original invocation and its consumers together. Implement and measure an improvement where useful. Keep independent work running and reserve the full project review for milestone pushes.
- Maintain the reusable `skill/ps2-source-port` throughout the work. Preserve a resumable project state there; label unverified techniques and never generalize God Hand-specific facts into all PS2 games.
- Development agents: use at most `gpt-6.1-sol`; use `gpt-6-luna` for mechanical bounded work. Do not enable Codex Fast.
- When the same reproducible problem occurs a second time, prioritize a small reusable diagnostic, check or repair tool before a third manual repetition. Use it on the real case and add a regression for the failure. Keep tool work tied to the native execution path.
- For a new runtime type entering shared Move code, audit the complete helper and one direct-callee layer for legacy actor-wrapper reads and original branch order before admission. Exercise genuine active camera/scene dependencies and real manager/model/registry retirement; a missing-dependency stop or manually changed publication flag does not cover the complete invocation.
- Extend GPU replay caps while preserving an already validated drawing resumption point with `plan-draw-skip.py --retain-draw-intervals`. CPU gameplay-state coverage alone does not prove framebuffer-feedback history. Keep failed schedules and compare the same EXE/CPU reference first; retain all renderer certificates.
- Use the recorded CPU frontier and device actor summary tools for repeated evidence review. Their summaries do not replace source identity, pixel inspection or actual gameplay acceptance.

## Ground truth and dependencies

- Actual input is `God Hand (USA)(Uncensor Patch v1.0).iso`, boot ID SLUS-21503, NTSC-U 1.00.
- The supplied patched ELF is not byte-identical to the upstream retail target, including its loaded image. The local hash and bytes in `analysis/disc-baseline.json` are ground truth.
- `vendor/god-hand-decomp` is pinned at `eaae18d0dfab1f9a0df276ae5ca1581ad326faf3`. Preserve its working tree and license. Its matching report is not our native-port progress.
- All 81 disc overlays match the hashes committed in the upstream manifest. This is not proof that the entire ISO or boot ELF matches retail.
- Standalone Ghidra with EmotionEngine Reloaded analyzes the PS2 ELF. REA 7.0.0 on Windows reports `target_format_unsupported` for the actual boot ELF even with a healthy Ghidra 12.2 provider. Preserve the ELF's detected format when selecting tools.

## Verification

- `python tools/build-native.py` builds and runs native C module tests, writing `analysis/native-verification.json` and build outputs under `.work` by default.
- `python -B tools/verify_rng.py` compares two recovered RNG functions with a restricted, development-only model of the actual MIPS routines. This is not PS2 hardware validation and is never shipped as game runtime.
- Numerical adaptations must preserve defined 32-bit wrap and relevant PS2 floating-point behavior. Do not assume Windows default float conversion matches EE.
- Original assets are read-only. Avoid bulk extraction, duplicated ISOs and all destructive cleanup. Archive only verified task-generated intermediates that have left the active workflow.
- Report separately: readable source recovered, native modules built, modeled differential checks, and actual gameplay tested. Only mark playable after a real original-game scene has been observed and verified.

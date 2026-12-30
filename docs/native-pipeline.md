# Overlap native test links with serial execution

Use `--pipeline-native-tests` for a full, non-device verification. Choose a new
archive path for each run. The example uses the existing shared test root.

```powershell
python -B tools/build-project.py --only native-tests --jobs 3 --test-jobs 2 `
  --keep-going --private-independent-tests --pipeline-native-tests `
  --archive-report E:/godhand_windows/.work/verification/native-pipeline-01.json
```

`tools/build-native.py` accepts the same option directly. Keep the established
`--scratch` path for that entry point. The full suite uses 2–4 compiler
jobs, `--keep-going`, `--private-independent-tests` and `--archive-report`.
Focused runs use `--focus` with `--keep-going`, `--archive-report` and one
test worker. Omit `--private-independent-tests` for that mode. Executable
reuse remains a separate opt-in.

## Share a compiled module with the Windows build

A test may still be running when the Windows build needs the same object.
On a focused run, opt in to early publication with a fresh report path.

```powershell
python -B tools/build-project.py --only native-tests --jobs 3 --test-jobs 1 `
  --focus game-enemy-motion --focus game-enemy-first-damage `
  --keep-going --pipeline-native-tests --publish-modules-after-link `
  --archive-report E:/godhand_windows/.work/verification/focused-01.json
```

After the first verified test executable, the builder rechecks source and
toolchain identity and compares each newly compiled production object with
its recorded digest. It publishes those objects atomically in the shared
cache. Test code and recording adapters stay private. A cache error can
leave a verified subset available without issuing a readiness signal.

A parallel launcher can wait for `module_cache_ready.status` to equal
`ready` in this run's report before starting the main build on the same
source snapshot. Different flags, including QA instrumentation, still
produce different cache keys. If the signal is absent, wait for normal
build completion. Use the final report status and individual test results
for acceptance. The readiness event always records `tests_passed: false`
because it certifies only the object cache.

## Execution order and evidence

1. The builder holds the usual OS writer lock through module preparation,
   transport variants, base links, the core DLL, ABI check and base tests.
2. Up to `--jobs` workers link the extra tests. One additional process at a
   time runs eligible serial tests in manifest order. Each waits for its own
   link or verified reuse. The builder checks the target, source identity and
   current-build record, then rechecks the executable immediately before use.
   Fresh links clear their own previous test executable before invoking the
   compiler. Unknown dependencies or duplicate targets fail the run.
3. Ordinary test failures retain their raw output and allow later tests to
   run. Link errors and unexpected exceptions stop scheduling, cancel queued
   work and join active workers before the final failure report. A failed
   run cannot publish a passing result.
4. After all links and serial tests have finished, the existing source,
   toolchain, cache and artifact checks run under the lock. The reviewed
   independent tests use the existing verified temporary copies after lock
   release. Only that stage uses `--test-jobs`.

When adding a test that consumes another generated file, review its dependency
before enabling overlap. The current serial extra tests consume their own
executable and the existing ISO, ELF or scratch arguments. Tests using
shared devices or new generated dependencies need an explicit ordering rule.

## Compare runs

Use the same frozen source, compiler, cache options and job counts. Compare
`timing.lock_held_seconds`, `timing.elapsed_without_lock_wait_seconds` and
`timing.private_test_wall_seconds`. The additional `timing.pipeline_seconds`
measures overlapping links and serial extra tests. Summed process durations
can exceed wall time. Check `test_execution_policy.pipeline_native_tests`,
the executed and skipped case sets, reuse counts and archived output bindings.
The report records steps in completion order, so compare cases by name.

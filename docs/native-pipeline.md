# Overlap native test links with serial execution

Use `--pipeline-native-tests` for a full, non-device verification. Choose a new
archive path for each run. The example uses the existing shared test root.

```powershell
python -B tools/build-project.py --only native-tests --jobs 3 --test-jobs 2 `
  --keep-going --private-independent-tests --pipeline-native-tests `
  --archive-report E:/godhand_windows/.work/verification/native-pipeline-01.json
```

`tools/build-native.py` accepts the same option directly. Keep the established
`--scratch` path for that entry point. The switch requires 2–4 compiler jobs,
`--keep-going`, `--private-independent-tests` and `--archive-report`. Focused
runs, build-only runs, hardware audio, movie codecs and external WAV inputs
are excluded. Executable reuse remains a separate opt-in.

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

# R100 complete PAD prefix preflight

`plan-r100-prefix.py` is a read-only CLI/API. It imports the existing R100 tape
validator and pad-state comparator; it never builds or starts a process. It is
for absent-card original R100 `--pad-tape` captures, including the private
`run-observed.py` launch/verification format. Raw-tick R200 replay uses the
separate `replay-startup-cpu-case.py --through-last-complete` path.

```powershell
$plan = python -B tools/plan-r100-prefix.py --reference $stateReference --tape $candidateTape --cap $cap --legacy-driver $driver | ConvertFrom-Json
if ($LASTEXITCODE -ne 0) { throw 'R100 prefix preflight failed' }
python -B $driver --reference $launchReference --state-reference $stateReference --tape $candidateTape --through-tick $plan.through_tick --cap $cap --destination $newDestination --receipt $receipt --observe $observeStart $observeEnd --trace-native-state --quiet-input-trace
```

Run preflight before creating the destination or launching the private driver.
`--requested-through-tick N` additionally rejects a previously hand-entered
boundary unless it equals the computed boundary. `--observed-case DIR` compares
an existing capture offline; its result is evidence only and does not certify
that capture as a reference. `--output NEW.json` uses exclusive creation.

Python drivers can load this file with `importlib.util.spec_from_file_location`
and call `plan_prefix(state_reference, tape=candidate_tape, cap=cap,
legacy_driver=driver_path)`, assigning `result['through_tick']` before launch.
The API raises on failure. No import or API call launches a process.

Selection requires the same full tape SHA256, a successful process/input
verification, matching verification/stdout terminal and last PAD sample,
continuous native tick and PAD Move sequences, native completed-state witnesses,
and observed physical controls matching the first tape row for each Move.
The C++ consumer samples by Move; CSV ticks must not be substituted for replay
ticks. A phase-one failed tick is excluded. A phase-zero cap tick is eligible
only if it actually has a complete PAD sample. A cap bounds selection without
inventing a sample for an unobserved tick.

Hash-bearing verification must match the measured stderr SHA256. Old private
captures have no original stderr hash, so they require the exact pinned legacy
driver file and are explicitly labelled
`legacy-driver-crosschecked-no-original-trace-hash`. Structural and independent
terminal/last-sample checks cannot prove those old bytes were never edited.
Newly measured trace/JSON hashes are emitted for the selected evidence; they do
not retroactively create an original certificate. Missing/failed verification,
truncation, duplicate samples/JSON keys, gaps and wrong tapes are rejected.

The tool reads trace data twice (existing PAD parser, then streaming hash/native
validation), retaining PAD samples rather than the full native trace. It reads
no ISO, EXE or ffmpeg binary. It does not replace the runner's input identity,
receipt or full replay checks, nor establish gameplay success.

Focused tests: `python -B tests/tools/test_plan_r100_prefix.py`.

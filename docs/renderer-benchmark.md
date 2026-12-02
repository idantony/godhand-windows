# Asset-free paired renderer microbenchmark

`tools/benchmark-model-renderer.py` compares two source trees without ISO files,
original assets, gameplay, audio or a window. Run it when the GPU is free:

```powershell
python -B tools/benchmark-model-renderer.py `
  --baseline-source C:/work/baseline --candidate-source C:/work/candidate `
  --compiler C:/tools/zig/zig.exe --sdk-lib C:/tools/windows-sdk/um/x64 `
  --destination C:/results/renderer-pairs --pairs 100 --warmup 10 --triangles 100
```

The compiler argument is Zig. The SDK directory supplies the Windows D3D11,
DXGI and D3DCompiler import libraries. These are caller-selected paths, not
required install locations. `--adapter-index` defaults to0. `--timeout` bounds
compilation and the owned benchmark process. No desktop/input APIs are used.

The deterministic512x448 sparse fixture admits1..100 triangles with alternating
winding. Every pair compares the complete original/candidate RGBA and Z.
Variant execution order alternates. Warmup pairs are checked but excluded from
timing. The harness is compiled once with renamed baseline functions and the
candidate implementation; API header closure and private renderer layout must
agree. Different layout needs an updated harness rather than unsafe casting.
Both source closures and every raw pair are recorded and checked for changes.

The report separates CPU-side clear/draw/readback wall time from a disjoint-
checked D3D11 timestamp interval around clear/draw. The latter excludes readback
but can include submission idle gaps; it is not pure GPU busy time. Paired mean,
median, standard error and improved-pair count are retained. System load is not
isolated. This fixture cannot prove actual game FPS, normal-frame pixel parity,
or performance of untested shader paths. A real identical-input device replay
with representative captures is still required.

For short existing R100 device comparisons, the CPU replay runner accepts
`--tick-cap` and records the original limits before bounding them, preserving
the original physical tape. `--window-cadence` requires the actual30000/1001
rate,tick count and elapsed observation. The device runner's `--stage-timing` enables the
existing aggregate stage observer and records the environment in its receipt.

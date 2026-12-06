# Bounded structured-upload cache: short R100 measurement

On one 2,200-tick R100 New Game recording, bounded D3D11 upload reuse reduced
mean loop wall time by **3.3–4.8%** against two baseline runs. This short route
still exceeded the 33.367ms budget for 29.97Hz. These results establish neither
whole-game performance nor a GPU execution-time improvement.

本次仅测同一条 2,200 步 R100 短录带，帧循环平均耗时改善 **3.3–4.8%**，仍未达到
29.97Hz；不能将结果扩大到全游戏。

## Measurement

All runs used NVIDIA hardware `10DE:2702`, the same input/media schedules and
absent-card start, with hidden, muted windows and verified 10% process volume.
The table covers the same 1,701 main-loop iterations in R100/game-state4.
The first controllable player update occurred at tick 1,726.

| Mean milliseconds per loop | Baseline1 | Baseline2 | Final cache |
| --- | ---: | ---: | ---: |
| Complete loop wall time | 56.508 | 55.639 | 53.806 |
| Main-thread kernel + user CPU | 41.079 | 40.197 | 33.583 |
| `world_submit` wall time | 28.651 | 28.117 | 24.363 |
| Final `world_readback` wall time | 4.447 | 4.316 | 6.396 |

`world_submit` includes intermediate effect readbacks. CPU-side wall times can
include driver stalls; `gpu_ms` remains null. Some submission savings moved to
readback waiting. The two baseline values describe observed variation, not a
statistical confidence interval or system-load isolation.

## Change and correctness

The measured hotspot created a structured buffer and SRV for every upload.
The final renderer keeps 64 ordered pairs of DEFAULT buffers/SRVs, bounded to
5,592,064 payload bytes (under 5.34MiB), and updates each draw's original payload.
The shader, draw order, effects and numerical profile remain unchanged.
[D3D11's UpdateSubresource contract](https://learn.microsoft.com/en-us/windows/win32/api/d3d11/nf-d3d11-id3d11devicecontext-updatesubresource)
preserves queued use through command-buffer copies when the resource is busy.

Capacity-sized SRVs are safe here because the unchanged shader reads indices
only in `[0,n)`, triangle boxes in `[n,n+(n/3)*4)` when `n>3`, and vertices
through indices already validated `<count`. It has no resource-dimension query.
Every reachable element is uploaded before dispatch. The model fixture checks
changing payload sizes through 1,024 vertices, queued reuse across the 64-slot
wrap, and atomic rejection of an index into a previous larger payload.

Final frozen source `fbd7ce4` passed `model-qa`, including its independent
full 512×448 RGBA+Z raster oracle. The shared R100 verifier and exact comparisons
matched all 2,200 native input/state records and 453 player-update records.
Captured scenes 2,000–2,011 matched byte for byte in both world and final composite
(24 image planes). Pixel equality is established at those captured scenes.
All runs retained 2,465,072 model draw calls, 1,373,238 dispatches and 2,050 scene
presentations. No draws or effects were omitted to obtain the timing result.

## Evidence identity

The measured baseline is diagnostic-only `810b1df`, based on `c1ad4d7`; the final
code is `fbd7ce4df2017e5c00cec0f0c00c6f872cffb115`. Both use opt-in stage and
model submission timing. Local evidence remains in
`.work/verification/r100-render-submit-perf-dec06/`; raw traces and game data
remain private. The final executable SHA256 is
`a92a3ffb960488174bd07cee8410d84d649ad3b96c297c38029b2f3f5bd976ba`.

| Private evidence file | SHA256 |
| --- | --- |
| `final-device-build/startup-qa/receipt.json` | `25b0a2be4dba756ae7b2d89eb0a919e23a7182a9e3e160c587a9d4b7ff07f165` |
| `baseline-stage-timing.json` | `739433933cd4fa7a601d63459ab5fd3930862f47a3f112760680f9692cde7a4a` |
| `baseline-repeat-stage-timing.json` | `7947a8d788d315701b02eed5ddfa419e54180ec94aa3cae289b94f3f2c79e743` |
| `final-stage-timing.json` | `3af36bc18a998928938a68666d0135a5aeee156049ca612feb6ce5dc9ecdcc7c` |
| `final-device-comparison.json` | `a699106e66949f6742ada4a5baaf6442926f260250b0108b1bc8a680e16c7ab0` |

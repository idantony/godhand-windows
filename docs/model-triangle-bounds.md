# Skip uncovered triangle payloads

The model renderer dispatch covers the complete packet's raster box. Multi-
triangle packets can contain many triangles that cannot cover a given pixel.
The host now appends inclusive fixed4 min/max bounds for each triangle after the
unchanged index prefix. The shader checks these small bounds before fetching
full vertices or calculating wide edge products. Single-triangle packets retain
their original index upload. No dispatch, draw order, shader interpolation,
texture filtering, coverage boundary, depth, blend or quality setting changes.

All original state/index/referenced-vertex checks run first, including for
clipped data. Bounds use only the same normalized signed integer XY values;
equal boundaries are admitted to the original exact edge tests. The existing
4096-index input limit bounds the expanded index storage to9555 words for the
largest valid triangle list. Unreferenced carry vertices are not consumed.

`tests/platform/test_model_renderer_sparse_batch.cpp` compares a sparse100-
triangle packet with100 isolated original triangles, alternating winding, and
checks full512x448 RGBA+Z and known interior pixels. Optional output contains
raw RGBA followed by uint32 Z; an optional `many` argument measures isolated
draws. Timings are CPU wall for draw plus readback, not actual game FPS.
The existing model-qa target also verifies real R100 TM3 input against its
analytic raster oracle, real R101 flat quads, filtering, clipping, depth,
provoking color, surface import and atomic rejection behavior.

On the measured Windows host, a private same-process original/candidate test
verified110 paired full RGBA+Z results. After10 warmup pairs,100 alternating
pairs measured D3D11 timestamp/disjoint intervals around clear+draw:1.571ms
original,0.308ms candidate,94 pairs improved. The interval excludes readback but
can include submission idle gaps; it is not GPU busy time. CPU wall results
remained noisy. This verifies this synthetic sparse workload, not a speedup of
the ordinary game route. Ordinary frames were not pixel-captured in that run;
actual-route FPS and full-frame pixel parity still require a subsequent replay.

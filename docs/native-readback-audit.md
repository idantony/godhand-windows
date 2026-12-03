# Bounded model readback diagnostics

Set `GODHAND_TRACE_MODEL_READBACK=1` before launching an explicitly authorized test process. Default ordinary Windows runs do not emit these diagnostics or allocate diagnostic snapshots. The current investigation records completed host ticks537..567 and1917..1947 inclusive, using the caller's real scene serial. No tick, source image, input or GPU work is fabricated.

`NATIVE_MODEL_READBACK_AUDIT` records actual surface dimensions/bytes, caller/pass context, conservative color/depth write generations and FNV-1a64 fingerprints of full copied bytes. Fingerprints are diagnostic summaries, not cryptographic identity proofs. `exact_same_frame_*_repeat` additionally requires full byte comparison, same frame and no intervening possible write. Draw Dispatch advances both planes conservatively even when masks or coverage might leave bytes unchanged. Clear and complete replacement advance the affected planes. Texture uploads do not advance scene planes. The observation never skips Map or copying output to the caller.

`NATIVE_MODEL_READBACK_COPY` additionally reports whether the renderer-owned staging plane already represents its current write generation. Reusing that staging content skips only redundant GPU CopyResource. Each read still validates ownership/arguments, maps the staging resource and copies the complete requested plane into the caller's buffer. No caller memory is retained. Color/depth validity is independent; successful Map marks a plane complete. Every possible target mutation invalidates it via generation advancement. There is no room/actor/effect whitelist or fallback.

The portable `tests/test-model-readback-audit.cpp` checks gating, exact equality, caller mutation, frame/write invalidation and independent staging-plane validity without a device. `tests/platform/test_model_renderer_color.cpp` additionally checks actual GPU results across repeated reads, distinct/modified caller buffers, rendering, complete replacement and begin/clear. Device tests need an explicitly available GPU; they create no game/window/audio.

Performance counters are CPU-side wall intervals, not GPU timestamps. Effect readback is nested in world-submit and ordered readback in UI-flush. Enable audit hashing only for proof; compare ordinary timings with it disabled, alongside actual state/input parity and real backbuffer bytes. One pair of timings is not a stable speedup claim.


The portable test is registered as `model-readback-audit` in the existing full
native manifest and can be run alone with
`python -B tools/build-native.py --focus model-readback-audit --scratch PRIVATE_SCRATCH --archive-report FRESH.json`.
It requires no device or game resources. The offscreen color/depth fixture seeds
old cached depth, replaces it with a different full-surface pattern, performs a
color-only read, then verifies every depth pixel before any subsequent begin or
clear. A missing replacement-depth invalidation must fail this check.

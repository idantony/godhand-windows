# Opt-in QA warp provenance

Use `tools/replay-startup-device-case.py --warp-trace-scenes 17787:17801` with the existing replay arguments. The endpoints are inclusive decimal scene serials. The runner records the requested range in `launch.json` and passes it to the QA child. Only the startup QA build records the warp calls.

For each validated warp invocation in the range, `QA_WARP_SOURCE` records consumer tick/scene, effect queue index, slot/serial/original PC, ordered-UI flag and zero-based rank in the complete sorted OT (`ot_known` must be true). Source is either `previous-composite-display-base0` with the queued composite scene or MC serial and build tick, or `current-world-capture-3c00` with current scene/tick. Source scene0 on an MC surface is deliberately not a world-scene claim. `source_fnv1a64` and bytes describe the source CPU buffer before the existing display-base0 alias copy; this noncryptographic diagnostic identity is not SHA256 and does not prove pixel equivalence. No extra GPU readback occurs.

The adjacent existing `QA_WARP_BOUNDS` line with stage `source_trace` carries identical slot/serial/PC and exact screen XY (12.4), STQ float bit patterns, Z,RGBA,TEX0,TEX1,CLAMP,TEST,ALPHA,ZBUF. Match by tick/scene plus ordered occurrence, slot/serial/PC. No projected UV is guessed from Q: retain exact original STQ for later sampler calculation.

Reproduce the R103 close-combat recording with its original 17,951 inputs, measured movie reads, sound waits and draw window. Keep the five original capture serials. The bounded range `17460:17801` covers the three final captures and their immediately preceding scenes. Compare each world and composite plane with the earlier run using its SHA-256.

On build `77e9981` the five captured world/composite pairs matched the earlier ten image planes byte for byte. Scenes 17,790 and 17,801 each sampled the previous composite and then twice sampled the current world. The reported source frames were 17,789 and 17,800. Assessing the intended visual effect still requires an original reference.

For these packets the original display texture uses a 512×512 coordinate domain and the intermediate texture uses 256×256. At output pixel (470, 240) of scene 17,790, the recorded coordinates project to source y positions of approximately 241 and 121 respectively. This accounts for the vertical displacement a HUD element can undergo during the effect. The frame parity and copy timing still need a same-view PS2 comparison.

Run `tools/build-project.py --only native-tests --focus qa-warp-trace` for the range and buffer-identity fixture.

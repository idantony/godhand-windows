# Sparse device captures

Measured QA replay can capture a strictly increasing list of exact published scene serials in one run:

```
python -B tools/replay-startup-device-case.py [existing measured replay arguments] --capture-scenes 6200 9300 12468
```

Use the existing verified CPU controller reference, matching CPU/device source receipts and `--match-movie-polls`. Scene serials are not controller ticks. At most120 positive uint64 targets may be provided; duplicate, decreasing, empty, mixed frame/count, out-of-reference or ambiguous offset plans fail. Input is not silently sorted. Legacy `--capture-frame N --capture-count K` and all old receipt/export formats remain supported.

The runner forwards `--qa-capture-scenes 6200,9300,12468` only to the QA raw-load executable. This is mutually exclusive with native capture-frame/count and scripted gameplay probes. No normal player option or behavior changes. A target must be prepared at its exact publication: missed targets fail rather than capture a later frame. Missing targets at the tick cap fail. A pending terminal scene is actually presented even when it was not a selected capture; this does not create an extra output image. If experimental draw skipping is combined, all requested targets must be in the actually resumed tail; requested omitted/prefix frames are rejected before launching. Sparse capture alone does not skip rendering or alter simulated updates.

Each selected scene retains the original pre-UI world and composite512x448 RGBA outputs, read-before-Present evidence, actual successful Present marker and SHA256. First filenames remain screen.rgba / screen.rgba.world.rgba; subsequent targets use screen.scene-SERIAL.rgba and its world file. No files are written for intervening unselected frames. A three-target run writes six raw files; each raw plane is917504bytes, so the total is5505024bytes.

New receipts record the exact `capture_scenes` list and require actual captured_presentations to equal it. The exporter validates this plan, the trace SHA256, full world/dimension/read-before-actual-Present protocol, and requested image SHA256. Tail exports additionally recheck actual resumed Present associations, including independent native nonpublication proofs; no unpresented scene is invented. Export individual composite/world scenes using existing `--scene SERIAL --layer composite|world`.

The portable C++ plan test checks strict parsing, overflow, transactional rejection, exact due/missed behavior and120-target bounds without GPU. Python replay/export tests cover forwarding, exact scene matching, ambiguity, omissions, plan tampering, missing actual presentation despite rehashed trace, and changed pixels. A freshly built startup-qa is still required before real sparse D3D acceptance; compilation and synthetic fixtures alone are not a device capture result.

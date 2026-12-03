# Single-scene world submission evidence

In `startup-qa` only, set `GODHAND_QA_WORLD_DRAW_SCENE` to one unsigned decimal
scene serial. Absent, malformed and out-of-range values record nothing. The
ordinary build has no reader or tracing calls. The setting does not select input,
skip draws, capture pixels, change materials or add GPU readbacks.

`QA_WORLD_DRAW` is emitted **after a successful existing actor, static or shadow
triangle submission**, in the actual sorted world-prefix traversal and packet
order. `world_rank`, group and packet refer to that traversal, not a new sort.
An accepted call with `indices:0` is retained as a no-op record, has no bounds,
and must not be counted as an actual GPU geometry draw.
The identity is explicitly a static object handle, an actor model's first-node
handle, or unavailable for shadow; a first-node handle is not an enemy identity.
All references are borrowed only during the same draw call. No host pointer is
retained or printed. Decoded material fields identify the actual cache entry and
format, not an inferred asset filename. `display-base0-1x1-texel` is the existing
one-texel service, not a full prior-scene texture.

`referenced_xy_bounds_fixed4` is the enclosing box of indexed packed-low16 XY,
minus the actual GS offsets, in sixteenths of a native pixel. Unreferenced carry
vertices do not contribute. It is not alpha/depth/clip coverage or proof that a
draw contributes to a pixel. A successful submission is not GPU completion or
presentation. Match existing presentation and capture evidence independently.

`QA_WORLD_EFFECT` records a successful world-prefix effect service and original
PC/source/destination. It does not claim one service equals one GPU draw, and
does not invent bounds for it. Use the separate `GODHAND_QA_WARP_TRACE_SCENES`
source/packet evidence for supported warp services. Deferred ordered UI effects
are outside this world-prefix trace. These distinctions must remain visible
when interpreting an empty trace or identifying candidate draws.

Use an already verified physical input tape and copied card, first with this
setting absent and then with it set. Compare states, actual capture hashes and
presentation counts before attributing a visual artifact. A bounds intersection
only narrows candidates; definitive first-pixel contribution requires separate
bounded framebuffer evidence.

The device-free check is `tools/build-native.py --focus qa-world-draw-trace`.

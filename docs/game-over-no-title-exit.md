# Actual Game Over No exit binding

The original physical R101 tape selects No on the second Game Over menu.
A read-only observer records selection1->0 at10697, confirmation of0 at10764,
and the No transition at10795. Retry's callback exists but is not called on
that branch. The earlier selection1 confirmation and successful same-room
reload remain independently recorded.

The cockpit now dispatches No through its own host callback. The ordinary
Save+14/04000000-clear path calls the existing RoomJmpTbl pose helper for
room20/point0, publishes the original pending-room tail, sets canonical Main5,
sets flags598 bit40 and clears the game-over flag8. It never sets Retry's
04000000 checkpoint flag. The special Save+14 arm stays a strict2BE998 boundary.

Actual original1412CC..1413B4 supports this path. The existing Main5 scene-exit
services perform scenario/object/child retirement, sound exit readiness and
pool/resource cleanup. On room20 the original exit sets work flag8000. At
original30AF88/30AF9C the outer loop must call30B420. This host has no30B420
implementation, so it now reports that exact frontier before another Main5
iteration can repeat cleanup on released owners. It does not claim a title
screen or call Retry to hide the missing restart.

Silent CPU reaches10801/30B420 on the unchanged tape, after matching10794
inputs and10170 gameplay/RNG states from625. All26 prior sound waits match;
the No exit adds one real ready poll with zero SE nodes. ISO stays open and
all three card files keep their hashes. At the frontier the room module,
player, pools and scene AT are released; the room-pack allocation, common
assets, two loaded core bundles and cockpit host remain owned. No new title
owner exists. The QA-only boundary record preserves these exact observations.

Native `game-cockpit-frame` drives a second real menu to No and exercises its
missing callback, paused callback and successful retry without invoking Retry
or increasing Continue count. Scene-exit hardware tests were not run in this
CPU-only task; their existing service path is covered by the actual CPU route.

No matching30B420 C was found in the local MIT0e4ab641/eaae18d source trees or
in the current host. Private local ELF ranges and all receipts remain under
`.work/verification/r101-long-recover-dec03` and are excluded from Git.

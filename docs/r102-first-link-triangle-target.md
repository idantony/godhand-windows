# Shared first-link Triangle target scan

The retained R102 `child-tri14` run stops at tick9711/123BA8 with
Gene100HP, ordinary combo state0B/phase1, SEQ50 and buffered Triangle3.
Physical XInput32768 maps to Triangle; the recorded mapped held/pressed bits
are16. The combo timer has expired5E0 before mode-one input reaches the scan.

The local user ELF at SHA256
`3192ce89412d028a428970d3fcf58a56514878810e7e0608f2684966b10a3b95`
tests5E0 at123BA8 and calls291010 at123BE8 with range2.5/coneπ/2.
That original path has no room-number eligibility test. Remove the native
room whitelist at this call; retain the existing auxiliary/buffer/SEQ gates.
The shared scan still validates live enemy-manager membership, registered
handle, target virtual, finite position/height, distance, facing and scene LOS.
Close action and ordinary Triangle continuation keep their existing rules;
unrecovered input and target branches retain their precise frontiers.

The focused Square/Triangle test exercises registered cEm targets through
the actual scan and continuation across R100/R102/R104/R105, ordinary
neutral-stick Triangle, directional close action14, missing SEQ10,
unsupported buffer624, absent target bindings and an unsupported virtual.
Four floating-point rounding modes preserve the caller environment and MT.
Existing player-target and idle-target focused tests also pass. This is
component verification; the route has not been relaunched by this change.

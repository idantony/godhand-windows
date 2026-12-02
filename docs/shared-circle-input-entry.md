# Shared existing Circle input entry

A silent R101 CPU replay reaches `10D3A8 ->123938(player,1)` with SEQ50,
a fresh Circle buffer3, no stick direction, flags20, combo set0/slot1,
no target640 and known-empty auxiliary bindings. The narrow Square adapter
rejected this at123AE0 even though the idle adapter already selected the
original ordinary Circle combo in every room. An empty Take is unrelated.

The common leaf now serves both callers. It retains the idle adapter's
forward set2, back set5 and special8000 state0C/variant2 selection. The
interruptible caller uses the existing original12C000 exhaustion rule:
only the same set with slot at least its signed saved maximum can decline
selection, and only when SEQ20 is absent. Other sets do not read ComboMax.
A missing or short save needed for that read remains a native argument error.

This is supported by the public MIT `src/cod/0012c000.c` at0e4ab641 and
the local original123DE4..123EC0 call/branch sequence. The private ELF hash,
range digest and disassembly stay in the verification directory. The leaf
does not select an asset or create a replacement attack; the original saved
combo table and existing state0B service perform the selected action.

The higher-priority target/auxiliary prelude, other mode1 input branches,
R2 admission and malformed direction boundaries remain explicit. Native
checks cover both caller modes, both sets, exhausted/cancel combinations,
signed maxima, special mode, bad bindings and the actual4794 Square-call
parameters in four rooms. Existing idle Circle checks run through the same
leaf. The isolated replay uses the original save and physical input bytes.

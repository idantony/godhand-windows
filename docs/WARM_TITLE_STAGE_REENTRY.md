# Warm title Main stage reentry

## Source evidence

Actual patched ELF2A5998 starts each Main lifetime in state0. State0 calls
2A5B18 and advances to1. Every2A5BB8 invocation waits for the retained asset
completion flag, loads the two actual core texture channels at2A5C30/48,
binds the canonical ID manager, calls2ACC70 at2A5C78, then the original font,
menu, children, Cockpit and skill initialization. 2ACC70 clears jobs/count/pair
bindings and resets the pool cursor, preserving pool bytes. 140C88 has no
native once-only guard in the original. Exact ranges/hashes and the actual
ISO-derived ELF evidence are archived privately; no extracted assets are added.

The former `stage_attempted` and Cockpit `begun` guards lasted for the entire
native services/object lifetime, so an otherwise valid new Main would stop.
Clearing one flag was unsafe: the retained Cockpit still owned405 real ID
entries/39 runs in the measured USA resource. The runtime correctly refused
resetting this manager under live views. Destroy/recreate was also insufficient
because the Cockpit owns mutable ELF function statics which survive warm entry.

## Explicit integration point

After the real prior room/module/Scenario teardown, at a new Main state0,
call `gh_game_services_prepare_main_reentry(services)` BEFORE executing the
real state0 operation. It verifies the retained core allocation, language,
texture/children identities, canonical ID manager/runtime, absent room actors,
room allocations and Scenario tasks/hooks. Only a previously completed stage
may rearm. Repeated preparation is idempotent but repeats ownership checks.
This API does not advance the game state, initialize resources or consume RNG.
The first cold Main needs no call; it keeps the original path.

Then execute the existing2A5B18/state0 and `gh_game_services_state1` normally.
State1 rechecks ownership, remains one attempt for that Main lifetime, and
runs the complete original2A5BB8 work. A temporary native ownership hook at
the2ACC70 boundary retires Cockpit ID views through the existing ID release
service. The preflight proves every live job/run belongs EXACTLY to that
canonical owner group, with matching tags/arguments/ranges and no orphan jobs.
Any other bound data pair, even without an active run, blocks the reset; the
actual MC/resource owner must retire it first. Dynamic ticket/boss resources
and partial Cockpit initialization also remain blocked.

After retirement,2ACC70 genuinely clears/rebinds the manager, and140C88
reinitializes its actual ID objects. The Cockpit object, immutable sources,
font/texture managers and ELF function statics are retained. Native frame
continuations and ID-reference sidecars are invalidated, not reconstructed
from a cold constructor. The UI resource epoch advances once so clients must
discard all borrowed ID views. Failures after a real stage attempt stay
latched; no unconditional success or retry loop is introduced.

No startup_host.c, Main scheduling or arena code is changed by this patch.
The host must call the explicit API at the proven new-Main boundary; ordinary
room state2/3 transitions are not that boundary. This restores native owner
reuse, not a claim that a complete warm title or subsequent gameplay ran.

## Tests

Existing headless Cockpit and game-services native tests read actual ISO/ELF
resources and execute the real initialization routines. The services fixture
covers both owned and borrowed children, then resumes its original0/1/2/3
integration. A warm0/1 cycle preserves object/source identities, fonts and
texture cursor while rebuilding405 IDs39 runs. Preparation preserves RNG and
all ID bytes; foreign runs, wrong manager, malformed run, inactive foreign
resource, changed core ownership/extent, partial initialization and dynamic
resource cases reject. Old entry lookup is unavailable between retirement and
real initialization. Duplicate state1 calls remain blocked. BGM fixtures use
the existing muted path with10% per-process protection; no game window/GPU or
physical-input replay is run by these native module tests.

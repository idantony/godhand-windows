# Retained effect source identity

A native source witness records the existing `gh_game_objects` manager
incarnation, source registration epoch, kind and bounded immutable view.
It does not acquire a game reference, allocate a second source pool, or extend
an actor/model lifetime. Manager tokens are process-local, thread-safe native
identities and never enter game state or its RNG. Registration counters
saturate rather than wrap.

`gh_game_objects_find` / acquire return the witness with the ready resource
view. The 2AD adapter validates and captures that witness when it performs the
existing bank registration. Its creation bindings retain that original witness;
they do not reacquire authority from whatever source currently occupies the
same address. The source manager must remain alive until its consumers are
retired, matching the existing host teardown order. Pinned sources retain their
existing caller-owned immutable lifetime contract. Allocated sources additionally
validate their real owning heap allocation. When the existing deferred source
path moves an allocation out of its logical slot, it retains the same witness
identity and exact file extent until the existing borrower probe permits recycling.

An existing emitter or ESP may authenticate its original row after logical bank
removal only through its canonical payload slot, current serial, original metadata
and still-valid source witness. ESPs also retain their source-emitter serial.
The original actor/profile/row and model/part checks remain required. Validation
checks the live source identity before reading retired row bytes. Fresh creation
continues to require a currently registered EST; the fallback does not create
an alternative bank lookup. The existing prohibition on re-registering a bank
while old active slots remain is unchanged.

This change does not complete an actor destructor. Source/actor/model borrow
guards remain unchanged, as do active masks and actual pause/hide/destruction
steps. It does not apply State5 whole-pool quiescence to State4.

Focused checks use real disc resources and the existing factory model. They
cover last-bank removal followed by the ordinary native transform reading the
original part matrix, with resulting positions compared to the original matrix
and emitter offset calculation. They retain the independent State5 test.
Negative cases include wrong payload/serial/part/profile, unknown source owner,
source-emitter serial mismatch, missing live EST for new creation, same-address
source re-registration, and a new manager incarnation. The object-manager test
uses actual native DVD allocation and existing deferred storage to check failed
retirement retry, retained-witness validation, altered extent rejection and
single final recycle. No Save result or game action is injected.

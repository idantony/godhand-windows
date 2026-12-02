# Registered fragment destructor dispatch

R101 tick2409 reaches original187A50 on the same registered OM303 that broke at2361: handle530, OMS row1, state3, factory stage7, acquired resource extent31648. A read-only QA observer records zero sound borrowers before destruction. The shared destructor finishes atstage5; registration, acquisition, actor storage and initializer are all cleared.

The resource-backed six/ten-piece tests called gh_om_destroy_detached_mode3 directly. Production instead gated that same function in game_services_trans_actor with a separate class list: it omitted OM303 and admitted OM338 only in R102. The fix moves fragment descriptor admission to a checked helper alongside the existing registry/destructor implementation. Only placed, canonical registered303/338 owners with the exact handle, actor span, original entry and typed class vtable can enter. The full destructor retains its existing initial raw-vtable, owner, registry, effect, sound, resource and lifetime checks. The admission helper deliberately does not require the initial raw vtable on retries: the original destructor prefix rewrites it before a later callee may pause.

Both original six-piece OM338 and ten-piece OM303 tests now pass through this same admission helper before the full destructor. They reject bad entry, class vtable, actor size and handle, and exercise admission after the original prefix's raw-vtable rewrite. Existing scoped cleanup and empty-heap checks still pass.

The read-only observer passes the old stop and follows the same R101 input to tick2476, new frontier0018B778, with Gene42 HP, zero key cards and three unchanged save files. Its lifecycle diagnostics are private; a separate final archive removes the observer and compares all input/state through2476. No new gameplay, asset or destructor algorithm is introduced.

Private evidence, excluded from Git:
- .work/verification/r101-fragment-destroy-dispatch-final2.json
- .work/verification/r101-fragment-destroy-dispatch-1e41817-dec02/r101-carrier (read-only observer)
- .work/verification/r101-fragment-destroy-dispatch-1e41817-dec02/r101-carrier-final (final production-source CPU QA)

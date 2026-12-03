# Effect bank retirement on the native host

The local MIT vendor (`eaae18d0`, unchanged source also present at upstream
`725a51ad`) names the chain explicitly: `EffObj_teardown` in
`src/cod/00129ba0.c` calls `espSys_effDataRelease` in `001dd218.c`.
`FindAndForwardEntry_3059A8` in `0012cc00.c` reaches `00305858.c`.
The last-reference path calls `00306bb0.c` (EMD unregister), then
`Effect_killByMode(bank, 2)` in `00179c60.c`, before clearing the TBL entry.
Mode 2 pauses selected ESP objects (`001a7940.c`, `00292f38.c`) before
requesting emitter stop (`002fab88.c`). These operations do not clear the
original active masks or free the backing allocation.

The host now shares its existing event bank/flag sweep with embedded bank
release. A nonfinal reference only decrements. A final reference preserves a
bound TBL and an ESP cursor while a native consumer is unsupported; retries
do not decrement again. New registration is rejected while retirement is
pending, or while old same-bank slots remain active, including paused/hidden
slots. This conservative boundary avoids resolving old companions through a
new registration. It does not implement resource generations or fabricate
finished pool destruction.

The registered EMS scenery destructor can reach its existing derived motion
and bank services before the physical-free guard. The separate source,
actor, model and shutdown borrow checks remain in force. Logical bank
retirement alone cannot authorize freeing any of those owners. The existing
State5 whole-pool companion quiescence is not applied to a Save/state4 menu.

`game-enemy-2ad` uses the actual disc resource and factory to cover nonfinal
references, a partial ESP unlink failure, cursor retry, a foreign source,
registration during retirement, stop/pause without active-mask deletion,
State5 companion retirement, and retained source/model ownership after a
registered destructor's bank step. `game-event-effect-play` retains the
original shared flag/exclusion sweeps; `game-effects` and
`game-enemy-first-damage` cover initialization and other retirement lanes.

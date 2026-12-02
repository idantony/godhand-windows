# Warm system task registration and retained resources

The supplied ELF `0030B728` and MIT upstream `src/cod/0030b728.c`
(at `0e4ab641`) agree on the task tail. After the intervening subsystem resets,
`flags & 0x80000` selects `002A5998` in slot0, then `0030D5C8` in slot3.
Without that flag, it selects `0030D358` in slot3. This is not the cold
`0030D358` continuation, whose later asset task uses slot2.

Existing `startup_host.c:register_task` already maps both warm entries to the
native game loop and resource loader. `gh_task_threads_start` only queues state2;
normal manager visitation executes the fiber. An occupied explicit slot yields
`slot == -1`, not successful registration. The host wrapper rejects it. Completed
or explicitly cancelled fibers can be reused through the same API. Do not zero
task records manually: doing so would discard the backend's fiber ownership.

The measured 47 allocations in original arena754200 are two startup bundles
(`etc/core.bin`, selected language), plus45 game-assets allocations: core.dat,
RoomJmpTbl,41 common-object buffers, and two fixed player buffers. The host's
`bundle_count == 2` describes only those two startup bundles. It is not the count
of all retained blocks and must not be reset to make another cold read fit.
The separate R101 private work and room pack belong to754220.

`gh_game_assets_0030d5c8` already preserves these allocations through the original
completion flags:2000 skips core/RoomJmpTbl,400 skips common objects,10000 skips
player-buffer allocation and load. It clears progress4000 only on success.
40000 skips sound startup once and is then cleared. If that bit is absent, the
real sound callback at2CA798 is still required even when all45 asset allocations
survive. No additional reader, thread backend, asset copy or forced completion
is needed for the registered task tail.

The extended game-start native test checks the supplied ELF slot/call words,
loads all47 allocations from the actual ISO, finishes and reuses slot3, rejects
an occupied slot, and proves allocation identities, sizes and DVD token are
unchanged. A missing sound callback stops at2CA798 and retains the allocations;
only explicit fixture cleanup releases them. Existing task-threads tests cover
suspended-task cancellation, stack lifetime, foreign-thread rejection and reuse.
These are platform/module tests, not evidence that production warm startup has
passed the intervening resets or reached the title. Host integration must retain
those frontiers, preserve original flags, and schedule the two calls only after
all preceding30B728 operations really complete.

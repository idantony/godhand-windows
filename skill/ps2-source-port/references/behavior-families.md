# Recovering one behavior across encounters

Start from the first failing **operation** in a replay. Record its caller,
published input, current owner, resource generation and the last completed
motion call. Keep room and placement in the receipt so the run is reproducible.
Check whether the original function reads either value before using it in code.

## Find the decision

1. Follow the original call to its first shared branch. Record the actual
   input register or field, which flags survive a change of state, and the
   order of reads, writes, calls and delay slots. Include the callee. A zero
   argument may enable work when a branch skips that work on nonzero input.
2. For a switch, group entries with `group-dispatch-targets.py`. Check index
   bias, unsigned range, default, variant and alternate sequence column.
   Compare each group's loads and calls. Keep leaves with extra effects,
   attachment or linked-object work separate until those operations are
   recovered. Several hundred placements can share a small set of leaves.
3. Separate owner validation, the shared decision, and the caller's next
   action. Resolve the live dependency after a model change. Use the issued
   motion and sequence during a retry even if the AI has already selected
   another action. A supported table entry alone does not authenticate an actor.
4. For dropped items, resolve the original registered handle. Keep the same
   allocation as it moves between loose and held lists. Exercise same-owner
   recovery, other-owner transfer, a stale generation, and an interrupted
   attachment. A room object and an actor-owned item may share a model.

## Exercise a family

- Vary context independently of the original decision. Examples include
  pursuit flags, placement and rank. Verify changes to the actual decision
  fields separately. Validate both success and rejection before state changes.
- At each pause, repeat the call once with unchanged inputs, then substitute
  one stale input. Check HP, prior balance, retained power, complete random
  stream, pending sound, release count and the source of the committed action.
- Mutate a table entry in a private test buffer. Verify that a valid alternate
  target changes behavior, an unknown target leaves output intact, and the
  unmodified buffer is restored before the next test.
- During exploration use a bounded controller replay and stop when choices
  stop changing the scene. Compare every available state record through the
  earlier failure. Keep assisted runs separate from ordinary builds and replay
  the unassisted prefix before committing.
- Review the resulting diff with `review-scenario-checks.py`. Count the former
  copies removed and the callers covered. Keep original room events in their
  scripts. Record the remaining behavior gap separately from test coverage.
- Before changing a widely included interface, run
  `python skill/ps2-source-port/scripts/include-impact.py src/core/example.h src/core/example.c`
  with the actual tracked paths. The unique column counts translation units
  reached only through that changed file. If a new operation has just a few
  callers, put its declaration next to those callers in a small shared header.
  Keep one implementation. Use compiler receipts to measure real cache misses.

## Trace ownership through a shared service

When a hit effect, sound or attachment succeeds for one actor and fails for
another, trace three operations independently.

1. At issue time, validate the caller, the selected source row and the live
   owner. Publish the allocating pool, its generation and the slot serial
   uniformly. Consumers decide which operations they implement.
2. During updates, resolve the recorded slot, row, model and part. Check
   the archive generation separately. A slot can remain allocated while a
   model's archive has been replaced. A pool can also be valid before an
   actor's optional service pointer is populated. Reject conflicting owners.
3. At release, use the original attachment even if the actor changed action
   or turned around. Once a registered source claims a request, a failed
   validation must end the request. Falling through to a placement rule can
   accidentally authorize a stale serial. Preserve the child's allocation
   identity if it can outlive the emitter.

Use paired tests. Keep the original call and change placement or phase.
Then keep the placement and change just the serial, row, archive generation
or part. Compare HP, resource counts and the next random draw. Test the
same case through the real allocator as well as a preallocation view.

For repeated native test builds, derive eligible translation units from the
test manifest. Check the compiler's dependency graph against the current
source snapshot, including nested fixture includes. Cache object files by
compiler and inputs, keep link inputs current, and measure clean and warm
builds separately. Include a same-filename collision test and a changed
header test. A cached test object says nothing about the result of a run.

## Recover a selection once and carry it through its lifetime

If several consumers accept one observed reward, find the original store to
the actor's selection field. Distinguish random initialization, scripted
replacement and publication. Check the live actor, original motion call
and sequence cue at publication. Resume an interrupted factory call with
the same selection. Avoid another lottery draw. During follow and removal,
resolve the actual registered item, owner handle, model, node and resource
generation. Check which reference survives a manager unlink. An unlinked
actor may still need to release a child it can no longer create.

Use a different reachable initialization outcome in a second fixture.
Verify the following update, wrong owner, wrong item, repeated release,
and the next random word. In collision tests, prepare the receiver before
the frame publishes contacts. Refresh the actual shapes before positioning
the other collider. A missing last-hit source points to a problem before
damage dispatch. Never fill the hit packet by hand to make the test pass.

For long development replays, distinguish an unsupported game call, a
stalled input driver, and a successful endpoint. Compare the unmodified
prefix including random state. On a blocked walk, use recent positions
the actor really traversed to locate a return path. Keep temporary assists
and route choices outside game logic, and report assisted and ordinary
runs separately.

## Carry a completed hit into animation and sound

Separate the collision lifetime from the reaction lifetime. At the debit,
authenticate the actual supplier, box, receiver and resource generation.
Keep the numeric contact point separate from the source's world position.
The effect may use the first while the turn faces the second. Preserve
the selected power, HP before and after subtraction, any later refund,
and the flags used at each decision. Publish the result only when its
producer completes. Never retain a borrowed collision pointer across a
yield. In particular, zero HP before and after subtraction does not prove
a hit. Check the actor's completed debit and invalidate it on the next one.

Test both sides of the handoff. Retiring the supplier before contact must
fail. Retiring it after the debit and overwriting the packet should give
the same actor bytes, effect position and generator state wherever the
original no longer reads that supplier. Test an interrupted cue, stale
receiver handle, changed resource generation and a second call to the
completed step. A retry must not award points or draw again.

For a multi-stage animation, find the index bias, unsigned limit and
default target independently for each table. Include the initial clip,
second clip, velocity adjustment and landing decision. Group by the
tuple of original branch targets. Equal animation rows can have different
cue or velocity obligations. Check crossed rows, repeated rows, missing
segments and out-of-range defaults with one isolated selector test on
the user's local executable. Then verify the original binding, sampling,
root effect and handoff in the full caller. At a landing, establish
whether the random draw occurs before the HP test by comparing the
complete generator state, including a lethal contact.

## Avoid compiling an entire fixture for each test wrapper

Look for C tests that temporarily rename `main` and include a larger test
to borrow its setup functions. The renamed entry may still have external
linkage. This keeps an unrelated call tree live in every wrapper. Where
nothing links to that renamed function from another object, give it
internal linkage only in the include case. Keep the standalone entry and
any intentional calls from the wrapper. Confirm this with the real build
flags and preserve dependency tracking for included C files.

Measure object size and compiler seconds for the same translation units.
Distinguish a sum of compiler times from elapsed build time. Run the
standalone case and its consumers. An unchanged game binary does not
prove that a changed fixture still reaches its assertions.

For replay logs, distinguish an interrupted write or watchdog timeout from
a game stop. A final partial JSON line is incomplete evidence. Keep the
input, inspect the child exit and last complete tick, then rerun with a
bounded buffered stream and a time budget appropriate to machine load.
Verify all records through the requested endpoint.

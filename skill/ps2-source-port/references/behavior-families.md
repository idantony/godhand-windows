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

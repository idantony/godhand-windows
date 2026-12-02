# ID view ownership diagnostics (QA only)

Set `GODHAND_QA_ID_VIEW_OWNERS=1` on a QA host to enumerate every bound or
nonempty ID pair at the existing arena guard's view-validation phase. Each
`QA_ID_VIEW_OWNER` JSON line includes tick, target arena, slot, data/texture
pointer and byte count, containment classification, matched native owner,
owner allocation range, arena and expected release PC. No source bytes are read.
The guard's decisions and order are unchanged; earlier owner failures still
stop before this observation point. With the option absent, no rows are emitted.
Ordinary builds do not compile this diagnostic.

Run `python -B tools/summarize-id-view-owners.py stderr.log` offline to retain
all observations and count classifications. Add `--heap-origins heap-origins.json`
to join the existing heap report by full pointer-range containment; the original
known-owner classification is retained even when an unregistered live block is found. `contained` means a complete view
fits a registered owner. `out-of-bounds` means its start belongs to a known
range but its extent does not fit. `unmatched` does not establish a free or a
leak: it may be an unregistered owner. The expected release PC is metadata,
not a recorded free event. Use the existing `--heap-origins` replay option and
matching executable/PDB for actual live-block allocation stacks; this tool
does not duplicate heap tracking or infer historical releases.

Keep real diagnostic output, addresses and resource observations in private
verification archives, not in the public source tree.

# Binary analysis, overlays, data structures and native service boundaries

## Recover types and useful executable slices

Separate original symbols, overlay exports, inferred names and analyst labels.
Maintain function addresses, dependencies and confidence. Recover field offsets
from loads/stores and call sites. Use fixed-width fields, explicit padding and
size/offset assertions. Do not transplant PS2 long, bitfields, guest pointers or
calling conventions into a 64-bit host without explicit ABI adaptation. Resolve
guest addresses through an explicit mapping before native dereferences; verify
bounds and lifetime for any intentional fixed mapping.

For bounded selectors, recover the full index domain in one pass. Compare
each result against an independent reading of the original branches and
tables. Then check the selected files against the actual asset directory.
A legal choice can point at a missing resource. When a call passes a zero
flag, follow the callee's branch to determine what zero does before naming
a boolean. Verify the pending call and the resumed action use that meaning.

Base native operation eligibility on original preconditions and the typed
actor/resource owner. Keep room-independent operations room-independent.
Exercise their original callers in multiple rooms and reject incompatible
owners or parameters. This preserves shared input, motion and effects paths
when additional routes reach them.

Establish the loader scope of placement and entry numbers before identifying
an actor. The same number in another room can select a different constructor,
resource or weapon. Derive an MD occurrence from the actual constructor and
bundle entry; a dependency number or filename is not an occurrence index.

Keep the certified native input domain when integrating a recovered original
body. A valid model owner does not authenticate altered published Take fields.
Supply the real resource binding in component fixtures so their intended path
is exercised; preserve negative parameter tests instead of weakening that domain.

When a component repeats creation without the game's normal retirement
tick, check emitter occupancy before interpreting an RNG difference. Compare
the original return value, actual attachment count and per-entry seed mode
with the resource. A completed helper can return zero for a full pool.
Give the fixture a fresh pool when the real caller has capacity. Verify the
second tick too, since a newly started timer can issue additional effects.

For God Hand MTB3 resources, run `scripts/inspect-motion-row.py` with a
local file and `--row`. For a packed resource, supply its byte `--offset`
and `--size`. To locate a sampled pair, pass `--motion` and `--sequence`
with `--table-offset` and `--table-size`. Check the actual sequence column
at +4 or +8. Frame count is a 16-bit value at MTB3 +4. Track count and
flags occupy one byte each at +6 and +7. Confirm each game's layout from
its loader before using this method elsewhere.

Separate motion ownership from the lifetime of borrowed data. At the first
tick after a lender retires, validate the captured resource generation and
the former slot's retirement record. Resume the original reader only once
the original branch stops dereferencing the lender. Exercise slot reuse,
wrong timing, stale resources and the final sample. Distinguish a released
invocation from an expired clip.

When consuming a hit, clear only the documented fields. Test the adjacent
target metadata and retained damage ledger on the following tick. A direct
counter can change HP without changing the preceding hit's recorded power.
Check an extra impact at zero HP separately before generalizing that rule.

Before admitting a newly authenticated caller, audit the helper's complete body
and downstream dispatch tables against the original. A shared prefix can pass
while an old room-limited branch silently writes different initialization fields
before the next visible frontier. Check the whole constructor result and original
random-call order, then confirm the actual route beyond that invocation.

A component stopped at a missing dependency has not exercised its downstream
tail. Supply genuine active dependencies for the newly admitted runtime type
and require the original invocation to return completely. Shared helpers may
still dereference a legacy host wrapper even when the original actor layout is
compatible. Test a missing-dependency retry as well as the complete path, keeping
sampling, timers, writes and the full RNG state from repeating.

When accelerating native GPU checks by omitting drawing, preserve explicit
drawn intervals required by framebuffer feedback or resource initialization.
A complete CPU trace alone does not prove valid GPU history. Extending a cap
must preserve an already validated resumption point. Keep the failed run and
change only the omission schedule for the first comparison; never fabricate
display history or weaken renderer certificates to make the check pass.

Compile public interfaces with the actual host SDK included first. Legacy
Windows macros such as far/near can erase apparently valid field names; catch
this with an early C/C++ interface check, and keep QA-only driver code guarded
so it also compiles in the ordinary native target.

Trace both caller arguments and callee validation before assigning pointer
types. Two arguments may intentionally alias. A callee can accept a resource
candidate and return NULL when its magic differs; rejecting that candidate as
a host format error changes valid original behavior. A fixture supplying a
recognized format does not establish that the real caller supplies it. Keep
original NULL/false returns distinct from native bounds or implementation errors.
Record a legitimate NULL allocation as a completed invocation independently of
the object pointer. A retry after registry capacity becomes available must retain
that original NULL result, not allocate a new object. Exercise actual global and
per-type capacity limits as well as successful allocation and cleanup.

Keep a paused original invocation distinct from a new frame or call. A host
frontier can occur after a list sweep, matrix write or hit insertion; persist
the completed prefix and resume at the failing operation. Retrying from the
start can advance destruction by a frame or duplicate hits. Clear continuation
state only on genuine completion. Rebinding an animation must explicitly begin
a new invocation on the same owner and release its previous sequence/effects;
zeroing the owner is not a valid replacement for the original cleanup.

Use complete actor and RNG snapshots to verify an adapted original invocation,
but distinguish those observations from its resume preconditions. Pin identities,
resources and retained arguments that the remaining original code reads. Freezing
unrelated actor fields or the shared RNG stream across a suspended native call
can reject changes that the original caller would legitimately observe or ignore.

Use the published hit ledger's power and flags for damage processing. They may
already include rank or heat scaling; recalculating from the source actor's
current AI can apply that scaling twice or use a later attack's parameters.

Treat a typed pointer companion as the current value of an original field,
not an append-only history of assignments. Repeated writes to the same owner
offset must replace that slot while preserving other fields. Exercise scene
reentry: a first room can pass while repeated initialization exhausts a host
cache that the original fixed-field assignment could never exhaust.

Separate a source actor's lifetime from a resource still borrowed by a playing
motion. Follow the original short-circuit before querying an actor that the
current branch never reads. Validate the actual bound resource against its
captured identity and heap generation; a fresh lender lookup may legitimately
disappear after actor retirement. Ending a grant need not unbind the motion.
A known-stale resource witness must fail before any legacy actor-pointer fallback.

For deferred consumers, validate the source captured at admission as well as the
current owner's identity. Revalidating only the owner's latest witness can accept
a new valid generation at the same address. Test actual source replacement where
the new witness validates and the old one fails; an invalid generation increment
alone does not prove protection against reuse. Preserve independent detached audio.

Resolve dynamic-module relocations before classifying zero/unknown calls.
A literal jump target0 may be an unbound import patched by the original loader,
not logging or an empty function. Trace the relocation type, symbol index/name
and supplying module export. Do not skip it merely because upstream guessed a
placeholder name. Function-address-like source filenames also need declaration
and linker-section verification.

Recover a small algorithm/subsystem with state and callers, then extend toward
startup, scheduling and a real scene. Keep original behavior reconstruction
separate from platform replacements. Record assembly fallbacks, guarded
NON_MATCHING bodies and unverified C separately. A byte-identical linked ELF
can contain retail assembly: it is not a completed readable-C or native port.
Report byte/function denominators and their scope rather than a single vague
completion percentage.

Before manually recovering an unresolved caller, locate its actual callees in
the pinned upstream source as well. A bounded, single-layer direct-target lookup
can find an existing readable body without loading every source file. Keep
direct-transfer and metadata-containment results labelled as candidates until
the supplied binary, original arguments and host contract are verified.

When several callers implement the same original helper, compare their
argument checks, failure locations, rounding, RNG state and commit points
before sharing code. A caller may already have drawn from a local copy of
the stream. Preserve that stream through the common calculation and keep
sound suspension, retries and later draws in the caller. Cover both normal
and skipped writes with an independent numeric check. Keep unverified
branches out of a behavior-preserving refactor.

When original initialization replaces a runtime type, retain the authored
resource identity and audit consumers through destruction. Equal entries in
one jump table do not establish equal entries in other tables. Validate cleanup
after the original manager unlink; a live-manager ownership check may then be
invalid even while the actor's registry and borrowed resources remain alive.
If an effects queue outlives a registry entry, observe both the last reader
and the next use of that registry slot. Retain the allocation by generation
until the last reader releases it. Test collection during normal updates
and room teardown.

Make platform boundaries meaningful operations with traceable source addresses.
Require their implementations and report unavailable operations explicitly;
never fabricate successful graphics/audio/IOP/task initialization. Mark test
adapters as test-only. Preserve original callee return-value semantics and use
a distinct host error channel where needed.

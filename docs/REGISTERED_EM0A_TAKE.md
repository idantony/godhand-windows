# Registered EM0A Take contract

The native consumer authenticates the published EMS actor, its canonical model,
resource, room registry, work/init and absence of held/room weapons. It consumes
retained collision Take fields, independently of the source's later AI action.
There is no room, stamp or current personal-skill admission rule.

| Original producer | Give | Authored base power | Bank/program | Take residual |
| --- | --- | --- | --- | --- |
| 21A538 rows 918/930/924 | 37 | 15 or 20 | default/0 | 0 |
| 21A538 rows 8CC/8E4 | 37 | 20 | CORE/F6 | 0 |
| 21A538 row 8D8 | 3C | 20 | CORE/F6 | 0 |
| 21A538 row 93C; reverse 231AC0 | 3E | 15 or 20 | default/0 | power / 4 |
| 21D1C0 face kick row 8F0 | 3E | 20 | CORE/F6 | power / 4 |
| 232500 wide kick row 8F0 | 42 | 20 | CORE/F6 | power / 4 |
| 224090 charge, 2609A8 two Give rows | 42 | 40 | CORE/F5 | power / 4 |

The common selector and parameter writes are already implemented. The public
MIT source at `god-hand-decomp` revision `0e4ab641`, `src/cod/0021a538.c`,
contains the same 20A selector rows. The Take class table binds these existing
services; it does not choose an attack or replace original parameters.

`260B30` publishes effective power, including original scaling. `109928` splits
that committed value where required. Admission checks a positive signed power,
matching kind/bank/program, flags 3, exact pending damage and exact residual;
it does not replace effective power with the base values above. Zero-power and
other sound/kind combinations retain their existing separate boundaries.

The existing HP, heat, score, voice and ELF reaction services retain their retry
stages. Fixture tests use the actual Give builder, collision and ledger, change
the source action after publication, reject invalid owners/fields, and suspend
sound and its following stage to check that HP/score are applied once. Sound
callbacks in this fixture are a recording seam, not a hardware-audio claim.

A pending sound request recorded before damage-stage 6 can belong to the prior
operation. In particular, the R100 t3554 Take carries CORE F6; its earlier
retained request 0:0123 is not the new Take's executed voice request.
The same applies to t3080: stage4 rejects the missing F5 class before stage6
constructs the new F5 request. Its logged retained0:0123 is not current playback.

The charge class uses the same effective-power and quarter-residual rule. Its
CORE F5 descriptor/sample already renders through the existing PCM service
across rooms. A six-room recording fixture verifies identical PCM and a failed
transport retry; the sound module requires no production change.

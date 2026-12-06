# QA actor draw submission observer

This startup-qa-only diagnostic defaults off. Use replay-startup-device-case.py
--actor-draw-trace FIRST:LAST:ACTOR1:ACTOR2 to explicitly enable it and record
that configuration in launch.json. The inclusive range is at most64 scenes,
with two nonzero32-bit handles; invalid or overflow inputs fail closed.
The runner intentionally removes inherited GODHAND_QA_* variables.

QA_ACTOR_SUBMISSION records only after a real actor geometry packet renderer
call succeeds. The4096-record cap and scene filters precede borrowed-model
access. Fields are read-only: actor24C/1704/250/16D0 raw bits, model/root/first
node identity, part count, selected node380, original traversal order, material,
GS TEST/ALPHA/frame mask and program. Missing values are null. A missing actor
record is not proof that it was hidden. Emitted nodes are not total parts.
Pointer identities are process-local. No complete raster coverage, pixel owner,
GPU completion or visible-model correctness claim follows from a submission.

Formatting preserves errno and the floating-point environment. The standalone
qa-actor-draw-trace native test checks parsing/default-off/bounds/overflow and
filtered invalid borrowed inputs; device-case Python tests check explicit
forwarding, launch recording and prelaunch rejection. No hardware is needed.

The controlled9199 device experiment is separate evidence:6 captured RGBA/PNG
hashes and all input/state records matched the unobserved run exactly. This is
not a reason to infer alpha-test input from the actor opacity field alone.

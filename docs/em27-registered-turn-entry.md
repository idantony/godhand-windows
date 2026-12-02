# Registered EM27 turn entry

The native 00214298 caller selects its turn row by runtime emNo, as the
MIT upstream `cEm00_stepMotionByEmNo` at revision 0e4ab641 does. A registered
request with dependency 200 and authored flag 1 becomes runtime 227 while
retaining its original request and resource owner. Room and stamp numbers do
not select the resource row in this original function.

The actual local patched ELF entries 4359DC and 435BDC target the loads of
E4/E8 and DC/E0 respectively. Its 2A8578 call uses blend 5, start 0,
276468's mirror bit, and guest t1 zero (release the old sequence). EM27 now
uses the existing registered motion contract and that original release path.
The mirror parameter admission is restricted to those two row pairs, the
registered owner/resource, state 0800, start 0 and blend 5. Other runtime
families and their existing unverified conditions retain their guards.

## Focused checks

`game-em27-retired-escape` loads the real R101 EMS stamp 9, verifies its
request dependency 200/flag 1 and registered runtime 227, and exercises both
turn signs with both mirror choices. It checks both authored resource pairs,
blend/start/flags, old sequence release and a paused effect-release retry,
completed-call idempotence, and rejection of foreign motion models, resources
and work bindings. The effect-release pause is a fixture callback seam.
`game-enemy-r200-alias` remains passing for its existing registered shared
turn and sidestep paths.

The stamp9 fixture reaches the existing 26EF60 tail boundary after the
motion call, at continuation stage 8. It does not demonstrate natural
animation completion, the later 262AA8 attack choice or 2705D8 successor on
this owner. Those conditions remain guarded and require the real CPU input
replay plus subsequent original-function work. No new move, asset or room
behavior is authored by this change.

Private receipts for this check are under
`.work/verification/adapt-214298-dec02/`: `focused-complete.json` and
`disc-turn-evidence.json`. This is native component and actual-disc evidence,
not a PS2 hardware or complete gameplay claim.

## Existing CORE8D service adaptation

The bfedbaf R101 controller replay stopped at update 2178 in the attached
voice duplicate guard, with CORE bank 0/program 8D on registered stamp9,
runtime227, state0800/phase1/variant1. The existing Windows sound bridge had
already delivered the original request; its producer allowlist omitted this
registered turn owner. MIT upstream 0e4ab641 `002cbf78.c` matches voices by
bank/program and signed age, with no room or stamp selector.

`core_enemy_turn_profile` now admits the same registered runtime227 turn
producer (phase1, variants0/1, root part). Existing descriptor, sample,
ADSR, channel, duplicate handling and native transport remain in use.
`game-registered-seq-sound` also loads the real R101 stamp9 and its authored
DC/E0 turn SEQ, retries its CORE8D request, rejects phase0/variant2/lost
publication, checks duplicate suppression, and submits nonzero original PCM
through the recording transport after later action selection. The existing
R102 COREAE proof and `game-enemy-6b-sound` remain passing. The new positive
case fails against 118d0d0 before this service adaptation. Receipts are under
`.work/verification/r101-registered-turn-sound-dec02/`. The component test is
not a real Windows device or complete R101 replay claim.

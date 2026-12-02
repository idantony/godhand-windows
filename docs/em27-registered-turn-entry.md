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

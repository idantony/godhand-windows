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

## Existing 2705D8 selector entry

The integrated eb1c93e CPU tape reaches 2705D8 at tick2182 from the completed
214298 turn, with registered stamp9/runtime227 and phase1/variant1. Upstream
0e4ab641 `002705d8.c` has no special227 selection branch: after its preceding
probes it uses the same escape, override and final target-angle selection
already implemented by the host. `00274F50` in `00133408.c` only applies to
21C/room403; `cEm00_startHitUnitAim` in `001df890.c` only applies to room700.
The host retains its special-room and auxiliary-object boundaries.

The default entry now accepts a registered227 owner returning from214298,
state0800/phase1, variants0/1 and zero pending1864, independently of room/stamp.
It reuses the existing selector without changing its choices or RNG. Nonzero
pending1864 and nonzero738 release remain unverified for this owner and retain
their existing stops. Registration is checked before reading1864, so its
root-size1978 contract protects that access.

The real R101 stamp9 fixture checks escape->13, override->89, forward->00 and
positive rear angle->08, with no additional MT draw. It checks rejection of
foreign model/resource/work and pending1. After00/08, the original214298 bottom
sees the newly reset variant0 and invokes262AA8 again; this fixture keeps its
262CDC player-auxiliary dependency. The13/89 cases keep the26EF60 tail boundary.
These are component continuation checks, not a new complete CPU replay.
Private receipt and log: `.work/verification/registered-2705d8-eb1c93e-dec02/`.

## Existing unarmed16 call on the registered default owner

The b30cd58 CPU run reaches21FD50 at2196 on the same handle524/stamp9,
request200/runtime227, appearance4, state1600/phase0/variant0 as the earlier
read-only diagnosis at2243. Enemy HP is322 instead of319. The public MIT pin
0e4ab641 still keeps21FD50 in an assembly unit; this change does not claim a
new readable matching implementation of that function.

The host already implements the default row138 opening and phase1, rank-based
SEQ13C/140 selection, two Give parameter sets, tracking, animation/root update,
follow-up checks and selector exit. A registered default227 owner now uses that
same implementation independently of room/stamp, including its existing
follow-up and zero-pending2705D8 exit. It retains all existing operation and
parameter values. Registration/root span and resource extent are checked;
nonzero6EC, held/room weapon, mirror, nonzero variant and phases beyond1 remain
outside the new admission. A paused common tail remains owned after the
selector changes the original state. Unverified pending selector branches and
other downstream functions keep their existing stops.

The real R101 stamp9 component fixture checks both authored sequence choices,
Give3D power5 and Give37 power10, phase1/root updates and natural return to idle
(96 and80 fixture updates). It also rejects foreign model/resource/work,
nonzero6EC, mirror, variant, phase2, unknown extent and a resource allocation
shorter than its extent. `game-em27-retired-escape` and `game-enemy-motion` pass.
The sound callback records requests in this fixture; this does not establish
ordinary Windows playback or new gameplay beyond the real2196 boundary.
Private receipts: `.work/verification/registered-unarmed16-b30cd58-dec02/`.

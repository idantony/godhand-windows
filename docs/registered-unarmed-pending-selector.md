# Registered unarmed pending selection

The R101 tick2513 selector is actor-only2705D8 called from21FD50 FINISH (substage205), not the earlier214298 turn-return invocation. Read-only observation confirms canonical registered unarmed16 owner, state00011600, pending1864=1, flags16D4=08000400, mirror0, fields6EC/738/16EC clear, no held/room weapon, escape and override0, Heat category1, player mode0601, MT index594/word0 2105198364.

No active contact source remains in the sampled ledger: the body retains old effect2E/power0 with flags0; all four Give units have no last source. These are not evidence of a new zero-power environment hit. The pending byte is retained action state.2705D8 does not take an effect argument.

Public MIT0e4ab641 src/cod/002705d8.c places runtime227 in its default pending case;0012c4f0.c recognizes player modes0501/0601. At the actual category1/player0601, the existing native selector must clear pending, veto6C and use target-angle selection without MT. The admission guard previously required pending0. This change only admits pending0/1 for that same registered unarmed16 return. Unknown pending2, auxiliary objects, weapon/mirror/owner/resource boundaries and the separate turn caller remain unchanged. No random, selection or subsequent motion algorithm is added.

The real-owner focused fixture verifies zero-draw default6C, player0501/0601 vetoes,16EC and angle cancellation, both one-draw high-category outcomes, unknown pending2 rejection and old turn-path guards. The first-damage suite also passes.

The final archived CPU compares all2512 input records and1888 game states625..2512, then completes2513 with the same MT594/word0 as the old stop. It follows the same input to2900 without a frontier; the replay cap returns3. Gene first reaches0 HP after the former endpoint at2862 and remains0 at2900. It is still R101/state4; no death-menu or Retry completion is claimed. Key cards remain0 and all three save files remain unchanged.

Private evidence, excluded from Git:
- .work/verification/r101-selector-observed-6157b14-dec02/r101-carrier
- .work/verification/r101-pending-selector-final2.json
- .work/verification/r101-pending-selector-6157b14-dec02/r101-carrier

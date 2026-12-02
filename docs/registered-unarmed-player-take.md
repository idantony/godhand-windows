# Registered unarmed player Take admission

Two real CPU recordings on4e36942 reach the same player HP caller boundary.
R101 tick2215 has registered stamp9/runtime227, state1600/phase1, Take3D with
power7. R100 tick3143 has registered stamp0/runtime20A, state1500/phase1, Take37
with power20. Both have default bank/cue, active flags3 and no residual split.
The recorded R100 stop-combo-at-580 tick2554 is a separate123ACC dodge boundary
with pending45/Give3E; this change does not implement or merge that behavior.

The existing0012C0F8 routine already handles both direct damage amounts. The
readable matched MIT source at0e4ab641 `src/cod/0012c0f8.c` reads the player,
power, save/continue and heat state, not enemy room/stamp/current AI. The new
admission reuses the existing published typed EMS lookup for any registered
unarmed cEm202 source. The narrow EM00 lookup remains as a compatible wrapper.
The caller accepts the existing direct37 or nonnegative3D active-flags3 case,
requires the committed Take kind/power to match its retained pending amount,
and keeps default bank/cue and zero residual requirements. Weapon and source
lifetime checks remain. No damage arithmetic, score, reaction or move is added.

The shared component fixture generates real Give geometry and collision-pair
Take publication from the actual R100 EM00 stamp3, R100 EM0A stamp0 and R101
exchanged EM27 stamp9. Their real Take powers20/20/7 enter the existing native
HP function and produce100->91/91/97 under the fixture's ordinary low-rank
settings. It changes the producer AI state after publication to prove that the
committed Take remains authoritative, rejects copied/unpublished/foreign
owners, weapon, bank/cue, kind, pending amount and residual faults, and checks
that a paused sound retry repeats neither HP nor score. The sound callback is
an explicitly unavailable fixture seam, not playback success.

`game-enemy-first-damage` and `game-em27-retired-escape` pass in isolated scratch
`.work/builds/r101-player-take-checks`. Private evidence and contact comparison:
`.work/verification/registered-unarmed-take-4e36942-dec02/`. Actual CPU/device
continuation beyond the recorded boundaries remains to be tested separately.

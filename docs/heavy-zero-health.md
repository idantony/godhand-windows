# R100 heavy enemy zero-health path

On the absent-card new-game controller recording, the stamp 6 heavy enemy
now completes its original death motion and fade. The native CPU replay
continues past the former stop at tick 16,819 to tick 16,921. It then stops
on another enemy's sequence effect, `0014FB48`, stamp 11, dependency `0203`.
The combined `ea78d6a` CPU and Direct3D runs continue to the 19,000-tick cap.
The full-draw run uses the NVIDIA hardware adapter and presents 18,850 scene
frames. All 14,257 recorded pad observations match, and all 46 heavy-death
observations match the CPU run. Graphics and window error counters are zero.
Twelve paired world/composite captures cover scenes 16,704 through 16,715.
The camera faces Gene and nearby opponents during those captures.

The neutral tail ends with Gene at zero HP. The pad recording's last sample
is earlier, at tick 16,755 with 19 HP. Replay receipts now identify that
sample's tick and update so its HP can be read in context.

The heavy's first completed death update records zero HP, its room death
flag and one stage/total NPC kill. Both counters remain one throughout the
death. At original Work clock 16,864 its alpha reaches zero, its manager
entry is unpublished, and its update returns normally. Work clock is logged
at the actor update and is distinct from the replay's scheduler tick label.
The exit doors are closed and the new-game profile has zero card files.

The recovery follows `288930` through `288B78` and `288C98`, including
`28FB08`/`2BEFE8` room marking and `1FBEE8` NPC counting. Separate continuation
stages preserve the completed mark, count, motion bind, sound request, motion
step and fade release when a later native dependency pauses. The recovered
game functions retain control of HP, drops, doors and room transitions.

The original death clip's complete sound table has one entry: CORE B4 at
frame 9. Its authenticated native sequence uses the existing impact DSP.
The separate EMA2 5F death cry retains the original sample and ADSR; the
allocated sound-bank number is not a fixed resource identity.

The existing heavy tail incorrectly called camera-opacity function `2A87E8`
on every update. That call is absent from the actual `2856C0` body and reset
the original fade to opaque. The tail now preserves the original self-managed
opacity, including its `0202` bypass.

Evidence uses the supplied patched ELF and MIT-licensed upstream C at
`725a51adc9a8c90a243b2e77e0c21abfeb944e5a`. Local instruction reports verify
the six recovered entry bodies against that ELF. The replay matches all
14,257 shared Move observations and all 13 measured startup sound waits.
Focused tests cover paused death recovery, 16-bit counter wrap, preservation
of fade alpha and decoded death-cry submission through a device-free recorder.

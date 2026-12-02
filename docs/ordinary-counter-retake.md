# Ordinary counter Take continuation

An ordinary empty-card keyboard run at46ae567 reached20A7E0 at tick1855.
The live receiver was EM03 dependency0203, stamp19,6900/phase1/variant0;
the typed source was PL00. Its published Take was effect7, power3,
bank0, program100, flags3. The timer bits were3185923072 (negative).
This differs from the active variant1 counter encountered on the QA tape.

The local ELF20AF18 tests behavior2000, Heat and12C748 before the
Give07 table reaches20B05C. This path does not read the variant byte2F7.
20B05C checks source/receiver headings;20B128 tests the timer. For an
expired timer,20B1E8 restores saved HP and selects6F without a probe,
voice cue or random draw. The live keyboard run lacked a recorded facing
scalar; the existing strict geometric check still validates it at runtime.

The native continuation now admits phase1/variant0 through the existing
registered default-counter model owner and supported typed Take contract.
It adds no room/stamp exceptions. Other phases/variants remain stopped.
The same20B05C implementation handles both admitted variants, including
retained positive-timer sound calls and no repeated HP/Heat/MT on retry.

The game-enemy-first-damage focused check uses real enemy factories and
player Give/collision/Take publication. It covers opening EM03 and EM00,
both variants, positive/zero/negative timers, paused cue retry, changed
later player skill, and880 strict Square retake rejections (including forged
owner/publication/request, phase2 and variant2). The new suite fails against
46ae567 before this change and passes with the change. These are native
contract tests; a subsequent ordinary keyboard run is still required.

## Zero-power deflection contact

The f7a85fc ordinary keyboard run identified the next contact at1856:
registered EM03 stamp19/dep0203 was50HP in6F/phase1/variant0 and its
Give49/power0 reached Gene's typed Take with bankFFFFFFFF/program0/flags3.
Gene remained100HP, with pending0/residual0. This is not an ignorable contact.

Original109A08 calls12C0F8 even at power0;109A10 skips score for nonpositive
power. The default CORE6E cue, stop/effect/cooldown/abort and the Take selector
still follow. The existing Give49 entry selects PL00 state01/02, whose
11AC80 service queues CORECF, starts resource878/87C, exits the camera,
vibrates, performs one release-choice draw, samples motion and processes input.
That PL00 service and its dispatch are not room-specific in the local ELF.

The ordinary registered default23D7D0 producer already uses this Give49.
Its Take can now reuse those production services after live EMS/model owner,
matching Work/Init, dependency class0200..0204,6F phase1 variant0 and the exact
published zero-power Take are authenticated. No room/stamp exception or
zero-power early success is added. Weapon owners, other formats/states and
unknown service bindings retain their frontiers.

The actual factory/EMS EM03 fixture resumes the production GIVE continuation,
then uses real collision and typed Take publication. Its separately verified
motion/effect/F6 prefix is not replayed or claimed by that bounded fixture.
It checks HP/Heat/score/MT unchanged before CORE6E, paused retry,18 invalid
profiles, and PL00 table01/02 -> CORECF -> the unavailable motion binding in
three room contexts. The bounded suffix does not claim complete player motion,
vibration or a later random draw. The ordinary keyboard route must still be
rerun after integration to establish its next real frontier.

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

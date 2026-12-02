# Registered OM35D proximity countdown

The same physical R100 route reached4060 with OMS index66, key `dek00`,
registered handle225, original OM35D resource and HP140. Its main/substate
were0/0, phase2, selection980=3, signed timer984=300. AF0 and AF4 were zero:
the object had selected a proximity action, but had not activated it.

Original1AF230 case2 first tests signed984. A positive value uses1F7E28's
three-dimensional squared distance; distance>=25 resets phase1/variant0.
It then decrements984 once, including the reset case. This continuation does
not consume MT or change980. Original case1 reuses a nonzero980 without a
second draw. The existing binary32 arithmetic and common object-frame tail
are retained. Dispatch uses the original OM35D descriptor, without a room,
OMS index, key or handle permission rule.

At timer0 or a negative signed timer, the next original call is1C6898 on the
embedded990 service (then1C7D50, active hitarea, effect4A, facing and CORE106).
These active services remain unsupported. The boundary moves precisely to
1C6898 before decrement, effects, sound or activation writes. Positive later
phases and other main/substates retain their existing boundaries.

The QA-only OM35D failure summary records the exact source line, descriptor
identity/bytes, factory and registration state, timer/selection, MT cursor,
typed object/player positions and activation fields. It emits only on failure
and does not change ordinary behavior. Initial observation used rawF0 instead
of the typed alias for object position; subsequent code fixes that diagnostic.
The archived first position field must not be treated as the real origin.

The actual factory fixture verifies the countdown in three rooms, the5m
horizontal and vertical boundaries, one decrement per invocation, completed
call idempotence, no extra MT, and timer1->0 followed by a stable1C6898 retry.
The old frame module fails the new regression. Existing initializer and waiting
object tests remain in the focused group. Private evidence and exact replay
results are archived in `.work/verification/registered-om35d-proximity-dec02`.

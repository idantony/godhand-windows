# Ordinary frontier summaries

`GODHAND_TRACE_NATIVE_INPUT=1`, already supported by the ordinary zero-argument
launcher, also enables `NATIVE_FRONTIER` JSON when either of the two enemy Take
admission guards at `0020A7E0` actually rejects a call. There is no new launch
argument, QA build requirement, altered admission, simulated input or per-frame
failure polling. With the variable absent or different from `1`, no new summary
is emitted. The standalone `--trace-native-input` argument by itself does not
set this environment variable.

The guards are `direct_player_hit.rank_or_mode` and
`gh_enemy202_hit.reaction_state`. A record includes the caller/file/line, handler
cursor (`stage`), rank, Work clock/room, receiver/source/player views, and the
contact parameters. `call_effect` is the retained continuation effect, distinct
from the current Take `contact.effect`. `manager` is the same Init enemy-manager
word at +514; `receiver_guard_fields.item560` is its raw item field, not a
dereferenced item object. Unknown values remain null. State/phase/variant, original vtable and position **bits**
come from the existing actor workspaces. Receiver handle comes from its typed
entry. This adds no actor registry or guest-pointer dump. `receiver.phase` is
an actor state byte; `stage` is the damage-call continuation cursor.

Unavailable handles, short/absent views and fields whose role is not established
are JSON `null`. In particular, a player's `+640` target field is never labeled
as an enemy stamp, and a player's `+564` is not labeled as enemy dependency.
A source/player handle is left unknown unless the source is the same known
receiver. Zero remains a real measured value when the corresponding typed field
is available. The snapshot does not establish PS2 hardware equivalence or that
an attack's partial damage handling completed.

The serializer is bounded and emits one complete line, preserving errno. It
reads integer bits only and does not mutate actor/contact memory, call RNG,
resume a handler or change its returned frontier/status. Existing QA source-stop
markers retain the actual caller and source line. Other uninstrumented guards
remain uninstrumented; absence of this record does not prove no frontier.

Focused verification:

```powershell
python -B -m unittest discover -s tests/tools -p test_native_frontier_summary.py -v
```

The discovered tests compile a small ordinary C fixture into a temporary
`.work/tool-tests` directory using the existing Zig toolchain. They check opt-in,
zero-frontier silence, two guard identities at one PC, short/unknown fields,
player-role safety, JSON escaping and unchanged actor/contact bytes/errno.
The production damage translation unit is also compiled in ordinary and QA
modes for the private acceptance. No GPU or fixed build slot is required.

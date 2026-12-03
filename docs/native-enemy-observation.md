# Read-only ordinary enemy observations

Set `GODHAND_TRACE_NATIVE_ENEMIES=1` only for a bounded test process. The
ordinary Windows program emits `NATIVE_ENEMY_STATE` after each completed host
update, followed by `NATIVE_ENEMY_ROSTER` with the count and query status.
Without this exact setting it does not enumerate enemies or emit these records.
The option does not enable input injection, alter volume, or change game state.

Identify an actor by process, `room_epoch`, and `handle`. The epoch advances
after each successful room-pool initialization, including re-entry into the
same room. Registration handles increase within that lifetime; physical slots
and entry stamps can be reused. Never join samples using stamp alone. A missing
actor is not evidence of death, and an unsuccessful roster query is not an
empty roster. Registry lookup precedes every actor dereference.

`hp` is the actor's current HP at +54A; `position_bits` are the three unmodified
binary32 coordinates. Kind, dependency, entry stamp, and the three action-state
bytes describe the same registered actor. HP changes establish only that
actor's measured HP change. This observer does not attribute an attacker or
assert a successful Take: that requires separate published hit-source evidence.
The ordinary input trace and real backbuffer capture remain separate evidence.

`yaw_bits`, `actor_flags`, and `cooldown_bits` copy the actor's original +104,
+250, and +54C fields. The roster's `player_yaw_bits` comes from the existing
host snapshot. These are raw observations, not an assertion of vulnerability,
activation, facing alignment, or a valid hitbox. Route-specific QA must establish
those meanings from its original caller and actual motion evidence.

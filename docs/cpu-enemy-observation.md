# Bounded CPU enemy observations

`replay-startup-cpu-case.py --observe-enemies FIRST_TICK LAST_TICK` explicitly enables an inclusive1-based post-tick observation window. End must not exceed the requested replay cap. Default is off. The CPU probe accepts the same tail option; it cannot enable this observation through an environment variable. The standard runner strips any inherited reference option and removes GODHAND_TRACE_NATIVE_ENEMIES before launch. Requested bounds are recorded in launch.json.

The probe calls the existing read-only gh_startup_host_observe_enemies after snapshotting each tick. The small shared formatter is exactly the ordinary Windows NATIVE_ENEMY_STATE/NATIVE_ENEMY_ROSTER format, including room_epoch/handle/stamp/HP/state/position_bits, enemy yaw and Gene player_yaw_bits. No input polling, simulation, resource loading, actor mutation or timestep advancement is added. Ordinary Windows retains its existing explicit trace environment behavior.

verification.json records reached ticks, actor rows and whether the entire requested window was reached. Every reached tick requires exactly one successful roster, exact actor count, distinct handles and matching tick/room/epoch. Missing/duplicate/outside-window/error rows fail verification. Early real stops are reported incomplete, not fabricated as an empty roster. Identity is process+room_epoch+handle; stamp alone is not identity. An HP difference does not prove its attacker or cause.

Example: use the existing archived CPU receipt, original reference/profile/movie/sound schedules and strict comparison arguments, then append `--observe-enemies 9950 10097`. Keep all original raw/state/RNG/scene/save/media checks; observations are supplemental and never replace prefix verification. Compare an off run against an on run with the same executable/tape/schedules to prove read-only behavior.

Tests: tests/platform/test_startup_qa_enemy_observation.cpp exercises explicit parsing/default-off/invalid ranges plus shared output and empty roster; tests/tools/test_enemy_observation.py exercises roster boundaries/counts/identity/early-stop reports; existing CPU runner tests verify explicit argv/receipt, missing-output failure and no reference/environment inheritance.

The existing host API returns epoch0/count0 while the host is not RUNNING or services are absent. `zero_room_epoch_rosters` counts and first/last ticks are explicitly reported and are not proof that enemies disappeared. At a FRONTIER use the preceding live-epoch sample, not an inferred empty world. The tool does not bypass this existing owner/lifecycle guard.

Native portable focus: `tools/build-native.py --focus qa-enemy-observation --scratch PRIVATE` (no game/GPU execution). This fixture is also registered in the normal full native suite.

Verification streams every actual log line and rejects truncated lines. Only current-roster handles and constant-size window counters are retained; it never materializes the complete replay log or a list of all observed ticks.

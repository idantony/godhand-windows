# Bounded CPU enemy observations

`replay-startup-cpu-case.py --observe-enemies FIRST_TICK LAST_TICK` explicitly enables an inclusive1-based post-tick observation window. End must not exceed the requested replay cap. Default is off. The CPU probe accepts the same tail option; it cannot enable this observation through an environment variable. The standard runner strips any inherited reference option and removes GODHAND_TRACE_NATIVE_ENEMIES before launch. Requested bounds are recorded in launch.json.

The probe calls the existing read-only gh_startup_host_observe_enemies after snapshotting each tick. The small shared formatter is exactly the ordinary Windows NATIVE_ENEMY_STATE/NATIVE_ENEMY_ROSTER format, including room_epoch/handle/stamp/HP/state/position_bits, enemy yaw and Gene player_yaw_bits. No input polling, simulation, resource loading, actor mutation or timestep advancement is added. Ordinary Windows retains its existing explicit trace environment behavior.

QA builds also append one optional `resources` object to each `NATIVE_ENEMY_ROSTER` in this same bounded window. It contains Heat `max_bits/current_bits/peak_bits` (raw32, not evaluated floats), mode byte and level word; CoreSave raw32 money20/ledger_count24; Work610 `last_award_kind`; and player raw32 `event4f0/flags15f4`. No OM roster or per-actor copies are added. Host owner-thread, completed state4 and current initialized room/module/pools are required; absent Init/Work/full save makes `known:false` with null data. An unready/short player independently has `player_known:false,player:null`. Known zero is a real zero, not an availability test.

The QA formatter preserves the caller's complete FEnv and errno around getters and output. Getters only copy integer/raw bytes. Parser validation accepts historical rosters without `resources`; when present it checks every reached roster, strict booleans/raw unsigned widths and known/null consistency. The verification summary counts known/unknown samples. A sampled Heat, money or event change does not establish pickup completion or its cause; keep the existing input/state checks and original benefit/source evidence.

verification.json records reached ticks, actor rows and whether the entire requested window was reached. Every reached tick requires exactly one successful roster, exact actor count, distinct handles and matching tick/room/epoch. Missing/duplicate/outside-window/error rows fail verification. Early real stops are reported incomplete, not fabricated as an empty roster. Identity is process+room_epoch+handle; stamp alone is not identity. An HP difference does not prove its attacker or cause.

Example: use the existing archived CPU receipt, original reference/profile/movie/sound schedules and strict comparison arguments, then append `--observe-enemies 9950 10097`. Keep all original raw/state/RNG/scene/save/media checks; observations are supplemental and never replace prefix verification. Compare an off run against an on run with the same executable/tape/schedules to prove read-only behavior.

Tests: tests/platform/test_startup_qa_enemy_observation.cpp exercises explicit parsing/default-off/invalid ranges plus shared output and empty roster; tests/tools/test_enemy_observation.py exercises roster boundaries/counts/identity/early-stop reports; existing CPU runner tests verify explicit argv/receipt, missing-output failure and no reference/environment inheritance.

The existing host API returns epoch0/count0 while the host is not RUNNING or services are absent. `zero_room_epoch_rosters` counts and first/last ticks are explicitly reported and are not proof that enemies disappeared. At a FRONTIER use the preceding live-epoch sample, not an inferred empty world. The tool does not bypass this existing owner/lifecycle guard.

Native portable focus: `tools/build-native.py --focus qa-enemy-observation --scratch PRIVATE` (no game/GPU execution). This fixture is also registered in the normal full native suite.

Verification streams every actual log line and rejects truncated lines. Only current-roster handles and constant-size window counters are retained; it never materializes the complete replay log or a list of all observed ticks.

## R102 room events

Append `--observe-r102-room 3588 3630` to a CPU replay to capture the room counter around a knockout. The range is inclusive and can be combined with `--observe-enemies`. Both options default to off. Each reached tick has one `QA_R102_ROOM_POST` line in `stderr.log`, paired with its native state. The verification report includes the first and last rows, field change counts and unavailable sample counts.

`completed` describes the scheduler tick. `room_known` requires a complete tick and the active R102 room page, module and object pools. With that owner, `defeats` reads the room counter, `dead2` and `dead16` query the registered stamps, and `door_bit29` reads the room flag. `area15_known` indicates whether the AT object with ID 0F supplied its inside flag. Unavailable fields are JSON `null`. A true door flag alone does not establish that the player entered the next room.

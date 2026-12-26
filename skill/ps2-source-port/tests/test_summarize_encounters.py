import json
from pathlib import Path
import runpy
import unittest

audit = runpy.run_path(str(Path(__file__).resolve().parents[1] /
                           "scripts" / "summarize-encounters.py"))["audit"]


def actor(tick, hp, **changes):
    data = dict(tick=tick, hp=hp, room=0x203, room_epoch=19, stamp=1, handle=100, dependency=520)
    data.update(changes)
    return b"NATIVE_ENEMY_STATE " + json.dumps(data).encode("ascii")






class PrivateR501AssistanceTests(unittest.TestCase):
    def test_checkpoint_join_and_room_reset_are_not_doors_or_hp_defeats(self):
        rows = [actor(1, 50, room=0x501), b"LAB_LONG103_STAGE2_JOIN tick=686 room=20",
                actor(2, 0, room=0x501), b"LAB_RESET target=501 handle=3 bytes=5712 old_enemies=0"]
        report = audit(rows)
        self.assertEqual(report["checkpoint_join_controls"], [dict(tick=686, reported_room="R020")])
        self.assertEqual(report["room_reset_controls"], [dict(room="R501", handle=3, bytes=5712, old_enemies=0)])
        self.assertEqual(report["consecutive_zero_hp"], 0)
        self.assertEqual(report["door_attempts"], 0)
        for bad in (b"LAB_RESET target=0 handle=3 bytes=5712 old_enemies=0",
                    b"LAB_LONG103_STAGE2_JOIN tick=4294967296 room=20"):
            with self.assertRaises(ValueError):
                audit([bad])

    def test_controller_fire_hit_and_settlement_have_separate_evidence(self):
        fire = (b"QA_R501_BLIND_FIRE clock=83123 hits=14 flight=52 error=0.4 "
                b"pitch=-0.128 yaw=0.05 stick=128,128")
        hit = b"QA_R501_BLIND_HIT clock=83175 before=14 after=15 handle=224"
        score = b"QA_R501_BLIND_SCORE clock=83620 hits=15 won=1 result=2500 award=2500"
        report = audit([fire, hit, score])
        self.assertFalse(report["r501_cannon_assists"])
        self.assertEqual(report["r501_cannon_inputs"][0]["hits"], 14)
        self.assertEqual(report["r501_cannon_hits"][0]["after"], 15)
        self.assertEqual(report["r501_cannon_results"][0]["score"], 2500)
        self.assertFalse(audit([fire])["r501_cannon_hits"])
        self.assertFalse(audit([hit])["r501_cannon_results"])
        for invalid in (fire.replace(b"128,128", b"256,0"), hit.replace(b"14", b"13"),
                        score.replace(b"won=1", b"won=2")):
            with self.assertRaises(ValueError):
                audit([invalid])

    def test_assisted_cannon_placement_stays_distinct_from_victory(self):
        marker = (b'QA_R501_AUTO_CANNON_PLACE {"room":1281,"work_clock":82160,"slot":0,'
                  b'"handle":224,"before":0,"ship_state":2,"position_bits":[10,11,12]}')
        report = audit([marker])
        self.assertEqual(report["r501_cannon_assists"][0]["stage"], "PLACE")
        self.assertFalse(report["r501_victory_controls"])
        with self.assertRaises(ValueError):
            audit([marker.replace(b"1281", b"1282")])

    def test_forced_boss_clear_and_drift_cannot_count_as_damage(self):
        marker = b"QA_R803_FORCE_BATTLE_CLEAR count=3"
        drift = b"PRIVATE_SIDE_READY_MISMATCH local=695 source=93128 mt=459/507 clock=93114/93128"
        for control in (marker, drift):
            report = audit([actor(1, 100, room=0x803), control, actor(2, 0, room=0x803)])
            self.assertEqual(report["consecutive_zero_hp"], 0)
        report = audit([marker, drift])
        self.assertEqual(report["r803_battle_clear_controls"], [dict(room="R803", live_before=3)])
        self.assertEqual(report["checkpoint_ready_mismatches"][0]["expected_clock"], 93128)
        for invalid in (marker + b"00", marker + b" trailing", drift[:-5] + b"bad"):
            with self.assertRaises(ValueError):
                audit([invalid])

    def test_simultaneous_hp_edits_require_a_matching_live_instance(self):
        before = [actor(1, 100 + i, room=0x803, stamp=i, handle=i + 1) for i in range(3)]
        edits = [f"QA_R803_LOW_HP id={i} before={100+i} applied=1".encode() for i in range(3)]
        def frame(tick, hp):
            return [actor(tick, hp, room=0x803, stamp=i, handle=i + 1) for i in range(3)]
        report = audit(before + edits + frame(2, 1) + frame(3, 0))
        self.assertEqual(len(report["hp_assisted_transitions"]), 3)
        self.assertEqual([v["observed_tick"] for v in report["r803_hp_controls"]], [2] * 3)
        self.assertFalse(report["r803_battle_clear_controls"])
        for rows in (frame(3, 1) + frame(4, 0), frame(2, 1) + frame(3, 20) + frame(4, 0),
                     frame(2, 1) + frame(4, 1) + frame(5, 0)):
            self.assertFalse(audit(before + edits + rows)["hp_assisted_transitions"])
        for bad in (b"id=3 before=1 applied=1", b"id=1 before=0 applied=1", b"id=2 before=20 applied=0"):
            with self.assertRaises(ValueError):
                audit([b"QA_R803_LOW_HP " + bad])

    def test_guard_spawn_and_zero_alive_events_are_not_kills_or_door_callbacks(self):
        def edit(**changes):
            obj = dict(room=1281, work_clock=83804, stamp=1, dependency=514, before=170, after=1, state=256)
            obj.update(changes)
            return b"QA_R501_ENEMY_HP1 " + json.dumps(obj).encode()
        clear = b'QA_R501_BATTLE_NATIVE_CLEAR {"room":1281,"work_clock":84104,"native_alive":0}'
        rows = [actor(1, 170, room=0x501), edit(), actor(2, 0, room=0x501, handle=101), clear]
        report = audit(rows)
        self.assertEqual(report["r501_hp_controls"][0]["before"], 170)
        self.assertEqual(report["r501_zero_alive_observations"][0]["clock"], 84104)
        self.assertFalse(report["r501_battle_clear_controls"])
        self.assertEqual((report["consecutive_zero_hp"], report["door_attempts"]), (0, 0))
        for bad in (edit(stamp=4), edit(dependency=535), edit(before=False), edit(after=0),
                    clear.replace(b'":0}', b'":1}')):
            with self.assertRaises(ValueError):
                audit([bad])

    def test_clear_cannot_lend_stale_live_samples_to_a_door(self):
        state = b"QA_NATIVE_STATE " + json.dumps(dict(tick=1, room=0x501, state=4)).encode()
        report = audit([actor(1, 170, room=0x501), state,
                        b"QA_R501_FORCE_BATTLE_CLEAR count=1",
                        b"LAB_JMP room=501 jump=1 t=1", b"LAB_4 door callback ret=0 pc=0"])
        self.assertEqual(report["door_attempts"], 1)
        self.assertNotIn("positive_hp_stamps", report["door_observations"][0])
        self.assertEqual(report["consecutive_zero_hp"], 0)

    def test_reference_r501_sample_marker_matrix(self):
        # Reduced marker fixtures from3995/3996/4002/4003/4004; no private paths.
        slot0 = b"PRIVATE_R501_SHIP_BIT bit=0"
        slot1 = b"PRIVATE_R501_SHIP_BIT bit=1"
        win = b"PRIVATE_R501_WIN ship clear 15"
        pull = b"PRIVATE_R501_PULL open lever through original 1A4E00"
        clear = b"QA_R501_FORCE_BATTLE_CLEAR count=4"
        cases = [
            (3995, [slot1, pull, win], 3, 2, (1, 0, 0)),
            (3996, [slot0, clear, b"LAB_EVENT_CUT 2 rows=2"], 0, 0, (0, 1, 0)),
            (4002, [slot1, pull, win, b"LAB_EVENT_CUT 3 rows=5"], 8, 7, (1, 0, 0)),
            (4003, [slot0, clear, b"LAB_EVENT_CUT 2 rows=2", b"LAB_EVENT_CUT 5 rows=11"], 0, 0, (0, 1, 0)),
            (4004, [slot1, pull, win, clear, b"QA_R501_SKIP_EVENT 5a", b"QA_R501_SKIP_EVENT 5b"], 4, 3, (1, 1, 2)),
        ]
        for sample, controls, pads, rels, counts in cases:
            with self.subTest(sample=sample):
                controls = controls + [b"LAB_ROOM_PAD room=501 tick=1047 offset=360 mask=1000"] * pads
                controls += [b"LAB_REL_INPUT room=501 tick=1085 age=360 mask=1000"] * rels
                report = audit(controls)
                self.assertEqual(tuple(len(report[key]) for key in (
                    "r501_victory_controls", "r501_battle_clear_controls", "r501_event_skip_controls")), counts)
                self.assertEqual(len(report["r501_task_slot_controls"]), 1)
                self.assertEqual((len(report["scripted_room_inputs"]), len(report["scripted_rel_inputs"])), (pads, rels))
                self.assertEqual((report["consecutive_zero_hp"], report["door_attempts"]), (0, 0))

    def test_each_override_is_separate_and_does_not_create_hp_or_doors(self):
        report = audit([b"PRIVATE_R501_SHIP_BIT bit=1",
                        b"PRIVATE_R501_PULL open lever through original 1A4E00",
                        b"PRIVATE_R501_WIN ship clear 15", b"QA_R501_FORCE_BATTLE_CLEAR count=4",
                        b"QA_R501_SKIP_EVENT 5a", b"QA_R501_SKIP_EVENT 5b"])
        self.assertEqual(report["r501_task_slot_controls"], [dict(room="R501", word="task_slot68", value=1)])
        self.assertEqual(report["r501_lever_controls"], [dict(room="R501", entry="001A4E00")])
        self.assertEqual(report["r501_victory_controls"], [dict(room="R501", forced_ship_count=15)])
        self.assertEqual(report["r501_battle_clear_controls"], [dict(room="R501", live_before=4)])
        self.assertEqual([x["event"] for x in report["r501_event_skip_controls"]], ["5A", "5B"])
        for key in ("masked_rows", "consecutive_zero_hp", "door_attempts", "indexed_jump_attempts"):
            self.assertEqual(report[key], 0)
        self.assertEqual(report["transitions"], [])

    def test_forced_clear_breaks_hp_chain_but_other_rooms_still_count(self):
        report = audit([actor(1, 10, room=0x501), actor(1, 10, room=0x203),
                        b"QA_R501_FORCE_BATTLE_CLEAR count=1",
                        actor(2, 0, room=0x501), actor(2, 0, room=0x203)])
        self.assertEqual(report["consecutive_zero_hp"], 1)
        self.assertEqual(report["transitions"][0]["room"], "R203")

    def test_private_gondola_dispatch_is_not_a_second_door_attempt(self):
        report = audit([b"QA_GONDOLA_ACTION room=800 jump=7 event=328 handler=2c2138"])
        self.assertEqual(report["private_action_dispatches"],
                         [dict(room="R800", jump=7, event="0328", handler="002C2138")])
        self.assertEqual(report["door_attempts"], 0)
        self.assertEqual(report["consecutive_zero_hp"], 0)

    def test_effect_cut_observation_is_not_a_skip_or_door(self):
        report = audit([b"LAB_EVENT_CUT 5 rows=11", b"LAB_SKIP_CUT_FX room=501 cut=5 row=2 class=12",
                        b"LAB_AMBIENT_SKIP room=501",
                        b"PRIVATE_INDEXED room=501 jump=1 status=0 frontier=0"])
        self.assertEqual(report["event_effect_cut_observations"], [dict(cut=5, rows=11)])
        self.assertEqual(report["effect_skip_controls"], [dict(room="R501", cut=5, row=2, effect_class=0x12)])
        self.assertEqual(report["ambient_skip_controls"], [dict(room="R501")])
        self.assertEqual(report["r501_event_skip_controls"], [])
        self.assertEqual(report["door_attempts"], 0)

    def test_scripted_inputs_remain_separate_from_scripted_doors(self):
        report = audit([b"LAB_ROOM_PAD room=501 tick=1047 offset=360 mask=1000",
                        b"LAB_REL_INPUT room=501 tick=1085 age=360 mask=1000"])
        self.assertEqual(report["scripted_room_inputs"], [dict(room="R501", tick=1047, offset=360, mask=4096)])
        self.assertEqual(report["scripted_rel_inputs"], [dict(room="R501", tick=1085, age=360, mask=4096)])
        self.assertEqual(report["door_attempts"], 0)

    def test_sweep_hp_and_aim_are_explicit_and_keep_instance_provenance(self):
        hp = b"LAB_SWEEP_HP room=501 t=2 id=0 hp=170 set=1"
        aim = b"LAB_SWEEP_AIM room=501 t=2 id=0 gap=40 attempt=1"
        report = audit([actor(1, 170, room=0x501, stamp=0), hp, aim,
                        actor(2, 1, room=0x501, stamp=0), actor(3, 0, room=0x501, stamp=0)])
        self.assertEqual(len(report["sweep_hp_controls"]), 1)
        self.assertEqual(len(report["sweep_aim_controls"]), 1)
        self.assertEqual(report["hp_assisted_transitions"], report["transitions"])
        changed = audit([actor(1, 170, room=0x501, stamp=0), hp,
                         actor(2, 1, room=0x501, stamp=0, handle=101),
                         actor(3, 0, room=0x501, stamp=0, handle=101)])
        self.assertEqual(changed["hp_assisted_transitions"], [])

    def test_player_health_lock_and_unclassified_helpers_are_not_natural_hits(self):
        data = dict(room=0x501, work_clock=5, hp_before=1, hp_stock=0, hp_after=1)
        report = audit([b"PRIVATE_ASSIST_HP " + json.dumps(data).encode(),
                        b"AGENT_FORCE_EXIT room=501", b"LAB_SKIP_SOUND room=501"])
        self.assertEqual(report["player_health_assists"], [data])
        self.assertEqual(len(report["unclassified_private_assistance"]), 2)
        self.assertEqual(report["player_hit_checks"], [])
        self.assertEqual(report["door_attempts"], 0)

    def test_repeated_markers_are_preserved_and_malformed_controls_rejected(self):
        marker = b"QA_R501_FORCE_BATTLE_CLEAR count=0"
        self.assertEqual(len(audit([marker, marker])["r501_battle_clear_controls"]), 2)
        invalid = [b"QA_R501_FORCE_BATTLE_CLEAR count=65", b"QA_R501_FORCE_BATTLE_CLEAR count=-1",
                   b"PRIVATE_R501_WIN ship clear 14", b"PRIVATE_R501_PULL open lever",
                   b"PRIVATE_R501_SHIP_BIT bit=2", b"QA_R501_SKIP_EVENT 5c",
                   b"LAB_ROOM_PAD room=501 tick=1 age=3 mask=1000",
                   b"LAB_REL_INPUT room=0 tick=1 age=3 mask=1000",
                   b"LAB_SWEEP_HP room=501 t=1 id=63 hp=10 set=1",
                   b"LAB_SWEEP_AIM room=501 t=1 id=0 gap=501 attempt=1",
                   b"LAB_SKIP_CUT_FX room=501 cut=0 row=0 class=40",
                   b"LAB_EVENT_CUT 2 rows=4294967296"]
        for line in invalid + [marker + b" extra=1", b"QA_R501_SKIP_EVENT"]:
            with self.subTest(line=line), self.assertRaises(ValueError):
                audit([line])


class LegacyNamedAssistanceTests(unittest.TestCase):
    def sample(self, room, tick=5):
        return b"QA_NATIVE_STATE " + json.dumps(dict(room=room, tick=tick, state=4)).encode()

    def test_old_flag_helpers_have_explicit_semantics_without_double_writes(self):
        report = audit([b"LAB_CLEAR_802 bypass two waves and EV31",
                        b"LAB_FLAGS room=802 old=00000000 flags=e0000000",
                        b"LAB_FLAGS room=404 old=00000000 flags=f8000000",
                        b"LAB_FACTORY_LAMPS doors=1 lamps=7",
                        b"LAB_FLAGS room=403 old=00000000 flags=c0000000",
                        b"LAB_FACTORY_BOSS_CLEAR 403"])
        self.assertEqual([r["room"] for r in report["legacy_combat_bypass_controls"]], ["R802", "R403"])
        self.assertEqual(report["legacy_combat_bypass_controls"][0]["bypassed_event"], "31")
        self.assertEqual(report["legacy_lamp_bypass_controls"][0]["lamp_mask"], 7)
        self.assertNotIn("completed_lamps", report["legacy_lamp_bypass_controls"][0])
        self.assertEqual(len(report["room_flag_writes"]), 3)
        rooms = {"LAB_CLEAR_802": "R802", "LAB_FACTORY_BOSS_CLEAR": "R403", "LAB_FACTORY_LAMPS": "R404"}
        for marker, room in rooms.items():
            self.assertEqual(report["legacy_control_marker_counts"][marker],
                             dict(count=1, unit="marker_occurrences", by_room={room: 1}, overlaps_lab_flags=True))
        for key in ("consecutive_zero_hp", "door_attempts", "indexed_jump_attempts", "masked_rows"):
            self.assertEqual(report[key], 0)
        self.assertEqual(report["unclassified_private_assistance"], [])

    def test_uninstrumented_flag_helper_does_not_invent_a_lab_flags_write(self):
        report = audit([b"LAB_CLEAR_802 bypass two waves and EV31"])
        self.assertEqual(report["room_flag_writes"], [])
        self.assertEqual(report["legacy_control_marker_counts"]["LAB_CLEAR_802"]["count"], 1)

    def test_skip_and_route_lines_are_requests_not_successful_doors_or_skips(self):
        report = audit([self.sample(0x501), b"LAB_SKIP_REQUEST event=5a f=4.0 flags=180",
                        b"LAB_SKIP_REQUEST event=5a f=4.0 flags=180",
                        b"LAB_EVENT_CUT 5 rows=11", b"LAB_SHORT_700 skip towers to 26BC",
                        b"LAB_SKIP_STAFF R023 movie1 to fade"])
        self.assertEqual(report["legacy_route_bypass_requests"][0]["destination"], "R702")
        self.assertEqual(report["staff_skip_requests"][0]["room"], "R023")
        self.assertTrue(all(r["request_only"] for r in report["event_skip_requests"]))
        self.assertEqual(report["event_skip_requests"][0]["room"], "R501")
        self.assertEqual(report["event_skip_requests"][0]["room_basis"], "last_native_state")
        self.assertEqual(report["event_skip_requests"][0]["sample_tick"], 5)
        self.assertEqual(report["legacy_control_marker_counts"]["LAB_SKIP_REQUEST"]["count"], 2)
        self.assertEqual(report["r501_event_skip_controls"], [])
        self.assertEqual(report["door_attempts"], 0)
        self.assertEqual(report["consecutive_zero_hp"], 0)
        self.assertEqual(report["event_effect_cut_observations"], [dict(cut=5, rows=11)])
        self.assertEqual(report["unclassified_private_assistance"], [])

    def test_room_context_is_observed_not_guessed_or_carried_across_join(self):
        report = audit([b"LAB_SKIP_REQUEST event=31 f=0.0 flags=0", self.sample(0x802),
                        b"LAB_SKIP_REQUEST event=31 f=1.0 flags=0",
                        b"LAB_LONG103_STAGE2_JOIN tick=686 room=20",
                        b"LAB_SKIP_REQUEST event=31 f=2.0 flags=0"])
        self.assertEqual([r["room"] for r in report["event_skip_requests"]], [None, "R802", None])
        self.assertEqual(report["legacy_control_marker_counts"]["LAB_SKIP_REQUEST"]["by_room"],
                         {"unobserved": 2, "R802": 1})

    def test_combat_bypass_breaks_its_hp_chain_without_erasing_other_rooms(self):
        report = audit([actor(1, 10, room=0x802), actor(1, 10, room=0x203),
                        b"LAB_CLEAR_802 bypass two waves and EV31",
                        actor(2, 0, room=0x802), actor(2, 0, room=0x203)])
        self.assertEqual(report["consecutive_zero_hp"], 1)
        self.assertEqual(report["transitions"][0]["room"], "R203")

    def test_diagnostic_cut_alone_is_not_an_extra_control(self):
        report = audit([b"LAB_EVENT_CUT 5 rows=11"])
        self.assertTrue(all(row["count"] == 0 for row in report["legacy_control_marker_counts"].values()))
        self.assertEqual(report["event_skip_requests"], [])

    def test_known_malformed_or_impossible_legacy_forms_are_rejected(self):
        bad = [b"LAB_FACTORY_BOSS_CLEAR 402", b"LAB_FACTORY_BOSS_CLEAR 0",
               b"LAB_FACTORY_LAMPS doors=1 lamps=8", b"LAB_CLEAR_802 bypass two waves",
               b"LAB_SHORT_700 skip towers", b"LAB_SKIP_STAFF R024 movie1 to fade",
               b"LAB_SKIP_REQUEST event=5a f=nan flags=0", b"LAB_SKIP_REQUEST event=5a f=-1.0 flags=0",
               b"LAB_SKIP_REQUEST event=5a f=4294967296.0 flags=0",
               b"LAB_SKIP_REQUEST event=5a f=1.0 flags=100000000",
               b"LAB_SKIP_REQUEST event=5a f=1.0 flags=0 extra=1"]
        for line in bad:
            with self.subTest(line=line), self.assertRaises(ValueError):
                audit([line])
        for target in (b"401", b"403", b"406"):
            report = audit([b"LAB_FACTORY_BOSS_CLEAR " + target])
            self.assertEqual(report["legacy_combat_bypass_controls"][0]["room"], "R" + target.decode())


class DoorEvidenceTests(unittest.TestCase):
    jump = b"LAB_JMP room=803 jump=1 t=195 hdr=00000102"
    direct = b"LAB: direct 2C4510->1FFE60 indexed transition, no event"
    ok = b"LAB_4 door callback ret=0 pc=0"

    def sample(self, tick, room=0x803):
        return b"QA_NATIVE_STATE " + json.dumps(dict(tick=tick, room=room, state=4)).encode()

    def test_indexed_jump_tracks_live_slots_even_with_zero_predefeats(self):
        result = audit([b"LAB_DEFEATED room=803 count=3 mask=0",
                        actor(1, 70, room=0x803, stamp=2), self.sample(1),
                        actor(2, 1, room=0x803), actor(2, 0, room=0x803, stamp=2, handle=101),
                        self.sample(2), self.jump, self.direct, self.ok])
        self.assertEqual(result["indexed_jump_attempts"], 1)
        self.assertEqual(result["masked_rows"], 0)
        row, = result["door_observations"]
        self.assertEqual((row["sample_tick"], row["room_epoch"], row["positive_hp_stamps"]), (2, 19, [1]))
        self.assertEqual(result["consecutive_zero_hp"], 0)

    def test_module_replacement_and_player_position_are_independent_of_doors(self):
        report = audit([b"LAB_BYPASS_REL 501", b"LAB_BYPASS_REL 505", b"LAB_BYPASS_REL 501",
                        b"QA_ROOM_POSE room=800 t=68 xyz=32,36,0 yaw=-1.57", self.jump, self.ok])
        self.assertEqual(report["bypassed_modules"], ["R501", "R505", "R501"])
        self.assertEqual(report["scripted_poses"], [{"room": "R800", "tick": 68}])
        self.assertEqual(report["indexed_jump_attempts"], 0)
        for marker in (b"LAB_BYPASS_REL ?", b"QA_ROOM_POSE room=800 t=-1"):
            with self.assertRaises(ValueError):
                audit([marker])

    def test_script_flags_are_reported_even_when_no_enemies_were_premarked(self):
        report = audit([b"LAB_FLAGS room=603 old=00000000 flags=c0000000",
                        b"LAB_FLAGS room=603 old=c0000000 flags=c0000000",
                        b"QA_R600_FORCE_REINFORCEMENTS_CLEARED flags=60000080", self.jump, self.ok])
        self.assertEqual(report["room_flag_writes"], [
            dict(room="R603", before="00000000", after="C0000000"),
            dict(room="R603", before="C0000000", after="C0000000")])
        self.assertEqual(report["forced_reinforcement_clears"], [dict(room="R600", after="60000080")])
        self.assertEqual(report["masked_rows"], 0)
        self.assertEqual(report["consecutive_zero_hp"], 0)
        for marker in (b"LAB_FLAGS room=603 old=0 flags=00000000",
                       b"QA_R600_FORCE_REINFORCEMENTS_CLEARED flags=20000000"):
            with self.assertRaises(ValueError):
                audit([marker])

    def test_do_not_carry_stale_samples_to_another_door(self):
        report = audit([actor(1, 10, room=0x803), self.sample(1), self.sample(2), self.jump, self.ok])
        self.assertNotIn("positive_hp_stamps", report["door_observations"][0])
        self.assertEqual(report["indexed_jump_attempts"], 0)

    def test_unpaired_or_duplicate_indexed_jump_is_invalid(self):
        for lines in ([self.direct], [self.jump, self.direct, self.direct], [self.jump, self.ok, self.direct]):
            with self.assertRaises(ValueError):
                audit(lines)


class KeyGateSummaryTests(unittest.TestCase):
    @staticmethod
    def native(tick, room=0x701, state=4):
        return b"QA_NATIVE_STATE " + json.dumps(dict(tick=tick, room=room, state=state)).encode()

    def prefix(self, keys=3):
        return [self.native(1), f"LAB_KEY_LEDGER item=3e3 offset=68 now={keys}".encode(),
                f"LAB_GATE_PROGRESS tick=50 keys={keys} deposited=0 flags=0".encode(),
                f"LAB_GATE_PRESSED keys={keys}".encode()]

    def exit(self, start=3, room=0x704):
        return [self.native(start, state=5), self.native(start+1, room, 3), self.native(start+2, room)]

    def report(self, lines):
        return audit(lines)["key_gate_visits"]

    def test_deposit_and_later_native_exit_are_separate(self):
        deposited=b"LAB_GATE_PROGRESS tick=100 keys=0 deposited=3 flags=f0000000"
        lines=self.prefix()+[self.native(2), deposited]
        row=self.report(lines)[0]
        self.assertTrue(row["deposit_confirmed"])
        self.assertNotIn("subsequent_native_room_change",row)
        row=self.report(lines+self.exit())[0]
        self.assertEqual(row["subsequent_native_room_change"],dict(room="R704",tick=5))
        self.assertEqual([r["now"] for r in row["ledger"]],[3])

    def test_partial_deposit_missing_press_or_ready_bit_never_pass(self):
        for lines in [self.prefix(2)+[b"LAB_GATE_PROGRESS tick=100 keys=0 deposited=2 flags=30000000"],
                      self.prefix()[:-1]+[b"LAB_GATE_PROGRESS tick=100 keys=0 deposited=3 flags=f0000000"],
                      self.prefix()+[b"LAB_GATE_PROGRESS tick=100 keys=0 deposited=3 flags=70000000"],
                      self.prefix()+[b"LAB_GATE_PROGRESS tick=100 keys=1 deposited=3 flags=f0000000"],
                      [self.native(1),b"LAB_GATE_PRESSED keys=3",b"LAB_GATE_PROGRESS tick=100 keys=0 deposited=3 flags=f0000000"]]:
            row=self.report(lines+self.exit())[0]
            self.assertFalse(row["deposit_confirmed"])
            self.assertNotIn("subsequent_native_room_change",row)

    def test_duplicates_do_not_count_pickups_or_consume_receipt(self):
        progress=b"LAB_GATE_PROGRESS tick=100 keys=0 deposited=3 flags=f0000000"
        prefix=self.prefix();lines=prefix+[prefix[1],prefix[-1],self.native(2),progress,progress,
               b"LAB_GATE_PRESSED keys=0",b"LAB_GATE_PRESSED keys=0"]+self.exit()
        row=self.report(lines)[0]
        self.assertEqual(len(row["ledger"]),1)
        self.assertEqual(len(row["presses"]),2)
        self.assertEqual(len(row["progress"]),2)
        self.assertTrue(row["deposit_confirmed"])
        self.assertIn("subsequent_native_room_change",row)

    def test_same_room_reload_and_second_visit_do_not_inherit(self):
        lines=self.prefix()+[self.native(2),b"LAB_GATE_PROGRESS tick=100 keys=0 deposited=3 flags=f0000000"]
        lines+=self.exit(room=0x701)+[b"LAB_GATE_PRESSED keys=0"]+self.exit(start=6)
        rows=self.report(lines)
        self.assertEqual(len(rows),2)
        self.assertTrue(rows[0]["deposit_confirmed"])
        self.assertFalse(rows[1]["deposit_confirmed"])
        self.assertTrue(all("subsequent_native_room_change" not in r for r in rows))

    def test_progress_clock_conflict_and_tick_rewind_break_continuity(self):
        for suffix in [[b"LAB_GATE_PROGRESS tick=50 keys=0 deposited=3 flags=f0000000"],
                       [self.native(0),b"LAB_GATE_PROGRESS tick=100 keys=0 deposited=3 flags=f0000000"]]:
            rows=self.report(self.prefix()+suffix+self.exit())
            self.assertTrue(all(not r["deposit_confirmed"] for r in rows))

    def test_room_switch_without_native_load_does_not_claim_gate_exit(self):
        lines=self.prefix()+[self.native(2),b"LAB_GATE_PROGRESS tick=100 keys=0 deposited=3 flags=f0000000",
                             self.native(3,0x704)]
        self.assertNotIn("subsequent_native_room_change",self.report(lines)[0])

    def test_gate_fields_are_strict_and_other_items_do_not_become_keys(self):
        for bad in [b"LAB_KEY_LEDGER item=3e3 offset=68 now=-1",
                    b"LAB_KEY_LEDGER item=3e3 offset=68 now=65536",
                    b"LAB_GATE_PROGRESS tick=10 keys=3 deposited=4 flags=f0000000",
                    b"LAB_GATE_PROGRESS tick=10 keys=3 deposited=0 flags=100000000",
                    b"LAB_GATE_PRESSED keys=3 extra=1",
                    b"LAB_GATE_PRESSED keys=True"]:
            with self.assertRaises(ValueError): audit([self.native(1),bad])
        rows=self.report([self.native(1),b"LAB_KEY_LEDGER item=3e2 offset=68 now=3",b"LAB_GATE_PRESSED keys=3"])
        self.assertEqual(rows[0]["ledger"],[])
        self.assertFalse(rows[0]["deposit_confirmed"])


class EncounterSummaryTests(unittest.TestCase):
    lethal = b"LAB_PL_HP room=203 mode=2 before=1 damage=18 after=0 applied=0"

    @staticmethod
    def state(tick, phase, hp):
        return b"QA_NATIVE_STATE " + json.dumps(
            dict(tick=tick, room=0x203, state=phase, player=[hp])).encode("ascii")

    def test_boss_reduction_requires_a_continuous_instance(self):
        edit = b"LAB_BOSS_HP room=203 before=4000 applied=1"
        prefix = [actor(1, 4000, stamp=0), edit, actor(2, 1, stamp=0)]
        good = audit(prefix + [actor(3, 1, stamp=0), actor(4, 0, stamp=0)])
        self.assertEqual(good["boss_hp_reductions"], [
            dict(room="R203", before=4000, applied=1, observed_tick=2, zero_tick=4)])
        self.assertEqual(good["forced_live_finishes"], [])
        for suffix in ([actor(4, 0, stamp=0)], [actor(3, 0, stamp=0, handle=101)],
                       [actor(3, 0, stamp=0, room_epoch=20)],
                       [actor(3, 6, stamp=0), actor(4, 0, stamp=0)],
                       [b"LAB_FINISH_LIVE room=203 frames=4 hp=1 state=001",
                        actor(3, 0, stamp=0)]):
            self.assertNotIn("zero_tick", audit(prefix + suffix)["boss_hp_reductions"][0])
        mismatch = audit([actor(1, 3999, stamp=0), edit, actor(2, 1, stamp=0)])
        self.assertNotIn("observed_tick", mismatch["boss_hp_reductions"][0])
        with self.assertRaises(ValueError):
            audit([actor(1, 4000), edit.replace(b"applied=1", b"applied=0")])

    def test_restart_requires_reload_and_fresh_enemy(self):
        rows = [actor(1, 88), self.lethal, self.state(2, 4, 0), self.state(3, 5, 0),
                self.state(4, 3, 100), self.state(5, 4, 100)]
        self.assertEqual(audit(rows)["same_room_restarts"], 0)
        self.assertEqual(audit(rows + [actor(5, 88)])["same_room_restarts"], 0)
        report = audit(rows + [actor(5, 88, room_epoch=20)])
        self.assertEqual(report["same_room_restarts"], 1)
        self.assertEqual(report["player_hit_checks"][0]["restored_hp"], 100)
        self.assertEqual(report["consecutive_zero_hp"], 0)
        for interruption in (self.state(3, 4, 1), b"LAB_JMP room=203 jump=1 t=65"):
            trace = rows[:3] + [interruption] + rows[3:] + [actor(5, 88, room_epoch=20)]
            self.assertEqual(audit(trace)["same_room_restarts"], 0)

    def test_locked_damage_keeps_computed_result_separate(self):
        hit = b"LAB_PL_HP room=804 mode=1 before=100 damage=41 after=59 applied=100"
        report = audit([hit])
        self.assertEqual(report["player_hit_checks"][0]["computed"], 59)
        self.assertEqual(report["same_room_restarts"], 0)
        with self.assertRaises(ValueError):
            audit([hit.replace(b"applied=100", b"applied=59")])

    def test_rejected_and_missing_callbacks_survive_later_success(self):
        jump = b"LAB_JMP room=804 jump=1 t=65 hdr=00000102"
        summary = audit([jump, b"LAB_4 door callback ret=3 pc=2c2078", jump, jump,
                         b"LAB_4 door callback ret=0 pc=0"])
        self.assertEqual(summary["door_attempts"], 3)
        self.assertEqual([r["result"] for r in summary["failed_or_unanswered_doors"]], [3, None])
        self.assertEqual(summary["failed_or_unanswered_doors"][0]["pc"], "002C2078")

    def test_forcing_live_result_is_recorded_separately(self):
        summary = audit([actor(1, 4000), b"LAB_FINISH_LIVE room=203 frames=26 hp=4000 state=10100"])
        self.assertEqual(summary["forced_live_finishes"],
                         [dict(room="R203", frames=26, hp=4000, state="00010100")])
        self.assertEqual((summary["masked_rows"], summary["consecutive_zero_hp"]), (0, 0))

    def test_disallow_malformed_control_records(self):
        for line in (b"LAB_JMP room=20", b"LAB_FINISH_LIVE room=703", b"LAB_4 door callback ret=0 pc=0"):
            with self.assertRaises(ValueError):
                audit([actor(1, 100), line])

    def test_masks_count_only_present_slots(self):
        first = b"LAB_DEFEATED room=206 count=24 mask=ffffffffffffffff\r\n"
        other = b"LAB_DEFEATED room=400 count=7 mask=7e\n"
        result = audit([first, first, other, actor(1, 1), actor(2, 0), actor(3, 0)])
        self.assertEqual(result["masked_rows"], 54)
        self.assertEqual(result["distinct_room_rows"], 30)
        self.assertEqual(result["masked_by_room"], {"R206": 48, "R400": 6})
        self.assertEqual(result["consecutive_zero_hp"], 1)
        self.assertEqual(result["transitions"][0]["tick"], 2)

    def test_requires_consecutive_identical_actor(self):
        for name in ("room", "room_epoch", "handle", "stamp", "dependency"):
            result = audit([actor(1, 1), actor(2, 0, **{name: 9})])
            self.assertFalse(result["transitions"])
        self.assertFalse(audit([actor(1, 1), actor(3, 0)])["transitions"])

    def test_observations_survive_repeated_visits_and_sparse_stamps(self):
        mask = b"LAB_DEFEATED room=203 count=4 mask=0"
        result = audit([mask, actor(1, 4, stamp=63), actor(2, 3, stamp=63), mask,
                        actor(3, 3, stamp=63, room_epoch=20), actor(3, 1, stamp=7),
                        actor(4, 1, room=0x608)])
        visits = result["observed_by_room"]
        self.assertEqual(visits["R203"], dict(placements=8, masked=0, samples=4, stamps=[7, 63]))
        self.assertIsNone(visits["R608"]["placements"])
        self.assertEqual(result["unmasked_without_samples"], [])

    def test_open_visit_with_no_enemy_samples_is_visible(self):
        result = audit([b"LAB_DEFEATED room=702 count=12 mask=0",
                        b"LAB_DEFEATED room=701 count=0 mask=0",
                        b"LAB_DEFEATED room=703 count=1 mask=1"])
        self.assertEqual(result["unmasked_without_samples"], ["R702"])
        self.assertEqual(result["observed_by_room"]["R702"]["stamps"], [])

    def test_wave_marks_are_separate_from_defeats_and_door_callbacks(self):
        rows = [b"LAB_SHORT_702 skip waves and invoke F58", b"LAB_WAVE 0",
                b"LAB_WAVE_LIVE 0 222", b"LAB_WAVE_LIVE 1 766",
                b"LAB_WAVE_ADX 25 fast 1", b"LAB_WAVE_END 11 suspended=1",
                b"LAB_702_ACTION enabled=1 handle=4", b"LAB_MT_REPLAY 703 413",
                b"LAB_NEAR room=703 distance=5.10", actor(1, 10), actor(2, 10)]
        report = audit(rows)
        skipped, assisted = report["r702_wave_visits"]
        self.assertTrue(skipped["shortcut"])
        self.assertEqual(assisted["marked"], [0, 1, 11])
        self.assertTrue(assisted["exit_enabled"])
        self.assertEqual(report["consecutive_zero_hp"], 0)
        self.assertEqual(report["door_attempts"], 0)
        self.assertEqual(report["rng_replays"], [dict(room="R703", index=413)])
        self.assertEqual(report["approach_adjustments"], [dict(room="R703", distance=5.1)])

    def test_boss_follow_logs_assistance_only(self):
        move = b"LAB_DEV_FOLLOW room=703 t=122 gap=125"
        report = audit([actor(1, 10), move, move])
        self.assertEqual(report["approach_adjustments"], [
            dict(room="R703", local_tick=122, target=0, distance=1.25)] * 2)
        self.assertEqual(report["consecutive_zero_hp"], 0)
        for bad in (b"room=702 t=122 gap=120", b"room=704 t=0 gap=120", b"room=804 t=89 gap=601"):
            with self.assertRaises(ValueError):
                audit([actor(1, 10), b"LAB_DEV_FOLLOW " + bad])

    def test_developer_approach_is_positioning_only(self):
        approach = b"LAB_DEV_APPROACH t=820 target=6 gap=125"
        wave = b"LAB_WAVE 1"
        report = audit([wave, approach, approach, actor(1, 10), actor(2, 10)])
        self.assertEqual(report["approach_adjustments"], [
            dict(room="R702", visit=1, local_tick=820, target=6, distance=1.25)] * 2)
        self.assertEqual(report["r702_wave_visits"][0]["marked"], [])
        self.assertEqual(report["consecutive_zero_hp"], 0)
        for invalid in ([approach], [wave, approach.replace(b"=6", b"=12")],
                        [wave, approach.replace(b"125", b"0")], [wave, approach + b" extra"]):
            with self.assertRaises(ValueError):
                audit(invalid)

    def test_wave_reductions_are_not_script_completions(self):
        edit = b"LAB_WAVE_HP tick=823 stamp=3 prev=766 applied=1"
        visits = audit([actor(1, 10), b"LAB_WAVE 1", edit, b"LAB_WAVE 2"])["r702_wave_visits"]
        self.assertEqual(visits[0]["reductions"], [dict(tick=823, stamp=3, before=766)])
        self.assertEqual(visits[0]["marked"], [])
        self.assertNotIn("exit_enabled", visits[1])
        for invalid in ([edit], [b"LAB_WAVE 0", b"LAB_WAVE_LIVE 11 10"],
                        [b"LAB_WAVE 1", edit.replace(b"766", b"1")], [b"LAB_MT_REPLAY 703 625"]):
            with self.assertRaises(ValueError):
                audit([actor(1, 10), *invalid])

    def test_wave_mark_at_zero_needs_independent_actor_samples(self):
        records = [actor(20, 1, room=0x702, stamp=4), b"LAB_WAVE 1",
                   b"LAB_WAVE_LIVE 3 0", b"LAB_WAVE_LIVE 4 0", b"LAB_WAVE_LIVE 5 222"]
        report = audit(records)
        visit = report["r702_wave_visits"][0]
        self.assertEqual(visit["marked"], [3, 4, 5])
        self.assertEqual(visit["marked_at_zero"], [3, 4])
        self.assertEqual(report["consecutive_zero_hp"], 0)
        # The room script can run before the native observation for the hit tick.
        for changes, count in [({}, 1), (dict(handle=101), 0), (dict(room_epoch=20), 0)]:
            row = actor(21, 0, room=0x702, stamp=4, **changes)
            self.assertEqual(audit([*records, row])["consecutive_zero_hp"], count)

    def test_final_live_policy_needs_observations(self):
        final = b"LAB_FINAL_LIVE flag=0 offset=0 repeat=18"
        live = actor(1, 1, room=0x702, stamp=11, actor_flags=0x420)
        zero = actor(2, 0, room=0x702, stamp=11, actor_flags=0x422)
        report = audit([final, live, zero])
        self.assertTrue(report["final_live_controls"][0]["normal_entry_observed"])
        self.assertEqual(report["r702_live_visits"][0]["native_alive_to_zero_stamps"], [11])
        forced = audit([b"LAB_WAVE 1", final.replace(b"flag=0", b"flag=1"),
                        b"LAB_WAVE_END 11 suspended=1", live, zero])
        control = forced["final_live_controls"][0]
        self.assertEqual(control["mode"], "forced_retire")
        self.assertTrue(control["forced_retirement_observed"])
        self.assertFalse(control["normal_entry_observed"])
        self.assertEqual(forced["r702_live_visits"][0]["native_alive_to_zero_stamps"], [])
        self.assertEqual(audit([final])["r702_live_visits"][0]["observed_active_alive_stamps"], [])
        for line in (final.replace(b"flag=0", b"flag=2"), final.replace(b"18", b"0"),
                     final.replace(b"offset=0", b"offset=4294967296"), final + b" extra"):
            with self.assertRaises(ValueError):
                audit([line])

    def test_all_placements_require_observed_hp_transitions(self):
        rows = [b"LAB_DEFEATED room=702 count=12 mask=0"]
        for stamp in range(12):
            for tick, hp in [(2, 1), (3, 0)]:
                rows.append(actor(tick, hp, room=0x702, stamp=stamp,
                                  handle=20+stamp, actor_flags=0x20))
        visit, = audit(rows)["r702_live_visits"]
        self.assertEqual(visit["native_alive_to_zero_stamps"], list(range(12)))
        self.assertEqual(visit["missing_native_zero_stamps"], [])
        rows[0] = b"LAB_DEFEATED room=702 count=12 mask=7"
        visit, = audit(rows)["r702_live_visits"]
        self.assertEqual(visit["missing_native_zero_stamps"], [0, 1, 2])

    def test_r702_native_zero_requires_unassisted_instance(self):
        def pair(**changes):
            return [actor(1, 3, room=0x702, stamp=3, **changes),
                    actor(2, 0, room=0x702, stamp=3, **changes)]
        for records in (pair(), pair(actor_flags=0x8020), pair(actor_flags=True),
                        [b"LAB_DEFEATED room=702 count=12 mask=8", *pair(actor_flags=0x20)],
                        [b"LAB_WAVE 1", b"LAB_WAVE_LIVE 3 1", *pair(actor_flags=0x20)],
                        [b"LAB_FINISH_LIVE room=702 frames=2 hp=1 state=600", *pair(actor_flags=0x20)]):
            self.assertEqual(audit(records)["r702_live_visits"][0]["native_alive_to_zero_stamps"], [])
        live, zero = pair(actor_flags=0x20)
        for bad in (actor(3, 0, room=0x702, stamp=3, actor_flags=0x20),
                    actor(2, 0, room=0x702, stamp=3, actor_flags=0x20, handle=101),
                    actor(2, 0, room=0x702, stamp=3, actor_flags=0x20, dependency=521)):
            self.assertEqual(audit([live, bad])["r702_live_visits"][0]["native_alive_to_zero_stamps"], [])
        marked_after_hit = audit([live, b"LAB_WAVE 1", b"LAB_WAVE_LIVE 3 0", zero])
        self.assertEqual(marked_after_hit["r702_live_visits"][0]["native_alive_to_zero_stamps"], [3])
        huge = actor(1, 65536, room=0x702, stamp=3, actor_flags=0x20)
        self.assertEqual(audit([huge, zero])["r702_live_visits"][0]["native_alive_to_zero_stamps"], [])

    def test_r702_all_indices_and_visit_boundaries(self):
        records = [b"LAB_DEFEATED room=702 count=12 mask=0"]
        for stamp in range(3, 12):
            records += [actor(1, 10, room=0x702, stamp=stamp, handle=100+stamp, actor_flags=0x20),
                        actor(2, 0, room=0x702, stamp=stamp, handle=100+stamp, actor_flags=0x22)]
        report = audit(records)
        self.assertEqual(report["consecutive_zero_hp"], 9)
        self.assertEqual(report["r702_live_visits"][0]["native_alive_to_zero_stamps"], list(range(3, 12)))
        self.assertEqual(report["r702_live_visits"][0]["missing_native_zero_stamps"], [0, 1, 2])
        visits = audit([actor(1, 3, room=0x702, stamp=3, actor_flags=0x20),
                        actor(2, 0, room=0x702, stamp=3, actor_flags=0x22),
                        actor(3, 3, room=0x702, stamp=4, actor_flags=0x20, room_epoch=20),
                        actor(4, 0, room=0x702, stamp=4, actor_flags=0x22, room_epoch=20)])["r702_live_visits"]
        self.assertEqual([v["native_alive_to_zero_stamps"] for v in visits], [[3], [4]])

    def test_natural_r702_trigger_requires_room_and_zero_mask(self):
        mask = b"LAB_DEFEATED room=702 count=12 mask=0"
        roster = b'NATIVE_ENEMY_ROSTER {"room":1794,"room_epoch":2,"count":0}'
        trigger = b"LAB_TRIGGER room=702 z=10"
        edit = b"LAB_WAVE_HP tick=823 stamp=0 prev=222 applied=1"
        assisted = audit([mask.replace(b"mask=0", b"mask=7ff"), roster, trigger,
                          edit.replace(b"stamp=0", b"stamp=11")])["r702_wave_visits"][0]
        self.assertFalse(assisted["natural_entry"])
        self.assertEqual(assisted["premarked_mask"], 2047)
        evidence = [mask, roster, trigger]
        report = audit([*evidence, actor(1, 2, room=0x702), edit])
        self.assertEqual(report["r702_wave_visits"][0]["natural_entry"], True)
        self.assertNotIn("start", report["r702_wave_visits"][0])
        self.assertEqual(report["r702_wave_visits"][0]["reductions"][0]["stamp"], 0)
        for wrong in ([roster, trigger], [mask, trigger], [mask, roster],
                      [mask.replace(b"mask=0", b"mask=1"), roster, trigger],
                      [mask, roster.replace(b"1794", b"1793"), trigger],
                      [mask, roster, trigger.replace(b"z=10", b"z=11")]):
            with self.assertRaises(ValueError):
                audit([*wrong, edit])

    def test_auxiliary_controls_are_not_encounter_results(self):
        controls = [b"LAB_TRANSFORM_WAIT room=702 old=0", b"LAB_STOP_INPUT room=804 t=345",
                    b"LAB_TRANSFORM_WAIT room=804 old=255",
                    b"LAB_ROOM_CLOCK room=702 prior=85230 now=85231 epoch=24925",
                    b"LAB_RETIME_RECORDED_EXTRA_INPUT ordinal=0 from=44394 to=37183"]
        baseline = audit([actor(1, 20)])
        report = audit([actor(1, 20), *controls])
        self.assertEqual(report["transform_wait_controls"], [dict(room="R702", old=0), dict(room="R804", old=255)])
        self.assertEqual(report["input_stop_controls"], [dict(room="R804", local_tick=345)])
        self.assertEqual(report["room_clock_edits"], [dict(room="R702", before=85230, after=85231, host_tick=24925)])
        self.assertEqual(report["extra_input_retimings"], [dict(ordinal=0, from_tick=44394, to_tick=37183)])
        for key in ("transitions", "consecutive_zero_hp", "masked_rows", "forced_live_finishes",
                    "boss_hp_reductions", "r702_wave_visits", "final_live_controls", "r702_live_visits"):
            self.assertEqual(report[key], baseline[key])
        for key in ("transform_wait_controls", "input_stop_controls", "extra_input_retimings", "room_clock_edits"):
            self.assertEqual(baseline[key], [])
        # Assistance alone remains insufficient for an encounter report.
        with self.assertRaises(ValueError):
            audit(controls)
        bounded = audit([actor(1, 20), b"LAB_STOP_INPUT room=ffff t=4294967295",
                         b"LAB_RETIME_RECORDED_EXTRA_INPUT ordinal=4294967295 from=0 to=4294967295"])
        self.assertEqual(bounded["input_stop_controls"][0]["local_tick"], 0xffffffff)

    def test_auxiliary_controls_reject_bad_fields(self):
        invalid = [b"LAB_TRANSFORM_WAIT room=702 old=-1", b"LAB_TRANSFORM_WAIT room=702 old=256",
                   b"LAB_TRANSFORM_WAIT room=0 old=0", b"LAB_TRANSFORM_WAIT room=10000 old=0",
                   b"LAB_TRANSFORM_WAIT room=702", b"LAB_TRANSFORM_WAIT room=XYZ old=0",
                   b"LAB_STOP_INPUT room=804 t=-1", b"LAB_STOP_INPUT room=804 t=4294967296",
                   b"LAB_STOP_INPUT room=804 time=345", b"LAB_STOP_INPUT room=0 t=345",
                   b"LAB_RETIME_RECORDED_EXTRA_INPUT ordinal=-1 from=1 to=2",
                   b"LAB_RETIME_RECORDED_EXTRA_INPUT ordinal=0 from=4294967296 to=2",
                   b"LAB_RETIME_RECORDED_EXTRA_INPUT ordinal=0 from=1 to=4294967296",
                   b"LAB_RETIME_RECORDED_EXTRA_INPUT ordinal=4294967296 from=1 to=2",
                   b"LAB_ROOM_CLOCK room=0 prior=3 now=4 epoch=2",
                   b"LAB_ROOM_CLOCK room=701 prior=4294967296 now=4 epoch=2",
                   b"LAB_ROOM_CLOCK room=701 prior=3 now=4",
                   b"LAB_RETIME_RECORDED_EXTRA_INPUT ordinal=0 from=1"]
        valid = [b"LAB_TRANSFORM_WAIT room=702 old=0", b"LAB_STOP_INPUT room=804 t=345",
                 b"LAB_RETIME_RECORDED_EXTRA_INPUT ordinal=0 from=44394 to=37183"]
        for line in invalid + [v + b" extra=1" for v in valid] + [v.split(b" ")[0] for v in valid]:
            with self.subTest(line=line):
                with self.assertRaises(ValueError):
                    audit([actor(1, 20), line])

    def test_rejects_unusable_logs(self):
        for case in ([], [b"LAB_DEFEATED room=2 count=1 mask=XX"], [actor(1, True)],
                     [actor(1, 2), actor(1, 0)], [b"NATIVE_ENEMY_STATE {}"]):
            with self.assertRaises(ValueError):
                audit(case)

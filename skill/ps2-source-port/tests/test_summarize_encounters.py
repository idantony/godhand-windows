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

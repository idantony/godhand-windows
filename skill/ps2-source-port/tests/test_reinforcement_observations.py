"""Synthetic marker/state tests; no game assets or replay logs are fixtures."""
import json
from pathlib import Path
import runpy
import unittest

audit = runpy.run_path(str(Path(__file__).resolve().parents[1] / "scripts" / "summarize-encounters.py"))["audit"]
FIRST = tuple(range(20, 26))
SECOND = tuple(range(27, 31))
ALL = FIRST + SECOND


def actor(tick, stamp, hp, **changes):
    row = dict(tick=tick, room=0x600, room_epoch=1, stamp=stamp, handle=100+stamp,
               dependency=0x228 if stamp==27 else 0x21a if stamp==30 else 0x201,
               hp=hp, kind=0x20d, actor_flags=32, state=[0, 0, 1])
    row.update(changes)
    return b"NATIVE_ENEMY_STATE " + json.dumps(row).encode()


def frame(tick, hp, stamps=ALL, **changes):
    return [actor(tick, stamp, hp, **changes) for stamp in stamps]


def landed(stamp):
    dep = 0x228 if stamp==27 else 0x21a if stamp==30 else 0x201
    return f"QA_R600_WAVE2_NATIVE_LANDED room=600 stamp={stamp} dependency={dep:x} state=00010000 motion=16 sequence=32".encode()


class ReinforcementObservationTests(unittest.TestCase):
    def test_landed_masks_and_four_living_actors_are_not_ten_zeros(self):
        rows = frame(1, 5, SECOND) + [landed(stamp) for stamp in SECOND]
        rows += [b"QA_R600_WAVE2_SWEEP_GATE room=600 t=9 landed_mask=15",
                 b"QA_R600_NATIVE_HP1_STATE room=600 t=9 published=10 positive_hp=4 zero_hp=6"]
        report = audit(rows)
        visit, = report["r600_reinforcement_visits"]
        self.assertEqual(visit["distinct_alive_to_zero_instances"], 0)
        self.assertFalse(visit["all_expected_stamps_observed_alive_to_zero"])
        second = visit["waves"][1]
        self.assertEqual(second["declared_landed_stamps"], list(SECOND))
        self.assertEqual(second["latest_positive_hp_stamps"], list(SECOND))
        self.assertEqual(second["missing_zero_stamps"], list(SECOND))
        self.assertEqual(len(report["r600_wave2_landed_observations"]), 4)
        self.assertNotIn("victory", report)

    def test_ten_independent_consecutive_instances_in_one_visit(self):
        report = audit(frame(1, 1) + frame(2, 0) + frame(3, 0))
        visit, = report["r600_reinforcement_visits"]
        self.assertEqual(visit["distinct_alive_to_zero_instances"], 10)
        self.assertTrue(visit["all_expected_stamps_observed_alive_to_zero"])
        self.assertEqual([len(row["observed_alive_to_zero_stamps"]) for row in visit["waves"]], [6, 4])
        self.assertEqual(len({row["handle"] for row in visit["native_zero_events"]}), 10)
        self.assertFalse(report["forced_reinforcement_clears"])
        self.assertNotIn("victory", report)

    def test_first_wave_statistics_preserved_when_second_only_lands(self):
        report = audit(frame(1, 1, FIRST) + frame(2, 0, FIRST) + frame(3, 8, SECOND)
                       + [landed(stamp) for stamp in SECOND])
        self.assertEqual(len(report["r600_reinforcement_zero_hp_observations"]), 6)
        visit, = report["r600_reinforcement_visits"]
        self.assertEqual(visit["distinct_alive_to_zero_instances"], 6)
        self.assertEqual(visit["waves"][0]["observed_alive_to_zero_stamps"], list(FIRST))
        self.assertEqual(visit["waves"][1]["latest_positive_hp_stamps"], list(SECOND))
        self.assertFalse(visit["all_expected_stamps_observed_alive_to_zero"])

    def test_ten_hp_edits_and_scripted_aim_are_separate_from_observed_transitions(self):
        edits = []
        for stamp in ALL:
            dep = 0x228 if stamp==27 else 0x21a if stamp==30 else 0x201
            state = 0x10000 if stamp in SECOND else 0x100
            edits.append(f"QA_R600_NATIVE_HP1 room=600 t=7 stamp={stamp} dependency={dep:x} before=100 after=1 state={state:x}".encode())
        controls = [b"LAB_SWEEP_HP room=600 t=8 id=27 hp=1 set=1",
                    b"LAB_SWEEP_AIM room=600 t=8 id=27 gap=100 attempt=7"]
        report = audit(frame(1, 100) + edits + frame(2, 1) + controls + frame(3, 0))
        first, second = report["r600_reinforcement_assistance"]
        self.assertEqual((first["hp_modification_markers"], second["hp_modification_markers"]), (6, 4))
        self.assertEqual((first["marker_hp_removed"], second["marker_hp_removed"]), (594, 396))
        self.assertEqual((second["scripted_aim_attempts"], second["sweep_hp_write_markers"], second["sweep_marker_hp_removed"]), (1, 1, 0))
        self.assertEqual(second["scripted_aim_target_stamps"], [27])
        self.assertTrue(all(row["hp_assisted"] for row in report["r600_reinforcement_visits"][0]["native_zero_events"]))

    def test_separate_epochs_or_room_reentry_do_not_combine_six_and_four(self):
        for middle, changes in (([], dict(room_epoch=2)),
                                ([b'QA_NATIVE_STATE {"room":1537,"tick":3,"state":4}'], {})):
            report = audit(frame(1, 1, FIRST) + frame(2, 0, FIRST) + middle
                           + frame(4, 1, SECOND, **changes) + frame(5, 0, SECOND, **changes))
            visits = report["r600_reinforcement_visits"]
            self.assertEqual([row["distinct_alive_to_zero_instances"] for row in visits], [6, 4])
            self.assertFalse(any(row["all_expected_stamps_observed_alive_to_zero"] for row in visits))

    def test_identity_gap_suspension_wrong_kind_and_missing_flags_do_not_supply_predecessor(self):
        for before, after, tick in (({}, dict(handle=999), 2), ({}, {}, 3),
                                   (dict(actor_flags=0x8020), {}, 2),
                                   (dict(kind=0x202), {}, 2), (dict(actor_flags=None), {}, 2),
                                   ({}, dict(dependency=0x21a), 2)):
            with self.subTest(before=before, after=after, tick=tick):
                report = audit([actor(1, 20, 1, **before), actor(tick, 20, 0, **after)])
                self.assertEqual(sum(row["distinct_alive_to_zero_instances"] for row in report["r600_reinforcement_visits"]), 0)
        report = audit(frame(1, 0))
        self.assertFalse(report["r600_reinforcement_visits"][0]["native_zero_events"])

    def test_repeated_zero_revival_and_reused_stamp_do_not_fill_missing_stamps(self):
        rows = [actor(1, 20, 1), actor(2, 20, 0), actor(3, 20, 0),
                actor(4, 20, 1), actor(5, 20, 0),
                actor(6, 20, 1, handle=999), actor(7, 20, 0, handle=999)]
        visit, = audit(rows)["r600_reinforcement_visits"]
        self.assertEqual(visit["distinct_alive_to_zero_instances"], 2)
        self.assertEqual(visit["waves"][0]["observed_alive_to_zero_stamps"], [20])
        self.assertFalse(visit["all_expected_stamps_observed_alive_to_zero"])

    def test_force_clear_and_predefeat_break_native_zero_continuity(self):
        for control in (b"QA_R600_FORCE_REINFORCEMENTS_CLEARED flags=60000080",
                        b"LAB_DEFEATED room=600 count=31 mask=7ff00000",
                        b"LAB_FINISH_LIVE room=600 frames=1 hp=1 state=1"):
            report = audit(frame(1, 1) + [control] + frame(2, 0))
            self.assertFalse(any(row["native_zero_events"] for row in report["r600_reinforcement_visits"]))

    def test_frontier_without_actor_frame_retains_last_observed_alive_evidence(self):
        state = b'QA_NATIVE_STATE {"room":1536,"tick":2,"state":4,"frontier":"00123456"}'
        visit, = audit(frame(1, 1, SECOND) + [state])["r600_reinforcement_visits"]
        self.assertEqual((visit["last_tick"], visit["last_actor_tick"]), (2, 1))
        self.assertFalse(visit["actor_sample_at_last_state"])
        self.assertEqual(visit["waves"][1]["latest_positive_hp_stamps"], list(SECOND))

    def test_same_label_and_address_reuse_after_retirement_requires_new_live_predecessor(self):
        # Generic room/kind and synthetic labels: a retired positive-HP actor
        # must not lend its vitality to the next occupant of the same address.
        checks = audit.__globals__["ReinforcementChecks"](0x777, (frozenset({3}),), 0x200)
        def state(tick, handle, hp, flags=32):
            return dict(room=0x777, room_epoch=9, tick=tick, handle=handle, stamp=3,
                        dependency=0x201, kind=0x200, hp=hp, actor_flags=flags,
                        name="same label", address=0x4000)
        checks.sample(state(1, 41, 8), False)
        checks.sample(state(2, 41, 8, 0x8022), False)
        checks.sample(state(3, 42, 0), False)
        self.assertEqual(checks.report()[0]["distinct_alive_to_zero_instances"], 0)
        checks.sample(state(4, 42, 5), False)
        checks.sample(state(5, 42, 0), False)
        row, = checks.report()[0]["native_zero_events"]
        self.assertEqual((row["handle"], row["before"], row["after"], row["tick"]), (42, 5, 0, 5))

    def test_new_wave_marker_domains_fail_closed(self):
        good = landed(27)
        invalid = [good.replace(b"stamp=27", b"stamp=26"), good.replace(b"stamp=27", b"stamp=31"),
                   good.replace(b"dependency=228", b"dependency=203"),
                   good.replace(b"state=00010000", b"state=00020000"),
                   good.replace(b"motion=16", b"motion=0"), good+b" extra=1",
                   b"QA_R600_WAVE2_SWEEP_GATE room=600 t=1 landed_mask=16",
                   b"QA_R600_NATIVE_HP1_STATE room=600 t=1 published=11 positive_hp=0 zero_hp=0",
                   b"QA_R600_NATIVE_IDLE_HOLD room=600 stamp=26 dependency=201 motion=16 sequence=32 blend=10 hp=1"]
        for line in invalid:
            with self.subTest(line=line), self.assertRaises(ValueError):
                audit([line])


if __name__ == "__main__":
    unittest.main()

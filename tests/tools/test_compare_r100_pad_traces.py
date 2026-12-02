"""Check trace comparison and the baseline gate used before release."""

import json
import importlib.util
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest


ROOT = Path(__file__).resolve().parents[2]
TOOL = ROOT / "tools/compare-r100-pad-traces.py"


def sample(move, *, scene_shift=0, hp=20):
    return {
        "move": move, "tick": move + 300, "scene": move + scene_shift,
        "pad": [0, 0], "hp": [hp], "state": [0], "position_bits": [0, 0, 0],
        "yaw_bits": 0, "scenario": 0, "dead": 0, "target": 0, "skill": 0,
    }


class BaselineTests(unittest.TestCase):
    def compare(self, left, right, *options):
        scratch = ROOT / ".work/tests"
        scratch.mkdir(parents=True, exist_ok=True)
        with tempfile.TemporaryDirectory(dir=scratch) as directory:
            paths = [Path(directory) / name for name in ("left.log", "right.log")]
            for path, rows in zip(paths, (left, right)):
                path.write_text("".join(f"QA_R100_PAD_STATE {json.dumps(row)}\n" for row in rows),
                                encoding="utf-8")
            run = subprocess.run([sys.executable, "-B", str(TOOL), *map(str, paths), *options],
                                 capture_output=True, text=True, check=False)
        self.assertTrue(run.stdout, run.stderr)
        return run.returncode, json.loads(run.stdout)

    def test_constant_scene_offset_and_extended_candidate_pass(self):
        left = [sample(1), sample(2)]
        right = [sample(move, scene_shift=5) for move in (1, 2, 3)]
        status, report = self.compare(left, right, "--require-baseline")
        self.assertEqual(status, 0)
        self.assertNotIn("first_difference", report)
        self.assertNotIn("native_sampling", report)
        self.assertTrue(report["right_covers_left_prefix"])
        self.assertEqual(report["timeline_offsets"]["scene"], {"initial": 5, "first_change": None})

    def test_incomplete_candidate_is_only_valid_for_diagnostic_comparison(self):
        left = [sample(1), sample(2), sample(3)]
        for flag, expected in (((), 0), (("--require-baseline",), 2)):
            with self.subTest(options=flag):
                status, report = self.compare(left, [sample(1), sample(3)], *flag)
                self.assertEqual(status, expected)
                self.assertFalse(report["right_covers_left_prefix"])
                self.assertEqual(report["first_missing_left_update"], 2)
                self.assertEqual(report["first_difference_by_field"], {})

    def test_state_change_and_timeline_change_report_separately(self):
        status, report = self.compare([sample(1), sample(2)],
                                      [sample(1, scene_shift=5), sample(2, scene_shift=8, hp=19)],
                                      "--require-baseline")
        self.assertEqual(status, 2)
        self.assertTrue(report["right_covers_left_prefix"])
        self.assertEqual(report["first_difference_by_field"]["hp"]["right"]["value"], [19])
        self.assertEqual(report["timeline_offsets"]["scene"]["first_change"], {"move": 2, "offset": 8})


def native(move, tick, *, scene=10, state=4, room=0x200, pad=None):
    return {
        "tick": tick, "room": room, "state": state, "scene": scene,
        "player": [100, move, 0x108ab0, 0, 2, 1],
        "input": pad or [0, 0, 0, 1, 0, 0, 0, 0], "xyz": [1, 2, 3],
    }


def old_native(row):
    pad = row["input"]
    return {
        "tick": row["tick"], "room": row["room"], "game_state": row["state"],
        "scene_serial": row["scene"],
        "player": {
            "hp": row["player"][0], "updates": row["player"][1],
            "state_entry": row["player"][2], "position_bits": row["xyz"],
        },
        "input": {
            "held": pad[0], "pressed": pad[1], "released": pad[2],
            "analog_valid": bool(pad[3]), "axes": pad[4:],
        },
    }


class NativeSamplingTests(unittest.TestCase):
    def compare(self, left, right, *options, left_tag="QA_NATIVE_STATE"):
        scratch = ROOT / ".work/tests"
        scratch.mkdir(parents=True, exist_ok=True)
        with tempfile.TemporaryDirectory(dir=scratch) as directory:
            a, b = [Path(directory) / name for name in ("a.log", "b.log")]
            for path, rows, tag in [(a, left, left_tag), (b, right, "QA_NATIVE_STATE")]:
                text = "".join(tag + " " + json.dumps(row) + "\n" for row in rows)
                path.write_text(text, encoding="utf8")
            result = subprocess.run(
                [sys.executable, "-B", str(TOOL), str(a), str(b), "--native-room", "0x200",
                 "--left-native-tag", left_tag, *options], capture_output=True, text=True)
        return result, json.loads(result.stdout) if result.stdout else None

    def test_same_updates_first_observation_ignores_stalls_and_wrong_game_state(self):
        rows = [native(0, 1, state=3), native(0, 2), native(1, 3),
                native(1, 4, pad=[1, 1, 0, 1, 0, 127, 0, 0]), native(2, 5)]
        result, report = self.compare(
            rows, [native(0, 20), native(1, 21), native(2, 22)], "--require-baseline")
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(report["shared_updates"], 3)
        self.assertEqual(report["first_difference_by_field"], {})
        self.assertEqual(report["timeline_offsets"]["tick"]["initial"], 18)
        self.assertEqual(report["native_sampling"]["state_bytes_available"], {"left": True, "right": True})

    def test_old_tag_normalizes_only_observed_fields_and_reports_earliest_input(self):
        old = [old_native(native(1, 10, scene=20)), old_native(native(2, 11, scene=21))]
        new = [native(1, 30, scene=28), native(2, 31, scene=29, pad=[0, 0, 0, 1, 20, 120, 0, 0])]
        result, report = self.compare(old, new, "--require-baseline", left_tag="NATIVE_INPUT")
        self.assertEqual(result.returncode, 2, result.stderr)
        first = report["first_difference"]
        self.assertEqual((first["move"], first["field"]), (2, "pad"))
        self.assertEqual(first["left"]["tick"], 11)
        self.assertEqual(first["right"]["tick"], 31)
        self.assertEqual(report["timeline_offsets"]["scene"]["initial"], 8)
        self.assertIn("player internal state bytes", report["native_sampling"]["not_compared"])
        self.assertEqual(report["native_sampling"]["state_bytes_available"], {"left": False, "right": True})

    def test_missing_fields_counter_gaps_rollbacks_ticks_and_reentry_fail_explicitly(self):
        missing = native(1, 2)
        del missing["xyz"]
        cases = [
            ([missing], "xyz"),
            ([native(2, 1), native(1, 2)], "decreased"),
            ([native(1, 1), native(3, 2)], "missing player update"),
            ([native(1, 2), native(1, 1)], "increasing raw ticks"),
            ([native(1, 1), native(1, 2, room=0x100), native(2, 3)], "room re-entry"),
        ]
        for rows, message in cases:
            with self.subTest(message=message):
                result, _ = self.compare(rows, [native(1, 10)])
                self.assertEqual(result.returncode, 1)
                self.assertIn(message, result.stderr)

    def test_state_and_position_difference_report_with_unmatched_prefix(self):
        left = [native(1, 1), native(2, 2)]
        right = [native(2, 20)]
        right[0]["player"][2] = 123
        right[0]["xyz"] = [7, 8, 9]
        result, report = self.compare(left, right, "--require-baseline")
        self.assertEqual(result.returncode, 2, result.stderr)
        self.assertEqual(report["first_missing_left_update"], 1)
        self.assertFalse(report["right_covers_left_prefix"])
        self.assertEqual(report["first_difference_by_field"]["state"]["move"], 2)
        self.assertEqual(report["first_difference_by_field"]["position_bits"]["right"]["value"], [7, 8, 9])

    def test_explicit_native_tag_without_room_is_rejected(self):
        result = subprocess.run(
            [sys.executable, "-B", str(TOOL), "unused-left", "unused-right",
             "--left-native-tag", "NATIVE_INPUT"], capture_output=True, text=True)
        self.assertEqual(result.returncode, 2)
        self.assertIn("require --native-room", result.stderr)




class ReplayObservationTests(unittest.TestCase):
    def test_same_pc_other_actor_extension_and_legacy_metadata(self):
        spec = importlib.util.spec_from_file_location('r100_compare_observation', TOOL)
        compare = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(compare)
        left = {move: sample(move) for move in (1, 2)}
        right = {move: sample(move, scene_shift=7, hp=18 if move == 3 else 20)
                 for move in (1, 2, 3)}
        old = dict(frontier='0020D2A0', actor_stamp=19, actor_dependency=515, ticks=302)
        new = dict(frontier='0020D2A0', actor_stamp=20, actor_dependency=512, ticks=303)
        result = compare.replay_observation(left, right, old, new, compare.compare(left, right))
        self.assertTrue(result['same_frontier_different_actor'])
        self.assertEqual(result['reference_terminal']['actor_stamp'], 19)
        self.assertEqual(result['replay_terminal']['actor_dependency'], 512)
        self.assertEqual(result['first_sample_beyond_reference'],
                         dict(move=3, tick=303, scene=10, hp=[18]))
        self.assertEqual(result['scene_offset'], dict(initial=7, first_change=None))
        self.assertTrue(result['reference_sample_prefix_reproduced'])
        result = compare.replay_observation(left, left, {}, {}, compare.compare(left, left))
        self.assertIsNone(result['same_frontier_different_actor'])
        self.assertIsNone(result['first_sample_beyond_reference'])
        right[1]['hp'] = [1]
        result = compare.replay_observation(left, right, old, new, compare.compare(left, right))
        self.assertFalse(result['reference_sample_prefix_reproduced'])
        self.assertIsNotNone(result['first_sample_beyond_reference'])


if __name__ == "__main__":
    unittest.main()

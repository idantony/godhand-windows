import importlib.util
import json
from pathlib import Path
import tempfile
import unittest

spec = importlib.util.spec_from_file_location(
    "compare_routes", Path(__file__).resolve().parents[2] / "tools/compare-native-routes.py"
)
core = importlib.util.module_from_spec(spec)
spec.loader.exec_module(core)


def state(tick, hp=10, rng=1):
    return {"tick": tick, "room": 261, "rng": [rng, 42], "player": [hp, 0, 0, 0, 0, 0], "input": [0] * 8}


class ComparisonTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)

    def trace(self, name, rows, tail=""):
        p = Path(self.tmp.name) / name
        p.write_text("".join("QA_NATIVE_STATE " + json.dumps(x) + "\n" for x in rows) + tail)
        return p

    def test_first_and_hp_context(self):
        a = self.trace("a", [state(1), state(2)])
        b = self.trace("b", [state(1), state(2, 9, 2)])
        r = core.compare(a, b)["first_differences"]
        self.assertEqual(r["rng"]["tick"], 2)
        self.assertEqual(r["state"]["hp_transition"][1], {"previous": 10, "current": 9})
        self.assertIsNone(r["input"])

    def test_reject_gap_duplicate_missing_and_truncated(self):
        for rows, tail in [
            ([state(2)], ""),
            ([state(1), state(1)], ""),
            ([{"tick": 1}], ""),
            ([state(1)], "partial"),
        ]:
            with self.subTest(rows=rows, tail=tail):
                with self.assertRaises(ValueError):
                    list(core.frames(self.trace("bad", rows, tail)))

    def test_unequal_lengths(self):
        r = core.compare(self.trace("a", [state(1)]), self.trace("b", [state(1), state(2)]))
        self.assertTrue(r["unequal_trace_lengths"])
        self.assertEqual(r["compared_ticks"], 1)

    def test_enemy_state_before_player(self):
        def log(name, final):
            path = Path(self.tmp.name) / name
            with path.open("w") as trace:
                for tick, health in enumerate((30, 21, final), 1):
                    enemy = dict(tick=tick, room=261, room_epoch=4, handle=7, stamp=2, hp=health)
                    print("NATIVE_ENEMY_STATE", json.dumps(enemy), file=trace)
                    print(
                        "QA_NATIVE_STATE",
                        json.dumps(state(tick, rng=final if tick == 2 else 1)),
                        file=trace,
                    )
            return path

        first = core.compare(log("a", 3), log("b", 6))["first_differences"]
        self.assertEqual(first["enemies"]["tick"], 3)
        self.assertEqual(first["rng"]["tick"], 2)
        self.assertEqual(
            first["state"]["enemy_hp_changes"][0], [dict(identity=[261, 4, 7, 2], previous=30, current=21)]
        )

    def test_enemy_difference_same_tick(self):
        enemy = {"tick": 1, "room": 261, "room_epoch": 1, "handle": 7, "stamp": 9, "hp": 10}
        a = self.trace("a", [state(1)], "NATIVE_ENEMY_STATE " + json.dumps(enemy) + "\n")
        enemy["hp"] = 9
        b = self.trace("b", [state(1, 9)], "NATIVE_ENEMY_STATE " + json.dumps(enemy) + "\n")
        r = core.compare(a, b)["first_differences"]["state"]["enemy_differences"]
        self.assertEqual(r[0]["fields"]["hp"], {"left": 10, "right": 9})


class WindowComparisonTests(unittest.TestCase):
    setUp = ComparisonTests.setUp

    def window_log(self, name, start, scene_base, counter_base, epoch_base, *, handle=7, drift=False, count=3):
        import gzip
        rows = []
        for index in range(count):
            tick = start + index
            enemy = dict(tick=tick, room=261, room_epoch=epoch_base + (2 if drift and index == 2 else index // 2),
                         handle=handle, stamp=2, hp=30-index)
            row = state(tick)
            row.update(scene=scene_base + index, room_epoch=enemy["room_epoch"])
            row["player"][1] = counter_base + index
            rows.extend(["NATIVE_ENEMY_STATE " + json.dumps(enemy), "QA_NATIVE_STATE " + json.dumps(row)])
        path = Path(self.tmp.name) / name
        payload = ("\n".join(rows) + "\n").encode()
        if path.suffix == ".gz":
            with gzip.open(path, "wb") as stream:
                stream.write(payload)
        else:
            path.write_bytes(payload)
        return path

    def window(self, a, b, **changes):
        options = dict(left_start=10, right_start=20, length=3, relative_tick=True, relative_scene=True,
                       relative_player_counter=True, relative_room_epoch=True)
        options.update(changes)
        return core.compare(a, b, **options)

    def test_gzip_equal_window_and_fixed_offsets(self):
        a = self.window_log("a.gz", 10, 100, 300, 4)
        b = self.window_log("b.gz", 20, 200, 500, 9)
        result = self.window(a, b)
        self.assertEqual(result["compared_ticks"], 3)
        self.assertTrue(all(value is None for value in result["first_differences"].values()))
        self.assertEqual(result["window"]["first_samples"][1]["room_epoch"], 9)
        raw = self.window(a, b, relative_tick=False, relative_scene=False,
                          relative_player_counter=False, relative_room_epoch=False)
        self.assertIsNotNone(raw["first_differences"]["state"])

    def test_require_match_reports_only_observed_rows(self):
        from contextlib import redirect_stdout
        from io import StringIO
        from unittest.mock import patch
        import sys

        def cli(*args):
            out = StringIO()
            with patch.object(sys, "argv", ["compare-native-routes.py", *map(str, args)]), redirect_stdout(out):
                code = core.main()
            return code, json.loads(out.getvalue())

        a = self.window_log("a.gz", 1, 100, 300, 4)
        b = self.window_log("b.gz", 1, 100, 300, 4, handle=8)
        code, result = cli(a, a, "--require-match")
        self.assertEqual(code, 0)
        self.assertTrue(result["matched"])
        self.assertEqual(result["observed_enemy_rows"], [3, 3])
        self.assertEqual(cli(a, b)[0], 0)
        self.assertEqual(cli(a, b, "--require-match")[0], 1)
        b.write_bytes(b.read_bytes()[:-5])
        self.assertEqual(cli(a, b, "--require-match")[0], 2)

    def test_reversed_tick_cannot_escape_window(self):
        a = self.window_log("a", 10, 100, 300, 4)
        b = self.window_log("b", 20, 200, 500, 9)
        with a.open("a") as log:
            print("QA_NATIVE_STATE", json.dumps(state(9)), file=log)
        with self.assertRaisesRegex(ValueError, "reversed"):
            self.window(a, b)

    def test_enemy_handles_remain_strict_and_epoch_cannot_drift(self):
        a = self.window_log("a", 10, 100, 300, 4)
        b = self.window_log("b", 20, 200, 500, 9, handle=8)
        self.assertIsNotNone(self.window(a, b)["first_differences"]["enemies"])
        b = self.window_log("b", 20, 200, 500, 9, drift=True)
        self.assertEqual(self.window(a, b)["first_differences"]["enemies"]["tick"], 2)

    def test_window_must_have_exact_length_and_start(self):
        a = self.window_log("a", 10, 100, 300, 4)
        b = self.window_log("b", 20, 200, 500, 9, count=2)
        with self.assertRaisesRegex(ValueError, "requested 3"):
            self.window(a, b)
        b = self.window_log("b", 21, 200, 500, 9)
        with self.assertRaisesRegex(ValueError, "gapped"):
            self.window(a, b)
        with self.assertRaises(ValueError):
            core.compare(a, b, relative_tick=True)
        with self.assertRaises(ValueError):
            core.compare(a, b, left_start=10, length=3)


if __name__ == "__main__":
    unittest.main()

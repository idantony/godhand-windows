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


if __name__ == "__main__":
    unittest.main()

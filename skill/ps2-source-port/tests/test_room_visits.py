import json
from pathlib import Path
from runpy import run_path
import unittest

tool = run_path(str(Path(__file__).resolve().parents[1] / "scripts" / "compare-room-visits.py"))
visits, compare = tool["visits"], tool["compare"]


def record(tick, room, state=4, stop=0):
    row = dict(tick=tick, room=room, state=state, frontier=stop, phase=int(bool(stop)))
    return b"QA_NATIVE_STATE " + json.dumps(row).encode()


class VisitTests(unittest.TestCase):
    def test_reentry_and_suffix(self):
        log = [record(1, 1), record(2, 2), record(3, 1)]
        a = visits(log)
        self.assertIsNone(compare(a, visits(log)))
        self.assertEqual(compare(a, visits(log[:-1]))["visit"], 3)
        self.assertIsNone(compare(a, visits(log[:-1]))["after"])
        self.assertEqual(compare(a, visits(log + [record(4, 1)]))["visit"], 3)

    def test_same_total_different_states(self):
        a = visits([record(1, 1, 3), record(2, 1), record(3, 1, 5)])
        b = visits([record(1, 1, 3), record(2, 1, 3), record(3, 1)])
        self.assertEqual(compare(a, b)["visit"], 1)

    def test_stop_is_not_an_update(self):
        a = visits([record(1, 1), record(2, 1, stop=8)])
        self.assertEqual(a[0]["updates"], 1)
        self.assertEqual(a[0]["frontier"], "0x8")
        self.assertIsNotNone(compare(a, visits([record(1, 1), record(2, 1, stop=9)])))

    def test_allow_timing_drift(self):
        a = visits([record(1, 1), record(2, 2)])
        b = visits([record(1, 1), record(2, 1), record(3, 2)])
        self.assertEqual(compare(a, b)["visit"], 1)
        self.assertIsNone(compare(a, b, True))
        self.assertEqual(compare(a, visits([record(1, 1), record(2, 2, stop=8)]), True)["visit"], 2)
        self.assertEqual(compare(a, visits([record(1, 1)]), True)["visit"], 2)

    def test_malformed(self):
        for log in ([], [record(1, 1), record(3, 1)], [record(1, 1, stop=1), record(2, 2)]):
            with self.assertRaises(ValueError):
                visits(log)


if __name__ == "__main__":
    unittest.main()

import unittest
from pathlib import Path
from runpy import run_path

plan = run_path(str(Path(__file__).resolve().parents[1] / "scripts" / "plan-sound-prefix.py"))["plan"]


def poll(tick, epoch, room, target, nodes=0, ready=1):
    return tick, epoch, room, target, 5, 2, 1, nodes, ready


class SoundPrefixTest(unittest.TestCase):
    def test_count_only_completed_arrivals(self):
        rows = [poll(2, 1, 1, 5, 7, 0), poll(3, 1, 1, 5),
                poll(9, 2, 5, 3), poll(15, 3, 3, 5, 0, 0), poll(16, 3, 3, 5)]
        self.assertEqual(plan(rows, 5, 1)["through_tick"], 4)
        self.assertEqual(plan(rows, 5, 2), dict(through_tick=17, epoch=3, source_room=3,
                                               target_room=5, arrival=2, polls=5))
        for visit in (0, 2):
            with self.assertRaises(ValueError):
                plan(rows[:-1], 5, visit)

    def test_reject_crossed_and_invalid_waits(self):
        start = poll(2, 1, 1, 5, 7, 0)
        for rows in ([start, poll(3, 2, 1, 5)], [start, poll(3, 1, 4, 5)],
                     [start, poll(2, 1, 1, 5)], [poll(2, 1, 1, 5, 1)],
                     [poll(1, 1, 1, 3), poll(2, 1, 1, 5)]):
            with self.assertRaises(ValueError):
                plan(rows, 5, 1)

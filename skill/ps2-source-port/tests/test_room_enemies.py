import json
from pathlib import Path
from runpy import run_path
import unittest


tool = run_path(str(Path(__file__).resolve().parents[1] / "scripts" / "check-room-enemies.py"))
check, manifest = tool["check"], tool["manifest"]
want = manifest([[7, 1, 3, 9, 2]])


def tick(i, state=4, room=7, **fields):
    actor = dict(room=room, tick=i, handle=3, stamp=1, kind=3, dependency=9, room_epoch=2, hp=10)
    actor.update(fields)
    sample = dict(room=room, tick=i, state=state, phase=0, frontier="00000000")
    return [b"NATIVE_ENEMY_STATE " + json.dumps(actor).encode(),
            b"QA_NATIVE_STATE " + json.dumps(sample).encode()]


class RoomEnemies(unittest.TestCase):
    def test_counts_only_live(self):
        result = check(tick(1, 3) + tick(2) + tick(3) + tick(4, 5), want)
        self.assertEqual(result[0]["best"], 2)
        for change in (dict(state=3), dict(hp=0), dict(handle=5), dict(room_epoch=3)):
            with self.assertRaisesRegex(ValueError, "short live"):
                check(tick(1) + tick(2, **change) + tick(3), want)

    def test_each_visit_and_tick(self):
        for lines in [tick(1) + tick(2) + tick(3, room=8) + tick(4),
                      tick(1) + tick(2)[1:] + tick(3)]:
            with self.assertRaisesRegex(ValueError, "short live"):
                check(lines, want)

    def test_reject_ambiguous_or_unmatched(self):
        for tail in [tick(2, dependency=8), tick(2, kind=2), tick(2, handle=0),
                     tick(2)[:1] + tick(2), tick(3)[:1] + tick(2)[1:], tick(2)[:1]]:
            with self.assertRaises(ValueError):
                check(tick(1) + tail, want)

    def test_reject_bad_requirements(self):
        for rows in ([], [[7, 1, 3, 9, False]], [[7, 1, 3, 9, 0]], [[7, 1, 3, 9, 1]] * 2):
            with self.assertRaises(ValueError):
                manifest(rows)

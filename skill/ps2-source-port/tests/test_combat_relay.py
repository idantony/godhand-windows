import json
import unittest
from pathlib import Path
from runpy import run_path

script = run_path(str(Path(__file__).resolve().parents[1] / "scripts/check-combat-relay.py"))


class Relay(unittest.TestCase):
    def samples(self, hit=2):
        rows = []
        for t in range(1, hit + 3):
            for stamp in (0, 1):
                action = t - hit if stamp and t >= hit else 0
                rows.append(dict(tick=t, room=7, room_epoch=1, stamp=stamp, handle=1+stamp,
                                 kind=9, dependency=10+stamp, hp=int(stamp or t < hit),
                                 state=[0, action, 0]))
        return rows

    def check(self, rows):
        lines = [b"NATIVE_ENEMY_STATE " + json.dumps(x).encode() for x in rows]
        return script["relay"](lines, 7, 0, 1, [(0, 1, 0), (0, 2, 0)])

    def test_delay(self):
        a, b = [self.check(self.samples(i)) for i in (2, 4)]
        self.assertEqual(script["compare"]([a, b]), [(2, [1, 2]), (4, [1, 2])])
        for other in (a, (4, [1, 3])):
            with self.assertRaises(ValueError):
                script["compare"]([a, other])

    def test_discontinuity(self):
        for field, value in (("handle", 8), ("room_epoch", 2), ("hp", 0), ("tick", 9)):
            rows = self.samples()
            rows[3][field] = value
            with self.assertRaises(ValueError):
                self.check(rows)
        for rows in (self.samples()[2:], self.samples()[:-1], self.samples()[0:2] + self.samples()[4:]):
            with self.assertRaises(ValueError):
                self.check(rows)
